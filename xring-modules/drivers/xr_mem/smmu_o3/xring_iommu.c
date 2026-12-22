// SPDX-License-Identifier: GPL-2.0
/*
 * IO_PAGETABLE API for ARM architected SMMUv3 implementations.
 *
 * Copyright (C) 2015 ARM Limited
 *
 * Author: Will Deacon <will.deacon@arm.com>
 *
 * This driver is powered by bad coffee and bombay mix.
 */
#include <asm-generic/errno-base.h>
#include <linux/version.h>
#include <linux/sizes.h>
#include <linux/types.h>
#include <linux/gfp.h>
#include <soc/xring/xring_smmu_wrapper.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include <linux/io-pgtable-arm.h>
#else
#include "xring_io_pgtable_arm.h"
#endif
#include "xring_io_pgtable.h"
#include "xring_iommu_iova_cookie.h"
#include "xring_smmu.h"
#include "xring_iommu_map.h"

size_t xring_smmu_iommu_unmap(struct iommu_domain *domain,
		   unsigned long iova, size_t size)
{
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);
	size_t unmap_size;

	size = ALIGN(size, PAGE_SIZE);

	smmu_debug(SMMU_DEBUG_DMA, NULL, "iova %lx, size 0x%lx\n", iova, size);
	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
		smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return size;

	/* stage1 */
	unmap_size = iommu_unmap(domain, iova, size);
	if (unmap_size != size) {
		smmu_err(NULL, "stage1 iommu_unmap fail! size 0x%lx, unmap_size 0x%zx\n",
			size, unmap_size);
		return 0;
	}

	return unmap_size;
}
EXPORT_SYMBOL_GPL(xring_smmu_iommu_unmap);

size_t xring_smmu_iommu_map(struct iommu_domain *domain, unsigned long iova,
	      phys_addr_t paddr, size_t size, int prot, gfp_t gfp)
{
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);
	size_t map_size;
	int ret;

	/* Discourage passing strange GFP flags */
	if (WARN_ON_ONCE(gfp & (__GFP_COMP | __GFP_DMA | __GFP_DMA32 |
				__GFP_HIGHMEM)))
		return -EINVAL;

	map_size = (size_t)ALIGN(size, PAGE_SIZE);

	smmu_debug(SMMU_DEBUG_DMA, NULL, "iova:0x%lx, paddr:0x%llx, size 0x%lx, map_size 0x%zx\n",
		iova, paddr, size, map_size);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
		smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return 0;

	/* stage1 */
	ret = iommu_map(domain, iova, paddr, map_size, prot, gfp);
	if (ret) {
		smmu_err(NULL, "stage1 iommu_map fail, address 0x%llx, map_size 0x%zx\n",
			paddr, map_size);
		return ret;
	}

	return ret;
}
EXPORT_SYMBOL_GPL(xring_smmu_iommu_map);

ssize_t xring_smmu_iommu_map_sgtable(struct iommu_domain *domain, unsigned long iova,
		struct sg_table *sgt, int prot)
{
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);
	ssize_t s1_mapped = 0;
	size_t __maybe_unused size = xring_iommu_sg_size_get(sgt->sgl, sgt->orig_nents);

	smmu_debug(SMMU_DEBUG_DMA, NULL, "iova:0x%lx, sgt:0x%llx, size 0x%lx\n",
		iova, (unsigned long long)sgt, size);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
		smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return 0;

	/* stage1 */
	s1_mapped = iommu_map_sg(domain, iova, sgt->sgl, sgt->orig_nents, prot,
		smmu_domain->atomic_flag ? GFP_ATOMIC : GFP_KERNEL);
	if (s1_mapped < 0) {
		smmu_err(NULL, "stage1 iommu_map fail\n");
		return s1_mapped;
	}

	return 0;
}
EXPORT_SYMBOL_GPL(xring_smmu_iommu_map_sgtable);

size_t xring_smmu_iommu_unmap_sgtable(struct iommu_domain *domain, unsigned long iova,
		struct sg_table *sgt)
{
	struct arm_smmu_domain *smmu_domain = to_smmu_domain(domain);
	size_t size = xring_iommu_sg_size_get(sgt->sgl, sgt->orig_nents);
	size_t mapped = 0;

	smmu_debug(SMMU_DEBUG_DMA, NULL, "iova:0x%lx, sgt:0x%llx, size 0x%lx\n",
		iova, (unsigned long long)sgt, size);

	/* only stage2 */
	if (smmu_domain->stage == ARM_SMMU_DOMAIN_S2 ||
		smmu_domain->stage == ARM_SMMU_DOMAIN_BYPASS)
		return size;

	/* set stage1 unmap */
	mapped = iommu_unmap(domain, iova, size);
	if (mapped != size) {
		smmu_err(NULL, "stage1 iommu_unmap_sg fail\n");
		return mapped;
	}

	return mapped;
}
EXPORT_SYMBOL_GPL(xring_smmu_iommu_unmap_sgtable);
