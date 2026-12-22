/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _DPU_CMDLIST_PLATFORM_WIN_H_
#define _DPU_CMDLIST_PLATFORM_WIN_H_

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include <errno.h>

#define ELNRNG 10
#define ECHRNG 11
#define ENODATA 12
#define ENOANO 13
#define ETIMEDOUT 14

#define __iomem
#define unlikely(x) (x)
#define likely(x) (x)
#define WARN_ON(...)
#define ALIGN(x, a) (((x) + (a) - 1) & ~((a) - 1))
#define BIT(nr) (1UL << (nr))

#define IS_ENABLED(option) ((option) != false)

#define platform_writel(val, addr) (*(volatile uint32_t *)(addr) = val)
#define platform_readl(addr) (*(volatile uint32_t *)addr)

#define platform_zalloc(size) calloc(1, size)
#define platform_calloc(num, size) calloc(num, size)
#define platform_free(ptr) free(ptr)
#define PAGE_SIZE 4096

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

typedef unsigned long long dma_addr_t;

typedef int atomic_t;
#define atomic_inc_return(v) (++(*v))
#define atomic_read(v) (*(v))

typedef long spinlock_t;
#define spin_lock_init(lock)
#define spin_lock(lock)
#define spin_unlock(lock)

struct list_head {
	struct list_head *next, *prev;
};
#define list_empty(head) ((head)->next == (head))
#define INIT_LIST_HEAD(list) \
	(list)->next = (list); \
	(list)->prev = (list)
#define list_add_tail(new, head) \
	(new)->next = (head); \
	(new)->prev = (head)->prev; \
	(head)->prev->next = new; \
	(head)->prev = new
#define list_del(entry) \
	(entry)->next->prev = (entry)->prev; \
	(entry)->prev->next = (entry)->next

struct dpu_hw_blk {
	int64_t *cmd_node;
};

enum dpu_hw_cfg_dump_type {
	NORMAL_DUMP = 0,
	UNDERFLOW_DUMP,
	RECOVERY_DUMP,
};

#ifndef BITS_MASK
#define BITS_MASK(bit_start, bit_num) \
	((BIT((bit_num)) - 1) << (bit_start))
#endif

#ifndef CLEAR_MASK_BITS
#define CLEAR_MASK_BITS(val, bit_mask) \
	((val) & (~(uint32_t)(bit_mask)))
#endif

#ifndef MERGE_MASK_BITS
#define MERGE_MASK_BITS(reg_val, bits_val, bit_start, bit_mask) \
	(CLEAR_MASK_BITS(reg_val, bit_mask) | (uint32_t)(bits_val) << (bit_start))
#endif
#ifndef MERGE_BITS
#define MERGE_BITS(reg_val, bits_val, bit_start, bit_num) \
	MERGE_MASK_BITS(reg_val, bits_val, bit_start, \
		BITS_MASK(bit_start, bit_num))
#endif

void *cmdlist_buffer_alloc(size_t size, dma_addr_t *dma);
void cmdlist_buffer_free(void *buf, dma_addr_t dma, size_t size);

bool cmdlist_dump_enabled(void);

typedef int wait_queue_head_t;
#define init_waitqueue_head(...)
#define wait_event_timeout(...) 0
#define wait_event(...) 0

#ifndef list_for_each_entry
#define list_for_each_entry(pos, head, member) \
	for (pos = container_of((head)->next, typeof(*pos), member); \
		&pos->member != (head); \
		pos = container_of(pos->member.next, typeof(*pos), member))
#endif

#ifndef list_entry
#define list_entry(ptr, type, member) \
	container_of(ptr, type, member)
#endif

#ifndef list_last_entry
#define list_last_entry(ptr, type, member) \
	list_entry((ptr)->prev, type, member)

#endif

#endif
