// ESP-NOW sender. Needs Arduino-ESP32 core 3.x
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

const uint8_t CHANNEL = 1;                                   // same on both boards
uint8_t RECEIVER[] = {0x24, 0x6F, 0x28, 0x00, 0x00, 0x01};   // <- your receiver's MAC

typedef struct __attribute__((packed)) {
  uint8_t  node;
  uint32_t seq;
  float    temp;
} Reading;

Reading r = {1, 0, 0};
volatile unsigned long sentAt = 0;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void onSent(const wifi_tx_info_t* info, esp_now_send_status_t status) {
#else
void onSent(const uint8_t* mac, esp_now_send_status_t status) {
#endif
  Serial.printf("%s after %lu us\n",
                status == ESP_NOW_SEND_SUCCESS ? "ACK" : "FAILED", micros() - sentAt);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);                                       // radio on, no router
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) { Serial.println("ESP-NOW init failed"); return; }
  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, RECEIVER, 6);
  peer.channel = CHANNEL;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  r.seq++;
  r.temp = 21.6;                                             // replace with your sensor
  sentAt = micros();
  esp_now_send(RECEIVER, (uint8_t*)&r, sizeof(r));
  delay(5000);
}
