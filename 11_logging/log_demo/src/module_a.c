/*
 * 日志系统示例 - 模块 A
 *
 * 演示多文件项目中独立的日志模块注册。
 * 每个模块有自己的名称，可独立设置日志级别。
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

/* 注册独立的日志模块 */
LOG_MODULE_REGISTER(module_a, LOG_LEVEL_INF);

void module_a_do_work(int param)
{
	LOG_INF("Module A: 开始工作, param=%d", param);

	if (param < 0) {
		LOG_ERR("Module A: 参数无效! (%d)", param);
		return;
	}

	LOG_DBG("Module A: 调试信息 (默认不显示，因为级别是 INF)");

	/* 模拟工作 */
	k_msleep(10);

	LOG_INF("Module A: 工作完成, 结果=%d", param * 2);
}
