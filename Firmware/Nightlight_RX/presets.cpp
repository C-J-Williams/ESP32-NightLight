#include "presets.h"

// The original patterns. Presets saved from the webpage are stored separately,
// so changing these only affects presets that have not been saved,
// or that are set back with the "Original" button.
// Colours are 0xRRGGBB, the same as web colour codes.

const Preset defaultPresets[NUM_PRESETS] = {
  // 1 - Castle
  { {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0xFF00FF, 0x00FFFF}, ANIM_STATIC, 50 },
  // 2 - Penguin
  { {0xFF0000, 0xFF0000, 0x0000FF, 0x0000FF, 0x00FF00, 0x00FF00}, ANIM_CHASE, 60 },
  // 3 - Ninja
  { {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0xFF00FF, 0x00FFFF}, ANIM_WAVE, 40 },
  // 4 - Stars
  { {0xFF0000, 0xFF6400, 0xFFFF00, 0x00FF00, 0x0000FF, 0x9600FF}, ANIM_SPARKLE, 40 },
  // 5 - Cake
  { {0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000}, ANIM_FADE, 30 },
  // 6 - Snowman (the rainbow makes its own colours)
  { {0, 0, 0, 0, 0, 0}, ANIM_RAINBOW, 20 },
  // 7 - Starburst: slow warm glow
  { {0xFF5000, 0xFFA000, 0xFF5000, 0xFFA000, 0xFF5000, 0xFFA000}, ANIM_FADE, 12 },
  // 8 - Dragon: flickering fire
  { {0xFF2800, 0xFF5000, 0xFF1400, 0xFF6400, 0xFF2800, 0xFF5000}, ANIM_FLICKER, 90 },
  // 9 - Robot: blues moving slowly around
  { {0x0000FF, 0x0050FF, 0x00A0FF, 0x00FFFF, 0x00A0FF, 0x0050FF}, ANIM_WAVE, 300 },
};

Preset presets[NUM_PRESETS];   // Filled from storage when the light starts

// Shown on the webpage
const char *const PRESET_NAMES[NUM_PRESETS] = {
  "1 - Castle", "2 - Penguin", "3 - Ninja",
  "4 - Stars", "5 - Cake", "6 - Snowman",
  "7 - Starburst", "8 - Dragon", "9 - Robot"
};

// Same order as AnimationType in presets.h
const char *const ANIMATION_NAMES[ANIM_COUNT] = {
  "Still", "Chase", "Wave", "Sparkle", "Fade in and out",
  "Rainbow (ignores colours)", "Flicker"
};
