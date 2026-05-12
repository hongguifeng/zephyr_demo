/*
 * FIFO 示例
 *
 * 使用 FIFO 传递不同大小的命令消息。
 * 演示零拷贝的指针传递方式。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024

/* FIFO 数据项必须以 void* 开头（供内核链表使用） */
struct cmd_item {
	void *fifo_reserved;   /* 必须是第一个字段 */
	uint8_t cmd_type;
	uint32_t param;
	char description[32];
};

/* 定义 FIFO */
K_FIFO_DEFINE(cmd_fifo);

/* 静态分配的命令缓冲区（避免动态内存分配） */
static struct cmd_item cmd_pool[10];
static int pool_idx;

/* 命令发送线程 */
void sender_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	const char *cmds[] = {"LED_ON", "MOTOR_FWD", "BEEP", "LED_OFF", "MOTOR_STOP"};
	uint8_t types[] = {1, 2, 3, 1, 2};
	uint32_t params[] = {100, 500, 200, 0, 0};

	for (int i = 0; i < 5; i++) {
		struct cmd_item *item = &cmd_pool[pool_idx++];

		item->cmd_type = types[i];
		item->param = params[i];
		snprintf(item->description, sizeof(item->description), "%s", cmds[i]);

		printk("[发送者] 发送命令: type=%d, param=%u, desc=%s\n",
		       item->cmd_type, item->param, item->description);

		/* 放入 FIFO（非阻塞，立即返回） */
		k_fifo_put(&cmd_fifo, item);

		k_msleep(300);
	}

	printk("[发送者] 所有命令已发送\n");
}

/* 命令接收处理线程 */
void receiver_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	int processed = 0;

	while (processed < 5) {
		/* 从 FIFO 获取数据（阻塞等待） */
		struct cmd_item *item = k_fifo_get(&cmd_fifo, K_MSEC(2000));

		if (item != NULL) {
			processed++;
			printk("[接收者] 处理命令 #%d: %s (type=%d, param=%u)\n",
			       processed, item->description,
			       item->cmd_type, item->param);

			/* 模拟命令执行 */
			k_msleep(100);
		} else {
			printk("[接收者] 等待超时\n");
			break;
		}
	}

	printk("[接收者] 共处理 %d 条命令\n", processed);
}

K_THREAD_DEFINE(sender, STACK_SIZE,
		sender_entry, NULL, NULL, NULL,
		5, 0, 0);

K_THREAD_DEFINE(receiver, STACK_SIZE,
		receiver_entry, NULL, NULL, NULL,
		6, 0, 0);

int main(void)
{
	printk("=== FIFO 示例 - 命令队列 ===\n");
	printk("---\n");

	k_thread_join(sender, K_FOREVER);
	k_thread_join(receiver, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
