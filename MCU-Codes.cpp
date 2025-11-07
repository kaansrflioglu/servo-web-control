#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Deneyap_Servo.h>

const char* ssid = "";
const char* password = "";
const char* serverUrl = "";

Servo servo1, servo2, servo3, servo4;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  servo1.attach(D15);
  servo2.attach(D14, 1);
  servo3.attach(D13, 2);
  servo4.attach(D12, 3);

  servo1.write(85);
  servo2.write(90);
  servo3.write(90);
  servo4.write(95);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    int httpCode = http.GET();

    if (httpCode == 200) {
      String payload = http.getString();
      Serial.println(payload);

      StaticJsonDocument<200> doc;
      DeserializationError error = deserializeJson(doc, payload);
      if (!error) {
        int a1 = doc["angles"][0];
        int a2 = doc["angles"][1];
        int a3 = doc["angles"][2];
        int a4 = doc["angles"][3];

        servo1.write(a1);
        servo2.write(a2);
        servo3.write(a3);
        servo4.write(a4);
      }
    } else {
      Serial.println("Failed to connect to server.");
    }
    http.end();
  }

  delay(100);
}