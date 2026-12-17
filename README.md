# Doll lift • morning bench guide

English · [ไทย](README.th.md) · [繁體中文（台灣）](README.zh-TW.md)

## Two builds in this repository

| Build | Board | Start here |
|---|---|---|
| **Flap lift**: micro servo raises a hinged flap; load cell on the flap stops the lift at a force limit | XIAO ESP32-S3 on the Seeed XIAO Expansion Board | [firmware/lift_xiao/README.md](firmware/lift_xiao/README.md) |
| **Arm lift (Build A)**: large servo, the load cell is the arm | ESP32 dev board or Wio Terminal | this page, [BOM](BOM.md), [wiring](WIRING.md) |

The force chart page is [web/index.html](web/index.html). The build page with pictures is [pack.html](pack.html).

Build A plus two optional underarm pads. The owner can decide on hardware before buying or printing. Start with [BOM](BOM.md), [wiring](WIRING.md) and [mechanics](mechanics/README.md). No camera, XIAO or cloud service is needed.

**Use only with a soft doll and a supervised bench.** Keep hands clear. Support the torso against falls. Leave the servo supply switched off during uploads, resets and port changes. The first PWM command assumes a horizontal arm at 1500 µs. With no position feedback, initial centering can jump. Center with the horn removed. Software STOP and ESTOP can leave holding torque. Fit a reachable physical power cutoff.

## Pick a route

| Route | Flash | Connect |
|---|---|---|
| Full | [ESP32](firmware/lift_esp32/lift_esp32.ino), then [Wio](firmware/wio_display/wio_display.ino) with STANDALONE 0 | Sensors and PWM on ESP32, Wio on USB power only |
| No Wio or radio trouble | ESP32 only | USB monitor or [dashboard](web/index.html) |
| No extra ESP32 | Wio with STANDALONE 1 | Wio header, its controls and optional USB dashboard |
| Mechanics first | On the board driving the servo set USE_CELL 0 and USE_PADS 0 | Unloaded only. Force limiting is disabled. Restore flags and reflash before adding weight. |
| Pads only | USE_CELL 0, USE_PADS 1 | Leave servo disconnected. Watch the two pad channels. |

For an UNO-style ESP32, check the [R32 pin map](WIRING.md#common-esp32-uno-d1-r32-header) before enabling `#define BOARD_UNO_R32`. Edit the numeric defaults near the top of each sketch. Both controllers use [Lift.h](firmware/common/Lift.h) via relative symlinks. Keep the directory tree intact. If a Windows checkout turns the links into text files, copy the common header over each sketch's Lift.h before opening the IDE.

The dashboard supports English, ไทย and 繁體中文. The Wio stays in English because the built-in font lacks Thai and Traditional Chinese glyphs.

The remote Wio uses Wi-Fi WebSocket through Seeed's [eRPC stack](https://wiki.seeedstudio.com/Wio-Terminal-Network-Overview/). It carries a whole JSON line in one message, shares the browser endpoint and avoids BLE central discovery, notification subscription and reassembly on the Wio. This is a reliability choice for this build. There has been no comparative radio test.

## Half-hour plan • ICT

Two people can split electronics and mechanics. A third can own the last column. With two, use USB first and add the Wio after the lift works.

| Start | Electronics | Mechanics | Display and tests |
|---|---|---|---|
| 09:00 | Pick route, install cores, USB only | Check stock, measure horn and cell | Check Wio RTL firmware and libraries |
| 09:30 | Wire NC switch, flash unloaded mode | Adjust CAD, start print or cut ply | Flash Wio and check AP |
| 10:00 | Verify ESTOP and 50 Hz signal | Mount supply cutoff and capacitor | Open chart, check buttons |
| 10:30 | Center bare servo, check sweep | Clamp bracket and check clearances | Test STOP and link loss |
| 11:00 | Wire HX711 with power off | Fit fixed end and free saddle | Wire both pad dividers |
| 11:30 | Restore sensor flags, flash | Align arm, secure loose wires | Confirm raw pad ranges |
| 12:00 | Tare and calibrate | Supply known masses | Compare screen and plot |
| 12:30 | Check repeatability and noise | Check changing lever angle | Set pad threshold |
| 13:00 | Break, isolate servo power | Check print and fasteners | Save test notes |
| 13:30 | Recheck zero after assembly | Fit foam and supported doll | Check warning placement |
| 14:00 | Run unloaded sweep | Verify clearance through arc | Observe angle and force |
| 14:30 | Test light shoulder lift | Increase toward 0.5 kg | Check rise and settling |
| 15:00 | Low-limit trip test | Verify controlled descent | Confirm alarm and plot |
| 15:30 | Sensor-loss and E-stop tests | Verify catch and cutoff | Confirm reset procedure |
| 16:00 | Increase mass only if justified | Check fasteners, heat and flex | Optional tilt and BLE |
| 16:30 | Recheck calibration and limit | Secure base, remove pinch access | Rehearse demo and fallback |

## Arduino IDE 2 setup

In Preferences add these Boards Manager URLs, one per line.

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
```

Install only the packages needed for the selected route. Versions below are those used for the compile checks.

| Target | Boards Manager and Tools | Library Manager |
|---|---|---|
| ESP32 | esp32 by Espressif Systems **2.0.17**, ESP32 Dev Module, 4 MB, **Huge APP (3MB No OTA/1MB SPIFFS)** | WebSockets by Markus Sattler 2.6.1. Core includes BLE, WiFi and WebServer. |
| Either Wio mode | Seeed SAMD Boards **1.8.6**, Seeeduino Wio Terminal, default 120 MHz | Grove-3-Axis-Digital-Accelerometer-2g-to-16g-LIS3DHTR 1.2.4. Core includes Seeed_Arduino_LCD 1.6.0 and Wire. |
| Wio remote only | Same SAMD core, eRPC-compatible RTL8720 firmware | WebSockets 2.6.1, ArduinoJson 6.21.5, Seeed Arduino rpcWiFi 1.1.0 with dependencies |

The tested rpcWiFi dependencies were Seeed Arduino rpcUnified 2.1.4, Seeed Arduino FS 2.1.5, Seeed Arduino SFUD 2.0.2 and Seeed_Arduino_mbedtls 3.0.2. Follow the linked Seeed wireless guide if the module still has factory firmware. Stand-alone mode skips RTL setup. HX711 reading is built in. PWM uses ESP32 2.x LEDC or Wio TC1 on D2. No Servo or HX711 library is needed.

1. Open the chosen .ino in its folder. Set flags and select the board, partition where applicable and USB port. Use a data cable. Select Verify, then Upload. If the ESP32 stalls at Connecting, hold BOOT until writing starts. For Wio bootloader recovery slide the power switch to reset twice quickly and reselect the port.
2. Start the ESP32 first for the wireless route. Open Serial Monitor at **115200, Newline** on the motor board. Close it before using Web Serial. Opening a port may reset the board. Recheck zero, calibration and limit after every reset.
3. Wire the NC contact per [WIRING.md](WIRING.md). An open input at boot latches ESTOP and suppresses initial PWM. Close the contact and send USB **RESET** with the load supported. Once running, ESTOP freezes the existing pulse. Sensor loss while raised also requires restoring valid readings before reset.

## Calibration and operation

1. With the arm horizontal, unloaded, rigidly supported at its pivot and the saddle clear, check IDLE. The cell needs fresh conversions before tare. Force is null until calibrated. Send **TARE**. Wait for the USB sampling result (10 conversions, about a second at 10 Hz). A first tare alone leaves calibration incomplete.
2. Put a known 500 g mass at the saddle center without pressing on the arm. After it settles send **CAL 500** over USB. Use the actual mass in whole grams. The second 10-reading mean gives signed counts per gram relative to the empty reading. A span below 100 counts is rejected. Look for `ready` and about +500 g. If absent check E/A wiring, excitation, saturation and load path.
3. Remove the mass. Check near zero and repeat with a different known weight. TARE at IDLE updates zero while retaining scale. Calibration and limit live in RAM. Repeat both points on reboot. Never tare under load.
4. Set **LIMIT 1200** or a lower tested integer in 1–5000 g. The default 1200 g is a demo setting, not a certified safety threshold. Force is signed gram-force equivalent. Either polarity trips by magnitude. At or above limit UP is inhibited. While raising or holding, the controller freezes in LIMIT_STOP for 400 ms, then lowers. UP remains locked until home and below 90% of the limit. Inspect the path first. Automatic descent assumes down relieves contact.
5. **UP** ramps toward 45 nominal degrees. **DOWN** returns to zero. **STOP** holds the current command, with the automatic limit response taking priority. The ramp is 30°/s² to 16°/s, or 12°/s during automatic return. The 1500–1950 µs mapping assumes 10 µs/degree. Verify actual direction and travel. Telemetry angle is commanded, with no encoder feedback.
6. Wio C sends UP, B STOP, A DOWN. Green changes to amber near 70% and red near 90%. LIMIT_STOP sounds the buzzer. Either pad above 1700 of 4095 shows **wrong hold**. Tune WRONG in the Wio sketch and the matching value in the HTML using observed counts. Center-click the 5-way switch while level to toggle tilt if the LIS3DHTR responds. Y tilt above ±0.15 g requests proportional speed with signed JOG percentages. Return level to stop. Top keys leave tilt mode. Check direction unloaded.

## Connections and protocol

- **Phone or laptop** — join `DollLift`, password `liftbench26`. Stay connected despite no internet. Open [the ESP32 page](http://192.168.4.1/) over plain HTTP and tap Wi-Fi. WebSocket is `ws://192.168.4.1:81/`. No external assets or build required. After editing web/index.html run `sh web/embed.sh` to refresh the bundled Page.h and reflash the ESP32.
- **USB** — open web/index.html locally in desktop Chromium with Web Serial available, or serve web/ on localhost. Click USB and select the motor board. Setup offers tare, calibration and limit. Use Serial Monitor for RESET. Stand-alone Wio supports USB only.
- **BLE** — connect to DollLift with a Nordic UART client. Service UUID `6e400001-b5a3-f393-e0a9-e50e24dcca9e`, write RX ending in first group 0002, subscribe TX 0003. One complete short command per write or WebSocket text frame, optional trailing newline. Reassemble notifications of up to 20 bytes through LF. USB uses LF with optional CR. Commands are uppercase. USB messages starting with # are diagnostics.
- **Control ownership** — use one operator. AP clients and nearby BLE clients can command motion. Change the AP credentials in both sketches if sharing space. UP and DOWN are latched and continue on link loss. JOG alone expires after 350 ms. A stale display cannot be relied on to stop motion. Keep the hardware cutoff in reach.
- **Telemetry** — 20 Hz target, milliseconds since boot, raw 12-bit pads, force in grams or null, zero pads if disabled. The network keeps the latest frame if blocked. Actual radio throughput and sensor update rate can be lower.

```json
{"t":12550,"state":"RAISING","angle":18.4,"force_g":530,"fsr_l":310,"fsr_r":221,"limit_g":1200}
```

## Bench acceptance

- [ ] Verify chosen servo voltage and polarity, capacitor stripe, cutoff, common ground and no motor current through logic. Support the load independently.
- [ ] With servo disconnected inspect PWM on a logic analyzer. Check 20 ms period, center and travel, including during Wio buzzer operation. Open NC while moving, verify ESTOP, release and verify no automatic restart.
- [ ] Test both endpoints and STOP with no load. Check direction, soft start, free span, clearance and fasteners. Re-enable the cell before loading.
- [ ] Check two known weights and return to zero. Check for servo-induced noise. With servo disconnected simulate missing DOUT while raising and verify ESTOP. Restore wiring with power off.
- [ ] Press each pad independently. Check the correct chart trace and warning. Exercise USB, WebSocket and BLE commands individually, Wio reconnect, stale display and tilt timeout.
- [ ] With a supported light load in HOLD reduce LIMIT below its current reading. Check LIMIT_STOP, alarm, automatic return, lockout and re-arm. Restore the chosen limit. Never test by trapping a hand.
- [ ] Run repeated brief lifts. Stop for heating, buzzing, excessive deflection, sensor drift or resets. If uncertain, demonstrate sensing with motor supply off.

## Reproduce checks

From robot/ with the listed cores and libraries installed, these are the build targets. For unloaded variants add `-DUSE_CELL=0 -DUSE_PADS=0` to the same compiler.cpp.extra_flags value. Use separate build paths if compiling variants concurrently.

```sh
arduino-cli compile -b esp32:esp32:esp32:PartitionScheme=huge_app firmware/lift_esp32
arduino-cli compile -b esp32:esp32:esp32:PartitionScheme=huge_app --build-property 'compiler.cpp.extra_flags=-DBOARD_UNO_R32' firmware/lift_esp32
arduino-cli compile -b Seeeduino:samd:seeed_wio_terminal firmware/wio_display
arduino-cli compile -b Seeeduino:samd:seeed_wio_terminal --build-property 'compiler.cpp.extra_flags=-DSTANDALONE=1' firmware/wio_display
g++ -std=c++17 -Itests tests/control.cpp -o /tmp/lift-test && /tmp/lift-test
```

Arduino CLI 1.6.0 compiled the ESP32 normal, BOARD_UNO_R32 and unloaded variants, Wio remote and Wio stand-alone normal and unloaded variants. Host tests simulate GPIO, time and HX711 data. Chromium checks used simulated WebSocket and Web Serial. OpenSCAD exported three solids. **No boards were attached.** Uploads, real timing, power, radio coexistence, display, tilt, buzzer, calibration accuracy, physical fit, torque and stop behavior all require the bench checks above.

## Bedside privacy gate

For the independent XIAO or UNO-form ESP32 switch, see [wiring and builds](firmware/privacy_gate/README.md), the [English quick guide](firmware/privacy_gate/QUICK-GUIDE.en.md) and [optional skeleton build status](firmware/privacy_skeleton/README.md).
