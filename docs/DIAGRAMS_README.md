# Diagram PNGs

The README references two PNGs rendered from the Mermaid sources:

- **architecture.png** — From [architecture.mmd](architecture.mmd). Inputs → Decision (State Machine + Override Manager) → Persistence → Outputs (Relays + Flask API).
- **state_machine.png** — From [state_machine.mmd](state_machine.mmd). States OFF, FAN_ONLY, HEAT_ON, COOL_ON with transition conditions and cooldown rules.

**To add the PNGs:** Export both `.mmd` files from [mermaid.live](https://mermaid.live) (or use `mermaid-cli`), then save the images in this folder as `architecture.png` and `state_machine.png`.
