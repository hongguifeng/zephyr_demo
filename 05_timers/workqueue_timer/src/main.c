/*
 * 工作队列 + 定时器示例
 *
 * 定时器回调在中断上下文执行，不适合耗时操作。
 * 本示例演示：定时器触发 -> 提交工作项到工作队列 -> 线程上下文执行。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024

/* 工作项 */
static struct k_work my_work;
static volatile int work_count;

/* 工作处理函数（线程上下文，可以阻塞） */
void work_handler(struct k_work *work)
{
	work_count++;
	printk("[工作队列] 处理工作项 #%d (线程上下文, uptime=%u ms)\n",
	       work_count, k_uptime_get_32());

	/* 这里可以执行耗时操作 */
	k_msleep(50);
	printk("[工作队列] 工作项 #%d 完成\n", work_count);
}

/* 定时器回调（中断上下文） */
void timer_expiry(struct k_timer *timer)
{
	/* 不在中断中做耗时操作，而是提交工作项 */
	k_work_submit(&my_work);
}

K_TIMER_DEFINE(work_timer, timer_expiry, NULL);

int main(void)
{
	printk("=== 工作队列 + 定时器示例 ===\n");
	printk("定时器每 500ms 触发，提交工作到系统工作队列\n");
	printk("---\n");

	/* 初始化工作项 */
	k_work_init(&my_work, work_handler);

	/* 启动周期定时器 */
	k_timer_start(&work_timer, K_MSEC(500), K_MSEC(500));

	/* 等待执行一段时间 */
	k_msleep(3000);

	/* 停止定时器 */
	k_timer_stop(&work_timer);
	printk("\n定时器已停止，共执行 %d 次工作\n", work_count);

	/* 确保最后的工作项完成 */
	k_msleep(200);

	printk("=== 示例结束 ===\n");
	return 0;
}
