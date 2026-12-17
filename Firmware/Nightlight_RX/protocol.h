#pragma once
#include <Arduino.h>

// The messages the remote sends to the night light.
// IMPORTANT: this file must be IDENTICAL in Nightlight_TX and Nightlight_RX.

#define ESPNOW_CHANNEL    1
#define PROTOCOL_MAGIC    0x4E   // Marks a message as ours; anything else is ignored
#define PROTOCOL_VERSION  2      // v3 added CMD_SETUP

enum Command : uint8_t {
  CMD_PRESET     = 1,   // value = preset number, 1 to 9
  CMD_BRIGHTNESS = 2,   // value = brightness percent, 1 to 100
  CMD_SLEEP      = 3,   // value = fade time in minutes, 0 = cancel the timer
  CMD_OFF        = 4,   // value is not used
  CMD_SETUP      = 5    // value = preset to edit, 1 to 9. 0 = finish setup mode
};

struct __attribute__((packed)) Packet {
  uint8_t magic;
  uint8_t version;
  uint8_t command;
  uint8_t value;
};

// ---- Setup mode ----
// The night light makes its own Wi-Fi network while you change the presets.
// The remote shows these details on its screen.
// The password must be at least 8 characters.
#define SETUP_WIFI_NAME      "NightLight"
#define SETUP_WIFI_PASSWORD  "nightlight"
#define SETUP_ADDRESS        "192.168.4.1"
#define SETUP_TIMEOUT_MS     (10UL * 60UL * 1000UL)   // Turns off after 10 minutes unused
