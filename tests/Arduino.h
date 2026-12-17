// Minimal host model for Lift.h
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
using std::min;
using std::abs;
#define constrain(x,l,h) std::clamp(x,l,h)
enum {LOW,HIGH,INPUT_PULLUP,OUTPUT};
uint32_t now=0;
int sampleBits=0,bitIndex=-1;
bool openSwitch=false,missing=false;
uint32_t millis(){return now;}
int digitalRead(int pin){
  if(pin==27)return openSwitch;
  if(missing)return 1;
  if(bitIndex==-2){bitIndex=-1;return 1;}
  if(bitIndex<0){bitIndex=23;return 0;}
  if(bitIndex==0){bitIndex=-2;return sampleBits&1;}
  return (sampleBits>>bitIndex--)&1;
}
void digitalWrite(int,int){}
void delayMicroseconds(int){}
void pinMode(int,int){}
int analogRead(int pin){return pin==34?2000:40;}
void analogReadResolution(int){}
void noInterrupts(){}
void interrupts(){}
