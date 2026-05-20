# MQTT Button (ESP8266)

PlatformIO project for an Adafruit Feather HUZZAH ESP8266 that acts as a Home Assistant MQTT button.

- Registers with Home Assistant via MQTT discovery
- Listens for a `"PRESS"` message on its command topic
- Toggles an LED on GPIO 12 for 200 ms when pressed
- Publishes online/offline availability

## Secrets

WiFi and MQTT credentials are stored in `include/secrets.h` (gitignored).
Copy the template below and fill in your values:

```cpp
#ifndef SECRETS_H
#define SECRETS_H

const char* ssid        = "your-ssid";
const char* password    = "your-password";
const char* mqtt_server = "mqtt-broker-ip";
const char* mqtt_user   = "mqtt-username";
const char* mqtt_pass   = "mqtt-password";

#endif
```

## MQTT Topics

| Topic | Purpose |
|-------|---------|
| `homeassistant/button/8266Button/config` | Discovery config (retained) |
| `homeassistant/button/8266Button/press` | Command topic |
| `homeassistant/button/8266Button/availability` | Online/offline status |
