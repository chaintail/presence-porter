#include "../firmware/common/Lift.h"
#include <cassert>
int main(){
  Lift l(true,true,25,26,34,35,27);
  auto run=[&](int ms){while(ms-->0){++now;l.tick();}};
  l.begin(); sampleBits=50000; run(100);
  l.command("UP"); assert(l.state==Lift::IDLE);
  l.command("TARE");run(110);
  sampleBits=30000;l.command("CAL 500",true);run(110);
  assert(l.ready() && l.force==500 && l.fl==2000);
  l.command("UP");run(100);assert(l.angle>0 && l.angle<.3);
  run(4000);assert(l.state==Lift::HOLD && l.angle==45);
  l.command("LIMIT 450");run(20);assert(l.state==Lift::LIMIT_STOP);
  run(500);assert(l.state==Lift::LOWERING);
  l.command("UP");run(4500);assert(l.state==Lift::IDLE);
  sampleBits=50000;run(20);l.command("JOG 50");run(400);
  assert(l.state==Lift::HOLD);l.command("UP");run(100);
  missing=true;run(400);assert(l.state==Lift::ESTOP);
  missing=false;run(50);l.command("RESET");assert(l.state==Lift::ESTOP);
  l.command("RESET",true);l.command("DOWN");run(2000);assert(l.state==Lift::IDLE);
  Lift dry(false,false,25,26,34,35,27);dry.begin();
  dry.command("UP");now+=30;dry.tick();assert(dry.angle>0);
  dry.command("STOP");assert(dry.state==Lift::HOLD);
  openSwitch=true;dry.tick();dry.command("RESET",true);assert(dry.state==Lift::ESTOP);
  puts("control tests passed");
}
