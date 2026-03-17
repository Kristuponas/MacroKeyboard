# MacroKeyboard

A custom macro keyboard built with a Raspberry Pi Pico (RP2040), programmed in C using the official Pico SDK. Buttons are wired to GPIO pins and the device communicates with the host computer over USB HID, appearing as a standard keyboard.

## Components

| Component | Details |
|---|---|
| Microcontroller | Raspberry Pi Pico H (RP2040, ARM Cortex M0+, 133MHz) |
| Buttons | 6x6mm tactile push buttons (THT, 2-pin) |
| Breadboard | 830-point breadboard |
| Cable | microUSB to USB-A |


## Toolchain Setup (Arch Linux)

Install the required packages:

```bash
sudo pacman -S cmake arm-none-eabi-gcc arm-none-eabi-newlib base-devel
```
