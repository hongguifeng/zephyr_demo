/*
 * UART 轮询模式示例
 *
 * 演示使用轮询方式进行串口通信。
 * 发送字符串并尝试接收回显。
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <string.h>

/* 通过设备树获取 UART 设备（通常 uart0 是控制台） */
const struct device *const uart_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

/* 通过轮询方式发送字符串 */
static void uart_send_string(const struct device *dev, const char *str)
{
	while (*str) {
		uart_poll_out(dev, *str++);
	}
}

int main(void)
{
	printk("=== UART 轮询模式示例 ===\n");

	/* 检查设备就绪 */
	if (!device_is_ready(uart_dev)) {
		printk("错误: UART 设备未就绪\n");
		return -1;
	}
	printk("UART 设备: %s 已就绪\n", uart_dev->name);

	/* 发送测试字符串 */
	const char *messages[] = {
		"Hello UART!\r\n",
		"Zephyr RTOS polling mode\r\n",
		"Message 3\r\n",
	};

	for (int i = 0; i < 3; i++) {
		printk("发送: %s", messages[i]);
		uart_send_string(uart_dev, messages[i]);
		k_msleep(100);
	}

	/* 尝试接收数据（非阻塞） */
	printk("\n尝试接收数据 (2秒超时)...\n");
	uint32_t start = k_uptime_get_32();

	while ((k_uptime_get_32() - start) < 2000) {
		unsigned char ch;
		int ret = uart_poll_in(uart_dev, &ch);
		if (ret == 0) {
			printk("收到: 0x%02X ('%c')\n", ch,
			       (ch >= 32 && ch < 127) ? ch : '.');
		}
		k_msleep(10);
	}

	printk("\n=== 示例结束 ===\n");
	return 0;
}
