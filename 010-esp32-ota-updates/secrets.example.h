#pragma once
// Copy to secrets.h and fill in. Never commit secrets.h.
#define WIFI_SSID "your-wifi"
#define WIFI_PASS "your-password"
#define OTA_PASS  "a-long-ota-password"
static const char ROOT_CA[] = R"(-----BEGIN CERTIFICATE-----
...root certificate of the CA that signed your server...
-----END CERTIFICATE-----)";
