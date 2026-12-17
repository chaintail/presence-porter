#pragma once
#include <math.h>
#include <stdint.h>

struct Acceleration {
  float g[3] = {NAN, NAN, NAN};

  void sample(const uint8_t bytes[6]) {
    for (int i = 0; i < 3; ++i) {
      // LIS3DH high resolution, ±2 g: signed 12-bit, left aligned, 1 mg/digit.
      int16_t word = int16_t(bytes[2*i] | (bytes[2*i+1] << 8));
      float value = (word >> 4) * .001f;
      // One pole, alpha 0.5 at 50 Hz gives a 5.75 Hz cutoff.
      g[i] = isfinite(g[i]) ? .5f * (g[i] + value) : value;
    }
  }
};
