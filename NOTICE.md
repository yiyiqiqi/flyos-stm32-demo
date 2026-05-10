# Notice

[简体中文](NOTICE.zh-CN.md)

This repository is the STM32 onboarding and validation template for the broader `flyos-standard` open-source effort.

## Public project repositories

Dual-platform public repositories for the main open-source project:

- GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`

The two public repositories are intended to stay aligned. Feedback can be filed on either platform.

## Public template repository

Current public Gitee repository for this template:

- Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-stm32-demo.git`

## Integration note

- The `flyos/` directory is intentionally integrated as a submodule in the current release model.
- The current open-source preparation working directory may use a different local folder name, but the external/public repository name is `flyos-stm32-demo`.
- The local folder name `flyos-stm32-template` is only a release-preparation workspace name and is not the public repository identity.

## Third-party and dependency notice

This repository includes both first-party template code and third-party dependency content. They do not all share the root repository MIT license.

### `flyos/` submodule

- `flyos/` is a separate upstream project checkout for `flyos-standard`.
- Public upstream repositories:
  - GitHub: `https://github.com/yiyiqiqi/flyos-standard.git`
  - Gitee: `https://gitee.com/yangyang__zhang_admin/flyos-standard.git`
- Its own license terms are defined inside the submodule, currently in `flyos/LICENSE`.
- If the upstream `flyos-standard` project adds a `NOTICE` file or equivalent release notice, downstream release packages for this template should carry that notice forward.

### Vendored STM32F4 third-party code

The directory `drivers/stm32f4/STM32F4/` is a vendored third-party snapshot, not a Git submodule.

- `drivers/stm32f4/STM32F4/Drivers/CMSIS` retains its upstream Apache-2.0 license text in `drivers/stm32f4/STM32F4/Drivers/CMSIS/LICENSE.txt`.
- `drivers/stm32f4/STM32F4/Drivers/CMSIS/Device/ST/STM32F4xx` retains its upstream BSD-3-Clause notice in `drivers/stm32f4/STM32F4/Drivers/CMSIS/Device/ST/STM32F4xx/LICENSE.md`.
- `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver` retains its upstream BSD-3-Clause notice in `drivers/stm32f4/STM32F4/Drivers/STM32F4xx_HAL_Driver/LICENSE.md`.

Maintainers should keep these license files in place when repackaging, mirroring, or trimming the repository.

## Release checklist note

Before public release, maintainers should verify:

- repository links and names are accurate;
- third-party license files are preserved in the published tree;
- public docs do not overstate ownership of vendored STM32 code;
- the `flyos/` submodule URL strategy matches the intended public distribution path;
- any upstream `NOTICE` file required by `flyos-standard` is carried into release artifacts when applicable.
