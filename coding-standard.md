# C Coding Standard

[简体中文](coding-standard.zh-CN.md)

> This is a concise engineering-oriented standard. It is not trying to cover everything. It only insists on clear boundaries, consistent naming, restrained implementation, and useful comments.

## 1. Goals

- Make code easy to read, change, test, and port.
- Make code written by different people still feel like one project.
- Keep interfaces stable while allowing implementation details to evolve behind clear boundaries.

## 2. Core Principles

- Consistency matters more than personal preference.
- Define boundaries before implementation.
- Prefer layering before reuse.
- Prefer clarity before cleverness.
- Exceptions are allowed only when they are explicit and locally consistent.

## 3. Layered Design

Layering exists to isolate change behind boundaries.

### 3.1 Recommended layers

A typical C project can be understood as:

```text
application -> module interface -> module implementation -> port/driver/platform
```

For RTOS or kernel-style projects, that often becomes:

```text
application -> service/kernel -> port/driver -> board/hal
```

### 3.2 Layering rules

- The application layer owns business orchestration and should not depend on low-level implementation details directly.
- The interface layer owns public types, macros, declarations, and required usage constraints.
- The implementation layer owns state, algorithms, and resource management without leaking internals outward.
- The platform layer owns hardware, compiler, chip, or operating-system differences.
- Upper layers may depend only on lower-layer public interfaces.
- Lower layers must not depend back on upper layers.
- Cross-module interaction should happen through headers rather than by reaching into private symbols.
- Global variables must not be used as inter-layer interfaces.

### 3.3 Layering smell

If a single module simultaneously knows business rules, scheduler details, and hardware registers, layering has most likely failed and the module should be split.

## 4. Naming

Use snake_case by default.

| Object | Rule | Example |
| --- | --- | --- |
| File | `lower_snake_case` | `task_queue.c` |
| Function | `lower_snake_case` | `task_queue_push` |
| Variable | `lower_snake_case` | `timeout_ticks` |
| Type | `lower_snake_case_t` | `task_queue_t` |
| Macro / enum value | `UPPER_SNAKE_CASE` | `TASK_QUEUE_SIZE` |

### 4.1 Naming requirements

- Let names express responsibility before they chase brevity.
- Public interfaces should normally carry a module prefix to avoid global collisions.
- Boolean values should prefer prefixes such as `is_`, `has_`, or `can_`.
- Paired interfaces should use paired names such as `init/deinit`, `create/destroy`, and `lock/unlock`.
- Use abbreviations only when the team already understands them broadly, such as `irq`, `msg`, and `cfg`.

## 5. Layout and Expression

- Use 4-space indentation.
- Keep line length within 100 when practical and never beyond 120.
- Use K&R braces.
- Always use braces for `if`, `for`, `while`, and `switch` bodies.
- Let one line do one thing.
- Use blank lines to separate semantic blocks rather than to create visual height.

## 6. Files and Interfaces

- `.h` defines boundaries and `.c` carries implementation.
- One file should own one main responsibility.
- Internal helper functions should default to `static`.
- Headers should expose only what is necessary and should not leak implementation details.
- Prefer forward declarations when they reduce unnecessary coupling.
- Do not create header cycles.

## 7. Functions

- Let one function do one thing.
- Keep functions short enough to fit within one screen whenever possible.
- If nesting grows beyond three levels, split helpers out.
- Prefer early return to reduce indentation and branch drift.
- Keep inputs, outputs, side effects, and error paths clear.
- Resource acquisition and release must stay paired.

## 8. Comments

Comments are for readers, not for the compiler.

- Explain intent, boundaries, constraints, and reasons rather than narrating obvious code.
- Keep comments updated with the code.
- Keep comment language consistent within a module.
- Inside function bodies, prefer single-line `/* */` comments.
- Delete dead logic instead of keeping large commented-out blocks.

## 9. Exceptions and Compatibility

- Third-party code, generated code, and vendor SDK or HAL code should keep their original style.
- When modifying old code, prefer local consistency over unrelated reformatting.
- If performance, ABI, compiler, or hardware constraints require deviation, document the reason locally.
