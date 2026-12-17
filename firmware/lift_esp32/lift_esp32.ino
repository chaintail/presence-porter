#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <BLEDevice.h>
#include <BLE2902.h>
#include "Lift.h"
#include "Page.h"

#ifndef USE_CELL
#define USE_CELL 1
#endif
#ifndef USE_PADS
#define USE_PADS 1
#endif
// Uncomment for the common ESP32 UNO D1 R32. Confirm against your board silk.
// #define BOARD_UNO_R32
#ifdef BOARD_UNO_R32
// Header labels mapped to classic ESP32 GPIOs, even under ESP32 Dev Module.
constexpr int R32_D2=26, R32_D3=25, R32_D6=27, R32_D13=18, R32_A2=35, R32_A3=34;
Lift lift(USE_CELL,USE_PADS,R32_D3,R32_D2,R32_A3,R32_A2,R32_D6);
constexpr int PWM=R32_D13;
#else
Lift lift(USE_CELL,USE_PADS,25,26,34,35,27);
constexpr int PWM=18;
#endif
// DS3218 / DS3225 stall torque at 5 V: 18 / 21 kgf.cm. At 6 V expect
// roughly 20 / 23 kgf.cm (interpolated from 5 and 6.8 V, not continuous).
// Check the actual variant. Supply voltage never changes the software limit.
WebServer http(80);
WebSocketsServer ws(81);
BLECharacteristic *tx;
volatile bool connected=false,restartAds=false;
struct Message {char line[48];};
struct Frame {char json[160];};
QueueHandle_t requests,frames;
Lines usb;
const char *service="6e400001-b5a3-f393-e0a9-e50e24dcca9e";

void receive(const uint8_t *p,size_t len){
  while(len && (p[len-1]=='\n'||p[len-1]=='\r')) len--;
  Message m={};
  if(!len || len>=sizeof m.line || memchr(p,0,len)) return;
  memcpy(m.line,p,len);
  if(!strcmp(m.line,"STOP")) xQueueReset(requests);
  xQueueSend(requests,&m,0);
}
class UartReceiver:public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) override {
    auto s=c->getValue();
    receive((const uint8_t*)s.data(),s.size());
  }
};
class Connections:public BLEServerCallbacks {
  void onConnect(BLEServer*) override {connected=true;}
  void onDisconnect(BLEServer*) override {connected=false; restartAds=true;}
};
void network(void*){
  Frame f;
  for(;;){
    ws.loop(); http.handleClient();
    if(restartAds){restartAds=false; BLEDevice::startAdvertising();}
    if(xQueueReceive(frames,&f,0)){
      ws.broadcastTXT(f.json);
      size_t len=strlen(f.json);
      for(size_t i=0;connected && i<len;i+=20){
        tx->setValue((uint8_t*)f.json+i,min(size_t(20),len-i));
        tx->notify();
        delay(1);
      }
    }
    delay(1);
  }
}
void setup(){
  Serial.begin(115200);
  requests=xQueueCreate(12,sizeof(Message));
  frames=xQueueCreate(1,sizeof(Frame));
  WiFi.mode(WIFI_AP);
  WiFi.softAP("DollLift","liftbench26");
  http.on("/",[]{http.send_P(200,"text/html; charset=utf-8",PAGE);});
  http.begin();
  ws.begin();
  ws.onEvent([](uint8_t id,WStype_t type,uint8_t *data,size_t len){
    if(type==WStype_TEXT) receive(data,len);
  });
  BLEDevice::init("DollLift");
  auto server=BLEDevice::createServer();
  server->setCallbacks(new Connections);
  auto uart=server->createService(service);
  tx=uart->createCharacteristic("6e400003-b5a3-f393-e0a9-e50e24dcca9e",BLECharacteristic::PROPERTY_NOTIFY);
  tx->addDescriptor(new BLE2902());
  auto rx=uart->createCharacteristic("6e400002-b5a3-f393-e0a9-e50e24dcca9e",BLECharacteristic::PROPERTY_WRITE|BLECharacteristic::PROPERTY_WRITE_NR);
  rx->setCallbacks(new UartReceiver);
  uart->start();
  BLEDevice::getAdvertising()->addServiceUUID(service);
  BLEDevice::startAdvertising();
  lift.begin();
  ledcSetup(0,50,16);

  xTaskCreatePinnedToCore(network,"network",8192,nullptr,1,nullptr,0);
}
void loop(){
  static uint32_t sent=0;
  Message m;
  bool sampling=lift.count;
  lift.tick();
  if(sampling && !lift.count) lift.reportCalibration();
  if(xQueueReceive(requests,&m,0)) lift.command(m.line);
  for(int i=0;i<48 && Serial.available();i++){
    if(auto s=usb.feed(Serial.read())){
      Serial.print("# "); Serial.println(lift.command(s,true));
    }
  }
  static bool enabled=false;
  if(lift.state!=Lift::ESTOP){
    ledcWrite(0,(uint32_t)lift.pulse()*65536/20000);
    if(!enabled){ledcAttachPin(PWM,0);enabled=true;}
  }
  if(millis()-sent>=50){
    sent+=50;
    if(millis()-sent>=50) sent=millis();
    Frame f;
    lift.json(f.json,sizeof f.json);
    Serial.print(f.json);
    xQueueOverwrite(frames,&f);
  }
  delay(1);
}
