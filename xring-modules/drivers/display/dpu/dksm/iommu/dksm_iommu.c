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

#include <linux/dma-mapping.h>
#include <linux/dma-buf.h>
#include <linux/genalloc.h>
#include <linux/mutex.h>
#include <linux/tracepoint.h>
#include <soc/xring/xr_dmabuf_helper.h>
#include "dksm_mem_pool.h"
#include "dksm_iommu.h"
#include "dpu_log.h"
#include "dpu_format.h"
#include "dpu_smmu.h"
#include "dpu_exception_dump.h"

#define IOVA_START_ADDR    0x10000000
#define IOVA_POOL_SIZE     0x200000000 /* 8G */
#define IOVA_RESERVED_BASE 0x80000000ULL

#ifndef DPU_IOMMU_DRV_NAME
#define DPU_IOMMU_DRV_NAME "dpu_iommu"
#endif

struct dksm_iommu_context g_iommu_context;

static atomic_t dksm_iommu_dev_count = ATOMIC_INIT(0);

static struct dksm_iommu_context *dksm_iommu_get_instance(void)
{
	return &g_iommu_context;
}

static struct gen_pool *dksm_iommu_iova_pool_setup(struct dksm_iommu_context *iommu)
{
	struct gen_pool *pool = NULL;
	int ret;

	/*
	 * iova start should not be 0, because return
	 * 0 when alloc iova is considered as error
	 */
	if (!iommu->iova_start || !iommu->iova_size) {
		DPU_ERROR("iova start or size should not be 0!\n");
		return NULL;
	}

	pool = gen_pool_create(order_base_2(iommu->iova_align), -1);
	if (!pool) {
		DPU_ERROR("create gen pool failed!\n");
		return NULL;
	}

	ret = gen_pool_add(pool, iommu->iova_start, iommu->iova_size, -1);
	if (ret) {
		DPU_ERROR("gen pool add failed!\n");
		gen_pool_destroy(pool);
		return NULL;
	}

	DPU_DEBUG("create pool start:0x%lx, size:%#lx, align:0x%lx\n",
			iommu->iova_start, iommu->iova_size, iommu->iova_align);
	return pool;
}

static unsigned long dksm_iommu_alloc_iova(struct gen_pool *iova_pool,
		size_t size, unsigned long align)
{
	if (iova_pool->min_alloc_order >= 0) {
		if (align > (1UL << (unsigned long)iova_pool->min_alloc_order))
			DPU_WARN("iommu domain cant align to 0x%lx\n", align);
	} else {
		DPU_WARN("The min_alloc_order of iova_pool is negative!\n");
		return 0;
	}

	return gen_pool_alloc(iova_pool, size);
}

static void dksm_iommu_free_iova(struct gen_pool *iova_pool,
		unsigned long iova, size_t size)
{
	if (!iova_pool)
		return;

	gen_pool_free(iova_pool, iova, size);
}

static void dksm_iommu_iova_domain_add(struct rb_root *rb_root,
		struct iova_domain *iova_dom)
{
	struct rb_node **p = &rb_root->rb_node;
	struct rb_node *parent = NULL;
	struct iova_domain *entry = NULL;

	while (*p) {
		parent = *p;
		entry = rb_entry(parent, struct iova_domain, node);
		if (entry->key == iova_dom->key) {
			DPU_ERROR("ERROR! dmabuf-iova mapping already exists!\n"
				   "iova=0x%lx, size=0x%x, key=0x%llx, pid=%d\n",
				   entry->iova, entry->size, entry->key, entry->pid);
			return;
		}

		if (iova_dom < entry) {
			p = &(*p)->rb_left;
		} else if (iova_dom > entry) {
			p = &(*p)->rb_right;
		} else {
			DPU_ERROR("iova already in tree\n");
			return;
		}
	}

	rb_link_node(&iova_dom->node, parent, p);
	rb_insert_color(&iova_dom->node, rb_root);
}

static struct iova_domain *dksm_iommu_iova_domain_get(struct rb_root *rbroot,
		struct dma_buf *dmabuf)
{
	struct rb_node *n = NULL;
	struct iova_domain *iova_dom = NULL;
	u64 key = (u64)(uintptr_t)dmabuf;

	for (n = rb_first(rbroot); n; n = rb_next(n)) {
		iova_dom = rb_entry(n, struct iova_domain, node);
		if (iova_dom->key == key)
			return iova_dom;
	}

	return NULL;
}

static struct iova_domain *dksm_iommu_get_iova_domain_by_dmabuf(struct dksm_iommu_context *iommu,
		struct dma_buf *dmabuf)
{
	struct iova_domain *iova_dom = NULL;

	spin_lock(&iommu->iova_lock);
	iova_dom = dksm_iommu_iova_domain_get(&iommu->iova_root, dmabuf);
	if (!iova_dom) {
		spin_unlock(&iommu->iova_lock);
		return NULL;
	}
	spin_unlock(&iommu->iova_lock);

	return iova_dom;
}

static void dksm_iommu_put_iova_domain(struct iova_domain *iova_dom)
{
	if (atomic64_dec_and_test(&iova_dom->ref)) {
		dksm_iommu_destroy_iova_domain(iova_dom);
		kfree(iova_dom);
	}
}

static void dksm_iommu_cache_sgl_init(struct iova_domain *iova_dom, struct sg_table *sgt)
{
	struct scatterlist *sg;
	u32 cache_total = 0;
	u32 total = 0;
	size_t i;

	iova_dom->cache_nents = sgt->nents < CACHE_SGL_MAX_ENTRIES ?
			sgt->nents : CACHE_SGL_MAX_ENTRIES;
	iova_dom->cache_sgl = kmalloc_array(iova_dom->cache_nents,
			sizeof(*iova_dom->cache_sgl), GFP_KERNEL);
	if (!iova_dom->cache_sgl) {
		DPU_WARN("failed to alloc cache_sgl, repair will be unavailable\n");
		iova_dom->cache_nents = 0;
		return;
	}

	for_each_sgtable_sg(sgt, sg, i) {
		if (i < iova_dom->cache_nents) {
			iova_dom->cache_sgl[i].addr_pfn = (u32)(sg_phys(sg) >> DPU_MMU_PAGE_SHIFT);
			iova_dom->cache_sgl[i].length = sg->length;
			cache_total += sg->length;
		}
		total += sg->length;
	}

	IOMMU_DEBUG("cache_sgl: %u entries, covered %u bytes (%u%%)\n",
		    iova_dom->cache_nents, cache_total,
		    total ? (cache_total * 100 / total) : 0);
}

static struct iova_domain *dksm_iommu_init_iova_domain(struct dma_buf *dmabuf,
		struct sg_table *sgt)
{
	struct iova_domain *iova_dom = kzalloc(sizeof(*iova_dom), GFP_KERNEL);

	if (!iova_dom)
		return ERR_PTR(-ENOMEM);

	atomic64_set(&iova_dom->ref, 1);
	iova_dom->key = (u64)(uintptr_t)dmabuf;
	iova_dom->pid = current->pid;

	dksm_iommu_cache_sgl_init(iova_dom, sgt);

	return iova_dom;
}

static u32 dksm_iommu_get_sgt_size(struct sg_table *sgt)
{
	struct scatterlist *sg;
	size_t i;
	u32 length = 0;

	for_each_sgtable_sg(sgt, sg, i)
		length += sg->length;

	return length;
}

/**
 * afbc scramble only works on payload.
 *
 * PAGE_SHIFT + BUS_INTERLEAVE_FLAG_BIT = 38
 * mmu Page table 38bit set to 1 to enable afbc scramble
 */
#define dksm_iommu_write_tlb_entry(tlb_vaddr, addr, is_scramble_en, \
		afbc_header_page_count, is_addr_inc) \
do { \
	if (!is_scramble_en || afbc_header_page_count > 0) { \
		*tlb_vaddr++ = addr; \
		if (afbc_header_page_count > 0) \
			afbc_header_page_count--; \
	} else { \
		*tlb_vaddr++ = addr | BUS_INTERLEAVE_FLAG_BIT; \
	} \
	addr += is_addr_inc; \
} while (0)

#define dksm_iommu_write_tlb_entry_repair_internal(tlb_vaddr, expected_val) \
do { \
	u32 _actual = *(tlb_vaddr); \
	if (_actual != expected_val) \
		DPU_ERROR("tlb mismatch: expected 0x%x actual 0x%x\n", \
				expected_val, _actual); \
	*(tlb_vaddr)++ = expected_val; \
} while (0)

#define dksm_iommu_write_tlb_entry_repair(tlb_vaddr, addr, is_scramble_en, \
		afbc_header_page_count, is_addr_inc) \
do { \
	u32 _expected; \
	if (!is_scramble_en || afbc_header_page_count > 0) { \
		_expected = addr; \
		if (afbc_header_page_count > 0) \
			afbc_header_page_count--; \
	} else { \
		_expected = addr | BUS_INTERLEAVE_FLAG_BIT; \
	} \
	dksm_iommu_write_tlb_entry_repair_internal(tlb_vaddr, _expected); \
	addr += is_addr_inc; \
} while (0)

static void dksm_iommu_fill_wfd_slice_info(struct iova_domain *iova_dom, struct sg_table *sgt)
{
	u32 buffer_size = iova_dom->dmabuf->size;
	struct scatterlist *sg;
	dma_addr_t addr;
	size_t i;

	if (!iova_dom || !sgt) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	buffer_size -= PAGE_SIZE;
	for_each_sgtable_sg(sgt, sg, i) {
		if (buffer_size >= sg->length) {
			buffer_size -= sg->length;
		} else {
			addr = sg_phys(sg);
			iova_dom->wfd_info_addr = addr + buffer_size;
			DPU_DEBUG("wfd slice info addr: 0x%llx\n", iova_dom->wfd_info_addr);
			return;
		}
	}
	DPU_ERROR("failed fill wfd slice info");
}

void dksm_iommu_fill_pt_entry(struct iova_domain *iova_dom, struct sg_table *sgt)
{
	u32 page_num_offset[DISPLAY_IOMMU_PLANE_MAX + 1] = {0};
	u64 last_valid_entry;
	struct scatterlist *sg;
	u32 page_num_i = 0;
	u8 plane_id = 0;
	u32 *tlb_vaddr, *tlb_end;
	dma_addr_t addr;
	u32 length;
	size_t i;

	if (iova_dom == NULL) {
		DPU_ERROR("input iova_dom is null!\n");
		return;
	}

	iova_dom->paddr = sg_dma_address(sgt->sgl);

	for (i = 1; i < DISPLAY_IOMMU_PLANE_MAX && iova_dom->iova_offsets[i]; i++)
		page_num_offset[i] = iova_dom->iova_offsets[i] >> DPU_MMU_PAGE_SHIFT;

	if (iova_dom->is_afbc) {
		/**
		 * afbc format plane_num set 2, uesd in tbu hw reg config.
		 * afbc need map on one plane, so page_num_offset[1] set 0.
		 */
		iova_dom->plane_num = 2;
		page_num_offset[1] = 0;
	}

	tlb_vaddr = iova_dom->tlb_vaddr;
	for_each_sgtable_sg(sgt, sg, i) {
		length = sg->length >> DPU_MMU_PAGE_SHIFT;
		addr = sg_phys(sg) >> DPU_MMU_PAGE_SHIFT;
		do {
			if (page_num_offset[plane_id + 1] == 0  || page_num_i < page_num_offset[plane_id + 1]) {
				dksm_iommu_write_tlb_entry(tlb_vaddr, addr,
						iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 1);
			} else {
				if (iova_dom->iova_offsets[plane_id + 1] & ((1 << DPU_MMU_PAGE_SHIFT) - 1))
					dksm_iommu_write_tlb_entry(tlb_vaddr, addr,
							iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 0);

				last_valid_entry = *(tlb_vaddr - 1);
				while ((unsigned long)tlb_vaddr & 0xf)
					*tlb_vaddr++ = last_valid_entry;

				plane_id++;
				iova_dom->tlb_offsets[plane_id] = (unsigned long)tlb_vaddr - (unsigned long)iova_dom->tlb_vaddr;
				dksm_iommu_write_tlb_entry(tlb_vaddr, addr,
						iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 1);
			}
			page_num_i++;
		} while (--length);
	}

	/**
	 * Due to the tlb alignment requirement, fill more mmu entries to
	 * avoid ddrc filter error. We simply use the last valid entry.
	 */
	last_valid_entry = *(tlb_vaddr - 1);
	for (i = 0; i < EXTRA_ENTRY; i++)
		*tlb_vaddr++ = last_valid_entry;

	tlb_end = (u32 *)((char *)iova_dom->tlb_vaddr + iova_dom->tlb_size);
	memset(tlb_vaddr, 0xff, (char *)tlb_end - (char *)tlb_vaddr);

	IOMMU_DEBUG("iommu info: plane_num = %d, is_scramble_en = %d afbc:%d\n",
			iova_dom->plane_num, iova_dom->is_scramble_en, iova_dom->is_afbc);
	for (i = 0; i < DISPLAY_IOMMU_PLANE_MAX; i++)
		IOMMU_DEBUG("\toffset[%zu]=0x%x, page_num_offset[%zu]=0x%x\n",
				i, iova_dom->iova_offsets[i], i, page_num_offset[i]);
}

static void dksm_iommu_fill_pt_entry_repair(struct iova_domain *iova_dom)
{
	u32 page_num_offset[DISPLAY_IOMMU_PLANE_MAX + 1] = {0};
	const struct dksm_sgl_entry *cache_sgl;
	u32 covered_size = 0;
	u32 page_num_i = 0;
	u64 last_valid_entry;
	u32 *tlb_vaddr;
	dma_addr_t addr;
	ktime_t start;
	u8 plane_id = 0;
	u32 length;
	u32 i;
	s64 us;

	if (iova_dom == NULL) {
		DPU_ERROR("input iova_dom is null!\n");
		return;
	}

	if (!iova_dom->cache_sgl || !iova_dom->cache_nents) {
		DPU_WARN("no cached sgl for iova_dom\n");
		return;
	}

	start = ktime_get();
	cache_sgl = iova_dom->cache_sgl;

	for (i = 1; i < DISPLAY_IOMMU_PLANE_MAX && iova_dom->iova_offsets[i]; i++)
		page_num_offset[i] = iova_dom->iova_offsets[i] >> DPU_MMU_PAGE_SHIFT;

	if (iova_dom->is_afbc) {
		iova_dom->plane_num = 2;
		page_num_offset[1] = 0;
	}

	tlb_vaddr = iova_dom->tlb_vaddr;
	for (i = 0; i < iova_dom->cache_nents; i++) {
		length = cache_sgl[i].length >> DPU_MMU_PAGE_SHIFT;
		addr = cache_sgl[i].addr_pfn;
		covered_size += cache_sgl[i].length;
		do {
			if (page_num_offset[plane_id + 1] == 0  || page_num_i < page_num_offset[plane_id + 1]) {
				dksm_iommu_write_tlb_entry_repair(tlb_vaddr, addr,
						iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 1);
			} else {
				if (iova_dom->iova_offsets[plane_id + 1] & ((1 << DPU_MMU_PAGE_SHIFT) - 1))
					dksm_iommu_write_tlb_entry_repair(tlb_vaddr, addr,
							iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 0);

				last_valid_entry = *(tlb_vaddr - 1);
				while ((unsigned long)tlb_vaddr & 0xf)
					dksm_iommu_write_tlb_entry_repair_internal(tlb_vaddr,
							(u32)last_valid_entry);

				plane_id++;
				iova_dom->tlb_offsets[plane_id] = (unsigned long)tlb_vaddr - (unsigned long)iova_dom->tlb_vaddr;
				dksm_iommu_write_tlb_entry_repair(tlb_vaddr, addr,
						iova_dom->is_scramble_en, iova_dom->afbc_header_page_count, 1);
			}
			page_num_i++;
		} while (--length);
	}

	us = ktime_us_delta(ktime_get(), start);
	DPU_INFO("fill_pt_entry_repair done, tlb=0x%llx, cost=%lld us, cache: %u entries, covered %u bytes (%llu%%)\n",
		 (u64)iova_dom->tlb_pa, us, iova_dom->cache_nents, covered_size,
		 iova_dom->size ? ((u64)covered_size * 100 / iova_dom->size) : 0);
}

int dksm_iommu_create_iova_domain(struct iova_domain *iova_dom)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();

	if (!iova_dom) {
		DPU_ERROR("iova_dom is null\n");
		return -EINVAL;
	}

	iova_dom->tlb_size = GET_TLB_SIZE(iova_dom->size);
	iova_dom->tlb_size = ALIGN(iova_dom->tlb_size, 1 << DKSM_MIN_ALLOC_ORDER);
	iova_dom->tlb_vaddr = dksm_mem_pool_alloc(iova_dom->tlb_size, &iova_dom->tlb_pa, DKSMBILL_CALLER_IOMMU);
	if (!iova_dom->tlb_vaddr) {
		DPU_ERROR("fatal error, failed to alloc tlb buf!\n");
		return -EINVAL;
	}

	iova_dom->iova = dksm_iommu_alloc_iova(iommu->iova_pool, iova_dom->size, iommu->iova_align);
	if (!iova_dom->iova) {
		iova_dom->iova = IOVA_RESERVED_BASE;
		DPU_INFO("some exception happened, use reserved iova!\n");
	}

	IOMMU_DEBUG("create iova: tlb_vaddr %pK, tlb_pa %#llx, iova %#lx size:%#x tlb_size:%#x\n",
			iova_dom->tlb_vaddr, iova_dom->tlb_pa, iova_dom->iova, iova_dom->size, iova_dom->tlb_size);

	return 0;
}

struct iova_domain *dksm_iommu_map_dmabuf(struct dma_buf *dmabuf, struct sg_table *sgt,
		struct iommu_format_info *format_info)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();
	struct dksm_mem_pool *pool = get_dksm_mem_pool();
	struct iova_domain *iova_dom;
	u32 len;

	if (IS_ERR_OR_NULL(dmabuf) || IS_ERR_OR_NULL(sgt)) {
		DPU_ERROR("Invalid input. %pK %pK\n", dmabuf, sgt);
		return ERR_PTR(-EINVAL);
	}

	len = dksm_iommu_get_sgt_size(sgt);
	if (len != dmabuf->size)
		DPU_INFO("dmabuf size(%zu) is not equal to layer size(%u)\n", dmabuf->size, len);

	iova_dom = dksm_iommu_get_iova_domain_by_dmabuf(iommu, dmabuf);
	if (iova_dom != NULL) {
		if (iova_dom->tlb_pa < pool->pool_phy_addr ||
				iova_dom->tlb_pa >= pool->pool_phy_addr + pool->pool_size) {
			DPU_ERROR("iova_dom has been corrupted. addr:0x%llx", iova_dom->tlb_pa);
			spin_lock(&iommu->iova_lock);
			rb_erase(&iova_dom->node, &iommu->iova_root);
			spin_unlock(&iommu->iova_lock);
			dksm_iommu_put_iova_domain(iova_dom);
			return NULL;
		}
		IOMMU_DEBUG("map:0x%llx, size:%#lx\n", (u64)(uintptr_t)dmabuf, dmabuf->size);
		return iova_dom;
	}

	iova_dom = dksm_iommu_init_iova_domain(dmabuf, sgt);
	if (IS_ERR_OR_NULL(iova_dom)) {
		DPU_ERROR("init_iova_dom fail!\n");
		return NULL;
	}

	/* Initialize the input parameters for the IOMMU mapping  */
	iova_dom->dmabuf = dmabuf;
	iova_dom->size = len;
	iova_dom->is_afbc = format_info->is_afbc;
	iova_dom->plane_num = 1;
	for (int i = 1; i < DISPLAY_IOMMU_PLANE_MAX && format_info->offsets[i]; i++) {
		iova_dom->iova_offsets[i] = format_info->offsets[i];
		iova_dom->plane_num++;
	}
#ifdef SCRAMBLE_ENABLE
	iova_dom->afbc_header_page_count = xr_dmabuf_get_headersize(dmabuf);
#endif
	iova_dom->is_scramble_en = (iova_dom->afbc_header_page_count > 0) ? true : false;

	if (dksm_iommu_create_iova_domain(iova_dom) != 0) {
		DPU_ERROR("create iova domain failed\n");
		goto free_iova_dom;
	}

	if (format_info->is_wfd)
		dksm_iommu_fill_wfd_slice_info(iova_dom, sgt);

	dksm_iommu_fill_pt_entry(iova_dom, sgt);

	spin_lock(&iommu->iova_lock);
	dksm_iommu_iova_domain_add(&iommu->iova_root, iova_dom);
	spin_unlock(&iommu->iova_lock);

	IOMMU_DEBUG("map:0x%llx, size:%#lx\n", (u64)(uintptr_t)dmabuf, dmabuf->size);

	return iova_dom;

free_iova_dom:
	dksm_iommu_put_iova_domain(iova_dom);
	return NULL;
}

void dksm_iommu_destroy_iova_domain(struct iova_domain *iova_dom)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();
	int ret;

	if (!iova_dom) {
		DPU_ERROR("iova_dom is null\n");
		return;
	}

	kfree(iova_dom->cache_sgl);
	dksm_mem_pool_free(iova_dom->tlb_vaddr, iova_dom->tlb_pa, iova_dom->tlb_size, DKSMBILL_CALLER_IOMMU);

	IOMMU_DEBUG("destroy: tlb_vaddr %pK, tlb_pa %#llx, iova %#lx size:%#x tlb_size:%#x\n",
			iova_dom->tlb_vaddr, iova_dom->tlb_pa, iova_dom->iova, iova_dom->size, iova_dom->tlb_size);

	ret = gen_pool_has_addr(iommu->iova_pool, iova_dom->iova, iova_dom->size);
	if (!ret) {
		DPU_INFO("illegal param! iova = %lx, size = %x\n",
				iova_dom->iova, iova_dom->size);
		return;
	}

	if (iova_dom->iova != IOVA_RESERVED_BASE)
		dksm_iommu_free_iova(iommu->iova_pool, iova_dom->iova, iova_dom->size);

}

void dksm_iommu_unmap_dmabuf(struct dma_buf *dmabuf)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();
	struct iova_domain *iova_dom = NULL;

	if (!dmabuf)
		return;

	spin_lock(&iommu->iova_lock);
	iova_dom = dksm_iommu_iova_domain_get(&iommu->iova_root, dmabuf);
	if (!iova_dom) {
		spin_unlock(&iommu->iova_lock);
		return;
	}

	IOMMU_DEBUG("unmap:0x%llx, size:%#lx, comm:%s, pid:%d\n", (u64)(uintptr_t)dmabuf, dmabuf->size, current->comm, current->pid);

	iova_dom->dmabuf = NULL;
	rb_erase(&iova_dom->node, &iommu->iova_root);
	spin_unlock(&iommu->iova_lock);

	dksm_iommu_put_iova_domain(iova_dom);
}

int dksm_iommu_cma_buffer_map(struct iova_domain *out_iova_dom, dma_addr_t paddr, u32 size)
{
	u64 last_valid_entry;
	u32 *tlb_vaddr_tmp;
	int ret;
	u32 i;

	out_iova_dom->size = size;
	ret = dksm_iommu_create_iova_domain(out_iova_dom);
	if (ret) {
		DPU_ERROR("create iova domain failed\n");
		return -ENOMEM;
	}
	tlb_vaddr_tmp = (u32 *)out_iova_dom->tlb_vaddr;

	IOMMU_DEBUG("map buf : paddr:0x%llx size:%u\n", paddr, size);
	for (i = 0; i < (size >> DPU_MMU_PAGE_SHIFT); i++) {
		*tlb_vaddr_tmp = (paddr + i * DPU_MMU_PAGE_SIZE) >> DPU_MMU_PAGE_SHIFT;
		tlb_vaddr_tmp++;
	}

	/**
	 * Due to the tlb alignment requirement, fill more mmu entries to
	 * avoid ddrc filter error. We simply use the last valid entry.
	 */
	last_valid_entry = *(tlb_vaddr_tmp - 1);
	for (i = 0; i < EXTRA_ENTRY; i++)
		*tlb_vaddr_tmp++ = last_valid_entry;

	return 0;
}

void dksm_iommu_cma_buffer_unmap(struct iova_domain *iova_dom)
{
	dksm_iommu_destroy_iova_domain(iova_dom);
}

static int dksm_iommu_dmmu_map(struct dksm_iommu_context *iommu,
		struct dmabuf_map_data *map_data,
		struct dma_buf *dmabuf)
{
	struct dma_buf_attachment *attach = NULL;
	struct iova_domain *iova_dom = NULL;
	struct sg_table *sgt = NULL;
	int ret = 0;

	attach = dma_buf_attach(dmabuf, iommu->dev);
	if (IS_ERR_OR_NULL(attach)) {
		DPU_ERROR("failed to attach the dmabuf\n");
		return -EINVAL;
	}

	sgt = dma_buf_map_attachment(attach, DMA_TO_DEVICE);
	if (IS_ERR_OR_NULL(sgt)) {
		dma_buf_detach(dmabuf, attach);
		DPU_ERROR("failed to map dma buf to get sgt\n");
		return -EINVAL;
	}

	iova_dom = dksm_iommu_map_dmabuf(dmabuf, sgt, &map_data->format_info);
	if (IS_ERR_OR_NULL(iova_dom)) {
		DPU_ERROR("failed to do dksm iommu map dmabuf\n");
		ret = -EINVAL;
		goto free_attach;
	}
	map_data->iova = iova_dom->iova;
	map_data->paddr = iova_dom->paddr;
	map_data->tlb_pa = iova_dom->tlb_pa;
	map_data->plane_num = iova_dom->plane_num;
	map_data->wfd_info_addr = iova_dom->wfd_info_addr;
	memcpy(&map_data->iova_offsets, iova_dom->iova_offsets, sizeof(iova_dom->iova_offsets));
	memcpy(&map_data->tlb_offsets, iova_dom->tlb_offsets, sizeof(iova_dom->tlb_offsets));

free_attach:
	dma_buf_unmap_attachment(attach, sgt, DMA_FROM_DEVICE);
	dma_buf_detach(dmabuf, attach);
	return ret;
}

static int dksm_iommu_buffer_iova_map(struct dksm_iommu_context *iommu, struct dmabuf_map_data *map_data)
{
	struct dma_buf *dmabuf;

	dmabuf = dma_buf_get(map_data->share_fd);
	if (IS_ERR_OR_NULL(dmabuf)) {
		DPU_ERROR("get dma buf fail, ret=%ld sharefd=%d", PTR_ERR(dmabuf), map_data->share_fd);
		return -EINVAL;
	}

	if (dksm_iommu_dmmu_map(iommu, map_data, dmabuf)) {
		DPU_ERROR("failed to do dksm_iommu_dmmu_map");
		dma_buf_put(dmabuf);
		return -EFAULT;
	}

	dma_buf_put(dmabuf);

	return 0;
}

static int dksm_iommu_buffer_iova_get(struct dksm_iommu_context *iommu, struct dmabuf_map_data *map_data)
{
	struct iova_domain *iova_dom;
	struct dma_buf *dmabuf;

	dmabuf = dma_buf_get(map_data->share_fd);
	if (IS_ERR_OR_NULL(dmabuf)) {
		DPU_ERROR("get dma buf fail, ret=%ld sharefd=%d", PTR_ERR(dmabuf), map_data->share_fd);
		return -EINVAL;
	}

	iova_dom = dksm_iommu_get_iova_domain_by_dmabuf(iommu, dmabuf);
	if (iova_dom) {
		map_data->iova = iova_dom->iova;
		map_data->paddr = iova_dom->paddr;
		map_data->tlb_pa = iova_dom->tlb_pa;
		map_data->plane_num = iova_dom->plane_num;
		map_data->wfd_info_addr = iova_dom->wfd_info_addr;
		memcpy(&map_data->iova_offsets, iova_dom->iova_offsets, sizeof(iova_dom->iova_offsets));
		memcpy(&map_data->tlb_offsets, iova_dom->tlb_offsets, sizeof(iova_dom->tlb_offsets));
		dma_buf_put(dmabuf);
		return 0;
	}
	dma_buf_put(dmabuf);

	return dksm_iommu_buffer_iova_map(iommu, map_data);
}


static int dksm_iommu_buffer_cache_sync_for_cpu(struct dksm_iommu_context *iommu,
	struct dmabuf_map_data *map_data)
{
	struct dma_buf *dmabuf;
	struct dma_buf_attachment *attach;
	struct sg_table *sgt;

	dmabuf = dma_buf_get(map_data->share_fd);
	if (IS_ERR_OR_NULL(dmabuf)) {
		DPU_ERROR("get dma buf fail, sharefd=%d\n", map_data->share_fd);
		return -EINVAL;
	}

	attach = dma_buf_attach(dmabuf, iommu->dev);
	if (IS_ERR_OR_NULL(attach)) {
		DPU_ERROR("attach failed\n");
		dma_buf_put(dmabuf);
		return -EINVAL;
	}

	sgt = dma_buf_map_attachment(attach, DMA_BIDIRECTIONAL);
	if (IS_ERR_OR_NULL(sgt)) {
		DPU_ERROR("map_attachment failed\n");
		dma_buf_detach(dmabuf, attach);
		dma_buf_put(dmabuf);
		return -EINVAL;
	}

	dma_sync_sgtable_for_cpu(iommu->dev, sgt, DMA_FROM_DEVICE);
	dsb(ish);

	dma_buf_unmap_attachment(attach, sgt, DMA_BIDIRECTIONAL);
	dma_buf_detach(dmabuf, attach);
	dma_buf_put(dmabuf);

	return 0;
}

static long dksm_iommu_dev_ioctl(struct file *file, u32 cmd, unsigned long argp)
{
	struct dksm_iommu_context *iommu;
	struct dmabuf_map_data map_data = {0};
	int ret = 0;

	if (!file || !argp) {
		DPU_ERROR("invalid params:%pK\n", file);
		return -EINVAL;
	}

	iommu = (struct dksm_iommu_context *)(file->private_data);
	if (IS_ERR_OR_NULL(iommu)) {
		DPU_ERROR("iommu dev is null\n");
		return -EINVAL;
	}

	if (copy_from_user(&map_data, (void __user *)(uintptr_t)argp, sizeof(struct dmabuf_map_data))) {
		DPU_ERROR("iova_info copy_from_user fail");
		return -EINVAL;
	}

	if (unlikely(map_data.share_fd < 0)) {
		DPU_ERROR("share_fd is invalid!");
		return -EINVAL;
	}

	switch (cmd) {
	case IOMMU_MAP_IOVA:
		ret = dksm_iommu_buffer_iova_map(iommu, &map_data);
		break;
	case IOMMU_GET_IOVA:
		ret = dksm_iommu_buffer_iova_get(iommu, &map_data);
		break;
	case IOMMU_SYNC_CACHE_FOR_CPU:
		ret = dksm_iommu_buffer_cache_sync_for_cpu(iommu, &map_data);
		break;
	default:
		DPU_ERROR("invalid cmd %d\n", cmd);
		return -EINVAL;
	}

	if (ret != 0) {
		DPU_ERROR("iommu buffer handle failed");
		return -EINVAL;
	}

	ret = copy_to_user((void __user *)(uintptr_t)argp, &map_data, sizeof(struct dmabuf_map_data));
	if (ret != 0) {
		DPU_ERROR("copy_to_user failed");
		return -EFAULT;
	}

	return 0;
}

static int dksm_iommu_open(struct inode *inode, struct file *file)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();

	file->private_data = iommu;
	if (!iommu->is_inited) {
		DPU_INFO("iommu context has not be initialized!\n");
		return -EINVAL;
	}

	atomic_inc(&dksm_iommu_dev_count);
	DPU_INFO("open dpu iommu success\n");
	return 0;
}

static int dksm_iommu_release(struct inode *inode, struct file *file)
{
	int ref = atomic_dec_return(&dksm_iommu_dev_count);

	DPU_INFO("close dpu iommu success, refcount=%d, comm=%s, pid=%d\n",
		ref, current->comm, current->pid);
	return 0;
}

static const struct file_operations dksm_iommu_fops = {
	.owner = THIS_MODULE,
	.open = dksm_iommu_open,
	.release = dksm_iommu_release,
	.compat_ioctl = dksm_iommu_dev_ioctl,
	.unlocked_ioctl = dksm_iommu_dev_ioctl,
};

static int dksm_iommu_dev_init(struct dksm_iommu_context *iommu)
{
	int ret;

	iommu->chrdev.name = DPU_IOMMU_DRV_NAME;
	iommu->chrdev.fops = &dksm_iommu_fops;
	iommu->chrdev.drv_data = iommu;
	ret = dksm_create_chrdev(&iommu->chrdev);
	if (ret) {
		DPU_ERROR("create wb dev failed\n");
		return ret;
	}

	return 0;
}

static void dkms_iommu_dmabuf_unmap_hook_func(void *data, struct dma_buf *dmabuf)
{
	/*
	 * ATTENTION:
	 * This hook is called from android_vh_dma_buf_release (dma-buf final release).
	 * The call context may be atomic / preempt-disabled.
	 * - Do NOT call any sleeping APIs here (mutex_lock, kzalloc(GFP_KERNEL), etc.)
	 * - Do NOT call dma-buf detach/unmap here, directly or indirectly.
	 */
	dksm_iommu_unmap_dmabuf(dmabuf);
}

struct __find_tracepoint_cb_data {
	const char *tp_name;
	struct tracepoint *tpoint;
};

static void __find_tracepoint_cb(struct tracepoint *tp, void *priv)
{
	struct __find_tracepoint_cb_data *data = priv;

	if (!data->tpoint && !strcmp(data->tp_name, tp->name))
		data->tpoint = tp;
}

static struct tracepoint *find_tracepoint(const char *tp_name)
{
	struct __find_tracepoint_cb_data data = {
		.tp_name = tp_name,
	};

	for_each_kernel_tracepoint(__find_tracepoint_cb, &data);

	return data.tpoint;
}

int dksm_iommu_context_init(struct device *dev)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();
	int ret;

	if (iommu->is_inited) {
		DPU_INFO("iommu context has already initialized!\n");
		return 0;
	}

	iommu->dev = dev;
	spin_lock_init(&iommu->iova_lock);
	iommu->iova_root = RB_ROOT;

	iommu->iova_start = IOVA_START_ADDR;
	iommu->iova_size = IOVA_POOL_SIZE;
	iommu->iova_align = IOVE_ALIGN;
	iommu->iova_pool = dksm_iommu_iova_pool_setup(iommu);
	if (!iommu->iova_pool) {
		DPU_ERROR("create iova_pool failed\n");
		return PTR_ERR(iommu->iova_pool);
	}

	ret = dksm_iommu_dev_init(iommu);
	if (ret) {
		DPU_ERROR("iommu dev init failed\n");
		return ret;
	}

	tracepoint_probe_register(
		find_tracepoint("android_vh_dma_buf_release"),
		dkms_iommu_dmabuf_unmap_hook_func,
		NULL);

	iommu->is_inited = true;

	return 0;
}

void dksm_iommu_context_deinit(void)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();

	if (!iommu->is_inited)
		return;

	tracepoint_probe_unregister(
		find_tracepoint("android_vh_dma_buf_release"),
		dkms_iommu_dmabuf_unmap_hook_func,
		NULL);

	dksm_destroy_chrdev(&iommu->chrdev);
	gen_pool_destroy(iommu->iova_pool);
}

/*
 * Note: this function increments iova_dom->ref.
 * Caller must call dksm_iommu_put_iova_domain() after use.
 */
static struct iova_domain *dksm_iommu_get_iova_domain_by_tlb_pa(dma_addr_t tlb_pa)
{
	struct dksm_iommu_context *iommu = dksm_iommu_get_instance();
	struct iova_domain *iova_dom = NULL;
	struct rb_node *n = NULL;

	spin_lock(&iommu->iova_lock);
	for (n = rb_first(&iommu->iova_root); n; n = rb_next(n)) {
		iova_dom = rb_entry(n, struct iova_domain, node);
		if (iova_dom->tlb_pa == tlb_pa) {
			atomic64_inc(&iova_dom->ref);
			spin_unlock(&iommu->iova_lock);
			return iova_dom;
		}
	}
	spin_unlock(&iommu->iova_lock);
	return NULL;
}

void dksm_iommu_tlb_buffer_check_and_repair(dma_addr_t tlb_pa)
{
	static DEFINE_MUTEX(check_repair_lock);
	struct dksm_mem_pool *mem_pool;
	struct iova_domain *iova_dom;

	mem_pool = get_dksm_mem_pool();
	if (!mem_pool || tlb_pa < mem_pool->pool_phy_addr ||
	    tlb_pa >= mem_pool->pool_phy_addr + mem_pool->pool_size)
		return;

	mutex_lock(&check_repair_lock);

	iova_dom = dksm_iommu_get_iova_domain_by_tlb_pa(tlb_pa);
	if (!iova_dom) {
		DPU_INFO("no iova_dom for tlb_pa=0x%llx\n", (u64)tlb_pa);
		goto unlock;
	}

	dksm_iommu_fill_pt_entry_repair(iova_dom);

	dksm_iommu_put_iova_domain(iova_dom);
unlock:
	mutex_unlock(&check_repair_lock);
}

void dksm_iommu_dump_tlb_buffer(phys_addr_t tlb_pa, u64 frame_no, u64 ts_top, u32 tbu_id)
{
	struct dksm_mem_pool *mem_pool;
	struct iova_domain *iova_dom;

	mem_pool = get_dksm_mem_pool();
	if (!mem_pool || tlb_pa < mem_pool->pool_phy_addr ||
	    tlb_pa >= mem_pool->pool_phy_addr + mem_pool->pool_size) {
		DPU_INFO("tbu_id=%u: tlb_pa=%pa not in mem pool, skip\n",
			 tbu_id, &tlb_pa);
		return;
	}

	iova_dom = dksm_iommu_get_iova_domain_by_tlb_pa(tlb_pa);
	if (iova_dom) {
		dpu_dump_iova_dom_to_file(iova_dom, frame_no, ts_top, tbu_id);
		dksm_iommu_put_iova_domain(iova_dom);
	} else {
		DPU_INFO("tbu_id=%u: no iova_dom for tlb_pa=%pa, dump one page\n",
			 tbu_id, &tlb_pa);
		dpu_dump_tlb_page_to_file(tlb_pa, frame_no, ts_top, tbu_id);
	}
}

void dksm_iommu_dump_iova_domain_by_dmabuf(struct dma_buf *dmabuf)
{
	struct iova_domain *iova_dom;

	if (!dmabuf) {
		DPU_INFO("dmabuf is NULL\n");
		return;
	}

	iova_dom = dksm_iommu_get_iova_domain_by_dmabuf(dksm_iommu_get_instance(), dmabuf);
	if (!iova_dom) {
		DPU_INFO("no iova_domain for dmabuf %pK\n", dmabuf);
		return;
	}

	DPU_INFO("iova_dom: %pK\n", iova_dom);
	DPU_INFO("\tis_afbc:%d\n", iova_dom->is_afbc);
	DPU_INFO("\tis_scramble_en:%d\n", iova_dom->is_scramble_en);
	DPU_INFO("\tafbc_header_page_count:%lld\n", iova_dom->afbc_header_page_count);
	DPU_INFO("\tsize:0x%x\n", iova_dom->size);
	DPU_INFO("\tplane_num:%d\n", iova_dom->plane_num);
	DPU_INFO("\tiova_offsets:0x%x 0x%x 0x%x\n", iova_dom->iova_offsets[0],
		 iova_dom->iova_offsets[1], iova_dom->iova_offsets[2]);
	DPU_INFO("\tiova:0x%lx\n", iova_dom->iova);
	DPU_INFO("\ttlb_size:0x%x(aligned), 0x%x(real)\n",
		 iova_dom->tlb_size, GET_TLB_SIZE(iova_dom->size));
	DPU_INFO("\ttlb:0x%lx\n", (unsigned long)iova_dom->tlb_pa);
	DPU_INFO("\ttlb_offsets:0x%x 0x%x 0x%x\n", iova_dom->tlb_offsets[0],
		 iova_dom->tlb_offsets[1], iova_dom->tlb_offsets[2]);
}
