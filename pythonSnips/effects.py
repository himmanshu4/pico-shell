from neopixel import NeoPixel
from machine import Pin
light=NeoPixel(Pin(1,Pin.OUT),16)
light.fill((100,0,0))
light.write()
print(1)