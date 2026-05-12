# 第十九章：内核启动流程

## 概述

本章深入分析 Zephyr 从 CPU 复位到执行 `main()` 的完整启动过程。

## 启动流程总览

```
CPU Reset
    │
    v
1. 向量表 (vector_table.S)
    │  - 设置初始 SP (栈指针)
    │  - 跳转到 Reset_Handler
    v
2. Reset_Handler (reset.S / crt0.S)
    │  - 关中断
    │  - 初始化 .bss 段（清零）
    │  - 拷贝 .data 段（ROM -> RAM）
    │  - 设置 PSP（进程栈指针）
    │  - 配置 NVIC 优先级分组
    v
3. z_cstart() (kernel/init.c)
    │  - 早期硬件初始化
    │  - 初始化调度器数据结构
    │  - 初始化中断子系统
    │  - 创建 main 线程和 idle 线程
    │  - 执行 SYS_INIT 初始化函数
    │  - 设备驱动初始化
    v
4. z_thread_entry() → main()
    │  - 切换到 main 线程上下文
    │  - 执行应用 main() 函数
    v
5. idle 线程（main 退出后）
    │  - 系统进入空闲循环
    │  - 触发电源管理
    v
```

## 详细分析

### 阶段 1：向量表

文件：`arch/arm/core/cortex_m/vector_table.S`

```asm
_vector_table:
    .word z_main_stack + CONFIG_MAIN_STACK_SIZE  /* 初始 SP */
    .word z_arm_reset                             /* Reset handler */
    .word z_arm_nmi                               /* NMI */
    .word z_arm_hard_fault                        /* HardFault */
    .word z_arm_mpu_fault                         /* MemManage */
    .word z_arm_bus_fault                         /* BusFault */
    .word z_arm_usage_fault                       /* UsageFault */
    /* ... 其他异常和中断向量 ... */
```

ARM Cortex-M 上电后：
1. 从地址 0x00000000 读取初始 SP 值
2. 从地址 0x00000004 读取 Reset Handler 地址并跳转

### 阶段 2：Reset Handler

文件：`arch/arm/core/cortex_m/reset.S`

```asm
SECTION_FUNC(TEXT, z_arm_reset)
    /* 关闭中断 */
    cpsid i

    /* 清零 .bss 段 */
    ldr r0, =__bss_start
    ldr r1, =__bss_end
    movs r2, #0
bss_loop:
    cmp r0, r1
    bge bss_done
    str r2, [r0]
    adds r0, #4
    b bss_loop
bss_done:

    /* 拷贝 .data 段 (ROM → RAM) */
    ldr r0, =__data_ram_start
    ldr r1, =__data_rom_start
    ldr r2, =__data_ram_end
data_loop:
    cmp r0, r2
    bge data_done
    ldr r3, [r1]
    str r3, [r0]
    adds r0, #4
    adds r1, #4
    b data_loop
data_done:

    /* 跳转到 C 代码 */
    bl z_cstart
```

### 阶段 3：z_cstart()

文件：`kernel/init.c`

```c
FUNC_NORETURN void z_cstart(void)
{
    /* 1. 早期架构初始化 */
    z_early_arch_init();  /* 配置 MPU, FPU 等 */

    /* 2. 初始化内核对象 */
    z_sys_init_run_level(INIT_LEVEL_EARLY);

    /* 3. 初始化内核子系统 */
    z_kernel_init();  /* 调度器, 时钟 */

    /* 4. 按级别执行初始化函数 */
    z_sys_init_run_level(INIT_LEVEL_PRE_KERNEL_1);
    z_sys_init_run_level(INIT_LEVEL_PRE_KERNEL_2);

    /* 5. 创建系统线程 */
    // main 线程
    // idle 线程
    // (可选) 系统工作队列线程

    z_sys_init_run_level(INIT_LEVEL_POST_KERNEL);
    z_sys_init_run_level(INIT_LEVEL_APPLICATION);

    /* 6. 启动调度器（不再返回） */
    z_swap_unlocked();
}
```

### 初始化级别

```c
/* SYS_INIT 宏 - 注册初始化函数 */
SYS_INIT(my_init_fn, POST_KERNEL, 50);

/* 初始化级别（执行顺序） */
#define INIT_LEVEL_EARLY          0  /* 最早，中断未启用 */
#define INIT_LEVEL_PRE_KERNEL_1   1  /* 内核对象可用前 */
#define INIT_LEVEL_PRE_KERNEL_2   2  /* 内核对象可用前 */
#define INIT_LEVEL_POST_KERNEL    3  /* 内核已就绪 */
#define INIT_LEVEL_APPLICATION    4  /* 最后，应用级 */
```

### 阶段 4：main 线程启动

```c
/* main 线程入口 */
static void bg_thread_main(void *p1, void *p2, void *p3)
{
    /* 执行 APPLICATION 级初始化 */
    z_sys_init_run_level(INIT_LEVEL_APPLICATION);

    /* 调用应用 main() */
    extern int main(void);
    (void)main();

    /* main 返回后，线程自动终止 */
}
```

## 设备初始化顺序

设备驱动通过 `DEVICE_DT_DEFINE` 注册：

```c
/* 驱动注册宏 */
DEVICE_DT_DEFINE(DT_NODELABEL(uart0),
    uart_stm32_init,           /* init 函数 */
    NULL,                       /* PM 函数 */
    &uart0_data,               /* 运行时数据 */
    &uart0_config,             /* 只读配置 */
    PRE_KERNEL_1,              /* 初始化级别 */
    CONFIG_SERIAL_INIT_PRIORITY, /* 优先级（同级别内） */
    &uart_stm32_api);         /* 驱动 API */
```

## 编译运行

```bash
cd 19_kernel_boot/boot_trace
west build -b qemu_cortex_m3
west build -t run
```

## 调试启动过程

```bash
# 使用 GDB 断点调试
west debug
(gdb) break z_cstart
(gdb) break main
(gdb) continue
```
