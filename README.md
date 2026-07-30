# TB-S5D5 SSP/ThreadX firmware

Portable CMake firmware project for the Renesas TB-S5D5 development kit
(`R7FS5D57C3A01CFB`) using SSP 2.7.0 and ThreadX.

## Project layout

```text
src/                         Application and Synergy-generated sources
synergy/board/s5d5_tb/       TB-S5D5 board support
synergy/ssp/                 Required SSP headers, sources, and libraries
synergy_cfg/ssp_cfg/         Generated SSP configuration
script/                      R7FS5D57C linker script
cmake/                       Portable Arm GNU toolchain discovery
openocd/                     OpenOCD target configuration
.vscode/                     Debug/Release build, flash, and debug tasks
CMakePresets.json             Reproducible Debug and Release presets
build.ps1 / build.sh          Windows and Bash build wrappers
flash.ps1                     J-Link flashing wrapper
```

Generated output is written below `build/` and ignored by Git.

## Requirements

- CMake 3.24 or newer
- Ninja
- Arm GNU Toolchain with GCC 10.3 or newer and GDB 9 or newer
- VS Code with CMake Tools and Cortex-Debug for the supplied tasks
- SEGGER J-Link Software Pack for onboard flashing/debugging
- OpenOCD 0.12 and an external CMSIS-DAP probe for OpenOCD debugging

The CMake toolchain searches `ARM_GCC_ROOT`, standard Renesas Windows installs,
and PATH. It accepts tool names with or without `.exe`, so CMake builds work on
Windows, Linux, and macOS. Configure fails early when GCC or GDB is too old.

## Tool environment

Set `ARM_GCC_ROOT` to the Arm toolchain `bin` directory. `ARM_GDB_PATH` is only
required by VS Code, or when GDB is installed outside that directory.

VS Code debugger profiles also use `OPENOCD_PATH` and
`JLINK_GDB_SERVER_PATH`. Set these variables before launching VS Code so the
editor inherits them.

PowerShell example:

```powershell
$env:ARM_GCC_ROOT = "C:\path\to\arm-gnu-toolchain\bin"
$env:ARM_GDB_PATH = "$env:ARM_GCC_ROOT\arm-none-eabi-gdb.exe"
$env:OPENOCD_PATH = "C:\path\to\openocd.exe"
$env:JLINK_GDB_SERVER_PATH = "C:\path\to\JLinkGDBServerCL.exe"
$env:JLINK_EXE = "C:\path\to\JLink.exe"
code .
```

Bash example:

```bash
export ARM_GCC_ROOT=/opt/arm-gnu-toolchain/bin
export ARM_GDB_PATH="$ARM_GCC_ROOT/arm-none-eabi-gdb"
export OPENOCD_PATH=/opt/openocd/bin/openocd
export JLINK_GDB_SERVER_PATH=/opt/SEGGER/JLink/JLinkGDBServerCLExe
code .
```

## Debug and Release builds

The two build trees are independent:

| Configuration | Compiler flags | Output directory |
|---|---|---|
| Debug | `-Og -g3` | `build/debug/output` |
| Release | `-O2 -g` | `build/release/output` |

PowerShell:

```powershell
.\build.ps1 -Configuration Debug
.\build.ps1 -Configuration Release
```

Bash:

```bash
bash ./build.sh Debug
bash ./build.sh Release
```

CMake directly:

```text
cmake --preset debug --fresh
cmake --build --preset debug
cmake --preset release --fresh
cmake --build --preset release
```

Each configuration generates `s5d5_blinky.elf`, `s5d5_blinky.hex`, and
`s5d5_blinky.srec`.

VS Code provides these build tasks:

- **Build TB-S5D5 Debug** — default build task
- **Build TB-S5D5 Release**

## Flash

Release is the default flashing configuration:

```powershell
.\flash.ps1
.\flash.ps1 -Configuration Debug
.\flash.ps1 -Configuration Release
```

To program an existing build without rebuilding:

```powershell
.\flash.ps1 -NoBuild -Configuration Debug
.\flash.ps1 -NoBuild -Configuration Release
.\flash.ps1 -NoBuild -FirmwarePath .\path\to\firmware.hex
```

VS Code provides matching **Flash TB-S5D5 Debug** and
**Flash TB-S5D5 Release** tasks.

## Debug without building

These configurations never invoke a build task:

- **Debug: OpenOCD Debug image (no build)** attaches with an external
  CMSIS-DAP probe. Build and flash the Debug image beforehand.
- **Debug: J-Link Debug image (no build or flash)** uses the existing Debug
  ELF and firmware already programmed on the board.

For the complete automatic workflow, select
**Debug: J-Link (build Debug and flash)**.

OpenOCD has no S5D5 internal-flash driver. Program the board first with J-Link,
then use OpenOCD only for core debugging. The onboard legacy J-Link uses
SEGGER's Windows USB driver and cannot be opened by OpenOCD; use an external
CMSIS-DAP probe for the OpenOCD profile.

## Firmware configuration

- Board: S5D5 TB
- MCU: `R7FS5D57C3A01CFB`
- SSP: 2.7.0
- RTOS: ThreadX
- Application: Blinky thread
- Minimum compiler/debugger: GCC 10.3, GDB 9