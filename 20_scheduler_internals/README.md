# 第二十章：线程调度器实现

## 概述

深入分析 Zephyr 调度器的内部实现。

## 核心数据结构

### 就绪队列

```c
/* kernel/include/ksched.h */
struct _ready_q {
    /* 位图：标记哪些优先级有就绪线程 */
    sys_dlist_t runq;       /* 就绪队列（双向链表或红黑树） */

    /* 当前运行线程的缓存 */
    struct k_thread *cache;
};
```

Zephyr 支持两种就绪队列实现：
1. **简单链表**（默认）：`CONFIG_SCHED_DUMB` - O(n) 查找
2. **红黑树**：`CONFIG_SCHED_SCALABLE` - O(log n) 查找
3. **多队列**：`CONFIG_SCHED_MULTIQ` - O(1) 查找（位图索引）

### 线程控制块

```c
struct k_thread {
    /* 架构相关的上下文（寄存器保存区） */
    struct _thread_arch arch;

    /* 调度相关 */
    struct _thread_base base;  /* 优先级、状态、超时 */

    /* 栈信息 */
    char *stack_info.start;
    size_t stack_info.size;

    /* 入口函数 */
    k_thread_entry_t entry;
    void *p1, *p2, *p3;

    /* 用于等待队列的链表节点 */
    sys_dnode_t base.qnode_dlist;
};

struct _thread_base {
    sys_dnode_t qnode_dlist;     /* 队列节点 */
    int prio;                    /* 优先级 */
    uint8_t sched_locked;        /* 调度锁计数 */
    uint8_t thread_state;        /* 线程状态标志 */
    union {
        int32_t slice_ticks;     /* 剩余时间片 */
    };
};
```

## 调度决策

### z_get_next_ready_thread()

选择下一个应运行的线程：

```c
struct k_thread *z_get_next_ready_thread(void)
{
    /* 从就绪队列中取优先级最高（数值最小）的线程 */
    struct k_thread *thread = _priq_run_best(&_kernel.ready_q.runq);

    /* 缓存结果 */
    _kernel.ready_q.cache = thread;

    return thread;
}
```

### 调度触发点

调度器被调用的时机：
1. `k_yield()` - 主动让出
2. `k_sleep()` / `k_sem_take()` 等阻塞调用
3. 时间片到期（Tick 中断）
4. 高优先级线程就绪（如 `k_sem_give()` 唤醒高优先级等待者）
5. 中断退出时（ISR 中操作可能改变就绪状态）

## 上下文切换

### ARM Cortex-M 上下文切换

```
线程 A 运行
    │
    │ [触发 PendSV 异常]
    v
PendSV_Handler:
    │
    ├── 保存线程 A 上下文
    │   - 硬件自动压栈: R0-R3, R12, LR, PC, xPSR
    │   - 软件手动压栈: R4-R11 (+ FPU regs if needed)
    │   - 保存 PSP 到 thread->arch.sp
    │
    ├── 调用调度器
    │   - z_get_next_ready_thread() → 线程 B
    │   - 更新 _kernel.current = thread_B
    │
    └── 恢复线程 B 上下文
        - 从 thread->arch.sp 恢复 PSP
        - 弹出 R4-R11
        - 异常返回（硬件自动恢复 R0-R3 等）
        - 线程 B 继续执行
```

### 关键代码

文件：`arch/arm/core/cortex_m/swap.c` / `swap_helper.S`

```asm
/* PendSV 异常处理 - 上下文切换 */
SECTION_FUNC(TEXT, z_arm_pendsv)
    /* 获取当前 PSP */
    mrs r0, PSP

    /* 保存 callee-saved 寄存器 */
    stmdb r0!, {r4-r11}

    /* 保存 PSP 到当前线程 TCB */
    ldr r1, =_kernel
    ldr r2, [r1, #_kernel_offset_to_current]
    str r0, [r2, #_thread_offset_to_sp]

    /* 选择下一个线程 */
    bl z_get_next_ready_thread
    /* r0 = 新线程指针 */

    /* 更新 current */
    ldr r1, =_kernel
    str r0, [r1, #_kernel_offset_to_current]

    /* 恢复新线程的 PSP */
    ldr r0, [r0, #_thread_offset_to_sp]
    ldmia r0!, {r4-r11}
    msr PSP, r0

    /* 返回（使用 EXC_RETURN 切换栈） */
    bx lr
```

## 时间片轮转实现

```c
/* sys_clock_tick_handler 中 */
void z_time_slice(int ticks)
{
    struct k_thread *curr = _current;

    if (/* 当前线程是抢占式的 && 同优先级有其他就绪线程 */) {
        curr->base.slice_ticks -= ticks;

        if (curr->base.slice_ticks <= 0) {
            /* 时间片用完，移到队尾 */
            curr->base.slice_ticks = CONFIG_TIMESLICE_SIZE;
            z_move_thread_to_end_of_prio_q(curr);
            /* 触发重调度 */
        }
    }
}
```

## 编译运行

```bash
cd 20_scheduler_internals/sched_trace
west build -b qemu_cortex_m3
west build -t run
```
