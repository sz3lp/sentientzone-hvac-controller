from machine import Pin
import dht
import time

class DHTSensor:
    def __init__(self, pin):
        self.pin = Pin(pin)
        self.sensor = dht.DHT22(self.pin)

    def read(self):
        for _ in range(3):
            try:
                self.sensor.measure()
                temp = self.sensor.temperature()
                hum = self.sensor.humidity()
                return temp, hum
            except OSError:
                time.sleep_ms(200)
        raise OSError('DHT read failed')

class PirSensor:
    def __init__(self, pin):
        self.pin = Pin(pin, Pin.IN)
        self.last_motion = 0

    def motion_detected(self):
        if self.pin.value():
            self.last_motion = time.time()
            return True
        return False

    def active(self, timeout):
        return (time.time() - self.last_motion) < timeout
