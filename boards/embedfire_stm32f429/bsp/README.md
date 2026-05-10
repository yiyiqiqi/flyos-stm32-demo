# BSP

This directory contains board-level helper drivers used by the current public demo.

## Current scope

At the moment, the validated default path only depends on:

- `bsp_led.c`
- `bsp_led.h`

That means this directory should be read as "drivers currently used by the public demo", not as a promise that every board resource already has a maintained BSP module.

## BSP vs peripherals

- `peripherals/`: chip internal peripheral initialization generated or organized in a CubeMX-style layout
- `bsp/`: board-level helpers built on top of those low-level peripheral settings

## Current responsibility

The current demo uses the LED BSP to provide a simple visible runtime signal while FlyOS tasks and UART logs are running.

## Contributor note

If you add new BSP modules, only describe them as part of the supported demo path after:

1. the files are added to the repository;
2. the board CMake wiring is updated;
3. the default build is verified;
4. the related docs are updated.
