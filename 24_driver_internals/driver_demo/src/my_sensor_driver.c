/*
 * 自定义传感器驱动实现
 *
 * 演示 Zephyr 驱动框架的核心模式：
 * - config: 编译时只读配置
 * - data: 运行时可变数据
 * - API 表: 函数指针
 * - init: 设备初始化
 *
 * 这是一个"虚拟"传感器驱动，模拟温度读数。
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/sys/printk.h>
#include "my_sensor.h"

/* 驱动配置（只读，存在 Flash） */
struct my_sensor_config {
	int default_sample_rate;
	int base_temperature;
};

/* 驱动运行时数据（存在 RAM） */
struct my_sensor_data {
	int current_sample_rate;
	int read_count;
	bool initialized;
};

/* API 实现：读取传感器 */
static int my_sensor_read_impl(const struct device *dev, int *value)
{
	const struct my_sensor_config *cfg = dev->config;
	struct my_sensor_data *data = dev->data;

	if (!data->initialized) {
		return -ENODEV;
	}

	data->read_count++;

	/* 模拟温度值（基础值 + 小波动） */
	*value = cfg->base_temperature +
		 (data->read_count % 10) - 5;

	return 0;
}

/* API 实现：设置配置 */
static int my_sensor_set_config_impl(const struct device *dev,
				     int sample_rate)
{
	struct my_sensor_data *data = dev->data;

	if (sample_rate < 1 || sample_rate > 1000) {
		return -EINVAL;
	}

	data->current_sample_rate = sample_rate;
	printk("[my_sensor] 采样率设置为 %d Hz\n", sample_rate);

	return 0;
}

/* 驱动 API 表 */
static const struct my_sensor_driver_api my_sensor_api = {
	.read = my_sensor_read_impl,
	.set_config = my_sensor_set_config_impl,
};

/* 驱动初始化函数 */
static int my_sensor_init(const struct device *dev)
{
	const struct my_sensor_config *cfg = dev->config;
	struct my_sensor_data *data = dev->data;

	printk("[my_sensor] 初始化: base_temp=%d, default_rate=%d\n",
	       cfg->base_temperature, cfg->default_sample_rate);

	data->current_sample_rate = cfg->default_sample_rate;
	data->read_count = 0;
	data->initialized = true;

	return 0;
}

/* 实例配置和数据 */
static const struct my_sensor_config my_sensor_cfg_0 = {
	.default_sample_rate = 10,
	.base_temperature = 250,  /* 25.0 度 x10 */
};

static struct my_sensor_data my_sensor_data_0;

/* 使用简化的设备定义（无设备树） */
DEVICE_DEFINE(my_sensor_0,           /* 设备名标识 */
	      "MY_SENSOR_0",         /* 设备名字符串 */
	      my_sensor_init,        /* init 函数 */
	      NULL,                  /* PM 函数 */
	      &my_sensor_data_0,     /* data */
	      &my_sensor_cfg_0,      /* config */
	      POST_KERNEL,           /* 初始化级别 */
	      50,                    /* 优先级 */
	      &my_sensor_api);       /* API */
