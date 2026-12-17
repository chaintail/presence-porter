# Wio Terminal at the bedside

Face the display toward the resident. Keep buttons A and C within reach.

## Install and flash

1. In Arduino IDE preferences, add `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json` to Additional Boards Manager URLs.
2. Install **Seeed SAMD Boards 1.8.6** and select **Seeeduino Wio Terminal**. The board package includes TFT_eSPI. Install **ArduinoJson 6.21.5** from Library Manager.
3. Keep the repository links to Gate.h and Press.h intact. Open `wio_bedside.ino`, plug in a USB data cable, choose the Wio port and click **Upload**. Close Serial Monitor.

## Connect in desktop Chrome

Open the privacy workstation on localhost or HTTPS. Select **Web Serial**, click **Connect privacy switch** and choose the Wio. With the keyboard switch active, return it to open before pairing. The Wio starts private. After pairing, press **A** to allow the filtered picture. Press **A** again to withhold it.

- **PRIVATE** covers a closed switch and missing reports. After one second of silence the gate closes. Restore the connection and press A to reopen.
- **NOBODY CONNECTED** means the open gate received a report of zero operators.
- **FILTERED** shows the reported count and newest operator. The board cannot verify individual frames or other privacy controls. Check the outgoing picture in the workstation. Use ASCII names so every letter is legible.
- A high tone signals the first viewer. A lower tone signals closure. B and the five-way switch are unused.

## Lift

**C** sends `STOP` with a newline over USB and Serial1 at 115200 baud. **Stop sent** confirms the command was issued. Check that motion has stopped. Keep the independent emergency stop accessible.

Chrome uses USB for the gate. For simultaneous lift control, use a compatible 3.3 V UART link from Serial1 to the lift command port with crossed TX/RX and a shared ground. Verify the board pinout and avoid competing USB serial drivers. The bar uses the absolute force reported by the lift, changing near 70% and 90% of the limit. It disappears after two seconds without readings.

The default English labels use ASCII. To change them at build time, edit Words.h or define BEDSIDE_WORDS_HEADER as a quoted header name with the same Words constants.
