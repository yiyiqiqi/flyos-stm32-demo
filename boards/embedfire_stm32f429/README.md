# EmbedFire STM32F429 board

This directory contains the board support files for the validated `embedfire_stm32f429` target used by `flyos-stm32-demo`.

## Scope of this board package

This board package is intentionally narrow. It only documents and maintains the parts required by the current public demo path:

- MCU: `STM32F429IGT6`
- Board: EmbedFire STM32F429
- Default firmware profile: LED + UART demo
- Default preset: `embedfire-debug`

The goal is not to describe every possible peripheral on the board. The goal is to keep one buildable, flashable, debuggable baseline stable for first-time FlyOS evaluation.

## Directory layout

```text
embedfire_stm32f429/
├─ CMakeLists.txt
├─ README.md
├─ board.c
├─ board.h
├─ config/
├─ peripherals/
├─ bsp/
├─ linker/
└─ startup/
```

## What is currently wired into the demo

Current firmware integration uses:

- `peripherals/gpio.c`
- `peripherals/usart.c`
- `bsp/bsp_led.c`
- `config/system_stm32f4xx.c`
- `config/stm32f4xx_it.c`
- `startup/startup_stm32f429igtx.s`
- `linker/STM32F429IGTx_FLASH.ld`

If a file is not listed in `boards/embedfire_stm32f429/CMakeLists.txt`, assume it is not part of the validated default path yet.

## Build

```bash
cmake --preset embedfire-debug
cmake --build --preset embedfire-debug
```

Expected outputs:

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.hex`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.bin`

## Flash and debug

For quick flashing, use the repository J-Link helper scripts documented in `scripts/README.md`.

For source-level debugging, use the provided VSCode Cortex-Debug configuration and update local tool paths as needed.

## Board-level responsibilities

- `board.c` / `board.h`: board bootstrap and top-level hardware init hooks
- `config/`: HAL configuration and interrupt glue
- `peripherals/`: CubeMX-style peripheral init code currently used by the demo
- `bsp/`: board-level helper drivers currently used by the demo

## Notes for contributors

- Keep this README aligned with the actual validated build path.
- Do not document peripherals as supported unless they are present in the repository and wired into the current default flow.
- If you expand the board path, update `CMakeLists.txt`, this README, and the top-level README together.
