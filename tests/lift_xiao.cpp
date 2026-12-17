#include <initializer_list>
#include <cassert>
#define ANGLE_DOWN 90
#define ANGLE_UP 50
#include "../firmware/lift_xiao/Lift.h"

int main() {
  Lift lift;
  lift.up(false);
  assert(lift.state == Lift::DOWN);
  for (auto phase : {Lift::LIFTING, Lift::UP, Lift::LOWERING}) {
    lift.up(true);
    for (int i = 0; i < (phase == Lift::LIFTING ? 20 : 150); ++i)
      lift.tick(.01f, true);
    if (phase == Lift::LOWERING) lift.down();
    assert(lift.state == phase);
    float angle = lift.angle();
    lift.tick(0, false);
    assert(lift.state == Lift::STOP && lift.angle() == angle + 4);
    lift.tick(.01f, false);
    lift.up(true);
    for (int i = 0; i < 200; ++i) lift.tick(.01f, true);
    assert(lift.state == Lift::STOP && lift.angle() == angle + 4);
    lift.down();
    for (int i = 0; i < 150; ++i) lift.tick(.01f, true);
    assert(lift.state == Lift::DOWN && lift.angle() == ANGLE_DOWN);
  }
}
