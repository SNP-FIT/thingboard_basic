#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "DHT.h"
#define DHTPIN 26
#define DHTTYPE DHT11

#define RELAY1_PIN 32
#define RELAY2_PIN 33

const char* ssid = "BPSQUARE";
const char* password = "WhoAreYou?";


const char* mqtt_server = "mqtt.thingsboard.cloud";

WiFiClient espClient;
PubSubClient client(espClient);

DHT dht(DHTPIN, DHTTYPE);

void callback(char* topic, byte* payload, unsigned int length) {
  char data[50];
  strncpy(data, (char*)payload, length);
  data[length] = '\0';
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, data);

  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }

  const char* method = doc["method"];
  Serial.println(method);
  if (strcmp(method, "turnOn1") == 0) {
    digitalWrite(RELAY1_PIN, HIGH);
  } else if (strcmp(method, "turnOff1") == 0) {
    digitalWrite(RELAY1_PIN, LOW);
  } else if (strcmp(method, "turnOn2") == 0) {
    digitalWrite(RELAY2_PIN, HIGH);
  } else if (strcmp(method, "turnOff2") == 0) {
    digitalWrite(RELAY2_PIN, LOW);
  }
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Wifi Connected");

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  if (client.connect("ESP32_Test", "8pyAavZEpL5XWigXbxHJ", "")) {
    Serial.println("Connected to Broker");
    client.subscribe("v1/devices/me/rpc/request/+");
  } else {
    Serial.println("Failed");
  }
}

void loop() {
  // float t = dht.readTemperature();
  // float h = dht.readHumidity();

  // char data[50];
  // sprintf(data, "{\"temperature\":%.1f,\"humidity\":%.1f}", t, h);

  // client.publish("v1/devices/me/telemetry", data);
  client.loop();
  // Serial.println(data);
  // delay(10000);
}
