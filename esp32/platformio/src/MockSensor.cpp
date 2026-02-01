#include "MockSensor.h"

void MockSensor::begin() {
    // Nothing to initialize in simulation
}

float MockSensor::readTemperature() {
    // Return a pseudo-random temperature between 20.0 and 30.0 C
    return 20.0f + (random(0, 1000) / 100.0f); // 20.00 - 30.00
}

float MockSensor::readHumidity() {
    // Return a pseudo-random humidity between 30% and 70%
    return 30.0f + (random(0, 4000) / 100.0f); // 30.00 - 70.00
}

