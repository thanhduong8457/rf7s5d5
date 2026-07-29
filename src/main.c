#include <stdint.h>

#ifndef BLINK_LED_PORT
#define BLINK_LED_PORT (0U)
#endif

#ifndef BLINK_LED_PIN
#define BLINK_LED_PIN (3U)
#endif

#ifndef BLINK_LED_ACTIVE_HIGH
#define BLINK_LED_ACTIVE_HIGH (1U)
#endif

#ifndef BLINK_DELAY_CYCLES
#define BLINK_DELAY_CYCLES (2000000U)
#endif

#define REG8(address)  (*(volatile uint8_t *)(address))
#define REG32(address) (*(volatile uint32_t *)(address))

#define IOPORT_BASE       (0x40040000UL)
#define IOPORT_STRIDE     (0x20UL)
#define PCNTR3_OFFSET     (0x08UL)
#define PFS_BASE          (0x40040800UL)
#define PFS_PORT_STRIDE   (0x40UL)
#define PFS_PIN_STRIDE    (0x04UL)
#define PMISC_PWPR        (0x40040D03UL)
#define PFS_OUTPUT        (1UL << 2)

#define LED_MASK          (1UL << BLINK_LED_PIN)
#define LED_PCNTR3        (IOPORT_BASE + (BLINK_LED_PORT * IOPORT_STRIDE) + PCNTR3_OFFSET)
#define LED_PFS           (PFS_BASE + (BLINK_LED_PORT * PFS_PORT_STRIDE) + \
                           (BLINK_LED_PIN * PFS_PIN_STRIDE))

static void delay(void)
{
    for (volatile uint32_t remaining = BLINK_DELAY_CYCLES; remaining > 0U; --remaining)
    {
        __asm volatile ("nop");
    }
}

static void gpio_write(uint32_t active)
{
    const uint32_t high = active ? BLINK_LED_ACTIVE_HIGH : !BLINK_LED_ACTIVE_HIGH;
    REG32(LED_PCNTR3) = high ? LED_MASK : (LED_MASK << 16);
}

static void gpio_init(void)
{
    const uint32_t inactive_high = !BLINK_LED_ACTIVE_HIGH;

    REG8(PMISC_PWPR) = 0x00U;
    REG8(PMISC_PWPR) = 0x40U;
    REG32(LED_PFS) = PFS_OUTPUT | inactive_high;
    REG8(PMISC_PWPR) = 0x00U;
    REG8(PMISC_PWPR) = 0x80U;
}

int main(void)
{
    gpio_init();

    while (1)
    {
        gpio_write(1U);
        delay();
        gpio_write(0U);
        delay();
    }
}
