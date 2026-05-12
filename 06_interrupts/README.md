# 第六章：中断处理

## 概述

Zephyr 的中断处理支持：

- **静态 ISR 注册**：编译时通过 `IRQ_CONNECT` 绑定
- **动态 ISR 注册**：运行时通过 `irq_connect_dynamic` 绑定
- **中断锁**：全局关闭/恢复中断
- **零延迟中断（Zero Latency）**：不受内核锁影响的高优先级中断

## 关键概念

### ISR 限制

在中断上下文中 **不可以**：
- 调用阻塞 API（k_sleep, k_sem_take 等带超时的调用）
- 使用互斥锁
- 执行长时间操作

在中断上下文中 **可以**：
- `k_sem_give()` 释放信号量
- `k_fifo_put()` 放入 FIFO
- `k_work_submit()` 提交工作项
- `printk()` 打印（调试用）

### 上半部/下半部模式

```
中断触发 --> ISR（上半部：快速处理）
              |
              +--> k_work_submit() --> 工作队列线程（下半部：耗时处理）
```

## 编译运行

```bash
cd 06_interrupts/software_irq
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

| API | 说明 |
|-----|------|
| `IRQ_CONNECT(irq, prio, isr, param, flags)` | 静态注册 ISR |
| `irq_enable(irq)` | 使能中断 |
| `irq_disable(irq)` | 禁止中断 |
| `irq_lock()` | 全局中断锁 |
| `irq_unlock(key)` | 恢复中断状态 |
| `k_is_in_isr()` | 判断是否在中断上下文 |
