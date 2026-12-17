#pragma once
#include "protocol.h"

bool radioBegin();
bool sendCommand(Command command, uint8_t value = 0);   // true = the night light got it
