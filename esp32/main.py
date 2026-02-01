import time
from machine import WDT

from config import Config, ConfigError
from sensor import DHTSensor, PirSensor
from relay import HvacRelays
from state import load_state, save_state
from logic import LogicEngine, OFF
from cloud import CloudSync
from ifi import IFIReporter


def load_configuration():
    try:
        return Config()
    except ConfigError:
        return None


def setup(config):
    pins = config['pins']
    sensors = {
        'dht': DHTSensor(pins['dht']),
        'pir': PirSensor(pins['pir'])
    }
    relays = HvacRelays(pins["cool_relay"], pins["heat_relay"],
                      pins["fan_relay"])
    state = load_state()
    logic = LogicEngine(config, relays, state)
    cloud = CloudSync(config)
    ifi = IFIReporter(config)
    return sensors, relays, state, logic, cloud, ifi


def main():
    config = load_configuration()
    if not config:
        return
    sensors, relays, state, logic, cloud, ifi = setup(config)
    ifi.post_event('boot')
    loop_int = config.get('loop_interval', 10)
    motion_to = config.get('motion_timeout', 300)
    wdt = WDT(timeout=(loop_int + 5) * 1000)

    while True:
        try:
            temp, hum = sensors['dht'].read()
        except Exception:
            temp, hum = None, None
        sensors['pir'].motion_detected()
        motion_active = sensors['pir'].active(motion_to)

        mode = logic.decide(temp or 0, motion_active)
        logic.apply(mode)
        save_state(state)

        payload = {
            'device_id': config['device_id'],
            'temp': temp,
            'humidity': hum,
            'motion': motion_active,
            'mode': state['last_mode'],
            'timestamp': time.time()
        }
        cloud.post(payload)
        cloud.flush()

        if config.get('allow_remote_config'):
            new_cfg = cloud.fetch_config()
            if new_cfg:
                config.update_remote(new_cfg)

        wdt.feed()
        time.sleep(loop_int)


if __name__ == '__main__':
    main()
