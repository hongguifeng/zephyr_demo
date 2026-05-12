# Zephyr Demo 验证报告

## 验证范围

本报告记录了教程仓库中所有可构建示例在 2026-05-08 的一次完整验证结果。

验证方式：

- 所有示例均执行 `west build -b <board> -p always`
- QEMU 示例额外执行 `timeout 8 west build -t run`
- 板级硬件相关示例仅验证编译，不在当前环境运行

## 验证环境

- 操作系统：Linux
- Zephyr 源码：main 分支
- 运行输出版本：4.4.99
- west：1.5.0
- Zephyr SDK：1.0.0
- CMake：3.28.3
- Ninja：1.11.1
- QEMU：8.2.2

## 总结

- 32/32 个示例编译通过
- 29/29 个 QEMU 示例成功启动
- 3/3 个硬件相关示例完成编译验证

硬件相关示例：

- `07_gpio_device/blinky`
- `09_i2c_spi/i2c_scan`
- `09_i2c_spi/spi_basic`

这些示例统一使用 `nucleo_f411re` 作为验证板卡。

## 为适配当前 Zephyr 所做的兼容性修正

- `02_threads/priority`：移除了不再允许用户直接赋值的内部 Kconfig 符号 `CONFIG_PREEMPT_ENABLED`
- `04_data_passing/pipe`：移除了过时的 `CONFIG_PIPES`，并将示例切换到当前可用的 `k_pipe_write()` / `k_pipe_read()` API
- `22_irq_internals/irq_demo`：为 `irq_offload()` 示例补充 `CONFIG_TEST=y`

## 验证结果明细

| 示例 | Board | Build | Run |
|------|-------|-------|-----|
| `01_getting_started/hello_world` | `qemu_cortex_m3` | OK | OK |
| `02_threads/dynamic_thread` | `qemu_cortex_m3` | OK | OK |
| `02_threads/priority` | `qemu_cortex_m3` | OK | OK |
| `02_threads/static_thread` | `qemu_cortex_m3` | OK | OK |
| `02_threads/timeslice` | `qemu_cortex_m3` | OK | OK |
| `03_synchronization/condvar` | `qemu_cortex_m3` | OK | OK |
| `03_synchronization/mutex` | `qemu_cortex_m3` | OK | OK |
| `03_synchronization/semaphore` | `qemu_cortex_m3` | OK | OK |
| `04_data_passing/fifo` | `qemu_cortex_m3` | OK | OK |
| `04_data_passing/msgq` | `qemu_cortex_m3` | OK | OK |
| `04_data_passing/pipe` | `qemu_cortex_m3` | OK | OK |
| `05_timers/timer_basic` | `qemu_cortex_m3` | OK | OK |
| `05_timers/workqueue_timer` | `qemu_cortex_m3` | OK | OK |
| `06_interrupts/software_irq` | `qemu_cortex_m3` | OK | OK |
| `07_gpio_device/blinky` | `nucleo_f411re` | OK | SKIP |
| `07_gpio_device/gpio_basic` | `qemu_cortex_m3` | OK | OK |
| `08_uart/uart_interrupt` | `qemu_cortex_m3` | OK | OK |
| `08_uart/uart_polling` | `qemu_cortex_m3` | OK | OK |
| `09_i2c_spi/i2c_scan` | `nucleo_f411re` | OK | SKIP |
| `09_i2c_spi/spi_basic` | `nucleo_f411re` | OK | SKIP |
| `10_shell/shell_demo` | `qemu_cortex_m3` | OK | OK |
| `11_logging/log_demo` | `qemu_cortex_m3` | OK | OK |
| `12_power_management/pm_demo` | `qemu_cortex_m3` | OK | OK |
| `14_build_system/multi_board` | `qemu_cortex_m3` | OK | OK |
| `15_devicetree/overlay_demo` | `qemu_cortex_m3` | OK | OK |
| `16_kconfig/kconfig_demo` | `qemu_cortex_m3` | OK | OK |
| `19_kernel_boot/boot_trace` | `qemu_cortex_m3` | OK | OK |
| `20_scheduler_internals/sched_trace` | `qemu_cortex_m3` | OK | OK |
| `21_memory_internals/mem_demo` | `qemu_cortex_m3` | OK | OK |
| `22_irq_internals/irq_demo` | `qemu_cortex_m3` | OK | OK |
| `23_syscall_internals/userspace_demo` | `qemu_cortex_m3` | OK | OK |
| `24_driver_internals/driver_demo` | `qemu_cortex_m3` | OK | OK |