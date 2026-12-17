#pragma once
#include <Arduino.h>

// Presets changed on the webpage are kept in the ESP32's flash,
// so they stay when the power is off.

void presetsLoadAll();             // At start-up, and to throw away unsaved changes
void presetLoad(uint8_t number);   // Back to the last saved version (1 to 9)
void presetSave(uint8_t number);
void presetOriginal(uint8_t number);   // Back to the original in presets.cpp (not saved yet)
