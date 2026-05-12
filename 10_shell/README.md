# 第十章：Shell 子系统

## 概述

Zephyr Shell 提供交互式命令行接口，类似 Linux shell：

- 支持自定义命令注册
- 命令补全（Tab）
- 命令历史
- 子命令层级
- 多种后端（UART, RTT, Telnet）

## 关键特性

- **模块化**：每个子系统可独立注册命令
- **内置命令**：kernel, device, log 等
- **参数解析**：支持位置参数和选项

## 编译运行

```bash
cd 10_shell/shell_demo
west build -b qemu_cortex_m3
west build -t run
```

在 QEMU 终端中输入命令交互。

## 常用 API

| API | 说明 |
|-----|------|
| `SHELL_CMD_REGISTER(name, subcmd, help, handler)` | 注册顶级命令 |
| `SHELL_STATIC_SUBCMD_SET_CREATE(name, ...)` | 创建子命令集 |
| `shell_print(sh, fmt, ...)` | 向 shell 输出 |
| `shell_error(sh, fmt, ...)` | 输出错误信息 |
| `shell_warn(sh, fmt, ...)` | 输出警告信息 |
