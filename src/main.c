/*
 * Standalone LED blink firmware for the Renesas TB-S5D5 target board.
 *
 * LED1 is connected to S5D5 port P106 (port 1, pin 6; U1 pin 102).
 * The program starts at address 0 and does not require the Renesas SSP.
 */
#include <stdint.h>

#define REG8(address)  (*(volatile uint8_t *)(address))
#define REG32(address) (*(volatile uint32_t *)(address))

#define PMISC_PWPR_ADDRESS       (0x40040D03UL)
#define P106PFS_ADDRESS          (0x40040858UL)

#define SCB_VTOR_ADDRESS         (0xE000ED08UL)
#define SYSTICK_CTRL_ADDRESS     (0xE000E010UL)
#define SYSTICK_LOAD_ADDRESS     (0xE000E014UL)
#define SYSTICK_VALUE_ADDRESS    (0xE000E018UL)

#define PFS_PORT_DIRECTION_OUTPUT (1UL << 2)
#define PFS_PORT_OUTPUT_HIGH      (1UL << 0)
#define PFS_OUTPUT_LOW            PFS_PORT_DIRECTION_OUTPUT
#define PFS_OUTPUT_HIGH           (PFS_PORT_DIRECTION_OUTPUT | PFS_PORT_OUTPUT_HIGH)

#define SYSTICK_ENABLE            (1UL << 0)
#define SYSTICK_PROCESSOR_CLOCK   (1UL << 2)
#define SYSTICK_COUNTFLAG         (1UL << 16)

#define RESET_MOCO_FREQUENCY_HZ          (8000000UL)
#define MILLISECONDS_PER_SECOND           (1000UL)
#define SYSTICK_TICKS_PER_MILLISECOND     \
    (RESET_MOCO_FREQUENCY_HZ / MILLISECONDS_PER_SECOND)
#define SYSTICK_ONE_MILLISECOND_RELOAD    \
    (SYSTICK_TICKS_PER_MILLISECOND - 1UL)

_Static_assert(
    (RESET_MOCO_FREQUENCY_HZ % MILLISECONDS_PER_SECOND) == 0UL,
    "The processor clock must produce an integer number of SysTick ticks per ms");
_Static_assert(
    SYSTICK_ONE_MILLISECOND_RELOAD <= 0x00FFFFFFUL,
    "The one-millisecond SysTick reload value exceeds 24 bits");

typedef void (*exception_handler_t)(void);

extern uint32_t __StackTop;
extern uint32_t __data_load__;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;

void Reset_Handler(void);
void Default_Handler(void);
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

__attribute__((section(".isr_vector"), used))
const exception_handler_t g_vector_table[16] =
{
    (exception_handler_t)&__StackTop,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    (exception_handler_t)0,
    (exception_handler_t)0,
    (exception_handler_t)0,
    (exception_handler_t)0,
    SVC_Handler,
    DebugMon_Handler,
    (exception_handler_t)0,
    PendSV_Handler,
    SysTick_Handler
};

static inline void data_sync_barrier(void)
{
    __asm volatile ("dsb 0xF" ::: "memory");
}

static inline void instruction_sync_barrier(void)
{
    __asm volatile ("isb 0xF" ::: "memory");
}

static inline void no_operation(void)
{
    __asm volatile ("nop");
}

static void runtime_init(void)
{
    uint32_t *source = &__data_load__;
    uint32_t *destination = &__data_start__;

    while (destination < &__data_end__)
    {
        *destination = *source;
        destination++;
        source++;
    }

    destination = &__bss_start__;
    while (destination < &__bss_end__)
    {
        *destination = 0U;
        destination++;
    }

    REG32(SCB_VTOR_ADDRESS) = 0U;
    data_sync_barrier();
    instruction_sync_barrier();
}

static void systick_init(void)
{
    /*
     * The S5D5 reset-default system clock is the 8 MHz MOCO. SysTick uses the
     * processor clock and is polled, so its interrupt remains disabled.
     */
    REG32(SYSTICK_LOAD_ADDRESS) = SYSTICK_ONE_MILLISECOND_RELOAD;
    REG32(SYSTICK_VALUE_ADDRESS) = 0U;
    REG32(SYSTICK_CTRL_ADDRESS) = SYSTICK_PROCESSOR_CLOCK | SYSTICK_ENABLE;
}

static void delay_ms(uint32_t milliseconds)
{
    if (milliseconds == 0U)
    {
        return;
    }

    /*
     * Start a complete one-millisecond period. Reading CTRL clears COUNTFLAG,
     * and SysTick automatically reloads for every following millisecond.
     */
    REG32(SYSTICK_VALUE_ADDRESS) = 0U;

    for (uint32_t elapsed_ms = 0U;
         elapsed_ms < milliseconds;
         elapsed_ms++)
    {
        while ((REG32(SYSTICK_CTRL_ADDRESS) & SYSTICK_COUNTFLAG) == 0U)
        {
            no_operation();
        }
    }
}

static void user_led_init(void)
{
    /* Unlock writes to the port function select registers. */
    REG8(PMISC_PWPR_ADDRESS) = 0U;
    REG8(PMISC_PWPR_ADDRESS) = 0x40U;
    REG32(P106PFS_ADDRESS) = PFS_OUTPUT_LOW;
}

void Reset_Handler(void)
{
    runtime_init();
    user_led_init();
    systick_init();

    while (1)
    {
        REG32(P106PFS_ADDRESS) = PFS_OUTPUT_LOW;
        delay_ms(100U);

        REG32(P106PFS_ADDRESS) = PFS_OUTPUT_HIGH;
        delay_ms(100U);
    }
}

void Default_Handler(void)
{
    while (1)
    {
        no_operation();
    }
}
