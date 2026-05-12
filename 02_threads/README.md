# 第二章：线程与调度

## 概述

线程是 Zephyr 中最基本的执行单元。本章介绍线程的创建方式、优先级机制和调度策略。

## 核心概念

### 线程状态

```
         ┌──────────┐
    ┌───>│  就绪态   │<───┐
    │    │ (Ready)  │    │
    │    └────┬─────┘    │
    │         │ 被调度    │ 唤醒/超时
    │         v          │
    │    ┌──────────┐    │
    │    │  运行态   │    │
    │    │(Running) │    │
    │    └────┬─────┘    │
    │         │ 等待资源  │
    │ 抢占    v          │
    │    ┌──────────┐    │
    └────│  挂起态   │────┘
         │(Suspended│
         └──────────┘
```

### 优先级

- Zephyr 支持两类优先级：
  - **协作式线程**（Cooperative）：负数优先级（-1 ~ -CONFIG_NUM_COOP_PRIORITIES），不会被抢占
  - **抢占式线程**（Preemptive）：非负优先级（0 ~ CONFIG_NUM_PREEMPT_PRIORITIES-1），可被更高优先级线程抢占
- 数值越小，优先级越高

### 调度策略

- **优先级调度**：始终运行最高优先级就绪线程
- **时间片轮转**：同优先级线程之间按时间片轮转（需配置 `CONFIG_TIMESLICING`）

## 示例 1：静态线程创建

使用 `K_THREAD_DEFINE` 宏在编译时创建线程。

### 代码说明

```c
K_THREAD_DEFINE(thread_id, stack_size, entry_fn, p1, p2, p3, priority, options, delay);
```

参数说明：
- `thread_id`：线程标识符（自动生成 `k_tid_t` 变量）
- `stack_size`：栈大小（字节）
- `entry_fn`：线程入口函数
- `p1, p2, p3`：传递给入口函数的三个参数
- `priority`：线程优先级
- `options`：选项标志（通常为 0）
- `delay`：启动延迟（K_NO_WAIT 立即启动）

## 示例 2：动态线程创建

使用 `k_thread_create()` 在运行时创建线程，适合需要动态管理线程的场景。

## 示例 3：线程优先级与抢占

演示高优先级线程抢占低优先级线程的行为。

## 示例 4：时间片轮转

演示同优先级线程的时间片调度。

## 编译运行

```bash
# 静态线程示例
cd 02_threads/static_thread
west build -b qemu_cortex_m3
west build -t run

# 动态线程示例
cd 02_threads/dynamic_thread
west build -b qemu_cortex_m3
west build -t run

# 优先级抢占示例
cd 02_threads/priority
west build -b qemu_cortex_m3
west build -t run

# 时间片示例
cd 02_threads/timeslice
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

| API | 说明 |
|-----|------|
| `K_THREAD_DEFINE()` | 静态定义线程 |
| `k_thread_create()` | 动态创建线程 |
| `k_thread_start()` | 启动挂起的线程 |
| `k_thread_suspend()` | 挂起线程 |
| `k_thread_resume()` | 恢复线程 |
| `k_thread_abort()` | 终止线程 |
| `k_thread_join()` | 等待线程结束 |
| `k_sleep()` | 线程休眠 |
| `k_yield()` | 主动让出 CPU |
| `k_thread_priority_set()` | 动态修改优先级 |

## 注意事项

1. 栈大小需根据实际使用量设定，过小会导致栈溢出（可启用 `CONFIG_THREAD_STACK_INFO` 监控）
2. 协作式线程不会被抢占，需主动让出 CPU
3. `main()` 函数本身运行在一个优先级为 0 的线程中
4. 线程栈必须使用 `K_THREAD_STACK_DEFINE` 或 `K_KERNEL_STACK_DEFINE` 声明

## 下一步

下一章将介绍线程间的同步机制：信号量和互斥锁。
