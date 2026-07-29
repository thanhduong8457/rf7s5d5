ENTRY(Reset_Handler)

MEMORY
{
    FLASH      (rx)  : ORIGIN = 0x00000000, LENGTH = 1M
    RAM        (rwx) : ORIGIN = 0x1FFE0000, LENGTH = 384K
    DATA_FLASH (rx)  : ORIGIN = 0x40100000, LENGTH = 32K
    ID_CODES   (rx)  : ORIGIN = 0x0100A150, LENGTH = 16
}

SECTIONS
{
    .text :
    {
        __ROM_Start = .;

        KEEP(*(.vectors))
        KEEP(*(SORT_BY_NAME(.vector.*)))
        __Vectors_End = .;

        . = __ROM_Start + 0x400;
        KEEP(*(.rom_registers*))
        . = __ROM_Start + 0x500;

        __Vector_Info_Start = .;
        KEEP(*(SORT_BY_NAME(.vector_info.*)))
        __Vector_Info_End = .;

        __Lock_Lookup_Start = .;
        KEEP(*(SORT_BY_NAME(.hw_lock_lookup.*)))
        __Lock_Lookup_End = .;

        *(.text*)
        *(.rodata*)
        KEEP(*(.version))
        KEEP(*(.init))
        KEEP(*(.fini))
        KEEP(*(.eh_frame*))
    } > FLASH = 0xFF

    __Vectors_Size = __Vectors_End - __Vectors;
    __Vector_Info_Size = __Vector_Info_End - __Vector_Info_Start;
    __Lock_Lookup_Size = __Lock_Lookup_End - __Lock_Lookup_Start;

    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > FLASH
    __exidx_end = .;

    .data :
    {
        __data_start__ = .;
        . = ALIGN(4);
        LONG(0)

        __Code_In_RAM_Start = .;
        KEEP(*(.code_in_ram*))
        __Code_In_RAM_End = .;

        *(.data*)

        . = ALIGN(4);
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array))
        PROVIDE_HIDDEN(__preinit_array_end = .);

        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE_HIDDEN(__init_array_end = .);

        . = ALIGN(4);
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array))
        PROVIDE_HIDDEN(__fini_array_end = .);

        __Lock_Start = .;
        KEEP(*(SORT_BY_NAME(.hw_lock*)))
        __Lock_End = .;

        . = ALIGN(4);
        __data_end__ = .;
    } > RAM AT> FLASH

    __etext = LOADADDR(.data);
    __Lock_Size = __Lock_End - __Lock_Start;

    .noinit (NOLOAD) :
    {
        . = ALIGN(4);
        __noinit_start = .;
        KEEP(*(.noinit*))
        __noinit_end = .;
    } > RAM

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM

    .heap (NOLOAD) :
    {
        . = ALIGN(8);
        __HeapBase = .;
        __end__ = .;
        end = .;
        KEEP(*(.heap*))
        __HeapLimit = .;
    } > RAM

    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        __StackLimit = .;
        KEEP(*(.stack))
        __StackTop = .;
        KEEP(*(.stack*))
        __StackTopAll = .;
    } > RAM

    PROVIDE(__stack = __StackTopAll);
    __RAM_segment_used_end__ = ALIGN(__StackTopAll, 4);

    .data_flash :
    {
        __Data_Flash_Start = .;
        KEEP(*(.data_flash*))
        __Data_Flash_End = .;
    } > DATA_FLASH

    .id_code_1 :
    {
        KEEP(*(.id_code_1*))
    } > ID_CODES

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
    }
}
