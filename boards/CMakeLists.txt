# ============================================================================
# FlyOS STM32 Template - Boards CMake
# ============================================================================

cmake_minimum_required(VERSION 3.20)

# ----------------------------------------------------------------------------
# Status
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "Configuring Board Support Package")
message(STATUS "========================================")

# ----------------------------------------------------------------------------
# Board validation
# ----------------------------------------------------------------------------

if(NOT DEFINED BOARD)
    message(FATAL_ERROR
        "BOARD not defined.\n"
        "Use -DBOARD=embedfire_stm32f429 or the matching preset."
    )
endif()

if(BOARD STREQUAL "stm32f429ig")
    set(BOARD "embedfire_stm32f429")
endif()

if(NOT BOARD STREQUAL "embedfire_stm32f429")
    message(FATAL_ERROR
        "Unsupported BOARD: ${BOARD}\n"
        "This template currently supports only embedfire_stm32f429."
    )
endif()

# ----------------------------------------------------------------------------
# Platform propagation
# ----------------------------------------------------------------------------

set(PLATFORM "stm32f4")
set(PLATFORM "stm32f4" PARENT_SCOPE)

# ----------------------------------------------------------------------------
# Board loading
# ----------------------------------------------------------------------------

set(BOARD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/${BOARD})
if(NOT EXISTS ${BOARD_DIR})
    message(FATAL_ERROR "Board directory not found: ${BOARD_DIR}")
endif()

message(STATUS "Target Platform: ${PLATFORM}")
message(STATUS "Target Board: ${BOARD}")
message(STATUS "Loading board from: ${BOARD_DIR}")

add_subdirectory(${BOARD})

# ----------------------------------------------------------------------------
# Status
# ----------------------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "Board configuration complete")
message(STATUS "========================================")
