# C++ Auth Light

This directory is designated for the C++ implementation of the authenticated light controller on the Raspberry Pi Pico W.

## Connections Lookup

Use the table below as a quick lookup for how the hardware is physically wired to the Pico W. 

| Component      | GPIO Pin | Status    | Notes                                      |
| -------------- | -------- | --------- | ------------------------------------------ |
| Ringlight      | 6        | IN-USE    | Main illumination output.                  |
| Internal LED   | WL_GPIO0 | BLOCKED   | On Pico W, onboard LED is via the CYW43439.|
| *Available*    | *        | AVAILABLE | Document new connections here as you build.|

## Code Configuration

Hardware mappings are also mirrored in code via the `pin_config.h` file to ensure the software stays in sync with your physical wiring.
