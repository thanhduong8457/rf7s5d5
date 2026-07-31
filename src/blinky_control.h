#ifndef BLINKY_CONTROL_H_
#define BLINKY_CONTROL_H_

#include <stdint.h>

void blinky_set_interval_ms(uint32_t interval_ms);
uint32_t blinky_get_interval_ms(void);

#endif /* BLINKY_CONTROL_H_ */
