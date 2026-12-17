#include "config.h"
#include "controls.h"

static volatile int encoderPos = 0;
static volatile int lastCLK    = HIGH;

static void IRAM_ATTR readEncoder() {
  int clk = digitalRead(ENC_CLK);
  int dt  = digitalRead(ENC_DT);
  if (clk != lastCLK) {             // Only act on real changes
    if (dt != clk) encoderPos = encoderPos + 1;   // Clockwise
    else           encoderPos = encoderPos - 1;   // Counter-clockwise
  }
  lastCLK = clk;
}

void controlsBegin() {
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  lastCLK = digitalRead(ENC_CLK);
  attachInterrupt(digitalPinToInterrupt(ENC_CLK), readEncoder, CHANGE);
}

int readKnob() {
  noInterrupts();
  int clicks = encoderPos / ENC_STEPS_PER_CLICK;
  encoderPos = encoderPos - clicks * ENC_STEPS_PER_CLICK;   // Keep any part-click
  interrupts();
  return constrain(clicks, -2, 2);   // Speed limiter
}

// A short press is reported when you let go.
// A long press is reported while you are still holding.
Press readButton() {
  static bool     lastReading = HIGH;
  static bool     pressed     = false;
  static bool     longSent    = false;
  static uint32_t changedAt   = 0;
  static uint32_t pressedAt   = 0;

  uint32_t now = millis();
  bool reading = digitalRead(ENC_SW);

  if (reading != lastReading) {
    lastReading = reading;
    changedAt = now;
  }
  if (now - changedAt < 20) return PRESS_NONE;   // Ignore contact bounce

  if (reading == LOW && !pressed) {
    pressed   = true;
    longSent  = false;
    pressedAt = now;
  } else if (reading == LOW && !longSent && now - pressedAt >= LONG_PRESS_MS) {
    longSent = true;
    return PRESS_LONG;
  } else if (reading == HIGH && pressed) {
    pressed = false;
    if (!longSent) return PRESS_SHORT;
  }
  return PRESS_NONE;
}
