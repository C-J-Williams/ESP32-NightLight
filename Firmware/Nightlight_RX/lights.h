#pragma once
#include <Arduino.h>

void lightsBegin();
void lightsUpdate();                       // Call this all the time from loop()

void playPreset(uint8_t number);           // 1 to 9, starts the animation from the beginning
void showPreset(uint8_t number);           // Same, but carries on if it is already playing
void setBrightness(uint8_t percent);       // 1 to 100
void startSleepFade(uint8_t minutes);      // 0 = cancel the timer
void lightsOff();
