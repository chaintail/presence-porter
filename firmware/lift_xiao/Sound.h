#pragma once
#include <stdint.h>

// Track peaks in short windows so waveform zero crossings don't reset the hold.
struct Sound {
  int level = 0;
  float baseline = -1;
  int peak = 0;
  uint32_t window = 0, loudSince = 0, quietSince = 0;
  bool loud = false, muted = false;

  void mute(uint32_t now) {
    muted = true;
    quietSince = now;
    loud = false;
    peak = 0;
  }

  bool sample(uint32_t now, int adc, bool armed) {
    if (!armed) loud = false;
    if (muted && now - quietSince >= 300) {
      muted = false;
      peak = 0;
      window = now;
    }
    if (baseline < 0) {
      baseline = adc;
      window = now;
    }
    if (adc > peak) peak = adc;
    if (now - window < 10) return false;
    window = now;
    level = peak > baseline ? peak - int(baseline) : 0;
    if (!muted) baseline += (peak - baseline) / 256;
    peak = 0;
    if (!armed || muted || level < SOUND_THRESHOLD) {
      loud = false;
      return false;
    }
    if (!loud) loudSince = now;
    loud = true;
    return now - loudSince >= SOUND_HOLD_MS;
  }
};
