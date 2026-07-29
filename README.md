# TB-S5D5 LED Blink

Standalone LED blink firmware for the Renesas TB-S5D5 target board
(`R7FS5D57C3A01CFB`). It does not depend on the Renesas SSP or the Phoenix
firmware repository.

## Hardware

The red user LED1 is connected as follows:

| Board component | MCU port | Physical MCU pin | Header |
| --- | --- | --- | --- |
| Red user LED1 | P106 (port 1, pin 6) | U1 pin 102 | J3 pin 38 |

Copper jumper E3 must be closed so P106 remains connected to LED1. Connect the
board to the Mac using J11 (`DEBUG_USB`) for power and J-Link programming.

## Requirements

- CMake 3.20 or newer
- Ninja
- Arm GNU Toolchain (`arm-none-eabi-gcc`)
- SEGGER J-Link Software Pack for flashing
- OpenOCD 0.12 or newer and the VS Code Cortex-Debug extension for debugging

## Build

```bash
./build.sh
```

The firmware is generated at:

```text
build/tb_s5d5_blink.hex
build/tb_s5d5_blink.bin
```

## Flash

Flashing erases the kit's existing firmware:

```bash
./flash.sh
```

To flash an image that is already built:

```bash
./flash.sh --no-build
```

After programming and reset, LED1 changes state every second. The reusable
`delay_ms(milliseconds)` function uses a one-millisecond SysTick period, so
calls such as `delay_ms(100U)` wait for 100 milliseconds. The LED loop calls
`delay_ms(1000U)` to preserve its one-second interval. Wall-clock accuracy is
limited by the reset-default 8 MHz internal oscillator tolerance.

## Debug with OpenOCD

Connect the board using J11 (`DEBUG_USB`), then open the Run and Debug view in
VS Code.

- Select **Debug: TB-S5D5 OpenOCD (flash first)** to build, flash with J-Link,
  start OpenOCD, and stop at `Reset_Handler`.
- Select **Attach: TB-S5D5 OpenOCD (no flash)** to build and attach to firmware
  that is already running without programming it again.

The launch configuration follows the same Cortex-Debug/OpenOCD workflow used by
the STM32 project. The S5D5-specific target configuration is in
`openocd/tb-s5d5.cfg`.

Stock OpenOCD does not provide an internal-flash driver for the S5D5. Flashing
therefore remains in `flash.sh`, while OpenOCD provides the GDB debug server.
The configuration forces hardware breakpoints so breakpoints in code flash do
not require OpenOCD to rewrite flash.

The workspace uses `/opt/homebrew/bin/openocd`, the Homebrew location on Apple
Silicon. Update `serverpath` in `.vscode/launch.json` and
`cortex-debug.openocdPath` in `.vscode/settings.json` if OpenOCD is installed
elsewhere.
