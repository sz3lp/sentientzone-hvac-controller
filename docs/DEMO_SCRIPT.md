# Demo Script (~3 minutes)

Goal: show you can run, observe, override, and recover safely. Run on the Pi (or SSH).

## 1. Service is real

```bash
systemctl status sz_ui
```

Shows service loaded and active (running).

## 2. Health and state

```bash
curl -s http://127.0.0.1:8080/healthz | python3 -m json.tool
curl -s http://127.0.0.1:8080/state  | python3 -m json.tool
```

Expect `status: ok` (or `error` if sensor stale), uptime, mode, last_temp_f.

## 3. Trigger override

Set API key (use the value from your config or env):

```bash
export SZ_KEY="your-api-key-from-config"
curl -s -X POST http://127.0.0.1:8080/override \
  -H "X-API-Key: $SZ_KEY" \
  -H "Content-Type: application/json" \
  -d '{"mode":"FAN_ONLY","duration_minutes":5,"source":"demo"}' | python3 -m json.tool
```

Expect `override_mode`, `override_until` in response.

## 4. Confirm in logs

```bash
tail -5 "$SZ_BASE_DIR/logs/decision.log"
# or if SZ_BASE_DIR not set:
tail -5 /home/pi/sz/logs/decision.log
```

You should see a line with `override=True`, `requested=FAN_ONLY`, `final=FAN_ONLY`.

## 5. Clear override / return to automatic

- Wait for override to expire (duration_minutes), or
- Apply override with `"mode":"OFF","duration_minutes":0` (if supported) or restart and rely on expiry.

Then `curl -s http://127.0.0.1:8080/state` again — override_until should be null and mode driven by temp/motion.

---

**Optional:** Record this once (screen capture) as a permanent interview asset.
