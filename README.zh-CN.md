# flyos-stm32-demo

[English](README.md)

`flyos-stm32-demo` 是 `flyos-standard` 的 STM32 硬件落地 demo 模板。你可以把它看作是一个最小的、开箱即用的 STM32F429 + flyOS 演示工程，目标是让第一次上板的人可以直接看到：

- 拉下代码；
- 初始化 `flyos-standard` 子模块；
- 配好工具链和 J-Link；
- 编译、下载；
- 看到 LED 和 UART 日志；
- 直接理解 FlyOS 的静态创建、动态创建、任务调度和 IPC 是怎么工作的。

## 1. 仓库关系

- `flyos-standard` 是 FlyOS 的核心开源仓库。
- 本仓库负责 STM32F429 的板级集成、构建、烧录和调试体验。
- `flyos/` 目录通过 git submodule 集成 `flyos-standard`。

官方仓库：

- GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`

## 2. 当前模板范围

当前模板只保证一条最小可跑通路径：

- 单板卡：`embedfire_stm32f429`
- 单平台：`stm32f4`
- 单默认 demo：`LED + UART`
- 单默认构建预设：`embedfire-debug`
- 单默认调试路径：VSCode + Cortex-Debug + J-Link

当前模板已经内置：

- `drivers/stm32f4/STM32F4` 中的 vendored STM32F4 HAL/CMSIS 依赖
- 仓库根目录 `STM32F429x.svd`
- `flyos/` 子模块入口
- VSCode 调试配置
- J-Link 烧录脚本

## 3. 默认 demo 在演示什么

默认固件不是简单的 `while(1)` 跑灯，而是一个最小的 FlyOS 演示：

- `static`：静态创建 `uart_mutex`、`led_task`、`heartbeat_task`
- `dynamic`：动态创建 `queue`、`producer_task`、`consumer_task`
- `LED`：绿色 LED 周期翻转，展示调度器在稳定运行
- `UART`：周期输出 tick、任务心跳和队列收发日志

目标是让第一次上板的人可以直接看到：

1. FlyOS 已经启动；
2. 静态创建对象在运行；
3. 动态创建对象也在运行；
4. 队列 IPC 正常工作；
5. 调度器时基正常。

更具体的 demo 说明见 [examples/README.zh-CN.md](examples/README.zh-CN.md)。

## 4. 环境准备

### 4.1 必需工具

至少需要安装：

- `cmake` 3.20+
- `ninja`
- `arm-none-eabi-gcc`
- `arm-none-eabi-gdb`
- SEGGER J-Link 软件包
- VSCode
- VSCode 扩展：
  - `ms-vscode.cpptools`
  - `ms-vscode.cmake-tools`
  - `marus25.cortex-debug`

### 4.2 工具路径配置

模板附带了 VSCode 调试配置，但不同机器上的工具安装路径通常不同。

首次使用前，请检查并按你的本机环境修改：

- [.vscode/settings.json](.vscode/settings.json)
- [.vscode/launch.json](.vscode/launch.json)

重点确认这些路径配置是否指向你本机真实安装位置：

- `cortex-debug.armToolchainPath`
- `cortex-debug.gdbPath`
- `cortex-debug.JLinkGDBServerPath`
- `serverpath`

### 4.3 如何检查环境

Windows 下可以在终端里执行：

```powershell
where.exe arm-none-eabi-gcc.exe
where.exe arm-none-eabi-gdb.exe
where.exe JLink.exe
where.exe JLinkGDBServerCL.exe
```

如果其中某条找不到，说明工具未安装或未加入 `PATH`。

## 5. 第一次使用

### 5.1 初始化子模块

```bash
git submodule update --init flyos
```

### 5.2 配置工程

```bash
cmake --preset embedfire-debug
```

### 5.3 编译

```bash
cmake --build --preset embedfire-debug
```

默认产物位于：

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.hex`
- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.bin`

### 5.4 烧录

Windows：

```powershell
scripts\jlink\flash.bat embedfire-debug STM32_Template.elf
```

Linux/macOS：

```bash
./scripts/jlink/flash.sh embedfire-debug STM32_Template.elf
```

脚本说明见 [scripts/README.zh-CN.md](scripts/README.zh-CN.md)。

### 5.5 VSCode 调试

在 VSCode 中：

1. 打开仓库目录；
2. 运行 `Configure`；
3. 运行 `Build`；
4. 按 `F5`；
5. 选择 `Debug (J-Link)`。

当前 J-Link 调试配置不依赖环境变量，直接使用 `.vscode/launch.json` 中的 `serverpath`。

## 6. 运行后你应该看到什么

### 6.1 LED 现象

- 绿色 LED 会周期翻转。

### 6.2 UART 日志

串口会输出类似下面的信息：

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

这说明：

- 内核已启动；
- 静态对象创建成功；
- 动态对象创建成功；
- 队列收发在正常工作。

## 7. 常见问题

### 7.1 `FlyOS source tree not found`

说明没有初始化子模块：

```bash
git submodule update --init flyos
```

### 7.2 `JLinkGDBServerCL.exe ENOENT`

说明 VSCode 找不到 J-Link GDB Server。

检查：

- `JLinkGDBServerCL.exe` 是否已安装；
- [.vscode/launch.json](.vscode/launch.json) 里的 `serverpath` 是否正确；
- 或者该程序是否已经加入 `PATH`。

### 7.3 `JLink.exe not found in PATH`

说明烧录脚本找不到 SEGGER 命令行工具。

处理方式：

- 安装 SEGGER J-Link 软件包；
- 把 `JLink.exe` 所在目录加入 `PATH`；
- 或者自行修改 [scripts/jlink/flash.bat](scripts/jlink/flash.bat)。

### 7.4 GDB/工具链路径不对

检查并修改：

- [.vscode/settings.json](.vscode/settings.json)
  - `cortex-debug.armToolchainPath`
  - `cortex-debug.gdbPath`
  - `cortex-debug.JLinkGDBServerPath`

## 8. 关键目录

```text
.
├─ app/                     应用入口和 newlib 适配
├─ boards/                  板级支持包
├─ drivers/                 STM32F4 HAL/CMSIS
├─ examples/                默认 FlyOS demo
├─ scripts/                 烧录脚本
├─ flyos/                   flyos-standard 子模块
├─ .vscode/                 VSCode 构建与调试配置
└─ STM32F429x.svd           调试寄存器描述文件
```

## 9. 推荐阅读顺序

1. 本文档
2. [examples/README.zh-CN.md](examples/README.zh-CN.md)
3. [scripts/README.zh-CN.md](scripts/README.zh-CN.md)
4. `flyos/README.zh-CN.md`
5. `flyos/flyos/doc/quick-start.zh-CN.md`
6. `flyos/flyos/doc/api-reference.zh-CN.md`
