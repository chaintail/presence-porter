#include <cstring>
#define TILT_GAIN 1.5f
#define TILT_MISMATCH_DEG 12
#ifndef TILT_STOP_ENABLED
#define TILT_STOP_ENABLED 1
#endif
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
    assert(!strcmp(lift.reason, "force"));
    assert(lift.state == Lift::STOP && lift.angle() == angle + 4);
    lift.tick(.01f, false);
    lift.up(true);
    for (int i = 0; i < 200; ++i) lift.tick(.01f, true);
    assert(lift.state == Lift::STOP && lift.angle() == angle + 4);
    lift.down();
    for (int i = 0; i < 150; ++i) lift.tick(.01f, true);
    assert(lift.state == Lift::DOWN && lift.angle() == ANGLE_DOWN);
  }

  char frame[256];
  lift.json(frame, sizeof frame, 50, NAN, 300, NAN);
  assert(strstr(frame, "\"force_g\":null") && strstr(frame, "\"tilt\":null"));
  for (auto phase : {Lift::LIFTING, Lift::UP, Lift::LOWERING}) {
    lift.up(true);
    for (int i = 0; i < (phase == Lift::LIFTING ? 60 : 150); ++i)
      lift.tick(.01f, true);
    if (phase == Lift::LOWERING) lift.down();
    assert(lift.state == phase);
    float target = lift.tiltTarget();
    assert(fabsf(target - (ANGLE_DOWN - lift.angle()) * 1.5f) < .001f);
    lift.tick(0, true, 100, 0);
    lift.tick(0, true, 490, target - 12);  // Exactly at threshold clears timer.
    lift.tick(0, true, 500, 0);
    lift.tick(0, true, 800, NAN);
    lift.tick(0, true, 900, 0);
    lift.tick(0, true, 1299, 0);
    assert(lift.state == phase);
    float travel = lift.travel;
    lift.tick(0, true, 1300, 0);
    if (TILT_STOP_ENABLED && phase != Lift::LOWERING) {
      lift.stop();
      lift.up(true);
      assert(lift.state == Lift::STOP && lift.travel == travel - 4);
      assert(!strcmp(lift.reason, "tilt"));
    } else assert(lift.state == phase);
    lift.down();
    assert(!*lift.reason);
    for (int i = 0; i < 150; ++i) lift.tick(.01f, true, 2000, 0);
    assert(lift.state == Lift::DOWN);
  }
}
