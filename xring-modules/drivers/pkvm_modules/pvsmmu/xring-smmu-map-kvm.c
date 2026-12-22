// SPDX-License-Identifier: GPL-2.0-or-later
/*
 *
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#include <linux/kernel.h>
#include <linux/mm.h>

#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"

#define PGLIST_PFN_MASK 0xFFFFFFFU
#define PGLIST_ORDER_BIT 28
#define PGLIST_ORDER_BIT_NUMS 0xFU

static int pkvm_smmu_sgtable_rebuild(struct sg_table *sgt, unsigned long *pglist_pfn,
				  unsigned int *pglist_cnt)
{
	struct scatterlist *sg;
	struct page *pglist_page = NULL;
	int pglist_order;
	u32 *pglist_virt = NULL;
	u32 pfn = 0;
	u32 order = 0;
	int i = 0;

	if (!sgt || !sgt->sgl || !sgt->nents) {
		pr_err("%s invalid sgtable\n", __func__);
		return -EINVAL;
	}

	/* Calculate how many pages we need */
	pglist_order = get_order((sgt->nents) * sizeof(u32));

	pglist_page = alloc_pages(GFP_KERNEL | __GFP_ZERO, pglist_order);
	if (!pglist_page) {
		pr_err("%s alloc_pages failed, order=%u\n", __func__, pglist_order);
		return -ENOMEM;
	}

	pglist_virt = page_address(pglist_page);
	for_each_sg(sgt->sgl, sg, sgt->nents, i) {
		pfn = (u32)PHYS_PFN(sg_phys(sg)) & PGLIST_PFN_MASK; // 28bits
		order = 0;

		if (sg->length)
			order = (u32)get_order(sg->length);

		pglist_virt[i] = pfn | ((order & PGLIST_ORDER_BIT_NUMS) << PGLIST_ORDER_BIT);
	}

	*pglist_pfn = page_to_pfn(pglist_page);
	*pglist_cnt = 1 << pglist_order;
	return 0;
}

int pkvm_smmu_s2_map_pages(enum smmu_hvc_type type, phys_addr_t paddr, size_t pgsize,
				size_t pgcount, int prot, u64 ffa_handle)
{
	if (type < SMMU_HVC_S2_MAP_PAGE_DRM || type > SMMU_HVC_S2_MAP_PAGE_TEE)
		return -EINVAL;

	return smmu_el2_mod_call(get_smmu_hvc(), type,
				paddr, pgsize, pgcount, prot, ffa_handle);
}
EXPORT_SYMBOL(pkvm_smmu_s2_map_pages);

size_t pkvm_smmu_s2_unmap_pages(enum smmu_hvc_type type, phys_addr_t paddr,
				size_t pgsize, size_t pgcount, u64 ffa_handle)
{
	if (type < SMMU_HVC_S2_UNMAP_PAGE_DRM || type > SMMU_HVC_S2_UNMAP_PAGE_TEE)
		return -EINVAL;

	return smmu_el2_mod_call(get_smmu_hvc(), type,
				paddr, pgsize, pgcount, ffa_handle);
}
EXPORT_SYMBOL(pkvm_smmu_s2_unmap_pages);

int pkvm_smmu_s2_map_sg(enum smmu_hvc_type type, struct sg_table *sgt,
				int prot, u64 ffa_handle)
{
	unsigned long pglist_pfn;
	unsigned int pglist_cnt;
	int ret;

	if (type < SMMU_HVC_S2_MAP_SG_DRM || type > SMMU_HVC_S2_MAP_SG_TEE)
		return -EINVAL;

	ret = pkvm_smmu_sgtable_rebuild(sgt, &pglist_pfn, &pglist_cnt);
	if (ret)
		return ret;

	ret = smmu_el2_mod_call(get_smmu_hvc(), type, pglist_pfn, pglist_cnt,
				PAGE_SIZE, sgt->nents, prot, ffa_handle);

	__free_pages(pfn_to_page(pglist_pfn), get_order(pglist_cnt * PAGE_SIZE));
	return ret;
}
EXPORT_SYMBOL(pkvm_smmu_s2_map_sg);

size_t pkvm_smmu_s2_unmap_sg(enum smmu_hvc_type type, struct sg_table *sgt,
				u64 ffa_handle)
{
	unsigned long pglist_pfn;
	unsigned int pglist_cnt;
	size_t size;
	int ret;

	if (type < SMMU_HVC_S2_UNMAP_SG_DRM || type > SMMU_HVC_S2_UNMAP_SG_TEE)
		return -EINVAL;

	ret = pkvm_smmu_sgtable_rebuild(sgt, &pglist_pfn, &pglist_cnt);
	if (ret)
		return 0;

	size = smmu_el2_mod_call(get_smmu_hvc(), type, pglist_pfn, pglist_cnt,
				PAGE_SIZE, sgt->nents, ffa_handle);

	__free_pages(pfn_to_page(pglist_pfn), get_order(pglist_cnt * PAGE_SIZE));
	return size;
}
EXPORT_SYMBOL(pkvm_smmu_s2_unmap_sg);

int kvm_nvhe_sym(xring_smmu_s2_map_pages_host)(phys_addr_t paddr,
					  size_t pgsize, size_t pgcount, int prot);
EXPORT_SYMBOL(kvm_nvhe_sym(xring_smmu_s2_map_pages_host));

size_t kvm_nvhe_sym(xring_smmu_s2_unmap_pages_host)(phys_addr_t paddr,
					  size_t pgsize, size_t pgcount);
EXPORT_SYMBOL(kvm_nvhe_sym(xring_smmu_s2_unmap_pages_host));

int kvm_nvhe_sym(xring_smmu_s2_map_sg_host)(unsigned long pglist_pfn,
					  int pglist_pgcnt, size_t pgsize, size_t nents, int prot);
EXPORT_SYMBOL(kvm_nvhe_sym(xring_smmu_s2_map_sg_host));

size_t kvm_nvhe_sym(xring_smmu_s2_unmap_sg_host)(unsigned long pglist_pfn,
					  int pglist_pgcnt, size_t pgsize, size_t nents);
EXPORT_SYMBOL(kvm_nvhe_sym(xring_smmu_s2_unmap_sg_host));

