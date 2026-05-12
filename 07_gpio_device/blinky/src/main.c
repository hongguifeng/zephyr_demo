/*
 * Blinky + 按键中断示例
 *
 * 演示 GPIO 中断回调：按键触发中断，切换 LED 闪烁模式。
 * 目标板：nucleo_f411re（LED: PA5, Button: PC13）
 *
 * 注意：此示例需要硬件支持，QEMU 下按键部分不可用。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

/* LED 和按键定义 */
#if !DT_NODE_EXISTS(DT_ALIAS(led0))
#error "Board does not define led0 alias"
#endif

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

#if DT_NODE_EXISTS(DT_ALIAS(sw0))
#define HAS_BUTTON 1
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback button_cb_data;
#else
#define HAS_BUTTON 0
#endif

/* 闪烁间隔（ms） */
static volatile int blink_interval = 500;

#if HAS_BUTTON
/* 按键中断回调 */
void button_pressed(const struct device *dev, struct gpio_callback *cb,
		    uint32_t pins)
{
	/* 切换闪烁速度 */
	if (blink_interval == 500) {
		blink_interval = 100;  /* 快闪 */
	} else {
		blink_interval = 500;  /* 慢闪 */
	}
	printk("[ISR] 按键按下! 闪烁间隔切换为 %d ms\n", blink_interval);
}
#endif

int main(void)
{
	printk("=== Blinky + 按键中断示例 ===\n");

	/* 配置 LED */
	if (!gpio_is_ready_dt(&led)) {
		printk("错误: LED 设备未就绪\n");
		return -1;
	}
	gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);

#if HAS_BUTTON
	/* 配置按键输入和中断 */
	if (!gpio_is_ready_dt(&button)) {
		printk("错误: 按键设备未就绪\n");
		return -1;
	}
	gpio_pin_configure_dt(&button, GPIO_INPUT);
	gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);

	/* 注册回调 */
	gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));
	gpio_add_callback(button.port, &button_cb_data);

	printk("按键中断已配置，按下按键切换闪烁速度\n");
#else
	printk("板卡未定义 sw0，按键功能不可用\n");
#endif

	printk("LED 闪烁中... (间隔=%d ms)\n", blink_interval);

	/* 主循环：闪烁 LED */
	for (int i = 0; i < 20; i++) {
		gpio_pin_toggle_dt(&led);
		k_msleep(blink_interval);
	}

	gpio_pin_set_dt(&led, 0);
	printk("=== 示例结束 ===\n");
	return 0;
}
