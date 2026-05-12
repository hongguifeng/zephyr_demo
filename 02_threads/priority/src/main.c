/*
 * 线程优先级与抢占示例
 *
 * 演示高优先级线程抢占低优先级线程的行为。
 * 低优先级线程先运行，高优先级线程延迟启动后立即抢占。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define LOW_PRIORITY 7
#define HIGH_PRIORITY 3

/* 低优先级线程 */
void low_prio_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[低优先级] 开始运行 (优先级=%d)\n", LOW_PRIORITY);

	for (int i = 0; i < 10; i++) {
		printk("[低优先级] 工作中... step %d\n", i);
		k_msleep(200);
	}

	printk("[低优先级] 完成\n");
}

/* 高优先级线程 - 延迟 1 秒启动 */
void high_prio_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[高优先级] 开始运行 (优先级=%d) - 抢占了低优先级线程!\n",
	       HIGH_PRIORITY);

	for (int i = 0; i < 3; i++) {
		printk("[高优先级] 紧急工作 step %d\n", i);
		k_msleep(300);
	}

	printk("[高优先级] 完成，释放 CPU\n");
}

/* 低优先级线程立即启动 */
K_THREAD_DEFINE(low_thread, STACK_SIZE,
		low_prio_entry, NULL, NULL, NULL,
		LOW_PRIORITY, 0, 0);

/* 高优先级线程延迟 1000ms 启动 */
K_THREAD_DEFINE(high_thread, STACK_SIZE,
		high_prio_entry, NULL, NULL, NULL,
		HIGH_PRIORITY, 0, 1000);

int main(void)
{
	printk("=== 线程优先级与抢占示例 ===\n");
	printk("低优先级线程(prio=%d)立即运行\n", LOW_PRIORITY);
	printk("高优先级线程(prio=%d)将在1秒后启动并抢占\n", HIGH_PRIORITY);
	printk("---\n");

	k_thread_join(low_thread, K_FOREVER);
	k_thread_join(high_thread, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
