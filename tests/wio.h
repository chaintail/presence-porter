#pragma once
#include "../firmware/wio_bedside/Bedside.h"
#include "../firmware/wio_posture/Posture.h"
#include <cassert>
#include <string>

void testBedside() {
  Bedside b;
  auto send = [&](std::string s, uint32_t now) {
    for (char c : s + "\n") b.feed(c, now);
  };
  const char *empty = R"({"watchers":0,"operator":""})";
  const char *one = R"({"watchers":1,"operator":"Mai"})";
  b.tick(0,true,false);
  b.tick(80,true,false);
  assert(b.view()==View::Private && !b.requested);
  for (char c : std::string(one) + "\n") b.liftByte(c, 85);
  assert(!b.gate.heard);
  for (char c : std::string("{\"state\":\"UP\",\"force_g\":100,\"limit_g\":100}\n")) b.liftByte(c, 86);
  assert(b.measured && b.width==304);
  send(empty,90);
  b.tick(90,false,false);
  b.tick(125,false,false);
  b.tick(126,true,false);
  b.tick(160,true,false);
  assert(b.view()==View::Private);
  b.tick(161,true,false);
  assert(b.view()==View::Alone);
  send(one,200);
  assert(b.view()==View::Filtered && b.joined);
  b.joined=false;
  send(one,220);
  send(R"({"watchers":2,"operator":"Bo"})",230);
  assert(!b.joined && b.gate.current.watchers==2);
  char line[96];
  assert(b.gate.emit(230,line) && !strstr(line,"Bo"));
  assert(b.tick(240,false,true) && b.notice);
  assert(!b.tick(250,false,true));
  send(R"({"state":"HOLD","limit_g":1000,"force_g":-750})",300);
  assert(b.measured && b.width==228 && b.gate.last==230);
  send(std::string(195,' ') + one,400);
  b.tick(1229,false,true);
  assert(b.view()==View::Filtered);
  b.tick(1230,false,true);
  assert(b.withheld && b.view()==View::Private && !b.gate.open);
  assert(b.gate.emit(1230,line) && strstr(line,"\"private\""));
  b.tick(1440,false,false);
  assert(!b.notice);
  send(one,1500);
  assert(b.joined && b.view()==View::Private);
  b.tick(1500,true,false);
  b.tick(1535,false,false);
  assert(b.view()==View::Filtered);
  b.tick(1570,false,false);
  b.tick(1571,true,false);
  assert(b.view()==View::Private);
  b.tick(2299,false,false);
  assert(b.measured);
  b.tick(2300,false,false);
  assert(!b.measured);
  send(R"({"state":"UP","limit_g":1000,"force_g":2000})",2310);
  assert(b.measured && b.width==304);
  send(R"({"state":"UP","limit_g":1000,"force_g":null})",2320);
  assert(!b.measured);
}

void testPosture() {
  Interval imu, usb;
  int reads=0, frames=0;
  for (unsigned t=0; t<=1000; ++t) {
    reads+=imu.due(t,20);
    frames+=usb.due(t,50);
  }
  assert(reads==50 && frames==20);
  usb.last=UINT32_MAX-24;
  assert(!usb.due(24,50) && usb.due(25,50));
  Posture p;
  char line[160];
  auto tilt = [&](float degrees) {
    float rad=degrees*0.017453293f;
    p.update(0,cosf(rad),sinf(rad));
  };
  p.calibrate();
  for(int i=0;i<49;i++) tilt(i%2 ? 8 : 12);
  p.encode(980,line);
  assert(p.remaining==1 && strstr(line,"\"lean\":null"));
  tilt(8);
  assert(!p.remaining && fabsf(p.zero-10)<.001f);
  tilt(40);
  assert(p.lean>0 && p.lean<10);
  for(int i=0;i<60;i++) tilt(40);
  assert(fabsf(p.lean-30)<.001f && p.band()==2);
  p.encode(2200,line);
  assert(strstr(line,"\"lean\":30.00}\n") && strstr(line,"\"state\":\"POSTURE\""));
  p.update(0,0,0);
  assert(!p.valid);
  p.update(1,0,0);
  assert(p.lean==0 && p.band()==0);
  p.lean=15; assert(p.band()==1);
  p.lean=20; assert(p.band()==1);
  p.lean=20.01; assert(p.band()==2);
}
