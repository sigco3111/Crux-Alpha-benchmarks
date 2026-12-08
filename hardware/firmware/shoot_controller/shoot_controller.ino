/*
 * SHOOT 01 - USB OBS recording controller firmware
 * Board: Raspberry Pi Pico (RP2040, no wireless variant)
 *
 * USB CDC line-delimited JSON protocol (see ARCHITECTURE.md).
 * The red LED reflects the ACTUAL OBS recording state as reported by the
 * host bridge; it is never lit optimistically from a local button press.
 *
 * Placeholders {{MODEL_NAME}} / {{EFFORT}} / {{TASK_DIR}} are intentionally
 * NOT substituted; the base model/effort were not provided by the harness.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- Pins (see WIRING.md) ----
static const int PIN_BTN_REC   = 13;  // GP13, button to GND, internal pullup, active LOW
static const int PIN_BTN_SCENE = 14;  // GP14
static const int PIN_LED_REC   = 15;  // GP15 -> 220R -> LED -> GND
static const int PIN_SDA       = 4;   // I2C0
static const int PIN_SCL       = 5;

static const uint8_t OLED_ADDR   = 0x3C;
static const uint32_t DEBOUNCE_MS = 40;
static const uint32_t LINK_TIMEOUT_MS = 5000; // no valid state line -> link down
static const uint32_t HEARTBEAT_BLINK_MS = 250;

Adafruit_SSD1306 display(128, 64, &Wire, -1);

// ---- Debounced button ----
struct Button {
  int pin;
  int lastReading;
  int stableState;       // HIGH = released (pullup), LOW = pressed
  uint32_t lastChangeMs;
  bool pressedEvent;     // latched one-shot, consumed by loop
};

Button btnRec, btnScene;

void buttonInit(Button &b, int pin) {
  b.pin = pin;
  pinMode(pin, INPUT_PULLUP);
  b.lastReading = HIGH;
  b.stableState = HIGH;
  b.lastChangeMs = millis();
  b.pressedEvent = false;
}

// Call frequently. Latches a single pressed event on the HIGH->LOW edge
// after DEBOUNCE_MS stable readings.
void buttonUpdate(Button &b) {
  int reading = digitalRead(b.pin);
  uint32_t now = millis();
  if (reading != b.lastReading) {
    b.lastChangeMs = now;
    b.lastReading = reading;
  }
  if ((now - b.lastChangeMs) >= DEBOUNCE_MS) {
    if (reading != b.stableState) {
      int prev = b.stableState;
      b.stableState = reading;
      if (prev == HIGH && b.stableState == LOW) {
        b.pressedEvent = true; // physical press edge only
      }
    }
  }
}

bool consumePressed(Button &b) {
  bool e = b.pressedEvent;
  b.pressedEvent = false;
  return e;
}

// ---- Device / link / OBS state (authoritative values come from host) ----
bool     hostObsConnected = false; // obs websocket reachable
bool     recording        = false; // actual OBS recording state
bool     haveState        = false; // any valid state line received
char     sceneName[33]    = "-";
uint32_t recSeconds       = 0;
uint32_t lastStateMs      = 0;

void sendJson(const String &s) {
  Serial.println(s); // USB CDC, newline terminated
}

void sendEvent(const char *button) {
  String m = "{\"event\":\"button\",\"button\":\"";
  m += button;
  m += "\"}";
  sendJson(m);
}

// Minimal extraction of a string field from a flat JSON object line.
// Avoids a heavy JSON dependency; the host sends simple flat objects.
bool jsonString(const String &line, const char *key, char *out, size_t outLen) {
  String pat = String("\"") + key + "\":\"";
  int start = line.indexOf(pat);
  if (start < 0) return false;
  start += pat.length();
  int end = line.indexOf('"', start);
  if (end < 0) return false;
  size_t n = (size_t)(end - start);
  if (n >= outLen) n = outLen - 1;
  line.substring(start, end).toCharArray(out, n + 1);
  return true;
}

// Minimal boolean/number field extraction.
bool jsonBool(const String &line, const char *key, bool &val) {
  String pat = String("\"") + key + "\":";
  int p = line.indexOf(pat);
  if (p < 0) return false;
  p += pat.length();
  while (p < (int)line.length() && (line[p] == ' ' || line[p] == '\t')) p++;
  if (line.substring(p, p + 4) == "true")  { val = true;  return true; }
  if (line.substring(p, p + 5) == "false") { val = false; return true; }
  return false;
}

bool jsonUInt(const String &line, const char *key, uint32_t &val) {
  String pat = String("\"") + key + "\":";
  int p = line.indexOf(pat);
  if (p < 0) return false;
  p += pat.length();
  while (p < (int)line.length() && (line[p] == ' ' || line[p] == '\t')) p++;
  if (p >= (int)line.length() || !isDigit(line[p])) return false;
  val = 0;
  while (p < (int)line.length() && isDigit(line[p])) {
    val = val * 10u + (uint32_t)(line[p] - '0');
    p++;
  }
  return true;
}

void handleLine(const String &line) {
  if (line.length() == 0) return;
  if (line.indexOf("\"cmd\":\"state\"") < 0 &&
      line.indexOf("\"cmd\": \"state\"") < 0) {
    return; // only state commands are accepted from host
  }
  lastStateMs = millis();
  haveState = true;

  bool obs = hostObsConnected;
  if (jsonBool(line, "obs", obs)) hostObsConnected = obs;

  bool rec = recording;
  if (jsonBool(line, "recording", rec)) recording = rec;

  jsonString(line, "scene", sceneName, sizeof(sceneName));
  jsonUInt(line, "time", recSeconds);
}

// ---- OLED rendering ----
void renderDisplay(bool linkUp) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("SHOOT 01"));

  display.setCursor(78, 0);
  if (!linkUp) {
    display.print(F("NO LINK"));
  } else if (!hostObsConnected) {
    display.print(F("OBS OFF"));
  } else {
    display.print(F("OBS OK"));
  }

  display.setCursor(0, 16);
  if (linkUp && hostObsConnected) {
    display.print(recording ? F("REC ") : F("STBY"));
    uint32_t h = recSeconds / 3600u;
    uint32_t m = (recSeconds % 3600u) / 60u;
    uint32_t s = recSeconds % 60u;
    char tbuf[16];
    snprintf(tbuf, sizeof(tbuf), "%02lu:%02lu:%02lu",
             (unsigned long)h, (unsigned long)m, (unsigned long)s);
    display.print(tbuf);
  } else if (!linkUp) {
    display.print(F("link lost"));
  } else {
    display.print(F("connect OBS..."));
  }

  display.setCursor(0, 32);
  display.print(F("SCN:"));
  display.print(sceneName);

  display.setCursor(0, 54);
  display.print(F("[REC] [SCENE]"));

  display.display();
}

void setup() {
  pinMode(PIN_LED_REC, OUTPUT);
  digitalWrite(PIN_LED_REC, LOW);

  buttonInit(btnRec, PIN_BTN_REC);
  buttonInit(btnScene, PIN_BTN_SCENE);

  Serial.begin(115200); // USB CDC; baud is nominal for native USB
  unsigned long t0 = millis();
  while (!Serial && (millis() - t0) < 1500) { /* wait briefly for CDC */ }

  // Default I2C0 pins on RP2040 are SDA=GP4 / SCL=GP5, matching WIRING.md.
  // Use begin() without custom pin muxing so it builds on both the official
  // Mbed core and the earlephilhower/arduino-pico core.
  (void)PIN_SDA; (void)PIN_SCL;
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    // OLED missing/wrong address: continue so USB/buttons still work;
    // LED error blink below signals the fault. Real hardware must verify.
    for (int i = 0; i < 6; i++) {
      digitalWrite(PIN_LED_REC, HIGH); delay(80);
      digitalWrite(PIN_LED_REC, LOW);  delay(80);
    }
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("SHOOT 01"));
    display.println(F("boot..."));
    display.display();
  }

  sendJson("{\"event\":\"ready\",\"fw\":\"0.1.0\",\"board\":\"pico\"}");
  lastStateMs = millis();
}

void loop() {
  buttonUpdate(btnRec);
  buttonUpdate(btnScene);

  if (consumePressed(btnRec))   sendEvent("rec");
  if (consumePressed(btnScene)) sendEvent("scene");

  // Read any complete newline-terminated lines from the host.
  static String rx;
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n') {
      handleLine(rx);
      rx = "";
    } else if (c != '\r') {
      if (rx.length() < 256) rx += c;
    }
  }

  uint32_t now = millis();
  bool linkUp = haveState && (now - lastStateMs) <= LINK_TIMEOUT_MS;

  // LED authority:
  //  - link up + OBS connected + recording -> solid ON (actual OBS state)
  //  - link up + not recording -> OFF
  //  - link/OBS down -> error blink (state unknown), never a fake "recording"
  if (linkUp && hostObsConnected) {
    digitalWrite(PIN_LED_REC, recording ? HIGH : LOW);
  } else {
    bool blink = ((now / HEARTBEAT_BLINK_MS) % 2u) == 0;
    digitalWrite(PIN_LED_REC, blink ? HIGH : LOW);
  }

  renderDisplay(linkUp);
  delay(20); // ~50 Hz UI/button scan; debounce is time based
}
