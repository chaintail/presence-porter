# Wio Terminal for forward lean

## Install and flash

1. In Arduino IDE preferences, add `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json` to Additional Boards Manager URLs.
2. Install **Seeed SAMD Boards 1.8.6** and select **Seeeduino Wio Terminal**. TFT_eSPI and Wire come with the board. In Library Manager install **Grove-3-Axis-Digital-Accelerometer-2g-to-16g-LIS3DHTR 1.2.4**.
3. Keep the repository link to Press.h intact. Open `wio_posture.ino`, connect the Wio by USB data cable, select its port and click **Upload**. Close Serial Monitor.

## Fit and zero

Secure the Wio flat against the upper back, screen facing out and top buttons up. Leave enough cable slack for movement. Stand upright, press **A** once and hold still for one second. Repeat whenever the strap shifts. B, C and the five-way switch are unused.

Check that the angle is near zero upright and increases as you bend forward. If it does not, check the fit and zero again before practice. If **Check sensor** persists, reconnect the board.

## Connect in desktop Chrome

Open the training game on localhost or HTTPS. On the rig panel select **Connect posture sensor** and choose the Wio port. Check **Forward lean** as you move. The lift can use its own connection. Select **Disconnect posture sensor** to release the port before flashing again.

The board reads acceleration 50 times per second and sends lean 20 times per second. The bar is green below 15°, amber from 15° through 20°, and red above 20°. Amber gives an early warning. The game checks sustained lean above 20° together with knees below 15°. The Wio measures only lean. During calibration, on disconnect or after half a second without readings, the game uses its usual posture input.
