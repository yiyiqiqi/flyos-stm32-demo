# Scripts

[简体中文](README.zh-CN.md)

The `scripts/` directory contains helper scripts shipped with the template.

At the moment, it mainly provides J-Link flash scripts.

## 1. Current directory structure

```text
scripts/
├─ README.md
└─ jlink/
   ├─ flash.bat
   └─ flash.sh
```

## 2. J-Link flash scripts

### Windows

```powershell
scripts\jlink\flash.bat embedfire-debug STM32_Template.elf
```

### Linux/macOS

```bash
./scripts/jlink/flash.sh embedfire-debug STM32_Template.elf
```

If you do not pass the second argument, the default firmware is:

- `STM32_Template.elf`

## 3. Script dependencies

The scripts depend on the SEGGER J-Link command-line tools:

- Windows: `JLink.exe`
- Linux/macOS: `JLinkExe`

The scripts assume these commands are already available in `PATH`.

## 4. Preconditions before flashing

The scripts do not build the firmware for you.

Before running them, complete:

```bash
cmake --preset embedfire-debug
cmake --build --preset embedfire-debug
```

By default they expect:

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 5. Common problems

### `JLink.exe not found in PATH`

This means the SEGGER tools are not in `PATH`.

Possible fixes:

1. Install the J-Link package.
2. Add the J-Link installation directory to `PATH`.
3. Or modify the script manually.

### `Firmware not found`

This means the build has not been completed yet, or the preset / target name is wrong.

Check first:

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 6. Recommended usage

If you want to debug, prefer VSCode:

- `F5`
- `Debug (J-Link)`

If you only want to flash and run quickly, using the script is faster.
