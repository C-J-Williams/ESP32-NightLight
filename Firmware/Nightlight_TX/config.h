#pragma once
#include <Arduino.h>

// ---- Address of the night light ----
// This is the address from your old remote. If nothing gets through, open the
// Serial Monitor on the night light, restart it, and copy its address here.
const uint8_t NIGHTLIGHT_ADDRESS[6] = {0x88, 0x56, 0xA6, 0x6D, 0x2F, 0x70};

// ---- Screen pins ----
#define TFT_CS     10
#define TFT_DC      8
#define TFT_RST     7
#define TFT_MOSI    6
#define TFT_SCLK    4
#define TFT_MISO   -1

// ---- Encoder pins ----
#define ENC_DT      2
#define ENC_CLK     3
#define ENC_SW      5

// If one click of the knob moves two places, change this to 2
#define ENC_STEPS_PER_CLICK  1

#define LONG_PRESS_MS    600
#define PICKER_TIMEOUT_MS  20000   // Go back to the menu if left alone

// ---- Choices on the sleep and brightness screens ----
// Sleep is in minutes (up to 255). 0 = cancel the timer.
const uint8_t SLEEP_CHOICES[]      = {0, 1, 5, 10, 15, 30, 45, 60};
const uint8_t BRIGHTNESS_CHOICES[] = {5, 10, 20, 35, 50, 75, 100};

const int SLEEP_START_CHOICE      = 4;   // 15 minutes (counting from 0)
const int BRIGHTNESS_START_CHOICE = 6;   // 100%
