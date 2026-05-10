# Examples

[简体中文](README.zh-CN.md)

The `examples/` directory is no longer a collection of old validation suites. It is now the default demo entry for the template.

Default demo source:

- [flyos_demo.c](flyos_demo.c)
- [flyos_demo.h](flyos_demo.h)

## 1. What this demo demonstrates

The default demo is meant to help a first-time FlyOS trial user understand four things:

1. FlyOS is already running on STM32F429.
2. Statically created objects work.
3. Dynamically created objects also work.
4. Queue IPC and periodic task behavior are functioning correctly.

## 2. Demo structure

### Static objects

- `uart_mutex`
- `led_task`
- `heartbeat_task`

These objects are created with static buffers and serve as "system infrastructure."

### Dynamic objects

- `queue`
- `producer_task`
- `consumer_task`

These objects are created through heap allocation by passing `NULL` arguments and represent the "business workflow."

## 3. Runtime behavior

### LED

- The green LED toggles periodically.
- This indicates that the scheduler and time base are working correctly.

### UART

The UART logs are organized into three layers:

1. `overview`
   explains what the demo is showing
2. `static task`
   shows that statically created resident tasks are running steadily
3. `dynamic task`
   shows dynamic queue send and receive behavior

## 4. How to use it

This directory is not built separately. It is built as part of the full firmware:

```bash
cmake --preset embedfire-debug
cmake --build --preset embedfire-debug
```

System entry:

- [app/main.c](../app/main.c)

System target:

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 5. Suggested reading order

Recommended reading order:

1. `FlyOS_Demo_Start()`
2. `log_demo_overview()`
3. `create_static_task()`
4. `create_dynamic_task()`
5. `led_task()`
6. `heartbeat_task()`
7. `producer_task()`
8. `consumer_task()`

This is the easiest way to understand the "static skeleton + dynamic workflow" structure.
