#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 13
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqttServer = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient mqtt(espClient);

float buffer[5];
int count = 0;

void setup() {
  Serial.begin(15200);

  dht.begin();

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");

  mqtt.setServer(mqttServer, 1883);

  while (!mqtt.connected()) {
    Serial.println("Connecting MQTT...");
    mqtt.connect("ESP32");
    delay(500);
  }

  Serial.println("MQTT Connected");
}

void loop() {

  // Reconnect WiFi
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, password);
  }

  // Reconnect MQTT
  if (!mqtt.connected()) {
    mqtt.connect("ESP32");
  }

  mqtt.loop();

  // Read temperature
  float temperature = dht.readTemperature();

  if (!isnan(temperature)) {

    Serial.print("Temperature: ");
    Serial.println(temperature);

    // Network available
    if (WiFi.status() == WL_CONNECTED && mqtt.connected()) {

      // Send old readings
      for (int i = 0; i < count; i++) {
        mqtt.publish("esp32/temperature", String(buffer[i]).c_str());
        Serial.println("Buffered data sent");
      }

      count = 0;

      // Send current reading
      mqtt.publish("esp32/temperature", String(temperature).c_str());
      Serial.println("Data published");

    }

    // Network unavailable
    else {

      if (count < 5) {
        buffer[count] = temperature;
        count++;

        Serial.println("Data stored offline");
      }
    }
  }

  delay(5000);
}