# 第十二章：电源管理

## 概述

Zephyr 电源管理支持：

- **系统级电源管理**：自动进入低功耗模式
- **设备级电源管理**：单独管理外设电源状态
- **策略可定制**：通过 policy 函数决定进入哪种低功耗状态

## 系统电源状态

```
Active --> Runtime Idle --> Suspend-to-Idle --> Standby --> Suspend-to-RAM
  ^          (浅睡)           (深睡)            (待机)       (挂起到内存)
  |_________|_________________|_________________|_______________|
                          唤醒事件
```

## 编译运行

```bash
cd 12_power_management/pm_demo
west build -b qemu_cortex_m3
west build -t run
```

**注意**：电源管理的实际效果需要在真实硬件上观察功耗变化。
QEMU 下仅演示 API 调用流程。

## 常用配置

```
CONFIG_PM=y                    # 启用电源管理
CONFIG_PM_DEVICE=y             # 启用设备电源管理
CONFIG_PM_DEVICE_RUNTIME=y     # 启用运行时设备电源管理
```
