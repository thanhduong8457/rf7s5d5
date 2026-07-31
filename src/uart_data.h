#ifndef UART_DATA_H_
#define UART_DATA_H_

#include "r_sci_uart.h"

extern const uart_instance_t g_host_uart;

void host_uart_callback(uart_callback_args_t * p_args);

#endif /* UART_DATA_H_ */