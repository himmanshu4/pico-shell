from neopixel import NeoPixel
from machine import Pin
import env
from uasyncio import create_task


class RingLight (NeoPixel):
    def __init__(self, pin_no=env.ring_pin, led_count=env.ring_n) -> None:
        super().__init__(Pin(pin_no, Pin.OUT), led_count, 3, 1)
    
    # @param animation
    def start(self, animation):
        for task in env.ring_tasks:
            task.cancel()
        # TODO :Stop other running tasks
        task = create_task(animation(self))
        env.ring_tasks.append(task)
    