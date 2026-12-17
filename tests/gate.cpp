#include "wio.h"
#include "../firmware/privacy_gate/Gate.h"
#include <cassert>
#include <string>

int main() {
  testBedside();
  testPosture();
  Gate g;
  char line[96];
  g.sample(true, 0);
  g.sample(true, 500);
  assert(!g.open && g.emit(500, line));
  assert(std::string(line) == "{\"t\":500,\"gate\":\"private\",\"seq\":0,\"watchers\":0}\n");
  assert(!g.emit(749,line) && g.emit(750,line));
  g.sample(false, 751);
  g.sample(true, 760);
  g.sample(true, 810);
  assert(!g.open);
  g.sample(false, 820);
  g.sample(false, 855);
  g.sample(true, 860);
  g.sample(true, 894);
  assert(!g.open);
  g.sample(true, 895);
  assert(g.open && g.emit(895,line) && strstr(line, "\"open\""));
  g.sample(false, 896);
  assert(!g.open && g.emit(896,line));

  Lines in;
  Report r{};
  auto input = [&](std::string s) {
    int count = 0;
    for (char c : s) count += in.feed(c, r);
    return count;
  };
  const std::string one = "{\"watchers\":1,\"operator\":\"Mai\"}\n";
  assert(!input(one.substr(0,20)));
  assert(input(one.substr(20)) == 1 && !strcmp(r.name,"Mai") && r.watchers == 1);
  assert(!input(std::string(200,' ') + one));
  assert(!input(std::string(1,0) + one));
  assert(!input("{}" + one));
  for (auto n : {"true","-1","1.5","256","null","\"1\""})
    assert(!input("{\"operator\":\"M\",\"watchers\":" + std::string(n) + "}\n"));
  assert(!input("{\"gate\":\"open\"}\n{\"watchers\":1}\n{\"operator\":\"\",\"watchers\":1}\n"));
  assert(input(one + "{\"operator\":\"\",\"watchers\":0}\r\n") == 2);
  g.receive(r,900);
  assert(g.heard && g.lamp(1500) && !g.beep(900));
  assert(input(one));
  g.receive(r,1000);
  assert(g.beep(1000) && !g.beep(1080));
  assert(g.lamp(1000) && !g.lamp(1100) && g.lamp(1200) && !g.lamp(1300));
  g.receive(r,1250);
  assert(!g.beep(1250));
  g.sample(false,1650);
  assert(!g.lamp(1650) && g.lamp(2000));
  g.receive({1,"Bee"}, 2000);
  assert(g.beep(2000));
  g.receive({2,"Bee"}, 2300);
  assert(g.beep(2300));
  g.receive({1,"Bee"}, 2600);
  assert(!g.beep(2600));
  g.sample(false,3599);
  assert(g.heard);
  g.sample(false,3600);
  assert(!g.heard && g.lamp(3600) && !g.lamp(3700));
  g.receive(r,UINT32_MAX-500);
  g.sample(false,498);
  assert(g.heard);
  g.sample(false,499);
  assert(!g.heard);
}
