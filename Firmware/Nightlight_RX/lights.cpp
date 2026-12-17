#include <Adafruit_NeoPixel.h>
#include "config.h"
#include "presets.h"
#include "lights.h"

static Adafruit_NeoPixel strip(NUM_PIXELS, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

static bool     lightOn       = false;
static uint8_t  currentPreset = 0;                    // 0 to 8
static uint8_t  brightness    = DEFAULT_BRIGHTNESS;   // Never changed by the sleep fade

// The animation draws into this at full brightness.
// Dimming happens separately in showFrame().
static uint32_t frame[NUM_PIXELS];
static uint32_t animStep  = 0;
static uint32_t lastStep  = 0;
static uint32_t lastFrame = 0;

static bool     sleepActive   = false;
static uint32_t sleepStart    = 0;
static uint32_t sleepDuration = 0;

// Dim one colour. level goes from 0.0 (off) to 1.0 (full).
static uint32_t dim(uint32_t colour, float level) {
  uint8_t r = ((colour >> 16) & 0xFF) * level;
  uint8_t g = ((colour >> 8) & 0xFF) * level;
  uint8_t b = (colour & 0xFF) * level;
  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
}

// ---- Work out the next step of the animation ----
static void drawAnimation(const Preset &p) {
  switch (p.animation) {

    case ANIM_STATIC:
      for (int i = 0; i < NUM_PIXELS; i++) frame[i] = p.colours[i];
      break;

    case ANIM_CHASE:                       // Every third LED lit, moving along
      for (int i = 0; i < NUM_PIXELS; i++)
        frame[i] = (i % 3 == (int)(animStep % 3)) ? p.colours[i] : 0;
      break;

    case ANIM_WAVE:                        // Colours move around the LEDs
      for (int i = 0; i < NUM_PIXELS; i++)
        frame[i] = p.colours[(i + animStep) % NUM_PIXELS];
      break;

    case ANIM_SPARKLE:                     // One random white flash
      for (int i = 0; i < NUM_PIXELS; i++) frame[i] = dim(p.colours[i], 0.8f);
      frame[random(NUM_PIXELS)] = 0xFFFFFF;
      break;

    case ANIM_FADE: {                      // All LEDs slowly up and down
      int level = animStep % 510;
      if (level > 255) level = 510 - level;
      for (int i = 0; i < NUM_PIXELS; i++) frame[i] = dim(p.colours[i], level / 255.0f);
      break;
    }

    case ANIM_RAINBOW:
      for (int i = 0; i < NUM_PIXELS; i++)
        frame[i] = strip.ColorHSV((uint16_t)(i * 65536UL / NUM_PIXELS + animStep * 256));
      break;

    case ANIM_FLICKER:                     // Like a candle or fire
      for (int i = 0; i < NUM_PIXELS; i++)
        frame[i] = dim(p.colours[i], random(40, 101) / 100.0f);
      break;

    default:
      break;
  }
}

// ---- Send the frame to the LEDs, with brightness and sleep fade added ----
static void showFrame(float fade) {
  float level = lightOn ? (brightness / 100.0f) * fade : 0.0f;
  for (int i = 0; i < NUM_PIXELS; i++) strip.setPixelColor(i, dim(frame[i], level));
  strip.show();
}

void lightsBegin() {
  strip.begin();
  strip.show();   // Start with everything off
}

void lightsUpdate() {
  uint32_t now = millis();

  // Sleep fade
  float fade = 1.0f;
  if (sleepActive) {
    uint32_t elapsed = now - sleepStart;
    if (elapsed >= sleepDuration) {
      lightsOff();          // Brightness is not touched, so the next preset works normally
      return;
    }
    fade = 1.0f - (float)elapsed / (float)sleepDuration;
  }

  if (!lightOn) return;

  const Preset &p = presets[currentPreset];
  if (now - lastStep >= p.speedMs) {
    lastStep = now;
    animStep++;
    drawAnimation(p);
  }

  if (now - lastFrame >= FRAME_MS) {
    lastFrame = now;
    showFrame(fade);
  }
}

void playPreset(uint8_t number) {
  if (number < 1 || number > NUM_PRESETS) return;
  currentPreset = number - 1;
  lightOn  = true;
  animStep = 0;
  lastStep = millis();
  drawAnimation(presets[currentPreset]);
  // If the sleep timer is running it keeps going with the new preset.
}

// Used by the webpage, so the animation doesn't restart every time a colour changes
void showPreset(uint8_t number) {
  if (number < 1 || number > NUM_PRESETS) return;
  if (lightOn && currentPreset == number - 1) {
    drawAnimation(presets[currentPreset]);   // Show the new colours straight away
    return;
  }
  playPreset(number);
}

void setBrightness(uint8_t percent) {
  brightness = constrain(percent, 1, 100);
}

void startSleepFade(uint8_t minutes) {
  if (minutes == 0) {          // Cancel: go back to normal brightness
    sleepActive = false;
    return;
  }
  if (!lightOn) return;        // Nothing to fade
  sleepDuration = minutes * 60000UL;
  sleepStart    = millis();
  sleepActive   = true;
}

void lightsOff() {
  lightOn     = false;
  sleepActive = false;
  showFrame(0.0f);
}
