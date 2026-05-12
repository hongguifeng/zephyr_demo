# 第二十二章：中断子系统实现

## 概述

深入分析 Zephyr 在 ARM Cortex-M 上的中断子系统实现。

## ARM Cortex-M 中断机制

### 向量表

```c
/* arch/arm/core/cortex_m/vector_table.S */
/* NVIC 支持最多 240 个外部中断 */

_vector_table:
    .word _main_stack_end       /* SP 初始值 */
    .word z_arm_reset           /* 异常 1: Reset */
    .word z_arm_nmi             /* 异常 2: NMI */
    .word z_arm_hard_fault      /* 异常 3: HardFault */
    .word z_arm_mpu_fault       /* 异常 4: MemManage */
    .word z_arm_bus_fault       /* 异常 5: BusFault */
    .word z_arm_usage_fault     /* 异常 6: UsageFault */
    .word 0, 0, 0, 0           /* 7-10: 保留 */
    .word z_arm_svc             /* 异常 11: SVCall */
    .word z_arm_debug_monitor   /* 异常 12: Debug */
    .word 0                     /* 13: 保留 */
    .word z_arm_pendsv          /* 异常 14: PendSV (上下文切换) */
    .word z_clock_isr           /* 异常 15: SysTick */
    /* IRQ 0 ~ N: 外设中断 */
    .word _isr_wrapper          /* 统一 ISR 包装器 */
    ...
```

### IRQ_CONNECT 宏实现

```c
/* 编译时静态绑定 ISR */
#define IRQ_CONNECT(irq_p, priority_p, isr_p, isr_param_p, flags_p) \
    Z_ISR_DECLARE(irq_p, flags_p, isr_p, isr_param_p); \
    z_arm_irq_priority_set(irq_p, priority_p, flags_p)

/* Z_ISR_DECLARE 在段中创建一个表项 */
struct _isr_table_entry {
    const void *arg;        /* ISR 参数 */
    void (*isr)(const void *); /* ISR 函数指针 */
};
```

### 软件 ISR 表 vs 直接向量

Zephyr 支持两种模式：

**1. 软件 ISR 表（默认）**：
```
中断触发 → _isr_wrapper → 查表 _sw_isr_table[irq] → 调用 ISR
```

**2. 直接中断（CONFIG_GEN_IRQ_VECTOR_TABLE=n）**：
```
中断触发 → 直接跳转到 ISR（无额外开销）
```

## _isr_wrapper 实现

```asm
/* arch/arm/core/cortex_m/isr_wrapper.S */
SECTION_FUNC(TEXT, _isr_wrapper)
    /* 保存上下文（如果需要） */
    push {lr}

    /* 获取当前中断号 */
    mrs r0, IPSR
    sub r0, r0, #16        /* 减去系统异常偏移 */

    /* 查 ISR 表 */
    ldr r1, =_sw_isr_table
    lsl r2, r0, #3         /* 每个表项 8 字节 */
    add r1, r1, r2

    /* 加载 ISR 参数和函数指针 */
    ldm r1, {r0, r3}      /* r0=arg, r3=isr */

    /* 调用 ISR */
    blx r3

    /* 中断退出处理 */
    pop {lr}

    /* 检查是否需要重调度 */
    ldr r0, =_kernel
    ldr r1, [r0, #_kernel_offset_to_current]
    ldr r2, [r0, #_kernel_offset_to_ready_q_cache]
    cmp r1, r2
    beq no_reschedule

    /* 需要重调度：触发 PendSV */
    ldr r0, =SCB_ICSR
    ldr r1, =SCB_ICSR_PENDSV
    str r1, [r0]

no_reschedule:
    bx lr
```

## 中断嵌套

ARM Cortex-M 硬件支持中断嵌套（基于优先级）：

```
┌─────────────────────────────────────┐
│ Thread Mode (线程模式)               │
│   优先级最低                         │
├─────────────────────────────────────┤
│ IRQ_A (priority=5)                  │
│   │                                  │
│   │ [更高优先级中断到来]              │
│   v                                  │
│   IRQ_B (priority=2) ← 嵌套         │
│   │                                  │
│   │ [IRQ_B 完成]                     │
│   v                                  │
│   IRQ_A 继续                        │
│   │                                  │
│   │ [IRQ_A 完成]                     │
│   v                                  │
│ Thread Mode 恢复                    │
└─────────────────────────────────────┘
```

## 零延迟中断

```c
/* 不受内核锁影响的高优先级中断 */
IRQ_CONNECT(MY_IRQ, 0, my_isr, NULL, IRQ_ZERO_LATENCY);

/* 实现原理：使用 BASEPRI 而非 PRIMASK 关中断 */
/* irq_lock() 设置 BASEPRI = _IRQ_PRIO_OFFSET */
/* 零延迟中断的优先级 < _IRQ_PRIO_OFFSET，不受影响 */
```

## 编译运行

```bash
cd 22_irq_internals/irq_demo
west build -b qemu_cortex_m3
west build -t run
```
