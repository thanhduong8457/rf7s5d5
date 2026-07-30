# TB-S5D5 LED blink on Windows

Minimal bare-metal LED blink firmware for the Renesas TB-S5D5 development kit
(`R7FS5D57C`). It has no dependency on Renesas SSP, an RTOS, or external
libraries.

The default configuration drives the kit's red user LED1 on `P106` (port 1,
pin 6) as active-high. Copper jumper E3 must be closed. Connect J11
(`DEBUG_USB`) for power, flashing, and debugging through the on-board J-Link.

## Windows requirements

- CMake 3.16 or newer
- Ninja
- Arm GNU Embedded Toolchain with GDB 9 or newer
- SEGGER J-Link Software Pack
- VS Code with the recommended CMake Tools, C/C++, and Cortex-Debug extensions

Add CMake, Ninja, the Arm GNU toolchain `bin` directory, and J-Link to
`PATH`. Alternatively, set `GCC_ARM_PATH` to the Arm toolchain `bin` directory.
`flash.ps1` also searches the standard 64-bit and 32-bit SEGGER installation
directories.

## Build

From PowerShell:

```powershell
.\build.ps1
```

Outputs are written to `build\output`:

- `s5d5_blinky.elf` for GDB/J-Link
- `s5d5_blinky.hex` for J-Link
- `s5d5_blinky.bin` for raw programming at `0x00000000`

The port, pin, polarity, and delay remain build-time options. For example:

```powershell
.\build.ps1 -LedPort 4 -LedPin 6 -LedActiveHigh 0
```

## Flash with the on-board J-Link

Flashing erases the kit's existing application:

```powershell
.\flash.ps1
```

To flash an image that is already built:

```powershell
.\flash.ps1 -NoBuild
```

If J-Link is in a non-standard location:

```powershell
.\flash.ps1 -JLinkPath "C:\SEGGER\JLink\JLink.exe"
```

The script connects to `R7FS5D57C` over SWD at 1 MHz, erases code
flash, loads the HEX image, resets, and starts the MCU.

## Debug with J-Link and VS Code

Open this repository in VS Code, connect J11, and use the Run and Debug view:

- **Debug: TB-S5D5 J-Link (flash first)** builds, flashes, starts the SEGGER
  J-Link GDB server, and stops at `Reset_Handler`.
- **Attach: TB-S5D5 J-Link (no flash)** builds and attaches without erasing or
  programming flash.

The launch settings use `JLinkGDBServerCL.exe` from the SEGGER Software Pack and
`arm-none-eabi-gdb.exe`. Update their full paths in `.vscode\settings.json` and
`.vscode\launch.json` if they are installed elsewhere.

OpenOCD 0.12 can parse `openocd\tb-s5d5.cfg`, but the TB-S5D5's legacy onboard
J-Link USB interface uses SEGGER's proprietary Windows driver. OpenOCD's libusb
J-Link adapter cannot open that driver. Replacing it with WinUSB would break the
SEGGER flashing path, so the project uses SEGGER's GDB server for debugging.
