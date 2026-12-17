# ESP32 Colour Nightlight

A colour night light with a handheld remote. Both are built on the ESP32-C3 Super Mini.

**[📖 Read the full instructions](https://c-j-williams.github.io/esp32-nightlight/)**

<p>
  <img src="Images/remote-screen.png" alt="The remote's menu: 9 picture icons plus brightness, sleep and off" width="300">
  <img src="Images/setup-webpage.png" alt="The setup webpage on a phone" width="260">
</p>

## Features

- **Remote** with a colour screen, 12 picture icons and a rotary encoder
- **9 presets**, each with its own colours for 6 LEDs, an animation and a speed
- **7 animations:** still, chase, wave, sparkle, fade in and out, rainbow and flicker
- **Brightness** in 7 steps from 5% to 100%
- **Sleep timer** that fades the light out over 1 to 60 minutes
- **Setup webpage:** hold an icon on the remote, then change that preset from your phone
- Presets are saved on the night light and kept when the power is off
- The remote shows a tick or cross so you know each message arrived
- No router or internet needed

## Project files

| Folder | Contents |
|---|---|
| [💻 Firmware](Firmware) | Arduino code for the remote and the night light |
| [📖 Documentation](Documentation) | [Build guide](Documentation/Build-Guide.md) and [bill of materials](Documentation/Bill-of-Materials.md) |
| [🧱 3D Models](3D-Models) | Cases (coming soon) |
| [🔌 PCB](PCB) | Circuit boards (coming soon) |
| [📷 Images](Images) | Screenshots and photos |

## Quick start

1. Get the parts in the [bill of materials](Documentation/Bill-of-Materials.md).
2. Wire them up using the [build guide](Documentation/Build-Guide.md).
3. Upload the code by following [Firmware/README.md](Firmware/README.md).

## Status

✅ Firmware working and tested on real hardware
🚧 3D models, PCB and photos coming soon
