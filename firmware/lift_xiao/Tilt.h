#pragma once
#include <Wire.h>
#include "Acceleration.h"
#include <math.h>

struct FlapTilt {
  uint8_t address = 0;
  bool settling = true;
  uint32_t started = 0;
  uint32_t last = 0, zeroStart = 0;
  float gravity[3] = {}, reference[3] = {};
  bool pending = true, initialized = false;

  bool read(uint8_t reg, uint8_t *bytes, size_t count) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    if (Wire.endTransmission(false) || Wire.requestFrom(address, count, true) != count)
      return false;
    while (count--) *bytes++ = Wire.read();
    return true;
  }

  bool write(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
  }

  void begin() {
    // U8g2 already started Wire on D4/D5.
    for (uint8_t addr : {0x19, 0x18}) {
      address = addr;
      uint8_t id;
      if (read(0x0f, &id, 1) && id == 0x33 &&
          write(0x23, 0x88) && write(0x20, 0x47)) { // BDU, high resolution, ±2 g, 50 Hz XYZ
        started = millis();
        return;
      }
    }
    address = 0;
  }

  void tare(uint32_t now) {
    zeroStart = now;
    pending = true;
    initialized = false;
  }

  float sample(uint32_t now, bool down, Acceleration &accel) {
    uint8_t bytes[6];
    if (!address || !read(0x28 | 0x80, bytes, 6)) {
      accel = Acceleration();
      return NAN;
    }
    // High-resolution startup takes seven output periods.
    if (settling && now - started >= 140) settling = false;
    if (!settling) accel.sample(bytes);
    float norm = 0;
    for (int i = 0; i < 3; ++i) {
      float raw = (int16_t)(bytes[2*i] | (bytes[2*i+1] << 8));
      gravity[i] = initialized ? gravity[i] + .25f * (raw - gravity[i]) : raw;
      norm += gravity[i] * gravity[i];
    }
    initialized = true;
    if (!norm) return NAN;
    norm = sqrtf(norm);
    if (pending) {
      // Let the servo settle at boot. Never zero during travel.
      if (!down) zeroStart = now;
      if (now - zeroStart < 400) return NAN;
      for (int i = 0; i < 3; ++i) reference[i] = gravity[i] / norm;
      pending = false;
    }
    float dot = 0;
    for (int i = 0; i < 3; ++i) dot += reference[i] * gravity[i];
    return acosf(fmaxf(-1, fminf(1, dot / norm))) * (180.0f / PI);
  }
};
