/*
 * Zephyr Hello World 示例
 *
 * 演示最基本的 Zephyr 应用程序结构。
 * 运行平台：qemu_cortex_m3 / nucleo_f411re
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/version.h>

int main(void)
{
	printk("Hello World! %s\n", CONFIG_BOARD);
	printk("Thread ID: %p\n", k_current_get());
	printk("Zephyr version: %d.%d.%d\n",
	       SYS_KERNEL_VER_MAJOR(sys_kernel_version_get()),
	       SYS_KERNEL_VER_MINOR(sys_kernel_version_get()),
	       SYS_KERNEL_VER_PATCHLEVEL(sys_kernel_version_get()));

	return 0;
}
