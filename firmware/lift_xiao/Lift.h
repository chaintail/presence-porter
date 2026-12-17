#pragma once
#include <math.h>

// Travel is measured from DOWN, even for a reversed servo linkage.
struct Lift {
  enum State { DOWN, LIFTING, UP, LOWERING, STOP };
  State state = DOWN;
  float travel = 0;
  const float span = fabsf(ANGLE_UP - ANGLE_DOWN);

  float angle() const {
    return ANGLE_DOWN + (ANGLE_UP > ANGLE_DOWN ? travel : -travel);
  }
  const char *name() const {
    static const char *words[] = {"DOWN", "LIFTING", "UP", "LOWERING", "STOP"};
    return words[state];
  }
  void up(bool safe) {
    if (safe && state != STOP && travel < span) state = LIFTING;
  }
  void down() {
    state = travel > 0 ? LOWERING : DOWN;
  }
  void stop() { state = STOP; }

  void tick(float seconds, bool safe) {
    if (state == STOP || state == DOWN) return;
    if (!safe && (travel > 0 || state == LIFTING)) {
      travel = fmaxf(0, travel - 4);
      stop();
      return;
    }
    const float step = 30 * fminf(seconds, 0.04f);
    if (state == LIFTING) {
      travel = fminf(span, travel + step);
      if (travel == span) state = UP;
    } else if (state == LOWERING) {
      travel = fmaxf(0, travel - step);
      if (travel == 0) state = DOWN;
    }
  }
};
