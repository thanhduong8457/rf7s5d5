cmake_minimum_required(VERSION 3.20)

project(tb_s5d5_blink LANGUAGES C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SSP_ROOT "" CACHE PATH "Path to the Renesas Synergy SSP root")
if(NOT SSP_ROOT)
    if(DEFINED ENV{SSP_ROOT})
        set(SSP_ROOT "$ENV{SSP_ROOT}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/ssp/inc/ssp_version.h")
        set(SSP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/ssp")
    endif()
endif()

if(SSP_ROOT)
    set(SSP_ROOT "${SSP_ROOT}" CACHE PATH
        "Path to the Renesas Synergy SSP root" FORCE)
endif()

if(NOT EXISTS "${SSP_ROOT}/inc/ssp_version.h")
    message(FATAL_ERROR
        "SSP_ROOT must point to a Renesas Synergy SSP package. "
        "Expected SSP_ROOT/inc/ssp_version.h.")
endif()

set(SSP_DEVICE_FMI
    "${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_fmi_R7FS5D57C3A01CFB.c")
if(NOT EXISTS "${SSP_DEVICE_FMI}")
    message(FATAL_ERROR
        "The SSP package does not contain support for R7FS5D57C3A01CFB: "
        "${SSP_DEVICE_FMI}")
endif()

set(SSP_SOURCES
    ${SSP_ROOT}/src/bsp/cmsis/Device/RENESAS/S5D5/Source/startup_S5D5.c
    ${SSP_ROOT}/src/bsp/cmsis/Device/RENESAS/S5D5/Source/system_S5D5.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_common.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_common_leds.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_delay.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_irq.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_locking.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_register_protection.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_cache.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_clocks.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_feature.c
    ${SSP_DEVICE_FMI}
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_group_irq.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_hw_locks.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_module_stop.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_rom_registers.c
    ${SSP_ROOT}/src/driver/r_cgc/hw/hw_cgc.c
    ${SSP_ROOT}/src/driver/r_cgc/r_cgc.c
    ${SSP_ROOT}/src/driver/r_elc/r_elc.c
    ${SSP_ROOT}/src/driver/r_fmi/r_fmi.c
    ${SSP_ROOT}/src/driver/r_ioport/r_ioport.c
)

add_executable(tb_s5d5_blink.elf
    src/hal_entry.c
    src/synergy_gen/common_data.c
    src/synergy_gen/hal_data.c
    src/synergy_gen/main.c
    src/synergy_gen/pin_data.c
    board/bsp_init.c
    board/bsp_leds.c
    ${SSP_SOURCES}
)

target_compile_features(tb_s5d5_blink.elf PRIVATE c_std_11)
target_compile_definitions(tb_s5d5_blink.elf PRIVATE
    _RENESAS_SYNERGY_
)
target_compile_options(tb_s5d5_blink.elf PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -ffunction-sections
    -fdata-sections
    -fcommon
    -fsigned-char
    -Wall
    -Wextra
    -Wno-unused-parameter
    -Wno-cast-function-type
    -Og
    -g3
)

target_include_directories(tb_s5d5_blink.elf PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/board
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/synergy_gen
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg/driver
    ${SSP_ROOT}/inc
    ${SSP_ROOT}/inc/bsp
    ${SSP_ROOT}/inc/bsp/cmsis/Include
    ${SSP_ROOT}/inc/driver/api
    ${SSP_ROOT}/inc/driver/instances
    ${SSP_ROOT}/src/bsp/cmsis/Device/RENESAS/S5D5/Include
    ${SSP_ROOT}/src/bsp/mcu/all
    ${SSP_ROOT}/src/bsp/mcu/s5d5
    ${SSP_ROOT}/src/driver/r_cgc
    ${SSP_ROOT}/src/driver/r_cgc/hw
    ${SSP_ROOT}/src/driver/r_elc
    ${SSP_ROOT}/src/driver/r_elc/hw
    ${SSP_ROOT}/src/driver/r_elc/hw/common
    ${SSP_ROOT}/src/driver/r_fmi
    ${SSP_ROOT}/src/driver/r_fmi/hw
    ${SSP_ROOT}/src/driver/r_fmi/hw/common
    ${SSP_ROOT}/src/driver/r_ioport
    ${SSP_ROOT}/src/driver/r_ioport/hw
)

target_link_options(tb_s5d5_blink.elf PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,--no-warn-rwx-segments
    -Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.map
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/s5d5.ld
)

find_program(ARM_OBJCOPY arm-none-eabi-objcopy REQUIRED)
find_program(ARM_SIZE arm-none-eabi-size REQUIRED)

add_custom_command(TARGET tb_s5d5_blink.elf POST_BUILD
    COMMAND ${ARM_OBJCOPY} -O ihex
            $<TARGET_FILE:tb_s5d5_blink.elf>
            ${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.hex
    COMMAND ${ARM_OBJCOPY} -O binary -R .id_code_1
            $<TARGET_FILE:tb_s5d5_blink.elf>
            ${CMAKE_CURRENT_BINARY_DIR}/tb_s5d5_blink.bin
    COMMAND ${ARM_SIZE} $<TARGET_FILE:tb_s5d5_blink.elf>
    COMMENT "Generating HEX and BIN firmware images"
)
