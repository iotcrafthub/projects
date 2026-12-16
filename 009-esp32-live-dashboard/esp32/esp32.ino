#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-password";
const char* API_URL   = "http://192.168.1.10:8000/api/readings";
const char* API_KEY   = "change-me";

float readTemperature() { return 21.6; }   // replace with your sensor

bool postReading(float t) {
  HTTPClient http;
  http.setTimeout(5000);
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-API-Key", API_KEY);
  String body = "{\"device\":\"garden\",\"temp\":" + String(t, 1) + "}";
  int status = http.POST(body);
  Serial.printf("%d %s\n", status, http.getString().c_str());
  http.end();
  return status == 201;
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) postReading(readTemperature());
  delay(60000);
}
