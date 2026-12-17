#include <Preferences.h>
#include "presets.h"
#include "storage.h"

static Preferences prefs;
static const char *STORAGE_NAME = "nightlight";

static void keyFor(uint8_t number, char *key) {
  snprintf(key, 6, "p%u", number);   // p1 to p9
}

// Protects against old or damaged data in the flash
static bool isValid(const Preset &p) {
  return p.animation < ANIM_COUNT && p.speedMs >= SPEED_MIN_MS && p.speedMs <= SPEED_MAX_MS;
}

void presetLoad(uint8_t number) {
  if (number < 1 || number > NUM_PRESETS) return;
  char key[6];
  keyFor(number, key);

  Preset saved;
  prefs.begin(STORAGE_NAME, false);
  bool found = prefs.getBytesLength(key) == sizeof(Preset) &&
               prefs.getBytes(key, &saved, sizeof(Preset)) == sizeof(Preset);
  prefs.end();

  presets[number - 1] = (found && isValid(saved)) ? saved : defaultPresets[number - 1];
}

void presetsLoadAll() {
  for (uint8_t n = 1; n <= NUM_PRESETS; n++) presetLoad(n);
}

void presetSave(uint8_t number) {
  if (number < 1 || number > NUM_PRESETS) return;
  char key[6];
  keyFor(number, key);
  prefs.begin(STORAGE_NAME, false);
  prefs.putBytes(key, &presets[number - 1], sizeof(Preset));
  prefs.end();
}

void presetOriginal(uint8_t number) {
  if (number < 1 || number > NUM_PRESETS) return;
  presets[number - 1] = defaultPresets[number - 1];
}
