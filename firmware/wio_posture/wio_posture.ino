#include <TFT_eSPI.h>
#include <Wire.h>
#include <LIS3DHTR.h>
#include "Posture.h"
#include "Press.h"

TFT_eSPI tft;
LIS3DHTR<TwoWire> imu;
Posture posture;
Press button;
Interval sensorClock, serialClock, screenClock;
bool connected;

void draw() {
  int degrees = int(posture.lean + .5f);
  int state = !posture.valid ? -2 : posture.remaining ? -1 : posture.band();
  static int old = -3, angle = -1;
  if (state == old && degrees == angle) return;
  if (state != old) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE,TFT_BLACK);
    tft.setTextSize(3);
    tft.setCursor(16,20);
    tft.print(state == -2 ? "Check sensor" : state == -1 ? "Hold upright" : "Lean (degrees)");
  }
  old = state;
  angle = degrees;
  if (state < 0) return;
  uint16_t color = state == 2 ? TFT_RED : state == 1 ? TFT_ORANGE : TFT_GREEN;
  tft.setTextColor(color,TFT_BLACK);
  tft.setTextSize(7);
  tft.setCursor(97,88);
  char text[8];
  snprintf(text,sizeof text,"%3d",degrees);
  tft.print(text);
  int w = min(300,degrees*5);
  if (w) tft.fillRect(10,192,w,32,color);
  if (w < 300) tft.fillRect(10+w,192,300-w,32,TFT_DARKGREY);
}

void setup() {
  Serial.begin(115200);
  pinMode(WIO_KEY_A,INPUT_PULLUP);
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  imu.begin(Wire1,0x19);
  delay(100);
  connected = bool(imu);
  if (connected) imu.setOutputDataRate(LIS3DHTR_DATARATE_50HZ);
}

void loop() {
  uint32_t now = millis();
  if (button.update(!digitalRead(WIO_KEY_A),now)) posture.calibrate();
  if (connected && sensorClock.due(now,20)) {
    float x,y,z;
    imu.getAcceleration(&x,&y,&z);
    posture.update(x,y,z);
  }
  if (serialClock.due(now,50) && Serial) {
    char line[160];
    posture.encode(now,line);
    Serial.print(line);
  }
  if (screenClock.due(now,100)) draw();
}
