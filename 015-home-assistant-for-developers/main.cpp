// A sensor that adds itself to Home Assistant. Library: PubSubClient
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-password";
const char* BROKER    = "192.168.1.10";
const char* MQTT_USER = "garden";
const char* MQTT_PASS = "your-mqtt-password";

const char* DISCOVERY = "homeassistant/sensor/garden_temp/config";
const char* CONFIG = R"({
  "name": "Temperature",
  "unique_id": "garden_temp",
  "state_topic": "garden/temp",
  "availability_topic": "garden/status",
  "device_class": "temperature",
  "state_class": "measurement",
  "unit_of_measurement": "°C",
  "device": {"identifiers": ["garden"], "name": "Garden"}
})";

WiFiClient net;
PubSubClient mqtt(net);

float readTemperature() { return 21.6; }   // replace with your sensor

void connectMqtt() {
  mqtt.setBufferSize(1024);                // default 256 is too small for CONFIG
  if (!mqtt.connect("garden", MQTT_USER, MQTT_PASS,
                    "garden/status", 0, true, "offline")) return;   // last will
  mqtt.publish(DISCOVERY, CONFIG, true);   // retained
  mqtt.publish("garden/status", "online", true);
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  mqtt.setServer(BROKER, 1883);
}

void loop() {
  if (!mqtt.connected()) { connectMqtt(); delay(1000); }
  mqtt.loop();
  static unsigned long last = 0;
  if (millis() - last > 30000) {
    last = millis();
    mqtt.publish("garden/temp", String(readTemperature(), 1).c_str());
  }
}
