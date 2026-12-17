#pragma once
#include <Arduino.h>

void setupStart(uint8_t presetNumber);   // Turn on the Wi-Fi and webpage
void setupStop();                        // Turn them off; unsaved changes are thrown away
void setupUpdate();                      // Call this all the time from loop()
