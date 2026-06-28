# Pico W Tinkering Project

Welcome to my Raspberry Pi Pico W tinkering repository. This project serves as a sandbox for experimenting with the Pico W microcontroller, with plans to potentially expand and add support for new chips in the future.

## Pinout Reference
![Pico W Pinout](https://www.raspberrypi.com/documentation/microcontrollers/images/pico-pinout.svg)

## Directory Structure

*   **`pythonSnips/`**: Contains various MicroPython scripts and snippets for the Pico W.
    *   `effects.py`: Scripts for visual/LED effects.
    *   `myDevices.py`: Device configuration and definitions.
    *   `utils.py` & `env.py`: Utility functions and environment configurations.
    *   `tests.py`: Testing scripts.
    *   `tools/`: Additional tooling.
*   **`cppAuthLight/`**: A planned directory for a C++ based project (e.g., authenticated light controller). Currently a work in progress.
*   **`.micropico`**: Configuration for the MicroPico VS Code extension.

## Getting Started

To get started with the MicroPython snippets, you can use an IDE like Thonny or VS Code with the MicroPico extension to upload the scripts in `pythonSnips/` directly to your Raspberry Pi Pico W.

## Future Plans

*   Develop the `cppAuthLight` C++ project.
*   Experiment with other microcontrollers and chips.
