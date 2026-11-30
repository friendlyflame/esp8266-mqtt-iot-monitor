#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "WIFI_SSID";
const char* password = "WIFI_PASSWORD";

// Laptop IP address (where Mosquitto runs)
const char* mqtt_server = "MQTT_HOST";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
float temperature = 25.0;

void setup_wifi() {
  delay(10);
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");

    if (client.connect("ESP8266_NodeMCU")) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.print("Failed, state: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  setup_wifi();

  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  unsigned long now = millis();

  if (now - lastMsg > 5000) {
    lastMsg = now;

    // Generate simulated temperature
    temperature = random(200, 350) / 10.0;

    char msg[10];
    dtostrf(temperature, 4, 1, msg);

    client.publish("home/temperature", msg);

    Serial.print("Temperature Published: ");
    Serial.println(msg);
  }
}
