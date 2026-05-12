# 第十六章：Kconfig 配置系统

## 概述

Kconfig 是 Zephyr 的内核配置系统（源自 Linux），用于：

- 选择编译哪些功能模块
- 配置模块参数（缓冲区大小、优先级等）
- 定义功能之间的依赖关系
- 实现零开销裁剪

## Kconfig 语法

### 基本配置项

```kconfig
# 布尔选项
config MY_FEATURE
    bool "Enable my feature"
    default y
    help
      This enables the awesome feature.

# 整数选项
config MY_BUFFER_SIZE
    int "Buffer size"
    default 256
    range 64 4096
    depends on MY_FEATURE

# 字符串选项
config MY_DEVICE_NAME
    string "Device name"
    default "my-device"

# 选择型（多选一）
choice MY_MODE
    prompt "Operation mode"
    default MY_MODE_NORMAL

config MY_MODE_NORMAL
    bool "Normal mode"

config MY_MODE_DEBUG
    bool "Debug mode"

endchoice
```

### 依赖关系

```kconfig
config ADVANCED_LOGGING
    bool "Advanced logging"
    depends on LOG          # 依赖 LOG 启用
    select LOG_BACKEND_UART  # 自动选中 UART 后端
    imply LOG_TIMESTAMP      # 建议开启时间戳（非强制）
```

### 条件默认值

```kconfig
config STACK_SIZE
    int "Thread stack size"
    default 2048 if SOC_SERIES_STM32F4X  # STM32F4 默认 2048
    default 1024                          # 其他默认 1024
```

## 配置优先级

从低到高（后面的覆盖前面的）：

```
1. Kconfig 中的 default 值
2. Board defconfig (boards/<board>/<board>_defconfig)
3. 应用 prj.conf
4. boards/<board>.conf (板级覆盖)
5. 命令行 -DCONFIG_XXX=y
```

## 自定义 Kconfig

在应用目录中创建 `Kconfig` 文件：

```kconfig
# my_app/Kconfig

mainmenu "My Application Configuration"

config APP_VERSION
    string "Application version"
    default "1.0.0"

config APP_SENSOR_POLL_INTERVAL
    int "Sensor poll interval (ms)"
    default 1000
    range 100 60000

config APP_ENABLE_DIAGNOSTICS
    bool "Enable diagnostics"
    default n
    help
      Enable runtime diagnostics and statistics.

source "Kconfig.zephyr"
```

## 在代码中使用

```c
/* autoconf.h 中自动生成 */
#define CONFIG_APP_SENSOR_POLL_INTERVAL 1000
#define CONFIG_APP_ENABLE_DIAGNOSTICS 1

/* C 代码中使用 */
#if IS_ENABLED(CONFIG_APP_ENABLE_DIAGNOSTICS)
    print_diagnostics();
#endif

k_msleep(CONFIG_APP_SENSOR_POLL_INTERVAL);
```

## 编译运行

```bash
cd 16_kconfig/kconfig_demo
west build -b qemu_cortex_m3

# 打开菜单配置界面
west build -t menuconfig

west build -t run
```

## 常用命令

```bash
# 图形化配置
west build -t menuconfig   # 终端 UI
west build -t guiconfig    # 图形 UI

# 查看配置差异
diff build/zephyr/.config prj.conf

# 搜索配置项
grep -r "CONFIG_GPIO" build/zephyr/.config
```
