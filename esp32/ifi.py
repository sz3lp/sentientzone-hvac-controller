import ujson as json
import urequests as requests

class IFIReporter:
    def __init__(self, config):
        self.url = config['ifi_url']
        self.device_id = config['device_id']

    def post_event(self, event):
        data = json.dumps({'device_id': self.device_id, 'event': event})
        try:
            resp = requests.post(self.url, data=data)
            resp.close()
        except Exception:
            pass
