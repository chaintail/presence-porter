#!/bin/sh
set -eu
cd "$(dirname "$0")"
{ echo 'const char PAGE[] PROGMEM=R"lift('
  cat index.html
  echo ')lift";'
} >../firmware/lift_esp32/Page.h
