/*
 * 时间片轮转调度示例
 *
 * 创建三个同优先级线程，演示时间片轮转行为。
 * 通过 CONFIG_TIMESLICE_SIZE=50 设置 50ms 时间片。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define SAME_PRIORITY 5
#define WORK_ITERATIONS 5

void worker_entry(void *p1, void *p2, void *p3)
{
	const char *name = (const char *)p1;

	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	for (int i = 0; i < WORK_ITERATIONS; i++) {
		printk("[%s] 执行 iteration %d (uptime=%u ms)\n",
		       name, i, k_uptime_get_32());
		/* 模拟一些 CPU 密集工作 */
		volatile int j;
		for (j = 0; j < 100000; j++) {
			;
		}
	}

	printk("[%s] 完成\n", name);
}

K_THREAD_DEFINE(worker1, STACK_SIZE,
		worker_entry, "Worker-1", NULL, NULL,
		SAME_PRIORITY, 0, 0);

K_THREAD_DEFINE(worker2, STACK_SIZE,
		worker_entry, "Worker-2", NULL, NULL,
		SAME_PRIORITY, 0, 0);

K_THREAD_DEFINE(worker3, STACK_SIZE,
		worker_entry, "Worker-3", NULL, NULL,
		SAME_PRIORITY, 0, 0);

int main(void)
{
	printk("=== 时间片轮转调度示例 ===\n");
	printk("三个同优先级(%d)线程共享 CPU 时间片\n", SAME_PRIORITY);
	printk("时间片大小: %d ms\n", CONFIG_TIMESLICE_SIZE);
	printk("---\n");

	k_thread_join(worker1, K_FOREVER);
	k_thread_join(worker2, K_FOREVER);
	k_thread_join(worker3, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
