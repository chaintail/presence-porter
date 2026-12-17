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

## USB chart and controls

Close Serial Monitor. Open `web/index.html` in desktop Chrome or Edge, click **USB** and choose the XIAO (115200 baud). Check zero and limit after reconnecting. The chart receives JSON at 20 Hz. Arm shows servo travel from DOWN. Missing readings are `null` on USB and `--` on the OLED.

Tap to reverse or send one command per line. Use `UP` (`u`), `STOP` (`s`) or `DOWN` (`d`). At DOWN use `TARE` (`t`) or `CAL 345` (`c 345`). Calibration and `LIMIT 300` (`l 300`) last until reboot. A stale or invalid cell reading also trips STOP above DOWN. Restore the signal and unload before clearing STOP with DOWN.

## Flap tilt

Plug a Grove LIS3DHTR into an **I²C Grove** port shared with the OLED (D4/D5). Stick it flat on the flap. Set `ACCEL_FITTED 1` and flash. The driver checks 0x19 then 0x18. Hold the flap still at DOWN for boot or tare until the OLED shows about 0°.

USB fields `ax`, `ay` and `az` show acceleration along each sensor axis in g, including gravity (three decimals, 5.75 Hz low-pass), or `null` when unavailable.

Measure `TILT_GAIN` once. Lift unloaded, let the flap settle at UP and divide measured tilt by servo travel (e.g. 24° / 30° = 0.8). Set the gain and verify `tiltTarget` against `tilt` before setting `TILT_STOP_ENABLED 1`. The accelerometer and tilt stop both default off. A difference over 12° for 400 ms during LIFTING or UP latches STOP with reason `tilt`. Missing tilt disables this check.

## Sound pause

- Set `SOUND_FITTED 1` and plug the Grove Sound Sensor v1.6 into A0/D0. Place it near the doll’s head, away from the servo and buzzer.
- A0 and D0 share a pin. Move the servo signal and set `PIN_SERVO` to D8, D9, D10 or D2 with the SD slot empty.
- Watch `sound` in Serial Monitor. Set `SOUND_THRESHOLD` above normal room and motor noise. Start at 200 counts above background on the 12-bit ADC.
- After 80 ms of loud sound during LIFTING or UP, the lift beeps once and holds PAUSED. Tap or send UP to resume, or send DOWN to lower. Listening resumes 300 ms after motion starts or a beep ends.
