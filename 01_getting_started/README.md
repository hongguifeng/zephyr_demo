# 第一章：环境搭建与第一个应用

## 概述

本章介绍如何搭建 Zephyr 开发环境，并创建第一个 "Hello World" 应用程序。

## 已验证环境

以下步骤已在 2026-05-08 的 Linux 环境验证：

- Zephyr main 分支（运行输出版本 4.4.99）
- west 1.5.0
- Zephyr SDK 1.0.0
- CMake 3.28.3
- Ninja 1.11.1
- QEMU 8.2.2

本章后续命令默认在教程仓库根目录 `zephyr_demo/` 下执行，推荐将 Zephyr 工作区和 SDK 都放在当前项目根目录，避免散落到 `~` 目录或污染系统 Python。

推荐目录布局：

```text
zephyr_demo/
├── .venv/
├── zephyrproject/
│   └── zephyr/
├── zephyr-sdk-1.0.0/
├── 01_getting_started/
├── 02_threads/
└── ...
```

## Zephyr 简介

Zephyr 是 Linux 基金会托管的开源实时操作系统（RTOS），主要特点：

- **多架构支持**：ARM、x86、RISC-V、ARC、Xtensa 等
- **丰富的功能**：线程、同步、网络协议栈、蓝牙、文件系统等
- **高度可配置**：通过 Kconfig 精确裁剪
- **现代构建系统**：CMake + West + DeviceTree
- **安全特性**：MPU 支持、用户态/内核态隔离
- **活跃社区**：持续更新，生态完善

与传统 RTOS（FreeRTOS、RT-Thread）相比，Zephyr 的构建系统更为复杂，但功能覆盖面更广，适合中大型嵌入式项目。

## 环境搭建

### 1. 系统依赖（Ubuntu）

```bash
sudo apt update
sudo apt install --no-install-recommends \
    git cmake ninja-build gperf \
    ccache dfu-util device-tree-compiler wget \
    python3-dev python3-pip python3-setuptools python3-tk \
    python3-wheel xz-utils file make gcc gcc-multilib \
    g++-multilib libsdl2-dev libmagic1 \
    qemu-system-arm
```

### 2. 创建项目内虚拟环境并安装 West

```bash
cd /path/to/zephyr_demo
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install west
```

这样可以避免使用 `--break-system-packages`，也不会把 Zephyr 相关 Python 包装进系统环境。

后续命令默认在已激活 `.venv` 的 shell 中执行。新开终端后，先执行：

```bash
cd /path/to/zephyr_demo
source .venv/bin/activate
```

### 3. 获取 Zephyr 源码

```bash
cd /path/to/zephyr_demo
source .venv/bin/activate
west init zephyrproject
cd zephyrproject
west update
cd ..
```

### 4. 安装 Python 依赖

```bash
cd /path/to/zephyr_demo
source .venv/bin/activate
python -m pip install -r zephyrproject/zephyr/scripts/requirements.txt
```

### 5. 安装 Zephyr SDK

```bash
cd /path/to/zephyr_demo
source .venv/bin/activate
cd zephyrproject/zephyr
west sdk install --version 1.0.0 \
    --install-dir ../../zephyr-sdk-1.0.0 \
    --gnu-toolchains arm-zephyr-eabi
cd ../..
```

当前 Zephyr 4.4 主线要求 Zephyr SDK 1.0.0 或更新版本。这里将 SDK 安装到项目根目录下的 `zephyr-sdk-1.0.0/`，并只安装本教程所需的 `arm-zephyr-eabi` 工具链；host tools 默认会一并安装，足够覆盖本教程验证过的 `qemu_cortex_m3` 和 `nucleo_f411re`。

### 6. 进入项目环境

```bash
cd /path/to/zephyr_demo
source .venv/bin/activate
export ZEPHYR_BASE=$PWD/zephyrproject/zephyr
export ZEPHYR_SDK_INSTALL_DIR=$PWD/zephyr-sdk-1.0.0
source $ZEPHYR_BASE/zephyr-env.sh
```

推荐把这几行保存为项目根目录下的 `env.sh` 或 `scripts/enter-env.sh`，按需 `source`，而不是写入全局 `~/.bashrc`。

## 验证环境

```bash
west --version
cmake --version
qemu-system-arm --version
west sdk list
echo $ZEPHYR_BASE
echo $ZEPHYR_SDK_INSTALL_DIR
```

## Hello World 示例

### 项目结构

```
hello_world/
├── CMakeLists.txt
├── prj.conf
└── src/
    └── main.c
```

这是 Zephyr 应用程序的最小结构：
- `CMakeLists.txt`：构建配置
- `prj.conf`：Kconfig 配置选项
- `src/main.c`：应用源码

### 编译与运行

先执行上一节的“进入项目环境”命令，再运行：

```bash
cd 01_getting_started/hello_world
west build -b qemu_cortex_m3
west build -t run
```

预期输出：
```
*** Booting Zephyr OS build v4.4.x-... ***
Hello World! qemu_cortex_m3
Thread ID: 0x20000xxx
Zephyr version: 4.4.99
```

实际版本号和 git 哈希会随你检出的 Zephyr 提交变化。

按 `Ctrl+A` 然后 `X` 退出 QEMU。

### 在 STM32 上运行

同样先确保当前 shell 已进入项目环境：

```bash
west build -b nucleo_f411re
west flash
```

通过串口工具（如 minicom）查看输出：
```bash
minicom -D /dev/ttyACM0 -b 115200
```

## 关键概念

### West 工作流

```
west build -b <board>     # 编译
west build -t run         # 运行（QEMU）
west flash                # 烧录（硬件）
west debug                # 调试
west build -t menuconfig  # 配置
```

### CMakeLists.txt 解析

```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_world)
target_sources(app PRIVATE src/main.c)
```

- `find_package(Zephyr)` 引入整个 Zephyr 构建系统
- `project()` 定义项目名
- `target_sources(app ...)` 向应用目标添加源文件

### prj.conf 说明

Kconfig 配置文件，覆盖默认内核配置：

```
CONFIG_PRINTK=y        # 启用 printk
CONFIG_LOG=n           # 暂不启用日志子系统
```

## 下一步

完成环境搭建后，下一章将深入线程创建与调度机制。
