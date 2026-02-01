import time

COOL_ON = 'COOL_ON'
HEAT_ON = 'HEAT_ON'
FAN_ONLY = 'FAN_ONLY'
OFF = 'OFF'

LOCKOUT_SECONDS = 180
FAN_PRE_TIME = 2
FAN_POST_TIME = 10
HYSTERESIS = 1

class LogicEngine:
    def __init__(self, config, relays, state):
        self.cfg = config
        self.relays = relays
        self.state = state

    def compressor_locked(self):
        if self.state.get('compressor_off_ts', 0) == 0:
            return False
        return time.time() - self.state['compressor_off_ts'] < LOCKOUT_SECONDS

    def decide(self, temp, motion_active, override=None):
        cool_th = self.cfg['thresholds']['cool']
        heat_th = self.cfg['thresholds']['heat']
        last_mode = self.state.get('last_mode', OFF)

        if override:
            return override

        if motion_active:
            if temp >= cool_th + HYSTERESIS and not self.compressor_locked():
                return COOL_ON
            if temp <= heat_th - HYSTERESIS:
                return HEAT_ON
        return OFF

    def apply(self, mode):
        if mode == COOL_ON:
            self.relays.heat.off()
            if not self.relays.cool.state:
                self.relays.fan.on()
                time.sleep(FAN_PRE_TIME)
            self.relays.cool.on()
        elif mode == HEAT_ON:
            self.relays.cool.off()
            if not self.relays.heat.state:
                self.relays.fan.on()
                time.sleep(FAN_PRE_TIME)
            self.relays.heat.on()
        elif mode == FAN_ONLY:
            self.relays.cool.off()
            self.relays.heat.off()
            self.relays.fan.on()
        else:
            if self.relays.cool.state:
                self.relays.cool.off()
                self.state['compressor_off_ts'] = time.time()
                time.sleep(FAN_POST_TIME)
            if self.relays.heat.state:
                self.relays.heat.off()
                time.sleep(FAN_POST_TIME)
            self.relays.fan.off()
        self.state['last_mode'] = mode
