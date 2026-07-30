# TB-S5D5 SSP/ThreadX firmware

CMake firmware project for the Renesas TB-S5D5 development kit
(`R7FS5D57C3A01CFB`) using SSP 2.7.0 and ThreadX.

## Project layout

```text
src/                         Application and Synergy-generated sources
synergy/board/s5d5_tb/       TB-S5D5 board support
synergy/ssp/                 Required SSP 2.7.0 headers, sources, and libraries
synergy_cfg/ssp_cfg/         Generated SSP configuration
script/                      R7FS5D57C linker script
openocd/                     OpenOCD target configuration
.vscode/                     Build, flash, and debug tasks
build.ps1                    CMake build entry point
flash.ps1                    J-Link flash entry point
```

Generated output is kept under `build/` and ignored by Git.

## Requirements

- CMake 3.24 or newer
- Ninja
- VS Code with Cortex-Debug for the supplied debug profiles
- SSP/e² studio GCC Arm Embedded 10.3-2021.10
- SEGGER J-Link Software Pack for onboard flashing/debugging
- xPack OpenOCD 0.12 and an external CMSIS-DAP probe for OpenOCD debugging

The build and debug configuration uses the GCC/GDB bundled with SSP 2.7.0:

```text
C:\Renesas\Synergy\e2studio_v2025-01_ssp_v2.7.0\toolchains\gcc_arm\gcc-arm-none-eabi-10.3-2021.10\bin
```

GDB 10.2 avoids the `GDB major version should be >= 9` error produced by the
older GDB 8 installation. If the toolchain is installed elsewhere, pass its
`bin` directory to `build.ps1 -ArmGccRoot` and update `gdbPath` in
`.vscode/launch.json`.

## Build

```powershell
.\build.ps1
```

The script configures a fresh Ninja build and creates:

- `build\output\s5d5_blinky.elf` for debugging
- `build\output\s5d5_blinky.hex` for flashing
- `build\output\s5d5_blinky.srec` as an alternate sparse flash image

The application, generated Synergy code, S5D5 BSP/drivers, ThreadX, and FMI
libraries are all built or linked by the root `CMakeLists.txt`.

## Flash with the onboard J-Link

```powershell
.\flash.ps1
```

This builds the firmware, connects to `R7FS5D57C` over SWD at 1 MHz, erases
code flash, programs the HEX file, resets, and starts the MCU.

To flash an existing build or another compatible image:

```powershell
.\flash.ps1 -NoBuild
.\flash.ps1 -NoBuild -FirmwarePath .\path\to\firmware.hex
```

## Debug

### Onboard J-Link

In VS Code, select **Debug: TB-S5D5 J-Link (build and flash)**. It builds and
flashes the firmware, starts SEGGER's GDB server, uses GDB 10.2, and runs to
`main`.

### OpenOCD

OpenOCD has no S5D5 internal-flash driver, so program the board first with
`flash.ps1`, connect an external CMSIS-DAP probe to SWD, and select
**Attach: TB-S5D5 OpenOCD (CMSIS-DAP)**.

The OpenOCD target file is `openocd\tb-s5d5.cfg`. It provides Cortex-M4 core
debugging and forces hardware breakpoints for code flash.

The onboard legacy J-Link currently uses SEGGER's proprietary Windows driver.
OpenOCD cannot open it and reports `LIBUSB_ERROR_NOT_SUPPORTED`; changing that
probe to WinUSB would disable SEGGER flashing. For that reason, the supplied
OpenOCD profile intentionally targets an external CMSIS-DAP probe, while the
onboard probe uses SEGGER's GDB server.

## Firmware configuration

- Board: S5D5 TB
- MCU: `R7FS5D57C3A01CFB`
- SSP: 2.7.0
- RTOS: ThreadX
- Application: Blinky thread
- Compiler: GCC Arm Embedded 10.3-2021.10