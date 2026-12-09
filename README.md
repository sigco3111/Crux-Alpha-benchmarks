# Crux Alpha Benchmarks | 크럭스 알파 벤치마크

> **상태: 5개 과제 모두 산출물 완성·디지털 검증 통과.** 파일 존재, JS/Python 구문 검사, 펌웨어 실제 빌드, 소설 분량/완결, 원문 해시를 확인했습니다. 2026-12-09 마무리 라운드에서 Pages 배포본의 데스크톱 브라우저 렌더는 확인했고, 60fps 실측·모바일·미션 완주·실물 하드웨어·실제 OBS 연동 등은 미검증으로 아래에 명시합니다.
> 이 저장소는 공통 원문을 보존하고, OpenCode에서 실행되는 Crux-alpha가 다섯 과제를 수행한 **별도 실행 기록**입니다. 공식 성능 순위나 통제 실험 점수가 아니며, 하지 않은 검증·실물 제작·성능 수치를 완료로 적지 않습니다.
> 원본 비교 기록: [sigco3111/instinct-benchmarks](https://github.com/sigco3111/instinct-benchmarks) (Instinct 실행). 이 저장소는 그 복제가 아니라 같은 원문에 대한 별개 실행입니다.
>
> **배포: [GitHub Pages](https://sigco3111.github.io/Crux-Alpha-benchmarks/)** — 랜딩 페이지(`index.html`)에서 다섯 과제 결과물을 브라우저에서 바로 열어볼 수 있습니다. 2026-12-09 마무리 라운드에서 Pages 배포와 브라우저 렌더 확인, 실행 스크린샷을 추가했습니다.

## 비교 기록

| 항목 | 이 저장소 |
| --- | --- |
| 실행 주체 | Crux-alpha (AI 에이전트), OpenCode 하네스, macOS |
| 노출된 모델 식별자 | `stealth/crux-alpha:free` (provider `opencodex`, 전체 ID `command-code/stealth-crux-alpha:free`) |
| 기반 상위 모델명·effort | 세션에 공개되지 않아 미지정. 임의 추정·치환하지 않고 자리표시자로 보존 |
| 과제 출처 | 유튜버 코드팩토리 메타프롬프트 (사용자 제공, 원본 영상 링크 미확인) |
| 공통 입력 | [`ORIGINAL_PROMPTS.txt`](ORIGINAL_PROMPTS.txt) — 원본 저장소에서 받은 사본, 수정 없음 |
| 원문 무결성 | SHA-256 `5f6906ef5ae29d766ed468b3dc690bb5510220a62d13be1bd19056536ddc7794` (9,197바이트, 92줄), 2026-12-09 `main` 기준, 검증일 2026-12-09 재확인 일치 |
| 실행일 | 2026-12-09 |
| 시간·비용 제한 | 사용자가 별도 설정하지 않음 |
| 실행 성격 | 단일 시도·동일 시간 제한 실험이 아님. 5개 병렬 보조 워커를 시도했으나 소설 1개를 제외한 4개 세션이 "보고 없이 완료"되며 파일을 남기지 않아(빈 종료), 해당 과제(궁전·한강시·소개·하드웨어)는 리드가 직접 인수해 처음부터 구현했고 하드웨어는 빌드 설정 오류 1회 수정 후 재빌드했음. 수정 라운드·재실행이 포함됨 |

다른 실행과 비교할 때는 **원문 해시, 지정 모델·effort, 실행 날짜, 시간/비용 제한, 사용 조건, 수정 라운드, 검증 환경**을 함께 기록해야 동등 조건인지 판단할 수 있습니다. 값이 없는 항목은 점수나 "완료"로 채우지 않습니다.

**메타프롬프트 출처: 유튜버 코드팩토리.** 원문은 맞춤법과 자리표시자(`{{MODEL_NAME}}`, `{{EFFORT}}`, `{{TASK_DIR}}`)를 고치지 않고 [`ORIGINAL_PROMPTS.txt`](ORIGINAL_PROMPTS.txt)에 그대로 보존합니다(바이트 동일, 위 해시). 이 리드미에 원문 전체를 중복 수록하지 않는 것은 단일 사본을 유지해 복사·편집 중 원문이 어긋나는 것을 막기 위해서입니다.

## 결과물

| # | 과제 | 파일 | 상태 / 증거 |
| --- | --- | --- | --- |
| 1 | 경복궁 근정전 브릭 모션 | [`palace.html`](palace.html) | 단일 HTML(25.2KB), three.js 0.170.0 CDN. 2단 월대·돌난간·중층 팔작지붕(곡선 처마/추녀 솟음)·단청·정면/측면 5칸·품계석 두 줄·인왕산 실루엣, 파트(월대/기둥·창호/공포/지붕/마당)별 브릭을 코드가 실제 집계. 32초 타임라인(바운딩박스+치수 카운트업·층별 분해/재조립, 와이어프레임+결합부 하이라이트, 모노톤/지시선+브릭 수, 기둥 경고→보강→0✓, 인벤토리 격자, 하단 통계 6칸), 슬라이더 임의 탐색. 인라인 모듈 `node --check` 통과, DOM ID 참조 누락 없음. **고정 아이소메트릭 뷰 안 강조/보강 연출이며 카메라 푸시인 클로즈업은 넣지 않음(고정 카메라 요구와 절충). 실제 브라우저 렌더·60fps 미검증, 표시 치수는 코드 경계상자 기반 관례값으로 실측 도면 아님** |
| 2 | 한강시 3인칭 게임 | [`hangang-city.html`](hangang-city.html) | 단일 HTML(34.6KB), three.js 0.170.0 CDN. 걷기/달리기/점프·F 승하차, 아케이드 주행·드리프트·충돌, 신호 대기 AI 차량·보행자, 미션 3종(배달/추격 따돌리기/옥상 체크포인트 레이스), 수배 1~3·순찰차 추적·은신 하락, 미니맵·속도계·180초 낮/노을/밤·가로등/네온. 인스턴스드 메시·거리 컬링. `node --check` 통과, DOM ID 무결성 확인. **브라우저 수동 플레이·미션 전체 완주·60fps 미검증, 폭력 묘사 없음** |
| 3 | 모델 소개 스크롤 페이지 | [`model-intro.html`](model-intro.html) | 단일 HTML(17.6KB), three.js CDN + 네이티브 스크롤 스크러빙(허용된 라이브러리 중 GSAP은 이 실행에서 사용하지 않고 three.js만으로 구현). 하나의 입자 구름이 6장면으로 모핑, 두 테마·액센트 1색·세리프/모노, 로컬 전송 없는 코딩 UI·질문 폼, `prefers-reduced-motion`·모바일 픽셀비/입자 수 조정. `node --check` 통과, `{{MODEL_NAME}}` 7곳·`{{EFFORT}}` 2곳 자리표시자 보존, DOM ID 무결성. **실제 브라우저/모바일 렌더·성능 미검증, 1M은 연출 개념값이며 실제 지원 한도/점수 아님** |
| 4 | 을지로 인쇄소 단편 | [`novel.md`](novel.md) · [읽기용 `novel.html`](novel.html) | `거꾸로 읽는 밤`, 제목+구성+5장면, **11,753자**(코드포인트, 원고지 약 58–60매 근사), 마지막이 인쇄된 한 장으로 종결. 3인칭 제한 시점·활판 손감각·정체 모호성·적은 대사·계절/골목 소리·행동과 사물로 슬픔 표현. 자리표시자/TODO 없음. `novel.html`은 원고에서 기계 생성(63블록, 마크다운 잔재 없음) |
| 5 | USB OBS 촬영 컨트롤러 | [`hardware/`](hardware/) | 펌웨어(`shoot_controller.ino`)·호스트 브리지(`obs_bridge.py`)·BOM·배선표·전원 예산·파라메트릭 CAD 원본(`case.scad`)·3D 시뮬레이션(`preview/`)·문서. **펌웨어 PlatformIO 실제 빌드 성공**(`firmware.uf2/bin/elf` 생성, ELF 심볼/문자열 확인), `py_compile`·프리뷰 `node --check` 통과. 자리표시자 `{{TASK_DIR}}`=hardware 매핑, `{{MODEL_NAME}}`/`{{EFFORT}}` 보존. **실물 제작·플래시·전류·포트 공차·실제 OBS 연동·STL 렌더 미검증** |

과제 5의 원문 제약을 그대로 적용했습니다. 작업은 `hardware/` 폴더(=`{{TASK_DIR}}` 매핑) 안에서만 하고 다른 과제 파일에 접근하지 않았으며, 부품 구매·발주·유료 생성·외부 배포·git 커밋을 하지 않았고 실물 제작/테스트를 했다고 꾸미지 않습니다.

## 실행 방법

### 웹 과제 (1·2·3·4)

각 HTML을 최신 WebGL 지원 브라우저에서 직접 열거나, 저장소 루트에서 정적 서버를 띄웁니다:

```sh
python3 -m http.server 8000 --bind 127.0.0.1
```

- `http://127.0.0.1:8000/palace.html`, `/hangang-city.html`, `/model-intro.html`, `/novel.html`.
- Three.js는 CDN(unpkg `three@0.170.0`)에서 읽으므로 인터넷 연결이 필요합니다. 별도 계정·API 키 없음.
- 궁전: 하단 슬라이더로 0–32초 임의 프레임 탐색, 재생/일시정지.
- 한강시 조작: WASD 이동·Shift 달리기·Space 점프·마우스 드래그 시점, F 승하차, E 비콘 상호작용, R 시작점 복귀. 차량은 W/S 가속·후진, A/D 조향, Space 드리프트.

### 과제 4 소설

[`novel.html`](novel.html)은 브라우저 읽기용, 원고는 [`novel.md`](novel.md). 제목·5장면 구성·분량은 원고 상단과 이 리드미 검증 섹션에 적혀 있습니다(소설은 별도 VERIFICATION 파일을 만들지 않음).

### 과제 5 하드웨어

조립·플래시·브리지 실행은 [`hardware/README.md`](hardware/README.md), 검증 로그와 미검증/실물 인수 테스트는 [`hardware/VERIFICATION.md`](hardware/VERIFICATION.md)를 참고. 요약:

```sh
cd hardware
python3 -m py_compile host/obs_bridge.py     # 문법 검사 (통과)
pio run                                      # 펌웨어 빌드 (이 환경에서 성공 확인)
python3 -m pip install -r host/requirements.txt
export OBS_PASSWORD="..."                    # 비밀번호는 환경변수로만, 파일에 저장 금지
python3 host/obs_bridge.py                   # 실제 실행은 Pico+OBS 필요(미검증)
```

`hardware/preview/preview.html`은 브라우저 3D 시뮬레이션이며 실제 USB/OBS를 제어하지 않습니다.

## 화면

2026-12-09 마무리 라운드에서 배포된 GitHub Pages 빌드를 데스크톱 Chrome(1920×1080)으로 열어 직접 캡처한 화면입니다.

### 랜딩 페이지

![랜딩 페이지](shots/index-final.png)

### 01. 근정전

![근정전 브릭 모션 최종 화면](shots/palace-final.png)

32초 타임라인을 끝까지 진행한 최종 통계 화면입니다. 하단 집계는 BRICK 5,194 · STAGE 6 · PART 5 · 생성 45ms · ERROR 0 · WARN 0으로 표시됩니다. 치수는 코드 모델의 경계상자 기반이며 실제 궁궐 실측 도면 수치가 아니고, 연결부 보강 경고는 디지털 조립 연출이지 구조 강도 검사가 아닙니다.

### 02. 한강시

![한강시 게임 실행 화면](shots/hangang-city-final.png)

초기 스폰에서 플레이어와 HUD(미니맵·속도계·안내 문구)가 가림 없이 보이는 것을 확인했습니다. 이동·차량·미션 등 조작 플레이와 미션 완주는 이번 마무리에서 검증하지 않았습니다(미검증).

### 03. 모델 소개 스크롤 페이지

![모델 소개 페이지 히어로](shots/model-intro-final.png)

![두 번째 스크롤 장면](shots/model-intro-scene2.png)

히어로(입자 구름이 `{{MODEL_NAME}}` 문자로 모이는 장면)와 스크롤을 내린 두 번째 장면(사고 트리 입자 + 로컬 미니 UI)을 확인했습니다. 모델 표기는 원문 자리표시자 `{{MODEL_NAME}}`을 그대로 둔 것이며, 1M은 원문이 요구하는 연출 개념값으로 실제 지원 한도나 점수가 아닙니다.

### 04. 소설

![소설 읽기 화면](shots/novel-final.png)

[읽기용 페이지](novel.html)의 구성·본문 렌더를 확인했습니다. 원고는 [`novel.md`](novel.md)(11,753자)이며, 이 HTML은 원고에서 기계 생성되었습니다.

### 05. USB OBS 촬영 컨트롤러

![컨트롤러 3D 미리보기 대기 상태](shots/controller-preview.png)

![REC 모의 동작 화면](shots/controller-rec.png)

[3D 미리보기](hardware/preview/preview.html)에서 REC 버튼을 눌러 상태 표시(연결됨 → REC), 빨간 표시등, 경과 시간 카운트가 바뀌는 것을 확인했습니다. 어디까지나 시뮬레이션이며 실제 USB/OBS를 제어하지 않습니다.

## 검증과 한계

이 실행에서 **실제로 실행한 디지털 검사**(상세 로그는 [`hardware/VERIFICATION.md`](hardware/VERIFICATION.md)):

**마무리 라운드 추가 검증 (2026-12-09, 별도 에이전트가 배포본으로 확인):** GitHub Pages 배포본을 데스크톱 Chrome 1920×1080에서 열어 ① 궁전 타임라인 재생·슬라이더 임의 시점 이동·32초 최종 통계 화면, ② 한강시 초기 스폰 렌더·HUD, ③ 소개 페이지 히어로와 두 번째 스크롤 장면, ④ 소설 읽기 페이지, ⑤ 컨트롤러 3D 미리보기의 REC 모의 동작(상태·표시등·타이머 변화)을 확인했고, 여섯 페이지 모두 브라우저 콘솔 오류가 없었습니다. 스크린샷은 위 "화면" 섹션과 [`shots/`](shots/)에 있습니다. 60fps 실측, 모바일 터치, 한강시 미션 완주·조작 플레이, 하드웨어 실물 제작·플래시·실제 OBS 연동은 여전히 미검증입니다.

- **원문 무결성**: `ORIGINAL_PROMPTS.txt` SHA-256이 원본 기록값 `5f6906ef…c7794`와 일치.
- **JS 구문 검사**: `palace.html`, `hangang-city.html`, `model-intro.html`, `hardware/preview/preview.html`의 인라인 ES 모듈을 추출해 `node --check`(Node v26.11.1) 통과. 브라우저/three 런타임 코드는 node에서 실행하지 않고 파싱만 검사. 각 파일의 DOM ID 참조 누락도 정적 스캔으로 없음을 확인.
- **Python**: `hardware/host/obs_bridge.py`가 `python3 -m py_compile`(Python 3.9.6) 통과.
- **펌웨어 빌드**: `cd hardware && pio run`(PlatformIO Core 6.2.0, raspberrypi 플랫폼 1.20.0, Adafruit GFX 1.13.0 / SSD1306 2.5.18) **성공**. `firmware.uf2`(183,296B)·`firmware.bin`(91,456B)·`firmware.elf`(526,920B) 생성, ELF에 `handleLine`·`buttonUpdate`·`renderDisplay`·`sendEvent` 심볼과 `"SHOOT 01"`·`"NO LINK"`·`"recording"` 문자열 확인. 첫 빌드는 `src_dir` 섹션 오류로 실패→`[platformio]`로 수정 후 재성공.
- **소설**: 11,753자·5장면·인쇄된 한 장 종결·플레이스홀더/TODO 없음을 스크립트로 확인하고 `novel.html` 생성.
- **궁전 집계**: 브릭 수·파트 수·생성시간은 코드가 생성 모델로부터 실제로 계산(`totalBricks += n`, `performance.now()` 측정)하며, 원본 결과의 고정 수치(예: 4,761개)를 복사하지 않음(해당 문자열 없음 확인).

**하지 않은 검증 / 미검증** (했다고 꾸미지 않음):

- 웹 과제 1·2·3의 실제 브라우저 렌더·WebGL·60fps 실측·모바일 터치, 한강시 미션 전체 수동 완주·AI/충돌 런타임 동작, 궁전 타임라인 시각적 정합. `node --check`는 구문 오류만 거르고 런타임/화면을 보증하지 않는다. 궁전 17–23초 "클로즈업"은 고정 아이소메트릭 뷰 안 기둥 강조·보강 연출로 구현했고 카메라 푸시인은 넣지 않았다(고정 카메라 요구와의 절충).
- 소설의 원고지 정확 매수는 글자 수 기반 근사(약 58–60매)이며 정확한 칸 채움이 아님.
- 하드웨어: 실물 납땜·조립·플래시·USB CDC 열거·전류/전압·포트/기계 공차, 실제 OBS websocket 페어링·녹화/장면/시간 동기화·재연결, 버튼/LED/OLED 물리 동작. OpenSCAD 미설치로 `case.scad`의 STL 렌더/간섭 렌더 미실시(STL 없음). `preview.html`은 시뮬레이션.
- `{{MODEL_NAME}}`, `{{EFFORT}}`, `{{TASK_DIR}}`는 원문 자리표시자로 보존. 기반 모델/effort가 공개되지 않아 실제 값으로 치환하지 않았고, 성능 수치·벤치마크 점수·실측 fps를 지어내지 않았습니다.

## 원문과 출처

- 공통 원문: [`ORIGINAL_PROMPTS.txt`](ORIGINAL_PROMPTS.txt) — 맞춤법·자리표시자 포함 원본 그대로(수정 없음).
- 받은 곳: `https://raw.githubusercontent.com/sigco3111/instinct-benchmarks/main/ORIGINAL_PROMPTS.txt`
- 원본 저장소: https://github.com/sigco3111/instinct-benchmarks (Instinct 실행 기록). 과제 원문 출처는 유튜버 코드팩토리(사용자 제공, 원본 영상 링크 미확인).
- 무결성: SHA-256 `5f6906ef5ae29d766ed468b3dc690bb5510220a62d13be1bd19056536ddc7794` (9,197 bytes, 92 lines). 이 해시는 받은 파일 전체(앞부분 안내 헤더 포함)에 대한 값이며, 과제 본문만 별도 해시하면 달라지므로 비교 시 이 다운로드 파일 전체를 기준으로 합니다.
