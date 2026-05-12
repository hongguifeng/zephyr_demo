/*
 * 中断处理示例
 *
 * 演示中断锁的使用以及 ISR 与线程的交互模式。
 * 使用信号量从"模拟中断"通知线程。
 *
 * 注意：QEMU cortex-m3 下无法直接触发硬件中断，
 * 本示例使用软件方式模拟中断场景，展示中断相关 API 的使用。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/irq.h>

#define STACK_SIZE 1024

/* 信号量：模拟 ISR -> 线程通知 */
K_SEM_DEFINE(irq_sem, 0, 1);

/* 共享数据（需要中断安全访问） */
static volatile uint32_t shared_data;
static volatile int isr_count;

/* 模拟 ISR 处理函数 */
static void simulated_isr_handler(void)
{
	isr_count++;
	shared_data = k_uptime_get_32();

	printk("[ISR] 中断触发 #%d, in_isr=%d, data=%u\n",
	       isr_count, k_is_in_isr(), shared_data);

	/* ISR 中释放信号量通知线程 */
	k_sem_give(&irq_sem);
}

/* 工作线程 - 等待中断通知后处理 */
void worker_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	int processed = 0;

	while (processed < 5) {
		/* 等待信号量（模拟等待中断） */
		if (k_sem_take(&irq_sem, K_MSEC(3000)) == 0) {
			processed++;
			printk("[Worker] 处理中断事件 #%d, data=%u\n",
			       processed, shared_data);
		} else {
			printk("[Worker] 等待超时\n");
			break;
		}
	}

	printk("[Worker] 共处理 %d 个中断事件\n", processed);
}

K_THREAD_DEFINE(worker, STACK_SIZE,
		worker_entry, NULL, NULL, NULL,
		5, 0, 0);

int main(void)
{
	printk("=== 中断处理示例 ===\n\n");

	/* 演示中断锁 */
	printk("--- 中断锁演示 ---\n");
	printk("关闭中断前: uptime=%u ms\n", k_uptime_get_32());

	unsigned int key = irq_lock();
	/* 临界区：中断被禁止 */
	uint32_t critical_data = shared_data;
	printk("临界区内 (中断已关闭): data=%u\n", critical_data);
	/* 尽量缩短临界区 */
	irq_unlock(key);

	printk("中断已恢复: uptime=%u ms\n\n", k_uptime_get_32());

	/* 模拟周期性中断触发 */
	printk("--- 模拟中断触发 ---\n");
	for (int i = 0; i < 5; i++) {
		k_msleep(500);
		/* 模拟中断发生 */
		simulated_isr_handler();
	}

	k_thread_join(worker, K_FOREVER);

	printk("\n=== 示例结束 ===\n");
	return 0;
}
