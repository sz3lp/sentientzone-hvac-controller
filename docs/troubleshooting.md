# Troubleshooting

This guide covers common issues seen when deploying SentientZone.

## Sensor Read Failures

- Ensure the DHT22 and PIR sensors are wired correctly.
- Check that the pins in `config/config.json` match your wiring.
- Look for errors in `$SZ_BASE_DIR/logs/sentientzone.log` (default `/home/pi/sz` if unset).

## Permission Denied on GPIO

- The service must run with permissions to access `/dev/gpiomem`.
- Running via the provided `sz_ui.service` unit grants the required access.

## Service Will Not Start

- Inspect the service logs with `sudo journalctl -u sz_ui.service`.
- Verify Python dependencies are installed (e.g. in `$SZ_BASE_DIR/venv` if using a venv).
- Confirm that `state/` and `logs/` directories exist and are writable.

## Logs Missing or Not Rotating

- Check file permissions on `$SZ_BASE_DIR/logs`.
- The logger rotates files daily and keeps 7 backups.
- If the directory is on a read-only filesystem, logging will fail.

## Resetting State Safely

If the state file becomes corrupted you can reset it:

```bash
BASE="${SZ_BASE_DIR:-/home/pi/sz}"
sudo systemctl stop sz_ui.service
rm -f "$BASE/state/state.json"
cp "$BASE/state/state_backup.json" "$BASE/state/state.json"
sudo systemctl start sz_ui.service
```
