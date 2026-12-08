# VERIFICATION.md — SHOOT 01 검증 기록

이 문서는 이 실행 환경에서 **실제로 실행한 검사**와 그 출력, 그리고 하드웨어 없이는 확인할 수 없는 항목을 구분해 기록한다. 하지 않은 검증을 통과로 적지 않는다.

## 1. 검증 환경

| 도구 | 상태 | 버전 / 경로 |
| --- | --- | --- |
| OS | macOS (darwin), 작업 폴더 `/Users/hjshin/work/Crux Alpha` | — |
| Node.js | 사용 가능 | `v26.11.1` (`/opt/homebrew/bin/node`) |
| Python | 사용 가능 | `3.9.6` (`/usr/bin/python3`) |
| PlatformIO Core | 사용 가능 | `6.2.0` (`/opt/homebrew/bin/pio`) |
| arduino-cli | **없음** | 펌웨어 Arduino IDE 빌드는 이 환경에서 미실시 |
| OpenSCAD | **없음** | `case.scad` → STL 렌더 미실시(STL 파일 없음) |

## 2. 실행한 디지털 검사

### 2.1 호스트 브리지 Python 문법 컴파일 — 통과

명령:

```sh
cd hardware && python3 -m py_compile host/obs_bridge.py
```

실제 출력/결과:

```
PY_COMPILE_OK obs_bridge.py   (종료 코드 0)
```

비고: `py_compile`은 문법만 검사한다. 런타임 의존성인 `pyserial`, `obs-websocket-py`가 이 환경에 설치되어 있지 않을 수 있으며, 그 경우 브리지 실행 시 설치 안내 메시지를 내고 종료하도록 구현되어 있다. **실제 시리얼 장치·OBS Studio와의 연동은 실행하지 않았다.**

### 2.2 3D 미리보기 JS 구문 검사 — 통과

`preview/preview.html`에서 importmap JSON과 `src` 스크립트를 제외한 인라인 ES 모듈을 추출해 `node --check`로 파싱만 검사(브라우저/three 런타임 코드는 node에서 실행하지 않음).

```
extracted module bytes: 11789
PREVIEW_JS_SYNTAX_OK    (node --check 종료 코드 0)
```

비고: 구문 오류가 없음을 확인한 것이지, 실제 브라우저 렌더·WebGL·60fps·터치/드래그 동작을 측정한 것은 아니다. 그것들은 미검증이다.

### 2.3 펌웨어 PlatformIO 빌드 — 성공 (실제 빌드 로그)

명령:

```sh
cd hardware && pio run
```

첫 시도는 `src_dir`를 `[env:pico]` 섹션에 잘못 두어 `Warning! Ignore unknown configuration option 'src_dir'` 와 함께 기본 `src/`에 소스가 없다는
`Error: Nothing to build. Please put your source code files to the '.../hardware/src' folder` 로 실패했다.
`src_dir`를 최상위 `[platformio]` 섹션으로 옮기고(`platformio.ini` 수정) 재빌드해 **성공**했다.

재빌드 실제 출력(발췌):

```
PLATFORM: Raspberry Pi RP2040 (1.20.0) > Raspberry Pi Pico
HARDWARE: RP2040 133MHz, 264KB RAM, 2MB Flash
PACKAGES: framework-arduino-mbed @ 4.6.0, tool-rp2040tools @ 1.0.2,
          toolchain-gccarmnoneeabi @ 1.90201.191206 (9.2.1)
Library Manager: Adafruit GFX Library@1.13.0, Adafruit BusIO@1.17.4,
                 Adafruit SSD1306@2.5.18
Dependency Graph
|-- Adafruit GFX Library @ 1.13.0
|-- Adafruit SSD1306 @ 2.5.18
Compiling .pio/build/pico/src/shoot_controller.ino.cpp.o
Linking .pio/build/pico/firmware.elf
Generating UF2 image
elf2uf2 ".pio/build/pico/firmware.elf" ".pio/build/pico/firmware.uf2"
Checking size .pio/build/pico/firmware.elf
RAM:   [==        ]  15.4% (used 41676 bytes from 270336 bytes)
========================= [SUCCESS] Took 15.36 seconds =========================
```

생성된 산출물(실제 파일 크기):

```
hardware/.pio/build/pico/firmware.uf2   183296 bytes
hardware/.pio/build/pico/firmware.bin    91456 bytes
hardware/.pio/build/pico/firmware.elf   526920 bytes
```

ELF에 이 프로젝트 심볼과 문자열이 포함됨을 `nm`/`strings`로 확인했다:

```
0x10000be0 T _Z10handleLineRKN7arduino6StringE
0x10000920 T _Z12buttonUpdateR6Button
0x10000cb4 T _Z13renderDisplayb
0x1000096c T _Z9sendEventPKc
strings: "SHOOT 01", "NO LINK", "recording"
```

비고/한계:

- 빌드는 호스트( macOS, arm64/homebrew `pio` 6.2.0)에서 실제로 성공했다. 로그의 Flash 퍼센트 표시가 비정상적으로 작게(0.2%/4174 bytes) 찍혔으나, 이는 사이즈 리포터 파싱 문제로 보이며 실제 `firmware.elf`(526KB)·`uf2`(183KB)와 위 심볼이 포함된 객체가 링크된 것을 확인해 빌드 자체는 유효하다.
- 이것은 **컴파일/링크 검증**이지 실제 보드 플래시·부팅·USB CDC·버튼/LED/OLED 물리 동작·실제 OBS 연동 검증이 아니다(아래 미검증 목록 참고).
- `arduino-cli`는 없으므로 Arduino IDE 경로의 검증은 미실시다(PlatformIO 빌드로 소스 컴파일은 검증됨).
- 첫 빌드 시 플랫폼/툴체인/라이브러리를 네트워크로 내려받았고, 일부 미러(`sin1.contabostorage.com`) DNS 오류 후 다른 미러로 재시도되어 설치되었다. 재현 빌드는 캐시된 패키지로 동작한다.

## 3. 의도적으로 하지 않은 것 / 미검증

다음은 이 환경에 실물 하드웨어·OBS·제작 도구가 없어 **검증하지 않았으며**, 했다고 꾸미지 않는다:

- 실제 납땜·브레드보드/기판 조립, 부품 발주·수령·치수 실측.
- Pico로의 펌웨어 플래시(BOOTSEL 업로드)와 부팅·USB CDC 열거.
- 실제 소비 전류·VBUS 전압 강하·돌입 전류 측정(`POWER.md`는 데이터시트 기반 종이 예산).
- 포트·버튼·OLED·스탠드오프·나사 구멍의 기계 공차와 간섭 실측. `case.scad`는 파라메트릭 원본이지만 OpenSCAD 미설치로 STL 렌더/간섭 렌더 검사를 하지 못했고, 구멍 간격 등 치수 가정은 데이터시트/실측으로 반드시 확인이 필요하다.
- 실제 OBS Studio(v5 websocket) 페어링, 녹화 시작/중지, 장면 전환, 녹화 상태·시간 동기화, 연결 끊김/재연결.
- 버튼 디바운스, LED가 실제 OBS 녹화 상태를 반영하는지, OLED 표시, 하트비트 타임아웃 동작의 물리 확인.
- 60fps 등 프리뷰/그래픽 성능 실측.

`preview/preview.html`은 시뮬레이션이며 실제 USB/OBS를 제어하지 않는다. LED·OLED·REC·장면·연결 끊김은 브라우저 내 연출이다.

## 4. 실물 인수 테스트 목록 (하드웨어 제작 후)

1. 부품 확인: Pico가 무선 없는 기본 변형인지, OLED가 SSD1306 I2C(0x3C)인지, 버튼·LED·저항·케이블이 BOM과 일치하는지.
2. 육안/도통: `WIRING.md` 배선표대로 결선, LED 극성·저항 위치, 버튼이 GP13/GP14↔GND에 연결됐는지, OLED VCC가 3.3V와 호환되는지.
3. 전원: USB 데이터 케이블 연결 후 발열·단락 없음, USB 전류계로 대기/녹화 모드 전류가 `POWER.md` 예산 범위인지 확인.
4. 플래시: BOOTSEL 모드로 Pico 연결, `pio run -t upload`(또는 Arduino IDE) 성공, 시리얼 포트에서 `{"event":"ready",...}` 수신.
5. 브리지: `pip install -r host/requirements.txt`, OBS websocket v5 활성화 후 `python3 host/obs_bridge.py` 실행, 시리얼 자동 감지와 OBS 연결 로그 확인.
6. REC 버튼: OBS 녹화가 시작/중지되고, LED가 버튼이 아닌 **OBS 실제 녹화 상태**에 따라 켜짐/꺼짐, OLED 시간이 녹화 중에만 증가.
7. SCENE 버튼: OBS 현재 프로그램 장면이 다음 장면으로 전환되고 OLED 장면명과 일치.
8. 연결 끊김: USB 또는 OBS 연결을 끊으면 OLED에 `NO LINK`/`OBS OFF`, LED가 오류 점멸(녹화 상태 모호 시 고정 점등 아님). 복구 후 자동 재연결·상태 재동기화.
9. 디바운스/중복: 버튼을 한 번만 눌렀을 때 이벤트 1회, 바운스로 인한 다중 토글 없음.
10. 케이스: `case.scad`를 실제 치수에 맞춰 수정·렌더·출력 후 포트·버튼·OLED·나사·공차·간섭 확인.

## 5. 자리표시자 / 출처

- 원문 자리표시자 `{{MODEL_NAME}}`, `{{EFFORT}}`, `{{TASK_DIR}}`는 치환하지 않고 보존한다. `{{TASK_DIR}}`는 이 `hardware/` 폴더에 매핑된다. 기반 모델/effort는 세션에 공개되지 않아 임의 값으로 채우지 않는다.
- 공통 원문은 저장소 루트의 `ORIGINAL_PROMPTS.txt`에 원본 그대로 보존되며, SHA-256 `5f6906ef5ae29d766ed468b3dc690bb5510220a62d13be1bd19056536ddc7794`로 무결성을 확인했다.
- 부품/핀맵/치수 근거 공식 출처는 `BOM.csv`, `WIRING.md`, `POWER.md`에 링크로 수록했다.
