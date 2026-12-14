#include "shell/shell.hpp"

#include "pico/stdlib.h"

#include <array>
#include <cstdio>
#include <string_view>

namespace pico_shell::shell {

Shell::Shell(CommandRegistry& registry, uint32_t poll_interval_ms)
    : registry_(registry), poll_interval_ms_(poll_interval_ms) {}

void Shell::run() {
    std::array<char, 128> buffer{};

    while (true) {
        std::printf("pico> ");
        std::fflush(stdout);

        size_t idx = 0;
        while (true) {
            int c = getchar_timeout_us(poll_interval_ms_ * 1000);
            if (c == PICO_ERROR_TIMEOUT) {
                continue;
            }

            if (c == '\r' || c == '\n') {
                std::printf("\n");
                registry_.dispatch(std::string_view(buffer.data(), idx));
                break;
            }

            if (c == '\b' || c == 127) {
                if (idx > 0) {
                    --idx;
                    std::printf("\b \b");
                    std::fflush(stdout);
                }
                continue;
            }

            if (idx + 1 < buffer.size()) {
                buffer[idx++] = static_cast<char>(c);
                std::putchar(c);
                std::fflush(stdout);
            }
        }
    }
}

} // namespace pico_shell::shell
