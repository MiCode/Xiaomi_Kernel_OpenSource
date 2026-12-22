/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DPU_MEM_POOL_H_
#define _DPU_MEM_POOL_H_

#include <linux/dma-mapping.h>
#include <linux/genalloc.h>

/* Allocated buffer node is aligned in 4K by default */
#define DKSM_MIN_ALLOC_ORDER 12
/* Memory bill (维测账单) definitions */
#define DKSMBILL_MAX_RECORDS   5000

/**
 * dksm_mem_pool - universal memory pool mgr for dpu drv
 *
 * @pool_size: size(byte num) of dpu mem pool
 * @pool_vir_addr: virtual addr of mem pool
 * @pool_phy_addr: physical addr for mem pool
 * @pool: point of gen_pool
 * @lock: the lock to protect dkms mem pool alloc and free
 */
struct dksm_mem_pool {
	struct device *dev;
	u32 pool_size;
	void *pool_vir_addr;
	dma_addr_t pool_phy_addr;
	struct gen_pool *pool;
	spinlock_t lock;
};

enum dksm_mem_bill_op {
	DKSMBILL_OP_ALLOC = 0,
	DKSMBILL_OP_FREE  = 1,
};

enum dksm_mem_bill_caller {
	DKSMBILL_CALLER_IOMMU = 0,
	DKSMBILL_CALLER_CMDLIST,
	DKSMBILL_CALLER_MAX,
};

struct dksm_mem_bill_record {
	dma_addr_t pa_addr;
	u64        timestamp;
	u32        size;
	u32        op_type;     /* enum dksm_mem_bill_op */
	u32        pid;
};

struct dksm_mem_bill {
	struct dksm_mem_bill_record *records;
	u32 write_idx;
	u32 total_count;
};

struct dksm_mem_bill *dksm_mem_bill_get(enum dksm_mem_bill_caller caller);

/**
 * dksm_mem_pool_init - create dpu mem pool
 *
 * @dev: device
 *
 * Return: 0 for succ, -1 for failed
 */
int dksm_mem_pool_init(struct device *dev);

/**
 * dksm_mem_pool_alloc - Allocate the requested number of bytes from the specified pool
 * @size: number of bytes to allocate from the pool
 * @dma: dma-view physical address return value.  Use %NULL if unneeded.
 * @caller: caller identifier for memory bill tracking (enum dksm_mem_bill_caller)
 *
 * Return: virtual address of the allocated memory, or %NULL on failure
 */
void *dksm_mem_pool_alloc(size_t size, dma_addr_t *dma, u32 caller);

/**
 * dksm_mem_pool_free - free allocated special memory back to the pool
 *
 * @vir_addr: starting vir_addr of memory to free back to pool
 * @dma: dma-view physical address of memory to free back to pool
 * @size: size in bytes of memory to free
 * @caller: caller identifier for memory bill tracking (enum dksm_mem_bill_caller)
 */
void dksm_mem_pool_free(void *vir_addr, dma_addr_t dma, size_t size, u32 caller);

/**
 * dksm_mem_pool_deinit - release dpu mem pool
 *
 * @dev: point of device, use to alloc dma buf
 */
void dksm_mem_pool_deinit(struct device *dev);

void dksm_mem_pool_smmu_map(struct device *dev);

void dksm_mem_pool_smmu_unmap(struct device *dev);

struct dksm_mem_pool *get_dksm_mem_pool(void);

ssize_t dksm_mem_pool_offset(dma_addr_t addr);

#endif /* _DPU_MEM_POOL_H_ */
