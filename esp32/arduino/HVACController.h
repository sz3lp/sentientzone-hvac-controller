#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <FS.h>
#include <SPIFFS.h>
#include <WiFi.h>

enum class ControlMode {
    RELAY,
    MODBUS,
    BACNET
};

class HVACController {
public:
    HVACController();
    bool begin();
    void loop();
    bool loadConfig();

private:
    void applyLogic(float temperature);
    void failsafe();

    int dhtPin;
    int coolPin;
    int heatPin;
    int fanPin;
    float targetTemp;
    float threshold;
    ControlMode mode;

    DHT* dht;
};

