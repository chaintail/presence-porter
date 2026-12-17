# XIAO flap lift

In Arduino IDE select **XIAO_ESP32S3** from the Espressif ESP32 package, enable **USB CDC On Boot**, and install **U8g2** by oliver. Open `lift_xiao.ino`. The servo and HX711 drivers are built in.

| Connection | XIAO expansion board |
| --- | --- |
| Servo signal | A0 Grove D0, adjustable with `PIN_SERVO` |
| Servo power | Separate regulated 5 V supply, common ground with XIAO |
| HX711 DT / SCK | UART Grove D7 (RX) / D6 (TX) |
| HX711 VCC / GND | 3V3 / GND. Check the Grove supply before connecting. |
| 5 kg cell | Match excitation E+/E− and signal A+/A− to the HX711 |
| SSD1306 OLED | Onboard I²C D4 SDA / D5 SCL, 0x3C |
| Button / buzzer | Onboard D1 active low / A3 |

## First run

1. Flash with `LOAD_CELL_FITTED 0`. With the linkage free and unloaded, tap the button to check direction and travel. Adjust `ANGLE_DOWN` and `ANGLE_UP` (90° and 120° initially) before attaching the linkage. Force protection is off in this mode.
2. Power off. Bolt one end of the bar to the flap with a spacer so the bar floats 2–3 mm above it. Point the arrow toward the load. Fix the pad to the free end. Keep everything else clear of the bar.
3. Wire the HX711, set `LOAD_CELL_FITTED 1` and flash again. Leave the pad empty at boot for automatic tare. At DOWN, hold the button for over 1.5 s or send `t`. Wait for `# tared`.
4. Place a known weight on the pad and let it settle. Send `c 345` for a full 330 ml can (about 345 g), or use a phone's weight in grams from its specs. Verify the reading and remove the weight. Copy the printed signed factor into `CAL_COUNTS_PER_G` and reflash to retain it. Zero blocks lifting until calibrated.
5. Set the total load limit with `l 300` (300 g default). Place the doll on the pad and check that its resting load is below the limit.
6. Tap to lift. Press gently on the pad until the reading crosses the limit. Check for a beep, up to 4° of backoff and an inverted STOP that stays latched. Release pressure and tap to return down. Repeat at UP and while lowering.

## Controls

Tap to reverse direction. Tare and calibrate only at DOWN. USB serial at 115200 sends `ms,force_g,angle,state` at 10 Hz. The angle is commanded. Unavailable readings show as `nan` on USB and `--` on screen.

Send one command per line. Use `u` to lift, `d` to lower or clear STOP after unloading, and `s` to stop in place. The `c` and `l` settings last until reboot. A stale or invalid cell reading also trips STOP above DOWN. Restore the signal before resetting.
