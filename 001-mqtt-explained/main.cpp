// IoT Craft Hub #001 — MQTT Explained
// ESP32 + PubSubClient: publish a temperature every 10 s with a retained value and a Last Will.
// Library: PubSubClient by Nick O'Leary (Arduino Library Manager)
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "my-wifi";
const char* WIFI_PASS = "my-password";
const char* BROKER    = "192.168.1.10";   // your Mosquitto broker
const uint16_t PORT   = 1883;             // plain MQTT, LAN only (use TLS/8883 for anything else)

WiFiClient net;
PubSubClient mqtt(net);
unsigned long lastSend = 0;
unsigned long lastTry = 0;

float readTemperature() {
  // Replace with your sensor (DS18B20, SHT31, BME280...). Demo value:
  return 21.5 + (millis() / 1000 % 20) / 10.0;
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  mqtt.setServer(BROKER, PORT);
}

void loop() {
  if (!mqtt.connected() && millis() - lastTry > 2000) {   // retry every 2 s
    lastTry = millis();
    // client id, Last Will topic, Will QoS, Will retain, Will message
    if (mqtt.connect("esp32-living", "home/living/status", 1, true, "offline")) {
      mqtt.publish("home/living/status", "online", true);  // retained
      Serial.println("MQTT connected");
    }
  }
  mqtt.loop();

  if (mqtt.connected() && millis() - lastSend > 10000) {
    lastSend = millis();
    float t = readTemperature();
    mqtt.publish("home/living/temp", String(t, 1).c_str(), true);  // retained
  }
}
