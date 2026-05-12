/*
 * 设备树使用示例
 *
 * 演示在 C 代码中使用设备树宏获取硬件信息。
 * 展示各种设备树宏的使用方法。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>

int main(void)
{
	printk("=== 设备树使用示例 ===\n");
	printk("Board: %s\n\n", CONFIG_BOARD);

	/* 1. 通过 DT_CHOSEN 获取控制台设备 */
	printk("--- chosen 节点 ---\n");
#if DT_NODE_EXISTS(DT_CHOSEN(zephyr_console))
	printk("Console: %s\n",
	       DT_NODE_FULL_NAME(DT_CHOSEN(zephyr_console)));
#endif

	/* 2. 检查节点是否存在 */
	printk("\n--- 节点存在性检查 ---\n");
	printk("led0 alias exists: %d\n", DT_NODE_EXISTS(DT_ALIAS(led0)));
	printk("sw0 alias exists: %d\n", DT_NODE_EXISTS(DT_ALIAS(sw0)));

	/* 3. 获取 SRAM 信息 */
	printk("\n--- 内存信息 ---\n");
#if DT_NODE_EXISTS(DT_CHOSEN(zephyr_sram))
	printk("SRAM base: 0x%08X\n",
	       (uint32_t)DT_REG_ADDR(DT_CHOSEN(zephyr_sram)));
	printk("SRAM size: %u KB\n",
	       DT_REG_SIZE(DT_CHOSEN(zephyr_sram)) / 1024);
#endif

	/* 4. 获取 Flash 信息 */
#if DT_NODE_EXISTS(DT_CHOSEN(zephyr_flash))
	printk("Flash base: 0x%08X\n",
	       (uint32_t)DT_REG_ADDR(DT_CHOSEN(zephyr_flash)));
#endif

	/* 5. GPIO LED 信息 */
	printk("\n--- GPIO LED 信息 ---\n");
#if DT_NODE_EXISTS(DT_ALIAS(led0))
	const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
	printk("LED port: %s\n", led.port->name);
	printk("LED pin: %d\n", led.pin);
	printk("LED flags: 0x%x\n", led.dt_flags);

	/* 实际操作 LED */
	if (gpio_is_ready_dt(&led)) {
		gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
		for (int i = 0; i < 4; i++) {
			gpio_pin_toggle_dt(&led);
			k_msleep(250);
		}
		gpio_pin_set_dt(&led, 0);
		printk("LED 闪烁完成\n");
	}
#else
	printk("led0 未定义（当前板卡可能不支持）\n");
#endif

	/* 6. 使用 DT_FOREACH 遍历 */
	printk("\n--- 设备树节点遍历 ---\n");
	printk("以上展示了设备树在 C 代码中的主要使用方式：\n");
	printk("  - DT_CHOSEN: 获取系统级选择\n");
	printk("  - DT_ALIAS: 通过别名获取\n");
	printk("  - DT_NODELABEL: 通过标签获取\n");
	printk("  - DT_PROP: 获取属性值\n");
	printk("  - DT_REG_ADDR/SIZE: 获取寄存器地址和大小\n");
	printk("  - GPIO_DT_SPEC_GET: 获取 GPIO 规格\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
