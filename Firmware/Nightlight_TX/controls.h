#pragma once
#include <Arduino.h>

enum Press : uint8_t { PRESS_NONE, PRESS_SHORT, PRESS_LONG };

void  controlsBegin();
int   readKnob();     // How many places the knob has turned since last time
Press readButton();
