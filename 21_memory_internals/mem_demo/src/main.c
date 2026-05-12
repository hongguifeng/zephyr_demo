/*
 * 内存管理示例
 *
 * 演示 Zephyr 的三种动态内存分配方式：
 * 1. k_malloc / k_free (系统堆)
 * 2. k_heap (自定义堆)
 * 3. k_mem_slab (固定大小内存池)
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <string.h>

/* ===== 1. k_mem_slab 示例 ===== */

#define SLAB_BLOCK_SIZE 64
#define SLAB_NUM_BLOCKS 8

K_MEM_SLAB_DEFINE(my_slab, SLAB_BLOCK_SIZE, SLAB_NUM_BLOCKS, 4);

static void demo_mem_slab(void)
{
	printk("--- Memory Slab 示例 ---\n");
	printk("块大小: %d, 块数: %d\n", SLAB_BLOCK_SIZE, SLAB_NUM_BLOCKS);

	void *blocks[4];
	int allocated = 0;

	/* 分配多个块 */
	for (int i = 0; i < 4; i++) {
		int ret = k_mem_slab_alloc(&my_slab, &blocks[i], K_NO_WAIT);
		if (ret == 0) {
			memset(blocks[i], 0xAA + i, SLAB_BLOCK_SIZE);
			allocated++;
			printk("  分配块 %d: %p, 已用=%u/%d\n",
			       i, blocks[i],
			       k_mem_slab_num_used_get(&my_slab),
			       SLAB_NUM_BLOCKS);
		}
	}

	/* 释放 */
	for (int i = 0; i < allocated; i++) {
		k_mem_slab_free(&my_slab, blocks[i]);
	}
	printk("  释放完成, 已用=%u\n\n",
	       k_mem_slab_num_used_get(&my_slab));
}

/* ===== 2. k_heap 示例 ===== */

#define HEAP_SIZE 2048
K_HEAP_DEFINE(my_heap, HEAP_SIZE);

static void demo_k_heap(void)
{
	printk("--- K_Heap 示例 ---\n");
	printk("堆大小: %d bytes\n", HEAP_SIZE);

	/* 分配不同大小的内存 */
	void *p1 = k_heap_alloc(&my_heap, 100, K_NO_WAIT);
	void *p2 = k_heap_alloc(&my_heap, 200, K_NO_WAIT);
	void *p3 = k_heap_alloc(&my_heap, 50, K_NO_WAIT);

	printk("  分配 100B: %p\n", p1);
	printk("  分配 200B: %p\n", p2);
	printk("  分配  50B: %p\n", p3);

	if (p1 && p2 && p3) {
		memset(p1, 'A', 100);
		memset(p2, 'B', 200);
		memset(p3, 'C', 50);
		printk("  写入数据成功\n");
	}

	/* 尝试分配超大块（应失败） */
	void *p4 = k_heap_alloc(&my_heap, HEAP_SIZE, K_NO_WAIT);
	printk("  分配 %dB (超大): %p (%s)\n",
	       HEAP_SIZE, p4, p4 ? "成功" : "失败-预期");

	/* 释放 */
	k_heap_free(&my_heap, p1);
	k_heap_free(&my_heap, p2);
	k_heap_free(&my_heap, p3);
	printk("  释放完成\n\n");
}

/* ===== 3. k_malloc 示例 ===== */

static void demo_kmalloc(void)
{
	printk("--- k_malloc 示例 ---\n");
	printk("系统堆大小: %d bytes (CONFIG_HEAP_MEM_POOL_SIZE)\n",
	       CONFIG_HEAP_MEM_POOL_SIZE);

	/* 动态分配数组 */
	int *arr = k_malloc(sizeof(int) * 10);
	if (arr == NULL) {
		printk("  k_malloc 失败!\n");
		return;
	}

	printk("  分配 int[10]: %p\n", arr);

	for (int i = 0; i < 10; i++) {
		arr[i] = i * i;
	}

	printk("  数据验证: arr[5]=%d (期望25)\n", arr[5]);

	k_free(arr);
	printk("  释放完成\n\n");
}

/* ===== 4. 栈使用信息 ===== */

static void demo_stack_info(void)
{
	printk("--- 线程栈信息 ---\n");

#if IS_ENABLED(CONFIG_THREAD_STACK_INFO)
	size_t unused = 0;
	int ret = k_thread_stack_space_get(k_current_get(), &unused);
	if (ret == 0) {
		printk("  Main 线程栈未使用: %zu bytes\n", unused);
	}
#else
	printk("  需要 CONFIG_THREAD_STACK_INFO=y\n");
#endif
}

int main(void)
{
	printk("=== 内存管理示例 ===\n\n");

	demo_mem_slab();
	demo_k_heap();
	demo_kmalloc();
	demo_stack_info();

	printk("=== 示例结束 ===\n");
	return 0;
}
