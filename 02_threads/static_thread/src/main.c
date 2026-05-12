/*
 * 静态线程创建示例
 *
 * 使用 K_THREAD_DEFINE 宏在编译时定义线程。
 * 演示两个线程交替打印消息。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define THREAD_A_PRIORITY 5
#define THREAD_B_PRIORITY 5

/* 线程 A 入口函数 */
void thread_a_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	int count = 0;

	while (count < 5) {
		printk("[Thread A] count = %d\n", count);
		count++;
		k_msleep(500);
	}
	printk("[Thread A] 完成退出\n");
}

/* 线程 B 入口函数 */
void thread_b_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	int count = 0;

	while (count < 5) {
		printk("[Thread B] count = %d\n", count);
		count++;
		k_msleep(700);
	}
	printk("[Thread B] 完成退出\n");
}

/* 静态定义线程 A */
K_THREAD_DEFINE(thread_a, STACK_SIZE,
		thread_a_entry, NULL, NULL, NULL,
		THREAD_A_PRIORITY, 0, 0);

/* 静态定义线程 B */
K_THREAD_DEFINE(thread_b, STACK_SIZE,
		thread_b_entry, NULL, NULL, NULL,
		THREAD_B_PRIORITY, 0, 0);

int main(void)
{
	printk("=== 静态线程创建示例 ===\n");
	printk("Thread A 和 Thread B 已在系统启动时自动创建并运行\n");

	/* main 线程等待子线程完成 */
	k_thread_join(thread_a, K_FOREVER);
	k_thread_join(thread_b, K_FOREVER);

	printk("=== 所有线程执行完毕 ===\n");
	return 0;
}
