# 第九章：I2C 与 SPI

## 概述

I2C 和 SPI 是嵌入式系统中最常用的外设总线。本章介绍 Zephyr 下的总线通信 API。

## I2C

### 特点
- 两线制（SCL + SDA）
- 支持多主多从
- 速率：标准 100kHz / 快速 400kHz / 高速 3.4MHz
- 7位或10位地址

### Zephyr I2C API

```c
/* 写数据到从设备 */
i2c_write(dev, buf, len, slave_addr);

/* 从从设备读数据 */
i2c_read(dev, buf, len, slave_addr);

/* 写后读（常见操作：先写寄存器地址，再读数据） */
i2c_write_read(dev, slave_addr, wr_buf, wr_len, rd_buf, rd_len);

/* 突发读写（直接操作寄存器） */
i2c_reg_read_byte(dev, slave_addr, reg_addr, &value);
i2c_reg_write_byte(dev, slave_addr, reg_addr, value);
```

## SPI

### 特点
- 四线制（MOSI + MISO + SCK + CS）
- 全双工通信
- 主从模式
- 可配置时钟极性和相位（CPOL/CPHA）

### Zephyr SPI API

```c
/* SPI 配置 */
struct spi_config cfg = {
    .frequency = 1000000,  /* 1MHz */
    .operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB,
    .slave = 0,
    .cs = &cs_ctrl,
};

/* 收发数据 */
spi_transceive(dev, &cfg, &tx_bufs, &rx_bufs);
spi_write(dev, &cfg, &tx_bufs);
spi_read(dev, &cfg, &rx_bufs);
```

## 编译运行

```bash
# I2C 示例（需要硬件支持）
cd 09_i2c_spi/i2c_scan
west build -b nucleo_f411re
west flash

# SPI 示例（需要硬件支持）
cd 09_i2c_spi/spi_basic
west build -b nucleo_f411re
west flash
```

**注意**：I2C/SPI 示例需要实际硬件连接，QEMU 下不支持。
以下代码可在有外设连接的 STM32 板上运行。
