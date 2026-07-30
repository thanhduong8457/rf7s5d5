# ADAS MCU firmware for the Renesas TB-S5D5

This project brings the manager-based ADAS firmware architecture from the
STM32F4 `adas_mcu_dev` project to the Renesas TB-S5D5
(`R7FS5D57C3A01CFB`). The portable application code is C++20; hardware access
uses Renesas Synergy Software Package (SSP) drivers and the tasks run on
ThreadX.

## What is included

- Director/CEO message routing
- UART service interface and command parser
- Motor PWM manager
- Quadrature encoder sampling and RPM calculation
- Fixed-point PID speed controller, feed-forward, soft start, and feedback
  fault handling
- Status LED manager
- Platform-independent HAL interfaces
- Host tests for the parser, PID, and speed-control state machine
- CMake presets, J-Link flashing, and OpenOCD/Cortex-Debug support

The STM32F4 USB composite transport is target-specific and is not enabled on
the S5D5 port. The service interface uses SSP SCI UART instead.

## Hardware mapping

| Function | TB-S5D5 pin | SSP peripheral | Connector |
| --- | --- | --- | --- |
| Status LED, active low | P106 | IOPORT | LED1 |
| Motor PWM | P107 | GPT8 GTIOCA | PMOD A |
| Encoder phase A | P111 | GPT3 GTIOCA | PMOD A |
| Encoder phase B | P112 | GPT3 GTIOCB | PMOD A |
| Service UART TX | P401 | SCI7 TXD | PMOD B |
| Service UART RX | P402 | SCI7 RXD | PMOD B |

The UART is configured for 115200 baud, 8 data bits, no parity, and 1 stop bit.
Motor PWM runs at 20 kHz. The default encoder resolution is 1024 counts per
revolution and can be changed in `src/app/app_config.hpp`.

Connect J11 (`DEBUG_USB`) for power, J-Link programming, and SWD debugging.

## Requirements

- CMake 3.20 or newer
- Ninja
- Arm GNU Toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-g++`, and GDB)
- Renesas SSP containing S5D5 BSP/FMI, `r_gpt`, `r_sci_uart`, and ThreadX
- SEGGER J-Link Software Pack for programming
- OpenOCD 0.11 or newer and VS Code Cortex-Debug for debugging

SSP remains an external dependency because of its Renesas license. Point
`SSP_ROOT` at the `synergy/ssp` directory of a complete TB-S5D5 SSP project:

```bash
export SSP_ROOT=/path/to/tb-s5d5-project/synergy/ssp
```

You may instead put the package in `external/ssp`, which is ignored by Git.
For installations where drivers, ThreadX, or the exact CFB FMI source are in
separate SSP trees, set these optional variables:

```bash
export SSP_DRIVER_ROOT=/path/to/ssp-with-r_gpt-and-r_sci_uart
export SSP_TX_ROOT=/path/to/ssp-with-threadx
export SSP_DEVICE_FMI=/path/to/bsp_fmi_R7FS5D57C3A01CFB.c
```

Do not mix an older S5D5 CMSIS device header with newer SCI driver sources;
use the BSP and peripheral drivers from the same SSP release.

## Build and test

```bash
make test
make debug
```

Equivalent helper and release commands are:

```bash
./build.sh
make release
```

Debug artifacts are written to:

```text
build/adas_mcu_s5d5
build/adas_mcu_s5d5.hex
build/adas_mcu_s5d5.bin
```

The first file is the ELF executable used by GDB.

## Flash

Flashing erases the board's existing application:

```bash
./flash.sh
```

To program an image that is already built:

```bash
./flash.sh --no-build
```

`flash.sh` uses J-Link because stock OpenOCD does not provide an S5D5
internal-flash driver.

## Debug with OpenOCD

In VS Code, open **Run and Debug** and select:

- **Debug: TB-S5D5 OpenOCD (flash first)** to build, program with J-Link,
  start OpenOCD, and stop at `main`.
- **Attach: TB-S5D5 OpenOCD (no flash)** to build and attach without
  programming.

The target configuration is `openocd/tb-s5d5.cfg`. It uses OpenOCD for the
SWD/GDB server and forces hardware breakpoints in internal flash.

The workspace currently points to `/opt/homebrew/bin/openocd`. If OpenOCD is
elsewhere, update `serverpath` in `.vscode/launch.json` and
`cortex-debug.openocdPath` in `.vscode/settings.json`.

## Service commands

Connect a 3.3 V UART adapter to PMOD B and enter:

```text
SERVICE MODE
```

Available commands are:

```text
SET RPM <0..10000>
SET KP <gain>
SET KI <gain>
SET KD <gain>
SET SAMPLE_TIME <5..1000>
GET RPM
GET KP
GET KI
GET KD
GET SAMPLE_TIME
STATUS
STOP
RESET PID
SAVE CONFIG
LOAD CONFIG
exit
```

PID gains accept up to three decimal places. `SAVE CONFIG` keeps an in-memory
snapshot for the current power cycle; it does not write flash.

Application delays use a millisecond API:

```cpp
middleware::delay_ms(100);
```

See `docs/architecture.md` for the component flow and porting boundary.
