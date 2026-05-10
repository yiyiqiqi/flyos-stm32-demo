# Peripherals

This directory contains the peripheral initialization sources currently used by the public `flyos-stm32-demo` board path.

## Current scope

The validated default demo currently uses:

- `gpio.c`
- `gpio.h`
- `usart.c`
- `usart.h`

Other peripherals may be added later, but they should not be documented as part of the public baseline until they are actually present, wired into `boards/embedfire_stm32f429/CMakeLists.txt`, and validated.

## What this directory is for

These files configure STM32 internal peripherals such as GPIO and USART for the current demo firmware.

They are lower-level than the code in `../bsp/`.

## Typical workflow

If you regenerate peripheral init code from STM32CubeMX or update the validated board path:

1. copy only the needed files into this directory;
2. keep `main.c` outside this directory;
3. update board build wiring if new files are added;
4. re-check the default build and flash flow;
5. update docs to match the real repository state.
