#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

/**
 * @file pin_config.h
 * @brief Centralized lookup for all hardware pin connections and blocked pins.
 */

namespace PinConfig {

    // Active Hardware Connections
    enum class ConnectedPins {
        RINGLIGHT = 6,
        
        // Add new connections here, e.g.:
        // STATUS_LED = 15,
        // ACTION_BUTTON = 16
    };

    // Blocked or Reserved Pins (Do Not Use)
    // This helps keep track of pins that are either used internally
    // or reserved for specific communication buses (I2C/SPI) later.
    enum class BlockedPins {
        // The onboard LED on the Pico W is connected to the wireless chip,
        // but we list it here as a reminder of internal routing.
        ONBOARD_LED = 32, // Often mapped this way in SDKs, but requires cyw43 API

        // Example: Reserving pins for a future I2C bus
        // I2C0_SDA = 4,
        // I2C0_SCL = 5,
    };

} // namespace PinConfig

#endif // PIN_CONFIG_H
