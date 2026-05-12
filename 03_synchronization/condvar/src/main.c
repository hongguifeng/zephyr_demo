/*
 * 条件变量示例
 *
 * 演示条件变量的使用：工作线程等待数据就绪条件，
 * 主线程准备好数据后通知工作线程处理。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define NUM_WORKERS 3

/* 共享状态 */
static int data_ready;
static int shared_data;

/* 互斥锁与条件变量 */
K_MUTEX_DEFINE(data_mutex);
K_CONDVAR_DEFINE(data_condvar);

/* 工作线程 - 等待数据就绪 */
void worker_entry(void *p1, void *p2, void *p3)
{
	int id = POINTER_TO_INT(p1);

	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[Worker %d] 等待数据就绪...\n", id);

	k_mutex_lock(&data_mutex, K_FOREVER);

	/* 在循环中检查条件（防止虚假唤醒） */
	while (!data_ready) {
		k_condvar_wait(&data_condvar, &data_mutex, K_FOREVER);
	}

	/* 条件满足，处理数据 */
	printk("[Worker %d] 收到数据: %d，开始处理\n", id, shared_data);
	int result = shared_data * (id + 1);
	printk("[Worker %d] 处理结果: %d\n", id, result);

	k_mutex_unlock(&data_mutex);
}

K_THREAD_STACK_ARRAY_DEFINE(worker_stacks, NUM_WORKERS, STACK_SIZE);
static struct k_thread workers[NUM_WORKERS];

int main(void)
{
	printk("=== 条件变量示例 ===\n");

	/* 创建工作线程 */
	for (int i = 0; i < NUM_WORKERS; i++) {
		k_thread_create(&workers[i], worker_stacks[i], STACK_SIZE,
				worker_entry, INT_TO_POINTER(i), NULL, NULL,
				5, 0, K_NO_WAIT);
	}

	/* 模拟数据准备过程 */
	printk("[Main] 准备数据中...\n");
	k_msleep(1000);

	/* 设置数据并广播通知 */
	k_mutex_lock(&data_mutex, K_FOREVER);
	shared_data = 42;
	data_ready = 1;
	printk("[Main] 数据就绪 (data=%d)，广播通知所有工作线程\n", shared_data);
	k_condvar_broadcast(&data_condvar);
	k_mutex_unlock(&data_mutex);

	/* 等待工作线程完成 */
	for (int i = 0; i < NUM_WORKERS; i++) {
		k_thread_join(&workers[i], K_FOREVER);
	}

	printk("=== 示例结束 ===\n");
	return 0;
}
