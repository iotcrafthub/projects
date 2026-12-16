// ESP-NOW battery node: wake up, send, wait for the callback, sleep. Arduino-ESP32 core 3.x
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

RTC_DATA_ATTR uint32_t seq = 0;                              // survives deep sleep
volatile bool done = false;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void onSent(const wifi_tx_info_t* info, esp_now_send_status_t status) { done = true; }
#else
void onSent(const uint8_t* mac, esp_now_send_status_t status) { done = true; }
#endif

void setup() {
  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() == ESP_OK) {
    esp_now_register_send_cb(onSent);
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, RECEIVER, 6);
    peer.channel = CHANNEL;
    esp_now_add_peer(&peer);

    Reading r = {1, ++seq, 21.6};                            // replace with your sensor
    esp_now_send(RECEIVER, (uint8_t*)&r, sizeof(r));
    unsigned long start = millis();
    while (!done && millis() - start < 100) delay(1);        // never wait forever
  }

  esp_sleep_enable_timer_wakeup(600ULL * 1000000ULL);        // 10 minutes
  esp_deep_sleep_start();
}

void loop() {}
