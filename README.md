# Zephyr RTOS 深入教程

本教程面向有一定嵌入式开发基础但尚未接触过 Zephyr RTOS 的工程师，系统性地介绍 Zephyr 的使用、架构和内核原理。

## 教程结构

### 第一部分：基础使用篇

从环境搭建到各核心功能的实际使用，每章配有可运行的示例代码。

| 章节 | 主题 | 说明 |
|------|------|------|
| 01 | [环境搭建与第一个应用](01_getting_started/README.md) | 安装工具链、创建 Hello World |
| 02 | [线程与调度](02_threads/README.md) | 线程创建、优先级、时间片 |
| 03 | [同步原语](03_synchronization/README.md) | 信号量、互斥锁、条件变量 |
| 04 | [数据传递](04_data_passing/README.md) | 消息队列、FIFO、管道、邮箱 |
| 05 | [定时器与时间管理](05_timers/README.md) | 内核定时器、系统时钟、延时 |
| 06 | [中断处理](06_interrupts/README.md) | ISR 注册、中断锁、延迟处理 |
| 07 | [GPIO 与设备模型](07_gpio_device/README.md) | 设备树绑定、GPIO 驱动使用 |
| 08 | [串口通信](08_uart/README.md) | UART 轮询/中断/异步模式 |
| 09 | [I2C 与 SPI](09_i2c_spi/README.md) | 总线通信实践 |
| 10 | [Shell 子系统](10_shell/README.md) | 交互式命令行 |
| 11 | [日志系统](11_logging/README.md) | 多后端日志框架 |
| 12 | [电源管理](12_power_management/README.md) | 低功耗模式 |

### 第二部分：架构深入篇

深入理解 Zephyr 的项目组织和构建系统。

| 章节 | 主题 | 说明 |
|------|------|------|
| 13 | [项目架构总览](13_architecture/README.md) | 源码目录结构、模块划分 |
| 14 | [构建系统详解](14_build_system/README.md) | CMake + West + Kconfig |
| 15 | [设备树详解](15_devicetree/README.md) | DTS 语法、绑定、宏生成 |
| 16 | [Kconfig 配置系统](16_kconfig/README.md) | 配置项定义与依赖 |
| 17 | [West 工具详解](17_west/README.md) | 多仓管理、扩展命令 |
| 18 | [板级适配](18_board_porting/README.md) | 新板卡支持流程 |

### 第三部分：原理详解篇

深入内核源码，剖析关键机制的实现。

| 章节 | 主题 | 说明 |
|------|------|------|
| 19 | [内核启动流程](19_kernel_boot/README.md) | 从 Reset 到 main() |
| 20 | [线程调度器实现](20_scheduler_internals/README.md) | 就绪队列、上下文切换 |
| 21 | [内存管理实现](21_memory_internals/README.md) | 堆、内存池、MPU |
| 22 | [中断子系统实现](22_irq_internals/README.md) | 中断向量表、嵌套处理 |
| 23 | [系统调用实现](23_syscall_internals/README.md) | 用户态/内核态切换 |
| 24 | [驱动框架实现](24_driver_internals/README.md) | 设备初始化、驱动 API |

## 运行平台

- **QEMU**: `qemu_cortex_m3` (大部分示例默认平台)
- **STM32**: `nucleo_f411re` / `stm32f4_disco` (硬件相关示例)

## 前置要求

- 熟悉 C 语言编程
- 了解基本的 RTOS 概念（任务、中断、同步）
- 有 ARM Cortex-M 开发经验（非必须但有帮助）
- Linux 开发环境（Ubuntu 20.04+ 推荐）

## 快速开始

```bash
# 1. 安装 Zephyr SDK 和工具
# 参见 01_getting_started/README.md

# 2. 编译并运行第一个示例
cd /path/to/zephyr_demo
source .venv/bin/activate
export ZEPHYR_BASE=$PWD/zephyrproject/zephyr
export ZEPHYR_SDK_INSTALL_DIR=$PWD/zephyr-sdk-1.0.0
source $ZEPHYR_BASE/zephyr-env.sh

cd 01_getting_started/hello_world
west build -b qemu_cortex_m3
west build -t run
```

## 验证状态

本教程已于 2026-05-08 在 Linux 环境完成一次完整回归验证，验证基线如下：

- Zephyr main 分支，运行输出版本为 4.4.99
- west 1.5.0
- Zephyr SDK 1.0.0
- CMake 3.28.3
- QEMU 8.2.2

验证结论：

- 32/32 个示例编译通过
- 29/29 个 QEMU 示例成功启动并输出预期日志
- 3 个硬件相关示例在 `nucleo_f411re` 上完成编译验证：`07_gpio_device/blinky`、`09_i2c_spi/i2c_scan`、`09_i2c_spi/spi_basic`

详细结果见 [VERIFICATION.md](VERIFICATION.md)。
