// IoT Craft Hub #002 - Control an ESP32 from your phone with MQTT
// Board: any ESP32 (Arduino core). Library: PubSubClient by Nick O'Leary.
// Commands in:  home/living/lamp/set    (ON | OFF | TOGGLE)
// State out:    home/living/lamp/state  (ON | OFF, retained)

#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "my-wifi";
const char* WIFI_PASS = "my-password";
const char* BROKER    = "192.168.1.10";

const char* TOPIC_SET   = "home/living/lamp/set";
const char* TOPIC_STATE = "home/living/lamp/state";
const int   RELAY_PIN   = 26;     // safe general-purpose pin
const bool  ACTIVE_LOW  = true;   // many relay boards switch ON when IN is LOW

WiFiClient net;
PubSubClient mqtt(net);
bool lampOn = false;

void setRelay(bool on) {
  lampOn = on;
  digitalWrite(RELAY_PIN, on == ACTIVE_LOW ? LOW : HIGH);
}

void publishState() {
  mqtt.publish(TOPIC_STATE, lampOn ? "ON" : "OFF", true);  // retained
}

// PubSubClient shares ONE buffer for incoming and outgoing messages:
// copy the payload first, publish afterwards.
void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];  // not null-terminated
  msg.trim();
  msg.toUpperCase();

  if (msg == "ON")          setRelay(true);
  else if (msg == "OFF")    setRelay(false);
  else if (msg == "TOGGLE") setRelay(!lampOn);
  else return;                                  // ignore anything else
  publishState();
}

void connectMqtt() {
  while (!mqtt.connected()) {
    if (mqtt.connect("esp32-lamp")) {
      mqtt.subscribe(TOPIC_SET, 1);   // clean session: subscribe again after every reconnect
      publishState();
    } else {
      delay(2000);
    }
  }
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();   // incoming messages are processed here
}
