cmake_minimum_required(VERSION 3.24)

project(s5d5_blinky C)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
if(NOT CMAKE_BUILD_TYPE MATCHES "^(Debug|Release)$")
    message(FATAL_ERROR "CMAKE_BUILD_TYPE must be Debug or Release.")
endif()

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(APP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(SSP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/synergy/ssp")
set(SSP_CFG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/synergy_cfg/ssp_cfg")

set(APP_SOURCES
    ${APP_ROOT}/blinky_thread_entry.c
    ${APP_ROOT}/uart_data.c
    ${APP_ROOT}/uart_thread.c
    ${APP_ROOT}/hal_entry.c
    ${APP_ROOT}/synergy_gen/blinky_thread.c
    ${APP_ROOT}/synergy_gen/common_data.c
    ${APP_ROOT}/synergy_gen/hal_data.c
    ${APP_ROOT}/synergy_gen/main.c
    ${APP_ROOT}/synergy_gen/pin_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy/board/s5d5_tb/bsp_init.c
    ${CMAKE_CURRENT_SOURCE_DIR}/synergy/board/s5d5_tb/bsp_leds.c
    ${SSP_ROOT}/src/bsp/cmsis/Device/RENESAS/S5D5/Source/startup_S5D5.c
    ${SSP_ROOT}/src/bsp/cmsis/Device/RENESAS/S5D5/Source/system_S5D5.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_common_leds.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_common.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_delay.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_irq.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_locking.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_register_protection.c
    ${SSP_ROOT}/src/bsp/mcu/all/bsp_sbrk.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_cache.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_clocks.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_feature.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_group_irq.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_hw_locks.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_module_stop.c
    ${SSP_ROOT}/src/bsp/mcu/s5d5/bsp_rom_registers.c
    ${SSP_ROOT}/src/driver/r_cgc/r_cgc.c
    ${SSP_ROOT}/src/driver/r_elc/r_elc.c
    ${SSP_ROOT}/src/driver/r_ioport/r_ioport.c
    ${SSP_ROOT}/src/driver/r_sci_uart/r_sci_uart.c
)

add_executable(${PROJECT_NAME} ${APP_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${APP_ROOT}
    ${APP_ROOT}/synergy_gen
    ${SSP_CFG_ROOT}/bsp
    ${SSP_CFG_ROOT}/driver
    ${SSP_CFG_ROOT}/framework/el
    ${SSP_ROOT}/inc
    ${SSP_ROOT}/inc/bsp
    ${SSP_ROOT}/inc/bsp/cmsis/Include
    ${SSP_ROOT}/inc/driver/api
    ${SSP_ROOT}/inc/driver/instances
    ${SSP_ROOT}/src/driver/r_sci_uart
    ${SSP_ROOT}/src/driver/r_sci_uart/hw
    ${SSP_ROOT}/inc/framework/el
    ${SSP_ROOT}/src/framework/el/tx
)

target_compile_definitions(${PROJECT_NAME} PRIVATE _RENESAS_SYNERGY_)
target_compile_options(${PROJECT_NAME} PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfloat-abi=hard
    -mfpu=fpv4-sp-d16
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-g>
    -fmessage-length=0
    -fsigned-char
    -ffunction-sections
    -fdata-sections
    -fno-strict-aliasing
    -Wunused
    -Wuninitialized
    -Wall
    -Wextra
    -Wmissing-declarations
    -Wconversion
    -Wpointer-arith
    -Wshadow
    -Wlogical-op
    -Waggregate-return
    -Wfloat-equal
)

target_link_options(${PROJECT_NAME} PRIVATE
    -mcpu=cortex-m4
    -mthumb
    -mfloat-abi=hard
    -mfpu=fpv4-sp-d16
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-g>
    -T${CMAKE_CURRENT_SOURCE_DIR}/script/r7fs5d57c3a01cfb.ld
    -Wl,--gc-sections
    --specs=nano.specs
    --specs=rdimon.specs
    -Wl,-Map,$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.map
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    -Wl,--start-group
    ${SSP_ROOT}/src/framework/el/tx/cm4_gcc/libtx.a
    ${SSP_ROOT}/src/bsp/mcu/s5d5/libfmi_R7FS5D57C3A01CFB_gcc.a
    ${SSP_ROOT}/src/driver/r_fmi/libs/libfmi_cm4_s5d5_gcc.a
    -Wl,--end-group
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND "${CMAKE_OBJCOPY}" -O ihex
            "$<TARGET_FILE:${PROJECT_NAME}>"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.hex"
    COMMAND "${CMAKE_OBJCOPY}" -O srec
            "$<TARGET_FILE:${PROJECT_NAME}>"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.srec"
    COMMAND "${CMAKE_SIZE}" "$<TARGET_FILE:${PROJECT_NAME}>"
    COMMENT "Generating flash images"
)