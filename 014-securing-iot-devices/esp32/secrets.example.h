#pragma once
#define WIFI_SSID     "your-wifi"
#define WIFI_PASS     "your-password"
#define DEVICE_SECRET "a-long-random-secret-per-device"
static const char ROOT_CA[] = R"(-----BEGIN CERTIFICATE-----
...root certificate of the CA that signed your server...
-----END CERTIFICATE-----)";
