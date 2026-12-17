# Firmware

| Folder | Upload to |
|---|---|
| [`Nightlight_RX`](Nightlight_RX) | The night light (receiver) |
| [`Nightlight_TX`](Nightlight_TX) | The remote (transmitter) |

Both use an **ESP32-C3 Super Mini**.

## 1. Set up the Arduino IDE

1. In **Boards Manager**, install **esp32** by Espressif Systems.
2. In **Library Manager**, install:
   - Adafruit NeoPixel
   - Adafruit GFX Library
   - Adafruit ST7735 and ST7789 Library
3. In the **Tools** menu, choose:
   - Board: **ESP32C3 Dev Module**
   - USB CDC On Boot: **Enabled** (so the Serial Monitor works)

## 2. Upload the night light

1. Open `Nightlight_RX/Nightlight_RX.ino` and upload it.
2. Open the **Serial Monitor** at 115200 baud and press the board's reset button.
3. Copy the line that says `Night light address: {0x.., 0x.., ...}`.

## 3. Upload the remote

1. Open `Nightlight_TX/config.h`.
2. Replace the numbers in `NIGHTLIGHT_ADDRESS` with the address from step 2.
3. Upload `Nightlight_TX/Nightlight_TX.ino`.

## Changing things

| To change | Edit |
|---|---|
| The original 9 patterns | `Nightlight_RX/presets.cpp` |
| Number of LEDs, LED pin, speed range | `Nightlight_RX/config.h` |
| The setup webpage | `Nightlight_RX/webpage.h` |
| Sleep times and brightness levels | `Nightlight_TX/config.h` |
| Remote pins, knob sensitivity | `Nightlight_TX/config.h` |
| Setup Wi-Fi name and password | `protocol.h` (change **both** copies so they match) |

`protocol.h` must be the same in both folders. If you change it, upload both boards again.

## How it works

- The remote and night light talk using **ESP-NOW**, on Wi-Fi channel 1. No router is needed.
- The remote only sends short commands: play preset 1–9, set brightness, start the sleep fade, turn off, or start/finish setup mode.
- The remote checks that each message arrived and tries up to 5 times.
- The 9 presets live on the night light, stored in its flash memory.
- In setup mode, the night light makes its own Wi-Fi network and serves the setup webpage itself.
