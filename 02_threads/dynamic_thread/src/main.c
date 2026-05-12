/*
 * 动态线程创建示例
 *
 * 使用 k_thread_create() 在运行时创建线程。
 * 演示参数传递和线程生命周期管理。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define NUM_THREADS 3
#define BASE_PRIORITY 5

/* 定义线程栈 */
K_THREAD_STACK_ARRAY_DEFINE(thread_stacks, NUM_THREADS, STACK_SIZE);

/* 线程控制块 */
static struct k_thread thread_data[NUM_THREADS];
static k_tid_t thread_ids[NUM_THREADS];

/* 线程入口函数 - 接收线程编号作为参数 */
void worker_entry(void *p1, void *p2, void *p3)
{
	int thread_num = POINTER_TO_INT(p1);
	int iterations = POINTER_TO_INT(p2);

	ARG_UNUSED(p3);

	printk("[Worker %d] 启动，将执行 %d 次迭代\n", thread_num, iterations);

	for (int i = 0; i < iterations; i++) {
		printk("[Worker %d] 迭代 %d/%d\n", thread_num, i + 1, iterations);
		k_msleep(200 * (thread_num + 1));
	}

	printk("[Worker %d] 完成退出\n", thread_num);
}

int main(void)
{
	printk("=== 动态线程创建示例 ===\n");

	/* 动态创建多个线程 */
	for (int i = 0; i < NUM_THREADS; i++) {
		thread_ids[i] = k_thread_create(
			&thread_data[i],           /* 线程控制块 */
			thread_stacks[i],          /* 线程栈 */
			STACK_SIZE,                /* 栈大小 */
			worker_entry,              /* 入口函数 */
			INT_TO_POINTER(i),         /* 参数1: 线程编号 */
			INT_TO_POINTER(3),         /* 参数2: 迭代次数 */
			NULL,                      /* 参数3: 未使用 */
			BASE_PRIORITY + i,         /* 优先级（依次降低） */
			0,                         /* 选项 */
			K_NO_WAIT);                /* 立即启动 */

		printk("创建线程 %d, tid=%p, 优先级=%d\n",
		       i, thread_ids[i], BASE_PRIORITY + i);
	}

	/* 等待所有线程完成 */
	for (int i = 0; i < NUM_THREADS; i++) {
		k_thread_join(&thread_data[i], K_FOREVER);
	}

	printk("=== 所有工作线程执行完毕 ===\n");
	return 0;
}
