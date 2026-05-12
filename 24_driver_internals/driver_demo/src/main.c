/*
 * 驱动框架使用示例
 *
 * 演示应用如何通过统一 API 使用自定义驱动。
 * 展示设备模型的解耦特性：应用不关心具体驱动实现。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include "my_sensor.h"

int main(void)
{
	printk("=== 驱动框架实现示例 ===\n\n");

	/* 获取设备实例 */
	const struct device *sensor = device_get_binding("MY_SENSOR_0");

	if (sensor == NULL) {
		printk("错误: 未找到设备 MY_SENSOR_0\n");
		return -1;
	}

	if (!device_is_ready(sensor)) {
		printk("错误: 设备未就绪\n");
		return -1;
	}

	printk("设备 '%s' 已就绪\n\n", sensor->name);

	/* 展示 struct device 内部结构 */
	printk("--- struct device 内部 ---\n");
	printk("  name: %s\n", sensor->name);
	printk("  config: %p (只读，在 Flash)\n", sensor->config);
	printk("  data: %p (可变，在 RAM)\n", sensor->data);
	printk("  api: %p (函数指针表)\n", sensor->api);
	printk("\n");

	/* 通过 API 配置设备 */
	printk("--- 通过 API 操作设备 ---\n");
	int ret = my_sensor_set_config(sensor, 100);
	printk("设置采样率: ret=%d\n", ret);

	/* 读取传感器数据 */
	printk("\n连续读取 5 次:\n");
	for (int i = 0; i < 5; i++) {
		int value;
		ret = my_sensor_read(sensor, &value);
		if (ret == 0) {
			printk("  读数[%d]: %d.%d °C\n",
			       i, value / 10, value % 10);
		} else {
			printk("  读取失败: %d\n", ret);
		}
		k_msleep(100);
	}

	/* 解释调用路径 */
	printk("\n--- API 调用路径解析 ---\n");
	printk("my_sensor_read(sensor, &val)\n");
	printk("  → api = (struct my_sensor_driver_api *)dev->api\n");
	printk("  → api->read(dev, &val)\n");
	printk("  → my_sensor_read_impl(dev, &val)\n");
	printk("  → 访问 dev->config 和 dev->data\n");
	printk("  → 返回结果\n\n");

	printk("这种设计的优势:\n");
	printk("  1. 应用代码与具体硬件解耦\n");
	printk("  2. 同一 API 可对应不同厂商驱动\n");
	printk("  3. 通过设备树选择具体实例\n");
	printk("  4. 编译时确定，零运行时开销\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
