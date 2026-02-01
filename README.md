# SentientZone — HVAC Controller

Deployed Raspberry Pi HVAC controller with state-machine decision engine, manual override, telemetry, and safety interlocks; includes ESP32 zone-node firmware in MicroPython + C++.

- **State-machine based control** — Safe transitions with heat↔cool cooldown to protect equipment.
- **Hardware I/O** — DHT22 + PIR → relay actuation (cool / heat / fan); optional physical override button.
- **Reliability** — Watchdog (ESP32), sensor retries, failsafe modes (sensor failure → OFF), atomic state persistence.
- **Operations** — systemd service, Flask API, audit log with hash chaining for tamper-evident overrides.

---

## Architecture

![Architecture](docs/architecture.png)

```
Inputs (DHT22, PIR, Override) → Decision Engine → State Manager → HVAC Controller → Relays + API
                                    ↑
                            Override (API / button)
                            Persistence (state.json)
                            Telemetry (IFI / cloud)
```

See [docs/architecture.mmd](docs/architecture.mmd) for the Mermaid source (render to PNG if needed).

### State machine

![State machine](docs/state_machine.png)

Modes: OFF, FAN_ONLY, HEAT_ON, COOL_ON. Override wins over automatic logic; 10 s cooldown between HEAT ↔ COOL; sensor fail → OFF. Source: [docs/state_machine.mmd](docs/state_machine.mmd).

---

## Proof of Deployment (Field Logs + Hardware)

SentientZone was built and exercised on real Raspberry Pi hardware. Included artifacts show live decision output and the switching hardware used.

- [proof/decision_trace.png](proof/decision_trace.png) — decision-engine output (temp/humidity/motion → HVAC state)
- [proof/hardware_stack.png](proof/hardware_stack.png) — relay board used for heat/cool/fan switching
- [proof/pi_build.png](proof/pi_build.png) — Pi controller with DHT22 + PIR sensor wiring

---

## Hardware & Wiring

| Component   | Pi GPIO (BCM) | Role                          |
|------------|----------------|-------------------------------|
| DHT22      | 17             | Temperature / humidity       |
| PIR        | 27             | Motion                        |
| Cooling    | 23             | Relay OUT (active HIGH)       |
| Heating    | 22             | Relay OUT (active HIGH)       |
| Fan        | 24             | Relay OUT (active HIGH)       |
| Override   | 6              | Button IN (PUD_UP, LOW = press) |

Base path for config: `config/config.json`. Copy `config/config.json.example` to `config/config.json` and set pins, thresholds, and API key. Do not commit `config.json` or secrets.

---

## Quick Start (Pi)

```bash
git clone <REPO_URL> && cd sentientzone-hvac-controller
cp config/config.json.example config/config.json
# Edit config.json: pins, thresholds, api_key (or set SZ_API_KEY in env)
export SZ_API_KEY=<your-key>   # or config/api_key.secret
./setup.sh
sudo systemctl start sz_ui.service
```

Optional: `SZ_BASE_DIR` and `SZ_USER` override install location and service user (default `/home/pi/sz`, user `pi`).

---

## API (3 endpoints)

| Method | Endpoint    | Description |
|--------|-------------|-------------|
| GET    | `/state`    | Current state (mode, override_until, last_temp_f, last_motion_ts). |
| POST   | `/override` | Set timed override. Body: `{"mode":"FAN_ONLY","duration_minutes":30,"source":"api"}`. Header: `X-API-Key: <key>`. |
| GET    | `/healthz`  | Health: status, uptime_sec, mode, last_temp_f, errors. Returns 503 if sensor stale >60s. |

Additional: GET `/logs` serves the main log file (plain text).

---

## Safety & Failsafes

- **Invalid mode** — Rejected; no relay change.
- **Deactivate before activate** — All relays off before turning on any (no simultaneous heat+cool).
- **Heat↔cool cooldown** — 10 s minimum between HEAT_ON and COOL_ON; otherwise OFF during cooldown.
- **Sensor read failure** — Temperature `None` → mode OFF; error counter incremented.
- **Main loop exception** — Logged; telemetry event; loop continues after sleep.
- **State persistence** — Atomic write with backup; schema validation on load (reset to default on mismatch).
- **Health check** — `/healthz` returns 503 if no recent temp or data older than 60 s.
- **Override audit** — Every override written to `logs/override_log.jsonl` with hash chaining.

---

## ESP32 Zone Node

The `esp32/` folder contains firmware for an optional ESP32-based zone controller:

- **MicroPython** — Same control concept: DHT22, PIR, relays, LogicEngine with compressor lockout (180 s), fan pre/post timing, cloud/IFI.
- **Arduino / PlatformIO** — C++ build with SPIFFS config, DHT22, failsafe (sensor/WiFi fail → fan only), OTA, watchdog.

Use when you want a second zone or a standalone node; the Pi remains the primary deployed controller. Flash via PlatformIO or Arduino IDE; config on SPIFFS (`data/config.json` for PlatformIO).

---

## Design Choices

- **State machine** — Explicit modes (OFF, FAN_ONLY, HEAT_ON, COOL_ON) and legal transitions reduce invalid relay combinations and short-cycling.
- **Lockouts** — Heat↔cool cooldown (Pi) and compressor lockout (ESP32) protect hardware and avoid rapid reversal.
- **Fan pre/post** — ESP32 logic runs fan before/after compressor to improve reliability and airflow.

---

## Roadmap

- [ ] Optional Modbus/BACnet profile for commercial HVAC integration.
- [ ] Configurable cooldown and lockout times via config.
- [ ] Optional ESP32 → Pi reporting for multi-zone dashboards.

---

## Repo Structure

```
config/             Config (use .example; do not commit secrets)
state/              Runtime state (gitignored)
logs/               Logs, metrics, decision log (gitignored)
proof/              Proof pack: run logs, decision trace, wiring photo
docs/               Architecture, state-machine diagrams, API, troubleshooting
esp32/              ESP32 MicroPython + Arduino + PlatformIO firmware
main.py             Entry point
state_machine.py    Decision engine + safe transitions
control.py          HVAC mode → relays
hardware.py         GPIO abstraction
sensors.py          DHT22 + PIR
...
```

---

## License

MIT. See [LICENSE](LICENSE).

---

*When presenting this project: “I built a deployed HVAC controller as a safety-minded embedded/control system: explicit state transitions, interlocks, override and health endpoints, and operational logs. It’s closer to field equipment than a hobby project.”*
