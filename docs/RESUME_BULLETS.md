# Resume — Technical Projects: SentientZone HVAC Controller (Raspberry Pi + ESP32)

Paste-ready bullets for **Technical Projects** → **SentientZone — HVAC Controller**.

---

- Built and deployed a Raspberry Pi HVAC controller integrating DHT22 + PIR inputs with relay actuation (heat/cool/fan) via a state-machine decision engine and safe transition interlocks.

- Implemented operational safety features: heat↔cool cooldown, sensor-failure fallback states, manual override layer, and atomic state persistence to prevent corrupt recovery.

- Shipped as a managed service (systemd) with a Flask API for live status, overrides, and health checks; added metrics + structured logging for field debugging.

- Developed ESP32 zone-node firmware (MicroPython + C++/PlatformIO) with watchdog, compressor lockout, and relay sequencing (fan pre/post) to protect hardware and reduce short-cycling.

- Created audit logging with hash chaining for override events to support tamper-evident operational records.

---

*These bullets reposition you from “maintenance” to “systems/integration.”*
