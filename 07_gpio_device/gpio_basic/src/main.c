/*
 * GPIO 基础示例
 *
 * 演示 Zephyr 设备模型和 GPIO API 的使用。
 * 如果目标板定义了 LED，则闪烁 LED；
 * 否则仅演示设备模型 API 调用。
 *
 * 推荐硬件运行：nucleo_f411re (板载 LED: LD2 on PA5)
 * QEMU 运行时仅演示 API 流程。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

/* 通过设备树别名获取 LED 定义 */
#if DT_NODE_EXISTS(DT_ALIAS(led0))
#define HAS_LED 1
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#else
#define HAS_LED 0
#endif

int main(void)
{
	printk("=== GPIO 与设备模型示例 ===\n");
	printk("Board: %s\n", CONFIG_BOARD);

#if HAS_LED
	/* 检查设备是否就绪 */
	if (!gpio_is_ready_dt(&led)) {
		printk("错误: LED GPIO 设备未就绪\n");
		return -1;
	}
	printk("LED GPIO 设备就绪: %s, pin %d\n", led.port->name, led.pin);

	/* 配置为输出 */
	int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		printk("错误: 配置 GPIO 失败 (%d)\n", ret);
		return -1;
	}

	/* 闪烁 LED */
	printk("开始闪烁 LED...\n");
	for (int i = 0; i < 10; i++) {
		gpio_pin_toggle_dt(&led);
		printk("LED %s (iteration %d)\n",
		       gpio_pin_get_dt(&led) ? "ON" : "OFF", i);
		k_msleep(500);
	}

	/* 最终关闭 LED */
	gpio_pin_set_dt(&led, 0);
	printk("LED 已关闭\n");
#else
	printk("当前板卡未定义 led0 别名\n");
	printk("演示设备模型概念：\n");
	printk("  1. 通过 DT_ALIAS/DT_NODELABEL 获取设备树节点\n");
	printk("  2. 通过 DEVICE_DT_GET/GPIO_DT_SPEC_GET 获取设备\n");
	printk("  3. 通过 device_is_ready() 检查设备状态\n");
	printk("  4. 调用设备 API 操作硬件\n");
	printk("\n建议使用 'west build -b nucleo_f411re' 在 STM32 上运行\n");
#endif

	printk("=== 示例结束 ===\n");
	return 0;
}
