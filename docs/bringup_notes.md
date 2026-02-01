# Bring-up Notes

Short technical notes from hardware bring-up and test runs.

- **Sensor** — DHT22 for temperature and humidity; read every loop interval (e.g. 5 s).
- **Relay module** — 8-channel board (e.g. SONGLE SRD-05VDC-SL-C); three channels used for cool, heat, fan; GPIO active-high.
- **Motion gating** — PIR input; conditioning (heat/cool) only when motion is active within `motion_timeout` (e.g. 300 s).
- **Cooldown interlock** — 10 s minimum between HEAT_ON and COOL_ON to protect equipment; state machine enforces OFF during cooldown.
- **Override mechanism** — Timed override via API (X-API-Key) or physical button; override wins over automatic logic until expiry; audit log with hash chaining.
