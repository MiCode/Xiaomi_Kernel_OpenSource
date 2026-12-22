/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X-Ring IO-PGTBALE-API to IOMMU-API.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#ifndef __XRING_IO_PGTABLE_H
#define __XRING_IO_PGTABLE_H

#include <linux/io-pgtable.h>
#include <linux/vmalloc.h>

#define XRING_ARM_64_LPAE_S1 20
#define XRING_ARM_64_LPAE_S2 21
#define XRING_ARM_64_LPAE_S1_S2	22

#define ARM_LPAE_PTE_CONTIGUOUS	 (((arm_lpae_iopte)1) << 52)

typedef u64 xring_iopte;

#define NUM_PGD_PAGES 1
#define NUM_PMD_PAGES 8
#define NUM_PAGE_ENTRY (PAGE_SIZE / sizeof(xring_iopte))

#define XRING_DEVICE_SPACE_ADDR_BASE		0xa0000000
#define XRING_DEVICE_SPACE_ADDR_SIZE		0x60000000

struct xring_io_pgtable_init_fns {
	struct io_pgtable *(*alloc)(struct io_pgtable_cfg *s1_cfg, struct io_pgtable_cfg *s2_cfg,
					void *cookie);
	void (*free)(struct io_pgtable *iop);
	int (*configure)(struct io_pgtable_cfg *cfg, size_t *pgd_size);
};

enum pkvm_s2_map_type {
	S2_MAP_NONE,
	S2_MAP_DRM,
	S2_MAP_TEE,
};

struct xring_io_pgtable {
	struct io_pgtable	iop;
	xring_iopte		*pgd;
	xring_iopte		*pmds;
	int			bits_per_level;
	int			pte_pg_index;
	struct page		**pages;
	unsigned long		nr_pages;
	dma_addr_t		base;
	dma_addr_t		end;
	struct device		*iommu_dev;
	spinlock_t		lock;
#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
	bool			atomic_flag;
#endif
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
	enum pkvm_s2_map_type s2map_type;
#endif
	/*
	 * If s1 and s2 exist at the same time,
	 * s2_data is used to store the information of s2
	 */
	struct xring_io_pgtable *s2_data;
};

/* Struct accessors */
#define iof_pgtable_to_data(x)						\
	container_of((x), struct xring_io_pgtable, iop)

#define iof_pgtable_ops_to_pgtable(x)					\
	container_of((x), struct io_pgtable, ops)

#define iof_pgtable_ops_to_data(x)					\
	iof_pgtable_to_data(iof_pgtable_ops_to_pgtable(x))

#define iopte_pgd_index(iova)	((iova >> PUD_SHIFT) & (NUM_PAGE_ENTRY - 1))
#define iopte_pmd_index(iova)	((iova >> PMD_SHIFT) & (NUM_PAGE_ENTRY - 1))
#define iopte_pte_index(iova)	((iova >> PAGE_SHIFT) & (NUM_PAGE_ENTRY - 1))
#define PGTABLE_MASK		(~((xring_iopte)(1 << 2) - 1))
#define PADDR_MASK		(~((xring_iopte)(1 << PAGE_SHIFT) - 1))
#define iopte_pmd_offset(pmds, base, iova)	 (pmds + (iova >> PMD_SHIFT))
#define GET_PMD_NUM(addr, end)		\
({	\
	unsigned long __pmd_num = 0, __next_addr = 0, __start_addr = addr;	\
	do {							\
		__pmd_num++;					\
		__next_addr = pmd_addr_end(__start_addr, end);	\
	} while (__start_addr = __next_addr, __start_addr < end);	\
	__pmd_num ? __pmd_num : 0;	\
})

#if IS_ENABLED(CONFIG_XRING_SLC)
#define ARM_LPAE_PTE_SET_PBHA(value) (((u64)value & 0xF) << 59)
#define ARM_LPAE_PTE_GET_PBHA(pte) (((pte) >> 59) & 0xF)
#endif

struct io_pgtable_ops *xring_alloc_io_pgtable_ops(enum io_pgtable_fmt fmt,
		struct io_pgtable_cfg *s1_cfg, struct io_pgtable_cfg *s2_cfg, void *cookie);

void xring_free_io_pgtable_ops(struct io_pgtable_ops *ops);

int xring_io_pgtable_map_pages_s2(struct io_pgtable_ops *ops, unsigned long iova,
		phys_addr_t paddr, size_t pgsize, size_t pgcount,
		int prot, gfp_t gfp, size_t *mapped);

size_t xring_io_pgtable_unmap_pages_s2(struct io_pgtable_ops *ops, unsigned long iova,
		size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather);


#endif /* __XRING_IO_PGTABLE_H */
