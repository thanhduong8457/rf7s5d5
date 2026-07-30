cmake_minimum_required(VERSION 3.20)

project(adas_mcu_s5d5 LANGUAGES C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SSP_ROOT "" CACHE PATH "Path to the Renesas Synergy SSP root")
if(NOT SSP_ROOT)
    if(DEFINED ENV{SSP_ROOT})
        set(SSP_ROOT "$ENV{SSP_ROOT}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/ssp/inc/ssp_version.h")
        set(SSP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/ssp")
    endif()
endif()

set(SSP_DRIVER_ROOT "" CACHE PATH
    "Optional SSP tree containing r_gpt and r_sci_uart")
if(NOT SSP_DRIVER_ROOT)
    if(DEFINED ENV{SSP_DRIVER_ROOT})
        set(SSP_DRIVER_ROOT "$ENV{SSP_DRIVER_ROOT}")
    else()
        set(SSP_DRIVER_ROOT "${SSP_ROOT}")
    endif()
endif()

set(SSP_TX_ROOT "" CACHE PATH
    "Optional SSP tree containing the ThreadX headers and Cortex-M4 GCC library")
if(NOT SSP_TX_ROOT)
    if(DEFINED ENV{SSP_TX_ROOT})
        set(SSP_TX_ROOT "$ENV{SSP_TX_ROOT}")
    else()
        set(SSP_TX_ROOT "${SSP_ROOT}")
    endif()
endif()

set(SSP_DEVICE_FMI "" CACHE FILEPATH
    "SSP FMI source for the exact TB-S5D5 device")
if(NOT SSP_DEVICE_FMI)
    if(DEFINED ENV{SSP_DEVICE_FMI})
        set(SSP_DEVICE_FMI "$ENV{SSP_DEVICE_FMI}")
    else()
        set(SSP_DEVICE_FMI
            "${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_fmi_R7FS5D57C3A01CFB.c")
    endif()
endif()

foreach(required_file
        "${SSP_ROOT}/inc/ssp_version.h"
        "${SSP_TX_ROOT}/inc/framework/el/tx_api.h"
        "${SSP_TX_ROOT}/src/framework/el/tx/cm4_gcc/libtx.a"
        "${SSP_DRIVER_ROOT}/src/driver/r_gpt/r_gpt.c"
        "${SSP_DRIVER_ROOT}/src/driver/r_sci_uart/r_sci_uart.c"
        "${SSP_DEVICE_FMI}")
    if(NOT EXISTS "${required_file}")
        message(FATAL_ERROR "Required SSP component was not found: ${required_file}")
    endif()
endforeach()

set(SSP_BSP_SOURCES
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
    ${SSP_ROOT}/src/driver/r_cgc/r_cgc.c
    ${SSP_ROOT}/src/driver/r_elc/r_elc.c
    ${SSP_ROOT}/src/driver/r_fmi/r_fmi.c
    ${SSP_ROOT}/src/driver/r_ioport/r_ioport.c)

set(SSP_PERIPHERAL_SOURCES
    ${SSP_DRIVER_ROOT}/src/driver/r_gpt/r_gpt.c
    ${SSP_DRIVER_ROOT}/src/driver/r_sci_uart/r_sci_uart.c)

file(GLOB_RECURSE APPLICATION_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/app/*.cpp)

set(EXECUTABLE adas_mcu_s5d5)
add_executable(${EXECUTABLE}
    src/main.cpp
    platform/s5d5/board.cpp
    platform/s5d5/drivers.cpp
    src/synergy_gen/common_data.c
    src/synergy_gen/hal_data.c
    src/synergy_gen/pin_data.c
    board/bsp_init.c
    board/bsp_leds.c
    ${APPLICATION_SOURCES}
    ${SSP_BSP_SOURCES}
    ${SSP_PERIPHERAL_SOURCES})

target_compile_features(${EXECUTABLE} PRIVATE c_std_11 cxx_std_20)
target_compile_definitions(${EXECUTABLE} PRIVATE _RENESAS_SYNERGY_)
target_compile_options(${EXECUTABLE} PRIVATE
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
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
    $<$<COMPILE_LANGUAGE:CXX>:-Wno-volatile>
    $<$<COMPILE_LANGUAGE:CXX>:-Wno-register>
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-Os>
    $<$<CONFIG:Release>:-g0>)

target_include_directories(${EXECUTABLE} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/board
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/platform
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/synergy_gen
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg/driver
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg/framework/el
    ${SSP_ROOT}/inc
    ${SSP_ROOT}/inc/bsp
    ${SSP_ROOT}/inc/bsp/cmsis/Include
    ${SSP_ROOT}/inc/driver/api
    ${SSP_ROOT}/inc/driver/instances
    ${SSP_ROOT}/inc/framework/el
    ${SSP_ROOT}/inc/framework/el/cm4_gcc
    ${SSP_TX_ROOT}/inc/framework/el
    ${SSP_TX_ROOT}/inc/framework/el/cm4_gcc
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
    ${SSP_DRIVER_ROOT}/inc
    ${SSP_DRIVER_ROOT}/inc/driver/api
    ${SSP_DRIVER_ROOT}/inc/driver/instances
    ${SSP_DRIVER_ROOT}/src/driver/r_gpt
    ${SSP_DRIVER_ROOT}/src/driver/r_gpt/hw
    ${SSP_DRIVER_ROOT}/src/driver/r_gpt/hw/common
    ${SSP_DRIVER_ROOT}/src/driver/r_sci_uart
    ${SSP_DRIVER_ROOT}/src/driver/r_sci_uart/hw
    ${SSP_DRIVER_ROOT}/src/driver/r_sci_uart/hw/common)

target_link_libraries(${EXECUTABLE} PRIVATE
    ${SSP_TX_ROOT}/src/framework/el/tx/cm4_gcc/libtx.a)

target_link_options(${EXECUTABLE} PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,--no-warn-rwx-segments
    -Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}.map
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/s5d5.ld)

find_program(ARM_OBJCOPY arm-none-eabi-objcopy REQUIRED)
find_program(ARM_SIZE arm-none-eabi-size REQUIRED)

add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
    COMMAND ${ARM_OBJCOPY} -O ihex
            $<TARGET_FILE:${EXECUTABLE}>
            ${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}.hex
    COMMAND ${ARM_OBJCOPY} -O binary -R .id_code_1
            $<TARGET_FILE:${EXECUTABLE}>
            ${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}.bin
    COMMAND ${ARM_SIZE} $<TARGET_FILE:${EXECUTABLE}>
    COMMENT "Generating HEX and BIN firmware images")
