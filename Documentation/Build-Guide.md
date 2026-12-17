# Build guide

## 1. Wire the remote

### Display

| Display pin | ESP32-C3 Super Mini |
|---|---|
| VCC | 3.3 V |
| GND | GND |
| SCL / SCK | GPIO 4 |
| SDA / MOSI | GPIO 6 |
| RES / RST | GPIO 7 |
| DC | GPIO 8 |
| CS | GPIO 10 |
| BL / BLK (if your display has it) | 3.3 V |

### Rotary encoder

| Encoder pin | ESP32-C3 Super Mini |
|---|---|
| CLK | GPIO 3 |
| DT | GPIO 2 |
| SW | GPIO 5 |
| + | 3.3 V |
| GND | GND |

## 2. Wire the night light

| LED pin | ESP32-C3 Super Mini |
|---|---|
| DIN (data in) | GPIO 4, through the 330–470 Ω resistor |
| 5 V | 5 V |
| GND | GND |

Put the capacitor across the LEDs' 5 V and GND, with the negative leg on GND.
Six LEDs use at most about 360 mA, so the Super Mini's USB power is enough.

## 3. Upload the code

Follow the steps in [`Firmware/README.md`](../Firmware/README.md).
Upload the night light first, because the remote needs its address.

## 4. Use it

| On the remote | What happens |
|---|---|
| Turn the knob | Moves around the 12 icons |
| Press icons 1–9 | Plays that preset |
| Press ☀ (sun) | Turn to choose a brightness, press to set |
| Press 😴 (sleep) | Turn to choose a fade time (1–60 minutes) or Cancel, press to start |
| Press ⏻ (power) | Turns the light off |
| Hold the knob on a picker screen | Goes back without changing anything |

A green tick ✔ in the top right corner means the night light got the message.
A red cross ✘ means it didn't answer after 5 tries.

## 5. Change the presets from your phone

1. On the remote, **hold** an icon (1–9) until the setup screen appears.
2. On your phone, join the Wi-Fi **NightLight** (password **nightlight**).
3. Open **http://192.168.4.1** in your browser.
4. Change the colours of each LED, the animation and the speed. The light changes as you go.
5. Press **Save** to keep the changes. **Undo** goes back to your last save; **Original** goes back to how the preset first came.
6. Press the knob on the remote when you've finished. Anything you didn't save is thrown away.

Saved presets stay when the power is off, and uploading new code doesn't erase them.
Setup mode turns itself off after 10 minutes without use.

## Troubleshooting

| Problem | Fix |
|---|---|
| Always a red cross | The remote has the wrong night light address. See step 3 in `Firmware/README.md`. |
| Knob skips or moves two places per click | Change `ENC_STEPS_PER_CLICK` in `Nightlight_TX/config.h`. |
| Android Chrome says it needs permission to reach local devices, then nothing loads | Settings → Apps → Chrome → Permissions → **Nearby devices** (or **Local network**) → Allow. |
| The page won't load on a phone | Type the full `http://192.168.4.1`, turn mobile data off for a minute, and choose "Stay connected" if the phone warns there's no internet. |
| Nothing in the Serial Monitor | Set **USB CDC On Boot** to **Enabled** in the Tools menu and upload again. |
