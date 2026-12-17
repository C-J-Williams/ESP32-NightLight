#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "config.h"
#include "radio.h"

enum SendState : uint8_t { SEND_WAITING, SEND_OK, SEND_FAILED };
static volatile SendState sendState = SEND_FAILED;

static const int      MAX_TRIES  = 5;
static const uint32_t TIMEOUT_MS = 100;

bool radioBegin() {
  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) return false;

  // Called after each send to say whether the night light answered.
  // "auto" is used because the first item changed type between ESP32 board versions.
  esp_now_register_send_cb([](const auto *info, esp_now_send_status_t status) {
    sendState = (status == ESP_NOW_SEND_SUCCESS) ? SEND_OK : SEND_FAILED;
  });

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, NIGHTLIGHT_ADDRESS, 6);
  peer.channel = ESPNOW_CHANNEL;
  peer.ifidx   = WIFI_IF_STA;
  peer.encrypt = false;
  return esp_now_add_peer(&peer) == ESP_OK;
}

bool sendCommand(Command command, uint8_t value) {
  Packet packet = {PROTOCOL_MAGIC, PROTOCOL_VERSION, command, value};

  for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
    sendState = SEND_WAITING;
    if (esp_now_send(NIGHTLIGHT_ADDRESS, (const uint8_t *)&packet, sizeof(packet)) == ESP_OK) {
      uint32_t start = millis();
      while (sendState == SEND_WAITING && millis() - start < TIMEOUT_MS) delay(1);
      if (sendState == SEND_OK) {
        Serial.printf("Sent command %d, value %d (try %d)\n", command, value, attempt);
        return true;
      }
    }
    delay(20);
  }
  Serial.println("No answer from the night light");
  return false;
}
