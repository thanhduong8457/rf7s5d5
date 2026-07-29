# TB-S5D5 LED Blink

LED blink firmware for the Renesas TB-S5D5 target board
(`R7FS5D57C3A01CFB`) using the Renesas Synergy Software Package (SSP).

The application uses the SSP I/O-port API instead of direct register addresses
and wraps `R_BSP_SoftwareDelay()` in a readable `delay_ms()` helper. SSP also
provides the startup code, clock initialization, pin initialization, and device
definitions.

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
- Renesas Synergy SSP with support for `R7FS5D57C3A01CFB`
- SEGGER J-Link Software Pack for flashing
- OpenOCD 0.12 or newer and the VS Code Cortex-Debug extension for debugging

The project has been validated with SSP 1.5.3. SSP is an external dependency
and is not copied into this repository because it is distributed under the
Renesas SSP license.

Set `SSP_ROOT` to the `synergy/ssp` directory from an SSP-generated TB-S5D5
project:

```bash
export SSP_ROOT=/path/to/tb-s5d5-project/synergy/ssp
```

Alternatively, place the package at `external/ssp`; that directory is ignored
by Git.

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

After programming and reset, LED1 changes state every 100 milliseconds. Change
`BLINK_INTERVAL_MS` in `src/hal_entry.c` to adjust the interval.

The application code is intentionally small:

```c
user_led_write(user_led, IOPORT_LEVEL_LOW);
delay_ms(BLINK_INTERVAL_MS);
user_led_write(user_led, IOPORT_LEVEL_HIGH);
delay_ms(BLINK_INTERVAL_MS);
```

The SSP configuration uses the TB-S5D5 12 MHz crystal and configures the
processor clock for 120 MHz. Pin P106 is generated as an output in
`src/synergy_gen/pin_data.c`.

## Debug with OpenOCD

Connect the board using J11 (`DEBUG_USB`), then open the Run and Debug view in
VS Code.

- Select **Debug: TB-S5D5 OpenOCD (flash first)** to build, flash with J-Link,
  start OpenOCD, and stop at `hal_entry`.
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
