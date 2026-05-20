#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

#include "secrets.h"

WiFiClient espClient;
PubSubClient client(espClient);

#define LED_PIN 12
#define DEVICE_ID "8266Button"
#define BASE_TOPIC "homeassistant/button/" DEVICE_ID
#define DISCOVERY_TOPIC BASE_TOPIC "/config"
#define COMMAND_TOPIC BASE_TOPIC "/press"
#define AVAILABILITY_TOPIC BASE_TOPIC "/availability"

const char* discovery_payload =
  "{"
  "\"~\": \"" BASE_TOPIC "/\","
  "\"name\": \"8266 Button\","
  "\"uniq_id\": \"" DEVICE_ID "\","
  "\"cmd_t\": \"~press\","
  "\"pl_prs\": \"PRESS\","
  "\"dev\": {"
    "\"ids\": [\"" DEVICE_ID "\"],"
    "\"name\": \"ESP8266 Button\","
    "\"mf\": \"Owen\","
    "\"mdl\": \"8266 D331\","
    "\"sw\": \"1.0\""
  "},"
  "\"avty_t\": \"~availability\","
  "\"pl_avail\": \"online\","
  "\"pl_not_avail\": \"offline\""
  "}";

void toggle_led() {
  digitalWrite(LED_PIN, HIGH);
  delay(200);
  digitalWrite(LED_PIN, LOW);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();

  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);
  

  if (String(topic) == COMMAND_TOPIC && message == "PRESS") {
    toggle_led();
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect(DEVICE_ID, mqtt_user, mqtt_pass, AVAILABILITY_TOPIC, 0, true, "offline")) {
      Serial.println("connected");
      client.subscribe(COMMAND_TOPIC);

      // Publish retained discovery message after connection
      client.publish(DISCOVERY_TOPIC, discovery_payload, true);
      // Publish availability
      client.publish(AVAILABILITY_TOPIC, "online", true);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
