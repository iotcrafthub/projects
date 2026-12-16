// OTA two ways: push from the Arduino IDE (dev) and pull over HTTPS (deployed devices)
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>
#include "secrets.h"   // WIFI_SSID, WIFI_PASS, OTA_PASS, ROOT_CA

#define FW_VERSION 3
const char* BASE_URL = "https://iot.example.com/firmware";

// Tell the Arduino core not to confirm new firmware by itself: we do it after a self-test
extern "C" bool verifyRollbackLater() { return true; }

bool connectWifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  for (int i = 0; i < 60 && WiFi.status() != WL_CONNECTED; i++) delay(250);
  return WiFi.status() == WL_CONNECTED;
}

void checkForUpdate() {
  WiFiClientSecure tls;
  tls.setCACert(ROOT_CA);                       // only trust our server
  HTTPClient http;
  http.begin(tls, String(BASE_URL) + "/version.txt");
  int latest = http.GET() == 200 ? http.getString().toInt() : 0;
  http.end();
  if (latest <= FW_VERSION) return;             // nothing new

  Serial.printf("Updating %d -> %d\n", FW_VERSION, latest);
  httpUpdate.update(tls, String(BASE_URL) + "/firmware.bin");   // reboots on success
  Serial.println(httpUpdate.getLastErrorString());              // only reached if it failed
}

void setup() {
  Serial.begin(115200);
  Serial.printf("Firmware v%d\n", FW_VERSION);

  if (connectWifi()) {
    esp_ota_mark_app_valid_cancel_rollback();   // self-test passed: keep this version
  } else {
    ESP.restart();                              // unconfirmed firmware rolls back on reboot
  }
  configTime(0, 0, "pool.ntp.org");             // certificate dates need a clock
  while (time(nullptr) < 1700000000) delay(250);

  ArduinoOTA.setHostname("garden");
  ArduinoOTA.setPassword(OTA_PASS);
  ArduinoOTA.begin();
}

void loop() {
  ArduinoOTA.handle();
  static unsigned long last = 0;
  if (last == 0 || millis() - last > 6UL * 3600 * 1000) {   // every six hours
    last = millis();
    checkForUpdate();
  }
}
