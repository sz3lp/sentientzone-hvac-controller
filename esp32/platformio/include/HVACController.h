#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <FS.h>
#include <SPIFFS.h>
#include "MockSensor.h"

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

private:
    bool loadConfig();
    void applyLogic(float temperature);
    void failsafe();

    int coolPin;
    int heatPin;
    int fanPin;
    float targetTemp;
    float threshold;
    ControlMode mode;

    MockSensor sensor;
};

