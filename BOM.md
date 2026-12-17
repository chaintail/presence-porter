# Shopping list • Build A plus two pads

English · [ไทย](BOM.th.md) · [繁體中文（台灣）](BOM.zh-TW.md)

Wait for the owner to pick the build. The plan targets ordering by noon ICT, 16:00 latest. These are estimates from [the plan](../docs/robot-plan.md), in Thai baht, before shipping. Verify local stock, connector types, ratings and actual prices before ordering.

| Item | Qty | Each ฿ | Total ฿ | English search | คำค้นภาษาไทย |
|---|---:|---:|---:|---|---|
| DS3218 or DS3225, 180° positional, 25T, metal gears | 2 incl. spare | 350 | 700 | DS3225 25kg 180 degree servo 6V | เซอร์โวแรงบิดสูง เฟืองโลหะ 25 กก. 180 องศา |
| 80 × 12.7 × 12.7 mm 5 kg full bridge and 3.3 V HX711 | 2 sets | 150 | 300 | 5kg bar load cell M4 M5 HX711 | โหลดเซลล์แบบแท่ง 5 กก. พร้อม HX711 |
| Classic ESP32, 4 MB, USB | 2 incl. spare | 220 | 440 | ESP32 WROOM 32 DevKit USB | บอร์ดพัฒนา ESP32 WROOM 32 |
| Dedicated supply (option 2 priced) | 1 | 250 | 250 | 5V or 6V 5A DC adapter barrel jack screw terminal | อะแดปเตอร์ไฟตรง 5 หรือ 6 โวลต์ 5 แอมป์ ขั้วต่อแบบสกรู |
| Capacitor, cutoff, matching jack | 1 set | 100 | 100 | 1000uF 16V electrolytic DC switch jack 5A | ตัวเก็บประจุ 1000 ไมโครฟารัด 16V สวิตช์ แจ็คไฟ DC |
| Aluminum tapped disc horn and bracket | 2 sets | 120 | 240 | 25T round servo horn M3 standard bracket | จานเซอร์โวอลูมิเนียม 25 ฟัน พร้อมขายึด |
| Doll and rice or sand in sealed bags | 1 | 300 | 300 | soft doll weighted filling | ตุ๊กตาผ้า ถุงข้าวสาร ถุงทราย |
| FSR402, one per underarm | 2 | 280 | 560 | FSR402 force sensitive resistor | เซ็นเซอร์วัดแรงกด FSR402 |
| 10 kΩ divider resistors from stock | 2 | 0 | 0 | 10k ohm resistor | ตัวต้านทาน 10 กิโลโอห์ม |
| **Plan subtotal** | | | **2,890** | | |

## Servo supply options • easiest first

Exactly 6 V is optional. Check the actual servo's voltage range. For **every option**, power the logic separately by USB, never from or through the board's 5 V pin. Join servo and controller grounds. Place a **1000 µF** electrolytic rated ≥10 V at the servo plug, striped lead to negative.

1. **5 V USB power bank or phone charger, ≥3 A on one port.** Use a current-rated USB breakout or a disconnected spare USB cable cut to expose power and ground. Insulate data wires separately and check polarity with a meter. Use a compliant 5 V breakout for USB-C. Expect less torque than at 6 V, usually adequate for a 0.5 kg doll at 100 mm. Typical ports limit at 2–3 A. Check voltage under load and watch for [power bank shutoff at low current](https://service.anker.com/au/article-description/What-is-Trickle-Charging-Mode).
2. **5 V or 6 V, 5 A DC adapter** with a matching barrel-jack-to-screw-terminal adapter rated for the current. Verify polarity.
3. **5 A UBEC or step-down converter** set to 6 V from a suitably rated 9–12 V adapter. Measure the output before connecting the servo. Keep input voltage off the servo.
4. **4 × AA holder** with four matched NiMH cells (4.8 V nominal) or alkaline cells (6 V nominal). Check fresh-pack voltage and sag under load. Use a high-current holder and stop if it heats or the servo stalls.

[DS3218](https://www.dsservo.com/d_file/DS3218%20datasheet.pdf#page=2) and [DS3225](https://www.dsservo.com/d_file/DS3225%20datasheet.pdf#page=2) list 18 and 21 kgf·cm stall torque at 5 V respectively. About 20 and 23 at 6 V are estimates interpolated from 5 and 6.8 V. Allow margin for sustained loads. See [servo supply and grounding](https://learn.adafruit.com/using-servos-with-circuitpython/hardware).

## Check stock or add separately

| Extra | Qty | English search | คำค้นภาษาไทย |
|---|---:|---|---|
| Latching emergency switch with NC logic contact | 1 | mushroom emergency stop NC twist release | สวิตช์หยุดฉุกเฉิน หัวเห็ด หน้าสัมผัส NC |
| Power wiring and terminals rated for supply current | 1 set | DC screw terminal stranded power wire | ขั้วต่อสายไฟแบบขันสกรู สายไฟฝอย |
| M3, M4, M5 hardware per measured stack, washers, nuts | 1 set | metric machine screw assortment | ชุดสกรู น็อต แหวนรอง M3 M4 M5 |
| Base, plywood, foam, metal angles, clamps or filament | 1 set | plywood foam L bracket clamp | ไม้อัด โฟม ฉากเหล็ก แคลมป์จับไม้ |
| Known calibration mass | 1 | 500g calibration weight | ตุ้มน้ำหนักมาตรฐาน 500 กรัม |

The ฿5,000 budget leaves ฿2,110 before extras. Reuse a verified EUNO or use the Wio alone to skip the ESP32 purchase (฿2,450 plan subtotal). A 6 V 5 A UBEC needs its own suitable upstream supply. Check USB data cables, header leads, breadboard, meter and tools from [inventory](HARDWARE-ON-HAND.md). The Wio, XIAO Sense and starter kit are on hand. No additional camera or motor driver is required.
