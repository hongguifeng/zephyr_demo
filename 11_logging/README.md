# 第十一章：日志系统

## 概述

Zephyr 日志系统（Logging）提供结构化、多级别的日志输出：

- **四个级别**：ERR, WRN, INF, DBG
- **模块化**：每个模块可独立注册和配置级别
- **多后端**：UART, RTT, 文件系统等
- **延迟输出**：可配置为异步模式，减少对实时性的影响
- **格式化**：支持 hexdump、自定义格式

## 与 printk 的区别

| 特性 | printk | LOG_xxx |
|------|--------|---------|
| 级别控制 | 无 | 有(ERR/WRN/INF/DBG) |
| 模块过滤 | 无 | 有 |
| 运行时级别调整 | 无 | 有 |
| 时间戳 | 无 | 有 |
| 编译裁剪 | 手动 | 自动 |
| 性能影响 | 同步阻塞 | 可异步 |

## 编译运行

```bash
cd 11_logging/log_demo
west build -b qemu_cortex_m3
west build -t run
```

## 常用 API

| API | 说明 |
|-----|------|
| `LOG_MODULE_REGISTER(name, level)` | 注册日志模块 |
| `LOG_MODULE_DECLARE(name, level)` | 声明已注册模块（多文件） |
| `LOG_ERR(fmt, ...)` | 错误级别日志 |
| `LOG_WRN(fmt, ...)` | 警告级别日志 |
| `LOG_INF(fmt, ...)` | 信息级别日志 |
| `LOG_DBG(fmt, ...)` | 调试级别日志 |
| `LOG_HEXDUMP_INF(data, len, msg)` | 十六进制转储 |
