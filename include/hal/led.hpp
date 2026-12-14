#pragma once

#include <cstdint>

namespace pico_shell::hal {

/**
 * @brief Hardware abstraction for a controllable LED.
 */
class ILed {
public:
    virtual ~ILed() = default;

    virtual void set(bool on) = 0;
    virtual void toggle() = 0;
    virtual void blink(int times, uint32_t delay_ms) = 0;
};

/**
 * @brief Onboard LED routed through the Pico W CYW43439 wireless chip.
 */
class PicoWLed final : public ILed {
public:
    void set(bool on) override;
    void toggle() override;
    void blink(int times, uint32_t delay_ms) override;

private:
    bool state_ = false;
};

/**
 * @brief Standard GPIO-connected LED or ringlight.
 */
class GpioLed final : public ILed {
public:
    explicit GpioLed(uint8_t pin);

    void set(bool on) override;
    void toggle() override;
    void blink(int times, uint32_t delay_ms) override;

private:
    uint8_t pin_;
    bool state_ = false;
};

} // namespace pico_shell::hal
