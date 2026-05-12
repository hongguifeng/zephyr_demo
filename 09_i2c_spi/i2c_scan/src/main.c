/*
 * I2C 总线扫描示例
 *
 * 扫描 I2C 总线上所有可能的设备地址（0x03 ~ 0x77）。
 * 如果设备响应 ACK，则打印其地址。
 *
 * 目标板：nucleo_f411re (I2C1: PB8=SCL, PB9=SDA)
 * 需要连接 I2C 从设备（如 BMP280, SSD1306 等）
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>

/* 获取 I2C 设备 */
#if DT_NODE_EXISTS(DT_NODELABEL(i2c1))
#define I2C_NODE DT_NODELABEL(i2c1)
#elif DT_NODE_EXISTS(DT_NODELABEL(i2c0))
#define I2C_NODE DT_NODELABEL(i2c0)
#else
#error "No I2C device found in devicetree"
#endif

int main(void)
{
	const struct device *i2c_dev = DEVICE_DT_GET(I2C_NODE);

	printk("=== I2C 总线扫描示例 ===\n");

	if (!device_is_ready(i2c_dev)) {
		printk("错误: I2C 设备 %s 未就绪\n", i2c_dev->name);
		return -1;
	}
	printk("I2C 设备: %s 已就绪\n\n", i2c_dev->name);

	/* 打印扫描表头 */
	printk("     0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f\n");

	int devices_found = 0;

	for (int addr = 0; addr < 128; addr++) {
		if ((addr % 16) == 0) {
			printk("%02x: ", addr);
		}

		/* 跳过保留地址 */
		if (addr < 0x03 || addr > 0x77) {
			printk("   ");
		} else {
			/* 尝试读取一个字节来检测设备 */
			uint8_t dummy;
			int ret = i2c_read(i2c_dev, &dummy, 1, addr);

			if (ret == 0) {
				printk("%02x ", addr);
				devices_found++;
			} else {
				printk("-- ");
			}
		}

		if ((addr % 16) == 15) {
			printk("\n");
		}
	}

	printk("\n找到 %d 个 I2C 设备\n", devices_found);
	printk("=== 示例结束 ===\n");
	return 0;
}
