# Bedside privacy gate

Dedicated board and maintained switch. This sketch does not use the camera, Wi-Fi or lift. See the [resident guide](QUICK-GUIDE.en.md) and [browser handoff](../../GATE-INTEGRATION.md).

## WIRING

Disconnect power. Use one maintained switch, one external LED and one 220 Ω resistor from the kits, plus jumper wires. The external LED is optional if the onboard user light is visible.

| Connection | XIAO ESP32-S3 Sense | UNO-form classic ESP32, D1 R32 mapping |
|---|---|---|
| Switch to GND | D0 / GPIO1 | D2 / GPIO26 |
| Mirror LED via 220 Ω | D1 / GPIO2 | D3 / GPIO25 |
| Onboard light | GPIO21, active low | GPIO2, active high if fitted |
| Optional Grove buzzer signal | D3 / GPIO4 | D6 / GPIO27 |

- Connect switch common to GND and the OPEN throw to the switch pin. Leave the PRIVATE throw disconnected. The internal pull-up selects PRIVATE on a broken wire. A short to ground can falsely indicate OPEN after arming. Label both positions and test them. A momentary button would require holding for OPEN.
- Wire mirror pin → resistor → long LED leg, short leg → GND. Use the mirror on an unverified UNO variant. Confirm the EUNO header against its GPIO silk before connecting. The R32 layout is an assumption.
- Optional 3.3 V compatible Grove buzzer via Dupont leads, red to 3V3, black to GND, yellow to signal, white unused. Avoid the 5 V shield. Enable GATE_BUZZER for an 80 ms, 2 kHz chirp.
- Use USB data at 115200 baud. On XIAO leave USB CDC on boot enabled. The UNO uses its USB serial bridge. A Wio Terminal could use its display, buzzer, a maintained Grove-port switch and USB serial with the same protocol. Its SAMD watchdog and RTL radio need a separate port.

## Build and check

Arduino CLI 1.6.0, Espressif 2.0.17 (bundled BLE), ArduinoJson 6.21.5. Run from robot/. Keep concurrent build paths separate.

```sh
arduino-cli compile --build-path /tmp/gate-build-xiao -b esp32:esp32:XIAO_ESP32S3 firmware/privacy_gate
arduino-cli compile --build-path /tmp/gate-build-uno -b esp32:esp32:esp32:PartitionScheme=huge_app --build-property 'compiler.cpp.extra_flags=-DBOARD_UNO_R32' firmware/privacy_gate
arduino-cli compile --build-path /tmp/gate-build-buzz -b esp32:esp32:XIAO_ESP32S3 --build-property 'compiler.cpp.extra_flags=-DGATE_BUZZER' firmware/privacy_gate
g++ -std=c++17 -I"$HOME/Arduino/libraries/ArduinoJson/src" tests/gate.cpp -o /tmp/test-gate && /tmp/test-gate
(cd ../privacy && node --experimental-strip-types --test tests/gate.test.mjs)
```

For UNO with sound use both defines in one compiler.cpp.extra_flags value. Default XIAO compiled to 889,945 bytes flash and 44,228 bytes static RAM. UNO used 1,120,373 and 39,468 respectively. No flash upload or physical checks performed.

## Behavior and protocol

Every boot including brown-out or three-second task watchdog reset starts PRIVATE. No saved OPEN. Hold PRIVATE for 35 ms to arm, then OPEN for 35 ms to release. Loss of ground asserts PRIVATE immediately. A brief interruption after arming requires stable contact to reopen.

USB and BedsideGate Nordic UART use UTF-8 JSON with LF (CRLF accepted). Service 6e400001-b5a3-f393-e0a9-e50e24dcca9e, RX 6e400002 and TX 6e400003 with the same suffix. Write RX with response, subscribe to TX, join chunks of up to 20 bytes through LF. Use one bedside sender across the two transports. BLE is unauthenticated. Nearby clients can spoof viewing reports, and a counterfeit board could claim OPEN. Use a trusted, supervised bench.

- Board sends `{"t":1250,"gate":"private","seq":5,"watchers":0}` at startup, every 250 ms and on changes. Milliseconds and sequence wrap at 32 bits. Sequence restarts at zero on reset. Reconnect the browser after reset if it rejects a sequence rollback.
- Bedside sends `{"watchers":1,"operator":"Mai"}` every 250 ms. Count 0–255, name up to 64 UTF-8 bytes, empty for zero, 192 bytes maximum before LF. Use the most recent joiner's stable identifier, changing it on a new join. The board never echoes names. Increased count or changed nonempty name triggers two flashes and optional chirp. A single name cannot distinguish a departing operator replaced in the report from a new join.
- Steady for zero, one second on and one off for any positive count. Fast 5 Hz fault until first valid report or after 1000 ms without one. On fault the stored count clears to zero and viewing status is unknown. Reports cannot change the switch. The browser separately withholds on missing board traffic. These lights describe reported receivers, not gate position.

Bench check each transport separately. Start with OPEN, verify PRIVATE, cycle both positions, disconnect the switch and reset while OPEN. Check zero, repeated one, changed name and two watchers. Stop reports and then unplug the board to check both timeouts. Confirm the outgoing privacy card, independent privacy controls, and recovery on the actual bedside device before use.
