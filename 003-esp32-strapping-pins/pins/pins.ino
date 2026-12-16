// IoT Craft Hub #003 - ESP32 pins you should never use
// Classic ESP32 (ESP32-WROOM-32 / DevKitC). S2, S3, C3, C6 have DIFFERENT pin rules.
// The compiler refuses to build if a pin choice is dangerous.

// ---- pin rules (classic ESP32) ----
constexpr bool isFlash(int g)     { return g >= 6 && g <= 11; }      // wired to the SPI flash
constexpr bool isInputOnly(int g) { return g >= 34 && g <= 39; }     // no output, no pull-ups
constexpr bool isStrapping(int g) {                                   // read at reset
  return g == 0 || g == 2 || g == 5 || g == 12 || g == 15;
}
constexpr bool isSerial0(int g)   { return g == 1 || g == 3; }       // USB serial (upload, monitor)
constexpr bool isAdc2(int g) {                                        // no analogRead with Wi-Fi on
  return g == 0 || g == 2 || g == 4 || (g >= 12 && g <= 15) || (g >= 25 && g <= 27);
}

// ---- your pins ----
constexpr int RELAY_PIN  = 26;   // output
constexpr int BUTTON_PIN = 34;   // input only: needs an external pull-up
constexpr int POT_PIN    = 32;   // analog, ADC1: works with Wi-Fi

// outputs
static_assert(!isFlash(RELAY_PIN),     "RELAY_PIN is wired to the flash chip");
static_assert(!isInputOnly(RELAY_PIN), "RELAY_PIN cannot drive an output");
static_assert(!isStrapping(RELAY_PIN), "RELAY_PIN is a strapping pin");
static_assert(!isSerial0(RELAY_PIN),   "RELAY_PIN is the USB serial port");
// inputs
static_assert(!isFlash(BUTTON_PIN),    "BUTTON_PIN is wired to the flash chip");
static_assert(!isStrapping(BUTTON_PIN),"BUTTON_PIN is a strapping pin");
// analog with Wi-Fi
static_assert(!isAdc2(POT_PIN),        "POT_PIN is on ADC2: analogRead fails while Wi-Fi is on");

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);    // GPIO34-39: add a 10k resistor to 3.3 V
  Serial.printf("Boot OK. Relay GPIO%d, button GPIO%d, pot GPIO%d\n",
                RELAY_PIN, BUTTON_PIN, POT_PIN);
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  digitalWrite(RELAY_PIN, pressed ? HIGH : LOW);
  Serial.printf("button=%d pot=%d\n", pressed, analogRead(POT_PIN));
  delay(200);
}
