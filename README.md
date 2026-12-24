# CHIP-8 Emulator

A CHIP-8 interpreter and emulator written in C11, using SDL2 for graphics, keyboard input and audio.

## About

This project implements a CHIP-8 virtual machine from scratch using the C programming language.

The main goal is to reproduce the behavior of the original CHIP-8 system while exploring low-level programming concepts, computer architecture, memory management, instruction decoding and hardware emulation.

## Features

- CHIP-8 instruction set implementation
- 4 KB memory and 16 general-purpose registers
- Configurable CHIP-8 compatibility quirks
- 64×32 monochrome display
- Configurable background and foreground colors
- Keyboard input handling
- Delay and sound timers
- Square-wave audio generation
- JSON-based configuration
- Instruction disassembler and execution tracing
- ROM loading with error handling
- Configurable CPU frequency and display scaling
- SDL2-based graphics, input and audio

## Technologies

- **C11** – Core implementation
- **SDL2** – Graphics, keyboard input and audio
- **cJSON** – JSON configuration parsing
- **CMake** – Build system
- **GCC** – C compiler
- **Git and GitHub** – Version control

## Project Structure

```text
chip8-emulator/
├── src/
│   ├── main.c
│   ├── chip8.c / chip8.h
│   ├── display.c / display.h
│   ├── input.c / input.h
│   ├── audio.c / audio.h
│   ├── config.c / config.h
│   ├── disassembler.c / disassembler.h
│   └── rom.c / rom.h
├── tests/
├── external/
│   └── cJSON/
├── config.json
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Requirements

- C11-compatible compiler
- CMake 3.20 or newer
- SDL2 development libraries
- cJSON (included in the repository)

The project has been developed and tested on Windows using GCC and MSYS2 UCRT64.

Linux and macOS may also be supported, but have not yet been tested.

## Build

The project uses CMake as its build system.

### Windows (MSYS2 UCRT64)

Configure the project:

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_C_COMPILER="C:/msys64/ucrt64/bin/gcc.exe" `
  -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"
```

Build the executable:

```powershell
cmake --build build
```

### Linux / macOS

Configure the project:

```bash
cmake -S . -B build
```

Build the executable:

```bash
cmake --build build
```

Make sure SDL2 development libraries are installed and discoverable by CMake.

## Usage

Run the emulator by providing a CHIP-8 ROM file.

**Windows:**

```powershell
.\build\chip8.exe path\to\game.ch8
```

**Linux / macOS:**

```bash
./build/chip8 path/to/game.ch8
```

The emulator loads its configuration from `config.json` in the current working directory.

If the configuration file cannot be loaded, the emulator uses its default settings. Missing or invalid individual parameters also retain their default values.

## Configuration

The emulator supports customization through `config.json`.

### Example configuration

```json
{
    "cpu": {
        "cpu_frequency": 600,
        "timer_frequency": 60,
        "max_catchup_cycles": 10
    },
    "display": {
        "display_scale": 10,
        "background_color": "#000000",
        "foreground_color": "#FFFFFF"
    },
    "chip8": {
        "shift_uses_vy": false,
        "load_store_increments_i": false,
        "jump_uses_vx": false,
        "sprite_wrapping": false,
        "fx0a_wait_for_release": true
    },
    "debug": {
        "trace_instructions": false
    }
}
```

### CPU settings

| Parameter | Description | Default |
|---|---|---:|
| `cpu_frequency` | CPU execution frequency in cycles per second | 600 |
| `timer_frequency` | Timer update frequency in Hz | 60 |
| `max_catchup_cycles` | Maximum CPU cycles executed per main loop iteration | 10 |

### Display settings

| Parameter | Description | Default |
|---|---|---|
| `display_scale` | Display scaling factor | `10` |
| `background_color` | Color of inactive pixels, in `#RRGGBB` format | `#000000` |
| `foreground_color` | Color of active pixels, in `#RRGGBB` format | `#FFFFFF` |

### CHIP-8 compatibility quirks

Different CHIP-8 implementations exhibit variations in certain instruction behaviors. These differences are commonly known as quirks.

The emulator allows users to configure the following behaviors:

| Parameter | Description | Default |
|---|---|---|
| `shift_uses_vy` | Use `VY` instead of `VX` as the source register for shift instructions | `false` |
| `load_store_increments_i` | Increment `I` after FX55 and FX65 | `false` |
| `jump_uses_vx` | Use `VX` instead of `V0` for the BNNN jump instruction | `false` |
| `sprite_wrapping` | Allow sprites to wrap around display boundaries instead of being clipped | `false` |
| `fx0a_wait_for_release` | Wait for the pressed key to be released before resuming execution after FX0A | `true` |

### Debug settings

| Parameter | Description | Default |
|---|---|---|
| `trace_instructions` | Enable instruction execution tracing | `false` |

## Keyboard Mapping

The CHIP-8 hexadecimal keypad is mapped to the following keyboard layout:

| CHIP-8 Keypad | Keyboard |
|---|---|
| 1 2 3 C | 1 2 3 4 |
| 4 5 6 D | Q W E R |
| 7 8 9 E | A S D F |
| A 0 B F | Z X C V |

## Testing

The emulator has been tested using the [Timendus CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite).

The following tests have been successfully verified:

- CHIP-8 Logo
- Corax+
- CHIP-8 Quirks
- Keypad

## Project Status

**Preparing for initial release (v1.0).**

The CHIP-8 implementation, configuration system, SDL2 integration and CMake build system are complete. The project is undergoing final documentation and release preparation.

## License

This project is licensed under the [MIT License](LICENSE).

Copyright (c) 2026 GioelePerins