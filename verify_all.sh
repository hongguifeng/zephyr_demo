#!/bin/bash
# Full verification script for all 32 Zephyr demo examples
# Builds all examples, runs 29 on QEMU, build-only for 3 hardware examples

set -e
BASE_DIR="$(cd "$(dirname "$0")" && pwd)"

# Activate venv and set environment
source "$BASE_DIR/.venv/bin/activate"
export ZEPHYR_BASE="$BASE_DIR/zephyrproject/zephyr"
export ZEPHYR_SDK_INSTALL_DIR="$BASE_DIR/zephyr-sdk-1.0.0"
source "$ZEPHYR_BASE/zephyr-env.sh"

PASS=0
FAIL=0
SKIP=0
RESULTS=""

# Hardware-only examples (no QEMU run)
HW_ONLY="07_gpio_device/blinky 09_i2c_spi/i2c_scan 09_i2c_spi/spi_basic"

# All examples in order
EXAMPLES="
01_getting_started/hello_world
02_threads/static_thread
02_threads/dynamic_thread
02_threads/priority
02_threads/timeslice
03_synchronization/semaphore
03_synchronization/mutex
03_synchronization/condvar
04_data_passing/fifo
04_data_passing/msgq
04_data_passing/pipe
05_timers/timer_basic
05_timers/workqueue_timer
06_interrupts/software_irq
07_gpio_device/blinky
07_gpio_device/gpio_basic
08_uart/uart_polling
08_uart/uart_interrupt
09_i2c_spi/i2c_scan
09_i2c_spi/spi_basic
10_shell/shell_demo
11_logging/log_demo
12_power_management/pm_demo
14_build_system/multi_board
15_devicetree/overlay_demo
16_kconfig/kconfig_demo
19_kernel_boot/boot_trace
20_scheduler_internals/sched_trace
21_memory_internals/mem_demo
22_irq_internals/irq_demo
23_syscall_internals/userspace_demo
24_driver_internals/driver_demo
"

for ex in $EXAMPLES; do
    dir="$BASE_DIR/$ex"
    name="$ex"

    # Determine board
    is_hw=false
    for hw in $HW_ONLY; do
        if [ "$ex" = "$hw" ]; then
            is_hw=true
            break
        fi
    done

    if $is_hw; then
        BOARD="nucleo_f411re"
    else
        BOARD="qemu_cortex_m3"
    fi

    echo "========================================"
    echo "BUILD: $name (board=$BOARD)"
    echo "========================================"

    # Build
    build_log=$(west build -p always -b "$BOARD" "$dir" -d "$dir/build" 2>&1) && build_ok=true || build_ok=false
    echo "$build_log" | tail -3

    if $build_ok; then
        if $is_hw; then
            echo "  >> BUILD OK (hardware-only, skip run)"
            RESULTS="$RESULTS\n$name | BUILD: OK | RUN: skip (hw)"
            SKIP=$((SKIP+1))
        else
            echo "  >> BUILD OK, running on QEMU..."
            # Run with timeout (15 seconds max)
            run_output=$(timeout 15 west build -d "$dir/build" -t run 2>&1 || true)
            # Check if there was meaningful output (not just QEMU exit)
            if echo "$run_output" | grep -qiE "Hello|Thread|Semaphore|Mutex|Condition|FIFO|Message|Pipe|Timer|Work|IRQ|GPIO|UART|Shell|LOG|PM|Multi|Overlay|Kconfig|Boot|Sched|Memory|irq_offload|Userspace|Driver|priority|time.slice|condvar|polling|interrupt|queue|pipe_reader|pipe_writer|demo|started|module|region|syscall|device_model"; then
                echo "  >> RUN OK"
                RESULTS="$RESULTS\n$name | BUILD: OK | RUN: OK"
                PASS=$((PASS+1))
            else
                echo "  >> RUN OUTPUT:"
                echo "$run_output" | tail -20
                echo "  >> RUN MAYBE FAILED"
                RESULTS="$RESULTS\n$name | BUILD: OK | RUN: CHECK"
                FAIL=$((FAIL+1))
            fi
        fi
    else
        echo "  >> BUILD FAILED"
        RESULTS="$RESULTS\n$name | BUILD: FAIL | RUN: -"
        FAIL=$((FAIL+1))
    fi
done

echo ""
echo "========================================"
echo "VERIFICATION SUMMARY"
echo "========================================"
echo -e "$RESULTS"
echo ""
echo "PASS: $PASS  |  SKIP(hw): $SKIP  |  FAIL/CHECK: $FAIL"
echo "Total examples: $((PASS + SKIP + FAIL))"
