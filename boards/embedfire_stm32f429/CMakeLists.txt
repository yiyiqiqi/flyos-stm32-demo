# ============================================================================
# FlyOS STM32 Template - EmbedFire STM32F429 Board CMake
# ============================================================================

# ----------------------------------------------------------------------------
# Board metadata
# ----------------------------------------------------------------------------

set(MCU_FAMILY STM32F4)
set(MCU_SERIES STM32F429xx)
set(MCU_MODEL STM32F429IGT6)
set(FIRMWARE_BASENAME STM32_Template)
set(FIRMWARE_TARGET ${FIRMWARE_BASENAME}.elf)

# ----------------------------------------------------------------------------
# MCU flags
# ----------------------------------------------------------------------------

if(DEFINED FLYOS_PLATFORM_ABI_FLAGS AND FLYOS_PLATFORM_ABI_FLAGS)
    set(MCU_FLAGS ${FLYOS_PLATFORM_ABI_FLAGS})
else()
    set(MCU_FLAGS
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard
    )
endif()

# ----------------------------------------------------------------------------
# Global compile and link options
# ----------------------------------------------------------------------------

add_compile_definitions(
    ${MCU_SERIES}
    USE_HAL_DRIVER
    USE_FLYOS
    ARM_MATH_CM4
    $<$<CONFIG:Debug>:DEBUG>
)

add_compile_options(
    ${MCU_FLAGS}
    -fdata-sections
    -ffunction-sections
    -fno-common
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-Os>
    -Wall
    -Wextra
)

add_link_options(
    ${MCU_FLAGS}
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/STM32F429IGTx_FLASH.ld
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${FIRMWARE_BASENAME}.map
    -Wl,--cref
    -specs=nano.specs
    -u
    _printf_float
    -lc
    -lm
)

# ----------------------------------------------------------------------------
# Board library
# ----------------------------------------------------------------------------

set(BOARD_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/board.c
    ${CMAKE_CURRENT_SOURCE_DIR}/startup/startup_stm32f429igtx.s
    ${CMAKE_CURRENT_SOURCE_DIR}/config/system_stm32f4xx.c
    ${CMAKE_CURRENT_SOURCE_DIR}/config/stm32f4xx_it.c
    ${CMAKE_CURRENT_SOURCE_DIR}/peripherals/gpio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/peripherals/usart.c
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp/bsp_led.c
)

set(BOARD_INCLUDES
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/config
    ${CMAKE_CURRENT_SOURCE_DIR}/peripherals
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp
)

add_library(board STATIC ${BOARD_SOURCES})
target_include_directories(board PUBLIC ${BOARD_INCLUDES})

target_include_directories(stm32f4_hal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/config)
target_compile_definitions(stm32f4_hal PUBLIC ${MCU_SERIES})

if(TARGET flyos_platform_abi)
    target_link_libraries(stm32f4_hal PUBLIC flyos_platform_abi)
else()
    target_compile_options(stm32f4_hal PUBLIC ${MCU_FLAGS})
endif()

target_link_libraries(board PUBLIC hal::stm32f4)
target_compile_definitions(board PUBLIC USE_FLYOS)

# ----------------------------------------------------------------------------
# Firmware target
# ----------------------------------------------------------------------------

add_executable(${FIRMWARE_TARGET}
    ${CMAKE_SOURCE_DIR}/app/main.c
    ${CMAKE_SOURCE_DIR}/app/syscalls.c
)

target_include_directories(${FIRMWARE_TARGET} PRIVATE
    ${CMAKE_SOURCE_DIR}/app
    ${CMAKE_SOURCE_DIR}/examples
)

target_link_libraries(${FIRMWARE_TARGET} PRIVATE
    flyos_demo_lib
    flyos_kernel
    -Wl,--whole-archive
    board
    -Wl,--no-whole-archive
)

target_link_options(${FIRMWARE_TARGET} PRIVATE
    -Wl,--undefined=flyos_svc_handler
    -Wl,--undefined=flyos_pendsv_handler
)

target_compile_definitions(${FIRMWARE_TARGET} PRIVATE USE_FLYOS)

# ----------------------------------------------------------------------------
# Post-build artifacts
# ----------------------------------------------------------------------------

add_custom_command(TARGET ${FIRMWARE_TARGET} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${FIRMWARE_TARGET}> ${FIRMWARE_BASENAME}.hex
    COMMENT "Generating HEX image"
)

add_custom_command(TARGET ${FIRMWARE_TARGET} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${FIRMWARE_TARGET}> ${FIRMWARE_BASENAME}.bin
    COMMENT "Generating BIN image"
)

add_custom_command(TARGET ${FIRMWARE_TARGET} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${FIRMWARE_TARGET}>
    COMMENT "Firmware size"
)

# ----------------------------------------------------------------------------
# Configuration summary
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "EmbedFire STM32F429 board configuration")
message(STATUS "========================================")
message(STATUS "MCU model: ${MCU_MODEL}")
message(STATUS "Firmware:  ${FIRMWARE_BASENAME}")
message(STATUS "Profile:   FlyOS LED/UART demo")
message(STATUS "========================================")
