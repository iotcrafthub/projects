#include <Arduino.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);                       // SDA, SCL
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {      // someone said ACK
      Serial.printf("Found 0x%02X\n", addr);
    }
  }
  Serial.println("Scan done");
}

void loop() {}
