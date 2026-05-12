# 第三章：同步原语

## 概述

多线程环境中，线程间的同步与互斥是核心问题。Zephyr 提供了丰富的同步原语：

- **信号量（Semaphore）**：计数型同步，用于资源计数和事件通知
- **互斥锁（Mutex）**：二值锁，支持优先级继承，用于互斥访问
- **条件变量（Condvar）**：等待特定条件成立

## 信号量

### 基本概念

信号量是一个无符号计数器：
- `k_sem_give()`：计数+1（释放）
- `k_sem_take()`：计数-1（获取），若计数为0则阻塞

### 使用场景

1. **事件通知**：一个线程产生事件，另一个线程等待事件
2. **资源计数**：管理有限数量的资源（如缓冲池）
3. **生产者-消费者**：协调数据生产和消费的速率

## 互斥锁

### 基本概念

互斥锁是二值信号量的增强版：
- 支持**优先级继承**：防止优先级反转
- 支持**重入**：同一线程可多次加锁
- **不可在 ISR 中使用**

### 优先级继承

当高优先级线程等待低优先级线程持有的互斥锁时，低优先级线程临时提升到高优先级，避免中间优先级线程阻塞高优先级线程。

## 条件变量

### 基本概念

条件变量允许线程在互斥锁保护下等待特定条件：
- `k_condvar_wait()`：原子释放互斥锁并等待
- `k_condvar_signal()`：唤醒一个等待线程
- `k_condvar_broadcast()`：唤醒所有等待线程

## 编译运行

```bash
# 信号量示例
cd 03_synchronization/semaphore
west build -b qemu_cortex_m3
west build -t run

# 互斥锁示例
cd 03_synchronization/mutex
west build -b qemu_cortex_m3
west build -t run

# 条件变量示例
cd 03_synchronization/condvar
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

### 信号量
| API | 说明 |
|-----|------|
| `K_SEM_DEFINE(sem, init, limit)` | 静态定义信号量 |
| `k_sem_init(&sem, init, limit)` | 动态初始化信号量 |
| `k_sem_take(&sem, timeout)` | 获取信号量 |
| `k_sem_give(&sem)` | 释放信号量 |
| `k_sem_count_get(&sem)` | 获取当前计数 |
| `k_sem_reset(&sem)` | 重置计数为0 |

### 互斥锁
| API | 说明 |
|-----|------|
| `K_MUTEX_DEFINE(mutex)` | 静态定义互斥锁 |
| `k_mutex_init(&mutex)` | 动态初始化互斥锁 |
| `k_mutex_lock(&mutex, timeout)` | 加锁 |
| `k_mutex_unlock(&mutex)` | 解锁 |

### 条件变量
| API | 说明 |
|-----|------|
| `K_CONDVAR_DEFINE(condvar)` | 静态定义条件变量 |
| `k_condvar_init(&condvar)` | 动态初始化 |
| `k_condvar_wait(&condvar, &mutex, timeout)` | 等待条件 |
| `k_condvar_signal(&condvar)` | 唤醒一个 |
| `k_condvar_broadcast(&condvar)` | 唤醒所有 |

## 选择指南

| 场景 | 推荐原语 |
|------|----------|
| ISR 通知线程 | 信号量 |
| 保护共享资源 | 互斥锁 |
| 资源池计数 | 信号量(初始值=资源数) |
| 等待复杂条件 | 条件变量+互斥锁 |
| 生产者-消费者 | 信号量对(empty+full) |

## 下一步

下一章介绍数据传递机制：消息队列、FIFO、管道。
