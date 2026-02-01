#pragma once

#include <Arduino.h>

class MockSensor {
public:
    void begin();
    float readTemperature();
    float readHumidity();
};

