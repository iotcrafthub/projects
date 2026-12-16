// Wi-Fi setup portal without extra libraries: Preferences + access point + DNS + web page
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>

#define RESET_BUTTON 33                  // to GND; hold at power-on to change Wi-Fi
const char* AP_NAME = "Garden-Setup";
const char* AP_PASS = "change-this-pw";  // at least 8 characters

Preferences prefs;
WebServer web(80);
DNSServer dns;
bool portalActive = false;

const char PAGE[] = R"(<!doctype html><meta name=viewport content="width=device-width">
<h1>Garden sensor</h1><form method=post action=/save>
<p>Wi-Fi name<br><input name=ssid maxlength=32 required>
<p>Password<br><input name=pass type=password maxlength=63>
<p><button>Save</button></form>)";

bool connectSaved() {
  prefs.begin("wifi", true);             // read-only
  String ssid = prefs.getString("ssid", "");
  String pass = prefs.getString("pass", "");
  prefs.end();
  if (ssid == "") return false;

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), pass.c_str());
  for (int i = 0; i < 60 && WiFi.status() != WL_CONNECTED; i++) delay(250);
  return WiFi.status() == WL_CONNECTED;
}

void handleSave() {
  prefs.begin("wifi", false);            // read-write
  prefs.putString("ssid", web.arg("ssid"));
  prefs.putString("pass", web.arg("pass"));
  prefs.end();
  web.send(200, "text/plain", "Saved. Restarting...");
  delay(1000);
  ESP.restart();
}

void startPortal() {
  portalActive = true;
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_NAME, AP_PASS);
  dns.start(53, "*", WiFi.softAPIP());   // every name leads to us

  web.on("/", []() { web.send(200, "text/html", PAGE); });
  web.on("/save", HTTP_POST, handleSave);
  web.onNotFound([]() {                  // phone's connectivity check lands here
    web.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/");
    web.send(302, "text/plain", "");
  });
  web.begin();
}

void setup() {
  Serial.begin(115200);
  pinMode(RESET_BUTTON, INPUT_PULLUP);
  bool forced = digitalRead(RESET_BUTTON) == LOW;
  if (forced || !connectSaved()) startPortal();
  else Serial.println(WiFi.localIP());
}

void loop() {
  if (portalActive) {
    dns.processNextRequest();
    web.handleClient();
    if (millis() > 300000) ESP.restart();   // five minutes: try the saved network again
    return;
  }
  // ... your normal code ...
}
