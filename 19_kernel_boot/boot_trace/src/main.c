/*
 * 内核启动流程追踪示例
 *
 * 通过 SYS_INIT 注册不同初始化级别的函数，
 * 观察 Zephyr 启动过程中各阶段的执行顺序。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/init.h>
#include <zephyr/device.h>

/* PRE_KERNEL_1 级初始化 */
static int early_init_1(void)
{
	/* 注意：此时 printk 可能尚未可用（取决于驱动初始化顺序） */
	printk("[INIT] PRE_KERNEL_1 priority 10 执行\n");
	return 0;
}

static int early_init_2(void)
{
	printk("[INIT] PRE_KERNEL_1 priority 50 执行\n");
	return 0;
}

/* PRE_KERNEL_2 级初始化 */
static int pre_kernel_2_init(void)
{
	printk("[INIT] PRE_KERNEL_2 priority 30 执行\n");
	return 0;
}

/* POST_KERNEL 级初始化 */
static int post_kernel_init(void)
{
	printk("[INIT] POST_KERNEL priority 50 执行\n");
	printk("[INIT]   此时内核已完全初始化，可使用所有内核 API\n");
	return 0;
}

/* APPLICATION 级初始化 */
static int app_init(void)
{
	printk("[INIT] APPLICATION priority 90 执行\n");
	printk("[INIT]   这是 main() 之前最后的初始化机会\n");
	return 0;
}

/* 注册各级别初始化函数 */
SYS_INIT(early_init_1, PRE_KERNEL_1, 10);
SYS_INIT(early_init_2, PRE_KERNEL_1, 50);
SYS_INIT(pre_kernel_2_init, PRE_KERNEL_2, 30);
SYS_INIT(post_kernel_init, POST_KERNEL, 50);
SYS_INIT(app_init, APPLICATION, 90);

int main(void)
{
	printk("\n=== 内核启动流程追踪 ===\n");
	printk("main() 开始执行\n\n");

	/* 打印启动信息 */
	printk("--- 系统信息 ---\n");
	printk("Board: %s\n", CONFIG_BOARD);
	printk("Main thread ID: %p\n", k_current_get());
	printk("Main thread priority: %d\n",
	       k_thread_priority_get(k_current_get()));
	printk("System uptime at main: %u ms\n", k_uptime_get_32());

	/* 打印内存布局 */
	printk("\n--- 启动顺序总结 ---\n");
	printk("1. CPU Reset → 向量表 → Reset_Handler\n");
	printk("2. .bss 清零, .data 拷贝\n");
	printk("3. z_cstart(): 内核初始化\n");
	printk("4. PRE_KERNEL_1 初始化 (设备驱动早期)\n");
	printk("5. PRE_KERNEL_2 初始化 (设备驱动)\n");
	printk("6. POST_KERNEL 初始化 (需要内核服务的模块)\n");
	printk("7. 创建 main/idle 线程, 启动调度器\n");
	printk("8. APPLICATION 初始化\n");
	printk("9. main() 执行\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
