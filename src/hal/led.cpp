#include "hal/led.hpp"

#include "hardware/gpio.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

namespace pico_shell::hal {

void PicoWLed::set(bool on) {
    state_ = on;
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on ? 1 : 0);
}

void PicoWLed::toggle() {
    set(!state_);
}

void PicoWLed::blink(int times, uint32_t delay_ms) {
    for (int i = 0; i < times; ++i) {
        set(true);
        sleep_ms(delay_ms);
        set(false);
        sleep_ms(delay_ms);
    }
}

GpioLed::GpioLed(uint8_t pin) : pin_(pin) {
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_OUT);
    set(false);
}

void GpioLed::set(bool on) {
    state_ = on;
    gpio_put(pin_, on ? 1 : 0);
}

void GpioLed::toggle() {
    set(!state_);
}

void GpioLed::blink(int times, uint32_t delay_ms) {
    for (int i = 0; i < times; ++i) {
        set(true);
        sleep_ms(delay_ms);
        set(false);
        sleep_ms(delay_ms);
    }
}

} // namespace pico_shell::hal
