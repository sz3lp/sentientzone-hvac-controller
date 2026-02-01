import json
from pathlib import Path

CONFIG_FILE = 'config.json'

class ConfigError(Exception):
    pass

class Config(dict):
    """Simple config loader and updater."""

    def __init__(self):
        super().__init__()
        self.load()

    def load(self):
        try:
            with open(CONFIG_FILE) as f:
                data = json.load(f)
        except Exception as e:
            raise ConfigError('could not load config') from e
        self.clear()
        self.update(data)

    def save(self):
        with open(CONFIG_FILE, 'w') as f:
            json.dump(self, f)

    def update_remote(self, new_cfg):
        if not self.get('allow_remote_config'):
            return
        protected = set(self.get('protected_keys', []))
        for k, v in new_cfg.items():
            if k in protected:
                continue
            self[k] = v
        self.save()
