# 第十三章：项目架构总览

## 概述

本章深入介绍 Zephyr 的源码目录结构和模块化设计理念。

## Zephyr 源码目录结构

```
zephyr/
├── arch/             # 架构相关代码（ARM, x86, RISC-V...）
│   ├── arm/
│   │   ├── core/    # ARM 内核代码（上下文切换、异常处理）
│   │   └── soc/     # SoC 相关（时钟、电源）
│   ├── x86/
│   └── riscv/
├── boards/           # 板级支持包（BSP）
│   ├── arm/
│   │   ├── nucleo_f411re/
│   │   └── stm32f4_disco/
│   └── ...
├── drivers/          # 设备驱动
│   ├── gpio/
│   ├── i2c/
│   ├── spi/
│   ├── serial/
│   └── ...
├── dts/              # 设备树源文件和绑定
│   ├── arm/
│   ├── bindings/     # 设备树绑定规范
│   └── common/
├── include/          # 公共头文件
│   └── zephyr/
│       ├── kernel.h
│       ├── device.h
│       ├── drivers/
│       └── sys/
├── kernel/           # 内核核心实现
│   ├── sched.c       # 调度器
│   ├── thread.c      # 线程管理
│   ├── sem.c         # 信号量
│   ├── mutex.c       # 互斥锁
│   ├── msg_q.c       # 消息队列
│   └── ...
├── lib/              # 通用库（libc, posix 兼容层）
├── modules/          # 外部模块引用
├── samples/          # 示例代码
├── scripts/          # 构建脚本、工具
├── soc/              # SoC 级代码
│   └── arm/
│       └── st_stm32/
├── subsys/           # 子系统
│   ├── bluetooth/
│   ├── net/
│   ├── shell/
│   ├── logging/
│   ├── fs/
│   └── pm/
├── tests/            # 测试用例
├── CMakeLists.txt    # 顶级构建入口
├── Kconfig           # 顶级配置入口
└── west.yml          # West manifest（多仓管理）
```

## 核心架构分层

```
┌──────────────────────────────────────────────┐
│              Application (应用层)              │
├──────────────────────────────────────────────┤
│    Subsystems (子系统: Net, BT, Shell, FS)    │
├──────────────────────────────────────────────┤
│         OS Services (内核服务层)               │
│    Thread, Sched, IPC, Timer, Memory          │
├──────────────────────────────────────────────┤
│         Device Drivers (驱动层)               │
│    GPIO, UART, I2C, SPI, DMA, ...            │
├──────────────────────────────────────────────┤
│        HAL / SoC (硬件抽象层)                 │
│    STM32 HAL, Nordic HAL, ...                │
├──────────────────────────────────────────────┤
│    Architecture Port (架构移植层)             │
│    ARM Cortex-M, RISC-V, x86, ...           │
├──────────────────────────────────────────────┤
│           Hardware (硬件)                     │
└──────────────────────────────────────────────┘
```

## 应用项目结构

### 最小结构

```
my_app/
├── CMakeLists.txt    # 必须：构建配置
├── prj.conf          # 必须：Kconfig 配置
└── src/
    └── main.c        # 必须：应用源码
```

### 完整结构

```
my_app/
├── CMakeLists.txt
├── prj.conf                    # 默认配置
├── boards/
│   ├── nucleo_f411re.conf      # 板级特定配置
│   └── nucleo_f411re.overlay   # 板级设备树覆盖
├── dts/
│   └── bindings/               # 自定义设备树绑定
├── Kconfig                     # 自定义 Kconfig 选项
├── src/
│   ├── main.c
│   └── utils.c
├── include/
│   └── app_config.h
└── tests/                      # 测试代码
```

## 模块化设计原则

1. **一切可配置**：通过 Kconfig 控制编译内容
2. **设备树描述硬件**：硬件配置与代码分离
3. **驱动与应用解耦**：统一设备 API
4. **零开销抽象**：未使用的功能不参与编译

## 构建产物

```
build/
├── zephyr/
│   ├── zephyr.elf        # 可执行文件
│   ├── zephyr.bin        # 二进制固件
│   ├── zephyr.hex        # Intel HEX
│   ├── zephyr.map        # 链接映射
│   ├── zephyr.dts        # 最终设备树
│   ├── .config           # 最终 Kconfig 配置
│   └── include/
│       └── generated/    # 自动生成的头文件
│           ├── autoconf.h
│           └── devicetree_generated.h
└── CMakeCache.txt
```
