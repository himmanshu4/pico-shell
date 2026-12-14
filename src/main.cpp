#include "config/pin_config.hpp"
#include "hal/led.hpp"
#include "hal/rfid.hpp"
#include "shell/command_registry.hpp"
#include "shell/commands.hpp"
#include "shell/shell.hpp"

#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include <cstdio>
#include <memory>

int main() {
    stdio_init_all();

    if (cyw43_arch_init()) {
        std::printf("CYW43439 init failed\n");
        return -1;
    }

    sleep_ms(1500);
    std::printf("\n=== Pico-Shell Ready (type 'help') ===\n");

    pico_shell::hal::PicoWLed onboard_led;
    pico_shell::hal::GpioLed ringlight(static_cast<uint8_t>(pico_shell::config::ConnectedPin::Ringlight));
    pico_shell::hal::Mfrc522Reader rfid_reader;

    pico_shell::shell::CommandRegistry registry;
    registry.register_command(std::make_unique<pico_shell::shell::HelpCommand>(registry));
    registry.register_command(std::make_unique<pico_shell::shell::BlinkCommand>(onboard_led));
    registry.register_command(std::make_unique<pico_shell::shell::LightCommand>(ringlight));
    registry.register_command(std::make_unique<pico_shell::shell::RfidCommand>(rfid_reader));
    registry.register_command(std::make_unique<pico_shell::shell::RebootCommand>());

    pico_shell::shell::Shell shell(registry);
    shell.run();
}
