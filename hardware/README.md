# SHOOT 01 — USB OBS 촬영 컨트롤러

책상 위 작은 USB 유선 컨트롤러로 OBS Studio 녹화를 시작/중지하고 장면을 전환합니다. 빨간 LED와 OLED는 버튼이 아니라 **호스트 브리지가 전달한 OBS의 실제 녹화/연결 상태**를 표시합니다. 무선·배터리·상용전원 회로는 없고, Raspberry Pi Pico(RP2040, 무선 없는 변형)와 USB 저전압 부품만 씁니다.

> 상태: 디지털 설계·펌웨어·호스트 브리지·3D 미리보기·CAD 원본을 작성했습니다. **실물 제작·납땜·플래시·전류 측정·실제 OBS 연동은 이 환경에서 검증하지 않았습니다.** 실제 검증 기록과 명령 출력은 `VERIFICATION.md`를 참고하세요(검증 후 갱신). 원문 자리표시자 `{{MODEL_NAME}}`, `{{EFFORT}}`, `{{TASK_DIR}}`는 보존되어 있으며 `{{TASK_DIR}}`는 이 `hardware/` 폴더에 매핑됩니다.

## 파일

- `REQUIREMENTS.md` / `ARCHITECTURE.md` — 요구사항과 구조·프로토콜
- `BOM.csv` — 부품 목록과 공식 출처 링크, 고정 변형
- `WIRING.md` — Pico 핀↔부품 배선표/배선도
- `POWER.md` — USB 전류 예산과 근거
- `firmware/shoot_controller/shoot_controller.ino` — Pico 펌웨어
- `host/obs_bridge.py`, `host/requirements.txt` — PC↔OBS 브리지
- `enclosure/case.scad` — 파라메트릭 케이스 원본(OpenSCAD). STL은 미렌더링.
- `preview/preview.html` — 브라우저 3D 조립/분해·동작 **시뮬레이션**(실제 USB/OBS 제어 아님)
- `platformio.ini` — 펌웨어 재현 빌드 설정

## 조립 (브레드보드 프로토타입)

1. `BOM.csv`의 부품을 준비합니다. 보드는 **Raspberry Pi Pico (RP2040, 무선 없는 것)**로 고정합니다(Pico W 아님).
2. `WIRING.md` 배선표대로 연결합니다:
   - OLED SDA→GP4(물리6), SCL→GP5(물리7), VCC→3V3(36), GND→GND.
   - REC 버튼: GP13(17)↔GND(18). SCENE 버튼: GP14(19)↔GND.
   - LED: GP15(20)→220Ω→LED 애노드, 캐소드→GND.
3. 데이터 전송 가능한 micro-USB 케이블로 Pico를 호스트 PC에 연결합니다(충전 전용 케이블 아님).
4. 케이스는 `enclosure/case.scad`를 OpenSCAD로 열어 치수를 실제 부품에 맞춘 뒤 렌더/출력합니다. **제작 전 실제 모듈 치수·구멍 위치를 데이터시트/실측과 대조하세요.** 이 저장소에는 렌더된 STL이 없습니다.

## 펌웨어 빌드/플래시

### PlatformIO (재현 빌드 설정 포함)

```sh
cd hardware
pio run                 # 빌드
pio run -t upload       # Pico를 부트셀렉트(BOOTSEL) 모드로 연결 후 업로드 (실물 필요)
```

### Arduino IDE

1. Raspberry Pi Pico/RP2040 보드 지원을 설치하고 보드를 **Raspberry Pi Pico**로 선택.
2. 라이브러리 관리자에서 `Adafruit GFX Library`, `Adafruit SSD1306` 설치.
3. `firmware/shoot_controller/shoot_controller.ino`를 열고 업로드.

> 이 환경에는 `arduino-cli`가 없습니다. PlatformIO(`pio`)로 빌드 검증을 시도한 결과는 `VERIFICATION.md`에 실제 출력으로 기록합니다. 플래시 성공·실물 동작은 실물 인수 테스트 항목입니다.

## 호스트 브리지 실행

OBS Studio에서 **도구 → websocket 서버 설정**으로 obs-websocket(v5, 기본 포트 4455)을 활성화하고 비밀번호를 설정합니다. 그 뒤:

```sh
cd hardware
python3 -m pip install -r host/requirements.txt

export OBS_HOST=127.0.0.1
export OBS_PORT=4455
export OBS_PASSWORD="당신의-OBS-웹소켓-비밀번호"   # 파일에 저장하지 말 것
# export SHOOT_PORT=/dev/cu.usbmodem...  # 자동 감지가 안 되면 지정

python3 host/obs_bridge.py
```

- 브리지는 Pico 시리얼 포트를 자동 감지하고, OBS에 연결되면 상태(녹화 여부·장면·시간·연결)를 초당 약 1회 디바이스로 보냅니다.
- REC 버튼은 OBS 녹화를 토글하고, SCENE 버튼은 장면 목록의 다음 장면으로 전환합니다.
- OBS/시리얼이 끊기면 디바이스 OLED에 `OBS OFF`/`NO LINK`, LED는 오류 점멸이 됩니다(녹화 상태를 알 수 없을 때 함부로 켜지지 않음). 복구 시 자동 재연결·상태 재동기화합니다.
- 비밀번호를 소스나 문서에 하드코딩하지 마세요.

## 3D 미리보기

`preview/preview.html`을 최신 WebGL 브라우저에서 엽니다(three.js CDN 필요). 드래그 회전·휠 확대, 시점 프리셋, 케이스 열기, 조립/분해 타임라인(0–12초), 모의 REC·장면 전환·연결 끊김/복구를 체험할 수 있습니다. **이것은 시뮬레이션이며 실제 USB/OBS를 제어하지 않습니다.**

## 남은 실물 검증

`VERIFICATION.md`의 "실물 인수 테스트" 목록(납땜·통전·전류·포트 공차·플래시·실제 OBS 페어링·버튼/LED/OLED 물리 동작·재연결)을 참고하세요.
