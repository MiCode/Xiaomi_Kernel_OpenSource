// SPDX-License-Identifier: GPL-2.0
/*
 * X-Ring DMA-API to IOMMU-API.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#include <linux/acpi.h>
#include <linux/cache.h>
#include <linux/dma-direct.h>
#include <linux/dma-mapping.h>
#include <linux/dma-map-ops.h>
#include <linux/export.h>
#include <linux/genalloc.h>
#include <linux/gfp.h>
#include <linux/iommu.h>
#include <linux/pci.h>
#include <linux/version.h>
#include <linux/vmalloc.h>
#include <linux/scatterlist.h>
#include <asm/cacheflush.h>
#include <trace/hooks/iommu.h>
#include <soc/xring/xring_smmu_wrapper.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include "../../../common/drivers/iommu/dma-iommu.h"
#else
#include "drivers/iommu/dma-iommu.h"
#endif
#include "xring_smmu.h"
#include "xring_iommu_map.h"
#include "xring_iommu_dma.h"
#include "xring_smmu_debugfs.h"
#include "xring_iommu_iova_cookie.h"
#if IS_ENABLED(CONFIG_XRING_SLC)
#include "xring_slc_internal.h"
#endif

static int xring_dma_info_to_prot(enum dma_data_direction dir, bool coherent,
				unsigned long attrs)
{
	int prot = coherent ? IOMMU_CACHE : 0;
#if IS_ENABLED(CONFIG_XRING_SLC)
	prot |= IOMMU_SET_PROT_PARTID(prot, dma_get_attr_partid(attrs));
#endif

	switch (dir) {
	case DMA_BIDIRECTIONAL:
		return prot | IOMMU_READ | IOMMU_WRITE;
	case DMA_TO_DEVICE:
		return prot | IOMMU_READ;
	case DMA_FROM_DEVICE:
		return prot | IOMMU_WRITE;
	default:
		return 0;
	}
}

static phys_addr_t xring_iommu_iova_to_phys(struct device *dev, dma_addr_t iova)
{
	struct iommu_domain *domain = NULL;

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "has no iommu domain!\n");
		return SMMU_ERROR_PA;
	}

	return iommu_iova_to_phys(domain, iova);
}

static void xring_iommu_dma_sync_single_for_cpu(struct device *dev,
						dma_addr_t dma_handle, size_t size,
						enum dma_data_direction dir)
{
	struct arm_smmu_device *smmu;
	dma_addr_t dma_handle_input = dma_handle;

	if (dev_is_dma_coherent(dev))
		return;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu) {
		smmu_err(dev, "error, no smmu!\n");
		return;
	}

	// dma_handle is iova
	if (xring_smmu_use_default_iommu(dev)) {
		dma_handle = xring_iommu_iova_to_phys(dev, dma_handle);
		if (dma_handle == SMMU_ERROR_PA) {
			smmu_err(dev, "iova-0x%llx not exist\n", dma_handle_input);
			return;
		}
	}

	dma_sync_single_for_cpu(smmu->dev, dma_handle, size, dir);

	smmu_debug(SMMU_DEBUG_DMA, dev, "dma_handle:0x%llx, phys:0x%llx, size:%ld, dir:%d\n",
		dma_handle_input, dma_handle, size, dir);
}

static void xring_iommu_dma_sync_single_for_device(struct device *dev,
						dma_addr_t dma_handle, size_t size,
						enum dma_data_direction dir)
{
	struct arm_smmu_device *smmu;
	dma_addr_t dma_handle_input = dma_handle;

	if (dev_is_dma_coherent(dev))
		return;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu) {
		smmu_err(dev, "error, no smmu!\n");
		return;
	}

	// dma_handle is iova
	if (xring_smmu_use_default_iommu(dev)) {
		dma_handle = xring_iommu_iova_to_phys(dev, dma_handle);
		if (dma_handle == SMMU_ERROR_PA) {
			smmu_err(dev, "iova-0x%llx not exist\n", dma_handle_input);
			return;
		}
	}

	dma_sync_single_for_device(smmu->dev, dma_handle, size, dir);

	smmu_debug(SMMU_DEBUG_DMA, dev, "dma_handle:0x%llx, phys:0x%llx, size:%ld, dir:%d\n",
		dma_handle_input, dma_handle, size, dir);
}

static void xring_iommu_dma_sync_sg_for_cpu(struct device *dev,
					struct scatterlist *sgl, int nelems,
					enum dma_data_direction dir)
{
	struct scatterlist *sg;
	struct arm_smmu_device *smmu;
	int i;

	if (dev_is_dma_coherent(dev))
		return;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu)
		return;

	for_each_sg(sgl, sg, nelems, i)
		dma_sync_single_for_cpu(smmu->dev, sg_phys(sg), sg->length, dir);

	smmu_debug(SMMU_DEBUG_DMA, dev, "sgl:0x%lx, nelems:%d, dir:%d",
		(unsigned long)sgl, nelems, dir);
}

static void xring_iommu_dma_sync_sg_for_device(struct device *dev,
					struct scatterlist *sgl, int nelems,
					enum dma_data_direction dir)
{
	struct scatterlist *sg;
	struct arm_smmu_device *smmu;
	int i;

	if (dev_is_dma_coherent(dev))
		return;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu)
		return;

	for_each_sg(sgl, sg, nelems, i)
		dma_sync_single_for_device(smmu->dev, sg_phys(sg), sg->length, dir);

	smmu_debug(SMMU_DEBUG_DMA, dev, "sgl:0x%lx, nelems:%d, dir:%d",
		(unsigned long)sgl, nelems, dir);
}

static void *xring_iommu_dma_alloc(struct device *dev, size_t size,
				dma_addr_t *dma_handle, gfp_t gfp,
				unsigned long attrs)
{
	void *vaddr;
	unsigned long iova = 0;
	phys_addr_t phys = 0;
	size_t iosize = PAGE_ALIGN(size);
	int prot;
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct arm_smmu_device *smmu;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu)
		return NULL;
#endif

	if (WARN(!dev, "cannot alloc for unknown device\n"))
		return NULL;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	vaddr = dma_direct_alloc(dev, iosize, dma_handle, gfp, attrs);
#else
	vaddr = dma_alloc_attrs(smmu->dev, iosize, dma_handle, gfp, attrs);
#endif
	if (!vaddr) {
		smmu_err(dev, "alloc failed:size:%zx, %#x, attrs:%lx\n",
			size, gfp, attrs);
		return NULL;
	}

	phys = *dma_handle;

	// return dma_handle as iova
	if (xring_smmu_use_default_iommu(dev) && !xring_smmu_alloc_nomap(dev)) {
		prot = xring_dma_info_to_prot(
			DMA_BIDIRECTIONAL, dev_is_dma_coherent(dev), attrs);
		iova = xring_iommu_map(dev, phys, iosize, prot);
		if (iova == DMA_MAPPING_ERROR) {
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
			dma_direct_free(dev, size, vaddr, phys, attrs);
#else
			dma_free_attrs(smmu->dev, size, vaddr, phys, attrs);
#endif
			smmu_err(dev, "map iommu fail:size:%zx, %#x, attr:%lx\n",
				size, gfp, attrs);
			return NULL;
		}
		*dma_handle = iova;
	}

	smmu_debug(SMMU_DEBUG_DMA, dev, "vaddr:0x%lx, dma_handle:0x%llx, phys:0x%llx, size:%ld\n",
		(unsigned long)vaddr, *dma_handle, phys, size);

	return vaddr;
}

static void xring_iommu_dma_free(struct device *dev, size_t size, void *vaddr,
				dma_addr_t dma_handle, unsigned long attrs)
{
	size_t iosize = PAGE_ALIGN(size);
	dma_addr_t dma_handle_input = dma_handle;
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct arm_smmu_device *smmu;

	smmu = arm_smmu_get_dev_smmu(dev);
	if (!smmu)
		return;
#endif

	if (WARN(!dev, "cannot free for unknown device\n"))
		return;

	if (WARN(!vaddr, "cannot free for null pointer\n"))
		return;

	// dma_handle is iova
	if (xring_smmu_use_default_iommu(dev) && !xring_smmu_alloc_nomap(dev)) {
		dma_handle = xring_iommu_iova_to_phys(dev, dma_handle);
		if (dma_handle == SMMU_ERROR_PA) {
			smmu_err(dev, "iova-0x%llx not exist\n", dma_handle_input);
			return;
		}

		if (xring_iommu_unmap(dev, dma_handle_input, iosize)) {
			smmu_err(dev, "unmap:va:%pK, iova:%llx, phys:0x%llx, size:%zx\n",
				vaddr, dma_handle_input, dma_handle, size);
			return;
		}
	}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	dma_direct_free(dev, iosize, vaddr, dma_handle, attrs);
#else
	dma_free_attrs(smmu->dev, iosize, vaddr, dma_handle, attrs);
#endif
	smmu_debug(SMMU_DEBUG_DMA, dev, "vaddr:0x%lx, dma_handle:0x%llx, phys:0x%llx, size:%ld\n",
		(unsigned long)vaddr, dma_handle_input, dma_handle, size);
}

static dma_addr_t xring_iommu_dma_map_page(struct device *dev, struct page *page,
					unsigned long offset, size_t size,
					enum dma_data_direction dir,
					unsigned long attrs)
{
	struct arm_smmu_device *smmu = NULL;
	phys_addr_t phys;
	size_t iosize;
	int prot;
	unsigned long iova;
#if IS_ENABLED(CONFIG_XRING_SLC)
	unsigned int partid = 0;

	partid = dma_get_attr_partid(attrs);
#endif

	if (!dev || !page) {
		smmu_err(NULL, "input error, dev %pK, page %pK,\n", dev, page);
		return DMA_MAPPING_ERROR;
	}

	if (!size) {
		smmu_err(dev, "size is 0, no need to map\n");
		return DMA_MAPPING_ERROR;
	}

	phys = page_to_phys(page);
	iosize = PAGE_ALIGN(size + offset);
	prot = xring_dma_info_to_prot(dir, dev_is_dma_coherent(dev), attrs);
#if IS_ENABLED(CONFIG_XRING_SLC)
	prot |= IOMMU_SET_PROT_PARTID(prot, partid);
#endif
	iova = xring_iommu_map(dev, phys, iosize, prot);
	if (iova == DMA_MAPPING_ERROR) {
		smmu_err(dev, "map:offset:%lu,size:%lu,dir:%d,attrs:%lx\n",
			offset, size, dir, attrs);
		return DMA_MAPPING_ERROR;
	}

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC)) {
		smmu = arm_smmu_get_dev_smmu(dev);
		if (!smmu) {
			smmu_err(dev, "dev no smmu\n");
			xring_iommu_unmap(dev, iova, iosize);
			return DMA_MAPPING_ERROR;
		}

		dma_sync_single_for_device(smmu->dev, phys_to_dma(smmu->dev, phys + offset), size, dir);

	}

	smmu_debug(SMMU_DEBUG_DMA, dev, "phys:0x%llx, offset:%lx, size:%ld, iova:0x%lx, dir:%d, attrs:%lx\n",
		page_to_phys(page), offset, size, iova + offset, dir, attrs);

	return iova + offset;
}

static void xring_iommu_dma_unmap_page(struct device *dev, dma_addr_t iova,
					size_t size, enum dma_data_direction dir,
					unsigned long attrs)
{
	struct arm_smmu_device *smmu = NULL;
	phys_addr_t phys = SMMU_ERROR_PA;
	size_t iosize;

	if (!dev || !iova) {
		smmu_err(NULL, "input error, dev %pK, iova= 0x%llx\n", dev, iova);
		return;
	}

	if (!size) {
		smmu_err(dev, "size is 0, no need to unmap\n");
		return;
	}

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC)) {
		phys = xring_iommu_iova_to_phys(dev, iova);
		if (phys == SMMU_ERROR_PA) {
			smmu_err(dev, "iova-0x%llx not exist\n", iova);
			return;
		}

		smmu = arm_smmu_get_dev_smmu(dev);
		if (!smmu) {
			smmu_err(dev, "dev no smmu\n");
			return;
		}

		dma_sync_single_for_cpu(smmu->dev, phys_to_dma(smmu->dev, phys), size, dir);

	}

	iosize = PAGE_ALIGN(size + iova - ALIGN_DOWN(iova, PAGE_SIZE));
	if (xring_iommu_unmap(dev, ALIGN_DOWN(iova, PAGE_SIZE), iosize)) {
		smmu_err(dev, "failed to unmap iommu:iova:%llx, size:%zx\n",
			iova, size);
		return;
	}

	smmu_debug(SMMU_DEBUG_DMA, dev, "phys:0x%llx, size:%ld, iova:0x%llx, dir:%d, attrs:%lx\n",
		phys, size, iova, dir, attrs);
}

static int xring_iommu_dma_map_sg(struct device *dev,
				struct scatterlist *sgl, int nelems,
				enum dma_data_direction dir,
				unsigned long attrs)
{
	unsigned long iova;
	unsigned long out_size = 0;
	int prot;
#if IS_ENABLED(CONFIG_XRING_SLC)
	unsigned int partid = 0;

	partid = dma_get_attr_partid(attrs);
#endif

	if (!dev || !sgl || !nelems) {
		smmu_err(NULL, "dev %pK, sgl %pK, nelems 0\n", dev, sgl);
		return 0;
	}

	prot = xring_dma_info_to_prot(dir, dev_is_dma_coherent(dev), attrs);
#if IS_ENABLED(CONFIG_XRING_SLC)
	prot |= IOMMU_SET_PROT_PARTID(prot, partid);
#endif
	iova = xring_iommu_map_sg(dev, sgl, nelems, prot, &out_size, 0);
	if (iova == DMA_MAPPING_ERROR)
		return 0;

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC))
		xring_iommu_dma_sync_sg_for_device(dev, sgl, nelems, dir);

	smmu_debug(SMMU_DEBUG_DMA, dev, "sg:%llx, nelems:%d, dir:%d, attrs:%lx, size:%ld, iova:0x%lx\n",
		(unsigned long long)sgl, nelems, dir, attrs, out_size, iova);

	return nelems;
}

static void xring_iommu_dma_unmap_sg(struct device *dev, struct scatterlist *sgl,
				int nelems, enum dma_data_direction dir,
				unsigned long attrs)
{
	if (!dev || !sgl || !nelems) {
		smmu_err(NULL, "dev %pK, sgl %pK, or nelems is 0\n", dev, sgl);
		return;
	}

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC))
		xring_iommu_dma_sync_sg_for_cpu(dev, sgl, nelems, dir);

	if (xring_iommu_unmap_sg(dev, sgl, nelems))
		smmu_err(dev, "sg:%llx, nelems:%d, dir:%d, attrs:%lx\n",
			(unsigned long long)sgl, nelems, dir, attrs);

	smmu_debug(SMMU_DEBUG_DMA, dev, "sg:%llx, nelems:%d, dir:%d, attrs:%lx\n",
			(unsigned long long)sgl, nelems, dir, attrs);
}

int xring_iommu_map_dmabuf(struct device *dev, struct dma_buf *dmabuf,
			struct sg_table *sgt, enum dma_data_direction dir,
			unsigned long attrs)
{
	int prot, i;
	unsigned long iova = 0;
	unsigned long mapped = 0;
	struct iommu_domain *domain = NULL;
	struct scatterlist *sg;
#if IS_ENABLED(CONFIG_XRING_SLC)
	unsigned int partid = 0;

	partid = dma_get_attr_partid(attrs);
#endif

	if (!dev || !dmabuf || !sgt) {
		smmu_err(NULL, "input err, dev %pK, dmabuf %pK, sgt %pK\n",
			dev, dmabuf, sgt);
		return -EINVAL;
	}

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return 0;
	}

	prot = xring_dma_info_to_prot(dir, dev_is_dma_coherent(dev), attrs);
#if IS_ENABLED(CONFIG_XRING_SLC)
	prot |= IOMMU_SET_PROT_PARTID(prot, partid);
#endif
	iova = xring_iommu_map_dmabuf_internal(dev, dmabuf, sgt, prot);
	if (iova == DMA_MAPPING_ERROR) {
		smmu_err(dev, "map dmabuf fail!, dmabuf:%pK\n", dmabuf);
		return -EINVAL;
	}

	for_each_sg(sgt->sgl, sg, sgt->orig_nents, i) {
		sg_dma_address(sg) = iova + mapped;
		sg_dma_len(sg) = sg->length;
		mapped += sg->length;
	}

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC))
		xring_iommu_dma_sync_sg_for_device(dev, sgt->sgl, sgt->orig_nents, dir);

	return 0;
}
EXPORT_SYMBOL(xring_iommu_map_dmabuf);

void xring_iommu_unmap_dmabuf(struct device *dev, struct dma_buf *dmabuf,
			struct sg_table *sgt, enum dma_data_direction dir,
			unsigned long attrs)
{
	struct iommu_domain *domain = NULL;

	if (!dev || !dmabuf || !sgt) {
		smmu_err(NULL, "input err, dev %pK, dmabuf %pK, sgt %pK\n",
			dev, dmabuf, sgt);
		return;
	}

	domain = iommu_get_domain_for_dev(dev);
	if (!domain) {
		smmu_err(dev, "iommu domain is null\n");
		return;
	}

	if (xring_smmu_use_default_iommu(dev) &&
		!dev_is_dma_coherent(dev) && !(attrs & DMA_ATTR_SKIP_CPU_SYNC))
		xring_iommu_dma_sync_sg_for_cpu(dev, sgt->sgl, sgt->orig_nents, dir);

	xring_iommu_unmap_dmabuf_internal(dev, dmabuf, sgt);
}
EXPORT_SYMBOL(xring_iommu_unmap_dmabuf);

static const struct dma_map_ops xring_iommu_dma_ops = {
	.alloc = xring_iommu_dma_alloc,
	.free = xring_iommu_dma_free,
	.map_page = xring_iommu_dma_map_page,
	.unmap_page = xring_iommu_dma_unmap_page,
	.map_sg = xring_iommu_dma_map_sg,
	.unmap_sg = xring_iommu_dma_unmap_sg,
	.sync_single_for_cpu = xring_iommu_dma_sync_single_for_cpu,
	.sync_single_for_device = xring_iommu_dma_sync_single_for_device,
	.sync_sg_for_cpu = xring_iommu_dma_sync_sg_for_cpu,
	.sync_sg_for_device = xring_iommu_dma_sync_sg_for_device,
};

static void xring_smmu_reserve_msi_iova(struct device *dev)
{
	dma_addr_t msi_iova_base, msi_iova_end;
	u32 msi_size;
	int ret;
	struct iommu_domain *domain = iommu_get_domain_for_dev(dev);
	struct xring_iommu_dma_cookie *iova_cookie;
	unsigned int type_tmp;

	if (of_property_read_u32(dev->of_node, "iommu-msi-size", &msi_size) < 0)
		return;

	if (!domain) {
		smmu_err(dev, "has no iommu domain!\n");
		return;
	}

	if ((arm_smmu_domain_stage(dev) == ARM_SMMU_DOMAIN_S2 ||
			arm_smmu_domain_stage(dev) == ARM_SMMU_DOMAIN_BYPASS) &&
			xring_smmu_use_default_iommu(dev)) {
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
		smmu_debug(SMMU_DEBUG_ENG, dev, "set domain type to IOMMU_DOMAIN_IDENTITY\n");
		domain->type = IOMMU_DOMAIN_IDENTITY;
#else
		smmu_debug(SMMU_DEBUG_ENG, dev, "set default iova_cookie to NULL\n");
		domain->iova_cookie = NULL;
#endif
		return;
	}

	iova_cookie = to_smmu_domain(domain)->iova_cookie;
	if (!iova_cookie) {
		smmu_err(dev, "iova_cookie is null!\n");
		return;
	}

	/* MSI cookie has already been setup. */
	if (domain->iova_cookie)
		smmu_debug(SMMU_DEBUG_INIT, dev, "MSI cookie has already been setup\n");

	msi_iova_base = xring_iommu_iova_alloc(iova_cookie->iova_pool, ALIGN(msi_size, PAGE_SIZE),
					iova_cookie->iova_align);
	if (!msi_iova_base) {
		smmu_err(dev, "iova allocator failed to reserve MSI range of size: 0x%x\n",
			msi_size);
		return;
	}
	msi_iova_end = msi_iova_base + msi_size - 1;
	smmu_debug(SMMU_DEBUG_ENG, dev, "iova allocator reserved 0x%pad-0x%pad for MSI\n", &msi_iova_base, &msi_iova_end);

	type_tmp = domain->type;
	domain->type = IOMMU_DOMAIN_UNMANAGED;
	domain->iova_cookie = NULL;

	ret = iommu_get_msi_cookie(domain, msi_iova_base);
	if (ret < 0) {
		smmu_err(dev, "failed to obtain MSI iova cookie rc: %d\n", ret);
		xring_iommu_iova_free_imme(iova_cookie->iova_pool, msi_iova_base, ALIGN(msi_size, PAGE_SIZE));
	}

	domain->type = type_tmp;
}

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0))
static void xring_iommu_setup_dma_ops(void *data, struct device *dev)
#else
static void xring_iommu_setup_dma_ops(void *data, struct device *dev,
						u64 dma_base, u64 size)
#endif
{
	if (!dev) {
		pr_err("dev is NULL!");
		return;
	}

	if ((arm_smmu_domain_stage(dev) == ARM_SMMU_DOMAIN_S2 ||
		arm_smmu_domain_stage(dev) == ARM_SMMU_DOMAIN_BYPASS) &&
		xring_smmu_use_default_iommu(dev)) {
		smmu_debug(SMMU_DEBUG_INIT, dev, "keep dma direct apis\n");
	} else {
		dev->dma_ops = &xring_iommu_dma_ops;
		smmu_debug(SMMU_DEBUG_INIT, dev, "setup xr_smmu dma apis\n");
	}

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0))
#ifdef CONFIG_IOMMU_DMA
	dev->dma_iommu = false;
#endif
#endif

	xring_smmu_reserve_msi_iova(dev);
}

void xring_dma_map_ops_init(void)
{
	if (register_trace_android_rvh_iommu_setup_dma_ops(xring_iommu_setup_dma_ops, NULL))
		smmu_err(NULL, "dma_map_ops hook failed!\n");
}
