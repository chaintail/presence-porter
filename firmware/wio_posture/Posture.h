#pragma once
#include <math.h>
#include <stdio.h>
#include <stdint.h>

struct Interval {
  uint32_t last = 0;
  bool due(uint32_t now, uint32_t period) {
    uint32_t elapsed = now - last;
    if (elapsed < period) return false;
    last += elapsed - elapsed % period;
    return true;
  }
};

struct Posture {
  float x = 0, y = 0, z = 0, zero = 0, sum = 0, lean = 0;
  bool valid = false;
  int remaining = 0;

  void calibrate() {
    remaining = 50;
    sum = 0;
  }
  // Screen normal (+Z) tips upward in a forward bend. In-plane roll
  // alone leaves this angle unchanged.
  static float pitch(float x, float y, float z) {
    return atan2f(z, sqrtf(x*x + y*y)) * 57.29578f;
  }
  void update(float ax, float ay, float az) {
    float g2 = ax*ax + ay*ay + az*az;
    if (!isfinite(g2) || g2 < 0.01f) {
      valid = false;
      if (remaining) calibrate();
      return;
    }
    float alpha = valid ? 0.2f : 1.f;
    x += alpha*(ax-x);
    y += alpha*(ay-y);
    z += alpha*(az-z);
    valid = true;
    if (remaining) {
      sum += pitch(ax,ay,az);
      if (--remaining == 0) zero = sum / 50;
    }
    lean = fmaxf(0, pitch(x,y,z) - zero);
  }
  // Only >20 is a scoring boundary. Amber warns during the approach.
  int band() const { return lean > 20 ? 2 : lean >= 15 ? 1 : 0; }

  void encode(uint32_t now, char (&line)[160]) const {
    char value[16] = "null";
    // Keep decimal formatting independent of embedded printf float support.
    if (valid && !remaining) {
      int hundredths = int(lean*100+0.5f);
      snprintf(value,sizeof value,"%d.%02d",hundredths/100,hundredths%100);
    }
    snprintf(line,sizeof line,
      "{\"t\":%lu,\"state\":\"POSTURE\",\"angle\":0,\"force_g\":null,"
      "\"fsr_l\":0,\"fsr_r\":0,\"limit_g\":1200,\"lean\":%s}\n",
      (unsigned long)now,value);
  }
};
