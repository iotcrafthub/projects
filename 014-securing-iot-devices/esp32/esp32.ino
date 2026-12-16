#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <mbedtls/md.h>
#include <time.h>
#include "secrets.h"   // WIFI_SSID, WIFI_PASS, DEVICE_SECRET, ROOT_CA  (in .gitignore!)

const char* URL    = "https://iot.example.com/api/readings";
const char* DEVICE = "garden";

String sign(const String& msg) {
  uint8_t mac[32];
  mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),
                  (const uint8_t*)DEVICE_SECRET, strlen(DEVICE_SECRET),
                  (const uint8_t*)msg.c_str(), msg.length(), mac);
  char hex[65];
  for (int i = 0; i < 32; i++) sprintf(hex + i * 2, "%02x", mac[i]);
  return String(hex);
}

int postSigned(const String& body) {
  WiFiClientSecure tls;
  tls.setCACert(ROOT_CA);                  // never setInsecure()
  HTTPClient http;
  http.begin(tls, URL);
  String now = String((unsigned long)time(nullptr));
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-Device", DEVICE);
  http.addHeader("X-Time", now);
  http.addHeader("X-Signature", sign(String(DEVICE) + "." + now + "." + body));
  int status = http.POST(body);
  http.end();
  return status;
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  configTime(0, 0, "pool.ntp.org");        // TLS and signatures both need the time
  while (time(nullptr) < 1700000000) delay(250);
}

void loop() {
  Serial.println(postSigned("{\"temp\":21.6}"));
  delay(60000);
}
