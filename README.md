# R7FS5D5 LED blink

Minimal bare-metal LED blink firmware for the Renesas
`R7FS5D57C3A01CFP`. It has no dependency on the former Phoenix application,
Renesas SSP, an RTOS, or external libraries.

The default configuration drives the Phoenix transmission LED on `P003` as
active-high. The port, pin, polarity, and delay are build-time options.

## Requirements

- CMake
- Ninja
- Arm GNU Embedded Toolchain

Set `GCC_ARM_PATH` to the toolchain's `bin` directory, or let the build script
find `arm-none-eabi-gcc.exe` on `PATH`.

## Build

```powershell
.\build.ps1
```

Example for an active-low LED on `P406`:

```powershell
.\build.ps1 -LedPort 4 -LedPin 6 -LedActiveHigh 0
```

Outputs are written to `build/output`:

- `s5d5_blinky.elf` for a debugger
- `s5d5_blinky.hex` for a flash programmer
- `s5d5_blinky.bin` for raw programming at `0x00000000`

The delay is a busy loop based on the MCU's reset clock. Adjust
`-DelayCycles` if a different blink rate is desired.

## Flash

Erase the existing application, then program `s5d5_blinky.hex` with e² studio,
Renesas Flash Programmer, J-Link, or another compatible probe. The image is
linked at code-flash address `0x00000000`.
