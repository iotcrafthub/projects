// One reading, three protocols. Libraries: PubSubClient, WebSockets (Markus Sattler)
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <WebSocketsServer.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-password";
const char* API_URL   = "http://192.168.1.10/api/readings";
const char* BROKER    = "192.168.1.10";

WiFiClient net;
PubSubClient mqtt(net);
WebSocketsServer ws(81);          // browsers connect to ws://<esp32-ip>:81

float readTemperature() { return 21.6; }   // replace with your sensor

void sendHttp(const String& json) {
  HTTPClient http;
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");
  int status = http.POST(json);
  Serial.printf("HTTP status %d\n", status);
  http.end();
}

void sendMqtt(const String& json) {
  if (!mqtt.connected()) mqtt.connect("esp32-garden");
  mqtt.publish("home/garden/temp", json.c_str());
}

void sendWebSocket(String json) {
  ws.broadcastTXT(json);          // every open browser tab gets it
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.println(WiFi.localIP());
  mqtt.setServer(BROKER, 1883);
  ws.begin();
}

void loop() {
  mqtt.loop();
  ws.loop();
  static unsigned long last = 0;
  if (millis() - last >= 10000) {
    last = millis();
    String json = "{\"temp\":" + String(readTemperature(), 1) + "}";
    sendHttp(json);
    sendMqtt(json);
    sendWebSocket(json);
  }
}
