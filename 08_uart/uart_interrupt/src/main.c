/*
 * UART 中断驱动模式示例
 *
 * 使用中断方式接收串口数据，接收到换行符时处理完整的一行。
 * 演示环形缓冲区 + 中断回调的典型用法。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <string.h>

#define RING_BUF_SIZE 128
#define MSG_SIZE 64

const struct device *const uart_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

/* 接收缓冲区 */
static uint8_t rx_buf[RING_BUF_SIZE];
static volatile int rx_head;
static volatile int rx_count;

/* 消息队列用于通知主线程 */
K_MSGQ_DEFINE(uart_msgq, MSG_SIZE, 4, 4);

/* UART 中断回调 */
static void uart_isr_callback(const struct device *dev, void *user_data)
{
	ARG_UNUSED(user_data);

	if (!uart_irq_update(dev)) {
		return;
	}

	/* 处理接收中断 */
	if (uart_irq_rx_ready(dev)) {
		uint8_t ch;
		while (uart_fifo_read(dev, &ch, 1) == 1) {
			if (rx_count < RING_BUF_SIZE) {
				rx_buf[rx_head] = ch;
				rx_head = (rx_head + 1) % RING_BUF_SIZE;
				rx_count++;

				/* 收到换行符，组装消息发送到队列 */
				if (ch == '\n' || ch == '\r') {
					static char msg[MSG_SIZE];
					int len = (rx_count < MSG_SIZE) ?
						  rx_count : MSG_SIZE - 1;

					/* 从缓冲区取出数据 */
					int start = (rx_head - rx_count +
						     RING_BUF_SIZE) %
						    RING_BUF_SIZE;
					for (int i = 0; i < len - 1; i++) {
						msg[i] = rx_buf[(start + i) %
								RING_BUF_SIZE];
					}
					msg[len - 1] = '\0';
					rx_count = 0;
					rx_head = 0;

					k_msgq_put(&uart_msgq, msg,
						   K_NO_WAIT);
				}
			}
		}
	}
}

int main(void)
{
	printk("=== UART 中断驱动模式示例 ===\n");

	if (!device_is_ready(uart_dev)) {
		printk("错误: UART 设备未就绪\n");
		return -1;
	}

	/* 设置中断回调 */
	int ret = uart_irq_callback_user_data_set(uart_dev, uart_isr_callback, NULL);
	if (ret < 0) {
		if (ret == -ENOTSUP) {
			printk("警告: 中断驱动模式不支持\n");
		} else {
			printk("错误: 设置回调失败 (%d)\n", ret);
		}
		/* 回退到简单演示 */
		printk("使用轮询模式演示...\n");
		for (int i = 0; i < 3; i++) {
			printk("UART 消息 %d\n", i);
			k_msleep(500);
		}
		printk("=== 示例结束 ===\n");
		return 0;
	}

	/* 使能接收中断 */
	uart_irq_rx_enable(uart_dev);
	printk("UART 接收中断已使能\n");
	printk("请输入文本 (回车发送)，输入 'quit' 退出\n");
	printk("---\n");

	/* 主循环：处理接收到的消息 */
	char recv_msg[MSG_SIZE];
	int timeout_count = 0;

	while (timeout_count < 10) {
		if (k_msgq_get(&uart_msgq, recv_msg, K_MSEC(2000)) == 0) {
			if (strlen(recv_msg) > 0) {
				printk("收到: \"%s\" (长度=%zu)\n",
				       recv_msg, strlen(recv_msg));

				if (strcmp(recv_msg, "quit") == 0) {
					break;
				}
			}
			timeout_count = 0;
		} else {
			timeout_count++;
			printk("等待输入... (%d/10)\n", timeout_count);
		}
	}

	uart_irq_rx_disable(uart_dev);
	printk("\n=== 示例结束 ===\n");
	return 0;
}
