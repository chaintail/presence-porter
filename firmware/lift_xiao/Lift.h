#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include "Acceleration.h"

// Travel is measured from DOWN, even for a reversed servo linkage.
struct Lift {
  enum State { DOWN, LIFTING, UP, LOWERING, STOP, PAUSED };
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
    static const char *words[] = {"DOWN", "LIFTING", "UP", "LOWERING", "STOP", "PAUSED"};
    return words[state];
  }
  float tiltTarget() const { return travel * TILT_GAIN; }

  void json(char *buf, size_t size, uint32_t now, float force, float limit, float tilt, int sound = -1,
            const Acceleration &accel = Acceleration()) const {
    char axes[3][8] = {"null", "null", "null"};
    for (int i = 0; i < 3; ++i)
      if (isfinite(accel.g[i])) snprintf(axes[i], sizeof axes[i], "%.3f", accel.g[i]);
    char counts[12] = "null";
    if (sound >= 0) snprintf(counts, sizeof counts, "%d", sound);
    char grams[48] = "null", degrees[12] = "null";
    if (isfinite(force)) snprintf(grams, sizeof grams, "%.1f", force);
    if (isfinite(tilt)) snprintf(degrees, sizeof degrees, "%.1f", tilt);
    snprintf(buf, size,
             "{\"t\":%lu,\"state\":\"%s\",\"angle\":%.1f,\"force_g\":%s,"
             "\"fsr_l\":0,\"fsr_r\":0,\"limit_g\":%g,\"tilt\":%s,"
             "\"tiltTarget\":%.1f,\"ax\":%s,\"ay\":%s,\"az\":%s,"
             "\"reason\":\"%s\",\"sound\":%s}\n",
             (unsigned long)now, name(), travel, grams, limit, degrees, tiltTarget(),
             axes[0], axes[1], axes[2], reason, counts);
  }

  void up(bool safe) {
    if (!safe || state == STOP) return;
    reason = "";
    state = travel < span ? LIFTING : UP;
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

  void tick(float seconds, bool safe, uint32_t now = 0, float tilt = NAN, bool loud = false) {
    if (state == STOP || state == DOWN) return;
    bool badTilt = TILT_STOP_ENABLED && (state == LIFTING || state == UP || state == PAUSED) &&
                   isfinite(tilt) && fabsf(tilt - tiltTarget()) > TILT_MISMATCH_DEG;
    if (badTilt && !mismatch) mismatchStart = now;
    mismatch = badTilt;
    if ((!safe && (travel > 0 || state == LIFTING)) ||
        (mismatch && now - mismatchStart >= 400)) {
      travel = fmaxf(0, travel - 4);
      stop(safe ? "tilt" : "force");
      return;
    }
    if (loud && (state == LIFTING || state == UP)) {
      state = PAUSED;
      reason = "sound";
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
