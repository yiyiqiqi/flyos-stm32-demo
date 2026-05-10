# Security Policy

[简体中文](SECURITY.zh-CN.md)

## Supported scope

`flyos-stm32-demo` is an STM32 onboarding and validation template under active evolution. Security-relevant reports are especially welcome for:

- accidental exposure of private credentials, tokens, or local-machine paths;
- unsafe build, flash, or debug defaults that could mislead downstream users;
- integration mistakes that weaken documented board or runtime boundaries;
- dependency or submodule layout issues that create supply-chain confusion.

## Reporting a vulnerability

Please avoid filing public issues for unpatched vulnerabilities.

Instead, report privately to the maintainers through the agreed project contact channel and include:

- affected version or commit;
- impacted board or platform path;
- impact summary;
- reproduction steps;
- whether the issue involves this template repo itself or the `flyos/` submodule.

## Response expectations

Maintainers should:

1. acknowledge receipt;
2. assess severity and scope;
3. prepare a fix and documentation update;
4. publish disclosure details when a remediation path exists.

## Scope notes

This repository does not itself claim certification-grade assurance. Reports should be evaluated against the documented current behavior and limitations in:

- `README.md`
- `drivers/stm32f4/README.md`
- `flyos/README.md`
