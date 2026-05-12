# 第二十一章：内存管理实现

## 概述

Zephyr 提供多种内存管理机制：

1. **线程栈**：编译时分配的固定大小栈
2. **内核堆（k_heap）**：动态内存分配
3. **内存切片（Memory Slab）**：固定大小块的池
4. **系统堆**：`k_malloc`/`k_free`
5. **MPU（内存保护单元）**：硬件级内存隔离

## 线程栈分配

```c
/* 编译时分配 - 内核模式 */
K_KERNEL_STACK_DEFINE(my_stack, 1024);

/* 编译时分配 - 支持用户态 */
K_THREAD_STACK_DEFINE(my_stack, 1024);

/* 栈实际布局 */
┌─────────────────────┐ 高地址
│   栈溢出保护区       │  (MPU guard region)
├─────────────────────┤
│                     │
│   栈空间 (向下增长)  │
│                     │
├─────────────────────┤
│   栈底标记           │  (用于溢出检测)
└─────────────────────┘ 低地址
```

## 内核堆实现

### 数据结构

```c
struct k_heap {
    struct sys_heap heap;      /* 底层堆实现 */
    _wait_q_t wait_q;         /* 等待队列 */
    struct k_spinlock lock;   /* 自旋锁 */
};

/* sys_heap 使用 buddy system 变体 */
struct sys_heap {
    struct z_heap *heap;
};

struct z_heap {
    uint64_t chunk0_hdr_area;   /* 第一个 chunk 头 */
    uint32_t end_chunk;         /* 结束标记 */
    uint32_t avail_buckets;     /* 可用桶位图 */
    struct z_heap_bucket buckets[]; /* 空闲链表桶数组 */
};
```

### 分配算法

Zephyr 使用分桶首次适应（bucketed first-fit）算法：

```
分配请求 (size)
    │
    v
1. 计算所需 chunk 大小 (对齐到 CHUNK_UNIT)
2. 从对应大小的 bucket 查找空闲 chunk
3. 如果找到 → 分割（如果有剩余）→ 返回
4. 如果没有 → 从更大的 bucket 查找
5. 都没有 → 返回 NULL 或等待
```

## Memory Slab（内存切片）

固定大小内存池，O(1) 分配/释放：

```c
/* 结构 */
struct k_mem_slab {
    _wait_q_t wait_q;
    uint32_t num_blocks;      /* 总块数 */
    size_t block_size;         /* 每块大小 */
    uint32_t num_used;        /* 已用块数 */
    char *buffer;              /* 内存池起始 */
    char *free_list;           /* 空闲链表 */
};

/* 内存布局 */
┌────────┬────────┬────────┬────────┐
│ Block0 │ Block1 │ Block2 │ Block3 │  每块大小相同
└────────┴────────┴────────┴────────┘
    ↓         ↓         ↓
  free_list 链表串联空闲块
```

## MPU 保护

ARM Cortex-M MPU 用于：
- 栈溢出检测（guard region）
- 用户态/内核态内存隔离
- 外设访问控制

```c
/* MPU 区域配置示例 */
struct arm_mpu_region {
    const char *name;
    uint32_t base;     /* 区域基地址 */
    uint32_t attr;     /* 属性（权限、缓存） */
};

/* 线程栈保护 */
/* 在栈底设置不可访问的 MPU 区域 */
/* 如果栈溢出访问该区域 → MemManage Fault */
```

## 编译运行

```bash
cd 21_memory_internals/mem_demo
west build -b qemu_cortex_m3
west build -t run
```
