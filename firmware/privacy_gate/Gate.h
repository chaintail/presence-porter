#pragma once
#include <ArduinoJson.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct Report {
  uint8_t watchers;
  char name[65];
};

// One accumulator per transport. Discard an entire damaged line through LF.
struct Lines {
  char data[192];
  size_t used = 0;
  bool bad = false;

  bool feed(char c, Report &out) {
    if (c != '\n') {
      if (!c || used == sizeof data) bad = true;
      else data[used++] = c;
      return false;
    }
    size_t n = used;
    used = 0;
    if (bad) {
      bad = false;
      return false;
    }
    while (n && strchr(" \t\r", data[n-1])) --n;
    if (!n || data[n-1] != '}') return false;
    // ArduinoJson stops at the first object. Reject concatenated records.
    size_t end = 0;
    bool quoted = false;
    for (; end < n; ++end) {
      if (quoted && data[end] == '\\') ++end;
      else if (data[end] == '"') quoted = !quoted;
      else if (!quoted && data[end] == '}') break;
    }
    if (end != n-1) return false;
    StaticJsonDocument<384> doc;
    if (deserializeJson(doc, data, n) || doc.size() != 2 ||
        !doc["watchers"].is<uint8_t>() || !doc["operator"].is<const char*>()) return false;
    JsonString name = doc["operator"].as<JsonString>();
    if (name.size() >= sizeof out.name || strlen(name.c_str()) != name.size()) return false;
    out.watchers = doc["watchers"].as<uint8_t>();
    if (out.watchers && !name.size()) return false;
    strcpy(out.name, name.c_str());
    return true;
  }
};

struct Gate {
  bool open = false, armed = false, candidate = true;
  bool heard = false, announcing = false, dirty = true;
  uint32_t changed = 0, last = 0, arrival = 0, sent = 0, seq = 0;
  Report current{};

  void sample(bool grounded, uint32_t now) {
    if (candidate != grounded) {
      candidate = grounded;
      changed = now;
    }
    // Immediately withhold on contact loss. Require a stable PRIVATE
    // position after reset and a stable grounded contact to release.
    if (!grounded && open) {
      open = false;
      dirty = true;
    }
    if (now - changed >= 35) {
      if (!grounded) armed = true;
      else if (armed && !open) open = dirty = true;
    }
    if (heard && now - last >= 1000) {
      heard = announcing = false;
      current = {};
      dirty = true;
    }
    if (announcing && now - arrival >= 650) announcing = false;
  }

  void receive(const Report &r, uint32_t now) {
    last = now;
    heard = true;
    if (r.watchers != current.watchers || strcmp(r.name, current.name)) {
      dirty = true;
      if (r.watchers && (r.watchers > current.watchers || strcmp(r.name, current.name))) {
        arrival = now;
        announcing = true;
      }
      if (!r.watchers) announcing = false;
      current = r;
    }
  }

  bool lamp(uint32_t now) const {
    if (!heard) return now % 200 < 100;
    uint32_t age = now - arrival;
    if (announcing) return age < 100 || (age >= 200 && age < 300);
    return !current.watchers || now % 2000 < 1000;
  }
  bool beep(uint32_t now) const { return announcing && now - arrival < 80; }

  bool emit(uint32_t now, char (&line)[96]) {
    if (!dirty && now - sent < 250) return false;
    dirty = false;
    sent = now;
    snprintf(line, sizeof line,
      "{\"t\":%lu,\"gate\":\"%s\",\"seq\":%lu,\"watchers\":%u}\n",
      (unsigned long)now, open ? "open" : "private", (unsigned long)seq++, unsigned(current.watchers));
    return true;
  }
};
