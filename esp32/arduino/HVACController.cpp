#include "HVACController.h"

HVACController::HVACController()
    : dhtPin(4), coolPin(23), heatPin(22), fanPin(21),
      targetTemp(22.0f), threshold(1.0f), mode(ControlMode::RELAY), dht(nullptr) {}

bool HVACController::begin() {
    if (!SPIFFS.begin(true)) {
        Serial.println("SPIFFS init failed");
        return false;
    }
    if (!loadConfig()) {
        Serial.println("Failed to load config, using defaults");
    }
    dht = new DHT(dhtPin, DHT22);
    dht->begin();
    pinMode(coolPin, OUTPUT);
    pinMode(heatPin, OUTPUT);
    pinMode(fanPin, OUTPUT);
    digitalWrite(coolPin, LOW);
    digitalWrite(heatPin, LOW);
    digitalWrite(fanPin, LOW);
    return true;
}

bool HVACController::loadConfig() {
    File f = SPIFFS.open("/config.json", FILE_READ);
    if (!f) {
        Serial.println("Config file not found");
        return false;
    }
    size_t size = f.size();
    std::unique_ptr<char[]> buf(new char[size + 1]);
    f.readBytes(buf.get(), size);
    buf[size] = '\0';
    DynamicJsonDocument doc(512);
    auto err = deserializeJson(doc, buf.get());
    if (err) {
        Serial.println("Failed to parse config");
        return false;
    }
    dhtPin = doc["dht_pin"].as<int>();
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
    return true;
}

void HVACController::loop() {
    float t = dht->readTemperature();
    bool sensorOk = !isnan(t);
    bool wifiOk = (WiFi.status() == WL_CONNECTED);

    if (!sensorOk || !wifiOk) {
        failsafe();
        return;
    }

    applyLogic(t);
}

void HVACController::applyLogic(float temperature) {
    if (temperature > targetTemp + threshold) {
        digitalWrite(coolPin, HIGH);
        digitalWrite(heatPin, LOW);
        digitalWrite(fanPin, HIGH);
    } else if (temperature < targetTemp - threshold) {
        digitalWrite(coolPin, LOW);
        digitalWrite(heatPin, HIGH);
        digitalWrite(fanPin, HIGH);
    } else {
        digitalWrite(coolPin, LOW);
        digitalWrite(heatPin, LOW);
        digitalWrite(fanPin, LOW);
    }
}

void HVACController::failsafe() {
    digitalWrite(coolPin, LOW);
    digitalWrite(heatPin, LOW);
    digitalWrite(fanPin, HIGH);
}

