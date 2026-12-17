#pragma once
#include <stdint.h>

// Act on the first edge. Require a stable release before the next press.
struct Press {
  bool ready = false, released = false;
  uint32_t since = 0;
  bool update(bool down, uint32_t now) {
    if (down) {
      bool event = ready;
      ready = released = false;
      return event;
    }
    if (!released) since = now;
    released = true;
    if (now - since >= 35) ready = true;
    return false;
  }
};
