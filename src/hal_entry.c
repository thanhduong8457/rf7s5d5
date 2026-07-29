#include "hal_data.h"

#define BLINK_INTERVAL_MS (500U)

static void delay_ms(uint32_t milliseconds)
{
    R_BSP_SoftwareDelay(milliseconds, BSP_DELAY_UNITS_MILLISECONDS);
}

static ioport_port_pin_t user_led_get(void)
{
    bsp_leds_t leds = {0};
    R_BSP_LedsGet(&leds);

    if (leds.led_count <= BSP_LED_LED1)
    {
        BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);
    }

    return leds.p_leds[BSP_LED_LED1];
}

static void user_led_write(
    ioport_port_pin_t user_led,
    ioport_level_t level)
{
    const ssp_err_t error = g_ioport.p_api->pinWrite(user_led, level);
    if (SSP_SUCCESS != error)
    {
        BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);
    }
}

void hal_entry(void)
{
    const ioport_port_pin_t user_led = user_led_get();

    while (1)
    {
        user_led_write(user_led, IOPORT_LEVEL_LOW);
        delay_ms(BLINK_INTERVAL_MS);

        user_led_write(user_led, IOPORT_LEVEL_HIGH);
        delay_ms(BLINK_INTERVAL_MS);
    }
}
