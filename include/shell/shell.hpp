#pragma once

#include "shell/command_registry.hpp"

#include <cstdint>

namespace pico_shell::shell {

/**
 * @brief Interactive USB/UART serial shell loop.
 */
class Shell {
public:
    explicit Shell(CommandRegistry& registry, uint32_t poll_interval_ms = 100);

    [[noreturn]] void run();

private:
    CommandRegistry& registry_;
    uint32_t poll_interval_ms_;
};

} // namespace pico_shell::shell
