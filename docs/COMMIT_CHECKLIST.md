# Repo Hygiene — Commit Checklist

Before making the repo public or sharing the link (e.g. SpaceX / portfolio):

## Non-negotiable

- [ ] **No secrets** — Remove or redact API keys, tokens, real IFI/cloud URLs from committed files. Use `config/config.json.example` only; keep real `config/config.json` and `config/api_key.secret` local and gitignored.
- [ ] **Config** — `config/config.json` is in `.gitignore`. Repo contains only `config/config.json.example`.
- [ ] **Paths** — No hardcoded `/home/pi/...` in code; use `SZ_BASE_DIR` (default `/home/pi/sz` is fine). Docs/troubleshooting use `$SZ_BASE_DIR` or `$BASE` in examples.
- [ ] **LICENSE** — Present (MIT or your choice).
- [ ] **.gitignore** — Covers: `config/config.json`, `config/api_key.secret`, `state/*.json`, `logs/`, `__pycache__/`, `.venv/`, coverage artifacts.

## Recommended

- [ ] **Proof pack** — Replace `proof/pi_run.log` and `proof/decision_trace.log` with real snippets (or leave placeholders and add real ones later). Add `proof/wiring_photo.jpg` and/or `proof/demo.gif` if you have them.
- [ ] **Diagrams** — Render `docs/architecture.mmd` and `docs/state_machine.mmd` to PNG (e.g. [mermaid.live](https://mermaid.live) or `mermaid-cli`) and save as `docs/architecture.png`, `docs/state_machine.png`, or link images in README.
- [ ] **Repo name** — When publishing, use `sentientzone-hvac-controller` (or `rpi-hvac-controller`). Keep “SentientZone” as product name in README.

## Quick verify

```bash
git status
git check-ignore -v config/config.json state/state.json logs/
# Ensure no api_key or real URLs in tracked files:
git grep -i "api_key\|CHANGE_ME\|example.com" -- '*.json' '*.py'  # review hits
```
