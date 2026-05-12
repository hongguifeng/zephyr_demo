# 第二十三章：系统调用实现

## 概述

Zephyr 支持用户态/内核态隔离。系统调用（syscall）是用户态线程访问内核服务的唯一途径。

## 用户态架构

```
┌─────────────────────────────────┐
│     用户态线程 (User Mode)       │
│  - 受限内存访问（MPU 保护）      │
│  - 不能直接调用内核函数          │
│  - 通过 syscall 访问内核服务     │
├─────────────────────────────────┤
│         SVC 异常 (软中断)        │
│  - ARM: SVC #0 指令触发          │
│  - 切换到特权模式               │
├─────────────────────────────────┤
│     内核态 (Privileged Mode)     │
│  - 验证参数（防御性编程）        │
│  - 执行实际操作                  │
│  - 返回结果                      │
└─────────────────────────────────┘
```

## Syscall 定义机制

### 1. 声明系统调用

```c
/* include/zephyr/kernel.h */
/**
 * @brief Take a semaphore
 */
__syscall int k_sem_take(struct k_sem *sem, k_timeout_t timeout);
```

`__syscall` 宏标记该函数为系统调用。

### 2. 构建时代码生成

```bash
# 构建时脚本扫描所有 __syscall 声明
scripts/build/gen_syscalls.py
    │
    v
生成:
  - syscall_dispatch.c    (调用分发表)
  - syscall_list.h        (syscall ID 枚举)
  - syscall_stubs.h       (用户态存根)
```

### 3. 生成的用户态存根

```c
/* 自动生成 - 用户态调用路径 */
static inline int z_impl_k_sem_take(struct k_sem *sem, k_timeout_t timeout);

/* 用户态存根 */
int k_sem_take(struct k_sem *sem, k_timeout_t timeout)
{
    if (_is_user_context()) {
        /* 用户态：通过 SVC 陷入内核 */
        return (int)arch_syscall_invoke2(
            (uintptr_t)sem,
            (uintptr_t)timeout.ticks,
            K_SYSCALL_K_SEM_TAKE);
    } else {
        /* 内核态：直接调用实现 */
        return z_impl_k_sem_take(sem, timeout);
    }
}
```

### 4. 内核态验证函数

```c
/* 开发者编写的验证包装 */
int z_vrfy_k_sem_take(struct k_sem *sem, k_timeout_t timeout)
{
    /* 验证指针合法性 */
    Z_OOPS(Z_SYSCALL_OBJ(sem, K_OBJ_SEM));

    /* 验证通过，调用真实实现 */
    return z_impl_k_sem_take(sem, timeout);
}
```

### 5. 真实实现

```c
/* kernel/sem.c */
int z_impl_k_sem_take(struct k_sem *sem, k_timeout_t timeout)
{
    /* 实际的信号量获取逻辑 */
    ...
}
```

## ARM Cortex-M SVC 机制

```asm
/* 用户态触发 syscall */
arch_syscall_invoke2:
    /* r0=arg1, r1=arg2, r6=syscall_id */
    mov r6, r2          /* syscall ID */
    svc #0              /* 触发 SVC 异常 */
    /* 返回值在 r0 中 */
    bx lr

/* SVC Handler */
z_arm_svc:
    /* 获取 syscall ID */
    mrs r0, PSP
    ldr r6, [r0, #24]  /* 从栈帧获取调用前 PC */
    ldrb r6, [r6, #-2] /* 读取 SVC 编号 */

    /* 查表调用验证函数 */
    ldr r1, =_k_syscall_table
    ldr r1, [r1, r6, lsl #2]
    blx r1

    /* 将返回值写回用户栈帧 */
    str r0, [sp, #0]    /* 写入 r0 位置 */

    /* 返回用户态 */
    bx lr
```

## 内核对象验证

```c
/* 内核跟踪所有对象，防止用户伪造 */
struct z_object {
    char *name;
    uint8_t type;         /* K_OBJ_SEM, K_OBJ_MUTEX, etc. */
    uint8_t flags;
    /* 权限位图 */
    sys_bitfield_t perms[CONFIG_MAX_THREAD_BYTES];
};

/* 验证宏 */
#define Z_SYSCALL_OBJ(ptr, type) \
    Z_SYSCALL_IS_OBJ(ptr, type, _OBJ_INIT_TRUE)
```

## 编译运行

```bash
cd 23_syscall_internals/userspace_demo
west build -b qemu_cortex_m3
west build -t run
```

**注意**：用户态需要 MPU 硬件支持和特定配置。
QEMU cortex-m3 对用户态支持有限。
