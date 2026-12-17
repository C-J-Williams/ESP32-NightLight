#include <WiFi.h>
#include <WebServer.h>
#include <esp_wifi.h>
#include "protocol.h"
#include "presets.h"
#include "storage.h"
#include "lights.h"
#include "webpage.h"
#include "setupmode.h"

static WebServer server(80);

static bool     active      = false;
static uint8_t  firstPreset = 1;                     // The icon that was held on the remote
static uint32_t lastUsed    = 0;
static bool     changed[NUM_PRESETS] = {false};      // Changed on the webpage but not saved

// ---- Helpers ----

// Reads ?n= from the web address. Returns 0 if it is missing or wrong.
static uint8_t presetFromRequest() {
  int n = server.arg("n").toInt();
  return (n >= 1 && n <= NUM_PRESETS) ? n : 0;
}

static void replyError(const char *message) {
  server.send(400, "text/plain", message);
}

// Sends one preset to the webpage as JSON
static void replyPreset(uint8_t n) {
  const Preset &p = presets[n - 1];
  char json[200];
  int len = snprintf(json, sizeof(json), "{\"n\":%d,\"anim\":%d,\"speed\":%d,\"changed\":%s,\"colours\":[",
                     n, p.animation, p.speedMs, changed[n - 1] ? "true" : "false");
  for (int i = 0; i < NUM_PIXELS; i++)
    len += snprintf(json + len, sizeof(json) - len, "%s\"%06lX\"", i ? "," : "",
                    (unsigned long)(p.colours[i] & 0xFFFFFF));
  snprintf(json + len, sizeof(json) - len, "]}");
  server.send(200, "application/json", json);
}

// Adds "a","b","c" to a JSON list
static int addNames(char *out, int size, const char *const names[], int count) {
  int len = 0;
  for (int i = 0; i < count && len < size; i++)
    len += snprintf(out + len, size - len, "%s\"%s\"", i ? "," : "", names[i]);
  return len;
}

// ---- Web addresses ----

static void handlePage() {
  server.send(200, "text/html", WEBPAGE);
}

// Everything the page needs to build itself
static void handleInfo() {
  char json[600];
  int len = snprintf(json, sizeof(json),
                     "{\"first\":%d,\"pixels\":%d,\"speedMin\":%d,\"speedMax\":%d,"
                     "\"timeoutMinutes\":%lu,\"presets\":[",
                     firstPreset, NUM_PIXELS, SPEED_MIN_MS, SPEED_MAX_MS,
                     SETUP_TIMEOUT_MS / 60000UL);
  len += addNames(json + len, sizeof(json) - len, PRESET_NAMES, NUM_PRESETS);
  len += snprintf(json + len, sizeof(json) - len, "],\"animations\":[");
  len += addNames(json + len, sizeof(json) - len, ANIMATION_NAMES, ANIM_COUNT);
  snprintf(json + len, sizeof(json) - len, "]}");
  server.send(200, "application/json", json);
}

// /get?n=2  Show preset 2 on the light and send it to the page
static void handleGet() {
  uint8_t n = presetFromRequest();
  if (!n) return replyError("Wrong preset number");
  showPreset(n);
  replyPreset(n);
}

// /set?n=2&c=FF0000...&a=1&s=60  Try out new settings (not saved)
static void handleSet() {
  uint8_t n = presetFromRequest();
  if (!n) return replyError("Wrong preset number");

  String c = server.arg("c");             // 6 hex digits for each LED, all joined together
  if (c.length() != NUM_PIXELS * 6) return replyError("Wrong colours");
  for (unsigned i = 0; i < c.length(); i++)
    if (!isxdigit((unsigned char)c[i])) return replyError("Wrong colours");

  int a = server.arg("a").toInt();
  int s = server.arg("s").toInt();
  if (a < 0 || a >= ANIM_COUNT) return replyError("Wrong animation");
  if (s < SPEED_MIN_MS || s > SPEED_MAX_MS) return replyError("Wrong speed");

  Preset &p = presets[n - 1];
  for (int i = 0; i < NUM_PIXELS; i++) {
    char hex[7];
    memcpy(hex, c.c_str() + i * 6, 6);
    hex[6] = 0;
    p.colours[i] = strtoul(hex, nullptr, 16);
  }
  p.animation = (AnimationType)a;
  p.speedMs   = s;
  changed[n - 1] = true;

  showPreset(n);
  replyPreset(n);
}

// /save?n=2  Keep the changes, even when the power is off
static void handleSave() {
  uint8_t n = presetFromRequest();
  if (!n) return replyError("Wrong preset number");
  presetSave(n);
  changed[n - 1] = false;
  replyPreset(n);
}

// /undo?n=2  Back to the last saved version
static void handleUndo() {
  uint8_t n = presetFromRequest();
  if (!n) return replyError("Wrong preset number");
  presetLoad(n);
  changed[n - 1] = false;
  showPreset(n);
  replyPreset(n);
}

// /original?n=2  Back to the pattern in presets.cpp (still needs Save to keep it)
static void handleOriginal() {
  uint8_t n = presetFromRequest();
  if (!n) return replyError("Wrong preset number");
  presetOriginal(n);
  changed[n - 1] = true;
  showPreset(n);
  replyPreset(n);
}

// Wraps each handler so that any use of the page resets the 10 minute timer
static void track(const char *path, void (*handler)()) {
  server.on(path, [handler]() {
    lastUsed = millis();
    handler();
  });
}

// ---- Start and stop ----

void setupStart(uint8_t presetNumber) {
  if (presetNumber < 1 || presetNumber > NUM_PRESETS) return;
  firstPreset = presetNumber;
  lastUsed    = millis();
  showPreset(presetNumber);
  if (active) return;   // Already on: just change which preset the page opens with

  // Keep ESP-NOW working: the network must use the same channel as the remote
  WiFi.mode(WIFI_AP_STA);
  if (!WiFi.softAP(SETUP_WIFI_NAME, SETUP_WIFI_PASSWORD, ESPNOW_CHANNEL)) {
    Serial.println("Could not start the setup Wi-Fi");
    WiFi.mode(WIFI_STA);
    esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
    return;
  }

  static bool routesAdded = false;
  if (!routesAdded) {
    track("/", handlePage);
    track("/info", handleInfo);
    track("/get", handleGet);
    track("/set", handleSet);
    track("/save", handleSave);
    track("/undo", handleUndo);
    track("/original", handleOriginal);
    routesAdded = true;
  }
  server.begin();
  active = true;

  Serial.printf("Setup mode on. Join \"%s\" and open http://%s\n", SETUP_WIFI_NAME, SETUP_ADDRESS);
}

void setupStop() {
  if (!active) return;
  server.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
  active = false;

  // Throw away anything that was tried but not saved
  presetsLoadAll();
  for (int i = 0; i < NUM_PRESETS; i++) changed[i] = false;

  Serial.println("Setup mode off");
}

void setupUpdate() {
  if (!active) return;
  server.handleClient();
  if (millis() - lastUsed > SETUP_TIMEOUT_MS) setupStop();
}
