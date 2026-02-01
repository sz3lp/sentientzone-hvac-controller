# Exact Repo File Tree (sentientzone-hvac-controller)

Use this when publishing or flattening the repo. Root = Pi controller; `esp32/` = zone-node firmware.

```
sentientzone-hvac-controller/
├── .github/
│   └── workflows/
│       └── test.yml
├── .gitignore
├── README.md
├── LICENSE
├── config/
│   └── config.json.example
├── docs/
│   ├── api.md
│   ├── architecture.mmd
│   ├── state_machine.mmd
│   ├── configuration.md
│   ├── overview.md
│   ├── troubleshooting.md
│   ├── COMMIT_CHECKLIST.md
│   ├── DEMO_SCRIPT.md
│   ├── REPO_TREE.md
│   └── RESUME_BULLETS.md
├── proof/
│   ├── README.md
│   ├── decision_trace.png
│   ├── hardware_stack.png
│   └── pi_build.png
├── esp32/
│   ├── README.md
│   ├── config.json
│   ├── main.py
│   ├── logic.py
│   ├── sensor.py
│   ├── relay.py
│   ├── state.py
│   ├── config.py
│   ├── cloud.py
│   ├── ifi.py
│   ├── arduino/
│   │   ├── main.ino
│   │   ├── HVACController.cpp
│   │   ├── HVACController.h
│   │   └── config.json
│   └── platformio/
│       ├── platformio.ini
│       ├── data/
│       │   └── config.json
│       ├── include/
│       │   ├── HVACController.h
│       │   └── MockSensor.h
│       └── src/
│           ├── main.cpp
│           ├── HVACController.cpp
│           └── MockSensor.cpp
├── main.py
├── state_machine.py
├── control.py
├── hardware.py
├── sensors.py
├── state_manager.py
├── override_handler.py
├── button_override.py
├── server.py
├── logger.py
├── metrics.py
├── audit.py
├── ifi_reporter.py
├── cloud_sync.py
├── requirements.txt
├── requirements-dev.txt
├── setup.sh
├── deploy_to_pi.sh
├── sz_ui.service
└── tests/
    ├── __init__.py
    ├── mocks/
    │   ├── __init__.py
    │   ├── mock_hardware.py
    │   └── mock_sensors.py
    ├── test_control.py
    ├── test_main.py
    ├── test_override_handler.py
    ├── test_sensors.py
    ├── test_server.py
    └── test_state_manager.py
```

**Not in repo (gitignored):** `config/config.json`, `config/api_key.secret`, `state/state.json`, `state/state_backup.json`, `logs/`, `proof/demo.gif` (optional).

**Optional:** Render `docs/architecture.mmd` and `docs/state_machine.mmd` to `docs/architecture.png` and `docs/state_machine.png` for README images.
