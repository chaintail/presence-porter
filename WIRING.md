# Bench wiring

English · [ไทย](WIRING.th.md) · [繁體中文（台灣）](WIRING.zh-TW.md)

![Power and signal schematic](wiring.svg)

Use **one** controller column. In wireless mode the Wio needs only USB power. The XIAO, Sensor Kit shield and camera can stay disconnected. Never tie two PWM outputs together.

| Connection | ESP32 Dev Module GPIO | Possible UNO header¹ | Wio name | Wio physical pin² |
|---|---|---|---|---|
| Servo signal | 18 | D13 | D2 | 16 |
| HX711 DT / DOUT | 25 | D3 | D3 | 18 |
| HX711 SCK / CLK | 26 | D2 | D4 | 22 |
| Left pad divider | 34 (ADC1) | A3 | A0 | 13 |
| Right pad divider | 35 (ADC1) | A2 | A1 | 15 |
| NC emergency switch to GND | 27 | D6 | D5 | 32 |
| HX711 and divider positive | 3V3 | 3V3 | 3V3 | 1 or 17 |
| Shared return | GND | GND | GND | 6 or 9 |
| Servo red positive | Separate switched supply | Same | Same | No header pin |

¹ Provisional [D1 R32 reference](https://www.espboards.dev/esp32/d1-uno32/) only. The MakeRobo EUNO mapping is unverified. Check printed IO numbers or its schematic before applying power. Firmware uses GPIO numbers. Keep 5 V shields unplugged. Use a classic ESP32 with BLE, 4 MB flash and these exposed pins.

² Check the [Wio manual, pinout spread](https://files.seeedstudio.com/wiki/Wio-Terminal/res/Wio-Terminal-User-Manual.pdf#page=6) against the back header. Locate pin 1 before counting. Leave the analog Grove port sharing A0/A1 free.

## Common ESP32 UNO D1 R32 header

**Confirm against the silk on your board.** Uncomment `#define BOARD_UNO_R32` in lift_esp32.ino with ESP32 Dev Module selected. The profile names the same six GPIOs by UNO header position. Check [Espressif’s variant file](https://github.com/espressif/arduino-esp32/blob/2.0.17/variants/d1_uno32/pins_arduino.h) before adapting a clone. SDA and SCL are separate from A4 and A5.

| UNO | GPIO | UNO | GPIO | UNO | GPIO |
|---|---:|---|---:|---|---:|
| D0 / RX | 3 | D7 | 14 | A0 | 2 |
| D1 / TX | 1 | D8 | 12 | A1 | 4 |
| D2 | 26 | D9 | 13 | A2 | 35 |
| D3 | 25 | D10 / SS | 5 | A3 | 34 |
| D4 | 17 | D11 / MOSI | 23 | A4 | 36 |
| D5 | 16 | D12 / MISO | 19 | A5 | 39 |
| D6 | 27 | D13 / SCK | 18 | SDA / SCL | 21 / 22 |

## Servo supply options • easiest first

Exactly 6 V is optional. Check the actual servo's voltage range. For **every option**, power the logic separately by USB, never from or through the board's 5 V pin. Join servo and controller grounds. Place a **1000 µF** electrolytic rated ≥10 V at the servo plug, striped lead to negative.

1. **5 V USB power bank or phone charger, ≥3 A on one port.** Use a current-rated USB breakout or a disconnected spare USB cable cut to expose power and ground. Insulate data wires separately and check polarity with a meter. Use a compliant 5 V breakout for USB-C. Expect less torque than at 6 V, usually adequate for a 0.5 kg doll at 100 mm. Typical ports limit at 2–3 A. Check voltage under load and watch for [power bank shutoff at low current](https://service.anker.com/au/article-description/What-is-Trickle-Charging-Mode).
2. **5 V or 6 V, 5 A DC adapter** with a matching barrel-jack-to-screw-terminal adapter rated for the current. Verify polarity.
3. **5 A UBEC or step-down converter** set to 6 V from a suitably rated 9–12 V adapter. Measure the output before connecting the servo. Keep input voltage off the servo.
4. **4 × AA holder** with four matched NiMH cells (4.8 V nominal) or alkaline cells (6 V nominal). Check fresh-pack voltage and sag under load. Use a high-current holder and stop if it heats or the servo stalls.

[DS3218](https://www.dsservo.com/d_file/DS3218%20datasheet.pdf#page=2) and [DS3225](https://www.dsservo.com/d_file/DS3225%20datasheet.pdf#page=2) list 18 and 21 kgf·cm stall torque at 5 V respectively. About 20 and 23 at 6 V are estimates interpolated from 5 and 6.8 V. Allow margin for sustained loads. See [servo supply and grounding](https://learn.adafruit.com/using-servos-with-circuitpython/hardware).

## Power up in stages

1. Disconnect power and remove the horn. Power the selected MCU by USB. Keep servo power off during flashing, resets and serial port changes. Confirm the supply voltage and polarity with a meter before connecting any load.
2. Route the chosen supply positive through an accessible DC-rated cutoff to servo positive. Connect the servo return directly to supply negative. Run a separate wire from that point to MCU ground. Use appropriately rated terminals and wire for motor current. Keep that current out of breadboards and Dupont leads. **Never use a board's 5 V pin for the servo.** See [Adafruit's separate servo supply guidance](https://learn.adafruit.com/adafruit-16-channel-servo-driver-with-raspberry-pi/hooking-it-up).
3. Across the servo plug downstream of the switch, fit a 1000 µF electrolytic rated at least 10 V, positive to servo supply positive and striped negative to return. Check the servo lead order. Confirm it accepts 3.3 V PWM or add a suitable logic buffer. Only one high-torque servo runs from this supply.
4. Wire a latching normally closed contact between ESTOP and ground. Internal pull-up means pressing it or breaking a wire requests ESTOP. The firmware freezes the requested position and can leave torque applied. For actual power removal use a separate rated cutoff or a second isolated, suitably rated NC pole in the servo positive lead. Keep servo voltage away from the input. Support the load before cutting power since the arm can fall. Keep fingers clear. Use a doll only.
5. Use a 3.3 V compatible HX711 breakout. Tie both logic and excitation supply inputs to 3V3 if split and supported. Wire the full bridge by the cell datasheet to E+, E−, A+, A−. Common colors are red, black, green, white respectively, but verify each. Use channel A, gain 128. Keep twisted sensor wiring away from the servo cable. The default 10 samples/s mode repeats values in 20 Hz telemetry.
6. For each underarm wire 3V3 → FSR402 → ADC junction → 10 kΩ → GND. Pressure raises the raw count. Insulate the two tails and strain-relieve. Omit the pads with USE_PADS set to 0 or leave the pulldowns installed. The pads warn about grip and do not substitute for the load limit.
7. With the servo rail off, test the switch, USB RESET and sensor values first. Power the unloaded servo, center it, isolate power again, then fit the horizontal arm with the doll removed. Confirm direction, end clearance and cutoff before loading.
