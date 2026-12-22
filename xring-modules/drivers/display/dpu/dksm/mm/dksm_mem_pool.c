// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#include <linux/of.h>
#include <soc/xring/xring_smmu_wrapper.h>

#include "dksm_mem_pool.h"
#include "dpu_log.h"
#include "dpu_smmu.h"

static struct dksm_mem_pool *g_mem_pool;

/* Memory bill context - one per caller */
static struct dksm_mem_bill g_mem_bill[DKSMBILL_CALLER_MAX];

struct dksm_mem_bill *dksm_mem_bill_get(enum dksm_mem_bill_caller caller)
{
	if (caller >= DKSMBILL_CALLER_MAX)
		return NULL;
	return &g_mem_bill[caller];
}

static void dksm_mem_bill_init(void)
{
	struct dksm_mem_bill *bill;
	int i;

	for (i = 0; i < DKSMBILL_CALLER_MAX; i++) {
		bill = &g_mem_bill[i];
		bill->records = kcalloc(DKSMBILL_MAX_RECORDS,
				sizeof(struct dksm_mem_bill_record), GFP_KERNEL);
		if (!bill->records) {
			DPU_ERROR("mem bill %d alloc failed\n", i);
			continue;
		}
		bill->write_idx = 0;
		bill->total_count = 0;
		DPU_DEBUG("mem bill %d init: va=%pK, records=%u, size=%lu\n",
			 i, bill->records, DKSMBILL_MAX_RECORDS,
			 DKSMBILL_MAX_RECORDS * sizeof(struct dksm_mem_bill_record));
	}
}

static void dksm_mem_bill_deinit(void)
{
	int i;

	for (i = 0; i < DKSMBILL_CALLER_MAX; i++) {
		kfree(g_mem_bill[i].records);
		g_mem_bill[i].records = NULL;
	}
}

static void dksm_mem_bill_record(dma_addr_t pa, u32 size, u32 op_type, u32 caller)
{
	struct dksm_mem_bill *bill;
	struct dksm_mem_bill_record *rec;

	if (caller >= DKSMBILL_CALLER_MAX)
		return;

	bill = &g_mem_bill[caller];
	if (!bill->records)
		return;

	rec = &bill->records[bill->write_idx];
	rec->pa_addr   = pa;
	rec->timestamp = ktime_get_real_ns();
	rec->size      = size;
	rec->op_type   = op_type;
	rec->pid       = (u32)current->pid;

	bill->write_idx = (bill->write_idx + 1) % DKSMBILL_MAX_RECORDS;
	bill->total_count++;
}

int dksm_mem_pool_init(struct device *dev)
{
	struct dksm_mem_pool *mem_pool;
	int ret;

	if (g_mem_pool)
		return 0;

	if (!dev) {
		DPU_ERROR("invalid params:%pK\n", dev);
		return -1;
	}

	mem_pool = kzalloc(sizeof(struct dksm_mem_pool), GFP_KERNEL);
	if (!mem_pool) {
		DPU_ERROR("alloc mem pool failed\n");
		return -1;
	}
	ret = of_property_read_u32(dev->of_node, "mem-pool-size", &mem_pool->pool_size);
	if (ret) {
		DPU_ERROR("failed to parse mem pool size\n");
		goto error;
	}

	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(64));
	if (ret) {
		DPU_ERROR("dma set mask and coherent failed %d!\n", ret);
		goto error;
	}

	mem_pool->pool_vir_addr = dma_alloc_coherent(dev, mem_pool->pool_size,
			&mem_pool->pool_phy_addr, GFP_KERNEL);
	if (!mem_pool->pool_vir_addr) {
		DPU_ERROR("mem pool alloc dma buffer failed\n");
		goto error;
	}

	mem_pool->pool = devm_gen_pool_create(dev, DKSM_MIN_ALLOC_ORDER, -1, "dpu-mem-pool");
	if (!mem_pool->pool) {
		DPU_ERROR("create mem pool failed\n");
		goto mem_pool_err;
	}

	ret = gen_pool_add_virt(mem_pool->pool, (u64)mem_pool->pool_vir_addr,
			mem_pool->pool_phy_addr, mem_pool->pool_size, -1);
	if (ret) {
		DPU_ERROR("mem pool add failed\n");
		goto mem_pool_err;
	}
	mem_pool->dev = dev;
	spin_lock_init(&mem_pool->lock);

	g_mem_pool = mem_pool;
	dksm_mem_bill_init();
	DPU_DEBUG("create mem phy: 0x%llx, size:%#x\n",
			mem_pool->pool_phy_addr, mem_pool->pool_size);

	return 0;

mem_pool_err:
	dma_free_coherent(dev, mem_pool->pool_size, mem_pool->pool_vir_addr,
			mem_pool->pool_phy_addr);
error:
	kfree(mem_pool);
	return -1;
}

void *dksm_mem_pool_alloc(size_t size, dma_addr_t *dma, u32 caller)
{
	void *vir_addr;

	if (!g_mem_pool) {
		DPU_ERROR("g_mem_pool is null\n");
		return NULL;
	}

	spin_lock(&g_mem_pool->lock);
	vir_addr = gen_pool_dma_alloc(g_mem_pool->pool, size, dma);
	if (!vir_addr) {
		DPU_ERROR("pool alloc failed, size:%#lx\n", size);
		spin_unlock(&g_mem_pool->lock);
		return NULL;
	}
	if (dma)
		dksm_mem_bill_record(*dma, (u32)size, DKSMBILL_OP_ALLOC, caller);
	spin_unlock(&g_mem_pool->lock);
	memset(vir_addr, 0, size);

	return vir_addr;
}

void dksm_mem_pool_free(void *vir_addr, dma_addr_t dma, size_t size, u32 caller)
{
	if (!g_mem_pool || !vir_addr) {
		DPU_ERROR("g_mem_pool or vir_addr is null\n");
		return;
	}

	spin_lock(&g_mem_pool->lock);
	dksm_mem_bill_record(dma, (u32)size, DKSMBILL_OP_FREE, caller);
	gen_pool_free(g_mem_pool->pool, (u64)vir_addr, size);
	spin_unlock(&g_mem_pool->lock);
}

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
void dksm_mem_pool_smmu_map(struct device *dev)
{
	struct iommu_domain *domain;

	if (!dev || !g_mem_pool) {
		DPU_ERROR("invalid params:%pK %pK\n", dev, g_mem_pool);
		return;
	}

	DPU_DEBUG("DEV:%s\n", dev_name(dev));
	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		DPU_ERROR("domain is null\n");
		return;
	}

	IOMMU_DEBUG("map iova:%#llx size:%#x\n", g_mem_pool->pool_phy_addr, g_mem_pool->pool_size);
	xring_smmu_iommu_map(domain, g_mem_pool->pool_phy_addr, g_mem_pool->pool_phy_addr,
		g_mem_pool->pool_size, IOMMU_READ | IOMMU_WRITE, GFP_KERNEL);
}

void dksm_mem_pool_smmu_unmap(struct device *dev)
{
	struct iommu_domain *domain;

	if (!dev || !g_mem_pool) {
		DPU_ERROR("invalid params:%pK %pK\n", dev, g_mem_pool);
		return;
	}

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		DPU_ERROR("domain is null\n");
		return;
	}

	IOMMU_DEBUG("unmap iova:%#llx size:%#x\n", g_mem_pool->pool_phy_addr, g_mem_pool->pool_size);
	xring_smmu_iommu_unmap(domain, g_mem_pool->pool_phy_addr, g_mem_pool->pool_size);
}
#else
void dksm_mem_pool_smmu_map(struct device *dev)
{
}

void dksm_mem_pool_smmu_unmap(struct device *dev)
{

}
#endif

void dksm_mem_pool_deinit(struct device *dev)
{
	if (!g_mem_pool) {
		DPU_INFO("g_mem_pool is null\n");
		return;
	}

	if (!dev) {
		DPU_ERROR("invalid params:%pK\n", dev);
		return;
	}

	dksm_mem_bill_deinit();
	DPU_INFO("free mem pool:%p: vir: %p, phy: 0x%llx, size:%#x!\n",
			g_mem_pool->pool, g_mem_pool->pool_vir_addr,
			g_mem_pool->pool_phy_addr, g_mem_pool->pool_size);

	dma_free_coherent(dev, g_mem_pool->pool_size, g_mem_pool->pool_vir_addr,
			g_mem_pool->pool_phy_addr);
	kfree(g_mem_pool);
	g_mem_pool = NULL;
}

struct dksm_mem_pool *get_dksm_mem_pool(void)
{
	return g_mem_pool;
}

ssize_t dksm_mem_pool_offset(dma_addr_t addr)
{
	return addr - g_mem_pool->pool_phy_addr;
}
