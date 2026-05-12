cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(multi_board)

target_sources(app PRIVATE src/main.c)

# 条件编译示例
if(CONFIG_GPIO)
    target_sources(app PRIVATE src/led_ctrl.c)
endif()

# 自定义头文件路径
target_include_directories(app PRIVATE include)
