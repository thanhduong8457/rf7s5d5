cmake_minimum_required(VERSION 3.20)

project(tb_s5d5_blink LANGUAGES C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(tb_s5d5_blink.elf
    src/main.c
)

target_compile_features(tb_s5d5_blink.elf PRIVATE c_std_11)
target_compile_options(tb_s5d5_blink.elf PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -ffreestanding
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -Werror
    -Og
    -g3
)

target_link_options(tb_s5d5_blink.elf PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -nostdlib
    -Wl,--gc-sections
    -Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.map
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/s5d5.ld
)

find_program(ARM_OBJCOPY arm-none-eabi-objcopy REQUIRED)
find_program(ARM_SIZE arm-none-eabi-size REQUIRED)

add_custom_command(TARGET tb_s5d5_blink.elf POST_BUILD
    COMMAND ${ARM_OBJCOPY} -O ihex
            $<TARGET_FILE:tb_s5d5_blink.elf>
            ${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.hex
    COMMAND ${ARM_OBJCOPY} -O binary
            $<TARGET_FILE:tb_s5d5_blink.elf>
            ${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.bin
    COMMAND ${ARM_SIZE} $<TARGET_FILE:tb_s5d5_blink.elf>
    COMMENT "Generating HEX and BIN firmware images"
)
