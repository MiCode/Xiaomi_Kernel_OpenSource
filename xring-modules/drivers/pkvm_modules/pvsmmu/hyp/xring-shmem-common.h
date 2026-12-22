/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#ifndef __XRING_SHMEM_COMMON_H__
#define __XRING_SHMEM_COMMON_H__

#include <linux/bitops.h>
#include <linux/minmax.h>

#include "dt-bindings/xring/platform-specific/memory_layout.h"
#include <soc/xring/pkvm_lib_shmem.h>

#define FIND_NEXT_BIT(FETCH, MUNGE, size, start)				\
({										\
	unsigned long mask, idx, tmp, sz = (size), __start = (start);		\
										\
	if (unlikely(__start >= sz))						\
		goto out;							\
										\
	mask = MUNGE(BITMAP_FIRST_WORD_MASK(__start));				\
	idx = __start / BITS_PER_LONG;						\
										\
	for (tmp = (FETCH) & mask; !tmp; tmp = (FETCH)) {			\
		if ((idx + 1) * BITS_PER_LONG >= sz)				\
			goto out;						\
		idx++;								\
	}									\
										\
	sz = min(idx * BITS_PER_LONG + __ffs(MUNGE(tmp)), sz);			\
out:										\
	sz;									\
})

unsigned long _find_next_bit(const unsigned long *addr,
			unsigned long nbits, unsigned long start)
{
	return FIND_NEXT_BIT(addr[idx], /* nop */, nbits, start);
}

/* shm_header&shm_entry&entry_type is defined by tee shmem.
 * should keep same with tee shmem.
 */
struct shm_header {
	uint32_t count;
	uint32_t capacity;
	uint32_t bitmap_bytes;
};

struct shm_entry {
	uint64_t key;
	uint8_t value;
};

enum entry_type {
	CPA_HEAP = 3,
	SGA_HEAP = 5,
};

// for pglist_page entry
#define PMM_MSG_ORDER_SHIFT (28UL)
#define GET_PMM_ENTRY_PA(entry) \
		((entry & ((1UL << PMM_MSG_ORDER_SHIFT) - 1)) << PAGE_SHIFT)
#define GET_PMM_ENTRY_ORDER(entry) ((entry >> PMM_MSG_ORDER_SHIFT) & 0xf)


// for debugfs page table walk
#define S2_PGD_MASK			0xffffffffffff0
#define XRING_LPAE_VALID		(1 << 0)
#define XRING_LPAE_TYPE			(1 << 1)
#define XRING_LPAE_INVALID		0
#define XRING_LPAE_BLOCK_TYPE	0

enum xring_lpae_level {
	XRING_LPAE_LEVEL_PGD,
	XRING_LPAE_LEVEL_PUD,
	XRING_LPAE_LEVEL_PMD,
	XRING_LPAE_LEVEL_PTE,
	XRING_LPAE_MAX_LEVELS,
};

/*
 * SMMU LPAE page table index parameters vary by granule size.
 * 4K  granule: 9 bits/level, shifts 39/30/21/12
 * 16K granule: 11 bits/level, shifts 36/25/14 (start level 1)
 */
#if PAGE_SIZE == SZ_16K
#define XRING_PGDIR_SHIFT		47
#define XRING_PUDIR_SHIFT		36
#define XRING_PMDIR_SHIFT		25
#define XRING_PTEIR_SHIFT		14
#define XRING_LPAE_PER_BITS		2048
#define DUMP_PGTABLE_MASK		0x7fffffffc000
#define XRING_S2_LPAE_START_LEVEL XRING_LPAE_LEVEL_PMD
#elif PAGE_SIZE == SZ_4K
#define XRING_PGDIR_SHIFT		39
#define XRING_PUDIR_SHIFT		30
#define XRING_PMDIR_SHIFT		21
#define XRING_PTEIR_SHIFT		12
#define XRING_LPAE_PER_BITS		512
#define DUMP_PGTABLE_MASK		0xfffffffff000
#define XRING_S2_LPAE_START_LEVEL XRING_LPAE_LEVEL_PUD
#else
#error "Unsupported PAGE_SIZE for SMMU LPAE page table walk"
#endif

#define xring_pgd_index(a)  (((a) >> XRING_PGDIR_SHIFT) & (XRING_LPAE_PER_BITS - 1))
#define xring_pud_index(a)  (((a) >> XRING_PUDIR_SHIFT) & (XRING_LPAE_PER_BITS - 1))
#define xring_pmd_index(a)  (((a) >> XRING_PMDIR_SHIFT) & (XRING_LPAE_PER_BITS - 1))
#define xring_pte_index(a)  (((a) >> XRING_PTEIR_SHIFT) & (XRING_LPAE_PER_BITS - 1))

#endif
