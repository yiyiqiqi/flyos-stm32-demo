# ============================================================================
# FlyOS STM32 Template - Top-Level CMake
# ============================================================================

cmake_minimum_required(VERSION 3.20)

# ----------------------------------------------------------------------------
# Project definition
# ----------------------------------------------------------------------------

project(flyos_stm32_demo
    VERSION 1.0.0
    DESCRIPTION "FlyOS STM32F429 open-source demo template"
    LANGUAGES C CXX ASM
)

# ----------------------------------------------------------------------------
# Global options
# ----------------------------------------------------------------------------

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(BUILD_TESTS "Build unit tests" OFF)
option(USE_RTT "Use SEGGER RTT for debug output" ON)
option(USE_HAL "Use STM32 HAL library" ON)
set(USE_FLYOS ON CACHE BOOL "Build the project with FlyOS enabled" FORCE)

if(EXISTS "${CMAKE_SOURCE_DIR}/cmake")
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
endif()

# ----------------------------------------------------------------------------
# Board and platform selection
# ----------------------------------------------------------------------------

if(NOT DEFINED BOARD)
    set(BOARD "embedfire_stm32f429" CACHE STRING "Target board" FORCE)
endif()

if(BOARD STREQUAL "embedfire_stm32f429")
    set(PLATFORM "stm32f4")
else()
    message(FATAL_ERROR "Unknown BOARD: ${BOARD}")
endif()

set(FLYOS_PLATFORM ${PLATFORM})

# ----------------------------------------------------------------------------
# Shared ABI flags
# ----------------------------------------------------------------------------

set(FLYOS_PLATFORM_ABI_FLAGS)
if(PLATFORM STREQUAL "stm32f4")
    set(FLYOS_PLATFORM_ABI_FLAGS
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard
    )
endif()

if(FLYOS_PLATFORM_ABI_FLAGS)
    add_library(flyos_platform_abi INTERFACE)
    target_compile_options(flyos_platform_abi INTERFACE ${FLYOS_PLATFORM_ABI_FLAGS})
    target_link_options(flyos_platform_abi INTERFACE ${FLYOS_PLATFORM_ABI_FLAGS})
endif()

# ----------------------------------------------------------------------------
# Subdirectories
# ----------------------------------------------------------------------------

add_subdirectory(drivers)

if(EXISTS "${CMAKE_SOURCE_DIR}/flyos/CMakeLists.txt")
    add_subdirectory(flyos)
else()
    message(FATAL_ERROR
        "FlyOS source tree not found at ${CMAKE_SOURCE_DIR}/flyos. "
        "Run `git submodule update --init flyos` before configuring."
    )
endif()

add_subdirectory(boards)

if(EXISTS "${CMAKE_SOURCE_DIR}/examples/CMakeLists.txt")
    add_subdirectory(examples)
endif()

if(BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()

# ----------------------------------------------------------------------------
# Configuration summary
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "STM32 Project Configuration")
message(STATUS "========================================")
message(STATUS "Project:        ${PROJECT_NAME}")
message(STATUS "Version:        ${PROJECT_VERSION}")
message(STATUS "Board:          ${BOARD}")
message(STATUS "Platform:       ${PLATFORM}")
message(STATUS "Build Type:     ${CMAKE_BUILD_TYPE}")
message(STATUS "Use HAL:        ${USE_HAL}")
message(STATUS "Use FlyOS:      ${USE_FLYOS}")
message(STATUS "Use RTT:        ${USE_RTT}")
message(STATUS "Build Tests:    ${BUILD_TESTS}")
message(STATUS "========================================")
