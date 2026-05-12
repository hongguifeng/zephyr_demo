# 第七章：GPIO 与设备模型

## 概述

Zephyr 使用统一的设备模型管理所有硬件。本章介绍：

- 设备模型基本概念
- 通过设备树获取设备引用
- GPIO 输入/输出操作
- GPIO 中断回调

## 设备模型

### 核心概念

```
设备树 (.dts) --> 编译时生成宏 --> device_get_binding() / DEVICE_DT_GET()
                                        |
                                    struct device *
                                        |
                              调用驱动 API (gpio_pin_set, etc.)
```

- **设备树（DeviceTree）**：描述硬件拓扑和配置
- **设备结构体**：`struct device` 是所有设备的统一接口
- **驱动 API**：每种设备类型有标准化的 API 接口

### 获取设备

```c
/* 方式1：通过设备树节点获取（推荐） */
const struct device *gpio = DEVICE_DT_GET(DT_NODELABEL(gpioa));

/* 方式2：通过别名 */
#define LED_NODE DT_ALIAS(led0)
const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);
```

## GPIO 操作

### 基本流程

1. 获取 GPIO 设备引用
2. 配置引脚方向（输入/输出）
3. 读取或设置引脚电平
4. （可选）注册中断回调

## 编译运行

```bash
# GPIO 基础示例（QEMU 上模拟）
cd 07_gpio_device/gpio_basic
west build -b qemu_cortex_m3
west build -t run

# LED 闪烁（STM32 硬件）
cd 07_gpio_device/blinky
west build -b nucleo_f411re
west flash
```

## 常用 API

| API | 说明 |
|-----|------|
| `DEVICE_DT_GET(node_id)` | 通过设备树节点获取设备 |
| `device_is_ready(dev)` | 检查设备是否就绪 |
| `gpio_pin_configure_dt(&spec, flags)` | 配置 GPIO 引脚 |
| `gpio_pin_set_dt(&spec, value)` | 设置输出电平 |
| `gpio_pin_get_dt(&spec)` | 读取引脚电平 |
| `gpio_pin_toggle_dt(&spec)` | 翻转输出 |
| `gpio_pin_interrupt_configure_dt(&spec, flags)` | 配置中断 |
| `gpio_init_callback(&cb, handler, pin_mask)` | 初始化回调 |
| `gpio_add_callback(dev, &cb)` | 注册回调 |
