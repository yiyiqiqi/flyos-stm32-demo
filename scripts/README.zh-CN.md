# Scripts

[English](README.md)

`scripts/` 目录保存模板附带的辅助脚本。

当前主要提供的是 J-Link 烧录脚本。

## 1. 当前目录结构

```text
scripts/
├─ README.md
└─ jlink/
   ├─ flash.bat
   └─ flash.sh
```

## 2. J-Link 烧录脚本

### Windows

```powershell
scripts\jlink\flash.bat embedfire-debug STM32_Template.elf
```

### Linux/macOS

```bash
./scripts/jlink/flash.sh embedfire-debug STM32_Template.elf
```

如果不传第二个参数，默认烧录：

- `STM32_Template.elf`

## 3. 脚本依赖

脚本依赖 SEGGER J-Link 命令行工具：

- Windows: `JLink.exe`
- Linux/macOS: `JLinkExe`

脚本默认要求这些命令已经在 `PATH` 里。

## 4. 烧录前提

脚本不会替你编译固件。

在执行脚本前，应先完成：

```bash
cmake --preset embedfire-debug
cmake --build --preset embedfire-debug
```

默认会读取：

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 5. 常见问题

### `JLink.exe not found in PATH`

说明 SEGGER 工具未加入 `PATH`。

处理方式：

1. 安装 J-Link 软件包；
2. 将 J-Link 安装目录加入 `PATH`；
3. 或手动修改脚本中的命令调用方式。

### `Firmware not found`

说明还没有先完成构建，或传入的 preset / 目标名不对。

优先检查：

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 6. 推荐使用方式

如果你要调试，优先使用 VSCode：

- `F5`
- `Debug (J-Link)`

如果你只是快速下载并运行，直接用脚本更快。
