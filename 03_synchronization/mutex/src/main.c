/*
 * 互斥锁示例
 *
 * 演示使用互斥锁保护共享资源（共享计数器）。
 * 多个线程并发递增计数器，互斥锁确保操作原子性。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define NUM_THREADS 3
#define INCREMENTS_PER_THREAD 100

/* 共享资源 */
static int shared_counter;

/* 互斥锁保护 shared_counter */
K_MUTEX_DEFINE(counter_mutex);

/* 工作线程 - 安全地递增共享计数器 */
void safe_increment_entry(void *p1, void *p2, void *p3)
{
	int thread_id = POINTER_TO_INT(p1);

	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[线程 %d] 开始递增计数器\n", thread_id);

	for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
		/* 获取互斥锁 */
		k_mutex_lock(&counter_mutex, K_FOREVER);

		/* 临界区：读-改-写 */
		int temp = shared_counter;
		/* 模拟处理延时，增加竞争概率 */
		k_busy_wait(10);
		shared_counter = temp + 1;

		/* 释放互斥锁 */
		k_mutex_unlock(&counter_mutex);
	}

	printk("[线程 %d] 完成，已递增 %d 次\n", thread_id, INCREMENTS_PER_THREAD);
}

K_THREAD_STACK_ARRAY_DEFINE(stacks, NUM_THREADS, STACK_SIZE);
static struct k_thread threads[NUM_THREADS];

int main(void)
{
	printk("=== 互斥锁示例 ===\n");
	printk("%d 个线程各递增 %d 次，期望最终值: %d\n",
	       NUM_THREADS, INCREMENTS_PER_THREAD,
	       NUM_THREADS * INCREMENTS_PER_THREAD);

	shared_counter = 0;

	/* 创建工作线程 */
	for (int i = 0; i < NUM_THREADS; i++) {
		k_thread_create(&threads[i], stacks[i], STACK_SIZE,
				safe_increment_entry,
				INT_TO_POINTER(i), NULL, NULL,
				5, 0, K_NO_WAIT);
	}

	/* 等待所有线程完成 */
	for (int i = 0; i < NUM_THREADS; i++) {
		k_thread_join(&threads[i], K_FOREVER);
	}

	printk("最终计数器值: %d (期望: %d) - %s\n",
	       shared_counter,
	       NUM_THREADS * INCREMENTS_PER_THREAD,
	       (shared_counter == NUM_THREADS * INCREMENTS_PER_THREAD) ?
	       "正确!" : "错误!");

	printk("=== 示例结束 ===\n");
	return 0;
}
