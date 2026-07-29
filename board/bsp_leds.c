#include "bsp_api.h"

static const ioport_port_pin_t g_board_leds[] =
{
    IOPORT_PORT_01_PIN_06
};

const bsp_leds_t g_bsp_leds =
{
    .led_count = sizeof(g_board_leds) / sizeof(g_board_leds[0]),
    .p_leds = g_board_leds
};
