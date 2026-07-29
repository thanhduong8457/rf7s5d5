#include <stdint.h>

extern uint32_t __stack_top__;
extern uint32_t __data_load__;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;

int main(void);
void Reset_Handler(void);
void Default_Handler(void);

void NMI_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));

typedef void (*handler_t)(void);

__attribute__((used, section(".vectors")))
const handler_t vector_table[16] =
{
    (handler_t)&__stack_top__,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    Default_Handler,
    Default_Handler,
    Default_Handler,
    0,
    0,
    0,
    0,
    Default_Handler,
    Default_Handler,
    0,
    Default_Handler,
    Default_Handler,
};

__attribute__((used, section(".rom_registers")))
const uint32_t rom_registers[15] =
{
    0xFFFFEFF9U,
    0xFFFFFDFFU,
    0xFFFFFFFCU,
    0xFFFFFFFFU,
    0xFFFFFFFCU,
    0xFFFFFFFFU,
    0x00FFFFFCU,
    0x00FFFFFFU,
    0x200FFFFCU,
    0x200FFFFFU,
    0x407FFFFCU,
    0x407FFFFFU,
    0x400DFFFCU,
    0x400DFFFFU,
    0xFFFFFFFFU,
};

void Reset_Handler(void)
{
    uint32_t *source = &__data_load__;

    for (uint32_t *destination = &__data_start__;
         destination < &__data_end__;
         ++destination, ++source)
    {
        *destination = *source;
    }

    for (uint32_t *destination = &__bss_start__;
         destination < &__bss_end__;
         ++destination)
    {
        *destination = 0U;
    }

    (void)main();

    while (1)
    {
    }
}

void Default_Handler(void)
{
    while (1)
    {
    }
}
