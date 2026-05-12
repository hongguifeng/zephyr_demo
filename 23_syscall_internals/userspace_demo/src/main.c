/*
 * 系统调用机制演示
 *
 * 本示例解释 Zephyr 系统调用的概念和流程。
 * 由于 QEMU cortex-m3 对用户态支持有限，
 * 本示例在内核态运行但解释 syscall 机制。
 *
 * 完整用户态示例需要：
 *   CONFIG_USERSPACE=y
 *   支持 MPU 的板卡（如 nucleo_f411re）
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024

K_SEM_DEFINE(demo_sem, 0, 1);

int main(void)
{
	printk("=== 系统调用机制演示 ===\n\n");

	/* 解释 syscall 流程 */
	printk("--- Syscall 机制解析 ---\n\n");

	printk("以 k_sem_take() 为例：\n\n");

	printk("用户态调用路径:\n");
	printk("  1. app 调用 k_sem_take(&sem, timeout)\n");
	printk("  2. 内联检查: _is_user_context()?\n");
	printk("  3. 是 → arch_syscall_invoke2(sem, timeout, ID)\n");
	printk("  4. ARM: 执行 SVC #0 指令\n");
	printk("  5. 触发 SVC 异常，硬件切换到特权模式\n");
	printk("  6. z_arm_svc handler 查表\n");
	printk("  7. 调用 z_vrfy_k_sem_take() 验证参数\n");
	printk("  8. 验证通过 → z_impl_k_sem_take() 执行\n");
	printk("  9. 返回用户态\n\n");

	printk("内核态调用路径 (无开销):\n");
	printk("  1. app 调用 k_sem_take(&sem, timeout)\n");
	printk("  2. 内联检查: _is_user_context()?\n");
	printk("  3. 否 → 直接调用 z_impl_k_sem_take()\n");
	printk("  (无 SVC，无验证，零额外开销)\n\n");

	/* 实际演示 - 当前在内核态 */
	printk("--- 实际调用演示 (内核态) ---\n");
	printk("当前运行模式: 内核态 (直接调用路径)\n\n");

	/* k_sem_give - 在内核态直接调用 z_impl */
	printk("调用 k_sem_give(&demo_sem)...\n");
	k_sem_give(&demo_sem);
	printk("信号量计数: %u\n", k_sem_count_get(&demo_sem));

	/* k_sem_take */
	printk("调用 k_sem_take(&demo_sem, K_NO_WAIT)...\n");
	int ret = k_sem_take(&demo_sem, K_NO_WAIT);
	printk("结果: %d (%s)\n", ret, ret == 0 ? "成功" : "失败");
	printk("信号量计数: %u\n\n", k_sem_count_get(&demo_sem));

	/* 内核对象验证概念 */
	printk("--- 内核对象验证 ---\n");
	printk("用户态下，内核维护对象表:\n");
	printk("  - 每个 k_sem/k_mutex/k_thread 注册到全局表\n");
	printk("  - syscall 时验证: 指针是否指向合法对象\n");
	printk("  - 验证: 调用线程是否有该对象的权限\n");
	printk("  - 失败: 触发 k_oops() → 终止违规线程\n\n");

	printk("--- 配置说明 ---\n");
	printk("启用用户态需要:\n");
	printk("  CONFIG_USERSPACE=y\n");
	printk("  CONFIG_ARM_MPU=y (ARM 平台)\n");
	printk("  支持 MPU 的 SoC\n");
	printk("  线程需标记为 K_USER:\n");
	printk("    k_thread_create(..., K_USER, ...);\n");

	printk("\n=== 示例结束 ===\n");
	return 0;
}
