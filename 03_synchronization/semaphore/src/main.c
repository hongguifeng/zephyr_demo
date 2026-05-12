/*
 * 信号量示例 - 生产者消费者模型
 *
 * 生产者线程周期性地"生产"数据，通过信号量通知消费者线程。
 * 使用两个信号量实现流控：empty_sem 和 full_sem。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define BUFFER_SIZE 5
#define PRODUCE_COUNT 10

/* 模拟缓冲区 */
static int buffer[BUFFER_SIZE];
static int write_idx;
static int read_idx;

/* 信号量：empty 表示空槽位数，full 表示数据项数 */
K_SEM_DEFINE(empty_sem, BUFFER_SIZE, BUFFER_SIZE);
K_SEM_DEFINE(full_sem, 0, BUFFER_SIZE);

/* 生产者线程 */
void producer_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	for (int i = 0; i < PRODUCE_COUNT; i++) {
		/* 等待空槽位 */
		k_sem_take(&empty_sem, K_FOREVER);

		/* 写入数据 */
		buffer[write_idx] = i * 10;
		printk("[生产者] 写入 buffer[%d] = %d\n", write_idx, buffer[write_idx]);
		write_idx = (write_idx + 1) % BUFFER_SIZE;

		/* 通知消费者有新数据 */
		k_sem_give(&full_sem);

		k_msleep(100);
	}

	printk("[生产者] 完成，共生产 %d 项\n", PRODUCE_COUNT);
}

/* 消费者线程 */
void consumer_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	for (int i = 0; i < PRODUCE_COUNT; i++) {
		/* 等待数据就绪 */
		k_sem_take(&full_sem, K_FOREVER);

		/* 读取数据 */
		int data = buffer[read_idx];
		printk("[消费者] 读取 buffer[%d] = %d\n", read_idx, data);
		read_idx = (read_idx + 1) % BUFFER_SIZE;

		/* 通知生产者有空槽位 */
		k_sem_give(&empty_sem);

		k_msleep(200);  /* 消费者比生产者慢 */
	}

	printk("[消费者] 完成，共消费 %d 项\n", PRODUCE_COUNT);
}

K_THREAD_DEFINE(producer, STACK_SIZE,
		producer_entry, NULL, NULL, NULL,
		5, 0, 0);

K_THREAD_DEFINE(consumer, STACK_SIZE,
		consumer_entry, NULL, NULL, NULL,
		5, 0, 0);

int main(void)
{
	printk("=== 信号量 - 生产者消费者示例 ===\n");
	printk("缓冲区大小: %d, 生产数量: %d\n", BUFFER_SIZE, PRODUCE_COUNT);
	printk("---\n");

	k_thread_join(producer, K_FOREVER);
	k_thread_join(consumer, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
