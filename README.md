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
setup.bat                     Windows tool discovery/environment setup
flash.ps1                     J-Link flashing wrapper
```

Generated output is written below `build/` and ignored by Git.

## User LED and switch

LED1 blinks with a 200 ms state-toggle interval after startup. Each debounced
press of user switch S1 changes the interval in this round-robin sequence:

```text
200 ms -> 500 ms -> 1000 ms -> 200 ms
```

Holding S1 does not repeat the change; release it before the next press. On the
TB-S5D5, LED1 is connected to P106 and S1 is connected to P105/IRQ0 and is
active low. Ensure board jumpers E3 (LED1) and E4 (S1) are connected.
## Host UART

A dedicated `UART Thread` opens the SSP SCI UART driver on SCI0 at 115200 baud,
8 data bits, no parity, and 1 stop bit. It receives bytes from the host and
echoes each received byte back to the host. Connect a 3.3 V USB-to-UART adapter
to header J2: P411/TXD0, P410/RXD0, and GND. Cross TX/RX between the adapter and
the board. Hardware flow control is disabled.

The UART thread uses the SSP callback for receive interrupts, a bounded receive
ring buffer, and ThreadX semaphores to serialize transmit completion.

Each debounced S1 press also reports the button state and selected interval,
for example: `Button: PRESSED, blink interval: 500 ms`.

### UART service mode

Send `$S` to enter service mode. While in service mode, send a complete line
containing `200`, `500`, or `1000` to change the blink interval. The equivalent
explicit forms `I=200`, `I=500`, and `I=1000` are also accepted. The firmware
returns an `OK` or `ERR` response. Send `$s` to leave service mode.
Every service command response ends with `>` to indicate that the board is
ready for the next command.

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

## Windows quick setup

`setup.bat` discovers and validates CMake, Ninja, a compatible SSP Arm
GCC/GDB, xPack OpenOCD, its scripts directory, and SEGGER J-Link. It rejects
Arm GCC older than 10.3 so the legacy compiler on `PATH` cannot be selected.

For the current Command Prompt session:

```bat
call setup.bat
powershell -File build.ps1 -Configuration Debug
code .
```

Starting VS Code with `code .` from that prompt passes all debugger variables
to Cortex-Debug. The selected tool directories are also prepended to that
session's `PATH`.

To save the tool variables for future terminals and VS Code processes:

```bat
setup.bat --persist
```

After persistent setup, close and reopen terminals and VS Code. The persistent
mode saves `ARM_GCC_ROOT`, `ARM_GDB_PATH`, `OPENOCD_PATH`,
`OPENOCD_SCRIPTS`, `JLINK_EXE`, and `JLINK_GDB_SERVER_PATH`. It does not modify
the permanent user `PATH`.

Running a batch file from PowerShell cannot update the parent PowerShell
environment. Use `cmd.exe` with `call setup.bat`, or use `--persist` and start a
new process.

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
