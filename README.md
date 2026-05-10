# flyos-stm32-demo

[简体中文](README.zh-CN.md)

`flyos-stm32-demo` is the STM32 hardware onboarding and validation template for `flyos-standard`. You can think of it as a minimal, ready-to-run STM32F429 + flyOS demo project whose goal is to let a first-time board user immediately see how to:

- clone the repository;
- initialize the `flyos-standard` submodule;
- configure the toolchain and J-Link;
- build and flash the firmware;
- observe LED and UART output;
- understand how FlyOS static creation, dynamic creation, scheduling, and IPC behave on real hardware.

## 1. Repository relationship

- `flyos-standard` is the core open-source repository of FlyOS.
- This repository is responsible for STM32F429 board integration, build, flash, and debug experience.
- The `flyos/` directory integrates `flyos-standard` through a git submodule.

Public upstream repositories:

- GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`

## 2. Current template scope

The current template only guarantees one minimum path that should run end to end:

- Single board: `embedfire_stm32f429`
- Single platform: `stm32f4`
- Single default demo: `LED + UART`
- Single default build preset: `embedfire-debug`
- Single default debug path: VSCode + Cortex-Debug + J-Link

The template currently includes:

- vendored STM32F4 HAL/CMSIS dependencies under `drivers/stm32f4/STM32F4`
- the root `STM32F429x.svd`
- the `flyos/` submodule entry
- VSCode debug configuration
- J-Link flash scripts

## 3. What the default demo demonstrates

The default firmware is not a simple `while(1)` blink loop. It is a minimal FlyOS demonstration:

- `static`: statically creates `uart_mutex`, `led_task`, and `heartbeat_task`
- `dynamic`: dynamically creates `queue`, `producer_task`, and `consumer_task`
- `LED`: toggles the green LED periodically to show that the scheduler is running steadily
- `UART`: prints periodic tick, heartbeat, and queue send/receive logs

The goal is to let a first-time board user directly see:

1. FlyOS has started.
2. Statically created objects are running.
3. Dynamically created objects are also running.
4. Queue IPC is working correctly.
5. The scheduler time base is functioning as expected.

For a more detailed explanation of the demo, see [examples/README.md](examples/README.md).

## 4. Environment preparation

### 4.1 Required tools

At a minimum, you should install:

- `cmake` 3.20+
- `ninja`
- `arm-none-eabi-gcc`
- `arm-none-eabi-gdb`
- SEGGER J-Link package
- VSCode
- VSCode extensions:
  - `ms-vscode.cpptools`
  - `ms-vscode.cmake-tools`
  - `marus25.cortex-debug`

### 4.2 Tool path configuration

The template ships with VSCode debug settings, but tool installation paths vary by machine.

Before first use, check and update these files to match your local environment:

- [.vscode/settings.json](.vscode/settings.json)
- [.vscode/launch.json](.vscode/launch.json)

Pay special attention to the following path settings:

- `cortex-debug.armToolchainPath`
- `cortex-debug.gdbPath`
- `cortex-debug.JLinkGDBServerPath`
- `serverpath`

### 4.3 How to check the environment

On Windows, you can run:

```powershell
where.exe arm-none-eabi-gcc.exe
where.exe arm-none-eabi-gdb.exe
where.exe JLink.exe
where.exe JLinkGDBServerCL.exe
```

If any command is not found, the corresponding tool is not installed or is not in `PATH`.

## 5. First-time use

### 5.1 Initialize the submodule

```bash
git submodule update --init flyos
```

### 5.2 Configure the project

```bash
cmake --preset embedfire-debug
```

### 5.3 Build

```bash
cmake --build --preset embedfire-debug
```

Default outputs:

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.hex`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.bin`

### 5.4 Flash

Windows:

```powershell
scripts\jlink\flash.bat embedfire-debug STM32_Template.elf
```

Linux/macOS:

```bash
./scripts/jlink/flash.sh embedfire-debug STM32_Template.elf
```

See [scripts/README.md](scripts/README.md) for script details.

### 5.5 VSCode debugging

In VSCode:

1. Open the repository directory.
2. Run `Configure`.
3. Run `Build`.
4. Press `F5`.
5. Choose `Debug (J-Link)`.

The current J-Link debug setup does not depend on environment variables. It uses the `serverpath` set directly in `.vscode/launch.json`.

## 6. What you should see after running

### 6.1 LED behavior

- The green LED should toggle periodically.

### 6.2 UART logs

The UART should print logs similar to:

```text
FlyOS STM32 Template
Demo: static infrastructure + dynamic workflow
[demo] overview:
[demo]   static  -> uart_mutex + led_task + heartbeat_task
[demo]   dynamic -> queue + producer_task + consumer_task
[demo] static objects : ...
[demo] dynamic objects: ...
[demo] scheduler start
[static task] heartbeat ...
[dynamic task] queue send ...
[dynamic task] queue recv ...
```

This indicates that:

- the kernel has started;
- static objects were created successfully;
- dynamic objects were created successfully;
- queue send/receive is working correctly.

## 7. Common problems

### 7.1 `FlyOS source tree not found`

This usually means the submodule was not initialized:

```bash
git submodule update --init flyos
```

### 7.2 `JLinkGDBServerCL.exe ENOENT`

This means VSCode cannot find the J-Link GDB Server.

Check:

- whether `JLinkGDBServerCL.exe` is installed;
- whether `serverpath` in [.vscode/launch.json](.vscode/launch.json) is correct;
- whether the program has been added to `PATH`.

### 7.3 `JLink.exe not found in PATH`

This means the flash script cannot find the SEGGER command-line tools.

Possible fixes:

- install the SEGGER J-Link package;
- add the directory containing `JLink.exe` to `PATH`;
- or modify [scripts/jlink/flash.bat](scripts/jlink/flash.bat) manually.

### 7.4 Wrong GDB or toolchain path

Check and update:

- [.vscode/settings.json](.vscode/settings.json)
  - `cortex-debug.armToolchainPath`
  - `cortex-debug.gdbPath`
  - `cortex-debug.JLinkGDBServerPath`

## 8. Key directories

```text
.
├─ app/                     application entry and newlib adaptation
├─ boards/                  board support package
├─ drivers/                 STM32F4 HAL/CMSIS
├─ examples/                default FlyOS demo
├─ scripts/                 flash scripts
├─ flyos/                   flyos-standard submodule
├─ .vscode/                 VSCode build and debug configuration
└─ STM32F429x.svd           register description file for debug
```

## 9. Recommended reading order

1. This document
2. [examples/README.md](examples/README.md)
3. [scripts/README.md](scripts/README.md)
4. `flyos/README.md`
5. `flyos/flyos/doc/quick-start.md`
6. `flyos/flyos/doc/api-reference.md`
