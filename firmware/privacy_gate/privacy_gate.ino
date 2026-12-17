#include <BLEDevice.h>
#include <BLE2902.h>
#include <esp_task_wdt.h>
#include <atomic>
#include "Gate.h"

#ifdef BOARD_UNO_R32
constexpr int contactPin = 26, mirror = 25, buzzer = 27, onboard = 2;
constexpr bool inverted = false;
#else
constexpr int contactPin = D0, mirror = D1, buzzer = D3, onboard = LED_BUILTIN;
constexpr bool inverted = true;
#endif

#define NUS(s) "6e40" s "-b5a3-f393-e0a9-e50e24dcca9e"
Gate gate;
Lines usb, radio;
QueueHandle_t reports;
BLECharacteristic *tx;
std::atomic<bool> connected(false), advertise(false);

class Link : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { connected = true; }
  void onDisconnect(BLEServer*) override {
    connected = false;
    radio = {};
    advertise = true;
  }
};
class Input : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *rx) override {
    Report r{};
    for (char c : rx->getValue())
      if (radio.feed(c, r)) xQueueSend(reports, &r, 0);
  }
};

void setup() {
  pinMode(contactPin, INPUT_PULLUP);
  pinMode(onboard, OUTPUT);
  pinMode(mirror, OUTPUT);
#ifdef GATE_BUZZER
  ledcSetup(0, 2000, 8);
  ledcAttachPin(buzzer, 0);
#endif
  Serial.begin(115200);
  ESP_ERROR_CHECK(esp_task_wdt_init(3, true));
  ESP_ERROR_CHECK(esp_task_wdt_add(NULL));
  reports = xQueueCreate(8, sizeof(Report));
  if (!reports) ESP.restart();
  BLEDevice::init("BedsideGate");
  auto server = BLEDevice::createServer();
  server->setCallbacks(new Link);
  auto service = server->createService(NUS("0001"));
  auto rx = service->createCharacteristic(NUS("0002"), BLECharacteristic::PROPERTY_WRITE);
  rx->setCallbacks(new Input);
  tx = service->createCharacteristic(NUS("0003"), BLECharacteristic::PROPERTY_NOTIFY);
  tx->addDescriptor(new BLE2902);
  service->start();
  auto adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(NUS("0001"));
  adv->setScanResponse(true);
  adv->start();
}

void loop() {
  esp_task_wdt_reset();
  if (advertise.exchange(false)) BLEDevice::startAdvertising();
  uint32_t now = millis();
  gate.sample(digitalRead(contactPin) == LOW, now);
  Report r{};
  for (int i = 0; i < 8 && xQueueReceive(reports, &r, 0); ++i) gate.receive(r, now);
  for (int i = 0; i < 192 && Serial.available(); ++i)
    if (usb.feed(Serial.read(), r)) gate.receive(r, now);

  bool lit = gate.lamp(now);
  digitalWrite(onboard, lit != inverted);
  digitalWrite(mirror, lit);
#ifdef GATE_BUZZER
  ledcWrite(0, gate.beep(now) ? 128 : 0);
#endif
  char line[96];
  if (gate.emit(now, line)) {
    Serial.print(line);
    size_t n = strlen(line);
    for (size_t i = 0; connected && i < n; i += 20) {
      tx->setValue((uint8_t*)line + i, min(size_t(20), n-i));
      tx->notify();
    }
  }
  delay(2);
}
