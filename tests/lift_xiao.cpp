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

#define SOUND_THRESHOLD 200
#define SOUND_HOLD_MS 80
#include "../firmware/lift_xiao/Sound.h"

void testAcceleration() {
  Lift lift;
  char frame[256];
  lift.json(frame, sizeof frame, 50, NAN, 300, NAN);
  const char *missing = "\"tiltTarget\":0.0,\"ax\":null,\"ay\":null,\"az\":null,\"reason\"";
  assert(strstr(frame, missing));

  Acceleration accel;
  lift.json(frame, sizeof frame, 100, NAN, 300, NAN, -1, accel);
  assert(strstr(frame, missing));
  // Little-endian register pairs for +12, -3 and +998 mg.
  const uint8_t raw[] = {0xc0, 0x00, 0xd0, 0xff, 0x60, 0x3e};
  accel.sample(raw);
  lift.json(frame, sizeof frame, 150, NAN, 300, NAN, -1, accel);
  assert(strstr(frame, "\"tiltTarget\":0.0,\"ax\":0.012,\"ay\":-0.003,\"az\":0.998,\"reason\""));
  fputs(frame, stdout);

  const uint8_t tap[] = {0x40, 0x3f, 0xd0, 0xff, 0x60, 0x3e};
  accel.sample(tap);
  assert(fabsf(accel.g[0] - .512f) < .00001f);

  const uint8_t minimum[] = {0, 0x80, 0, 0x80, 0, 0x80};
  accel = Acceleration();
  accel.sample(minimum);
  lift.state = Lift::LOWERING;
  lift.travel = lift.span;
  lift.json(frame, sizeof frame, UINT32_MAX, -3.4028234e38f, 4999.99f, 180, 4095, accel);
  assert(strstr(frame, "\"az\":-2.048,"));
  assert(strstr(frame, "\"sound\":4095}\n"));
}

void testSound() {
  Sound sound;
  assert(!sound.sample(0, 1000, false));
  assert(!sound.sample(10, 1500, true));  // One click.
  assert(!sound.sample(20, 1000, true));
  for (int ms = 30; ms < 110; ++ms)
    assert(!sound.sample(ms, 1500, true));
  assert(sound.sample(110, 1500, true));
  sound.mute(110);
  for (int ms = 111; ms < 500; ++ms)
    assert(!sound.sample(ms, 1500, true));
  assert(sound.sample(500, 1500, true));
  assert(!sound.sample(510, 1500, false));

  Lift lift;
  lift.tick(.01f, true, 0, NAN, true);
  assert(lift.state == Lift::DOWN);
  lift.up(true);
  for (int i = 0; i < 60; ++i) lift.tick(.01f, true);
  float angle = lift.angle();
  lift.tick(.01f, true, 600, 27, true);
  assert(lift.state == Lift::PAUSED && !strcmp(lift.reason, "sound"));
  lift.tick(.01f, true);
  assert(lift.angle() == angle);
  char frame[256];
  lift.json(frame, sizeof frame, 610, 123, 300, 27, sound.level);
  char expected[32];
  snprintf(expected, sizeof expected, "\"sound\":%d}", sound.level);
  assert(strstr(frame, "\"state\":\"PAUSED\"") && strstr(frame, expected));
  fputs(frame, stdout);
  lift.up(true);
  assert(lift.state == Lift::LIFTING && !*lift.reason);
  for (int i = 0; i < 100; ++i) lift.tick(.01f, true);
  assert(lift.state == Lift::UP);
  lift.tick(.01f, true, 1700, NAN, true);
  assert(lift.state == Lift::PAUSED && lift.travel == lift.span);
  lift.up(true);
  assert(lift.state == Lift::UP && !*lift.reason);
  lift.tick(.01f, true, 1800, NAN, true);
  lift.down();
  lift.tick(.01f, true, 1810, NAN, true);
  assert(lift.state == Lift::LOWERING && !*lift.reason);
  lift.up(true);
  lift.tick(.01f, true, 1900, NAN, true);
  lift.tick(.01f, false);
  lift.up(true);
  assert(lift.state == Lift::STOP && !strcmp(lift.reason, "force"));
}

int main() {
  testAcceleration();
  testSound();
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
  assert(strstr(frame, "\"sound\":null"));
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
