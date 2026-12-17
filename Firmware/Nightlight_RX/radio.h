#pragma once
#include "protocol.h"

bool radioBegin();
bool radioGetMessage(Packet &packet);   // true when a new message has arrived
