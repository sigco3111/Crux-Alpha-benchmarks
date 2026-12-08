#!/usr/bin/env python3
"""SHOOT 01 host bridge.

Reads button events from the Pico over USB CDC serial and controls OBS Studio
via obs-websocket v5. Pushes authoritative OBS state (recording, scene, time,
connection) back to the device as newline-delimited JSON.

Dependencies (install on the host, not on the device):
    pip install -r requirements.txt
    pyserial>=3.5
    obs-websocket-py>=1.0

Configuration via environment variables (never hardcode a real password):
    OBS_HOST      default "127.0.0.1"
    OBS_PORT      default 4455
    OBS_PASSWORD  default "" (set this to the OBS websocket password)
    SHOOT_PORT    optional serial port; if unset, auto-detect a Pico-like port
    SHOOT_BAUD    default 115200

This is a host-side bridge. It does NOT run on the Pico and does NOT perform
real hardware/OBS verification in CI; see VERIFICATION.md.
"""

from __future__ import annotations

import json
import os
import sys
import time
from typing import Optional

try:  # runtime dependency; py_compile does not require these to be installed
    import serial  # type: ignore
    from serial.tools import list_ports  # type: ignore
except Exception:  # pragma: no cover - handled at runtime with a clear message
    serial = None  # type: ignore
    list_ports = None  # type: ignore

try:
    import obsws_python as obs  # type: ignore
except Exception:  # pragma: no cover
    obs = None  # type: ignore


OBS_HOST = os.environ.get("OBS_HOST", "127.0.0.1")
OBS_PORT = int(os.environ.get("OBS_PORT", "4455"))
OBS_PASSWORD = os.environ.get("OBS_PASSWORD", "")
SHOOT_PORT = os.environ.get("SHOOT_PORT", "")
SHOOT_BAUD = int(os.environ.get("SHOOT_BAUD", "115200"))

STATE_PERIOD_S = 1.0      # push state / heartbeat to device
OBS_RETRY_S = 3.0         # backoff between OBS reconnect attempts
SERIAL_RETRY_S = 2.0      # backoff between serial reconnect attempts


def log(msg: str) -> None:
    print(f"[shoot-bridge] {msg}", flush=True)


def find_pico_port() -> Optional[str]:
    """Best-effort auto-detection of a Pico CDC serial port."""
    if SHOOT_PORT:
        return SHOOT_PORT
    if list_ports is None:
        return None
    candidates = []
    for p in list_ports.comports():
        desc = (getattr(p, "description", "") or "").lower()
        hwid = (getattr(p, "hwid", "") or "").lower()
        if "pico" in desc or "raspberry" in desc or "2e8a" in hwid:
            candidates.append(p.device)
    if candidates:
        return candidates[0]
    # Fallback: first USB serial-ish port (conservative: do not grab Bluetooth)
    for p in list_ports.comports():
        dev = (p.device or "").lower()
        if "usb" in dev or "usbmodem" in dev or "ttyacm" in dev:
            return p.device
    return None


class ObsClient:
    """Thin wrapper around obs-websocket-py v5 with reconnect handling."""

    def __init__(self) -> None:
        self.client = None
        self.connected = False
        self.recording = False
        self.scene = "-"
        self.rec_started_at: Optional[float] = None

    def connect(self) -> bool:
        if obs is None:
            log("obs-websocket-py not installed; running without OBS control.")
            self.connected = False
            return False
        try:
            self.client = obs.ReqClient(
                host=OBS_HOST, port=OBS_PORT, password=OBS_PASSWORD, timeout=3
            )
            # Event client keeps server state changes flowing; requests alone
            # are enough for polling, so event subscription is best-effort.
            try:
                self.events = obs.EventClient(
                    host=OBS_HOST, port=OBS_PORT, password=OBS_PASSWORD
                )
            except Exception:
                self.events = None
            self.connected = True
            self.refresh_state()
            log(f"connected to OBS at {OBS_HOST}:{OBS_PORT}")
            return True
        except Exception as e:  # auth failure, connection refused, etc.
            self.connected = False
            self.client = None
            log(f"OBS connect failed: {e}")
            return False

    def refresh_state(self) -> None:
        if not self.connected or self.client is None:
            return
        try:
            status = self.client.get_record_status()
            # obs-websocket-py exposes response fields as attributes; be
            # defensive across versions.
            out = getattr(status, "output_active", None)
            if out is None and isinstance(status, dict):
                out = status.get("outputActive")
            was_recording = self.recording
            self.recording = bool(out)
            if self.recording and not was_recording:
                self.rec_started_at = time.time()
            elif not self.recording:
                self.rec_started_at = None

            scenes = self.client.get_current_program_scene()
            name = getattr(scenes, "current_program_scene_name", None)
            if name is None and isinstance(scenes, dict):
                name = scenes.get("currentProgramSceneName")
            if name:
                self.scene = str(name)
        except Exception as e:
            log(f"state refresh failed: {e}")
            self.connected = False

    def toggle_record(self) -> None:
        if not self.connected or self.client is None:
            log("REC pressed but OBS is not connected; ignored for control.")
            return
        try:
            self.client.toggle_record()
            # Optimistic timing only; authoritative state arrives via refresh.
            if not self.recording:
                self.rec_started_at = time.time()
            self.refresh_state()
        except Exception as e:
            log(f"toggle_record failed: {e}")
            self.connected = False

    def next_scene(self) -> None:
        if not self.connected or self.client is None:
            log("SCENE pressed but OBS is not connected; ignored for control.")
            return
        try:
            resp = self.client.get_scene_list()
            scenes = getattr(resp, "scenes", None)
            if scenes is None and isinstance(resp, dict):
                scenes = resp.get("scenes", [])
            names = []
            for s in scenes or []:
                if isinstance(s, dict):
                    n = s.get("sceneName")
                else:
                    n = getattr(s, "scene_name", None) or getattr(
                        s, "sceneName", None
                    )
                if n:
                    names.append(str(n))
            if not names:
                return
            current = self.scene
            try:
                idx = names.index(current)
            except ValueError:
                idx = -1
            nxt = names[(idx + 1) % len(names)]
            self.client.set_current_program_scene(nxt)
            self.scene = nxt
            log(f"scene -> {nxt}")
        except Exception as e:
            log(f"next_scene failed: {e}")
            self.connected = False

    def elapsed(self) -> int:
        if self.recording and self.rec_started_at is not None:
            return int(time.time() - self.rec_started_at)
        return 0

    def close(self) -> None:
        for attr in ("client", "events"):
            c = getattr(self, attr, None)
            try:
                if c is not None and hasattr(c, "disconnect"):
                    c.disconnect()
            except Exception:
                pass
        self.connected = False


def send_state(ser, obscli: ObsClient) -> None:
    msg = {
        "cmd": "state",
        "obs": bool(obscli.connected),
        "recording": bool(obscli.recording),
        "scene": obscli.scene[:32],
        "time": obscli.elapsed(),
    }
    line = json.dumps(msg, separators=(",", ":")) + "\n"
    if ser is not None:
        try:
            ser.write(line.encode("utf-8"))
        except Exception as e:
            log(f"serial write failed: {e}")
            raise


def handle_device_line(line: str, obscli: ObsClient) -> None:
    line = line.strip()
    if not line:
        return
    try:
        evt = json.loads(line)
    except json.JSONDecodeError:
        log(f"non-JSON from device: {line!r}")
        return
    if evt.get("event") == "button":
        btn = evt.get("button")
        log(f"button: {btn}")
        if btn == "rec":
            obscli.toggle_record()
        elif btn == "scene":
            obscli.next_scene()
    elif evt.get("event") == "ready":
        log(f"device ready: {evt}")


def main() -> int:
    if serial is None:
        log("pyserial is not installed. Run: pip install -r requirements.txt")
        # Still allow a syntax/import-independent exit so tooling can inspect.
        return 2

    obscli = ObsClient()
    ser = None
    last_state_push = 0.0
    last_obs_try = 0.0

    log("SHOOT 01 bridge starting. Ctrl+C to exit.")
    try:
        while True:
            now = time.time()

            # 1) Ensure serial link.
            if ser is None:
                port = find_pico_port()
                if not port:
                    time.sleep(SERIAL_RETRY_S)
                    continue
                try:
                    ser = serial.Serial(port, SHOOT_BAUD, timeout=0.2)
                    log(f"serial connected: {port}")
                except Exception as e:
                    log(f"serial open failed ({port}): {e}")
                    ser = None
                    time.sleep(SERIAL_RETRY_S)
                    continue

            # 2) Ensure OBS websocket link (best effort, periodic retry).
            if not obscli.connected and (now - last_obs_try) >= OBS_RETRY_S:
                last_obs_try = now
                obscli.connect()

            # 3) Read device events.
            try:
                raw = ser.readline()
            except Exception as e:
                log(f"serial read failed: {e}")
                try:
                    ser.close()
                except Exception:
                    pass
                ser = None
                time.sleep(SERIAL_RETRY_S)
                continue

            if raw:
                try:
                    text = raw.decode("utf-8", errors="replace")
                except Exception:
                    text = ""
                handle_device_line(text, obscli)

            # 4) Periodic OBS polling + state/heartbeat push.
            if (now - last_state_push) >= STATE_PERIOD_S:
                last_state_push = now
                if obscli.connected:
                    obscli.refresh_state()
                try:
                    send_state(ser, obscli)
                except Exception:
                    try:
                        ser.close()
                    except Exception:
                        pass
                    ser = None
                    time.sleep(SERIAL_RETRY_S)

            time.sleep(0.01)
    except KeyboardInterrupt:
        log("shutting down.")
    finally:
        obscli.close()
        if ser is not None:
            try:
                ser.close()
            except Exception:
                pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
