/*
 * 多板卡项目示例 - 主文件
 *
 * 演示通过 Kconfig 条件编译实现多板卡支持。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>
#include "app_config.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

/* LED 控制函数（仅在 GPIO 启用时可用） */
#if IS_ENABLED(CONFIG_GPIO)
extern void led_ctrl_init(void);
extern void led_ctrl_toggle(void);
#endif

int main(void)
{
	LOG_INF("=== %s v%d.%d ===", APP_NAME,
		APP_VERSION_MAJOR, APP_VERSION_MINOR);
	LOG_INF("Board: %s", CONFIG_BOARD);
	LOG_INF("Build configuration:");
	LOG_INF("  CONFIG_GPIO=%d", IS_ENABLED(CONFIG_GPIO));
	LOG_INF("  CONFIG_LOG=%d", IS_ENABLED(CONFIG_LOG));

#if IS_ENABLED(CONFIG_GPIO)
	LOG_INF("GPIO 已启用，初始化 LED 控制...");
	led_ctrl_init();

	for (int i = 0; i < 5; i++) {
		led_ctrl_toggle();
		k_msleep(500);
	}
#else
	LOG_INF("GPIO 未启用（QEMU 模式）");
	LOG_INF("仅运行基础逻辑...");

	for (int i = 0; i < 5; i++) {
		LOG_INF("工作循环 %d/5", i + 1);
		k_msleep(500);
	}
#endif

	LOG_INF("=== 示例结束 ===");
	return 0;
}
