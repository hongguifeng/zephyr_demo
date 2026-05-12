# 第八章：串口通信

## 概述

UART 是嵌入式最基础的通信接口。Zephyr 提供三种 UART 使用模式：

1. **轮询模式（Polling）**：最简单，逐字节收发
2. **中断驱动模式（Interrupt-driven）**：高效，适合实时通信
3. **异步模式（Async）**：基于 DMA，最高效，适合大数据量

## 模式对比

| 模式 | CPU占用 | 实时性 | 适用场景 |
|------|---------|--------|----------|
| 轮询 | 高 | 低 | 调试、低速通信 |
| 中断 | 中 | 高 | 一般通信 |
| 异步 | 低 | 最高 | 高速/大数据量 |

## 编译运行

```bash
# 轮询模式
cd 08_uart/uart_polling
west build -b qemu_cortex_m3
west build -t run

# 中断模式
cd 08_uart/uart_interrupt
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

### 轮询模式
| API | 说明 |
|-----|------|
| `uart_poll_out(dev, ch)` | 发送一个字节 |
| `uart_poll_in(dev, &ch)` | 接收一个字节（非阻塞） |

### 中断模式
| API | 说明 |
|-----|------|
| `uart_irq_callback_set(dev, cb)` | 设置中断回调 |
| `uart_irq_rx_enable(dev)` | 使能接收中断 |
| `uart_irq_tx_enable(dev)` | 使能发送中断 |
| `uart_fifo_read(dev, buf, len)` | 读取接收FIFO |
| `uart_fifo_fill(dev, buf, len)` | 填充发送FIFO |
