/*
 * SPI 基础通信示例
 *
 * 演示 SPI 的配置和基本收发操作。
 * 本示例发送数据并读取返回，适用于 SPI 回环测试
 * 或读取 SPI Flash/传感器 ID。
 *
 * 目标板：nucleo_f411re (SPI1: PA5=SCK, PA6=MISO, PA7=MOSI)
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/spi.h>

#if DT_NODE_EXISTS(DT_NODELABEL(spi1))
#define SPI_NODE DT_NODELABEL(spi1)
#elif DT_NODE_EXISTS(DT_NODELABEL(spi0))
#define SPI_NODE DT_NODELABEL(spi0)
#else
#error "No SPI device found in devicetree"
#endif

int main(void)
{
	const struct device *spi_dev = DEVICE_DT_GET(SPI_NODE);

	printk("=== SPI 基础通信示例 ===\n");

	if (!device_is_ready(spi_dev)) {
		printk("错误: SPI 设备 %s 未就绪\n", spi_dev->name);
		return -1;
	}
	printk("SPI 设备: %s 已就绪\n", spi_dev->name);

	/* SPI 配置 */
	struct spi_config spi_cfg = {
		.frequency = 1000000U,  /* 1 MHz */
		.operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB |
			     SPI_MODE_CPOL | SPI_MODE_CPHA,
		.slave = 0U,
		.cs = {0},  /* 如需 CS 控制，需配置 gpio_dt_spec */
	};

	/* 发送数据 */
	uint8_t tx_data[] = {0x9F, 0x00, 0x00, 0x00};  /* JEDEC ID 命令 */
	uint8_t rx_data[4] = {0};

	struct spi_buf tx_buf = {
		.buf = tx_data,
		.len = sizeof(tx_data),
	};
	struct spi_buf_set tx_bufs = {
		.buffers = &tx_buf,
		.count = 1,
	};

	struct spi_buf rx_buf = {
		.buf = rx_data,
		.len = sizeof(rx_data),
	};
	struct spi_buf_set rx_bufs = {
		.buffers = &rx_buf,
		.count = 1,
	};

	printk("\n发送 SPI 数据: ");
	for (int i = 0; i < sizeof(tx_data); i++) {
		printk("0x%02X ", tx_data[i]);
	}
	printk("\n");

	/* 全双工收发 */
	int ret = spi_transceive(spi_dev, &spi_cfg, &tx_bufs, &rx_bufs);
	if (ret < 0) {
		printk("SPI 通信失败: %d\n", ret);
		printk("(如果没有连接 SPI 从设备，这是正常的)\n");
	} else {
		printk("接收 SPI 数据: ");
		for (int i = 0; i < sizeof(rx_data); i++) {
			printk("0x%02X ", rx_data[i]);
		}
		printk("\n");
	}

	printk("\n=== 示例结束 ===\n");
	return 0;
}
