# 第十七章：West 工具详解

## 概述

West 是 Zephyr 的"瑞士军刀"工具，主要功能：

1. **多仓库管理**：管理 Zephyr 及其依赖模块
2. **构建命令**：封装 CMake 构建流程
3. **烧录调试**：统一的 flash/debug 接口
4. **扩展命令**：支持自定义扩展

## west.yml（Manifest 文件）

```yaml
# zephyr/west.yml
manifest:
  remotes:
    - name: zephyrproject-rtos
      url-base: https://github.com/zephyrproject-rtos

  projects:
    - name: cmsis
      revision: v5.9.0
      path: modules/hal/cmsis
      remote: zephyrproject-rtos
    - name: hal_stm32
      revision: v3.5.0
      path: modules/hal/stm32
      remote: zephyrproject-rtos
    - name: mbedtls
      revision: v3.4.0
      path: modules/crypto/mbedtls
      remote: zephyrproject-rtos

  self:
    path: zephyr
```

## 常用命令

### 仓库管理

```bash
# 初始化工作区
west init [-m URL] [--mr BRANCH] <directory>

# 更新所有模块
west update

# 查看模块状态
west list

# 显示 manifest 信息
west manifest --resolve
```

### 构建

```bash
# 基本构建
west build -b <board> [source_dir]

# 增量构建（已有 build 目录）
west build

# 清理后重新构建
west build -p auto -b <board>

# 指定构建目录
west build -b <board> -d build_debug

# 传递 CMake 参数
west build -b <board> -- -DCONFIG_DEBUG=y
```

### 烧录和调试

```bash
# 烧录
west flash

# 指定 runner
west flash --runner jlink
west flash --runner openocd
west flash --runner stm32cubeprogrammer

# 调试（启动 GDB）
west debug

# 仅启动 GDB server
west debugserver

# 附加到运行中的目标
west attach
```

### 实用命令

```bash
# 运行（QEMU 等模拟器）
west build -t run

# 查看板卡列表
west boards

# 打开配置菜单
west build -t menuconfig

# 内存报告
west build -t ram_report
west build -t rom_report

# 生成 compile_commands.json
west build -- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

## 自定义 West 扩展

### 创建自定义命令

```python
# scripts/west_commands/my_command.py
from west.commands import WestCommand

class MyCommand(WestCommand):
    def __init__(self):
        super().__init__(
            'my-cmd',
            'my custom command',
            'Detailed description here'
        )

    def do_add_parser(self, parser_adder):
        parser = parser_adder.add_parser(self.name, help=self.help)
        parser.add_argument('--verbose', action='store_true')
        return parser

    def do_run(self, args, unknown):
        self.inf("Running my custom command!")
```

### 注册到 west.yml

```yaml
manifest:
  self:
    path: zephyr
    west-commands: scripts/west-commands.yml
```

## 多工作区管理

```bash
# 工作区结构
zephyrproject/
├── .west/
│   └── config        # West 配置
├── zephyr/           # Zephyr 内核
├── modules/
│   ├── hal/stm32/    # STM32 HAL
│   ├── hal/cmsis/    # ARM CMSIS
│   └── crypto/mbedtls/
├── bootloader/mcuboot/
└── tools/
```

## 最佳实践

1. **版本锁定**：通过 west.yml 的 revision 锁定模块版本
2. **干净构建**：切换板卡时使用 `-p` 参数
3. **构建缓存**：使用 ccache 加速重复构建
4. **CI/CD 集成**：west 命令适合脚本化
