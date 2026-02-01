import ujson as json
import urequests as requests

BUFFER_FILE = 'unsent.json'

class CloudSync:
    def __init__(self, config):
        self.cfg = config
        self.buffer = self._load_buffer()

    def _load_buffer(self):
        try:
            with open(BUFFER_FILE) as f:
                return json.load(f)
        except Exception:
            return []

    def _save_buffer(self):
        with open(BUFFER_FILE, 'w') as f:
            json.dump(self.buffer, f)

    def post(self, data):
        payload = json.dumps(data)
        try:
            resp = requests.post(self.cfg['cloud_url'], data=payload)
            resp.close()
        except Exception:
            self.buffer.append(data)
            self._save_buffer()
            return False
        return True

    def flush(self):
        for entry in list(self.buffer):
            try:
                resp = requests.post(self.cfg['cloud_url'],
                                    data=json.dumps(entry))
                resp.close()
                self.buffer.remove(entry)
            except Exception:
                break
        self._save_buffer()

    def fetch_config(self):
        try:
            resp = requests.get(self.cfg['pull_config_url'])
            data = resp.json()
            resp.close()
            return data
        except Exception:
            return None
