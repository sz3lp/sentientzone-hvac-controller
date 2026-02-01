# SentientZone ESP32 Firmware Scaffold

This repository contains a basic MicroPython firmware scaffold for an ESP32-based HVAC zone controller. It demonstrates configuration loading, sensor polling, relay control, decision logic and cloud communication.

## Files
- `main.py` - application entry point
- `config.py` - configuration loader and remote update helper
- `sensor.py` - DHT22 and PIR sensor drivers
- `relay.py` - relay abstractions for cooling, heating and fan
- `logic.py` - HVAC control logic with safety rules
- `cloud.py` - cloud synchronization helper
- `ifi.py` - boot/error event reporter
- `state.py` - persistent state storage
- `config.json` - example local configuration

This code is meant as a starting point for building a more complete system.
