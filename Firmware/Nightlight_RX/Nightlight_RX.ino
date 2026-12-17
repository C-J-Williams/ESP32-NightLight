// Night light v3 - RECEIVER (the light)
// Board: ESP32-C3 Super Mini
// Library: Adafruit NeoPixel
//
// To change the patterns: hold an icon on the remote, then use the webpage.
// The original patterns are in presets.cpp

#include "protocol.h"
#include "radio.h"
#include "lights.h"
#include "storage.h"
#include "setupmode.h"

void setup() {
  Serial.begin(115200);
  presetsLoadAll();
  lightsBegin();
  delay(1500);   // Time for the Serial Monitor to connect
  if (!radioBegin()) Serial.println("Radio failed to start");
}

void loop() {
  Packet packet;
  while (radioGetMessage(packet)) {
    Serial.printf("Command %d, value %d\n", packet.command, packet.value);
    switch (packet.command) {
      case CMD_PRESET:     playPreset(packet.value);     break;
      case CMD_BRIGHTNESS: setBrightness(packet.value);  break;
      case CMD_SLEEP:      startSleepFade(packet.value); break;
      case CMD_OFF:        lightsOff();                  break;
      case CMD_SETUP:
        if (packet.value == 0) setupStop();
        else                   setupStart(packet.value);
        break;
    }
  }
  lightsUpdate();
  setupUpdate();
}
