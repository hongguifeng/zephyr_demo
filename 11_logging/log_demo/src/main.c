/*
 * 日志系统示例 - 主模块
 *
 * 演示多模块日志、不同级别输出、hexdump。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>

/* 注册当前模块的日志，名称为 "main_app"，默认级别 DBG */
LOG_MODULE_REGISTER(main_app, LOG_LEVEL_DBG);

/* 外部模块函数声明 */
extern void module_a_do_work(int param);

int main(void)
{
	printk("=== 日志系统示例 ===\n\n");

	/* 不同级别的日志输出 */
	LOG_ERR("这是一条错误日志 (最高优先级)");
	LOG_WRN("这是一条警告日志");
	LOG_INF("这是一条信息日志");
	LOG_DBG("这是一条调试日志 (最低优先级)");

	/* 带参数的日志 */
	int sensor_value = 42;
	LOG_INF("传感器读数: %d", sensor_value);

	/* Hexdump */
	uint8_t data[] = {0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04};
	LOG_HEXDUMP_INF(data, sizeof(data), "数据包内容:");

	/* 调用另一个模块（有独立的日志名称） */
	printk("\n--- 调用 Module A ---\n");
	module_a_do_work(100);
	module_a_do_work(-1);

	/* 演示条件日志 */
	bool error_condition = true;
	if (error_condition) {
		LOG_ERR("检测到错误条件!");
	}

	LOG_INF("=== 日志示例结束 ===");
	return 0;
}
