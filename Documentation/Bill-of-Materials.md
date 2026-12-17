# Bill of materials

Everything needed to build one remote and one night light.
Prices and exact parts vary by supplier, so check the notes before ordering.

A spreadsheet version is in [`Bill-of-Materials.csv`](Bill-of-Materials.csv).

## Remote

| Qty | Part | Notes |
|---|---|---|
| 1 | ESP32-C3 Super Mini | The brain of the remote |
| 1 | 240 × 320 ST7789 SPI colour display | Must be 240 × 320 and use the ST7789 driver |
| 1 | Rotary encoder with push switch | A KY-040 style module works well |
| 1 | USB-C cable and 5 V power supply or power bank | Powers the remote |
| – | Hook-up wire or Dupont jumper leads | About 12 wires |
| 1 | 3D-printed case | Files will be added to [`3D-Models`](../3D-Models) |

## Night light

| Qty | Part | Notes |
|---|---|---|
| 1 | ESP32-C3 Super Mini | The brain of the light |
| 6 | WS2812B (NeoPixel) LEDs | A strip, ring or individual LEDs. The code uses 6; change `NUM_PIXELS` to use more |
| 1 | USB-C cable and 5 V power supply | 1 A or more is plenty for 6 LEDs |
| 1 | 330–470 Ω resistor | Recommended: goes in the LED data wire |
| 1 | 100–1000 µF capacitor, 6.3 V or higher | Recommended: across the LED 5 V and GND |
| – | Hook-up wire | 3 wires to the LEDs |
| 1 | 3D-printed case and diffuser | Files will be added to [`3D-Models`](../3D-Models) |

## Tools

- Soldering iron and solder
- Computer with the Arduino IDE 2
- 3D printer (or a printing service) for the cases

## Software

| Item | Where to get it |
|---|---|
| Arduino IDE 2 | arduino.cc |
| **esp32** boards by Espressif Systems | Arduino IDE → Boards Manager |
| Adafruit NeoPixel | Arduino IDE → Library Manager (night light) |
| Adafruit GFX Library | Arduino IDE → Library Manager (remote) |
| Adafruit ST7735 and ST7789 Library | Arduino IDE → Library Manager (remote) |
