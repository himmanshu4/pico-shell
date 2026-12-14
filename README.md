# Pico-Shell

An interactive C++17 serial shell and hardware controller for the **Raspberry Pi Pico W**.

I built this to move away from messy, single-file microcontroller scripts and structure embedded firmware like real software—with clean abstractions, testable boundaries, and zero `if/else` spaghetti.

## What's Inside

- **Interactive Shell (`pico>`)**: Connects over USB or UART (`115200` baud) with line editing, backspace support, and a `CommandRegistry` using the **Command Pattern**. Adding a new command is just implementing `ICommand` and registering it in `main.cpp`.
- **Hardware Abstraction (`ILed`)**: Shell commands don't touch Pico SDK calls directly. Both the Pico W's onboard CYW43439 LED (`PicoWLed`) and external GPIO outputs (`GpioLed`) sit behind `ILed` and get injected into commands.
- **Centralized Pin Map**: All active and reserved/blocked pins live in [pin_config.hpp](include/config/pin_config.hpp) so wiring and code stay in sync.
- **Wokwi Ready**: Includes [wokwi.toml](wokwi.toml) and [diagram.json](diagram.json) so you can simulate the Pico W and ringlight without physical hardware.

## Hardware Setup

| Component   | Pin        | Notes                                      |
| ----------- | ---------- | ------------------------------------------ |
| Ringlight   | `GPIO 6`   | External LED / ringlight (`GpioLed`)       |
| Onboard LED | `WL_GPIO0` | Routed via CYW43439 chip (`PicoWLed`)      |

## Commands

| Command  | Usage                        | What it does                         |
| -------- | ---------------------------- | ------------------------------------ |
| `help`   | `help`                       | Lists all registered commands        |
| `blink`  | `blink [times] [delay_ms]`   | Blinks the onboard Pico W LED        |
| `light`  | `light <on\|off\|toggle>`    | Controls the GPIO 6 ringlight        |
| `reboot` | `reboot`                     | Reboots into USB BOOTSEL mode        |

## Building & Running

### Prerequisites
- `cmake` (3.13+)
- `arm-none-eabi-gcc` (ARM embedded toolchain)
- Raspberry Pi Pico SDK (`PICO_SDK_PATH`, or fetched automatically via `PICO_SDK_FETCH_FROM_GIT=ON`)

### Build
```bash
cmake -B build -DPICO_SDK_FETCH_FROM_GIT=ON
cmake --build build -j$(nproc)
```

Flash `build/pico_shell.uf2` to your Pico W in BOOTSEL mode, or open the project in VS Code and start the **Wokwi** simulator.
