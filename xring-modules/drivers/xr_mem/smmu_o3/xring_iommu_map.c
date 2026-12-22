// SPDX-License-Identifier: GPL-2.0
/*
 * X-Ring iommu mapping core.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#include <linux/bitops.h>
#include <linux/debugfs.h>
#include <linux/dma-buf.h>
#include <linux/genalloc.h>
#include <linux/iommu.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/sizes.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/scatterlist.h>
#include <linux/version.h>

#include "xring_smmu.h"
#include "xring_iommu_map.h"
#include "xring_iommu_iova_cookie.h"
#include "soc/xring/xr_dmabuf_helper.h"
#include "xring_io_pgtable.h"

void xring_iommu_flush_tlb(struct device *dev,
				struct iommu_domain *domain)
{
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0))
	return iommu_flush_iotlb_all(domain);
#else
	struct iommu_fwspec *fwspec = dev_iommu_fwspec_get(dev);

	if (!fwspec) {
		smmu_err(dev, "iommu_fwspec is null\n");
		return;
	}

	if (!fwspec->ops) {
		smmu_err(dev, "iommu_fwspec ops is null\n");
		return;
	}

	if (fwspec->ops->default_domain_ops->flush_iotlb_all)
		fwspec->ops->default_domain_ops->flush_iotlb_all(domain);
#endif
}
unsigned long xring_iommu_map(struct device *dev, phys_addr_t paddr,
				size_t size, int prot)
{
	unsigned long iova;
	size_t iova_size = ALIGN(size, PAGE_SIZE);
	int ret;
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie  *iova_cookie = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return DMA_MAPPING_ERROR;
	}

	prot |= IOMMU_READ | IOMMU_WRITE;
	smmu_domain = to_smmu_domain(domain);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
			smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return paddr;

	/* stage1 */
	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "xring_iommu_cookie is null\n");
		return DMA_MAPPING_ERROR;
	}

	if (!iova_cookie->iova_pool) {
		smmu_err(dev, "iova_pool is null\n");
		return DMA_MAPPING_ERROR;
	}

	iova = xring_iommu_iova_alloc(iova_cookie->iova_pool, iova_size,
					iova_cookie->iova_align);
	if (!iova && (iova_cookie->iova_free == DELAYED_FREE))
		iova = xring_iommu_realloc_iova(dev, domain, iova_size);

	if (!iova) {
		smmu_err(dev, "alloc iova failed! size 0x%zx\n", size);
		return DMA_MAPPING_ERROR;
	}

	ret = iommu_map(domain, iova, paddr, size, prot,
		smmu_domain->atomic_flag ? GFP_ATOMIC : GFP_KERNEL);
	if (ret) {
		smmu_err(dev, "map fail, address 0x%llx, size 0x%zx\n", paddr, size);
		if (iova_cookie->iova_free == DELAYED_FREE)
			xring_iommu_iova_free_delay(iova_cookie, iova, iova_size);
		else
			xring_iommu_iova_free_imme(iova_cookie->iova_pool, iova, iova_size);

		return DMA_MAPPING_ERROR;
	}

	return iova;
}

int xring_iommu_unmap(struct device *dev, unsigned long iova, size_t size)
{
	size_t iova_size = ALIGN(size, PAGE_SIZE);
	size_t unmap_size;
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return -ENODEV;
	}
	smmu_domain = to_smmu_domain(domain);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
			smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return 0;

	/* stage1 */
	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iova_cookie is null\n");
		return -ENODEV;
	}

	if (!iova_cookie->iova_pool) {
		smmu_err(dev, "iova_pool is null\n");
		return -ENODEV;
	}

	unmap_size = iommu_unmap(domain, iova, iova_size);
	if (unmap_size != iova_size) {
		smmu_err(dev, "unmap fail! size 0x%lx, unmap_size 0x%zx\n",
			size, unmap_size);
		return -EINVAL;
	}

	if (iova_cookie->iova_free == DELAYED_FREE) {
		xring_iommu_iova_free_delay(iova_cookie, iova, iova_size);
		return 0;
	}
	xring_iommu_iova_free_imme(iova_cookie->iova_pool, iova, iova_size);

	return 0;
}
EXPORT_SYMBOL(xring_iommu_unmap);

static size_t xring_smmu_prepare_align_map_sg(struct device *dev, struct scatterlist *sg, int nents)
{
	size_t iova_len = 0;
	struct scatterlist *s = NULL, *prev = NULL;
	int i;
	struct arm_smmu_master *master = dev_iommu_priv_get(dev);
	struct arm_smmu_domain *smmu_domain = master->domain;
	unsigned long mask = dma_get_seg_boundary(dev);

	for_each_sg(sg, s, nents, i) {
		smmu_debug(SMMU_DEBUG_MAP_SG, dev,
			"i:%d, offset:0x%x, length:0x%x,dma_length:0x%x, dma_address:0x%llx\n",
			i, s->offset, s->length, s->dma_length, s->dma_address);

		size_t s_iova_off = xring_iova_offset(smmu_domain, s->offset);
		size_t s_length = s->length;
		size_t pad_len = (mask - iova_len + 1) & mask;

		sg_dma_address(s) = s_iova_off;
		sg_dma_len(s) = s_length;
		s->offset -= s_iova_off;
		s_length = xring_iova_align(smmu_domain, s_length + s_iova_off);
		s->length = s_length;

		if (pad_len && pad_len < s_length - 1) {
			if (prev)
				prev->length += pad_len;
			iova_len += pad_len;
		}

		iova_len += s_length;
		prev = s;
		smmu_debug(SMMU_DEBUG_MAP_SG, dev,
			"i:%d, offset:0x%x, length:0x%x,dma_length:0x%x, dma_address:0x%llx\n",
			i, s->offset, s->length, s->dma_length, s->dma_address);
	}

	return iova_len;
}

static int xring_smmu_finalise_sg(struct device *dev, struct scatterlist *sg, int nents,
		unsigned long iova)
{
	struct scatterlist *s = NULL, *cur = sg;
	unsigned long seg_mask = dma_get_seg_boundary(dev);
	unsigned int cur_len = 0, max_len = dma_get_max_seg_size(dev);
	int i = 0, count = 0;
	dma_addr_t dma_addr = iova;

	smmu_debug(SMMU_DEBUG_MAP_SG, dev, "nents:%d, max_len:0x%x, seg_mask:0x%lx\n",
					nents, max_len, seg_mask);
	for_each_sg(sg, s, nents, i) {
		smmu_debug(SMMU_DEBUG_MAP_SG, dev,
			"i:%d, offset:0x%x, length:0x%x,dma_length:0x%x, dma_address:0x%llx\n",
			i, s->offset, s->length, s->dma_length, s->dma_address);
		unsigned int s_iova_off = sg_dma_address(s);
		unsigned int s_length = sg_dma_len(s);
		unsigned int s_iova_len = s->length;

		s->offset += s_iova_off;
		s->length = s_length;
		sg_dma_address(s) = DMA_MAPPING_ERROR;
		sg_dma_len(s) = 0;

		if (cur_len && !s_iova_off && (dma_addr & seg_mask) &&
				(max_len - cur_len >= s_length)) {
			cur_len += s_length;
		} else {
			if (i > 0)
				cur = sg_next(cur);
			cur_len = s_length;
			count++;

			sg_dma_address(cur) = dma_addr + s_iova_off;
		}

		sg_dma_len(cur) = cur_len;
		dma_addr += s_iova_len;

		if (s_length + s_iova_off < s_iova_len)
			cur_len = 0;

		smmu_debug(SMMU_DEBUG_MAP_SG, dev,
			"i:%d, offset:0x%x, length:0x%x,dma_length:0x%x, dma_address:0x%llx\n",
			i, s->offset, s->length, s->dma_length, s->dma_address);
	}

	return count;
}

int xring_iommu_unmap_in_stage2(struct iommu_domain *domain, unsigned long iova, size_t size)
{
	struct io_pgtable_ops *ops = to_smmu_domain(domain)->pgtbl_ops;
	size_t pgsize, count;

	pgsize = PAGE_SIZE;
	count = ALIGN(size, PAGE_SIZE) >> PAGE_SHIFT;

	return xring_io_pgtable_unmap_pages_s2(ops, iova, pgsize, count, NULL);
}

int xring_iommu_map_in_stage2(struct iommu_domain *domain, unsigned long iova,
		phys_addr_t paddr, size_t size, int prot)
{
	int ret = 0;
	size_t orig_size = size;
	unsigned long orig_iova = iova;
	size_t pgsize, count;
	struct io_pgtable_ops *ops = to_smmu_domain(domain)->pgtbl_ops;
	gfp_t gfp = GFP_KERNEL;

	while (size) {
		size_t mapped = 0;

		pgsize = PAGE_SIZE;
		count = ALIGN(size, PAGE_SIZE) >> PAGE_SHIFT;
		ret = xring_io_pgtable_map_pages_s2(ops, iova, paddr, pgsize, count,
					prot, gfp, &mapped);
		/*
		 * Some pages may have been mapped, even if an error occurred,
		 * so we should account for those so they can be unmapped.
		 */
		size -= mapped;

		if (ret)
			break;

		iova += mapped;
		paddr += mapped;
	}

	if (ret)
		xring_iommu_unmap_in_stage2(domain, orig_iova, orig_size - size);

	return ret;
}

int xring_iommu_unmap_sg_in_stage2(struct iommu_domain *domain, struct scatterlist *sg,
		unsigned int nents, size_t mapped)
{
	unsigned int i = 0;
	size_t len = 0;
	int ret;

	while (i < nents && len < mapped) {
		phys_addr_t s_phys = sg_phys(sg);

		ret = xring_iommu_unmap_in_stage2(domain, s_phys, ALIGN(sg->length, PAGE_SIZE));
		if (!ret)
			return ret;

		len += ALIGN(sg->length, PAGE_SIZE);

		if (++i < nents)
			sg = sg_next(sg);
	}

	return len;
}

ssize_t xring_iommu_map_sg_in_stage2(struct iommu_domain *domain, struct scatterlist *sg,
		unsigned int nents, int prot)
{
	struct scatterlist *orig_sg = sg;
	unsigned int i = 0;
	size_t len = 0, mapped = 0;
	phys_addr_t start = 0;
	unsigned long iova = sg_phys(sg);
	int ret;

	while (i < nents) {
		phys_addr_t s_phys = sg_phys(sg);

		if (len && s_phys != start + len) {
			ret = xring_iommu_map_in_stage2(domain, iova, start,
					len, prot);
			if (ret)
				goto out_err;

			mapped += len;
			len = 0;
		}

		if (sg_dma_is_bus_address(sg))
			goto next;

		if (len) {
			len += sg->length;
		} else {
			len = sg->length;
			start = s_phys;
			/* updata iova */
			iova = start;
		}

next:
		if (++i < nents)
			sg = sg_next(sg);
	}

	return mapped;

out_err:
	/* undo mappings already done */
	xring_iommu_unmap_sg_in_stage2(domain, orig_sg, nents, mapped);

	return ret;
}

size_t xring_iommu_sg_size_get(struct scatterlist *sgl, int nents)
{
	int i;
	size_t iova_size = 0;
	struct scatterlist *sg = NULL;

	for_each_sg(sgl, sg, nents, i)
		iova_size += (size_t)ALIGN(sg->length, PAGE_SIZE);

	return iova_size;
}

static ssize_t xring_map_sg_with_afbc(struct iommu_domain *domain, unsigned long iova,
		struct scatterlist *sgl, unsigned int nents, int prot, s64 header_size)
{
	struct scatterlist *sg;
	const struct iommu_domain_ops *ops = domain->ops;
	size_t mapped = 0;
	int ret, i = 0;
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);
	gfp_t gfp = smmu_domain->atomic_flag ? GFP_ATOMIC : GFP_KERNEL;

	for_each_sg(sgl, sg, nents, i) {
		unsigned int sg_page_count = sg->length >> PAGE_SHIFT;

		if (header_size >= sg_page_count) {
			ret = iommu_map(domain, iova + mapped, sg_phys(sg), sg->length, prot, gfp);
			if (ret)
				goto out_err;

			header_size -= sg_page_count;
		} else if (header_size > 0 && header_size < sg_page_count) {
			unsigned long long no_afbc_length = header_size << PAGE_SHIFT;

			ret = iommu_map(domain, iova + mapped, sg_phys(sg), no_afbc_length, prot, gfp);
			if (ret)
				goto out_err;

			ret = iommu_map(domain, iova + mapped + no_afbc_length,
						(sg_phys(sg) + no_afbc_length) | 1ULL << 38,
						sg->length - no_afbc_length, prot, gfp);
			if (ret)
				goto out_err;
			header_size = 0;
		} else {
			ret = iommu_map(domain, iova + mapped, sg_phys(sg) | 1ULL << 38,
						sg->length, prot, gfp);
			if (ret)
				goto out_err;
		}
		mapped += sg->length;
	}

	if (ops->iotlb_sync_map)
		ops->iotlb_sync_map(domain, iova, mapped);
	return mapped;

out_err:
	/* undo mappings already done */
	iommu_unmap(domain, iova, mapped);

	return ret;
}

static unsigned long __xring_iommu_map_sg(struct device *dev,
				struct scatterlist *sgl, int prot,
				unsigned long *out_size, s64 header_size)
{
	int nents = sg_nents(sgl);
	struct gen_pool *iova_pool = NULL;
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	size_t iova_size = xring_iommu_sg_size_get(sgl, nents);
	size_t map_size;
	unsigned long iova;
	struct arm_smmu_domain *smmu_domain = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return DMA_MAPPING_ERROR;
	}
	smmu_domain = to_smmu_domain(domain);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
			smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return sg_phys(sgl);

	/* stage1 */
	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie)
		return DMA_MAPPING_ERROR;

	iova_pool = iova_cookie->iova_pool;
	if (!iova_pool) {
		smmu_err(dev, "iova pool is null\n");
		return DMA_MAPPING_ERROR;
	}

	iova = xring_iommu_iova_alloc(iova_pool, iova_size, iova_cookie->iova_align);
	if (!iova && (iova_cookie->iova_free == DELAYED_FREE))
		iova = xring_iommu_realloc_iova(dev, domain, iova_size);

	if (!iova) {
		smmu_err(dev, "alloc iova failed, size 0x%zx\n", iova_size);
		return DMA_MAPPING_ERROR;
	}

	if (!header_size)
		map_size = iommu_map_sg(domain, iova, sgl, nents, prot,
			smmu_domain->atomic_flag ? GFP_ATOMIC : GFP_KERNEL);
	else
		map_size = xring_map_sg_with_afbc(domain, iova, sgl, nents, prot, header_size);

	if (map_size != iova_size) {
		smmu_err(dev, "map fail! iova 0x%lx, iova_size 0x%zx\n",
			iova, iova_size);
		if (iova_cookie->iova_free == DELAYED_FREE)
			xring_iommu_iova_free_delay(iova_cookie, iova, iova_size);
		else
			xring_iommu_iova_free_imme(iova_pool, iova, iova_size);

		return DMA_MAPPING_ERROR;
	}
	*out_size = (unsigned long)iova_size;

	return iova;
}

unsigned long xring_iommu_map_sg(struct device *dev, struct scatterlist *sgl,
				int nelems, int prot, unsigned long *out_size, s64 header_size)
{
	unsigned long iova;
	size_t iova_len;
	int count;

	iova_len = xring_smmu_prepare_align_map_sg(dev, sgl, nelems);
	if (!iova_len) {
		smmu_err(dev, "iova_len is 0\n");
		return DMA_MAPPING_ERROR;
	}

	prot |= IOMMU_READ | IOMMU_WRITE;
	iova = __xring_iommu_map_sg(dev, sgl, prot, out_size, header_size);
	if (!iova) {
		smmu_err(dev, "map_sg: nelems:%d, prot:%x\n", nelems, prot);
		return DMA_MAPPING_ERROR;
	}

	count = xring_smmu_finalise_sg(dev, sgl, nelems, iova);
	if (!count) {
		smmu_err(dev, "count is 0\n");
		return DMA_MAPPING_ERROR;
	}

	return iova;
}

static int xring_iommu_unmap_sg_check(struct iommu_domain *domain,
				unsigned long iova, size_t iova_size)
{
	struct rb_node *n = NULL;
	struct iova_entry *iova_entry = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	bool is_overlap = false;
	int ret = 0;

	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(NULL, "iommu domain iova_cookie is null\n");
		return -EINVAL;
	}

	spin_lock(&iova_cookie->lock);
	for (n = rb_first(&iova_cookie->iova_root); n; n = rb_next(n)) {
		iova_entry = rb_entry(n, struct iova_entry, node);
		is_overlap = max(iova_entry->iova, iova) <
			min(iova_entry->iova + iova_entry->size,
				iova + iova_size);
		/*lint -e548 */
		if (is_overlap) {
			smmu_err(NULL, "iova_entry iova: 0x%lx, size: 0x%lx\n"
				"iova: 0x%lx, size: 0x%lx\n",
				iova_entry->iova, iova_entry->size,
				iova, iova_size);
			ret = -EINVAL;
			WARN_ON(1);
			break;
		}
		/*lint +e548 */
	}
	spin_unlock(&iova_cookie->lock);

	return ret;
}

static int __xring_iommu_unmap_sg(struct device *dev, struct iommu_domain *domain,
				unsigned long iova, size_t iova_size, struct scatterlist *sgl)
{
	size_t unmap_size;
	int ret;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	struct gen_pool *iova_pool = NULL;
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
			smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return 0;

	/* stage1 */
	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iommu domain iova_cookie is null\n");
		return -EINVAL;
	}

	iova_pool = iova_cookie->iova_pool;
	if (!iova_pool) {
		smmu_err(dev, "iova pool is null\n");
		return -EINVAL;
	}

	ret = gen_pool_has_addr(iova_pool, iova, iova_size);
	if (!ret) {
		smmu_err(dev, "illegal para, iova = %lx, size = %lx\n",
			iova, iova_size);
		return -EINVAL;
	}

	unmap_size = iommu_unmap(domain, iova, iova_size);
	if (ALIGN(unmap_size, PAGE_SIZE) != iova_size) {
		smmu_err(dev, "unmap fail! size 0x%lx, unmap_size 0x%zx\n",
			iova_size, unmap_size);
		return -EINVAL;
	}

	if (iova_cookie->iova_free == DELAYED_FREE) {
		xring_iommu_iova_free_delay(iova_cookie, iova, iova_size);
		return 0;
	}
	xring_iommu_iova_free_imme(iova_pool, iova, iova_size);

	return 0;
}

int xring_iommu_unmap_sg(struct device *dev, struct scatterlist *sgl, int nelems)
{
	int ret;
	unsigned long iova;
	struct arm_smmu_master *master = dev_iommu_priv_get(dev);
	struct arm_smmu_domain *smmu_domain = master->domain;
	size_t iova_off = xring_iova_offset(smmu_domain, sgl->offset);
	size_t iova_size;
	struct iommu_domain *domain = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return -EINVAL;
	}

	iova = sg_dma_address(sgl) - iova_off;
	iova_size = xring_iommu_sg_size_get(sgl, nelems);
	ret = xring_iommu_unmap_sg_check(domain, iova, iova_size);
	if (ret) {
		smmu_err(dev, "unmap_sg check fail!\n");
		return ret;
	}

	ret = __xring_iommu_unmap_sg(dev, domain, iova, iova_size, sgl);

	return ret;
}

static struct iova_entry *xring_iova_entry_get(struct rb_root *rbroot,
						struct dma_buf *dmabuf)
{
	struct rb_node *n = NULL;
	struct iova_entry *iova_entry = NULL;
	u64 key = (u64)(uintptr_t)dmabuf;

	n = rbroot->rb_node;
	while (n) {
		iova_entry = rb_entry(n, struct iova_entry, node);
		if (key < iova_entry->key)
			n = n->rb_left;
		else if (key > iova_entry->key)
			n = n->rb_right;
		else
			return iova_entry;
	}

	return NULL;
}

static int xring_iommu_get_dmabuf_iova(struct device *dev,
				       struct xring_iommu_dma_cookie *iova_cookie,
				       struct dma_buf *dmabuf, unsigned long *iova)
{
	struct iova_entry *iova_entry = NULL;
	u64 ref;

	*iova = 0;
	iova_entry = xring_iova_entry_get(&iova_cookie->iova_root, dmabuf);
	if (!iova_entry)
		return 0;

	if (iova_entry->size < dmabuf->size) {
		smmu_err(dev, "size error, iova_entry: %lu, dmabuf: %zu\n",
			iova_entry->size, dmabuf->size);
		return -EINVAL;
	}

	ref = atomic64_inc_return(&iova_entry->ref);

	*iova = iova_entry->iova;

	smmu_debug(SMMU_DEBUG_DMA, dev, "get iova_entry, iova=0x%lx, size=%lu, ref:%llu\n",
		iova_entry->iova, iova_entry->size, ref);

	return 0;
}

static void xring_iova_entry_info(struct device *dev)
{
	struct rb_node *n = NULL;
	struct iova_entry *iova_entry = NULL;
	unsigned long total_size = 0;
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return;
	}

	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iommu domain cookie is null\n");
		return;
	}

	spin_lock(&iova_cookie->lock);
	for (n = rb_first(&iova_cookie->iova_root); n; n = rb_next(n)) {
		iova_entry = rb_entry(n, struct iova_entry, node);
		total_size += iova_entry->size;
		smmu_err(dev, "iova: 0x%lx, size: 0x%lx\n",
			iova_entry->iova, iova_entry->size);
	}
	spin_unlock(&iova_cookie->lock);

	smmu_err(dev, "domain total size: %lu\n", total_size);
}

static int iova_entry_add(struct rb_root *rb_root,
				struct iova_entry *iova_entry)
{
	struct rb_node **p = &rb_root->rb_node;
	struct rb_node *parent = NULL;
	struct iova_entry *entry = NULL;

	while (*p) {
		parent = *p;
		entry = rb_entry(parent, struct iova_entry, node);

		if (iova_entry->key < entry->key) {
			p = &(*p)->rb_left;
		} else if (iova_entry->key > entry->key) {
			p = &(*p)->rb_right;
		} else {
			smmu_err(NULL, "iova already in tree\n");
			WARN_ON(1);
			return -EEXIST;
		}
	}

	rb_link_node(&iova_entry->node, parent, p);
	rb_insert_color(&iova_entry->node, rb_root);
	return 0;
}

static struct iova_entry *init_iova_entry(struct dma_buf *dmabuf)
{
	struct iova_entry *iova_entry = NULL;

	iova_entry = kzalloc(sizeof(*iova_entry), GFP_KERNEL);
	if (!iova_entry)
		return ERR_PTR(-ENOMEM);

	atomic64_set(&iova_entry->ref, 1);
	iova_entry->key = (u64)(uintptr_t)dmabuf;
	return iova_entry;
}

static long long xr_dmabuf_get_headersize_internal(struct dma_buf *dmabuf)
{
	struct xr_heap_buffer_header *header;
	long long headersize;

	if (!dmabuf || !dmabuf->priv) {
		smmu_err(NULL, "input parameter error\n");
		return -EINVAL;
	}

	header = (struct xr_heap_buffer_header *)(dmabuf->priv);
	headersize = header->header_size;

	return headersize;
}

unsigned long xring_iommu_map_dmabuf_internal(struct device *dev,
			struct dma_buf *dmabuf, struct sg_table *sgt, int prot)
{
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	struct iova_entry *iova_entry = NULL;
	struct scatterlist *sg = NULL;
	unsigned long iova = 0;
	unsigned long iova_temp = 0;
	unsigned long __maybe_unused mapped = 0;
	int i = 0;
	unsigned long size = 0;
	struct arm_smmu_master *master = dev_iommu_priv_get(dev);
	struct arm_smmu_device *smmu = master->smmu;

	if (!smmu || !smmu->wrapper)
		return DMA_MAPPING_ERROR;

	for_each_sg(sgt->sgl, sg, sgt->orig_nents, i)
		size += sg->length;

	if (!smmu->wrapper->enable_dmabuf_ref && !arm_smmu_is_shared_domain(dev)) {
		iova = xring_iommu_map_sg(dev, sgt->sgl, sgt->orig_nents, prot,
			&size, xr_dmabuf_get_headersize_internal(dmabuf));
		if (iova == DMA_MAPPING_ERROR) {
			smmu_err(dev, "map dmabuf sg fail!\n");
			return DMA_MAPPING_ERROR;
		}
		smmu_debug(SMMU_DEBUG_DMA, dev, "map dmabuf: 0x%llx, iova: 0x%lx , size: 0x%lx\n",
			(unsigned long long)dmabuf, iova, size);

		return iova;
	}

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return DMA_MAPPING_ERROR;
	}

	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iova iova_cookie is null\n");
		return DMA_MAPPING_ERROR;
	}

	/* first check */
	spin_lock(&iova_cookie->lock);
	if (xring_iommu_get_dmabuf_iova(dev, iova_cookie, dmabuf, &iova)) {
		smmu_err(dev, "get dmabuf iova error\n");
		spin_unlock(&iova_cookie->lock);
		goto fail_info;
	}
	spin_unlock(&iova_cookie->lock);

	if (iova) {
		smmu_debug(SMMU_DEBUG_DMA, dev, "dmabuf:%llx already mapped, get iova: %lx, mapped: %lx\n",
			(unsigned long long)dmabuf, iova, mapped);

		return iova;
	}

	iova_entry = init_iova_entry(dmabuf);
	if (IS_ERR(iova_entry)) {
		smmu_err(dev, "init_iova_entry fail!\n");
		return DMA_MAPPING_ERROR;
	}

	iova_temp = xring_iommu_map_sg(dev, sgt->sgl, sgt->orig_nents, prot,
		&iova_entry->size, xr_dmabuf_get_headersize_internal(dmabuf));
	if (iova_temp == DMA_MAPPING_ERROR) {
		smmu_err(dev, "map dmabuf sg fail!\n");
		goto fail_out;
	}

	/* second check */
	spin_lock(&iova_cookie->lock);
	if (xring_iommu_get_dmabuf_iova(dev, iova_cookie, dmabuf, &iova)) {
		spin_unlock(&iova_cookie->lock);
		smmu_err(dev, "get dmabuf iova error\n");
		goto fail_out;
	}

	if (iova) {
		spin_unlock(&iova_cookie->lock);

		if (__xring_iommu_unmap_sg(dev, domain, iova_temp, iova_entry->size, sgt->sgl)) {
			smmu_err(dev, "unmap iova_temp failed!\n");
			goto fail_out;
		}
		kfree(iova_entry);
		smmu_debug(SMMU_DEBUG_DMA, dev,
			"dmabuf:%llx already mapped, get iova: %lx, "
			"mapped: %lx unmap iova_temp: %lx\n",
			(unsigned long long)dmabuf, iova, mapped, iova_temp);
	} else {
		iova_entry->iova = iova_temp;
		iova_entry->dev = dev;
		if (iova_entry_add(&iova_cookie->iova_root, iova_entry)) {
			spin_unlock(&iova_cookie->lock);
			smmu_err(dev, "iova_entry_add failed!\n");
			__xring_iommu_unmap_sg(dev, domain, iova_temp,
						iova_entry->size, sgt->sgl);
			goto fail_out;
		}
		spin_unlock(&iova_cookie->lock);
		smmu_debug(SMMU_DEBUG_DMA, dev, "insert new dmabuf entry, dmabuf: %llx, iova: %lx, size: %lu\n",
			(unsigned long long)dmabuf, iova_temp, iova_entry->size);

		return iova_temp;
	}

	return iova;

fail_out:
	kfree(iova_entry);
fail_info:
	xring_iova_entry_info(dev);

	return DMA_MAPPING_ERROR;
}

int xring_iommu_unmap_dmabuf_internal(struct device *dev, struct dma_buf *dmabuf,
				      struct sg_table *sgt)
{
	int ret;
	struct iova_entry *iova_entry = NULL;
	struct iommu_domain *domain = NULL;
	struct xring_iommu_dma_cookie *iova_cookie = NULL;
	unsigned long iova = 0;
	struct scatterlist *sg = NULL;
	int i = 0;
	unsigned long size = 0;
	struct arm_smmu_master *master = dev_iommu_priv_get(dev);
	struct arm_smmu_device *smmu = master->smmu;

	if (!smmu || !smmu->wrapper)
		return -ENODEV;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return -EINVAL;
	}

	iova = sgt->sgl->dma_address;
	for_each_sg(sgt->sgl, sg, sgt->orig_nents, i) {
		size += sg->length;
	}
	smmu_debug(SMMU_DEBUG_DMA, dev, "unmap dmabuf=0x%llx, iova=0x%lx, size=0x%lx\n",
		(unsigned long long)dmabuf, iova, size);

	if (!smmu->wrapper->enable_dmabuf_ref && !arm_smmu_is_shared_domain(dev)) {
		ret = __xring_iommu_unmap_sg(dev, domain, iova, size, sgt->sgl);
		return ret;
	}

	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iova iova_cookie is null\n");
		return -EINVAL;
	}
	spin_lock(&iova_cookie->lock);
	iova_entry = xring_iova_entry_get(&iova_cookie->iova_root, dmabuf);
	if (!iova_entry) {
		spin_unlock(&iova_cookie->lock);
		smmu_err(dev, "unmap buf no map data!\n");
		return -EINVAL;
	}

	if (!atomic64_dec_and_test(&iova_entry->ref)) {
		spin_unlock(&iova_cookie->lock);
		smmu_debug(SMMU_DEBUG_DMA, dev, "dec iova_entry, iova=0x%lx, size=%lu, ref:%llu\n",
			iova_entry->iova, iova_entry->size, atomic64_read(&iova_entry->ref));

		return 0;
	}

	rb_erase(&iova_entry->node, &iova_cookie->iova_root);
	spin_unlock(&iova_cookie->lock);
	ret = __xring_iommu_unmap_sg(dev, domain, iova_entry->iova, iova_entry->size, sgt->sgl);

	smmu_debug(SMMU_DEBUG_DMA, dev, "free iova_entry, iova=0x%lx, size=%lu\n",
		iova_entry->iova, iova_entry->size);
	kfree(iova_entry);

	return ret;
}
