# ============================================================================
# FlyOS STM32 Template - Drivers CMake
# ============================================================================

cmake_minimum_required(VERSION 3.20)

# ----------------------------------------------------------------------------
# Status
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "Configuring Drivers")
message(STATUS "========================================")

# ----------------------------------------------------------------------------
# Platform validation
# ----------------------------------------------------------------------------

if(NOT DEFINED PLATFORM)
    message(FATAL_ERROR "PLATFORM not defined before entering drivers/")
endif()

if(NOT PLATFORM STREQUAL "stm32f4")
    message(FATAL_ERROR
        "Unsupported platform: ${PLATFORM}\n"
        "This template currently supports only stm32f4."
    )
endif()

# ----------------------------------------------------------------------------
# Driver selection
# ----------------------------------------------------------------------------

if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/stm32f4/CMakeLists.txt)
    message(FATAL_ERROR
        "STM32F4 driver configuration not found at "
        "${CMAKE_CURRENT_SOURCE_DIR}/stm32f4/CMakeLists.txt"
    )
endif()

add_subdirectory(stm32f4)

# ----------------------------------------------------------------------------
# Status
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "Drivers configuration complete")
message(STATUS "========================================")
