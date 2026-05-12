# 第四章：数据传递

## 概述

Zephyr 提供多种线程间数据传递机制：

| 机制 | 特点 | 适用场景 |
|------|------|----------|
| FIFO | 链表队列，传递指针 | 动态大小消息 |
| LIFO | 后进先出栈 | 优先处理最新数据 |
| Message Queue | 固定大小消息拷贝 | 定长消息传递 |
| Mailbox | 同步消息+可选数据缓冲 | 大消息、需确认接收 |
| Pipe | 字节流传递 | 流式数据 |

## Message Queue（消息队列）

最常用的数据传递方式，特点：
- 固定大小的消息槽
- 支持 FIFO 顺序
- 发送/接收均可阻塞
- **数据拷贝**（非指针传递）

## FIFO

基于链表的队列，特点：
- 传递数据的**指针**（零拷贝）
- 数据首部必须预留 `void *` 空间供内核链表使用
- 适合可变大小的消息

## Pipe（管道）

字节流传递，特点：
- 无消息边界（纯字节流）
- 内部带环形缓冲区
- 类似 Unix pipe 语义

## 编译运行

```bash
# 消息队列
cd 04_data_passing/msgq
west build -b qemu_cortex_m3
west build -t run

# FIFO
cd 04_data_passing/fifo
west build -b qemu_cortex_m3
west build -t run

# 管道
cd 04_data_passing/pipe
west build -b qemu_cortex_m3
west build -t run
```
