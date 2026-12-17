#define PIN_SERVO  D0  // Servo signal, change to suit the harness
#define PIN_HX_DT  D7  // HX711 DOUT on Grove RX
#define PIN_HX_SCK D6  // HX711 clock on Grove TX
#define PIN_BUTTON D1  // Expansion board button, active low
#define PIN_BUZZER A3  // Expansion board buzzer

#define FORCE_LIMIT_G 300
#define ANGLE_DOWN 90
#define ANGLE_UP 120
#define CAL_COUNTS_PER_G 0.0f  // Paste signed calibration here. Zero inhibits lifting with a cell.
#ifndef LOAD_CELL_FITTED
#define LOAD_CELL_FITTED 1    // Set to 0 for unloaded servo checks
#endif

// Install U8g2 by oliver. Select XIAO_ESP32S3 with USB CDC On Boot enabled.
#include <Arduino.h>
#include <esp_arduino_version.h>
#include <U8g2lib.h>
#include "Lift.h"

#if !ARDUINO_USB_CDC_ON_BOOT
#error Enable USB CDC On Boot to keep Serial off the HX711 pins
#endif

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
Lift lift;
float limitG = FORCE_LIMIT_G;
float force = NAN;
float scale = CAL_COUNTS_PER_G;
bool tared = false;
int remaining = 0;
float mass = 0, zero = 0;
int64_t sum = 0;
uint32_t lastSample = 0;

void beginAverage(float grams) {
  if (!LOAD_CELL_FITTED || lift.state != Lift::DOWN || remaining ||
      (grams && !tared)) return;
  mass = grams;
  remaining = 10;
  sum = 0;
  force = NAN;
  if (!mass) tared = false;
}

void readCell(uint32_t now) {
  if (now - lastSample > 350) force = NAN;
  if (now - lastSample < 10 || digitalRead(PIN_HX_DT)) return;
  // Adapted from common/Lift.h. Clock 25 selects A/128 and DOUT returns high.
  uint32_t bits = 0;
  noInterrupts();
  for (int i = 0; i < 25; ++i) {
    digitalWrite(PIN_HX_SCK, HIGH);
    delayMicroseconds(1);
    bits = (bits << 1) | digitalRead(PIN_HX_DT);
    digitalWrite(PIN_HX_SCK, LOW);
    delayMicroseconds(1);
  }
  interrupts();
  lastSample = now;
  int32_t raw = (int32_t)(bits << 7) >> 8;
  if (!(bits & 1) || labs(raw) >= 8388600) {
    force = NAN;
    remaining = 0;
    return;
  }
  if (remaining) {
    sum += raw;
    if (--remaining) return;
    float mean = sum / 10.0f;
    if (!mass) {
      zero = mean;
      tared = true;
      Serial.println("# tared");
    } else if (fabsf(mean - zero) >= 100) {
      scale = (mean - zero) / mass;
      Serial.printf("# CAL_COUNTS_PER_G %.6f\n", scale);
    } else {
      scale = 0;
      Serial.println("# insufficient calibration load");
    }
  }
  force = tared && scale ? (raw - zero) / scale : NAN;
}

bool safeToMove() {
  return !LOAD_CELL_FITTED || (isfinite(force) && fabsf(force) <= limitG);
}

// Separate LEDC timers for servo and buzzer on the S3.
void setupPwm() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttachChannel(PIN_SERVO, 50, 14, 0);
  ledcAttachChannel(PIN_BUZZER, 2200, 8, 2);
#else
  ledcSetup(0, 50, 14);
  ledcAttachPin(PIN_SERVO, 0);
  ledcSetup(2, 2200, 8);
  ledcAttachPin(PIN_BUZZER, 2);
#endif
}

void outputs(uint32_t now) {
  static bool stopped = false;
  static uint32_t beepStart;
  if (!stopped && lift.state == Lift::STOP) beepStart = now;
  stopped = lift.state == Lift::STOP;
  int buzz = stopped && now - beepStart < 200 ? 128 : 0;
  float us = 1500 + (lift.angle() - 90) * 10;
  int duty = lroundf(us * 16384 / 20000);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_SERVO, duty);
  ledcWrite(PIN_BUZZER, buzz);
#else
  ledcWrite(0, duty);
  ledcWrite(2, buzz);
#endif
}

void requestDown() {
  // Repeated reset requests under load must not produce further backoff steps.
  if (lift.state != Lift::STOP || !lift.travel || safeToMove()) lift.down();
}

void button(uint32_t now) {
  static bool previous, pressed, held;
  static uint32_t changed, start;
  bool low = !digitalRead(PIN_BUTTON);
  if (low != previous) {
    previous = low;
    changed = now;
  }
  if (now - changed < 25) return;
  if (low && !pressed) {
    start = now;
    held = false;
  } else if (low && !held && now - start > 1500) {
    held = true;
    beginAverage(0);
  } else if (!low && pressed && !held) {
    if (lift.state == Lift::DOWN || lift.state == Lift::LOWERING)
      lift.up(safeToMove());
    else requestDown();
  }
  pressed = low;
}

void command(const char *line) {
  if (!strcmp(line, "s")) lift.stop();
  else if (!strcmp(line, "d")) requestDown();
  else if (!strcmp(line, "u")) lift.up(safeToMove());
  else if (!strcmp(line, "t")) beginAverage(0);
  else {
    char key, extra;
    float grams;
    if (sscanf(line, "%c %f %c", &key, &grams, &extra) != 2 ||
        !(grams >= 1 && grams <= 5000)) return;
    if (key == 'l') limitG = grams;
    if (key == 'c') beginAverage(grams);
  }
}

void serialInput() {
  static char line[32];
  static size_t used;
  for (int i = 0; i < 32 && Serial.available(); ++i) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      if (used && used < sizeof line) {
        line[used] = 0;
        command(line);
      }
      used = 0;
    } else if (used < sizeof line) line[used++] = c;
  }
}

void screen(uint32_t now) {
  static uint32_t last;
  static int row = 8;
  static bool inverted;
  bool stop = lift.state == Lift::STOP;
  if (stop != inverted) {
    oled.sendF("c", stop ? 0xa7 : 0xa6);
    inverted = stop;
    row = 8;
  } else if (row == 8 && now - last < 100) return;
  if (row == 8) {
    row = 0;
    last = now;
    oled.clearBuffer();
    oled.setFont(u8g2_font_helvB10_tr);
    oled.drawStr(0, 12, lift.name());
    oled.setCursor(76, 12);
    oled.print((int)limitG);
    oled.print(" g");
    oled.setFont(u8g2_font_logisoso24_tf);
    oled.setCursor(0, 45);
    if (isfinite(force)) oled.print(force, 0);
    else oled.print("--");
    oled.print(" g");
    oled.drawFrame(0, 52, 128, 10);
    if (isfinite(force))
      oled.drawBox(1, 53, (int)fminf(126, 96 * fabsf(force) / limitG), 8);
    oled.drawVLine(97, 49, 15);
  }
  // Transfer one tile row per loop so a frame never holds up cell polling.
  oled.updateDisplayArea(0, row++, 16, 1);
}

uint32_t lastMove, lastReport;
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  setupPwm();
  outputs(millis());
  oled.setBusClock(400000);
  oled.begin();
  if (LOAD_CELL_FITTED) {
    pinMode(PIN_HX_DT, INPUT_PULLUP);
    pinMode(PIN_HX_SCK, OUTPUT);
    digitalWrite(PIN_HX_SCK, LOW);
    beginAverage(0);
  }
  lastMove = millis();
}

void loop() {
  uint32_t now = millis();
  if (LOAD_CELL_FITTED) readCell(now);
  serialInput();
  button(now);
  lift.tick((now - lastMove) * .001f, safeToMove());
  lastMove = now;
  outputs(now);
  if (now - lastReport >= 100) {
    lastReport += 100;
    if (now - lastReport >= 100) lastReport = now;
    if (Serial) Serial.printf("%lu,%.1f,%.1f,%s\n", (unsigned long)now,
                              force, lift.angle(), lift.name());
  }
  screen(now);
}
