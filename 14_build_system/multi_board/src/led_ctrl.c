/*
 * LED 控制模块
 *
 * 仅在 CONFIG_GPIO=y 时编译（由 CMakeLists.txt 控制）。
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(led_ctrl, LOG_LEVEL_INF);

#if DT_NODE_EXISTS(DT_ALIAS(led0))
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static bool initialized;
#endif

void led_ctrl_init(void)
{
#if DT_NODE_EXISTS(DT_ALIAS(led0))
	if (!gpio_is_ready_dt(&led)) {
		LOG_ERR("LED GPIO 未就绪");
		return;
	}
	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	initialized = true;
	LOG_INF("LED 初始化完成 (pin %d)", led.pin);
#else
	LOG_WRN("设备树中未定义 led0");
#endif
}

void led_ctrl_toggle(void)
{
#if DT_NODE_EXISTS(DT_ALIAS(led0))
	if (initialized) {
		gpio_pin_toggle_dt(&led);
		LOG_DBG("LED toggled");
	}
#endif
}
