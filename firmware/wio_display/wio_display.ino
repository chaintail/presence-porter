#ifndef STANDALONE
#define STANDALONE 0
#endif
#ifndef USE_CELL
#define USE_CELL 1
#endif
#ifndef USE_PADS
#define USE_PADS 1
#endif
#include <TFT_eSPI.h>
#include <Wire.h>
#include <LIS3DHTR.h>
#if STANDALONE
#include "Motor.h"
#include "Lift.h"
Lift lift(USE_CELL,USE_PADS,D3,D4,A0,A1,D5);
Motor motor;
Lines usb;
#else
#include <rpcWiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>
WebSocketsClient ws;
#endif
TFT_eSPI tft;
LIS3DHTR<TwoWire> imu;
bool tiltMode=false,jogging=false,hasImu=false,online=false;
uint32_t received=0;
char statusText[20]="OFFLINE";
int grams=0,limitG=1200,padL=0,padR=0;
bool measured=false;
constexpr int WRONG=1700;

void sendLift(const char *cmd){
#if STANDALONE
  lift.command(cmd);
#else
  if(online) ws.sendTXT(cmd);
#endif
}
#if !STANDALONE
void onFrame(WStype_t type,uint8_t *data,size_t size){
  if(type==WStype_DISCONNECTED) online=false;
  if(type!=WStype_TEXT) return;
  StaticJsonDocument<384> doc;
  if(deserializeJson(doc,data,size) || !doc["state"].is<const char*>() || !doc["limit_g"].as<int>()) return;
  snprintf(statusText,sizeof statusText,"%s",doc["state"].as<const char*>());
  grams=doc["force_g"]|0; measured=!doc["force_g"].isNull();
  limitG=doc["limit_g"]; padL=doc["fsr_l"]; padR=doc["fsr_r"];
  received=millis(); online=true;
}
#endif
void row(int y,int size,const char *s,uint16_t color,int slot){
  static char old[5][42]={};
  if(!strcmp(old[slot],s)) return;
  snprintf(old[slot],42,"%s",s);
  tft.setTextSize(size); tft.setTextColor(color,TFT_BLACK);
  tft.setCursor(8,y);
  char line[42];
  snprintf(line,sizeof line,"%-*s",50/size,s);
  tft.print(line);
}
void drawPanel(){
  char buf[42];
  bool alarm=online && !strcmp(statusText,"LIMIT_STOP");
  static bool sounding=false;
  if(alarm!=sounding){
    if(alarm) tone(WIO_BUZZER,1800); else noTone(WIO_BUZZER);
    sounding=alarm;
  }
  row(34,4,online?statusText:"OFFLINE",alarm||!strcmp(statusText,"ESTOP")?TFT_RED:TFT_WHITE,0);
  if(online && measured) snprintf(buf,sizeof buf,"%d g",grams);
  else strcpy(buf,"-- g");
  row(77,5,buf,TFT_WHITE,1);
  int w=online && measured?min(304,abs(grams)*304/limitG):0;
  uint16_t color=w>=274?TFT_RED:w>=213?TFT_ORANGE:TFT_GREEN;
  static int previous=-1;
  if(w!=previous){
    if(w) tft.fillRect(8,125,w,36,color);
    if(w<304) tft.fillRect(8+w,125,304-w,36,TFT_DARKGREY);
    previous=w;
  }
  snprintf(buf,sizeof buf,"Limit %d g   %s",limitG,tiltMode?"TILT":"KEYS");
  row(172,2,online?buf:"Waiting for lift",TFT_CYAN,2);
  row(201,3,online && max(padL,padR)>WRONG?"wrong hold":"",TFT_ORANGE,3);
}
void controls(){
  static uint32_t last=0;
  static int held=0;
  if(millis()-last<50) return;
  last=millis();
  int key=!digitalRead(WIO_KEY_B)?2:!digitalRead(WIO_KEY_C)?1:
          !digitalRead(WIO_KEY_A)?3:!digitalRead(WIO_5S_PRESS)?4:0;
  if(!online || !strcmp(statusText,"ESTOP") || !strcmp(statusText,"LIMIT_STOP")){
    tiltMode=jogging=false; held=key; return;
  }
  if(key && key!=held){
    bool enable=key==4 && hasImu && !tiltMode;
    tiltMode=enable; jogging=false;
    sendLift(key==1?"UP":key==3?"DOWN":"STOP");
  }
  held=key;
  if(!tiltMode || key) return;
  float y=imu.getAccelerationY();
  if(fabs(y)<.15f){
    if(jogging) sendLift("STOP");
    jogging=false;
  }else{
    char cmd[20]; snprintf(cmd,sizeof cmd,"JOG %d",constrain(int(y*125),-100,100));
    sendLift(cmd); jogging=true;
  }
}
void setup(){
  Serial.begin(115200);
  pinMode(WIO_KEY_A,INPUT_PULLUP); pinMode(WIO_KEY_B,INPUT_PULLUP);
  pinMode(WIO_KEY_C,INPUT_PULLUP); pinMode(WIO_5S_PRESS,INPUT_PULLUP);
  tft.begin(); tft.setRotation(3); tft.fillScreen(TFT_BLACK);
  row(5,2,"C UP    B STOP    A DOWN",TFT_CYAN,4);
  drawPanel();
  imu.begin(Wire1,0x19); delay(100);
  hasImu=bool(imu);
#if STANDALONE
  lift.begin();
  online=true;
#else
  WiFi.begin("DollLift","liftbench26");
  ws.begin("192.168.4.1",81,"/");
  ws.onEvent(onFrame); ws.setReconnectInterval(1500);
#endif
}
void loop(){
  static uint32_t drawn=0;
#if STANDALONE
  bool sampling=lift.count;
  lift.tick();
  if(sampling && !lift.count) lift.reportCalibration();
  for(int i=0;i<48 && Serial.available();i++){
    if(auto s=usb.feed(Serial.read())){
      Serial.print("# "); Serial.println(lift.command(s,true));
    }
  }
  static bool enabled=false;
  if(lift.state!=Lift::ESTOP){
    if(!enabled){motor.begin();enabled=true;}
    motor.writeMicroseconds(lift.pulse());
  }
  if(millis()-received>=50){
    received=millis();
    strcpy(statusText,lift.name()); grams=lroundf(lift.force);
    measured=lift.cell && lift.ready(); limitG=lift.limit; padL=lift.fl; padR=lift.fr;
    if(Serial){char json[160]; lift.json(json,sizeof json); Serial.print(json);}
  }
#else
  static uint32_t retry=millis();
  if(WiFi.status()==WL_CONNECTED) ws.loop();
  else if(millis()-retry>8000){retry=millis(); WiFi.begin("DollLift","liftbench26");}
  if(millis()-received>600) online=false;
#endif
  controls();
  if(millis()-drawn>=80){drawn=millis();drawPanel();}
}
