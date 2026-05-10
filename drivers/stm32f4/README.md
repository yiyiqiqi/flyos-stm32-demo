# STM32F4 HAL 驱动

本目录包含当前模板仓库随仓分发的 STM32F4 HAL/CMSIS 第三方依赖配置。

## 目录结构

```
stm32f4/
├── CMakeLists.txt              # HAL 驱动编译配置
├── README.md                   # 本文档
└── STM32F4/                    # Vendored STM32CubeF4 snapshot
    ├── Drivers/
    │   ├── STM32F4xx_HAL_Driver/    # HAL 驱动源码
    │   └── CMSIS/                   # CMSIS 标准接口
    ├── Middlewares/                 # 上游中间件目录（当前模板未使用）
    └── Documentation/               # 上游文档
```

## 第三方来源说明

- `drivers/stm32f4/STM32F4/` 当前不是 Git submodule，而是随仓分发的第三方代码快照。
- 上游来源是 ST 的 `STM32CubeF4` 代码体系，以及其中拆分出的 HAL Driver / CMSIS Device 内容。
- 根仓的 `.gitmodules` 目前只声明 `flyos/` 子模块；不要把 `STM32F4/` 当成需要额外初始化的子模块。
- 许可证文件保留在第三方目录内，例如：
  - `drivers/stm32f4/STM32F4/Drivers/CMSIS/LICENSE.txt`
  - `drivers/stm32f4/STM32F4/Drivers/CMSIS/Device/ST/STM32F4xx/LICENSE.md`
  - `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver/LICENSE.md`

## 快速开始

### 1. 使用仓库内置 HAL/CMSIS 依赖

当前模板默认直接使用仓库中已包含的 `drivers/stm32f4/STM32F4/` 内容，不需要额外执行 HAL 相关的子模块初始化。

如果你要升级或重新导入这份第三方依赖，建议：

1. 从上游 `STM32CubeF4` 获取明确版本的源码快照；
2. 只保留当前模板实际需要的目录；
3. 保留原始许可证文件；
4. 同步更新本 README 和根 `NOTICE.md` 中的来源/许可证说明。

### 2. 配置项目

在你的板级 CMakeLists.txt 中：

```cmake
# 设置平台为 stm32f4
set(PLATFORM "stm32f4")

# 定义具体芯片型号
target_compile_definitions(your_target PRIVATE
    STM32F407xx    # 根据实际芯片选择: STM32F401xC, STM32F407xx, STM32F429xx 等
    USE_HAL_DRIVER
)

# 链接 HAL 库
target_link_libraries(your_target PRIVATE hal::stm32f4)
```

### 3. 添加 HAL 配置文件

在板级配置目录中创建 `stm32f4xx_hal_conf.h`，用于配置启用哪些 HAL 模块。

可以从 `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver/Inc/stm32f4xx_hal_conf_template.h` 复制模板。

## 支持的芯片型号

STM32F4 系列包括多个子系列，根据具体型号选择对应的宏定义：

| 芯片系列 | 主频 | Flash | RAM | 特性 | 宏定义 |
|---------|------|-------|-----|------|--------|
| STM32F401xB/C | 84MHz | 128-256KB | 64KB | 基础型 | `STM32F401xC` |
| STM32F401xD/E | 84MHz | 384-512KB | 96KB | 基础型 | `STM32F401xE` |
| STM32F405xx | 168MHz | 1MB | 192KB | 高性能 | `STM32F405xx` |
| STM32F407xx | 168MHz | 1MB | 192KB | 高性能+以太网 | `STM32F407xx` |
| STM32F411xC/E | 100MHz | 256-512KB | 128KB | 动态效率 | `STM32F411xE` |
| STM32F427xx | 180MHz | 1-2MB | 256KB | 高性能+LCD | `STM32F427xx` |
| STM32F429xx | 180MHz | 1-2MB | 256KB | 高性能+LCD+SDRAM | `STM32F429xx` |
| STM32F446xx | 180MHz | 512KB | 128KB | 高性能+音频 | `STM32F446xx` |
| STM32F469xx | 180MHz | 1-2MB | 384KB | 增强图形 | `STM32F469xx` |

更多型号请参考 [STM32F4 产品线](https://www.st.com/zh/microcontrollers-microprocessors/stm32f4-series.html)。

## HAL 模块配置

在 `CMakeLists.txt` 中，默认只启用了核心驱动。根据项目需求取消注释所需模块：

```cmake
# UART/USART
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_uart.c

# SPI
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_spi.c

# I2C
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_i2c.c

# TIM (定时器)
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_tim.c

# ADC (模数转换)
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_adc.c

# DMA (直接内存访问)
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_dma.c

# SDRAM (F429/F469 等)
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_sdram.c

# LTDC (LCD-TFT 控制器)
${HAL_DRIVER_DIR}/Src/stm32f4xx_hal_ltdc.c

# ... 其他模块
```

## STM32F4 系列特性

### F407 系列特性
- 168MHz Cortex-M4F 核心
- 硬件浮点单元 (FPU)
- DSP 指令集
- 以太网 MAC (仅 F407)
- USB OTG FS/HS
- 12 位 ADC (2.4 MSPS)
- 高级定时器和通用定时器

### F429 系列特性
- 180MHz Cortex-M4F 核心
- Chrom-ART 图形加速器 (DMA2D)
- LCD-TFT 控制器 (LTDC)
- 灵活的外部存储器控制器 (FMC)
  - 支持 SDRAM
  - 支持 NAND Flash
  - 支持 NOR Flash
- 硬件加密/哈希处理器
- 真随机数发生器 (RNG)

### F411 系列特性
- 100MHz Cortex-M4F 核心
- 动态电压调节 (Dynamic Voltage Scaling)
- 低功耗运行模式
- USB OTG FS
- I²S 音频接口
- 适合电池供电应用

## 常见问题

### Q: 如何选择合适的芯片型号？
A: 根据项目需求选择：
- 基础应用：F401 系列（低成本，低功耗）
- 通用应用：F407 系列（性能均衡，外设丰富）
- 图形应用：F429/F469 系列（支持 LCD 和 SDRAM）
- 音频应用：F446 系列（专用音频外设）

### Q: 编译时提示找不到 HAL 头文件？
A: 检查以下几点：
1. 确认 HAL 库已正确下载到 `drivers/stm32f4/STM32F4/`
2. 确认 `Drivers/` 子目录存在且不为空
3. 检查 `CMakeLists.txt` 中的路径配置
4. 重新运行 CMake 配置：`cmake --preset your-preset`

### Q: 如何添加新的 HAL 模块？
A:
1. 在 `drivers/stm32f4/CMakeLists.txt` 中取消对应模块的注释
2. 在 `boards/<board>/config/stm32f4xx_hal_conf.h` 中启用模块：
   ```c
   #define HAL_UART_MODULE_ENABLED
   ```
3. 重新编译项目

### Q: F407 和 F429 主要区别是什么？
A:
- F429 主频更高 (180MHz vs 168MHz)
- F429 内置 LCD 控制器 (LTDC)
- F429 支持外部 SDRAM (通过 FMC)
- F429 有图形加速器 (Chrom-ART DMA2D)
- F407 有以太网 MAC，F429 没有

## 参考资料

- [STM32CubeF4 GitHub](https://github.com/STMicroelectronics/STM32CubeF4)
- [STM32F4 HAL 用户手册](https://www.st.com/resource/en/user_manual/um1725-description-of-stm32f4-hal-and-lowlayer-drivers-stmicroelectronics.pdf)
- [STM32F407 数据手册](https://www.st.com/resource/en/datasheet/stm32f407vg.pdf)
- [STM32F407 参考手册](https://www.st.com/resource/en/reference_manual/rm0090-stm32f405415-stm32f407417-stm32f427437-and-stm32f429439-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
- [STM32F429 数据手册](https://www.st.com/resource/en/datasheet/stm32f429bi.pdf)
- [STM32F4 产品选型指南](https://www.st.com/resource/en/selection_guide/stm32f4-series-selection-guide-stmicroelectronics.pdf)
