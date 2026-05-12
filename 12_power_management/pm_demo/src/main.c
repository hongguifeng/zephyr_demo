/*
 * 电源管理示例
 *
 * 演示系统电源管理的基本概念。
 * 线程空闲时系统自动进入低功耗模式。
 *
 * 注意：QEMU 下电源管理行为是模拟的，
 * 实际功耗效果需要在硬件上用功耗分析仪测量。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/pm/pm.h>
#include <zephyr/pm/policy.h>

#define STACK_SIZE 1024

/* 工作线程 - 周期性执行任务 */
void worker_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	for (int i = 0; i < 5; i++) {
		printk("[Worker] 执行任务 %d (uptime=%u ms)\n",
		       i, k_uptime_get_32());

		/* 模拟工作 */
		k_busy_wait(10000);  /* 10ms 忙等 */

		/* 休眠期间系统可能进入低功耗 */
		printk("[Worker] 休眠 2 秒 (系统可能进入低功耗)...\n");
		k_msleep(2000);
	}

	printk("[Worker] 完成\n");
}

K_THREAD_DEFINE(worker, STACK_SIZE,
		worker_entry, NULL, NULL, NULL,
		5, 0, 0);

int main(void)
{
	printk("=== 电源管理示例 ===\n");
	printk("电源管理已启用: CONFIG_PM=%d\n", IS_ENABLED(CONFIG_PM));
	printk("当所有线程休眠时，内核 idle 线程将触发电源管理策略\n");
	printk("---\n\n");

	/* 等待工作线程完成 */
	k_thread_join(worker, K_FOREVER);

	printk("\n--- 电源管理概念总结 ---\n");
	printk("1. 内核 idle 线程自动调用 pm_policy 选择低功耗状态\n");
	printk("2. 选择依据：最近的唤醒事件和各状态的退出延迟\n");
	printk("3. 设备 PM：外设可在不使用时独立关电\n");
	printk("4. 唤醒源：中断、定时器、GPIO 等可唤醒系统\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
