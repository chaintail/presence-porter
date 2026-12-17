#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>

// Travel is measured from DOWN, even for a reversed servo linkage.
struct Lift {
  enum State { DOWN, LIFTING, UP, LOWERING, STOP };
  State state = DOWN;
  const char *reason = "";
  bool mismatch = false;
  uint32_t mismatchStart = 0;
  float travel = 0;
  const float span = fabsf(ANGLE_UP - ANGLE_DOWN);

  float angle() const {
    return ANGLE_DOWN + (ANGLE_UP > ANGLE_DOWN ? travel : -travel);
  }
  const char *name() const {
    static const char *words[] = {"DOWN", "LIFTING", "UP", "LOWERING", "STOP"};
    return words[state];
  }
  float tiltTarget() const { return travel * TILT_GAIN; }

  void json(char *buf, size_t size, uint32_t now, float force, float limit, float tilt) const {
    char grams[48] = "null", degrees[12] = "null";
    if (isfinite(force)) snprintf(grams, sizeof grams, "%.1f", force);
    if (isfinite(tilt)) snprintf(degrees, sizeof degrees, "%.1f", tilt);
    snprintf(buf, size,
             "{\"t\":%lu,\"state\":\"%s\",\"angle\":%.1f,\"force_g\":%s,"
             "\"fsr_l\":0,\"fsr_r\":0,\"limit_g\":%g,\"tilt\":%s,"
             "\"tiltTarget\":%.1f,\"reason\":\"%s\"}\n",
             (unsigned long)now, name(), travel, grams, limit, degrees, tiltTarget(), reason);
  }

  void up(bool safe) {
    if (safe && state != STOP && travel < span) state = LIFTING;
  }
  void down() {
    reason = "";
    mismatch = false;
    state = travel > 0 ? LOWERING : DOWN;
  }
  void stop(const char *cause = "") {
    if (state != STOP) reason = cause;
    state = STOP;
    mismatch = false;
  }

  void tick(float seconds, bool safe, uint32_t now = 0, float tilt = NAN) {
    if (state == STOP || state == DOWN) return;
    bool badTilt = TILT_STOP_ENABLED && (state == LIFTING || state == UP) &&
                   isfinite(tilt) && fabsf(tilt - tiltTarget()) > TILT_MISMATCH_DEG;
    if (badTilt && !mismatch) mismatchStart = now;
    mismatch = badTilt;
    if ((!safe && (travel > 0 || state == LIFTING)) ||
        (mismatch && now - mismatchStart >= 400)) {
      travel = fmaxf(0, travel - 4);
      stop(safe ? "tilt" : "force");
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
