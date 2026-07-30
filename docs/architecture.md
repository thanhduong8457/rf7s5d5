# Firmware architecture

The application follows the same dependency direction as the STM32F4
`adas_mcu_dev` firmware:

```text
SCI7 UART -> InterfaceManager -> CEO/Director -> PID Manager -> Motor Manager
                                   ^                |
                                   |                v
                              Encoder Manager <- GPT3/GPT8
                                   |
                                   v
                               UI Manager -> LED1
```

## Portable layer

`src/app` contains the command parser, configuration model, queues and
messages, managers, PID controller, and speed-control state machine. It
depends only on interfaces in `include/hal` and on the small ThreadX wrapper
in `include/middleware`.

Each active component owns a ThreadX task:

| Task | Responsibility |
| --- | --- |
| Director | Route messages and assemble system status |
| Interface | Receive, parse, and respond to service UART commands |
| PID | Control speed, soft-start, and feedback health |
| Motor | Apply enable and duty-cycle commands |
| Encoder | Sample the quadrature count and calculate RPM |
| UI | Display normal, service, success, and failure LED patterns |

The task stacks, priorities, queue lengths, PID defaults, encoder resolution,
and timing limits are centralized in `src/app/app_config.hpp`.

## S5D5 platform layer

`platform/s5d5` implements the portable HAL using SSP:

- `SynergyUart` wraps `r_sci_uart` and sends received bytes to the interface
  queue from the SSP callback.
- `SynergyPwmOutput` wraps GPT8 PWM and exposes duty in permille.
- `SynergyQuadratureEncoder` opens GPT3 with SSP and configures GPT
  phase-counting mode 1 for four-edge quadrature counting.
- `SynergyDigitalOutput` wraps the SSP IOPORT API for the active-low LED.

`src/synergy_gen` holds the SSP instance and pin configuration. This is the
hardware-specific boundary; the application managers contain no Renesas
register or SSP instance names.

## Startup

The SSP reset handler initializes memory, clocks, and generated pins before
calling `main`. `main` enters ThreadX. ThreadX then calls
`tx_application_define`, which initializes the board composition and creates
the six application tasks.

## Control behavior

The motor stays disabled until a nonzero RPM target and valid encoder
feedback are both present. It then passes through soft start before entering
closed-loop PID control. Stale feedback moves the controller to
`FEEDBACK_FAULT`, sets PWM to zero, and requires feedback recovery before
soft-start begins again.
