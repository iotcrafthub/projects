// Which ESP32 do I have? Runs on any ESP32 family chip supported by the Arduino core.
#include <Arduino.h>
void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.printf("Chip:   %s\n", ESP.getChipModel());
  Serial.printf("Cores:  %d\n", ESP.getChipCores());
  Serial.printf("Clock:  %u MHz\n", (unsigned)ESP.getCpuFreqMHz());
  Serial.printf("Flash:  %u MB\n", (unsigned)(ESP.getFlashChipSize() / 1048576));
  Serial.printf("PSRAM:  %u KB\n", (unsigned)(ESP.getPsramSize() / 1024));
  Serial.printf("Heap:   %u KB free\n", (unsigned)(ESP.getFreeHeap() / 1024));
}

void loop() {}
