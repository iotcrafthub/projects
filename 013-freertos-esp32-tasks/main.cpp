// Three tasks, one queue. No libraries needed.
#include <Arduino.h>
#define LED_PIN 25

struct Reading { uint32_t ms; float temp; };
QueueHandle_t readings;

float readTemperature() { return 21.6; }            // replace with your sensor

void blinkTask(void*) {
  pinMode(LED_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    vTaskDelay(pdMS_TO_TICKS(500));                 // sleep, let others run
  }
}

void sensorTask(void*) {
  TickType_t wake = xTaskGetTickCount();
  for (;;) {
    Reading r = { millis(), readTemperature() };
    if (xQueueSend(readings, &r, 0) != pdTRUE) Serial.println("queue full");
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(1000));    // exactly once a second
  }
}

void networkTask(void*) {
  Reading r;
  for (;;) {
    xQueueReceive(readings, &r, portMAX_DELAY);     // sleep until data arrives
    vTaskDelay(pdMS_TO_TICKS(random(100, 1500)));   // pretend the network is slow
    Serial.printf("sent %.1f from %lu ms, %u waiting, stack left %u\n",
                  r.temp, (unsigned long)r.ms,
                  (unsigned)uxQueueMessagesWaiting(readings),
                  (unsigned)uxTaskGetStackHighWaterMark(NULL));
  }
}

void setup() {
  Serial.begin(115200);
  readings = xQueueCreate(10, sizeof(Reading));
  //                      function     name       stack  arg   prio  handle core
  xTaskCreatePinnedToCore(blinkTask,   "blink",   2048,  NULL, 1,    NULL,  1);
  xTaskCreatePinnedToCore(sensorTask,  "sensor",  4096,  NULL, 2,    NULL,  1);
  xTaskCreatePinnedToCore(networkTask, "network", 8192,  NULL, 1,    NULL,  0);
}

void loop() { vTaskDelete(NULL); }                  // we don't need the Arduino loop task
