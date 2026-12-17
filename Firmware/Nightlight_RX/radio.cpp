#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "radio.h"

static QueueHandle_t messages = nullptr;

// This runs in the background, so it only checks the message and stores it.
// loop() does the actual work.
static void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(Packet)) return;
  Packet packet;
  memcpy(&packet, data, sizeof(packet));
  if (packet.magic != PROTOCOL_MAGIC || packet.version != PROTOCOL_VERSION) return;
  xQueueSend(messages, &packet, 0);
}

bool radioBegin() {
  messages = xQueueCreate(8, sizeof(Packet));
  if (messages == nullptr) return false;

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);   // Keep listening, so messages are not missed
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

  uint8_t mac[6];
  esp_wifi_get_mac(WIFI_IF_STA, mac);
  Serial.printf("Night light address: {0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X}\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

  if (esp_now_init() != ESP_OK) return false;
  return esp_now_register_recv_cb(onReceive) == ESP_OK;
}

bool radioGetMessage(Packet &packet) {
  return messages != nullptr && xQueueReceive(messages, &packet, 0) == pdTRUE;
}
