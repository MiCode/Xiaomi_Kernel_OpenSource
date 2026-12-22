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
#include <linux/sizes.h>
#include <linux/types.h>
#include <linux/gfp.h>
#include <linux/version.h>
#include <linux/dma-mapping.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include <linux/io-pgtable-arm.h>
#else
#include "xring_io_pgtable.h"
#endif
#include "xring_io_pgtable_arm.h"
#include "xring_iommu_iova_cookie.h"
#include "xring_smmu.h"
#include "xring_iommu_dma.h"
#include "xring_smmu_trace.h"

#include "soc/xring/xring_slc_helper.h"
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"
#endif

static phys_addr_t xring_io_pgtable_iova_to_phys(struct xring_io_pgtable *data,
	unsigned long iova);

static xring_iopte xring_prot_to_pte(struct xring_io_pgtable *data, int prot)
{
	xring_iopte pte = 0;

	if (!(prot & IOMMU_S2)) {
		/* stage1 */
		pte = ARM_LPAE_PTE_nG;
		if (!(prot & IOMMU_WRITE) && (prot & IOMMU_READ))
			pte |= ARM_LPAE_PTE_AP_RDONLY;
		if (!(prot & IOMMU_PRIV))
			pte |= ARM_LPAE_PTE_AP_UNPRIV;

		if (prot & IOMMU_MMIO)
			pte |= (ARM_LPAE_MAIR_ATTR_IDX_DEV
				<< ARM_LPAE_PTE_ATTRINDX_SHIFT);
		else if (prot & IOMMU_CACHE)
			pte |= (ARM_LPAE_MAIR_ATTR_IDX_CACHE
				<< ARM_LPAE_PTE_ATTRINDX_SHIFT);
	} else {
		/* stage2 */
		pte = ARM_LPAE_PTE_HAP_FAULT;
		if (prot & IOMMU_READ)
			pte |= ARM_LPAE_PTE_HAP_READ;
		if (prot & IOMMU_WRITE)
			pte |= ARM_LPAE_PTE_HAP_WRITE;

		if (prot & IOMMU_MMIO)
			pte |= ARM_LPAE_PTE_MEMATTR_DEV;
		else if (prot & IOMMU_CACHE)
			pte |= ARM_LPAE_PTE_MEMATTR_OIWB;
		else
			pte |= ARM_LPAE_PTE_MEMATTR_NC;
	}

	if (prot & IOMMU_CACHE)
		pte |= ARM_LPAE_PTE_SH_IS;
	else
		pte |= ARM_LPAE_PTE_SH_OS;

	if (prot & IOMMU_NOEXEC)
		pte |= ARM_LPAE_PTE_XN;

	pte |= (ARM_LPAE_PTE_AF | ARM_LPAE_PTE_TYPE_PAGE);

#if IS_ENABLED(CONFIG_XRING_SLC)
	if (prot & IOMMU_PARTID)
		pte |= ARM_LPAE_PTE_SET_PBHA(IOMMU_GET_PROT_PARTID(prot));
#endif

	return pte;
}

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
static int check_pmd_entry(xring_iopte *pmd_entry, struct page *pte_page, unsigned long iova, size_t size)
{
	xring_iopte *pte_entry = NULL;

	if ((*pmd_entry & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_BLOCK) {
		smmu_err(NULL, "iova:0x%lx size:0x%lx must munmap first\n", iova, size);
		return -EINVAL;
	}
	if ((*pmd_entry & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_PAGE) {
		if (!pte_page) {
			smmu_err(NULL, "iova:0x%lx size:0x%lx pmd-type:page but no pte_page\n", iova, size);
			return -EINVAL;
		}
		pte_entry = page_address(pte_page);
		for (int j = 0; j < (1 << (PMD_SHIFT - PAGE_SHIFT)); j++) {
			if (*(pte_entry + j) != 0) {
				smmu_err(NULL, "iova:0x%lx size:0x%lx j:%d", iova, size, j);
				return -EINVAL;
			}
		}
	}

	return 0;
}
#endif

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
static int xring_io_pgtable_map_atomic(struct xring_io_pgtable *data, unsigned long iova,
		phys_addr_t paddr, size_t size, int prot)
{
	unsigned long nptes = size >> PAGE_SHIFT;
	struct page *page = NULL;
	xring_iopte *pmd_ptep;
	xring_iopte *ptep = NULL;
	xring_iopte pte;
	unsigned long end = iova + size;
	unsigned long pmd_num = GET_PMD_NUM(iova, end);
	unsigned long pte_page_currut;
	unsigned long pte_index = iopte_pte_index(iova);
	unsigned long flags;
	int ret = 0;

	if (!data || !data->iommu_dev)
		return -EINVAL;

	pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);
	pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;

	trace_smmu_mapunmap("atomic-0", dev_name(data->iommu_dev), iova, size, prot);
#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	unsigned long next = pmd_cont_addr_end(iova, end);
	/* 2m Fill in the page table */
	if (((iova | next | paddr) & ~PMD_MASK) == 0) {
		for (unsigned long i = 0; i < pmd_num; i++) {
			spin_lock_irqsave(&data->lock, flags);
			ret = check_pmd_entry(pmd_ptep + i, data->pages[pte_page_currut + i], iova, size);
			spin_unlock_irqrestore(&data->lock, flags);
			if (ret)
				return ret;
		}

		pte = xring_prot_to_pte(data, prot);
		paddr &= SMMU_PA_MASK;
		pte &= ~ARM_LPAE_PTE_TYPE_MASK;
		pte |= ARM_LPAE_PTE_TYPE_BLOCK;
		if (((iova | next | paddr) & ~CONT_PMD_MASK) == 0)
			pte |= ARM_LPAE_PTE_CONTIGUOUS;

		for (unsigned long i = 0; i < pmd_num; i++, paddr += PMD_SIZE)
			*(pmd_ptep + i) = pte | paddr;

		dsb(sy);
		return 0;
	}
#endif
	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
		"pmd_ptep:%llx, data->pmds:%llx, iova:0x%lx, pte_page_currut:%lx\n",
		(u64)pmd_ptep, (u64)(data->pmds), iova, pte_page_currut);
	/* 4k fill in the page table */
	for (int i = 0; i < pmd_num; i++) {
		if ((*(pmd_ptep + i) != 0) && (data->pages[pte_page_currut + i] != 0))
			continue;
		page = alloc_page(GFP_ATOMIC | __GFP_ZERO); //alloc pte pages
		if (!page) {
			smmu_err(data->iommu_dev, "i:%d alloc pte memory failed!\n", i);
			return -ENOMEM;
		}
		/* clean cache */
		dma_sync_single_for_device(data->iommu_dev, page_to_phys(page), PAGE_SIZE, DMA_TO_DEVICE);

		spin_lock_irqsave(&data->lock, flags);
		ptep = pmd_ptep + i;
		if (*ptep != 0) {
			spin_unlock_irqrestore(&data->lock, flags);
			__free_page(page);
			continue;
		}
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
		if (data->s2map_type == S2_MAP_DRM) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_DRM, page_to_phys(page),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				spin_unlock_irqrestore(&data->lock, flags);
				__free_page(page);
				smmu_err(data->iommu_dev, "Psmmu stage2 map drm pte failed, ret:%d\n", ret);
				return -ENOMEM;
			}
		}

		if (data->s2map_type == S2_MAP_TEE) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_TEE, page_to_phys(page),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				spin_unlock_irqrestore(&data->lock, flags);
				__free_page(page);
				smmu_err(data->iommu_dev, "Psmmu stage2 map tee pte failed, ret:%d\n", ret);
				return -ENOMEM;
			}
		}
#endif
		pte = page_to_phys(page) | ARM_LPAE_PTE_TYPE_PAGE;
		*ptep = pte;
		data->pages[pte_page_currut + i] = page;
		spin_unlock_irqrestore(&data->lock, flags);

		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
			"pmd_ptep:%p, pmd_ptep + %d:%p, *pmd_ptep:0x%llx, *(pmd_ptep + %d):0x%llx\n",
			pmd_ptep, i, pmd_ptep + i, *pmd_ptep, i, *(pmd_ptep + i));
	}

	pte = xring_prot_to_pte(data, prot);
	paddr &= SMMU_PA_MASK;

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	next = pte_cont_addr_end(iova, end);
	if (((iova | next | paddr) & ~CONT_PTE_MASK) == 0)
		pte |= ARM_LPAE_PTE_CONTIGUOUS;
#endif
	unsigned long current_nptes = pte_index;

	nptes += pte_index;
	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
		"pte_page_currut:%ld, pmd_num:%ld, current_nptes:%ld, nptes:%ld\n",
		pte_page_currut, pmd_num, current_nptes, nptes);
	for (unsigned long i = 0; i < pmd_num; i++) {
		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
			"%ld------current_nptes:%ld, nptes:%ld\n", i, current_nptes, nptes);
		ptep = page_to_virt(data->pages[pte_page_currut + i]);
		for (; (current_nptes < nptes); current_nptes++, paddr += PAGE_SIZE) {
			*(ptep + current_nptes) = pte | paddr;

			smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
				"%lu %lu %lu -- iova:0x%lx, paddr:0x%llx, *(ptep + %lu):0x%llx\n",
				i, current_nptes, nptes, (iova + ((current_nptes - pte_index) << PAGE_SHIFT)),
				paddr, current_nptes, *(ptep + current_nptes));

			if (current_nptes == (NUM_PAGE_ENTRY - 1)) {
				smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
					"pte_page_currut:%ld, pmd_num:%ld, current_nptes:%ld, nptes:%ld\n",
					pte_page_currut, pmd_num, current_nptes, nptes);
				nptes -= NUM_PAGE_ENTRY;
				paddr += PAGE_SIZE;
				current_nptes = 0;
				break;
			}
		}
		/* clean cache */
		dma_sync_single_for_device(data->iommu_dev, page_to_phys(data->pages[pte_page_currut + i]), PAGE_SIZE, DMA_TO_DEVICE);
	}
	dsb(sy);
	trace_smmu_mapunmap("atomic-1", dev_name(data->iommu_dev), iova, size, prot);

	return ret;
}
#endif

static int xring_io_pgtable_map(struct xring_io_pgtable *data, unsigned long iova,
		phys_addr_t paddr, size_t size, int prot)
{
	unsigned long nptes = size >> PAGE_SHIFT;
	struct page *page = NULL;
	xring_iopte *pmd_ptep;
	xring_iopte *ptep = NULL, *tmp_ptep = NULL;
	xring_iopte pte;
	unsigned long end = iova + size;
	unsigned long pmd_num = GET_PMD_NUM(iova, end);
	unsigned long pte_page_currut;
	unsigned long pte_index = iopte_pte_index(iova);
	unsigned long flags;
	int ret = 0;

	if (!data || !data->iommu_dev)
		return -EINVAL;

	pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);
	pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;

	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
		"iova:0x%lx, paddr:0x%llx, size:0x%lx "
		"nptes:%ld, pmd_num:%ld, pte_page_currut:%ld, pte_index:%ld\n",
		iova, paddr, size, nptes, pmd_num, pte_page_currut, pte_index);

	trace_smmu_mapunmap("map-0", dev_name(data->iommu_dev), iova, size, prot);
#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	unsigned long next = pmd_cont_addr_end(iova, end);
	/* 2m Fill in the page table */
	if (((iova | next | paddr) & ~PMD_MASK) == 0) {
		for (unsigned long i = 0; i < pmd_num; i++) {
			spin_lock_irqsave(&data->lock, flags);
			ret = check_pmd_entry(pmd_ptep + i, data->pages[pte_page_currut + i], iova, size);
			spin_unlock_irqrestore(&data->lock, flags);
			if (ret)
				return ret;
		}

		pte = xring_prot_to_pte(data, prot);
		paddr &= SMMU_PA_MASK;
		pte &= ~ARM_LPAE_PTE_TYPE_MASK;
		pte |= ARM_LPAE_PTE_TYPE_BLOCK;
		if (((iova | next | paddr) & ~CONT_PMD_MASK) == 0)
			pte |= ARM_LPAE_PTE_CONTIGUOUS;

		for (unsigned long i = 0; i < pmd_num; i++, paddr += PMD_SIZE)
			*(pmd_ptep + i) = pte | paddr;

		dsb(sy);
		return 0;
	}
#endif

	/* 4k fill in the page table */
	for (int i = 0; i < pmd_num; i++) {
		if ((*(pmd_ptep + i) != 0) && (data->pages[pte_page_currut + i] != 0))
			continue;
		page = alloc_page(GFP_KERNEL | __GFP_ZERO); //alloc pte pages
		if (!page) {
			smmu_err(data->iommu_dev, "i:%d alloc pte memory failed!\n", i);
			return -ENOMEM;
		}
		/* clean cache */
		dma_sync_single_for_device(data->iommu_dev, page_to_phys(page), PAGE_SIZE, DMA_TO_DEVICE);

		spin_lock_irqsave(&data->lock, flags);
		ptep = pmd_ptep + i;
		if (*ptep != 0) {
			spin_unlock_irqrestore(&data->lock, flags);
			__free_page(page);
			continue;
		}
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
		if (data->s2map_type == S2_MAP_DRM) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_DRM, page_to_phys(page),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				spin_unlock_irqrestore(&data->lock, flags);
				smmu_err(data->iommu_dev, "Psmmu stage2 map drm pte failed, ret:%d\n", ret);
				__free_page(page);
				return -ENOMEM;
			}
		}

		if (data->s2map_type == S2_MAP_TEE) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_TEE, page_to_phys(page),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				spin_unlock_irqrestore(&data->lock, flags);
				smmu_err(data->iommu_dev, "Psmmu stage2 map tee pte failed, ret:%d\n", ret);
				__free_page(page);
				return -ENOMEM;
			}
		}
#endif
		pte = page_to_phys(page) | ARM_LPAE_PTE_TYPE_PAGE;
		*ptep = pte;
		data->pages[pte_page_currut + i] = page;
		spin_unlock_irqrestore(&data->lock, flags);

		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
			"pmd_ptep:%p, pmd_ptep + %d:%p, *pmd_ptep:0x%llx, *(pmd_ptep + %d):0x%llx\n",
			pmd_ptep, i, pmd_ptep + i, *pmd_ptep, i, *(pmd_ptep + i));
	}

	ptep = vmap(&data->pages[pte_page_currut], pmd_num, VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!ptep) {
		smmu_err(data->iommu_dev, "vmap failed! pte_page_currut=%lu, md_num=%lu, iova=0x%lx, size=0x%lx\n",
			pte_page_currut, pmd_num, iova, size);
		return -ENOMEM;
	}

	tmp_ptep = ptep;
	ptep += pte_index;
	pte = xring_prot_to_pte(data, prot);
	paddr &= SMMU_PA_MASK;

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	next = pte_cont_addr_end(iova, end);
	if (((iova | next | paddr) & ~CONT_PTE_MASK) == 0)
		pte |= ARM_LPAE_PTE_CONTIGUOUS;
#endif

	for (unsigned long i = 0; i < nptes; i++, paddr += PAGE_SIZE) {
		*(ptep + i) = pte | paddr;
		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev, "iova:0x%lx, paddr:0x%llx\n",
			iova + (i << PAGE_SHIFT), paddr);
	}
	dsb(sy);

	vunmap(tmp_ptep);
	trace_smmu_mapunmap("map-1", dev_name(data->iommu_dev), iova, size, prot);

	return ret;
}

static int xring_io_pgtable_map_pages_s1(struct io_pgtable_ops *ops, unsigned long iova,
		phys_addr_t paddr, size_t pgsize, size_t pgcount,
		int prot, gfp_t gfp, size_t *mapped)
{
	struct xring_io_pgtable *data = iof_pgtable_ops_to_data(ops);
	int ret;

	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev, "iova %lx, paddr:%llx, size 0x%zx\n",
		iova, paddr, pgsize * pgcount);

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
	if (prot & IOMMU_ATOMIC) {
		if (!data->atomic_flag)
			data->atomic_flag = true;

		ret = xring_io_pgtable_map_atomic(data, iova, paddr, pgsize * pgcount, prot);
	} else
#endif
		ret = xring_io_pgtable_map(data, iova, paddr, pgsize * pgcount, prot);

	if (!ret)
		*mapped = pgsize * pgcount;

	return ret;
}

int xring_io_pgtable_map_pages_s2(struct io_pgtable_ops *ops, unsigned long iova,
		phys_addr_t paddr, size_t pgsize, size_t pgcount,
		int prot, gfp_t gfp, size_t *mapped)
{
	struct xring_io_pgtable *s2_data =
			(struct xring_io_pgtable *)iof_pgtable_ops_to_data(ops)->s2_data;
	int ret;

	smmu_debug(SMMU_DEBUG_IOPGT, s2_data->iommu_dev, "iova %lx, paddr:%llx, size 0x%zx\n",
		iova, paddr, pgsize * pgcount);

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
	if (prot & IOMMU_ATOMIC) {
		if (!s2_data->atomic_flag)
			s2_data->atomic_flag = true;

		ret = xring_io_pgtable_map_atomic(s2_data, iova, paddr, pgsize * pgcount, (prot | IOMMU_S2));
	} else
#endif
		ret = xring_io_pgtable_map(s2_data, iova, paddr, pgsize * pgcount, (prot | IOMMU_S2));

	if (!ret)
		*mapped = pgsize * pgcount;

	return ret;
}

static u64 dt_mem_next_cell(int s, const __be32 **cellp)
{
	const __be32 *p = *cellp;

	*cellp = p + s;
	return of_read_number(p, s);
}

static int xring_prepopulate_pgtables(struct xring_io_pgtable *data,
		struct io_pgtable_cfg *cfg, unsigned long long iova_default_size)
{
	struct page *page, **pages;
	unsigned long long iova_size = ALIGN(iova_default_size, PUD_SIZE);
	unsigned long pmd_num = iova_size >> PUD_SHIFT;
	unsigned long nr_pages = 0, i = 0;
	unsigned long long pte_num = pmd_num * NUM_PAGE_ENTRY;
	int pmd_pg_index, ret;
	dma_addr_t iova_start = IOVA_DEFAULT_ADDR;

	smmu_debug(SMMU_DEBUG_INIT, cfg->iommu_dev,
			"iova_default_size:0x%llx, iova_size:0x%llx, "
			"pmd_num:0x%lx, pte_num:0x%llx\n",
			iova_default_size, iova_size, pmd_num, pte_num);

	pages = kmalloc(sizeof(*pages) * (NUM_PGD_PAGES + pmd_num + pte_num), GFP_KERNEL | __GFP_ZERO);
	if (!pages)
		pages = vmalloc(sizeof(*pages) * (NUM_PGD_PAGES + pmd_num + pte_num));

	if (!pages) {
		smmu_err(cfg->iommu_dev, "alloc page mem failed\n");
		return -ENOMEM;
	}

	/* alloc pgd table memory */
	page = alloc_page(GFP_KERNEL | __GFP_ZERO);
	if (!page) {
		smmu_err(cfg->iommu_dev, "alloc pgd memory failed\n");
		goto out_free_pages_arr;
	}
	/* clean cache */
	dma_sync_single_for_device(cfg->iommu_dev, page_to_phys(page), PAGE_SIZE, DMA_TO_DEVICE);

	pages[nr_pages++] = page;
	pmd_pg_index = nr_pages;

	/* map uncached */
	data->pgd = vmap(&page, 1, VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!data->pgd) {
		smmu_err(cfg->iommu_dev, "map-uncached pgd memory failed\n");
		goto out_free_pages;
	}

	/* alloc pmd memory and remap uncached */
	for (i = iopte_pgd_index(iova_start); i < pmd_num; i++) {
		xring_iopte pte, *ptep;

		page = alloc_page(GFP_KERNEL | __GFP_ZERO);
		if (!page) {
			smmu_err(cfg->iommu_dev, "alloc pmd memory failed\n");
			goto out_unmap_pgd_pages;
		}
		/* clean cache */
		dma_sync_single_for_device(cfg->iommu_dev, page_to_phys(page), PAGE_SIZE, DMA_TO_DEVICE);

		pte = page_to_phys(page) | ARM_LPAE_PTE_TYPE_PAGE;
		ptep = (xring_iopte *)data->pgd + i;
		*ptep = pte;

		pages[nr_pages++] = page;
	}

	data->pmds = vmap(&pages[pmd_pg_index], nr_pages - pmd_pg_index,
			VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!data->pmds) {
		smmu_err(cfg->iommu_dev, "data->pmds vmap failed!\n");
		goto out_unmap_pgd_pages;
	}

#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
	for (int j = 0; j < nr_pages; j++) {
		int ret;

		if (data->s2map_type == S2_MAP_DRM) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_DRM, page_to_phys(pages[j]),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				smmu_err(data->iommu_dev, "Psmmu stage2 map drm pgd/pmd failed, ret:%d\n", ret);
				goto out_unmap_pmd_pages;
			}
		}

		if (data->s2map_type == S2_MAP_TEE) {
			ret = pkvm_smmu_s2_map_pages(SMMU_HVC_S2_MAP_PAGE_TEE, page_to_phys(pages[j]),
					PAGE_SIZE, 1, IOMMU_READ | IOMMU_WRITE, 0);
			if (ret) {
				smmu_err(data->iommu_dev, "Psmmu stage2 map tee pgd/pmd failed, ret:%d\n", ret);
				goto out_unmap_pmd_pages;
			}
		}
	}
#endif

	data->pte_pg_index = nr_pages;
	data->pages = pages;
	data->nr_pages = NUM_PGD_PAGES + pmd_num + pte_num;
	data->base = IOVA_DEFAULT_ADDR;
	data->end = iova_default_size + IOVA_DEFAULT_ADDR;
	data->iommu_dev = cfg->iommu_dev;
	spin_lock_init(&data->lock);

	smmu_debug(SMMU_DEBUG_INIT, data->iommu_dev,
			"data:%p, data->pmds:%p, data->pmds:0x%llx, "
			"data->pte_pg_index:0x%x, data->nr_pages:0x%lx\n",
			data, data->pmds, (unsigned long long)data->pmds,
			data->pte_pg_index, data->nr_pages);

	if (data->iop.fmt == XRING_ARM_64_LPAE_S2) {
		struct device_node *np = NULL;

		np = of_find_node_by_path("/memory@0");
		if (IS_ERR(np)) {
			smmu_err(data->iommu_dev, "failed to find memory node!");
			return -ENOMEM;
		}

		const char *type = of_get_property(np, "device_type", NULL);
		const __be32 *reg, *endp;
		int l;

		if (type == NULL || strcmp(type, "memory") != 0) {
			of_node_put(np);
			return -ENOMEM;
		}

		reg = of_get_property(np, "reg", &l);
		if (reg == NULL) {
			of_node_put(np);
			return -ENOMEM;
		}

		endp = reg + (l / sizeof(__be32));

		while ((endp - reg) >= (2 + 2)) {
			u64 base, size;

			base = dt_mem_next_cell(2, &reg);
			size = dt_mem_next_cell(2, &reg);

			if (size == 0)
				continue;

			smmu_debug(SMMU_DEBUG_INIT, data->iommu_dev, "[%llx-%llx]\n", base, base + size);
			ret = xring_io_pgtable_map(data, base, base, size, IOMMU_READ | IOMMU_WRITE | IOMMU_S2);
			if (ret) {
				smmu_err(data->iommu_dev,
					"prepopulate s2 map failed: iova=0x%llx size=0x%llx ret=%d\n",
					base, size, ret);
				of_node_put(np);
				return ret;
			}
		}
		of_node_put(np);
	}

	return 0;

#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
out_unmap_pmd_pages:
	vunmap(data->pmds);
#endif
out_unmap_pgd_pages:
	vunmap(data->pgd);
out_free_pages:
	for (i = 0; i < nr_pages; i++)
		__free_page(pages[i]);
out_free_pages_arr:
	kvfree(pages);
	return -ENOMEM;
}

static int xring_lpae_init_pgtable_s1(struct io_pgtable_cfg *cfg,
		struct xring_io_pgtable *data)
{
	u64 reg;
	typeof(&cfg->arm_lpae_s1_cfg.tcr) tcr = &cfg->arm_lpae_s1_cfg.tcr;

	/* restrict according to the fast map requirements */
	cfg->pgsize_bitmap = PAGE_SIZE;

	if (cfg->quirks & ~(IO_PGTABLE_QUIRK_ARM_NS |
			    IO_PGTABLE_QUIRK_ARM_TTBR1 |
			    IO_PGTABLE_QUIRK_ARM_OUTER_WBWA))
		return -EINVAL;

	/* TCR */
	if (cfg->coherent_walk) {
		tcr->sh = ARM_LPAE_TCR_SH_IS;
		tcr->irgn = ARM_LPAE_TCR_RGN_WBWA;
		tcr->orgn = ARM_LPAE_TCR_RGN_WBWA;
		if (cfg->quirks & IO_PGTABLE_QUIRK_ARM_OUTER_WBWA)
			return -EINVAL;
	} else {
		tcr->sh = ARM_LPAE_TCR_SH_OS;
		tcr->irgn = ARM_LPAE_TCR_RGN_NC;
		if (!(cfg->quirks & IO_PGTABLE_QUIRK_ARM_OUTER_WBWA))
			tcr->orgn = ARM_LPAE_TCR_RGN_NC;
		else
			tcr->orgn = ARM_LPAE_TCR_RGN_WBWA;
	}

	switch (PAGE_SIZE) {
	case SZ_4K:
		tcr->tg = ARM_LPAE_TCR_TG0_4K;
		break;
	case SZ_16K:
		tcr->tg = ARM_LPAE_TCR_TG0_16K;
		break;
	case SZ_64K:
		tcr->tg = ARM_LPAE_TCR_TG0_64K;
		break;
	}

	switch (cfg->oas) {
	case 32:
		tcr->ips = ARM_LPAE_TCR_PS_32_BIT;
		break;
	case 36:
		tcr->ips = ARM_LPAE_TCR_PS_36_BIT;
		break;
	case 40:
		tcr->ips = ARM_LPAE_TCR_PS_40_BIT;
		break;
	case 42:
		tcr->ips = ARM_LPAE_TCR_PS_42_BIT;
		break;
	case 44:
		tcr->ips = ARM_LPAE_TCR_PS_44_BIT;
		break;
	case 48:
		tcr->ips = ARM_LPAE_TCR_PS_48_BIT;
		break;
	case 52:
		tcr->ips = ARM_LPAE_TCR_PS_52_BIT;
		break;
	default:
		return -EINVAL;
	}

	tcr->tsz = 64ULL - cfg->ias;

	/* MAIRs */
	reg = (ARM_LPAE_MAIR_ATTR_NC
	       << ARM_LPAE_MAIR_ATTR_SHIFT(ARM_LPAE_MAIR_ATTR_IDX_NC)) |
	      (ARM_LPAE_MAIR_ATTR_WBRWA
	       << ARM_LPAE_MAIR_ATTR_SHIFT(ARM_LPAE_MAIR_ATTR_IDX_CACHE)) |
	      (ARM_LPAE_MAIR_ATTR_DEVICE
	       << ARM_LPAE_MAIR_ATTR_SHIFT(ARM_LPAE_MAIR_ATTR_IDX_DEV)) |
	      (ARM_LPAE_MAIR_ATTR_INC_OWBRWA
	       << ARM_LPAE_MAIR_ATTR_SHIFT(ARM_LPAE_MAIR_ATTR_IDX_INC_OCACHE));

	cfg->arm_lpae_s1_cfg.mair = reg;
	return 0;
}

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
static size_t xring_io_pgtable_unmap_pages_atomic(struct xring_io_pgtable *data, unsigned long iova,
	size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather)
{
	struct io_pgtable *iop;
	size_t size = pgsize * pgcount;
	unsigned long nptes = size >> PAGE_SHIFT;
	xring_iopte *ptep = NULL;
	unsigned long end = iova + size;
	unsigned long pmd_num = GET_PMD_NUM(iova, end);
	unsigned long pte_page_currut;
	unsigned long pte_index = iopte_pte_index(iova);

	if (!data || !data->iommu_dev)
		return 0;

	iop = &data->iop;
	pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;

	trace_smmu_mapunmap("atomic-unamp-0", dev_name(data->iommu_dev), iova, size, 0);
#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	xring_iopte *pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);
	unsigned long next = pmd_cont_addr_end(iova, end);
	phys_addr_t paddr = (*pmd_ptep) & SMMU_PA_MASK;
	/* 2m clear the page table */
	if (((iova | next | paddr) & ~PMD_MASK) == 0) {
		memset(pmd_ptep, 0, sizeof(*pmd_ptep) * pmd_num);
		/* flush tlb */
		io_pgtable_tlb_flush_all(iop);
		return size;
	}

	if (((*pmd_ptep) & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_BLOCK) {
		memset(pmd_ptep, 0, sizeof(*pmd_ptep) * 1);
		/* flush tlb */
		io_pgtable_tlb_flush_all(iop);
		return PMD_SIZE;
	}
#endif

	/* 4k clear the page table */
	for (unsigned long i = 0; i < pmd_num; i++) {
		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
			"i:%lu, pte_range_current:%lu, pages:%p\n",
			i, pte_page_currut, data->pages[pte_page_currut + i]);

		if (WARN_ON(!data->pages[pte_page_currut + i])) {
			smmu_err(data->iommu_dev, "page is null\n"
				"data->pte_pg_index:%d, i:0x%lx, pmd_num:%lu, iova:0x%lx, pte_index:%lu\n"
				"pte_page_currut:%lu, size:0x%zx, nptes:0x%lx\n",
				data->pte_pg_index, i, pmd_num, iova, pte_index,
				pte_page_currut, size, nptes);
			return 0;
		}
	}

	unsigned long current_nptes = pte_index;

	nptes += pte_index;
	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
		"pte_page_currut:%ld, pmd_num:%ld, current_nptes:%ld, nptes:%ld\n",
		pte_page_currut, pmd_num, current_nptes, nptes);
	for (unsigned long i = 0; i < pmd_num; i++) {
		smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
			"%ld------current_nptes:%ld, nptes:%ld\n", i, current_nptes, nptes);
		ptep = page_to_virt(data->pages[pte_page_currut + i]);
		for (; (current_nptes < nptes); current_nptes++) {
			*(ptep + current_nptes) = 0;

			smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
				"%lu %lu %lu -- iova:0x%lx, *(ptep + %lu):0x%llx\n",
				i, current_nptes, nptes,
				(iova + ((current_nptes - pte_index) << PAGE_SHIFT)),
				current_nptes, *(ptep + current_nptes));

			if (current_nptes == (NUM_PAGE_ENTRY - 1)) {
				smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
					"pte_page_currut:%ld, pmd_num:%ld, current_nptes:%ld, nptes:%ld\n",
					pte_page_currut, pmd_num, current_nptes, nptes);
				nptes -= NUM_PAGE_ENTRY;
				current_nptes = 0;
				break;
			}
		}
		/* clean cache */
		dma_sync_single_for_device(data->iommu_dev,
			page_to_phys(data->pages[pte_page_currut + i]), PAGE_SIZE, DMA_TO_DEVICE);
	}
	trace_smmu_mapunmap("atomic-unamp-1", dev_name(data->iommu_dev), iova, size, 0);

	/* flush tlb */
	io_pgtable_tlb_flush_all(iop);
	dsb(sy);
	trace_smmu_mapunmap("atomic-unamp-2", dev_name(data->iommu_dev), iova, size, 0);

	return size;
}
#endif

static size_t xring_io_pgtable_unmap_pages(struct xring_io_pgtable *data, unsigned long iova,
		size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather)
{
	struct io_pgtable *iop;
	size_t size = pgsize * pgcount;
	unsigned long nptes = size >> PAGE_SHIFT;
	struct page **pages = NULL;
	xring_iopte *ptep = NULL, *tmp_ptep = NULL;
	unsigned long end = iova + size;
	unsigned long pmd_num = GET_PMD_NUM(iova, end);
	unsigned long pte_page_currut;
	unsigned long pte_index = iopte_pte_index(iova);

	if (!data || !data->iommu_dev)
		return 0;

	iop = &data->iop;
	pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;

	smmu_debug(SMMU_DEBUG_IOPGT, data->iommu_dev,
		"data->pte_pg_index:%d, pmd_num:%lu, iova:0x%lx, iova_end:0x%lx\n"
		"pte_index:%lu, pte_page_currut:%lu, size:0x%zx, nptes:0x%lx\n",
		data->pte_pg_index, pmd_num, iova, end, pte_index,
		pte_page_currut, size, nptes);

	trace_smmu_mapunmap("unamp-0", dev_name(data->iommu_dev), iova, size, 0);
#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	xring_iopte *pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);
	unsigned long next = pmd_cont_addr_end(iova, end);
	phys_addr_t paddr = (*pmd_ptep) & SMMU_PA_MASK;
	/* 2m clear the page table */
	if (((iova | next | paddr) & ~PMD_MASK) == 0) {
		memset(pmd_ptep, 0, sizeof(*pmd_ptep) * pmd_num);
		/* flush tlb */
		io_pgtable_tlb_flush_all(iop);
		return size;
	}

	if (((*pmd_ptep) & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_BLOCK) {
		memset(pmd_ptep, 0, sizeof(*pmd_ptep) * 1);
		/* flush tlb */
		io_pgtable_tlb_flush_all(iop);
		return PMD_SIZE;
	}
#endif

	/* 4k clear the page table */
	for (unsigned long i = 0; i < pmd_num; i++) {
		if (WARN_ON(!data->pages[pte_page_currut + i])) {
			smmu_err(data->iommu_dev, "page is null\n"
					"data->pte_pg_index:%d, i:0x%lx, pmd_num:%lu, iova:0x%lx, pte_index:%lu\n"
					"pte_page_currut:%lu, size:0x%zx, nptes:0x%lx\n",
					data->pte_pg_index, i, pmd_num, iova, pte_index,
					pte_page_currut, size, nptes);
			return 0;
		}
	}

	pages = &data->pages[pte_page_currut];
	ptep = vmap(pages, pmd_num, VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!ptep) {
		smmu_err(data->iommu_dev, "ptep vmap failed\n"
				"data->pte_pg_index:%d, pmd_num:%lu, iova:0x%lx, pte_index:%lu\n"
				"pte_page_currut:%lu, size:0x%zx, nptes:0x%lx, pages:%p, ptep:%p!\n\n",
				data->pte_pg_index, pmd_num, iova, pte_index,
				pte_page_currut, size, nptes, pages, ptep);
		return 0;
	}

	tmp_ptep = ptep;
	ptep += pte_index;
	memset(ptep, 0, sizeof(*ptep) * nptes);
	dsb(sy);
	vunmap(tmp_ptep);
	trace_smmu_mapunmap("unamp-1", dev_name(data->iommu_dev), iova, size, 0);

	/* flush tlb */
	io_pgtable_tlb_flush_all(iop);
	trace_smmu_mapunmap("unamp-2", dev_name(data->iommu_dev), iova, size, 0);

	return size;
}

static size_t xring_io_pgtable_unmap_pages_s1(struct io_pgtable_ops *ops, unsigned long iova,
		size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather)
{
	struct xring_io_pgtable *data =
		(struct xring_io_pgtable *)iof_pgtable_ops_to_data(ops);

	if (data->atomic_flag)
		return xring_io_pgtable_unmap_pages_atomic(data, iova, pgsize, pgcount, gather);
	else
		return xring_io_pgtable_unmap_pages(data, iova, pgsize, pgcount, gather);
}

size_t xring_io_pgtable_unmap_pages_s2(struct io_pgtable_ops *ops, unsigned long iova,
		size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather)
{
	struct xring_io_pgtable *data =
		(struct xring_io_pgtable *)iof_pgtable_ops_to_data(ops)->s2_data;

	if (data->atomic_flag)
		return xring_io_pgtable_unmap_pages_atomic(data, iova, pgsize, pgcount, gather);
	else
		return xring_io_pgtable_unmap_pages(data, iova, pgsize, pgcount, gather);
}

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
static phys_addr_t xring_io_pgtable_iova_to_phys_atomic(struct xring_io_pgtable *data,
	unsigned long iova)
{
	xring_iopte *ptep = NULL;
	unsigned long pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;
	unsigned long pte_index = iopte_pte_index(iova);
	phys_addr_t phys = SMMU_ERROR_PA;

	if (iova >= data->end) {
		smmu_err(data->iommu_dev, "map failed! iova error, input iova:0x%lx exceeds 0x%llx\n",
					iova, data->end);
		return SMMU_ERROR_PA;
	}

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	/* 2m map */
	xring_iopte *pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);

	phys = (*pmd_ptep);
	if (((*pmd_ptep) & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_BLOCK)
		return (phys & SMMU_PA_MASK) | (iova & ~SMMU_PA_MASK);
#endif

	/* 4k map */
	ptep = page_to_virt(data->pages[pte_page_currut]);
	phys = *(ptep + pte_index);

	return (phys & SMMU_PA_MASK) | (iova & ~SMMU_PA_MASK);
}
#endif

static phys_addr_t xring_io_pgtable_iova_to_phys(struct xring_io_pgtable *data,
				  unsigned long iova)
{
	xring_iopte *ptep = NULL;
	unsigned long pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;
	unsigned long pte_index = iopte_pte_index(iova);
	phys_addr_t phys = SMMU_ERROR_PA;

	if (iova >= data->end) {
		smmu_err(data->iommu_dev, "map failed! iova error, input iova:0x%lx exceeds 0x%llx\n",
					iova, data->end);
		return SMMU_ERROR_PA;
	}

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
	/* 2m map */
	xring_iopte *pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);

	phys = (*pmd_ptep);
	if (((*pmd_ptep) & ARM_LPAE_PTE_TYPE_MASK) == ARM_LPAE_PTE_TYPE_BLOCK)
		return (phys & SMMU_PA_MASK) | (iova & ~SMMU_PA_MASK);
#endif

	/* 4k map */
	ptep = page_to_virt(data->pages[pte_page_currut]);
	phys = *(ptep + pte_index);

	return (phys & SMMU_PA_MASK) | (iova & ~SMMU_PA_MASK);
}

static phys_addr_t xring_io_pgtable_iova_to_phys_s1(struct io_pgtable_ops *ops, unsigned long iova)
{
	struct xring_io_pgtable *data =
		(struct xring_io_pgtable *)iof_pgtable_ops_to_data(ops);

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
	if (data->atomic_flag)
		return xring_io_pgtable_iova_to_phys_atomic(data, iova);
#endif

	return xring_io_pgtable_iova_to_phys(data, iova);
}

static phys_addr_t xring_io_pgtable_iova_to_phys_s2(struct io_pgtable_ops *ops, unsigned long iova)
{
	struct xring_io_pgtable *data =
		(struct xring_io_pgtable *)iof_pgtable_ops_to_data(ops)->s2_data;

#ifdef CONFIG_XRING_SMMU_SUPPORT_ATOMIC_MAP
	if (data->atomic_flag)
		return xring_io_pgtable_iova_to_phys_atomic(data, iova);
#endif

	return xring_io_pgtable_iova_to_phys(data, iova);
}

static struct io_pgtable *xring_io_pgtable_alloc_s1(struct io_pgtable_cfg *default_cfg,
		struct io_pgtable_cfg *other_cfg, void *cookie)
{
	struct io_pgtable_cfg *cfg = default_cfg;
	struct xring_io_pgtable *data;
	struct xring_iommu_dma_cookie *iova_cookie = ((struct arm_smmu_domain *)cookie)->iova_cookie;
	int pg_shift;

	if (!iova_cookie)
		return NULL;

	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data)
		return NULL;

	data->iop.fmt = XRING_ARM_64_LPAE_S1;

#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
	data->s2map_type = ((struct arm_smmu_domain *)cookie)->s2map_type;
#endif

	if (xring_lpae_init_pgtable_s1(cfg, data))
		goto out_free_data;

	/* alloc all page table memory */
	if (xring_prepopulate_pgtables(data, cfg, iova_cookie->iova_default_size))
		goto out_free_data;

	pg_shift = __ffs(cfg->pgsize_bitmap);
	data->bits_per_level = pg_shift - ilog2(sizeof(arm_lpae_iopte));

	data->iop.ops = (struct io_pgtable_ops) {
		.map_pages = xring_io_pgtable_map_pages_s1,
		.unmap_pages = xring_io_pgtable_unmap_pages_s1,
		.iova_to_phys = xring_io_pgtable_iova_to_phys_s1,
	};
	data->s2_data = NULL;

	/* Ensure the empty pgd is visible before any actual TTBR write */
	wmb();

	/* TTBR */
	cfg->arm_lpae_s1_cfg.ttbr = page_to_phys(data->pages[0]);

	smmu_debug(SMMU_DEBUG_INIT, data->iommu_dev, "cfg->arm_lpae_s1_cfg.ttbr:0x%llx\n",
		cfg->arm_lpae_s1_cfg.ttbr);
	return &data->iop;

out_free_data:
	kfree(data);
	return NULL;
}

static void xring_io_pgtable_free(struct io_pgtable *iop)
{
	int i;
	struct xring_io_pgtable *data = iof_pgtable_to_data(iop);

	vunmap(data->pgd);
	vunmap(data->pmds);
	for (i = 0; i < data->nr_pages; i++) {
		if (data->pages[i])
			__free_page(data->pages[i]);
	}
	kvfree(data->pages);
	kfree(data);
}

static struct xring_io_pgtable_init_fns xring_io_pgtable_arm_64_s1_init_fns = {
	.alloc = xring_io_pgtable_alloc_s1,
	.free = xring_io_pgtable_free,
};

static int xring_lpae_init_pgtable_s2(struct io_pgtable_cfg *cfg, void *cookie)
{
	u64 sl = 1;
	typeof(&cfg->arm_lpae_s2_cfg.vtcr) vtcr = &cfg->arm_lpae_s2_cfg.vtcr;
	struct xring_io_pgtable *data = cookie;

	/* The NS quirk doesn't apply at stage 2 */
	if (cfg->quirks)
		return -EINVAL;

	/* VTCR */
	if (cfg->coherent_walk) {
		vtcr->sh = ARM_LPAE_TCR_SH_IS;
		vtcr->irgn = ARM_LPAE_TCR_RGN_WBWA;
		vtcr->orgn = ARM_LPAE_TCR_RGN_WBWA;
	} else {
		vtcr->sh = ARM_LPAE_TCR_SH_OS;
		vtcr->irgn = ARM_LPAE_TCR_RGN_NC;
		vtcr->orgn = ARM_LPAE_TCR_RGN_NC;
	}

	// sl = data->start_level;

	switch (ARM_LPAE_GRANULE(data)) {
	case SZ_4K:
		vtcr->tg = ARM_LPAE_TCR_TG0_4K;
		// sl++; /* SL0 format is different for 4K granule size */
		break;
	case SZ_16K:
		vtcr->tg = ARM_LPAE_TCR_TG0_16K;
		break;
	case SZ_64K:
		vtcr->tg = ARM_LPAE_TCR_TG0_64K;
		break;
	}

	sl++; /* SL0 format is different for 4K granule size */
	switch (cfg->oas) {
	case 32:
		vtcr->ps = ARM_LPAE_TCR_PS_32_BIT;
		break;
	case 36:
		vtcr->ps = ARM_LPAE_TCR_PS_36_BIT;
		break;
	case 40:
		vtcr->ps = ARM_LPAE_TCR_PS_40_BIT;
		break;
	case 42:
		vtcr->ps = ARM_LPAE_TCR_PS_42_BIT;
		break;
	case 44:
		vtcr->ps = ARM_LPAE_TCR_PS_44_BIT;
		break;
	case 48:
		vtcr->ps = ARM_LPAE_TCR_PS_48_BIT;
		break;
	case 52:
		vtcr->ps = ARM_LPAE_TCR_PS_52_BIT;
		break;
	default:
		return -EINVAL;
	}

	vtcr->tsz = 64ULL - cfg->ias;
	vtcr->sl = ~sl & ARM_LPAE_VTCR_SL0_MASK;

	return 0;
}

static struct io_pgtable *xring_io_pgtable_alloc_s2(struct io_pgtable_cfg *default_cfg,
		struct io_pgtable_cfg *other_cfg, void *cookie)
{
	struct io_pgtable_cfg *cfg = default_cfg;
	struct xring_io_pgtable *data, *s2_data;
	int pg_shift;

	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data)
		return NULL;

	s2_data = kzalloc(sizeof(*s2_data), GFP_KERNEL);
	if (!s2_data) {
		kfree(data);
		return NULL;
	}

	data->iop.fmt = XRING_ARM_64_LPAE_S2;
	s2_data->iop.fmt = XRING_ARM_64_LPAE_S2;

	if (xring_lpae_init_pgtable_s2(cfg, s2_data))
		goto out_free_data;

	/* alloc all page table memory */
	if (xring_prepopulate_pgtables(s2_data, cfg, (SZ_2G + SZ_32G + SZ_32G)))
		goto out_free_data;

	pg_shift = __ffs(cfg->pgsize_bitmap);
	data->bits_per_level = pg_shift - ilog2(sizeof(arm_lpae_iopte));

	data->iop.ops = (struct io_pgtable_ops) {
		.map_pages = xring_io_pgtable_map_pages_s2,
		.unmap_pages = xring_io_pgtable_unmap_pages_s2,
		.iova_to_phys = xring_io_pgtable_iova_to_phys_s2,
	};
	data->s2_data = s2_data;

	/* Ensure the empty pgd is visible before any actual TTBR write */
	wmb();

	/* VTTBR */
	cfg->arm_lpae_s2_cfg.vttbr = page_to_phys(s2_data->pages[0]);

	smmu_debug(SMMU_DEBUG_INIT, s2_data->iommu_dev,
		"data:%p, s2_data:%p, cfg->arm_lpae_s2_cfg.vttbr:0x%llx\n",
		data, s2_data, cfg->arm_lpae_s2_cfg.vttbr);

	return &data->iop;

out_free_data:
	kfree(data);
	kfree(s2_data);
	return NULL;
}

static struct xring_io_pgtable_init_fns xring_io_pgtable_arm_64_s2_init_fns = {
	.alloc = xring_io_pgtable_alloc_s2,
	.free = xring_io_pgtable_free,
};

static struct io_pgtable *xring_io_pgtable_alloc_s1_s2(struct io_pgtable_cfg *default_cfg,
		struct io_pgtable_cfg *other_cfg, void *cookie)
{
	struct xring_io_pgtable *data, *s2_data;
	struct xring_iommu_dma_cookie *iova_cookie = ((struct arm_smmu_domain *)cookie)->iova_cookie;

	if (!iova_cookie)
		return NULL;

	/* init stage1 info */
	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data)
		return NULL;

	s2_data = kzalloc(sizeof(*s2_data), GFP_KERNEL);
	if (!s2_data) {
		kfree(data);
		return NULL;
	}

	data->iop.fmt = XRING_ARM_64_LPAE_S1_S2;
	s2_data->iop.fmt = XRING_ARM_64_LPAE_S2;

	/* init stage2 info */
	if (xring_lpae_init_pgtable_s2(other_cfg, s2_data))
		goto out_free_data;

	/* alloc all page table memory */
	if (xring_prepopulate_pgtables(s2_data, other_cfg, (SZ_2G + SZ_32G + SZ_32G)))
		goto out_free_data;

	/* Ensure the empty pgd is visible before any actual TTBR write */
	wmb();

	/* VTTBR */
	other_cfg->arm_lpae_s2_cfg.vttbr = page_to_phys(s2_data->pages[0]);

	/* data(s1)->s2_data point s2_data */
	data->s2_data = s2_data;

	if (xring_lpae_init_pgtable_s1(default_cfg, data))
		goto out_free_s2_full;

	data->iop.ops = (struct io_pgtable_ops) {
		.map_pages = xring_io_pgtable_map_pages_s1,
		.unmap_pages = xring_io_pgtable_unmap_pages_s1,
		.iova_to_phys = xring_io_pgtable_iova_to_phys_s1,
	};

	/* alloc all page table memory */
	if (xring_prepopulate_pgtables(data, default_cfg, iova_cookie->iova_default_size))
		goto out_free_s2_full;

	/* Ensure the empty pgd is visible before any actual TTBR write */
	wmb();

	/* TTBR */
	default_cfg->arm_lpae_s1_cfg.ttbr = page_to_phys(data->pages[0]);

	smmu_debug(SMMU_DEBUG_INIT, data->iommu_dev,
		"lpae_s1_cfg:%p, s1_ttbr:0x%llx, lpae_s2_cfg:%p, s2_vttbr:0x%llx\n",
		&default_cfg->arm_lpae_s1_cfg.ttbr, default_cfg->arm_lpae_s1_cfg.ttbr,
		&other_cfg->arm_lpae_s2_cfg.vttbr, other_cfg->arm_lpae_s2_cfg.vttbr);

	return &data->iop;

out_free_s2_full:
	xring_io_pgtable_free(&s2_data->iop);
	s2_data = NULL;

out_free_data:
	kfree(data);
	kfree(s2_data);
	return NULL;
}

static struct xring_io_pgtable_init_fns xring_io_pgtable_arm_64_s1_s2_init_fns = {
	.alloc = xring_io_pgtable_alloc_s1_s2,
	.free = xring_io_pgtable_free,
};

struct io_pgtable_ops *xring_alloc_io_pgtable_ops(enum io_pgtable_fmt fmt,
		struct io_pgtable_cfg *default_cfg, struct io_pgtable_cfg *other_cfg, void *cookie)
{
	struct io_pgtable *iop;
	const struct xring_io_pgtable_init_fns *fns;

	if (fmt == XRING_ARM_64_LPAE_S1_S2)
		fns = &xring_io_pgtable_arm_64_s1_s2_init_fns;
	else if (fmt == XRING_ARM_64_LPAE_S2)
		fns = &xring_io_pgtable_arm_64_s2_init_fns;
	else if (fmt == XRING_ARM_64_LPAE_S1)
		fns = &xring_io_pgtable_arm_64_s1_init_fns;
	else {
		smmu_err(NULL, "Invalid io-pgtable fmt:%d\n", fmt);
		return NULL;
	}

	iop = fns->alloc(default_cfg, other_cfg, cookie);
	if (!iop)
		return NULL;

	iop->fmt = fmt;
	iop->cookie = cookie;
	iop->cfg = *default_cfg;

	return &iop->ops;
}

void xring_free_io_pgtable_ops(struct io_pgtable_ops *ops)
{
	struct io_pgtable *iop;
	const struct xring_io_pgtable_init_fns *fns;
	enum io_pgtable_fmt fmt;

	if (!ops)
		return;

	iop = iof_pgtable_ops_to_pgtable(ops);
	io_pgtable_tlb_flush_all(iop);

	fmt = iop->fmt;
	if (fmt == XRING_ARM_64_LPAE_S1_S2)
		fns = &xring_io_pgtable_arm_64_s1_s2_init_fns;
	else if (fmt == XRING_ARM_64_LPAE_S2)
		fns = &xring_io_pgtable_arm_64_s2_init_fns;
	else if (fmt == XRING_ARM_64_LPAE_S1)
		fns = &xring_io_pgtable_arm_64_s1_init_fns;
	else {
		smmu_err(NULL, "Invalid io-pgtable fmt:%d\n", fmt);
		return;
	}

	fns->free(iop);
}
