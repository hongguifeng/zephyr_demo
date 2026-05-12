/*
 * Kconfig 自定义配置示例
 *
 * 演示如何定义和使用应用级 Kconfig 配置项。
 * 配置项在 Kconfig 文件中定义，在 prj.conf 中设置值。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* 模拟传感器数据 */
static int simulate_sensor_read(void)
{
	static int base = 200;
	/* 简单的伪随机 */
	base = (base * 1103515245 + 12345) & 0x7fff;
	return 200 + (base % 100);  /* 200 ~ 299 */
}

int main(void)
{
	printk("=== Kconfig 自定义配置示例 ===\n\n");

	/* 显示编译时配置 */
	printk("当前配置值:\n");
	printk("  APP_SENSOR_INTERVAL = %d ms\n", CONFIG_APP_SENSOR_INTERVAL);
	printk("  APP_ENABLE_STATS = %d\n", IS_ENABLED(CONFIG_APP_ENABLE_STATS));
#if IS_ENABLED(CONFIG_APP_ENABLE_STATS)
	printk("  APP_MAX_SAMPLES = %d\n", CONFIG_APP_MAX_SAMPLES);
#endif
	printk("---\n\n");

#if IS_ENABLED(CONFIG_APP_ENABLE_STATS)
	int samples[CONFIG_APP_MAX_SAMPLES];
	int min_val = INT32_MAX;
	int max_val = INT32_MIN;
	int sum = 0;

	printk("采集 %d 个样本 (间隔 %d ms):\n",
	       CONFIG_APP_MAX_SAMPLES, CONFIG_APP_SENSOR_INTERVAL);

	for (int i = 0; i < CONFIG_APP_MAX_SAMPLES; i++) {
		samples[i] = simulate_sensor_read();

		if (samples[i] < min_val) min_val = samples[i];
		if (samples[i] > max_val) max_val = samples[i];
		sum += samples[i];

		printk("  Sample[%02d] = %d\n", i, samples[i]);
		k_msleep(CONFIG_APP_SENSOR_INTERVAL);
	}

	/* 统计报告 */
	printk("\n--- 统计报告 ---\n");
	printk("  最小值: %d\n", min_val);
	printk("  最大值: %d\n", max_val);
	printk("  平均值: %d\n", sum / CONFIG_APP_MAX_SAMPLES);
	printk("  样本数: %d\n", CONFIG_APP_MAX_SAMPLES);
#else
	/* 无统计功能，仅持续读取 */
	printk("统计功能未启用 (CONFIG_APP_ENABLE_STATS=n)\n");
	printk("持续读取传感器:\n");

	for (int i = 0; i < 5; i++) {
		int val = simulate_sensor_read();
		printk("  读数: %d\n", val);
		k_msleep(CONFIG_APP_SENSOR_INTERVAL);
	}
#endif

	printk("\n=== 示例结束 ===\n");
	return 0;
}
