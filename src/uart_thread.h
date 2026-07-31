#ifndef UART_THREAD_H_
#define UART_THREAD_H_

#include "bsp_api.h"
#include "tx_api.h"
#include "hal_data.h"

#ifdef __cplusplus
extern "C" {
#endif

void uart_thread_create(void);
void uart_thread_entry(void);
void host_uart_send(uint8_t const * p_data, uint32_t length);

#ifdef __cplusplus
}
#endif

#endif /* UART_THREAD_H_ */