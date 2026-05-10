# ============================================================================
# FlyOS STM32 Template - Examples CMake
# ============================================================================

# ----------------------------------------------------------------------------
# Demo library
# ----------------------------------------------------------------------------

add_library(flyos_demo_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/flyos_demo.c
)

target_include_directories(flyos_demo_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/boards/embedfire_stm32f429
    ${CMAKE_SOURCE_DIR}/boards/embedfire_stm32f429/bsp
)

target_link_libraries(flyos_demo_lib PUBLIC
    flyos_kernel
)

target_compile_options(flyos_demo_lib PRIVATE
    -Wall
    -Wextra
)

# ----------------------------------------------------------------------------
# Configuration summary
# ----------------------------------------------------------------------------

message(STATUS "=== Example Configuration ===")
message(STATUS "FlyOS demo: LED + UART enabled")
