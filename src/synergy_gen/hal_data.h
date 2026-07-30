#ifndef HAL_DATA_H_
#define HAL_DATA_H_

#include <stdint.h>

#include "bsp_api.h"
#include "common_data.h"
#include "r_gpt.h"
#include "r_sci_uart.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const uart_instance_t g_uart_console;
extern const timer_instance_t g_motor_pwm;
extern const timer_instance_t g_motor_encoder;

void g_hal_init(void);

#ifdef __cplusplus
}
#endif

#endif
