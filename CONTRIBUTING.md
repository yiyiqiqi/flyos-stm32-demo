# Contributing to flyos-stm32-demo

[简体中文](CONTRIBUTING.zh-CN.md)

Thanks for contributing to `flyos-stm32-demo`.

## Ground rules

- This repository is the public STM32 onboarding and validation template for FlyOS, not the full `flyos-standard` source repository.
- The `flyos/` directory is intentionally integrated as a submodule and should keep the current integration approach unless maintainers explicitly change that strategy.
- Keep public claims conservative: do not describe capabilities as supported unless code, docs, and the current bring-up path already support them.
- Prefer small, reviewable commits that keep code, docs, and validation notes aligned.

## Development workflow

1. Create a branch for your change.
2. Update code and the related docs together.
3. Run the smallest relevant validation before opening a PR.
4. Record residual risks in repository docs instead of leaving them only in chat or commit text.

## Minimum validation

At a minimum, contributors should confirm:

- the target build still completes for `embedfire_stm32f429`;
- the documented bring-up path still matches the real repository layout;
- the `flyos/` submodule expectation still matches the current integration model;
- any public-facing repository links and names are still correct.

## Pull request checklist

- [ ] The change respects the boundary between this template repository and `flyos-standard`.
- [ ] Public docs are updated when structure, behavior, or claims change.
- [ ] Validation evidence or rationale is included in the PR description.
- [ ] Remaining gaps are documented when needed.

## Reporting larger changes

If a change affects board bring-up, dependency layout, build/flash/debug workflow, or public open-source positioning, include:

- the problem statement;
- the boundary being changed;
- the affected docs;
- the validation performed;
- the remaining risks.
