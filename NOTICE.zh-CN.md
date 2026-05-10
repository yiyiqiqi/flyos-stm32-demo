# 说明

[English](NOTICE.md)

本仓库是更大范围 `flyos-standard` 开源工程中的 STM32 上手与验证模板仓库。

## 公开项目仓库

主开源项目的双平台公开仓库：

- GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`

这两个公开仓库应保持同步，反馈可以提交到任一平台。

## 公开模板仓库

当前模板仓库的公开 Gitee 地址：

- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-stm32-demo.git`

## 集成说明

- `flyos/` 目录当前刻意以子模块方式集成。
- 当前开源准备工作区可能使用不同的本地文件夹名，但对外公开仓库名是 `flyos-stm32-demo`。
- 本地文件夹名 `flyos-stm32-template` 只是发布准备工作区名称，不是公开仓库身份。

## 第三方与依赖说明

本仓库同时包含第一方模板代码和第三方依赖内容，它们并不都共享根仓库的许可证。

### `flyos/` 子模块

- `flyos/` 是 `flyos-standard` 的独立上游项目检出。
- 公开上游仓库：
  - GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
  - Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`
- 其自身许可条款定义在子模块内部，目前位于 `flyos/LICENSE`。
- 如果上游 `flyos-standard` 项目后续增加 `NOTICE` 文件或等效发布说明，下游模板发布包应同步携带这些说明。

### vendored STM32F4 第三方代码

目录 `drivers/stm32f4/STM32F4/` 是 vendored 第三方快照，不是 Git 子模块。

- `drivers/stm32f4/STM32F4/Drivers/CMSIS` 保留了其上游 Apache-2.0 许可证文本，见 `drivers/stm32f4/STM32F4/Drivers/CMSIS/LICENSE.txt`。
- `drivers/stm32f4/STM32F4/Drivers/CMSIS/Device/ST/STM32F4xx` 保留了其上游 BSD-3-Clause 说明，见 `drivers/stm32f4/STM32F4/Drivers/CMSIS/Device/ST/STM32F4xx/LICENSE.md`。
- `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver` 保留了其上游 BSD-3-Clause 说明，见 `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver/LICENSE.md`。

维护者在重新打包、镜像或裁剪仓库时，应保留这些许可证文件。

## 发布检查提示

在公开发布前，维护者应确认：

- 仓库名称和链接准确；
- 发布树中保留了第三方许可证文件；
- 公开文档没有夸大对 vendored STM32 代码的所有权表述；
- `flyos/` 子模块 URL 策略符合预期的公开分发路径；
- 如 `flyos-standard` 要求在发布产物中携带上游 `NOTICE` 文件，也应同步保留。
