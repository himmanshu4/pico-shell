from myDevices import RingLight
from uasyncio import sleep,run
from machine import Pin
async def main2():
    async def f(led:RingLight):
        while True:
            led.fill((0,0,0))
            led.write()
            await sleep(1)
            led.fill((10,10,10))
            led.write()
            await sleep(1)

    rl0=RingLight()
    rl0.start(f)
    while True:
        await sleep(20)
async def main():
    led=Pin('LED',Pin.OUT)
    while True:
        led.toggle()
        await sleep(1)
if __name__=="__main__":
    run(main())