// Night light v3 - REMOTE
// Board: ESP32-C3 Super Mini
// Libraries: Adafruit GFX, Adafruit ST7735 and ST7789
//
// Pins, the night light's address and the sleep/brightness choices are in config.h

#include "config.h"
#include "controls.h"
#include "display.h"
#include "radio.h"

#define ICON_BRIGHTNESS  9
#define ICON_SLEEP      10
#define ICON_OFF        11

enum Screen : uint8_t { SCREEN_MENU, SCREEN_SLEEP, SCREEN_BRIGHTNESS, SCREEN_SETUP };

const int SLEEP_COUNT      = sizeof(SLEEP_CHOICES);
const int BRIGHTNESS_COUNT = sizeof(BRIGHTNESS_CHOICES);

Screen   screen           = SCREEN_MENU;
int      selectedIcon     = 0;
int      sleepChoice      = SLEEP_START_CHOICE;        // Remembered while the remote is on
int      brightnessChoice = BRIGHTNESS_START_CHOICE;
int      choice           = 0;                         // The one showing on screen now
uint32_t lastTouched      = 0;
bool     markShowing      = false;
uint32_t markTime         = 0;

// ---- Send, then show a tick or a cross ----
void sendAndShow(Command command, uint8_t value) {
  bool arrived = sendCommand(command, value);
  if (arrived) drawTick();
  else         drawCross();
  markShowing = true;
  markTime    = millis();
}

// ---- Sleep and brightness screens ----
void showPicker(bool wholeScreen) {
  char value[8];
  const char *unit;
  bool isSleep = (screen == SCREEN_SLEEP);

  if (!isSleep) {
    snprintf(value, sizeof(value), "%d%%", BRIGHTNESS_CHOICES[choice]);
    unit = "";
  } else if (SLEEP_CHOICES[choice] == 0) {
    snprintf(value, sizeof(value), "Cancel");
    unit = "timer";
  } else {
    snprintf(value, sizeof(value), "%d", SLEEP_CHOICES[choice]);
    unit = (SLEEP_CHOICES[choice] == 1) ? "minute" : "minutes";
  }

  if (wholeScreen) drawPicker(isSleep ? "Sleep timer" : "Brightness", value, unit,
                              isSleep ? "Press to start" : "Press to set");
  else             drawPickerValue(value, unit);
}

void openPicker(Screen newScreen) {
  screen = newScreen;
  choice = (screen == SCREEN_SLEEP) ? sleepChoice : brightnessChoice;
  markShowing = false;
  showPicker(true);
}

void backToMenu() {
  screen = SCREEN_MENU;
  drawMenu(selectedIcon);
}

void updatePicker(int turned, Press press) {
  int count = (screen == SCREEN_SLEEP) ? SLEEP_COUNT : BRIGHTNESS_COUNT;

  int newChoice = constrain(choice + turned, 0, count - 1);
  if (newChoice != choice) {
    choice = newChoice;
    showPicker(false);
  }

  if (press == PRESS_SHORT) {
    bool isSleep = (screen == SCREEN_SLEEP);
    backToMenu();
    if (isSleep) {
      if (SLEEP_CHOICES[choice] != 0) sleepChoice = choice;
      sendAndShow(CMD_SLEEP, SLEEP_CHOICES[choice]);
    } else {
      brightnessChoice = choice;
      sendAndShow(CMD_BRIGHTNESS, BRIGHTNESS_CHOICES[choice]);
    }
  } else if (press == PRESS_LONG || millis() - lastTouched > PICKER_TIMEOUT_MS) {
    backToMenu();
  }
}

// ---- Main menu ----
void updateMenu(int turned, Press press) {
  if (turned != 0) {
    drawIcon(selectedIcon, false);
    selectedIcon = (selectedIcon + turned + 12) % 12;
    drawIcon(selectedIcon, true);
  }

  if (press == PRESS_SHORT) {
    if (selectedIcon == ICON_BRIGHTNESS) openPicker(SCREEN_BRIGHTNESS);
    else if (selectedIcon == ICON_SLEEP) openPicker(SCREEN_SLEEP);
    else if (selectedIcon == ICON_OFF)   sendAndShow(CMD_OFF, 0);
    else                                 sendAndShow(CMD_PRESET, selectedIcon + 1);
  }

  // Hold icons 1 to 9 to change that preset on the webpage
  if (press == PRESS_LONG && selectedIcon < 9) {
    int preset = selectedIcon + 1;
    if (sendCommand(CMD_SETUP, preset)) {
      screen = SCREEN_SETUP;
      markShowing = false;
      drawSetup(preset);
    } else {
      drawCross();
      markShowing = true;
      markTime    = millis();
    }
  }
}

// ---- Setup mode ----
// The night light turns its Wi-Fi off by itself after SETUP_TIMEOUT_MS,
// so the remote goes back to the menu after the same time.
void updateSetup(Press press) {
  if (press != PRESS_NONE || millis() - lastTouched > SETUP_TIMEOUT_MS) {
    backToMenu();
    sendAndShow(CMD_SETUP, 0);   // Finish setup mode
  }
}

void setup() {
  Serial.begin(115200);
  displayBegin();
  controlsBegin();
  drawMenu(selectedIcon);
  if (!radioBegin()) {
    Serial.println("Radio failed to start");
    drawCross();
  }
}

void loop() {
  int   turned = readKnob();
  Press press  = readButton();
  if (turned != 0 || press != PRESS_NONE) lastTouched = millis();

  if (screen == SCREEN_MENU)       updateMenu(turned, press);
  else if (screen == SCREEN_SETUP) updateSetup(press);
  else                             updatePicker(turned, press);

  if (markShowing && millis() - markTime > 1500) {
    clearMark();
    markShowing = false;
  }
}
