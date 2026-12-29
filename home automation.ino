#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Home Automation"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// WiFi settings for Wokwi
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// LED pins
#define LED_POWER 18
#define LED_CONNECTING 19
#define LED_WIFI 21
#define LED_CLOUD 22

// Relay pin
#define RELAY_PIN 23

// Common active-LOW relay module
#define RELAY_ON LOW
#define RELAY_OFF HIGH

void controlBulb(int state) {
  if (state == 1) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    Serial.println("BULB ON");
  } else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("BULB OFF");
  }
}

// Blynk mobile app control
BLYNK_WRITE(V0) {
  int value = param.asInt();
  controlBulb(value);
}

// Sync app state after cloud reconnect
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_POWER, OUTPUT);
  pinMode(LED_CONNECTING, OUTPUT);
  pinMode(LED_WIFI, OUTPUT);
  pinMode(LED_CLOUD, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Initial status
  digitalWrite(LED_POWER, HIGH);
  digitalWrite(LED_CONNECTING, LOW);
  digitalWrite(LED_WIFI, LOW);
  digitalWrite(LED_CLOUD, LOW);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Connect WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass, 6);

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_CONNECTING, !digitalRead(LED_CONNECTING));
    delay(300);
  }

  digitalWrite(LED_CONNECTING, LOW);
  digitalWrite(LED_WIFI, HIGH);

  Serial.println("WiFi Connected!");

  // Connect Blynk cloud
  Blynk.config(BLYNK_AUTH_TOKEN);

  Serial.println("Connecting to Blynk...");

  while (!Blynk.connect(1000)) {
    digitalWrite(LED_CLOUD, !digitalRead(LED_CLOUD));
    Serial.println("Waiting for Blynk...");
  }

  digitalWrite(LED_CLOUD, HIGH);

  Serial.println("Home Automation Ready!");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_WIFI, LOW);
    digitalWrite(LED_CLOUD, LOW);
    digitalWrite(LED_CONNECTING, !digitalRead(LED_CONNECTING));

    WiFi.reconnect();
    delay(300);
    return;
  }

  digitalWrite(LED_CONNECTING, LOW);
  digitalWrite(LED_WIFI, HIGH);

  if (!Blynk.connected()) {
    digitalWrite(LED_CLOUD, LOW);
    Blynk.connect(100);
  } else {
    digitalWrite(LED_CLOUD, HIGH);
  }

  Blynk.run();
}
