# 第十五章：设备树详解

## 概述

设备树（DeviceTree）是 Zephyr 描述硬件的核心机制，源自 Linux 内核。

## 什么是设备树

设备树是一种**数据结构**，用于描述硬件的物理特性：

- 处理器信息
- 内存映射
- 外设寄存器地址
- 中断连接关系
- 时钟配置
- 引脚复用

## DTS 语法

### 基本结构

```dts
/dts-v1/;

/ {
    /* 根节点 */
    model = "My Board";
    compatible = "vendor,board-name";

    /* 子节点 */
    soc {
        /* SoC 级节点 */
        uart0: serial@40004400 {
            compatible = "st,stm32-uart";
            reg = <0x40004400 0x400>;
            clocks = <&rcc STM32_CLOCK_BUS_APB1 0x00020000>;
            interrupts = <38 0>;
            status = "okay";
            current-speed = <115200>;
        };
    };

    /* 别名 */
    aliases {
        led0 = &green_led;
    };

    /* 用户定义的 LED */
    leds {
        compatible = "gpio-leds";
        green_led: led_0 {
            gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
            label = "User LED";
        };
    };
};
```

### 关键语法元素

| 元素 | 说明 | 示例 |
|------|------|------|
| 节点 | 大括号包围的块 | `node_name { ... };` |
| 属性 | 键值对 | `reg = <0x40000000 0x400>;` |
| 标签(label) | 节点引用名 | `uart0: serial@40004400` |
| phandle | 节点引用 | `clocks = <&rcc ...>;` |
| compatible | 驱动匹配键 | `compatible = "st,stm32-uart";` |
| status | 启用/禁用 | `status = "okay";` |

## Overlay（覆盖文件）

应用可通过 `.overlay` 文件修改设备树，无需修改原始 DTS：

```dts
/* boards/nucleo_f411re.overlay */

/* 修改 UART 波特率 */
&usart2 {
    current-speed = <9600>;
};

/* 添加新设备节点 */
/ {
    my_sensor: sensor {
        compatible = "vendor,my-sensor";
        reg = <0x68>;
        bus = <&i2c1>;
    };
};

/* 禁用不需要的外设 */
&spi1 {
    status = "disabled";
};
```

## 设备树绑定（Bindings）

绑定文件定义了设备树节点的属性规范：

```yaml
# dts/bindings/sensor/vendor,my-sensor.yaml
description: My custom sensor

compatible: "vendor,my-sensor"

properties:
  reg:
    required: true
    type: int
    description: I2C slave address
  
  sample-rate:
    type: int
    default: 100
    description: Sample rate in Hz
```

## 设备树宏（C 代码中使用）

编译时，设备树被转换为 C 宏：

```c
/* 获取节点 */
#define MY_NODE DT_NODELABEL(uart0)
#define LED_NODE DT_ALIAS(led0)

/* 获取属性 */
DT_PROP(MY_NODE, current_speed)      /* 115200 */
DT_REG_ADDR(MY_NODE)                 /* 0x40004400 */
DT_REG_SIZE(MY_NODE)                 /* 0x400 */

/* 检查节点存在 */
#if DT_NODE_EXISTS(DT_NODELABEL(i2c1))
/* ... */
#endif

/* GPIO spec */
GPIO_DT_SPEC_GET(LED_NODE, gpios)

/* 遍历所有兼容节点 */
DT_FOREACH_STATUS_OKAY(st_stm32_uart, fn)
```

## 编译运行

```bash
cd 15_devicetree/overlay_demo
west build -b nucleo_f411re
# 查看生成的设备树：build/zephyr/zephyr.dts
```

## 常用设备树宏

| 宏 | 说明 |
|----|------|
| `DT_NODELABEL(label)` | 通过标签获取节点ID |
| `DT_ALIAS(alias)` | 通过别名获取节点ID |
| `DT_CHOSEN(name)` | 通过 chosen 获取节点 |
| `DT_PROP(node, prop)` | 获取属性值 |
| `DT_REG_ADDR(node)` | 获取寄存器基地址 |
| `DT_IRQ(node, idx, cell)` | 获取中断信息 |
| `DT_NODE_EXISTS(node)` | 节点是否存在 |
| `DT_NODE_HAS_STATUS(node, status)` | 检查状态 |
| `DEVICE_DT_GET(node)` | 获取设备指针 |
