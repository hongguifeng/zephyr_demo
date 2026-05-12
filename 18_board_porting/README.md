# 第十八章：板级适配

## 概述

将 Zephyr 移植到新板卡需要：

1. 创建板级目录结构
2. 编写设备树描述硬件
3. 编写 defconfig 配置默认选项
4. （可选）提供板级初始化代码

## 板级目录结构

```
boards/arm/my_board/
├── my_board_defconfig    # 默认 Kconfig 配置
├── my_board.dts          # 设备树源文件
├── my_board.yaml         # 板卡元数据
├── board.cmake           # CMake 配置（烧录工具等）
├── Kconfig.board         # 板卡 Kconfig 选项
├── Kconfig.defconfig     # 默认配置
├── pinmux.c              # 引脚复用配置（可选）
└── doc/
    └── index.rst         # 文档
```

## 详细步骤

### 1. 板卡元数据 (my_board.yaml)

```yaml
identifier: my_board
name: My Custom Board
type: mcu
arch: arm
toolchain:
  - zephyr
  - gnuarmemb
supported:
  - gpio
  - i2c
  - spi
  - uart
```

### 2. 设备树 (my_board.dts)

```dts
/dts-v1/;
#include <st/f4/stm32f411Xe.dtsi>
#include <st/f4/stm32f411r(c-e)tx-pinctrl.dtsi>

/ {
    model = "My Custom STM32F411 Board";
    compatible = "mycompany,my-board";

    chosen {
        zephyr,console = &usart2;
        zephyr,shell-uart = &usart2;
        zephyr,sram = &sram0;
        zephyr,flash = &flash0;
    };

    leds {
        compatible = "gpio-leds";
        led0: led_0 {
            gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
            label = "Green LED";
        };
    };

    buttons {
        compatible = "gpio-keys";
        button0: button_0 {
            gpios = <&gpioc 13 (GPIO_PULL_UP | GPIO_ACTIVE_LOW)>;
            label = "User Button";
        };
    };

    aliases {
        led0 = &led0;
        sw0 = &button0;
    };
};

&clk_hse {
    clock-frequency = <DT_FREQ_M(8)>;
    status = "okay";
};

&pll {
    div-m = <8>;
    mul-n = <192>;
    div-p = <2>;
    div-q = <4>;
    clocks = <&clk_hse>;
    status = "okay";
};

&rcc {
    clocks = <&pll>;
    clock-frequency = <DT_FREQ_M(96)>;
    ahb-prescaler = <1>;
    apb1-prescaler = <2>;
    apb2-prescaler = <1>;
};

&usart2 {
    pinctrl-0 = <&usart2_tx_pa2 &usart2_rx_pa3>;
    pinctrl-names = "default";
    current-speed = <115200>;
    status = "okay";
};

&i2c1 {
    pinctrl-0 = <&i2c1_scl_pb8 &i2c1_sda_pb9>;
    pinctrl-names = "default";
    status = "okay";
    clock-frequency = <I2C_BITRATE_FAST>;
};

&spi1 {
    pinctrl-0 = <&spi1_sck_pa5 &spi1_miso_pa6 &spi1_mosi_pa7>;
    pinctrl-names = "default";
    status = "okay";
};
```

### 3. 默认配置 (my_board_defconfig)

```
# Architecture
CONFIG_SOC_SERIES_STM32F4X=y
CONFIG_SOC_STM32F411XE=y

# Board
CONFIG_BOARD_MY_BOARD=y

# Clock
CONFIG_CLOCK_CONTROL=y
CONFIG_CLOCK_STM32_HSE_CLOCK=8000000
CONFIG_CLOCK_STM32_SYSCLK_SRC_PLL=y

# Console
CONFIG_SERIAL=y
CONFIG_CONSOLE=y
CONFIG_UART_CONSOLE=y

# GPIO
CONFIG_GPIO=y

# MPU
CONFIG_ARM_MPU=y
CONFIG_HW_STACK_PROTECTION=y
```

### 4. Kconfig.board

```kconfig
config BOARD_MY_BOARD
    bool "My Custom Board"
    depends on SOC_STM32F411XE
    select HAS_SEGGER_RTT if ZEPHYR_SEGGER_MODULE
```

### 5. board.cmake

```cmake
board_runner_args(jlink "--device=STM32F411RE" "--speed=4000")
board_runner_args(openocd --target-handle=_CHIPNAME)

include(${ZEPHYR_BASE}/boards/common/openocd.board.cmake)
include(${ZEPHYR_BASE}/boards/common/jlink.board.cmake)
```

## 验证板级支持

```bash
# 编译测试
west build -b my_board samples/hello_world

# 运行所有平台测试
west twister -p my_board -T tests/kernel/
```

## 快速开始：基于已有板卡修改

最快的方式是复制一个相似的板卡目录并修改：

```bash
cp -r $ZEPHYR_BASE/boards/arm/nucleo_f411re boards/arm/my_board
# 然后修改文件名和内容
```

## 注意事项

1. 设备树节点的 `compatible` 必须与驱动绑定文件匹配
2. 时钟配置是最容易出错的部分，需仔细计算
3. 引脚复用需要参考 SoC 的 pinctrl 定义
4. 建议先确保 UART 控制台工作，再调试其他外设
