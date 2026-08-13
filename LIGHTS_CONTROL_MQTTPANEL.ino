#include <WiFi.h>
#include <PubSubClient.h>

// Wi-Fi Settings
const char* ssid = "Hafizs iPhone";
const char* password = "hafizshalg";

// MQTT Broker Settings
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// MQTT topic
const char* mqtt_topic = "esp32/stm31733/lightcontrol";

// LED Pin
const int LED_PIN = 2;

// Create Wi-Fi and MQTT objects
WiFiClient espClient;
PubSubClient client(espClient);

// Connect ESP32 to Wi-Fi
void setup_wifi() {

  delay(10);

  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// MQTT Callback Function
// Runs when a message is received
void callback(char* topic, byte* payload, unsigned int length) {

  Serial.print("Message received on topic: ");
  Serial.println(topic);

  // Convert received message to String
  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Message: ");
  Serial.println(message);

  // Control LED
  if (message == "ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED is ON");
  }

  else if (message == "OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED is OFF");
  }
}

// Connect / Reconnect to MQTT Broker
void reconnect() {

  while (!client.connected()) {

    Serial.print("Connecting to MQTT broker...");

    // Generate a unique MQTT client ID
    String clientID = "ESP32Client-";
    clientID += String(random(0xffff), HEX);

    if (client.connect(clientID.c_str())) {

      Serial.println("connected!");

      // Subscribe to MQTT topic
      client.subscribe(mqtt_topic);

      Serial.print("Subscribed to: ");
      Serial.println(mqtt_topic);

    }

    else {

      Serial.print("Failed, rc=");
      Serial.print(client.state());

      Serial.println(" - retrying in 5 seconds");

      delay(5000);
    }
  }
}

void setup() {

  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Connect to Wi-Fi
  setup_wifi();

  // Configure MQTT server
  client.setServer(mqtt_server, mqtt_port);

  // Set callback function
  client.setCallback(callback);
}

void loop() {

  // Check MQTT connection
  if (!client.connected()) {
    reconnect();
  }

  // Process incoming MQTT messages
  client.loop();
}