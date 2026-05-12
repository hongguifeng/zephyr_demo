/*
 * 中断子系统内部机制示例
 *
 * 使用 irq_offload() 在真正的中断上下文中执行代码，
 * 演示中断与线程的交互。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/irq.h>
#include <zephyr/irq_offload.h>

#define STACK_SIZE 1024

static K_SEM_DEFINE(isr_sem, 0, 1);
static volatile uint32_t isr_timestamp;
static volatile int isr_invocations;

/* 在中断上下文中执行的函数 */
static void my_isr_offload(const void *param)
{
	int val = POINTER_TO_INT(param);

	isr_invocations++;
	isr_timestamp = k_uptime_get_32();

	printk("[ISR] 中断上下文执行! param=%d, k_is_in_isr()=%d\n",
	       val, k_is_in_isr());
	printk("[ISR] 中断嵌套深度: 通过 IPSR 寄存器判断\n");

	/* ISR 中释放信号量通知线程 */
	k_sem_give(&isr_sem);
}

/* 等待线程 */
void waiter_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[Waiter] 等待 ISR 信号量...\n");

	if (k_sem_take(&isr_sem, K_MSEC(5000)) == 0) {
		printk("[Waiter] 收到 ISR 通知! timestamp=%u\n",
		       isr_timestamp);
	} else {
		printk("[Waiter] 超时\n");
	}
}

K_THREAD_DEFINE(waiter, STACK_SIZE,
		waiter_entry, NULL, NULL, NULL,
		5, 0, 0);

int main(void)
{
	printk("=== 中断子系统内部机制示例 ===\n\n");

	/* 验证当前在线程上下文 */
	printk("当前上下文: k_is_in_isr()=%d (0=线程)\n", k_is_in_isr());

	/* 使用中断锁保护临界区 */
	printk("\n--- 中断锁机制 ---\n");
	printk("irq_lock() 在 Cortex-M 上设置 BASEPRI/PRIMASK\n");

	unsigned int key = irq_lock();
	printk("中断已锁定 (key=0x%x)\n", key);
	/* 临界区 - 不可被中断 */
	volatile int x = 0;
	for (int i = 0; i < 100; i++) {
		x += i;
	}
	irq_unlock(key);
	printk("中断已解锁, x=%d\n", x);

	/* 使用 irq_offload 在中断上下文执行 */
	printk("\n--- irq_offload 触发真实中断 ---\n");
	k_msleep(100);  /* 让 waiter 线程先运行 */

	irq_offload(my_isr_offload, (const void *)42);

	printk("\n[Main] irq_offload 返回，回到线程上下文\n");
	printk("[Main] ISR 被调用了 %d 次\n", isr_invocations);

	/* 再次触发 */
	printk("\n--- 第二次 irq_offload ---\n");
	irq_offload(my_isr_offload, (const void *)99);

	k_thread_join(waiter, K_FOREVER);

	/* 总结 */
	printk("\n--- 中断处理流程总结 ---\n");
	printk("1. 中断触发 → 硬件保存 R0-R3,R12,LR,PC,xPSR\n");
	printk("2. 跳转到 _isr_wrapper\n");
	printk("3. 查 _sw_isr_table[] 获取 ISR 函数指针\n");
	printk("4. 调用 ISR\n");
	printk("5. ISR 返回后检查是否需要重调度\n");
	printk("6. 如需重调度，触发 PendSV\n");
	printk("7. PendSV 执行上下文切换\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
