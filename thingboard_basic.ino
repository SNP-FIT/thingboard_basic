#include <WiFi.h>
#include <PubSubClient.h>

#include "DHT.h"
#define DHTPIN 26
#define DHTTYPE DHT11

const char* ssid = "BPSQUARE";
const char* password = "WhoAreYou?";


const char* mqtt_server = "mqtt.thingsboard.cloud";

WiFiClient espClient;
PubSubClient client(espClient);

DHT dht(DHTPIN, DHTTYPE);

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  for (int i=0;i<length;i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);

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
