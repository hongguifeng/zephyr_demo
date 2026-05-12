# 第五章：定时器与时间管理

## 概述

Zephyr 提供以下时间相关机制：

- **内核定时器（k_timer）**：周期性或单次定时回调
- **系统时钟**：获取系统运行时间
- **延时函数**：k_sleep / k_msleep / k_usleep / k_busy_wait

## 内核定时器

### 特点
- 运行在**系统时钟中断上下文**
- 支持单次和周期触发
- 支持过期回调（expiry_fn）和停止回调（stop_fn）
- 回调函数不可阻塞

### 工作模式

```
单次定时器:  |---duration--->| [回调触发]
周期定时器:  |---duration--->| [回调] |---period--->| [回调] |---period--->| ...
```

## 编译运行

```bash
cd 05_timers/timer_basic
west build -b qemu_cortex_m3
west build -t run

cd 05_timers/workqueue_timer
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

| API | 说明 |
|-----|------|
| `K_TIMER_DEFINE(timer, expiry_fn, stop_fn)` | 静态定义定时器 |
| `k_timer_init(&timer, expiry_fn, stop_fn)` | 动态初始化 |
| `k_timer_start(&timer, duration, period)` | 启动定时器 |
| `k_timer_stop(&timer)` | 停止定时器 |
| `k_timer_status_get(&timer)` | 获取触发次数 |
| `k_timer_status_sync(&timer)` | 同步等待触发 |
| `k_uptime_get()` | 系统运行时间(ms, int64_t) |
| `k_uptime_get_32()` | 系统运行时间(ms, uint32_t) |
| `k_cycle_get_32()` | 硬件周期计数 |
| `k_msleep(ms)` | 休眠指定毫秒 |
| `k_busy_wait(us)` | 忙等待(微秒级) |
