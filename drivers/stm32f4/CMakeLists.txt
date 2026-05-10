# ============================================================================
# FlyOS STM32 Template - STM32F4 HAL CMake
# ============================================================================

cmake_minimum_required(VERSION 3.20)

# ----------------------------------------------------------------------------
# Source tree paths
# ----------------------------------------------------------------------------

set(STM32F4_HAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/STM32F4)
set(HAL_DRIVER_DIR ${STM32F4_HAL_DIR}/Drivers/STM32F4xx_HAL_Driver)
set(CMSIS_DEVICE_DIR ${STM32F4_HAL_DIR}/Drivers/CMSIS/Device/ST/STM32F4xx)
set(CMSIS_CORE_DIR ${STM32F4_HAL_DIR}/Drivers/CMSIS/Include)

# ----------------------------------------------------------------------------
# Input validation
# ----------------------------------------------------------------------------

if(NOT EXISTS ${STM32F4_HAL_DIR})
    message(FATAL_ERROR
        "STM32F4 HAL tree not found at ${STM32F4_HAL_DIR}.\n"
        "Populate drivers/stm32f4/STM32F4 with the vendored HAL/CMSIS files before configuring."
    )
endif()

# ----------------------------------------------------------------------------
# HAL source list
# ----------------------------------------------------------------------------

set(HAL_SOURCES
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_cortex.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_dma.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_dma_ex.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_flash.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_flash_ex.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_flash_ramfunc.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_gpio.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_pwr.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_pwr_ex.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_rcc.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_rcc_ex.c
    ${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_uart.c
)

# ----------------------------------------------------------------------------
# Library definition
# ----------------------------------------------------------------------------

add_library(stm32f4_hal STATIC ${HAL_SOURCES})
add_library(hal::stm32f4 ALIAS stm32f4_hal)

target_include_directories(stm32f4_hal PUBLIC
    ${HAL_DRIVER_DIR}/Inc
    ${HAL_DRIVER_DIR}/Inc/Legacy
    ${CMSIS_DEVICE_DIR}/Include
    ${CMSIS_CORE_DIR}
)

target_compile_definitions(stm32f4_hal PUBLIC USE_HAL_DRIVER)

target_compile_options(stm32f4_hal PRIVATE
    -Wall
    -Wno-unused-parameter
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-O2>
)

# ----------------------------------------------------------------------------
# Configuration summary
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "STM32F4 HAL Driver Configuration")
message(STATUS "========================================")
message(STATUS "HAL Driver Path: ${HAL_DRIVER_DIR}")
message(STATUS "CMSIS Device:    ${CMSIS_DEVICE_DIR}")
message(STATUS "CMSIS Core:      ${CMSIS_CORE_DIR}")
message(STATUS "Library Target:  stm32f4_hal (alias: hal::stm32f4)")
message(STATUS "========================================")
