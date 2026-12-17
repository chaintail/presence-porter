#pragma once
#include <math.h>
#include "Gate.h"
#include "Press.h"

enum class View { Private, Alone, Filtered };
struct Bedside {
  Gate gate;
  Lines input;
  char lift[192];
  size_t used = 0;
  Press toggle, stop;
  bool requested = false, joined = false, withheld = false;
  bool measured = false, notice = false;
  uint32_t forceAt = 0, stopAt = 0;
  int width = 0;

  View view() const {
    if (!gate.open || !gate.heard) return View::Private;
    return gate.current.watchers ? View::Filtered : View::Alone;
  }

  bool tick(uint32_t now, bool a, bool c) {
    bool wasOpen = gate.open;
    gate.sample(requested, now);
    bool pressed = toggle.update(a, now);
    // A silent sender cannot keep an OPEN grant or pre-authorize a reconnect.
    if (!gate.heard) requested = false;
    else if (pressed && gate.armed) requested = !requested;
    gate.sample(requested, now);
    if (wasOpen && !gate.open) withheld = true;
    if (now - forceAt >= 2000) measured = false;
    if (now - stopAt >= 1200) notice = false;
    if (!stop.update(c, now)) return false;
    notice = true;
    stopAt = now;
    return true;
  }

  void feed(char c, uint32_t now) {
    // Gate's zero-copy JSON parser mutates its buffer. Copy complete lines only.
    char frame[sizeof input.data];
    size_t n = c == '\n' && !input.bad ? input.used : 0;
    if (n) memcpy(frame, input.data, n);
    Report report{};
    if (input.feed(c, report)) {
      if (!gate.current.watchers && report.watchers) joined = true;
      gate.receive(report, now);
    } else if (n) {
      force(frame, n, now);
    }
  }

  // The lift UART is never a source of operator reports.
  void liftByte(char c, uint32_t now) {
    if (c == '\n') {
      if (used && used <= sizeof lift) force(lift, used, now);
      used = 0;
    } else if (used < sizeof lift && c) lift[used++] = c;
    else used = sizeof lift + 1;
  }

  void force(char *frame, size_t n, uint32_t now) {
    StaticJsonDocument<384> doc;
    if (deserializeJson(doc, frame, n) || !doc["state"].is<const char*>() ||
        !doc["limit_g"].is<int>() || doc["limit_g"].as<int>() <= 0 ||
        !doc.containsKey("force_g")) return;
    measured = doc["force_g"].is<float>();
    if (!measured) return;
    float ratio = fabsf(doc["force_g"].as<float>()) / doc["limit_g"].as<int>();
    width = ratio >= 1 ? 304 : int(304 * ratio);
    forceAt = now;
  }
};
