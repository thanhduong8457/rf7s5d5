#include "r_ioport.h"

static const ioport_pin_cfg_t g_bsp_pin_cfg_data[] = {
    {.pin = IOPORT_PORT_01_PIN_06,
     .pin_cfg = IOPORT_CFG_PORT_DIRECTION_OUTPUT | IOPORT_CFG_PORT_OUTPUT_HIGH},
    {.pin = IOPORT_PORT_01_PIN_07,
     .pin_cfg = IOPORT_CFG_DRIVE_HIGH | IOPORT_CFG_PERIPHERAL_PIN |
                IOPORT_PERIPHERAL_GPT0},
    {.pin = IOPORT_PORT_01_PIN_11,
     .pin_cfg = IOPORT_CFG_PULLUP_ENABLE | IOPORT_CFG_PERIPHERAL_PIN |
                IOPORT_PERIPHERAL_GPT1},
    {.pin = IOPORT_PORT_01_PIN_12,
     .pin_cfg = IOPORT_CFG_PULLUP_ENABLE | IOPORT_CFG_PERIPHERAL_PIN |
                IOPORT_PERIPHERAL_GPT1},
    {.pin = IOPORT_PORT_01_PIN_08,
     .pin_cfg = IOPORT_CFG_PERIPHERAL_PIN | IOPORT_PERIPHERAL_DEBUG},
    {.pin = IOPORT_PORT_01_PIN_09,
     .pin_cfg = IOPORT_CFG_PERIPHERAL_PIN | IOPORT_PERIPHERAL_DEBUG},
    {.pin = IOPORT_PORT_01_PIN_10,
     .pin_cfg = IOPORT_CFG_PERIPHERAL_PIN | IOPORT_PERIPHERAL_DEBUG},
    {.pin = IOPORT_PORT_03_PIN_00,
     .pin_cfg = IOPORT_CFG_PERIPHERAL_PIN | IOPORT_PERIPHERAL_DEBUG},
    {.pin = IOPORT_PORT_04_PIN_01,
     .pin_cfg = IOPORT_CFG_PERIPHERAL_PIN | IOPORT_PERIPHERAL_SCI1_3_5_7_9},
    {.pin = IOPORT_PORT_04_PIN_02,
     .pin_cfg = IOPORT_CFG_PULLUP_ENABLE | IOPORT_CFG_PERIPHERAL_PIN |
                IOPORT_PERIPHERAL_SCI1_3_5_7_9}};

const ioport_cfg_t g_bsp_pin_cfg = {.number_of_pins =
                                        sizeof(g_bsp_pin_cfg_data) /
                                        sizeof(g_bsp_pin_cfg_data[0]),
                                    .p_pin_cfg_data = g_bsp_pin_cfg_data};
