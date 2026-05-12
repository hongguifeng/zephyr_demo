/*
 * 消息队列示例
 *
 * 传感器线程周期性采集数据，通过消息队列发送给处理线程。
 * 模拟嵌入式系统中常见的传感器数据采集-处理流水线。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define MSG_COUNT 8

/* 定义消息结构体 */
struct sensor_msg {
	uint32_t timestamp;
	int16_t  temperature;  /* 温度 x10 */
	int16_t  humidity;     /* 湿度 x10 */
	uint8_t  sensor_id;
};

/* 定义消息队列：8条消息，每条为 sensor_msg 大小 */
K_MSGQ_DEFINE(sensor_msgq, sizeof(struct sensor_msg), MSG_COUNT, 4);

/* 模拟传感器采集线程 */
void sensor_thread_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	struct sensor_msg msg;
	int count = 0;

	while (count < 10) {
		/* 模拟传感器数据 */
		msg.timestamp = k_uptime_get_32();
		msg.temperature = 250 + (count * 5);  /* 25.0 ~ 29.5 度 */
		msg.humidity = 600 - (count * 10);     /* 60.0 ~ 51.0% */
		msg.sensor_id = 1;

		/* 发送消息（如果队列满则等待） */
		int ret = k_msgq_put(&sensor_msgq, &msg, K_MSEC(100));
		if (ret == 0) {
			printk("[传感器] 发送: T=%d.%d°C, H=%d.%d%% @%ums\n",
			       msg.temperature / 10, msg.temperature % 10,
			       msg.humidity / 10, msg.humidity % 10,
			       msg.timestamp);
		} else {
			printk("[传感器] 队列满，丢弃数据\n");
		}

		count++;
		k_msleep(200);
	}

	printk("[传感器] 采集完成\n");
}

/* 数据处理线程 */
void process_thread_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	struct sensor_msg msg;
	int count = 0;
	int32_t temp_sum = 0;

	while (count < 10) {
		/* 接收消息（阻塞等待） */
		int ret = k_msgq_get(&sensor_msgq, &msg, K_MSEC(2000));
		if (ret == 0) {
			temp_sum += msg.temperature;
			count++;
			printk("[处理器] 收到 #%d: sensor=%d, T=%d.%d°C, "
			       "队列剩余=%d\n",
			       count, msg.sensor_id,
			       msg.temperature / 10, msg.temperature % 10,
			       k_msgq_num_used_get(&sensor_msgq));
		} else {
			printk("[处理器] 接收超时\n");
			break;
		}

		/* 模拟较慢的处理过程 */
		k_msleep(300);
	}

	if (count > 0) {
		printk("[处理器] 平均温度: %d.%d°C (共%d条)\n",
		       (int)(temp_sum / count / 10),
		       (int)(temp_sum / count % 10), count);
	}
}

K_THREAD_DEFINE(sensor_thread, STACK_SIZE,
		sensor_thread_entry, NULL, NULL, NULL,
		5, 0, 0);

K_THREAD_DEFINE(process_thread, STACK_SIZE,
		process_thread_entry, NULL, NULL, NULL,
		6, 0, 0);

int main(void)
{
	printk("=== 消息队列示例 - 传感器数据管道 ===\n");
	printk("消息大小: %zu bytes, 队列容量: %d\n",
	       sizeof(struct sensor_msg), MSG_COUNT);
	printk("---\n");

	k_thread_join(sensor_thread, K_FOREVER);
	k_thread_join(process_thread, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
