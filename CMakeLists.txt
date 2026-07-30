cmake_minimum_required(VERSION 3.16)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

if(NOT ARM_GCC_ROOT)
    message(FATAL_ERROR "Set ARM_GCC_ROOT to the Arm GNU toolchain bin directory.")
endif()

file(TO_CMAKE_PATH "${ARM_GCC_ROOT}" ARM_GCC_ROOT)
set(CMAKE_C_COMPILER "${ARM_GCC_ROOT}/arm-none-eabi-gcc.exe")
set(CMAKE_OBJCOPY "${ARM_GCC_ROOT}/arm-none-eabi-objcopy.exe")
set(CMAKE_SIZE "${ARM_GCC_ROOT}/arm-none-eabi-size.exe")

project(s5d5_blinky C)

set(BLINK_LED_PORT "1" CACHE STRING "LED port number (0-8)")
set(BLINK_LED_PIN "6" CACHE STRING "LED pin number (0-15)")
set(BLINK_LED_ACTIVE_HIGH "1" CACHE STRING "1 for active-high, 0 for active-low")
set(BLINK_DELAY_CYCLES "2000000" CACHE STRING "Busy-loop cycles per LED state")

add_executable(s5d5_blinky
    src/main.c
    src/startup.c
)

target_compile_definitions(s5d5_blinky PRIVATE
    BLINK_LED_PORT=${BLINK_LED_PORT}
    BLINK_LED_PIN=${BLINK_LED_PIN}
    BLINK_LED_ACTIVE_HIGH=${BLINK_LED_ACTIVE_HIGH}
    BLINK_DELAY_CYCLES=${BLINK_DELAY_CYCLES}
)

target_compile_options(s5d5_blinky PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -ffreestanding
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -Og
    -g3
)

target_link_options(s5d5_blinky PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -nostdlib
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/s5d5.ld
    -Wl,--gc-sections
    -Wl,--build-id=none
    -Wl,-Map,$<TARGET_FILE_DIR:s5d5_blinky>/s5d5_blinky.map
)

set_target_properties(s5d5_blinky PROPERTIES
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output"
)

add_custom_command(TARGET s5d5_blinky POST_BUILD
    COMMAND "${CMAKE_OBJCOPY}" -O ihex
            "$<TARGET_FILE:s5d5_blinky>"
            "$<TARGET_FILE_DIR:s5d5_blinky>/s5d5_blinky.hex"
    COMMAND "${CMAKE_OBJCOPY}" -O binary
            "$<TARGET_FILE:s5d5_blinky>"
            "$<TARGET_FILE_DIR:s5d5_blinky>/s5d5_blinky.bin"
    COMMAND "${CMAKE_SIZE}" "$<TARGET_FILE:s5d5_blinky>"
    COMMENT "Generating flashable HEX and BIN images"
)
