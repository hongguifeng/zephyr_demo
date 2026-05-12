#ifndef MY_SENSOR_H
#define MY_SENSOR_H

#include <zephyr/device.h>

/*
 * 自定义传感器驱动 API 示例
 *
 * 演示如何定义驱动 API 结构体。
 * 实际项目中通常使用 Zephyr 标准的 sensor API。
 */

/* 自定义驱动 API */
typedef int (*my_sensor_read_t)(const struct device *dev, int *value);
typedef int (*my_sensor_set_config_t)(const struct device *dev,
				      int sample_rate);

struct my_sensor_driver_api {
	my_sensor_read_t read;
	my_sensor_set_config_t set_config;
};

/* 内联 API 包装函数（供应用调用） */
static inline int my_sensor_read(const struct device *dev, int *value)
{
	const struct my_sensor_driver_api *api =
		(const struct my_sensor_driver_api *)dev->api;

	if (api->read == NULL) {
		return -ENOSYS;
	}
	return api->read(dev, value);
}

static inline int my_sensor_set_config(const struct device *dev,
				       int sample_rate)
{
	const struct my_sensor_driver_api *api =
		(const struct my_sensor_driver_api *)dev->api;

	if (api->set_config == NULL) {
		return -ENOSYS;
	}
	return api->set_config(dev, sample_rate);
}

#endif /* MY_SENSOR_H */
