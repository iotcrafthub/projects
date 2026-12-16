// ESP-NOW receiver. Needs Arduino-ESP32 core 3.x
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

const uint8_t CHANNEL = 1;

typedef struct __attribute__((packed)) {
  uint8_t  node;
  uint32_t seq;
  float    temp;
} Reading;

void onReceive(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (len != sizeof(Reading)) return;                        // not our packet
  Reading r;
  memcpy(&r, data, sizeof(r));
  Serial.printf("node %u  #%lu  %.1f C  %d dBm\n",
                r.node, (unsigned long)r.seq, r.temp, info->rx_ctrl->rssi);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);
  delay(500);
  Serial.println("My MAC: " + WiFi.macAddress());            // copy this into the sender
  if (esp_now_init() != ESP_OK) { Serial.println("ESP-NOW init failed"); return; }
  esp_now_register_recv_cb(onReceive);
}

void loop() { delay(1000); }
