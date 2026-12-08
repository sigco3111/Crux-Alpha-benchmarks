# ARCHITECTURE.md — SHOOT 01 시스템 구조

## 1. 구성 요소

```
[ 물리 컨트롤러 ]                [ 호스트 PC ]                    [ 방송 ]
 Pico (RP2040)  --USB CDC-->  obs_bridge.py  --obs-websocket v5--> OBS Studio
  - 버튼 2개      <--JSON 라인--  (pyserial)      (localhost:4455)   - 녹화
  - OLED SSD1306                                                   - 장면
  - 녹화 LED
```

1. **디바이스 펌웨어** (`firmware/shoot_controller/shoot_controller.ino`)
   - Raspberry Pi Pico(RP2040, 무선 없는 변형)에서 동작.
   - 버튼 입력을 디바운스해 USB CDC로 JSON 이벤트를 보낸다.
   - 호스트가 보낸 상태로 OLED와 LED를 구동한다. LED는 **수신한 OBS 녹화 상태**만 반영하며, 버튼을 눌렀다고 로컬에서 멋대로 켜지지 않는다(상태 불일치/중복 토글 방지).
   - 하트비트 타임아웃으로 호스트/OBS 통신 두절을 화면과 LED 패턴으로 명시한다.

2. **호스트 브리지** (`host/obs_bridge.py`)
   - pyserial로 Pico의 USB CDC 시리얼을 읽고, `obs-websocket-py`로 OBS Studio v5(obs-websocket, 기본 포트 4455)를 제어한다.
   - 디바이스 이벤트를 OBS 요청으로 변환: REC → `ToggleRecord`, SCENE → 장면 목록에서 다음 장면으로 `SetCurrentProgramScene`.
   - OBS 상태(녹화 여부, 현재 장면, 녹화 시간, 연결)를 이벤트 구독 + 주기적 폴링으로 받아 디바이스로 상태 라인을 보낸다. 이 주기 전송이 디바이스 측 하트비트이기도 하다.
   - 시리얼/OBS 끊김을 감지하고 백오프 재연결한다. OBS가 없으면 `obs:false` 상태를 보내 디바이스가 "OBS 오프라인"을 표시하게 한다.

3. **미리보기** (`preview/preview.html`)
   - three.js 단일 파일 시뮬레이션. 케이스 조립/분해, 기판 배치, 버튼/OLED/LED 동작, 모의 REC·장면·연결 끊김, 0–12초 타임라인. **실제 USB/OBS를 제어하지 않는다.**

4. **케이스** (`enclosure/case.scad`)
   - 파라메트릭 OpenSCAD 원본. 스탠드오프·버튼/OLED/USB/LED 구멍·공차 변수. STL은 이 환경에 OpenSCAD가 없어 렌더하지 못했다.

## 2. 통신 프로토콜 (USB CDC, 줄 단위 JSON, `\n` 종료)

디바이스 → 호스트:

```json
{"event":"ready","fw":"0.1.0","board":"pico"}
{"event":"button","button":"rec"}
{"event":"button","button":"scene"}
```

호스트 → 디바이스 (상태/하트비트, 초당 약 1회):

```json
{"cmd":"state","obs":true,"recording":false,"scene":"Scene 1","time":0}
{"cmd":"state","obs":false}
```

- `obs`: 브리지가 OBS와 연결되어 있는지. `false`면 디바이스는 OBS 오프라인을 표시.
- `recording`: OBS의 실제 녹화 상태(`RecordStateChanged`/`GetRecordStatus` 기반). LED 권한은 이 값에만 있다.
- `scene`: 현재 프로그램 장면 이름. `time`: 녹화 경과 초.
- 디바이스는 마지막 상태 수신 후 5초 안에 유효한 라인이 없으면 "링크 두절"로 간주한다.

## 3. 디바운스·중복 명령·동기화

- **버튼 바운스**: 펌웨어에서 40ms 안정화 후 눌림 엣지 1회만 이벤트 전송. 물리 바운스로 인한 다중 토글 차단.
- **중복 명령/상태 불일치**: LED와 OLED 녹화 표시를 오직 호스트의 권위 있는 상태(`recording`)로만 구동. 낙관적 로컬 점등을 하지 않으므로, 토글 유실·중복이 발생해도 다음 상태 동기화에서 실제 OBS 상태로 수렴한다.
- **상태 동기화**: 브리지는 OBS 이벤트를 구독하고, 추가로 주기적으로 녹화 상태/시간을 폴링해 디바이스로 푸시한다. 디바이스 부팅 후에도 브리지의 주기 상태 전송으로 화면이 채워진다.
- **연결 끊김**: 시리얼이 끊기면 브리지가 재연결 대기; OBS가 끊기면 `obs:false` 전송 후 재연결. 디바이스는 하트비트 타임아웃 시 OLED에 `NO LINK`/`OBS --`를, LED는 오류 점멸 패턴을 보인다(녹화 상태를 알 수 없으므로 고정 점등이 아님).

## 4. 디렉터리 구조

```
hardware/
  REQUIREMENTS.md  ARCHITECTURE.md  BOM.csv  WIRING.md  POWER.md
  README.md  VERIFICATION.md  platformio.ini
  firmware/shoot_controller/shoot_controller.ino
  host/obs_bridge.py  host/requirements.txt
  enclosure/case.scad
  preview/preview.html
```

## 5. 검증 경계

- 이 환경에서 실행 가능한 디지털 검사: Python 문법 컴파일(`py_compile`), 프리뷰 JS 구문 검사(`node --check`), 가능한 경우 PlatformIO 빌드 시도. 결과와 로그는 `VERIFICATION.md`.
- 실물/외부 의존성 검증(납땜·플래시·전류·포트 공차·실제 OBS 페어링·버튼/LED/OLED 물리 동작)은 미실시이며 인수 테스트 목록으로 남긴다.
