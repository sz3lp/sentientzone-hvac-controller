#include "HVACController.h"

HVACController::HVACController()
    : coolPin(23), heatPin(22), fanPin(21),
      targetTemp(22.0f), threshold(1.0f), mode(ControlMode::RELAY) {}

bool HVACController::begin() {
    if (!SPIFFS.begin(true)) {
        Serial.println("[HVAC] SPIFFS init failed");
        return false;
    }
    if (!loadConfig()) {
        Serial.println("[HVAC] Using default configuration");
    }
    sensor.begin();
    Serial.println("[HVAC] Controller started");
    return true;
}

bool HVACController::loadConfig() {
    File f = SPIFFS.open("/config.json", FILE_READ);
    if (!f) {
        Serial.println("[HVAC] Config not found");
        return false;
    }
    DynamicJsonDocument doc(512);
    auto err = deserializeJson(doc, f);
    if (err) {
        Serial.println("[HVAC] Failed to parse config");
        return false;
    }
    coolPin = doc["cool_pin"].as<int>();
    heatPin = doc["heat_pin"].as<int>();
    fanPin = doc["fan_pin"].as<int>();
    targetTemp = doc["target_temp"].as<float>();
    threshold = doc["threshold"].as<float>();
    String modeStr = doc["control_mode"].as<String>();
    if (modeStr == "modbus") {
        mode = ControlMode::MODBUS;
    } else if (modeStr == "bacnet") {
        mode = ControlMode::BACNET;
    } else {
        mode = ControlMode::RELAY;
    }
    Serial.println("[HVAC] Config loaded");
    return true;
}

void HVACController::loop() {
    float temp = sensor.readTemperature();
    Serial.printf("[HVAC] Temp: %.2f C\n", temp);
    // In a real device we would also check WiFi status
    bool sensorOk = !isnan(temp);
    bool wifiOk = true;

    if (!sensorOk || !wifiOk) {
        failsafe();
        return;
    }

    applyLogic(temp);
}

void HVACController::applyLogic(float temperature) {
    if (temperature > targetTemp + threshold) {
        Serial.println("[HVAC] Cooling ON, Heating OFF, Fan ON");
    } else if (temperature < targetTemp - threshold) {
        Serial.println("[HVAC] Heating ON, Cooling OFF, Fan ON");
    } else {
        Serial.println("[HVAC] All relays OFF");
    }
}

void HVACController::failsafe() {
    Serial.println("[HVAC] FAILSAFE MODE: Fan ON only");
}

