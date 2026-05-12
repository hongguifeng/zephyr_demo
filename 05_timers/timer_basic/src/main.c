/*
 * 内核定时器示例
 *
 * 演示单次定时器和周期定时器的使用。
 * 定时器回调在中断上下文执行。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* 周期定时器回调计数 */
static volatile int periodic_count;

/* 单次定时器过期回调 */
void oneshot_expiry(struct k_timer *timer)
{
	printk("[单次定时器] 触发! uptime=%u ms\n", k_uptime_get_32());
}

/* 周期定时器过期回调 */
void periodic_expiry(struct k_timer *timer)
{
	periodic_count++;
	printk("[周期定时器] 第 %d 次触发, uptime=%u ms\n",
	       periodic_count, k_uptime_get_32());
}

/* 周期定时器停止回调 */
void periodic_stop(struct k_timer *timer)
{
	printk("[周期定时器] 已停止，共触发 %d 次\n", periodic_count);
}

/* 定义定时器 */
K_TIMER_DEFINE(oneshot_timer, oneshot_expiry, NULL);
K_TIMER_DEFINE(periodic_timer, periodic_expiry, periodic_stop);

int main(void)
{
	printk("=== 内核定时器示例 ===\n");
	printk("启动时间: %u ms\n", k_uptime_get_32());

	/* 启动单次定时器：500ms 后触发 */
	printk("\n启动单次定时器 (500ms 延迟)...\n");
	k_timer_start(&oneshot_timer, K_MSEC(500), K_NO_WAIT);

	/* 启动周期定时器：200ms 初始延迟，300ms 周期 */
	printk("启动周期定时器 (200ms 初始延迟, 300ms 周期)...\n");
	k_timer_start(&periodic_timer, K_MSEC(200), K_MSEC(300));

	/* 使用 status_sync 等待定时器触发 */
	printk("\n--- 使用 k_timer_status_sync 等待 ---\n");
	for (int i = 0; i < 5; i++) {
		/* 阻塞等待直到定时器触发 */
		k_timer_status_sync(&periodic_timer);
		printk("[main] 周期定时器同步点 %d\n", i + 1);
	}

	/* 停止周期定时器 */
	k_timer_stop(&periodic_timer);

	/* 演示 uptime 和 cycle 计数 */
	printk("\n--- 时间测量 ---\n");
	uint32_t start_cycle = k_cycle_get_32();
	k_busy_wait(1000);  /* 忙等待 1000 微秒 */
	uint32_t end_cycle = k_cycle_get_32();
	printk("1000us busy_wait 消耗 %u cycles\n", end_cycle - start_cycle);

	int64_t uptime = k_uptime_get();
	printk("系统总运行时间: %lld ms\n", uptime);

	printk("\n=== 示例结束 ===\n");
	return 0;
}
