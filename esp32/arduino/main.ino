#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include "HVACController.h"
#include "esp_task_wdt.h"

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

HVACController hvac;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected");
  } else {
    Serial.println("WiFi connect failed");
  }

  ArduinoOTA.setHostname("SentientZone");
  ArduinoOTA.begin();

  esp_task_wdt_init(30, true);
  esp_task_wdt_add(NULL);

  hvac.begin();
}

void loop() {
  ArduinoOTA.handle();
  hvac.loop();
  esp_task_wdt_reset();
  delay(1000);
}

