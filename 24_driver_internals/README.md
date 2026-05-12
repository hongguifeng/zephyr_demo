# 第二十四章：驱动框架实现

## 概述

深入分析 Zephyr 设备驱动框架的实现机制。

## 驱动框架架构

```
┌──────────────────────────────────────────┐
│            应用代码                        │
│   gpio_pin_set_dt(&led, 1);              │
├──────────────────────────────────────────┤
│         通用驱动 API 层                    │
│   struct gpio_driver_api {                │
│       .pin_configure = ...,               │
│       .port_set_raw = ...,                │
│   };                                      │
├──────────────────────────────────────────┤
│         具体驱动实现                       │
│   gpio_stm32_configure()                  │
│   gpio_stm32_port_set_raw()              │
├──────────────────────────────────────────┤
│         硬件寄存器                         │
│   GPIOA->ODR = value;                    │
└──────────────────────────────────────────┘
```

## struct device 详解

```c
struct device {
    const char *name;                    /* 设备名称 */
    const void *config;                  /* 只读配置（编译时确定） */
    const void *api;                     /* 驱动 API 函数指针表 */
    struct device_state *state;          /* 运行时状态 */
    void *data;                          /* 运行时数据（可变） */
#if defined(CONFIG_DEVICE_DT_METADATA)
    const struct device_dt_metadata *dt_meta;
#endif
};
```

### config vs data

- **config**：存放在 Flash 中，编译时确定
  - 寄存器基地址、时钟配置、引脚配置
  - `const` 不可修改

- **data**：存放在 RAM 中，运行时可变
  - 回调列表、状态标志、缓冲区

## DEVICE_DT_DEFINE 宏展开

```c
/* 驱动注册 */
DEVICE_DT_DEFINE(DT_NODELABEL(gpioa),
    gpio_stm32_init,              /* init */
    NULL,                          /* pm */
    &gpio_stm32_data_a,           /* data */
    &gpio_stm32_config_a,         /* config */
    PRE_KERNEL_1,                  /* level */
    CONFIG_GPIO_INIT_PRIORITY,     /* priority */
    &gpio_stm32_driver_api);      /* api */

/* 展开为: */
static Z_DECL_ALIGN(struct device)   /* 设备实例 */
    __attribute__((section(".z_device_"  /* 放入特定段 */
    "PRE_KERNEL_1" "00" "50")))         /* 按级别和优先级排序 */
    DEVICE_NAME_GET(gpioa) = {
        .name = "gpioa",
        .config = &gpio_stm32_config_a,
        .api = &gpio_stm32_driver_api,
        .state = &Z_DEVICE_STATE_NAME(gpioa),
        .data = &gpio_stm32_data_a,
    };
```

## GPIO 驱动实现示例

### 驱动 API 定义

```c
/* include/zephyr/drivers/gpio.h */
typedef int (*gpio_pin_configure_t)(const struct device *port,
                                     gpio_pin_t pin,
                                     gpio_flags_t flags);
typedef int (*gpio_port_set_raw_t)(const struct device *port,
                                    gpio_port_pins_t pins);

__subsystem struct gpio_driver_api {
    gpio_pin_configure_t pin_configure;
    gpio_port_get_raw_t port_get_raw;
    gpio_port_set_masked_raw_t port_set_masked_raw;
    gpio_port_set_bits_raw_t port_set_bits_raw;
    gpio_port_clear_bits_raw_t port_clear_bits_raw;
    gpio_port_toggle_bits_t port_toggle_bits;
    gpio_pin_interrupt_configure_t pin_interrupt_configure;
    gpio_manage_callback_t manage_callback;
};
```

### STM32 GPIO 驱动

```c
/* drivers/gpio/gpio_stm32.c */

/* 配置数据（只读，每个 GPIO 端口一份） */
struct gpio_stm32_config {
    struct gpio_driver_config common;
    uint32_t reg;          /* GPIO 寄存器基地址 */
    uint32_t port;         /* 端口编号 */
    struct stm32_pclken pclken; /* 时钟使能 */
};

/* 运行时数据 */
struct gpio_stm32_data {
    struct gpio_driver_data common;
    sys_slist_t callbacks;  /* 中断回调链表 */
};

/* pin_configure 实现 */
static int gpio_stm32_configure(const struct device *dev,
                                 gpio_pin_t pin,
                                 gpio_flags_t flags)
{
    const struct gpio_stm32_config *cfg = dev->config;
    GPIO_TypeDef *gpio = (GPIO_TypeDef *)cfg->reg;

    /* 配置引脚方向 */
    if (flags & GPIO_OUTPUT) {
        /* 设置 MODER 为输出模式 */
        gpio->MODER &= ~(3U << (pin * 2));
        gpio->MODER |= (1U << (pin * 2));

        /* 设置初始输出值 */
        if (flags & GPIO_OUTPUT_INIT_HIGH) {
            gpio->BSRR = BIT(pin);
        } else if (flags & GPIO_OUTPUT_INIT_LOW) {
            gpio->BSRR = BIT(pin + 16);
        }
    } else if (flags & GPIO_INPUT) {
        gpio->MODER &= ~(3U << (pin * 2));  /* 输入模式 */

        /* 上下拉配置 */
        gpio->PUPDR &= ~(3U << (pin * 2));
        if (flags & GPIO_PULL_UP) {
            gpio->PUPDR |= (1U << (pin * 2));
        } else if (flags & GPIO_PULL_DOWN) {
            gpio->PUPDR |= (2U << (pin * 2));
        }
    }

    return 0;
}

/* API 表 */
static const struct gpio_driver_api gpio_stm32_driver_api = {
    .pin_configure = gpio_stm32_configure,
    .port_get_raw = gpio_stm32_port_get_raw,
    .port_set_masked_raw = gpio_stm32_port_set_masked_raw,
    .port_set_bits_raw = gpio_stm32_port_set_bits_raw,
    .port_clear_bits_raw = gpio_stm32_port_clear_bits_raw,
    .port_toggle_bits = gpio_stm32_port_toggle_bits,
    .pin_interrupt_configure = gpio_stm32_pin_interrupt_configure,
    .manage_callback = gpio_stm32_manage_callback,
};
```

## 应用调用 API 的内部路径

```c
/* 应用调用 */
gpio_pin_set_dt(&led, 1);

/* 展开为 */
static inline int gpio_pin_set(const struct device *port,
                                gpio_pin_t pin, int value)
{
    const struct gpio_driver_api *api =
        (const struct gpio_driver_api *)port->api;

    /* 调用驱动实现的函数指针 */
    return api->port_set_bits_raw(port, BIT(pin));
    /* → 最终调用 gpio_stm32_port_set_bits_raw() */
}
```

## 驱动初始化流程

```
z_cstart()
    │
    ├─ PRE_KERNEL_1 初始化
    │   ├─ 时钟驱动 init (priority 1)
    │   ├─ GPIO 驱动 init (priority 40)
    │   └─ UART 驱动 init (priority 50)
    │
    ├─ PRE_KERNEL_2 初始化
    │   ├─ I2C 驱动 init (priority 40)
    │   └─ SPI 驱动 init (priority 40)
    │
    └─ POST_KERNEL 初始化
        ├─ 传感器驱动 init (priority 50)
        └─ 网络接口 init (priority 80)
```

## 编写自定义驱动

简化步骤：
1. 定义设备树绑定 (YAML)
2. 定义 config 和 data 结构体
3. 实现 init 函数和 API 函数
4. 填写 API 表
5. 使用 DEVICE_DT_DEFINE 注册

## 编译运行

```bash
cd 24_driver_internals/driver_demo
west build -b qemu_cortex_m3
west build -t run
```
