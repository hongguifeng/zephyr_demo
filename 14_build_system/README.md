# 第十四章：构建系统详解

## 概述

Zephyr 的构建系统由三部分组成：

1. **CMake**：核心构建工具，管理编译流程
2. **West**：Zephyr 的元工具，管理多仓库和构建命令
3. **Kconfig**：内核配置系统（源自 Linux）

## 构建流程

```
west build -b <board>
      │
      v
┌─────────────────────────────────────────────────┐
│ 1. CMake 配置阶段                                │
│    - 解析 CMakeLists.txt                         │
│    - 处理设备树 (.dts + .overlay)                 │
│    - 解析 Kconfig (prj.conf + board.conf)        │
│    - 生成 autoconf.h, devicetree_generated.h     │
├─────────────────────────────────────────────────┤
│ 2. 编译阶段                                      │
│    - 编译内核源码                                 │
│    - 编译驱动                                     │
│    - 编译应用代码                                 │
├─────────────────────────────────────────────────┤
│ 3. 链接阶段                                      │
│    - 使用板级链接脚本                             │
│    - 生成 zephyr.elf / .bin / .hex              │
└─────────────────────────────────────────────────┘
```

## CMakeLists.txt 深入

### 应用 CMakeLists.txt

```cmake
# 最低版本要求
cmake_minimum_required(VERSION 3.20.0)

# 引入 Zephyr 构建系统（这一步做了大量工作）
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# 项目声明
project(my_app)

# 添加源文件
target_sources(app PRIVATE
    src/main.c
    src/module1.c
    src/module2.c
)

# 添加头文件搜索路径
target_include_directories(app PRIVATE include)

# 条件编译
if(CONFIG_MY_FEATURE)
    target_sources(app PRIVATE src/feature.c)
endif()
```

### find_package(Zephyr) 做了什么

1. 设置交叉编译工具链
2. 解析设备树并生成 C 宏
3. 运行 Kconfig 生成 `autoconf.h`
4. 添加内核和驱动的编译目标
5. 设置链接脚本
6. 定义 `app` 目标供应用使用

## 多配置管理

### 板级配置覆盖

```
my_app/
├── prj.conf                      # 默认配置
├── boards/
│   ├── nucleo_f411re.conf        # STM32F411 特定配置
│   ├── qemu_cortex_m3.conf       # QEMU 特定配置
│   └── nucleo_f411re.overlay     # STM32F411 设备树覆盖
```

配置合并顺序：
```
board defconfig → prj.conf → boards/<board>.conf
```

### 构建类型

```bash
# Debug 构建
west build -b nucleo_f411re -- -DCONF_FILE="prj.conf;debug.conf"

# Release 构建
west build -b nucleo_f411re -- -DCONF_FILE="prj.conf;release.conf"
```

## 示例：多配置项目

以下示例演示如何组织一个支持多板卡的项目。

## 编译运行

```bash
cd 14_build_system/multi_board
west build -b qemu_cortex_m3
west build -t run

# 切换板卡（需先清理）
west build -b nucleo_f411re -p
```

## 有用的构建命令

```bash
# 重新配置（清理后构建）
west build -b <board> -p

# 查看最终配置
west build -t menuconfig

# 生成编译数据库（供 IDE 使用）
west build -- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# 查看内存使用
west build -t ram_report
west build -t rom_report

# 仅运行 CMake 配置
west build --cmake-only
```
