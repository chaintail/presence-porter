#include <TFT_eSPI.h>
#include <ArduinoJson.h>
#include "Bedside.h"
#include "Words.h"

Bedside unit;
TFT_eSPI tft;

void center(const char *s, int y, int size) {
  tft.setTextSize(size);
  tft.setCursor((320 - int(strlen(s))*6*size)/2, y);
  tft.print(s);
}

void draw() {
  static int previous = -1, bar = -1;
  static bool notice = false;
  static Report old{};
  View view = unit.view();
  const Report &r = unit.gate.current;
  uint16_t bg = view == View::Private ? TFT_MAROON :
                view == View::Alone ? TFT_NAVY : TFT_DARKGREEN;
  bool changed = previous != int(view);
  if (changed) {
    previous = int(view);
    tft.fillScreen(bg);
    tft.setTextColor(TFT_WHITE, bg);
    if (view == View::Private) {
      center(Words::privacy, 52, 7);
      center(Words::withheld, 130, 3);
    } else if (view == View::Alone) {
      center(Words::alone, 42, 7);
      center(Words::connected, 114, 5);
    } else center(Words::filtered, 12, 6);
  }
  if (view == View::Filtered && (changed || old.watchers != r.watchers || strcmp(old.name,r.name))) {
    old = r;
    tft.fillRect(0, 64, 320, 108, bg);
    char buf[65];
    snprintf(buf, sizeof buf, Words::count, unsigned(r.watchers));
    center(buf, 68, 3);
    int n = 0;
    for (const unsigned char *p = (const unsigned char*)r.name; *p; ++p) {
      if ((*p & 0xc0) != 0x80) buf[n++] = *p >= 32 && *p < 127 ? *p : '?';
    }
    buf[n] = 0;
    if (n <= 17) center(buf, 110, n <= 10 ? 5 : 3);
    else {
      for (int i = 0; i < n; i += 26) {
        char row[27];
        snprintf(row, sizeof row, "%.26s", buf+i);
        center(row, 102 + (i/26)*21, 2);
      }
    }
  }
  if (changed || notice != unit.notice) {
    notice = unit.notice;
    tft.fillRect(0, 174, 320, 32, bg);
    if (notice) center(Words::stopped, 176, 4);
  }
  int w = unit.measured ? unit.width : -1;
  if (changed || bar != w) {
    bar = w;
    if (w < 0) tft.fillRect(8,212,304,22,bg);
    else {
      if (w) tft.fillRect(8,212,w,22,w >= 274 ? TFT_RED : w >= 213 ? TFT_ORANGE : TFT_GREEN);
      if (w < 304) tft.fillRect(8+w,212,304-w,22,TFT_DARKGREY);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
  pinMode(WIO_KEY_C, INPUT_PULLUP);
  tft.begin();
  tft.setRotation(3);
  draw();
}

void loop() {
  uint32_t now = millis();
  if (unit.tick(now, !digitalRead(WIO_KEY_A), !digitalRead(WIO_KEY_C))) {
    Serial1.print("STOP\n");
    Serial.print("STOP\n");
  }
  for (int i = 0; i < 192 && Serial1.available(); ++i) unit.liftByte(Serial1.read(), now);
  for (int i = 0; i < 192 && Serial.available(); ++i) unit.feed(Serial.read(), now);
  char line[96];
  if (unit.gate.emit(now, line)) Serial.print(line);
  if (unit.withheld || unit.joined) {
    tone(WIO_BUZZER, unit.withheld ? 700 : 2000, 100);
    unit.joined = unit.withheld = false;
  }
  draw();
}
