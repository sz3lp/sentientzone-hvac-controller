from machine import Pin
import time

class Relay:
    def __init__(self, pin):
        self.pin = Pin(pin, Pin.OUT)
        self.state = False
        self.off()

    def on(self):
        self.pin.value(1)
        self.state = True

    def off(self):
        self.pin.value(0)
        self.state = False

class HvacRelays:
    def __init__(self, cool_pin, heat_pin, fan_pin):
        self.cool = Relay(cool_pin)
        self.heat = Relay(heat_pin)
        self.fan = Relay(fan_pin)

    def all_off(self):
        self.cool.off()
        self.heat.off()
        self.fan.off()
