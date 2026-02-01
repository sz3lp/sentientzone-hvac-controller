#include <Arduino.h>
#include "HVACController.h"

HVACController hvac;

void setup() {
    Serial.begin(115200);
    Serial.println("[MAIN] Booting simulated ESP32 HVAC controller");

    // Stub WiFi connection
    Serial.println("[MAIN] Simulating WiFi connection...");
    delay(500);
    Serial.println("[MAIN] WiFi connected");

    // Stub OTA setup
    Serial.println("[MAIN] OTA initialized (simulated)");

    hvac.begin();
}

void loop() {
    hvac.loop();

    // Simulate OTA handler and watchdog
    Serial.println("[MAIN] OTA handle and watchdog tick (simulated)");
    delay(1000);
}

