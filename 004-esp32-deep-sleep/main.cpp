// IoT Craft Hub #004 - ESP32 deep sleep: run on batteries for months
// Classic ESP32, Arduino core. Library: PubSubClient.
// Wakes every 10 min (or on a button press), sends the temperature only when it
// changed by >= 0.5 degrees (or once an hour), then goes back to deep sleep.

#include <WiFi.h>
#include <PubSubClient.h>
#include "esp_sleep.h"
#include "driver/rtc_io.h"

const char* WIFI_SSID = "my-wifi";
const char* WIFI_PASS = "my-password";
const char* BROKER    = "192.168.1.10";

#define SLEEP_SECONDS 600                 // 10 minutes
#define BUTTON_PIN    GPIO_NUM_33         // must be an RTC GPIO; button to GND

// Survives deep sleep (RTC slow memory). Normal variables do not.
RTC_DATA_ATTR int   bootCount = 0;
RTC_DATA_ATTR float lastSent  = NAN;

float readTemperature() {
  // Replace with your sensor (DS18B20, SHT31, BME280...).
  return temperatureRead();   // internal chip sensor, demo only
}

bool sendReading(float t) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > 10000) return false;   // give up, save the battery
    delay(50);
  }
  WiFiClient net;
  PubSubClient mqtt(net);
  mqtt.setServer(BROKER, 1883);
  bool ok = false;
  if (mqtt.connect("esp32-garden")) {
    ok = mqtt.publish("home/garden/temp", String(t, 1).c_str(), true);
    mqtt.loop();
    delay(50);                 // let the packet leave before we cut the radio
    mqtt.disconnect();
  }
  WiFi.disconnect(true);
  return ok;
}

void setup() {
  Serial.begin(115200);
  bootCount++;
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  Serial.printf("Boot #%d, wake cause %d\n", bootCount, (int)cause);

  float t = readTemperature();
  bool button  = (cause == ESP_SLEEP_WAKEUP_EXT0);
  bool changed = isnan(lastSent) || fabsf(t - lastSent) >= 0.5f;
  bool hourly  = (bootCount % 6 == 0);           // heartbeat every 6 x 10 min

  if (button || changed || hourly) {
    bool ok = sendReading(t);
    if (ok) lastSent = t;
    Serial.printf(ok ? "Sent %.1f\n" : "Send failed (%.1f)\n", t);
  } else {
    Serial.println("No change, back to sleep");
  }

  esp_sleep_enable_timer_wakeup((uint64_t)SLEEP_SECONDS * 1000000ULL);
  esp_sleep_enable_ext0_wakeup(BUTTON_PIN, 0);   // wake when the pin goes LOW
  rtc_gpio_pullup_en(BUTTON_PIN);                // keep it HIGH while sleeping
  rtc_gpio_pulldown_dis(BUTTON_PIN);
  Serial.flush();
  esp_deep_sleep_start();
}

void loop() {}   // never reached: every wake-up starts again at setup()
