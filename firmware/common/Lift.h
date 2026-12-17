#pragma once
#include <Arduino.h>

// Both targets call tick frequently. Only the control loop owns this object.
struct Lift {
  enum Mode { IDLE, RAISING, HOLD, LOWERING, LIMIT_STOP, ESTOP };
  Mode state=IDLE;
  const bool cell, pads;
  const int dt,clk,left,right,estop;
  Lift(bool c,bool p,int d,int k,int l,int r,int e):
    cell(c),pads(p),dt(d),clk(k),left(l),right(r),estop(e){}
  float angle=0,speed=0,target=16,scale=0,force=0;
  long zero=0,raw=0;
  int limit=1200,fl=0,fr=0;
  uint32_t last=0,sample=0,trip=0,tilt=0;
  bool valid=false,tared=false,proportional=false,locked=false;
  int count=0,mass=0;
  int64_t sum=0;
  void begin(){
    pinMode(estop,INPUT_PULLUP);
    if(cell){
      pinMode(dt,INPUT_PULLUP);
      pinMode(clk,OUTPUT);
      digitalWrite(clk,LOW);
    }
    analogReadResolution(12);
    last=millis();
    if(digitalRead(estop)) emergency();
  }
  bool ready() const {return !cell || (valid && scale && tared && !count);}
  void stop(){
    speed=0; proportional=false;
    if(state!=ESTOP && state!=LIMIT_STOP) state=angle>0?HOLD:IDLE;
  }
  void emergency(){
    stop(); state=ESTOP; count=0;
  }
  // Commands are complete uppercase lines. Calibration and reset are local only.
  const char *command(const char *s,bool local=false){
    if(digitalRead(estop)) emergency();
    if(!strcmp(s,"STOP")) {stop(); return "STOP";}
    if(state==ESTOP){
      if(local && !strcmp(s,"RESET") && !digitalRead(estop)){
        state=HOLD; stop(); return "reset";
      }
      return "check NC switch, then USB RESET";
    }
    char key[12],extra;
    int n=0;
    bool arg=sscanf(s,"%11s %d %c",key,&n,&extra)==2;
    if(arg && !strcmp(key,"LIMIT") && n>=1 && n<=5000){
      limit=n; return "limit set";
    }
    if(state==LIMIT_STOP) return "limit tripped";
    bool rest=state==IDLE && angle==0;
    if(!strcmp(s,"TARE") || (local && arg && !strcmp(key,"CAL") && n>0 && n<=5000)){
      bool tare=!strcmp(s,"TARE");
      if(!cell || !rest || count || !valid || (!tare && !tared)) return "need idle, fresh HX and tare before CAL";
      count=10; sum=0; mass=tare?0:n;
      if(tare) tared=false; else scale=0;
      return "sampling 10 readings";
    }
    if(!strcmp(s,"DOWN") && !count){
      if(state!=LOWERING) speed=0;
      proportional=false; target=16; state=LOWERING; return "down";
    }
    bool jog=arg && !strcmp(key,"JOG") && n!=0 && n>=-100 && n<=100;
    if(jog || !strcmp(s,"UP")){
      bool up=!jog || n>0;
      if(count || (up && (!ready() || locked || (cell && fabs(force)>=limit)))) return "up inhibited";
      Mode next=up?RAISING:LOWERING;
      if(state!=next) speed=0;
      state=next; proportional=jog; tilt=millis();
      target=jog?16.f*abs(n)/100.f:16.f;
      return "moving";
    }
    return "invalid command";
  }
  void readCell(uint32_t now){
    // HX711 channel A gain 128. Never wait for DOUT.
    if(now-sample>=10 && !digitalRead(dt)){
      uint32_t bits=0;
      noInterrupts();
      for(int i=0;i<25;i++){
        digitalWrite(clk,HIGH); delayMicroseconds(1);
        bits=(bits<<1)|digitalRead(dt);
        digitalWrite(clk,LOW); delayMicroseconds(1);
      }
      interrupts();
      raw=(int32_t)(bits<<7)>>8;
      sample=now;
      valid=(bits&1) && labs(raw)<8388600;
      if(valid && count){
        sum+=raw;
        if(!--count){
          if(!mass){zero=sum/10; tared=true;}
          else {
            float delta=sum/10.f-zero;
            if(fabs(delta)>=100) scale=delta/mass;
          }
        }
      }
      if(ready()) force=(raw-zero)/scale;
    }
    if(now-sample>350) valid=false;
    if(!valid){
      count=0;
      if(angle>0 || state==RAISING) emergency();
    }
  }
  void tick(){
    uint32_t now=millis();
    if(digitalRead(estop)) emergency();
    if(cell) readCell(now);
    uint32_t elapsed=now-last;
    if(elapsed<10) return;
    last=now;
    if(pads){fl=analogRead(left);fr=analogRead(right);}
    if(state==ESTOP) return;
    if(!angle && (!cell || (ready() && fabs(force)<limit*.9f))) locked=false;
    if(cell && ready() && fabs(force)>=limit && (state==RAISING || state==HOLD)){
      stop(); state=LIMIT_STOP; trip=now; locked=true;
    }
    if(state==LIMIT_STOP && now-trip>=400){
      state=LOWERING; target=12;
    }
    if(proportional && now-tilt>350) stop();
    if(state!=RAISING && state!=LOWERING) return;
    float seconds=min(elapsed, (uint32_t)40)*.001f;
    speed=min(target,speed+30.f*seconds);
    angle+=(state==RAISING?1:-1)*speed*seconds;
    if(angle<=0 || angle>=45){
      angle=constrain(angle,0.f,45.f); stop();
    }
  }
#ifdef ARDUINO
  void reportCalibration(){
    if(Serial){
      Serial.print("# zero="); Serial.print(zero);
      Serial.print(" counts/g="); Serial.print(scale,4);
      Serial.println(ready()?" ready":" calibration incomplete");
    }
  }
#endif
  const char *name() const {
    static const char *names[]={"IDLE","RAISING","HOLD","LOWERING","LIMIT_STOP","ESTOP"};
    return names[state];
  }
  void json(char *buf,size_t len){
    char g[20]="null";
    if(cell && ready()) snprintf(g,sizeof g,"%ld",lroundf(force));
    snprintf(buf,len,"{\"t\":%lu,\"state\":\"%s\",\"angle\":%.1f,\"force_g\":%s,\"fsr_l\":%d,\"fsr_r\":%d,\"limit_g\":%d}\n",
      (unsigned long)millis(),name(),angle,g,fl,fr,limit);
  }
  int pulse() const {return 1500+lroundf(angle*10);}
};

struct Lines {
  char buf[48]; unsigned used=0;
  const char *feed(char c){
    if(c=='\r') return nullptr;
    if(c=='\n'){
      bool ok=used && used<sizeof buf;
      if(ok) buf[used]=0;
      used=0; return ok?buf:nullptr;
    }
    if(used<sizeof buf) buf[used++]=c;
    return nullptr;
  }
};
