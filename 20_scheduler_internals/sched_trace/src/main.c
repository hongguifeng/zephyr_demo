/*
 * 调度器行为观察示例
 *
 * 通过打印时间戳和线程信息，观察调度器的行为：
 * - 优先级调度
 * - 时间片轮转
 * - 调度锁
 * - 线程状态查询
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024

/* 打印线程状态信息 */
static void print_thread_info(struct k_thread *thread, const char *label)
{
	printk("  [%s] prio=%d, state=0x%x, id=%p\n",
	       label,
	       k_thread_priority_get(thread),
	       thread->base.thread_state,
	       thread);
}

/* 高优先级线程 */
void high_prio_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[HIGH prio=3] 运行, uptime=%u\n", k_uptime_get_32());

	/* 演示调度锁：暂时禁止抢占 */
	printk("[HIGH] 获取调度锁...\n");
	k_sched_lock();

	printk("[HIGH] 调度锁已获取，执行临界操作\n");
	k_busy_wait(50000);  /* 50ms 不会被抢占 */

	printk("[HIGH] 释放调度锁\n");
	k_sched_unlock();

	/* 动态修改自己的优先级 */
	printk("[HIGH] 降低自身优先级: 3 → 8\n");
	k_thread_priority_set(k_current_get(), 8);
	printk("[HIGH] 当前优先级已变为 %d\n",
	       k_thread_priority_get(k_current_get()));

	k_msleep(100);
	printk("[HIGH] 完成\n");
}

/* 中优先级线程 */
void mid_prio_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[MID prio=5] 运行, uptime=%u\n", k_uptime_get_32());

	for (int i = 0; i < 3; i++) {
		printk("[MID] 工作 %d, uptime=%u\n", i, k_uptime_get_32());
		k_msleep(100);
	}

	printk("[MID] 完成\n");
}

/* 低优先级线程 */
void low_prio_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	printk("[LOW prio=7] 运行, uptime=%u\n", k_uptime_get_32());

	for (int i = 0; i < 3; i++) {
		printk("[LOW] 工作 %d, uptime=%u\n", i, k_uptime_get_32());

		/* 主动让出 CPU */
		printk("[LOW] k_yield()\n");
		k_yield();
	}

	printk("[LOW] 完成\n");
}

K_THREAD_DEFINE(high_thread, STACK_SIZE,
		high_prio_entry, NULL, NULL, NULL,
		3, 0, 500);  /* 500ms 延迟启动 */

K_THREAD_DEFINE(mid_thread, STACK_SIZE,
		mid_prio_entry, NULL, NULL, NULL,
		5, 0, 0);

K_THREAD_DEFINE(low_thread, STACK_SIZE,
		low_prio_entry, NULL, NULL, NULL,
		7, 0, 0);

int main(void)
{
	printk("=== 调度器行为观察示例 ===\n");
	printk("Main thread priority: %d\n",
	       k_thread_priority_get(k_current_get()));
	printk("Timeslice: %d ms\n", CONFIG_TIMESLICE_SIZE);
	printk("---\n\n");

	/* 打印初始线程状态 */
	printk("初始线程状态:\n");
	print_thread_info(mid_thread, "MID");
	print_thread_info(low_thread, "LOW");
	printk("\n");

	/* 等待所有线程完成 */
	k_thread_join(high_thread, K_FOREVER);
	k_thread_join(mid_thread, K_FOREVER);
	k_thread_join(low_thread, K_FOREVER);

	printk("\n=== 示例结束 ===\n");
	return 0;
}
