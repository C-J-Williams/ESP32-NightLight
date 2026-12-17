#pragma once
#include <Arduino.h>

void displayBegin();
void drawMenu(int selected);
void drawIcon(int index, bool selected);
void drawPicker(const char *title, const char *value, const char *unit, const char *pressHint);
void drawPickerValue(const char *value, const char *unit);
void drawSetup(int presetNumber);

// Small mark in the top right corner of the menu
void drawTick();
void drawCross();
void clearMark();
