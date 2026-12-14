#include "hal/led.hpp"
#include "hal/rfid.hpp"
#include "shell/command.hpp"
#include "shell/command_registry.hpp"

#include "pico/bootrom.h"
#include "pico/stdlib.h"

#include <charconv>
#include <cstdio>
#include <string_view>

namespace pico_shell::shell {

namespace {

int parse_int_or(std::string_view sv, int fallback) {
    int val = fallback;
    auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), val);
    return (ec == std::errc() && ptr == sv.data() + sv.size()) ? val : fallback;
}

} // namespace

class HelpCommand final : public ICommand {
public:
    explicit HelpCommand(const CommandRegistry& registry) : registry_(registry) {}

    std::string_view name() const override { return "help"; }
    std::string_view description() const override { return "List available commands"; }

    void execute(const std::vector<std::string_view>&) override {
        std::printf("Available commands:\n");
        for (const auto& cmd : registry_.commands()) {
            std::printf("  %-10.*s - %.*s\n",
                        static_cast<int>(cmd->name().size()), cmd->name().data(),
                        static_cast<int>(cmd->description().size()), cmd->description().data());
        }
    }

private:
    const CommandRegistry& registry_;
};

class BlinkCommand final : public ICommand {
public:
    explicit BlinkCommand(hal::ILed& led) : led_(led) {}

    std::string_view name() const override { return "blink"; }
    std::string_view description() const override { return "Blink onboard LED: blink [times] [delay_ms]"; }

    void execute(const std::vector<std::string_view>& args) override {
        int times = args.size() > 1 ? parse_int_or(args[1], 3) : 3;
        int delay_ms = args.size() > 2 ? parse_int_or(args[2], 200) : 200;
        std::printf("Blinking %d times (%d ms)...\n", times, delay_ms);
        led_.blink(times, static_cast<uint32_t>(delay_ms));
    }

private:
    hal::ILed& led_;
};

class LightCommand final : public ICommand {
public:
    explicit LightCommand(hal::ILed& light) : light_(light) {}

    std::string_view name() const override { return "light"; }
    std::string_view description() const override { return "Control ringlight: light <on|off|toggle>"; }

    void execute(const std::vector<std::string_view>& args) override {
        if (args.size() < 2) {
            std::printf("Usage: light <on|off|toggle>\n");
            return;
        }
        if (args[1] == "on") {
            light_.set(true);
            std::printf("Ringlight ON\n");
        } else if (args[1] == "off") {
            light_.set(false);
            std::printf("Ringlight OFF\n");
        } else if (args[1] == "toggle") {
            light_.toggle();
            std::printf("Ringlight toggled\n");
        } else {
            std::printf("Unknown option: '%.*s'\n", static_cast<int>(args[1].size()), args[1].data());
        }
    }

private:
    hal::ILed& light_;
};

class RebootCommand final : public ICommand {
public:
    std::string_view name() const override { return "reboot"; }
    std::string_view description() const override { return "Reboot into USB BOOTSEL mode"; }

    void execute(const std::vector<std::string_view>&) override {
        std::printf("Rebooting to BOOTSEL...\n");
        reset_usb_boot(0, 0);
    }
};

class RfidCommand final : public ICommand {
public:
    explicit RfidCommand(hal::IRfidReader& reader) : reader_(reader) {}

    std::string_view name() const override { return "rfid"; }
    std::string_view description() const override { return "Scan for an RFID tag: rfid [timeout_ms]"; }

    void execute(const std::vector<std::string_view>& args) override {
        int timeout_ms = args.size() > 1 ? parse_int_or(args[1], 3000) : 3000;
        std::printf("Scanning for RFID tag (%d ms)...\n", timeout_ms);

        std::vector<uint8_t> uid;
        absolute_time_t deadline = make_timeout_time_ms(static_cast<uint32_t>(timeout_ms));
        while (!time_reached(deadline)) {
            if (reader_.read_uid(uid)) {
                std::printf("Tag UID:");
                for (uint8_t byte : uid) {
                    std::printf(" %02X", byte);
                }
                std::printf("\n");
                return;
            }
            sleep_ms(50);
        }
        std::printf("No RFID tag detected.\n");
    }

private:
    hal::IRfidReader& reader_;
};

} // namespace pico_shell::shell
