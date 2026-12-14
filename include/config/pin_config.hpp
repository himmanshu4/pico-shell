#pragma once

#include <cstdint>

namespace pico_shell::config {

/**
 * @brief Centralized hardware pin assignments for the Raspberry Pi Pico W.
 */
enum class ConnectedPin : uint8_t {
    Ringlight = 6,
};

/**
 * @brief Pins reserved for internal routing or future bus interfaces.
 */
enum class BlockedPin : uint8_t {
    OnboardLed = 32, // Routed through CYW43439 wireless chip
};

} // namespace pico_shell::config
