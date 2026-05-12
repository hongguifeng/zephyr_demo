/*
 * 管道（Pipe）示例
 *
 * 演示字节流方式的数据传递。
 * 写入线程发送字符串流，读取线程逐块接收。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <string.h>

#define STACK_SIZE 1024
#define PIPE_BUF_SIZE 64

/* 定义管道，带 64 字节内部缓冲 */
K_PIPE_DEFINE(data_pipe, PIPE_BUF_SIZE, 4);

/* 写入线程 */
void writer_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	const char *messages[] = {
		"Hello from pipe!",
		"Zephyr RTOS rocks!",
		"Byte stream data",
		"END"
	};

	for (int i = 0; i < 4; i++) {
		size_t len = strlen(messages[i]) + 1;  /* 包含 null 终止符 */
		int ret = k_pipe_write(&data_pipe, (const uint8_t *)messages[i],
				      len, K_MSEC(1000));

		if (ret >= 0) {
			printk("[写入] 发送 %zu 字节: \"%s\"\n",
			       (size_t)ret, messages[i]);
		} else {
			printk("[写入] 发送失败: %d\n", ret);
		}

		k_msleep(500);
	}
}

/* 读取线程 */
void reader_entry(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	char buf[64];
	int msg_count = 0;

	while (1) {
		int ret = k_pipe_read(&data_pipe, (uint8_t *)buf,
				     sizeof(buf) - 1, K_MSEC(3000));

		if (ret > 0) {
			size_t bytes_read = (size_t)ret;
			buf[bytes_read] = '\0';
			msg_count++;
			printk("[读取] 收到 %zu 字节: \"%s\"\n",
			       bytes_read, buf);

			if (strcmp(buf, "END") == 0) {
				printk("[读取] 收到结束标记\n");
				break;
			}
		} else {
			printk("[读取] 超时或错误 (ret=%d)\n", ret);
			break;
		}
	}

	printk("[读取] 共接收 %d 条消息\n", msg_count);
}

K_THREAD_DEFINE(writer, STACK_SIZE,
		writer_entry, NULL, NULL, NULL,
		5, 0, 0);

K_THREAD_DEFINE(reader, STACK_SIZE,
		reader_entry, NULL, NULL, NULL,
		6, 0, 0);

int main(void)
{
	printk("=== 管道（Pipe）示例 ===\n");
	printk("管道缓冲区大小: %d bytes\n", PIPE_BUF_SIZE);
	printk("---\n");

	k_thread_join(writer, K_FOREVER);
	k_thread_join(reader, K_FOREVER);

	printk("=== 示例结束 ===\n");
	return 0;
}
