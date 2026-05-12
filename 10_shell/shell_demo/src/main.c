/*
 * Shell 子系统示例
 *
 * 注册自定义 shell 命令，演示命令层级和参数处理。
 * 运行后在终端输入 'help' 查看可用命令。
 *
 * 自定义命令：
 *   demo status      - 显示系统状态
 *   demo led on/off  - 控制虚拟 LED
 *   demo count <n>   - 计数到 n
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/shell/shell.h>
#include <stdlib.h>

/* 虚拟 LED 状态 */
static bool led_state;

/* 命令处理函数：显示状态 */
static int cmd_status(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	shell_print(sh, "=== 系统状态 ===");
	shell_print(sh, "Board: %s", CONFIG_BOARD);
	shell_print(sh, "Uptime: %u ms", k_uptime_get_32());
	shell_print(sh, "LED: %s", led_state ? "ON" : "OFF");
	shell_print(sh, "Thread count: (use 'kernel threads' to view)");

	return 0;
}

/* 命令处理函数：LED ON */
static int cmd_led_on(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	led_state = true;
	shell_print(sh, "LED 已打开");
	return 0;
}

/* 命令处理函数：LED OFF */
static int cmd_led_off(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	led_state = false;
	shell_print(sh, "LED 已关闭");
	return 0;
}

/* 命令处理函数：计数 */
static int cmd_count(const struct shell *sh, size_t argc, char **argv)
{
	if (argc < 2) {
		shell_error(sh, "用法: demo count <数字>");
		return -EINVAL;
	}

	int n = atoi(argv[1]);
	if (n <= 0 || n > 100) {
		shell_error(sh, "请输入 1-100 之间的数字");
		return -EINVAL;
	}

	shell_print(sh, "从 1 计数到 %d:", n);
	for (int i = 1; i <= n; i++) {
		shell_print(sh, "  %d", i);
		k_msleep(100);
	}
	shell_print(sh, "完成!");

	return 0;
}

/* LED 子命令集 */
SHELL_STATIC_SUBCMD_SET_CREATE(sub_led,
	SHELL_CMD(on, NULL, "打开 LED", cmd_led_on),
	SHELL_CMD(off, NULL, "关闭 LED", cmd_led_off),
	SHELL_SUBCMD_SET_END
);

/* demo 子命令集 */
SHELL_STATIC_SUBCMD_SET_CREATE(sub_demo,
	SHELL_CMD(status, NULL, "显示系统状态", cmd_status),
	SHELL_CMD(led, &sub_led, "LED 控制 (on/off)", NULL),
	SHELL_CMD(count, NULL, "计数到 N (demo count <n>)", cmd_count),
	SHELL_SUBCMD_SET_END
);

/* 注册顶级命令 'demo' */
SHELL_CMD_REGISTER(demo, &sub_demo, "教程演示命令", NULL);

int main(void)
{
	printk("=== Shell 子系统示例 ===\n");
	printk("输入 'help' 查看可用命令\n");
	printk("输入 'demo status' 查看状态\n");
	printk("输入 'demo led on' 打开虚拟 LED\n");
	printk("输入 'demo count 5' 计数到 5\n");
	printk("---\n");

	/* Shell 在后台自动运行，main 可以做其他事 */
	return 0;
}
