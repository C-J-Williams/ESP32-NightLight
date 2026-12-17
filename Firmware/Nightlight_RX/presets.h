#pragma once
#include <Arduino.h>
#include "config.h"

enum AnimationType : uint8_t {
  ANIM_STATIC,
  ANIM_CHASE,
  ANIM_WAVE,
  ANIM_SPARKLE,
  ANIM_FADE,
  ANIM_RAINBOW,
  ANIM_FLICKER,
  ANIM_COUNT      // Keep this last: it is the number of animations
};

struct Preset {
  uint32_t colours[NUM_PIXELS];   // 0xRRGGBB, one for each LED
  AnimationType animation;
  uint16_t speedMs;               // Time between steps: smaller = faster
};

extern Preset presets[NUM_PRESETS];                  // What the light plays
extern const Preset defaultPresets[NUM_PRESETS];     // The originals, used by "Original"
extern const char *const PRESET_NAMES[NUM_PRESETS];
extern const char *const ANIMATION_NAMES[ANIM_COUNT];
