# Examples

[English](README.md)

当前 `examples/` 目录不再是旧的验证套件集合，而是模板默认演示入口。

默认 demo 源码：

- [flyos_demo.c](flyos_demo.c)
- [flyos_demo.h](flyos_demo.h)

## 1. 这个 demo 演示什么

默认 demo 的重点是让第一次试用 FlyOS 的人看懂 4 件事：

1. FlyOS 内核已经在 STM32F429 上跑起来了；
2. 静态创建对象可以工作；
3. 动态创建对象也可以工作；
4. 队列 IPC 和周期任务行为正常。

## 2. 演示结构

### 静态对象

- `uart_mutex`
- `led_task`
- `heartbeat_task`

这些对象使用静态缓冲区创建，属于“系统基础设施”。

### 动态对象

- `queue`
- `producer_task`
- `consumer_task`

这些对象通过 `NULL` 参数走堆分配，属于“业务工作流”。

## 3. 运行时行为

### LED

- 绿色 LED 周期翻转；
- 这表明调度器和时基在正常工作。

### UART

串口日志分 3 个层次：

1. `overview`
   用来解释 demo 在演示什么
2. `static task`
   展示静态创建的常驻任务正在稳定运行
3. `dynamic task`
   展示动态创建的队列发送和接收行为

## 4. 如何使用

本目录不单独构建，和整机固件一起参与构建：

```bash
cmake --preset embedfire-debug
cmake --build --preset embedfire-debug
```

整机入口：

- [app/main.c](../app/main.c)

整机目标：

- `build/embedfire-debug/boards/embedfire_stm32f429/STM32_Template.elf`

## 5. 看代码时建议的顺序

建议按下面顺序阅读：

1. `FlyOS_Demo_Start()`
2. `log_demo_overview()`
3. `create_static_task()`
4. `create_dynamic_task()`
5. `led_task()`
6. `heartbeat_task()`
7. `producer_task()`
8. `consumer_task()`

这样最容易看清“静态骨架 + 动态业务”的结构。
