# MacroKeyboard

A custom macro keyboard built with a Raspberry Pi Pico (RP2040), programmed in C using the official Pico SDK. Buttons are wired to GPIO pins and the device communicates with the host computer over USB HID, appearing as a standard keyboard.

## Components

| Component | Model | Details |
|---|---|---|
| Microcontroller | Raspberry Pi Pico H | RP2040, ARM Cortex M0+, 133MHz, pre-soldered headers |
| Buttons | 6x6mm tactile push buttons | THT, 2-pin, x10 |
| Breadboard | IDUINO 830-point | Full-size breadboard |
| Jumper wires | Male-to-male | For connecting buttons to Pico GPIO pins |
| Cable | microUSB to USB-A | For power and programming |

## Button Layout

Buttons 1–6 are bound to keyboard shortcuts. Buttons 7–9 output predefined strings when pressed.

| Button | GPIO Pin | Action |
|---|---|---|
| Button 1 | GP7 | Ctrl+C (Copy) |
| Button 2 | GP5 | Ctrl+V (Paste) |
| Button 3 | GP6 | Ctrl+PrtSc (Screenshot) |
| Button 4 | GP4 | Ctrl+Z (Undo) |
| Button 5 | GP3 | Ctrl+S (Save) |
| Button 6 | GP2 | Super+Q (Open terminal) |
| Button 7 | GP1 | Types "What a save!" |
| Button 8 | GP0 | Types "Amazing!" |
| Button 9 | GP27 | Types "I do not have any idea what to bind it to." |

## Wiring

Each button connects between a GPIO pin and a GND pin on the Pico. Internal pull-up resistors are enabled in firmware so no external resistors are needed.

```
Pico GPIO pin ────── Button leg 1
                     Button leg 2 ────── Pico GND pin
```

![Layout](Layout.png)

## Toolchain Setup

### Arch Linux

```bash
sudo pacman -S cmake arm-none-eabi-gcc arm-none-eabi-newlib base-devel
```

### Ubuntu / Debian

```bash
sudo apt install cmake gcc-arm-none-eabi libnewlib-arm-none-eabi build-essential
```

### Fedora

```bash
sudo dnf install cmake arm-none-eabi-gcc arm-none-eabi-newlib
```

---

Clone the Pico SDK and initialize submodules:

```bash
git clone https://github.com/raspberrypi/pico-sdk
cd pico-sdk
git submodule update --init
```

### Setting PICO_SDK_PATH

Set the environment variable permanently based on your shell. Replace `/path/to/pico-sdk` with the actual path where you cloned it.

**Fish** — add to `~/.config/fish/config.fish`:
```fish
set -x PICO_SDK_PATH /path/to/pico-sdk
```

**Bash** — add to `~/.bashrc`:
```bash
export PICO_SDK_PATH=/path/to/pico-sdk
```

**Zsh** — add to `~/.zshrc`:
```bash
export PICO_SDK_PATH=/path/to/pico-sdk
```

After editing, reload your config:
```bash
# Bash
source ~/.bashrc

# Zsh
source ~/.zshrc

# Fish
source ~/.config/fish/config.fish
```

Verify it worked:
```bash
echo $PICO_SDK_PATH
```

## Building

From the project root:

```bash
mkdir build && cd build
cmake ..
make
```

This produces a `test.uf2` file inside the `build/` directory.

## Flashing

1. Hold **BOOTSEL** on the Pico and plug in the microUSB cable, or tap the **RUN** pin to GND while holding BOOTSEL to reset into bootloader mode
2. Mount the Pico:

```bash
sudo mount /dev/disk/by-label/RPI-RP2 /mnt/pico
```

3. Copy the firmware:

```bash
sudo cp ./build/test.uf2 /mnt/pico/
sync
```

4. Unplug and replug — the Pico will boot into the new firmware

## Project Structure

```
MacroKeyboard/
├── CMakeLists.txt
├── pico_sdk_import.cmake
├── src/
│   ├── main.c
│   ├── usb_descriptors.c
│   └── tusb_config.h
└── README.md
```

## Resources

- [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk)
- [Pico SDK Documentation](https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf)
- [Pico Pinout Diagram](https://datasheets.raspberrypi.com/pico/Pico-R3-A4-Pinout.pdf)
- [TinyUSB HID Keycodes](https://github.com/hathach/tinyusb/blob/master/src/class/hid/hid.h)
