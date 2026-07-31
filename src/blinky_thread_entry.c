/***********************************************************************************************************************
 * File Name    : blinky_thread_entry.c
 * Description  : Blinks the TB-S5D5 user LED and changes its interval with user switch S1.
 **********************************************************************************************************************/

#include "blinky_thread.h"
#include "blinky_control.h"
#include "board_config.h"
#include "uart_thread.h"

#define BUTTON_POLL_MS                  (10UL)
#define BUTTON_DEBOUNCE_MS              (30UL)
#define MILLISECONDS_TO_TICKS(ms)       (((TX_TIMER_TICKS_PER_SECOND * (ms)) + 999UL) / 1000UL)
#define BUTTON_POLL_TICKS               (MILLISECONDS_TO_TICKS(BUTTON_POLL_MS))
#define BUTTON_DEBOUNCE_TICKS           (MILLISECONDS_TO_TICKS(BUTTON_DEBOUNCE_MS))
#define BLINK_INTERVAL_COUNT            (3U)

static const ULONG g_blink_interval_ticks[BLINK_INTERVAL_COUNT] =
{
    MILLISECONDS_TO_TICKS(200UL),
    MILLISECONDS_TO_TICKS(500UL),
    MILLISECONDS_TO_TICKS(1000UL)
};

static volatile uint32_t g_blink_interval_index;

static uint32_t interval_index_from_ms(uint32_t interval_ms)
{
    switch (interval_ms)
    {
        case 200U:
            return 0U;
        case 500U:
            return 1U;
        case 1000U:
            return 2U;
        default:
            return BLINK_INTERVAL_COUNT;
    }
}

void blinky_set_interval_ms(uint32_t interval_ms)
{
    uint32_t const interval_index = interval_index_from_ms(interval_ms);

    if (interval_index < BLINK_INTERVAL_COUNT)
    {
        g_blink_interval_index = interval_index;
    }
}

uint32_t blinky_get_interval_ms(void)
{
    static const uint32_t interval_ms[BLINK_INTERVAL_COUNT] = {200U, 500U, 1000U};

    return interval_ms[g_blink_interval_index];
}

static void leds_write(bsp_leds_t const * const p_leds, ioport_level_t level)
{
    uint32_t led_index;

    for (led_index = 0U; led_index < p_leds->led_count; led_index++)
    {
        (void) g_ioport.p_api->pinWrite(p_leds->p_leds[led_index], level);
    }
}

static void button_report_interval(uint32_t interval_index)
{
    switch (interval_index)
    {
        case 0U:
            host_uart_send((uint8_t const *) "Button: PRESSED, blink interval: 200 ms\r\n",
                           (uint32_t) (sizeof("Button: PRESSED, blink interval: 200 ms\r\n") - 1U));
            break;
        case 1U:
            host_uart_send((uint8_t const *) "Button: PRESSED, blink interval: 500 ms\r\n",
                           (uint32_t) (sizeof("Button: PRESSED, blink interval: 500 ms\r\n") - 1U));
            break;
        default:
            host_uart_send((uint8_t const *) "Button: PRESSED, blink interval: 1000 ms\r\n",
                           (uint32_t) (sizeof("Button: PRESSED, blink interval: 1000 ms\r\n") - 1U));
            break;
    }
}

/*******************************************************************************************************************//**
 * @brief Blinks LED1 and cycles the toggle interval when S1 is pressed.
 *
 * S1 is connected to P105/IRQ0 and is active low. Each debounced press advances
 * the interval using this round-robin sequence: 200 ms, 500 ms, 1000 ms, 200 ms.
 **********************************************************************************************************************/
void blinky_thread_entry(void)
{
    bsp_leds_t leds;
    ioport_level_t led_level = IOPORT_LEVEL_LOW;
    ioport_level_t button_level = IOPORT_LEVEL_HIGH;
    ioport_level_t stable_button_level = IOPORT_LEVEL_HIGH;
    ULONG blink_elapsed_ticks = 0UL;
    ULONG debounce_elapsed_ticks = 0UL;
    uint32_t blink_interval_index = 0U;

    R_BSP_LedsGet(&leds);

    if (0U == leds.led_count)
    {
        while (1)
        {
            tx_thread_sleep(BUTTON_POLL_TICKS);
        }
    }

    leds_write(&leds, led_level);

    if (SSP_SUCCESS == g_ioport.p_api->pinRead(BOARD_USER_BUTTON_PIN, &button_level))
    {
        stable_button_level = button_level;
    }

    while (1)
    {
        tx_thread_sleep(BUTTON_POLL_TICKS);
        blink_elapsed_ticks += BUTTON_POLL_TICKS;

        if (blink_interval_index != g_blink_interval_index)
        {
            blink_interval_index = g_blink_interval_index;
            blink_elapsed_ticks = 0UL;
        }

        if (SSP_SUCCESS == g_ioport.p_api->pinRead(BOARD_USER_BUTTON_PIN, &button_level))
        {
            if (button_level != stable_button_level)
            {
                debounce_elapsed_ticks += BUTTON_POLL_TICKS;

                if (debounce_elapsed_ticks >= BUTTON_DEBOUNCE_TICKS)
                {
                    stable_button_level = button_level;
                    debounce_elapsed_ticks = 0UL;

                    if (BOARD_USER_BUTTON_PRESSED_LEVEL == stable_button_level)
                    {
                        blink_interval_index++;
                        if (blink_interval_index >= BLINK_INTERVAL_COUNT)
                        {
                            blink_interval_index = 0U;
                        }

                        g_blink_interval_index = blink_interval_index;

                        button_report_interval(blink_interval_index);

                        /* Start a complete interval at the newly selected rate. */
                        blink_elapsed_ticks = 0UL;
                    }
                }
            }
            else
            {
                debounce_elapsed_ticks = 0UL;
            }
        }

        if (blink_elapsed_ticks >= g_blink_interval_ticks[blink_interval_index])
        {
            blink_elapsed_ticks = 0UL;
            led_level = (IOPORT_LEVEL_LOW == led_level) ? IOPORT_LEVEL_HIGH : IOPORT_LEVEL_LOW;
            leds_write(&leds, led_level);
        }
    }
}
