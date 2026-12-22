// SPDX-License-Identifier: GPL-2.0
/*
 * SMMU pagetable dump.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#include <asm/cacheflush.h>
#include <asm/pgtable-prot.h>
#include <asm-generic/errno-base.h>
#include <linux/dma-map-ops.h>
#include <linux/device/bus.h>
#include <linux/export.h>
#include <linux/fs.h>
#include <linux/genalloc.h>
#include <linux/iova.h>
#include <linux/io-pgtable.h>
#include <linux/kthread.h>
#include <linux/pci.h>
#include <linux/rwlock.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/version.h>

#include "xring_smmu.h"
#include "xring_smmu_dump_pgtable.h"
#include "xring_io_pgtable.h"

#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"
#endif

#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
static __le64 *arm_smmu_get_cd_from_ste(struct arm_smmu_device *smmu,
				u32 sid, u32 ssid)
{
	u64 cd;
	u64 ste0;
	__le64 *cdp = NULL;
	__le64 *cde = NULL;
	const u64 cd_mask = CD_MASK;

	if (sid >= (1UL << smmu->sid_bits) ||
		ssid >= (1UL << smmu->ssid_bits)) {
		smmu_err(smmu->dev, " bad sid:%u, ssid:%u\n", sid, ssid);
		return NULL;
	}

	ste0 = smmu_el2_mod_call(get_smmu_driver_hvc(), SMMU_DRIVER_HVC_GET_STE,
				smmu->base, sid, 0);
	if (ste0 == ULLONG_MAX)
		smmu_err(smmu->dev, "SMMU_DRIVER_HVC_GET_STE failed\n");

	cd = (ste0 & cd_mask); /* cd phys */
	if (!cd)
		return NULL;
	cdp = phys_to_virt(cd); /* cd virt */
	cde = &cdp[ssid * CTXDESC_CD_DWORDS]; /* cd entry */
	return cde;
}
#else
static __le64 *arm_smmu_get_step_for_sid(struct arm_smmu_device *smmu, u32 sid)
{
	__le64 *step;
	struct arm_smmu_strtab_cfg *cfg = &smmu->strtab_cfg;

	if (smmu->features & ARM_SMMU_FEAT_2_LVL_STRTAB) {
		struct arm_smmu_strtab_l1_desc *l1_desc;
		int idx;
		/* Two-level walk */
		idx = (sid >> STRTAB_SPLIT) * STRTAB_L1_DESC_DWORDS;
		l1_desc = &cfg->l1_desc[idx];
		idx = (sid & ((1 << STRTAB_SPLIT) - 1)) * STRTAB_STE_DWORDS;
		step = &l1_desc->l2ptr[idx];
	} else {
		/* Simple linear lookup */
		step = &cfg->strtab[sid * STRTAB_STE_DWORDS];
	}

	return step;
}

static __le64 *arm_smmu_get_cd_from_ste(struct arm_smmu_device *smmu,
				u32 sid, u32 ssid)
{
	u64 cd;
	__le64 *step = NULL;
	__le64 *cdp = NULL;
	__le64 *cde = NULL;
	const u64 cd_mask = CD_MASK;

	if (sid >= (1UL << smmu->sid_bits) ||
		ssid >= (1UL << smmu->ssid_bits)) {
		smmu_err(smmu->dev, " bad sid:%u, ssid:%u\n", sid, ssid);
		return NULL;
	}

	step = arm_smmu_get_step_for_sid(smmu, sid);
	if (!step) {
		smmu_err(smmu->dev, "strtab is null\n");
		return NULL;
	}

	cd = (step[0] & cd_mask); /* cd phys */
	if (!cd)
		return NULL;
	cdp = phys_to_virt(cd); /* cd virt */
	cde = &cdp[ssid * CTXDESC_CD_DWORDS]; /* cd entry */
	return cde;
}
#endif
static void _xring_smmu_dump_cd(struct arm_smmu_device *smmu,
				u32 sid, u32 ssid, u32 evt_id, bool evtid_validtag)
{
	int i;
	__le64 *cde = NULL;
#ifdef XRING_SMMU_TEST_DUMP
	uint64_t cd[2] = {0x0001E202C0002019, 0xffffffffffff0};
	bool flag = false;
#endif

	if (evtid_validtag && EVTQ_TYPE_WITHOUT_SSID(evt_id)) {
		smmu_err(smmu->dev, " event_id:%u not support\n", evt_id);
		return;
	}

	cde = arm_smmu_get_cd_from_ste(smmu, sid, ssid);
	if (!cde) {
		smmu_info(smmu->dev, "ssid:%u, get cde null\n", ssid);
		return;
	}

	smmu_info(smmu->dev, "dump ssid:%u cde:%p\n", ssid, cde);
	for (i = 0; i < CTXDESC_CD_DWORDS; i++) {
		smmu_info(smmu->dev, "0x%016llx\n", cde[i]);
#ifdef XRING_SMMU_TEST_DUMP
		if ((i == 0) && (cd[0] == cde[i])) {
			flag = true;
		} else if ((i == 1) && (cd[1] == (cde[i] | TTBR_MASK))) {
			if (!flag)
				smmu_err(smmu->dev, "dump cd err!\n");
			else
				smmu_info(smmu->dev, "dump cd success!\n");
		}
#endif
	}
}

static uint64_t __xring_smmu_dump_pgtbl_info(struct arm_smmu_device *smmu, uint64_t *pgtbl,
				unsigned long va, int pgtbl_level, size_t num_entries, char *name)
{
	uint64_t *ptep = pgtbl;
	uint64_t phys;
	uint tlb_type;
	int i;
	char *pgtbl_name[4] = {"pgd", "pud", "pmd", "pte"};

	smmu_info(smmu->dev, "%s input va:0x%lx, num_entries:0x%zx, pgtbl:%llx\n",
		name, va, num_entries, (uint64_t)pgtbl);

	do {
		if (pgtbl_level == 0) {
			ptep += xring_pgd_index(va);
		} else if (pgtbl_level == 1) {
			ptep += xring_pud_index(va);
		} else if (pgtbl_level == 2) {
			ptep += xring_pmd_index(va);
		} else if (pgtbl_level == 3) {
			ptep += xring_pte_index(va);
		} else {
			smmu_err(smmu->dev, "%s, invalid pgtbl_level = %d\n", name, pgtbl_level);
			return 0;
		}
		phys = *ptep;
		if (phys <= 0) {
			smmu_info(smmu->dev, "%s: %s = 0x%llx\n", name, pgtbl_name[pgtbl_level], phys);
			return 0;
		}

		tlb_type = phys & (XRING_LPAE_VALID | XRING_LPAE_TYPE);
		if (tlb_type == XRING_LPAE_INVALID) {
			smmu_info(smmu->dev, "%s: %s = 0x%llx\n", name, pgtbl_name[pgtbl_level], phys);
			return 0;
		}
		if (tlb_type == XRING_LPAE_BLOCK_TYPE) {
			for (i = 0; i < num_entries; i++)
				smmu_info(smmu->dev, "%s: %s = 0x%llx\n",
					name, pgtbl_name[pgtbl_level], ptep[i]);
			return phys;
		}

		if (pgtbl_level != 3) {
			smmu_info(smmu->dev, "%s: %s = 0x%llx\n",
				name, pgtbl_name[pgtbl_level], phys);
		} else {
			size_t current_entries = iopte_pte_index(va);
			size_t max_entries = min_t(size_t, (XRING_LPAE_PER_BITS - current_entries), num_entries);

			smmu_info(smmu->dev, "%s current_entries:0x%zx, num_entries:0x%zx, max_entries:0x%zx\n",
				name, current_entries, num_entries, max_entries);
			for (i = 0; i < max_entries; i++)
				smmu_info(smmu->dev, "%s: i:%d, va:0x%lx, %s = 0x%llx\n",
					name, i, va + i * PAGE_SIZE, pgtbl_name[pgtbl_level], ptep[i]);
			if ((num_entries - max_entries) != 0)
				__xring_smmu_dump_pgtbl_info(smmu, pgtbl, va + PAGE_SIZE * max_entries,
					1, (num_entries - max_entries), name);
			else
				return phys;
		}
		ptep = phys_to_virt((uint64_t)(phys & DUMP_PGTABLE_MASK));
		dma_sync_single_for_cpu(smmu->dev, (unsigned long)(phys & DUMP_PGTABLE_MASK), PAGE_SIZE, DMA_FROM_DEVICE);
	} while (++pgtbl_level < XRING_LPAE_MAX_LEVELS);

#ifdef XRING_SMMU_TEST_DUMP
	smmu_info(smmu->dev, "dump pgtable success\n");
#endif

	return phys;
}

static void xring_smmu_dump_s1_and_s2_pgtbl_info(struct arm_smmu_device *smmu, uint64_t *s1_pgd, uint64_t *s2_pgd,
		unsigned long iova, int pgtbl_level, size_t num_entries)
{
	uint64_t s2_iova = 0;

	s2_iova = __xring_smmu_dump_pgtbl_info(smmu, s1_pgd, iova, pgtbl_level, num_entries, "STAGE_1");
	if (s2_iova == 0) {
		smmu_err(smmu->dev, "dump stage 1 pgd table err!\n");
		return;
	}

	__xring_smmu_dump_pgtbl_info(smmu, s2_pgd, s2_iova, pgtbl_level, num_entries, "STAGE_2");
}

static void xring_smmu_dump_pgtbl_info(struct arm_smmu_device *smmu, uint64_t *s1_pgd, uint64_t *s2_pgd,
		unsigned long iova, int pgtbl_level, size_t num_entries)
{
	if (s1_pgd && !s2_pgd)
		__xring_smmu_dump_pgtbl_info(smmu, s1_pgd, iova, pgtbl_level, num_entries, "STAGE_1");
	else if (!s1_pgd && s2_pgd)
		__xring_smmu_dump_pgtbl_info(smmu, s2_pgd, iova, pgtbl_level, num_entries, "STAGE_2");
	else if (s1_pgd && s2_pgd)
		xring_smmu_dump_s1_and_s2_pgtbl_info(smmu, s1_pgd, s2_pgd, iova, pgtbl_level, num_entries);
}

#if !IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
static __le64 *arm_smmu_get_s2_pgd(struct arm_smmu_device *smmu,
				u32 sid)
{
	u64 vttbr;
	__le64 *step = NULL;
	const u64 s2_pgd_mask = S2_PGD_MASK;
	__le64 *s2_pgd = NULL;

	if (sid >= (1UL << smmu->sid_bits)) {
		smmu_err(smmu->dev, " bad sid:%u\n", sid);
		return NULL;
	}

	step = arm_smmu_get_step_for_sid(smmu, sid);
	if (!step) {
		smmu_err(smmu->dev, "strtab is null\n");
		return NULL;
	}

	vttbr = (step[3] & s2_pgd_mask); /* s2_pgd phys */
	if (!vttbr)
		return NULL;

	s2_pgd = phys_to_virt(vttbr); /* s2_pgd virt */
	dma_sync_single_for_cpu(smmu->dev, (unsigned long)vttbr, PAGE_SIZE, DMA_FROM_DEVICE);
	return s2_pgd;
}
#endif

static uint64_t *arm_smmu_get_s1_pgd(struct arm_smmu_device *smmu, u32 sid,
				u32 ssid, u32 evt_id, bool evtid_validtag)
{
	u64 ttbr;
	__le64 *cde = NULL;
	uint64_t *pgd = NULL;
	u64 ttbr_mask = TTBR_MASK;

	if (evtid_validtag && (!EVTQ_TYPE_WITH_ADDR(evt_id))) {
		smmu_err(smmu->dev, "event_id:%u not support\n", evt_id);
		return NULL;
	}

	cde = arm_smmu_get_cd_from_ste(smmu, sid, ssid);
	if (!cde) {
		smmu_err(smmu->dev, "ssid:%u, get cde null\n", ssid);
		return NULL;
	}

	ttbr = (cde[1] & ttbr_mask);
	if (!ttbr || !pfn_valid(__phys_to_pfn(ttbr))) {
		smmu_err(smmu->dev, "ssid:%u, ttbr:0x%llx fail\n", ssid, ttbr);
		return NULL;
	}

	pgd = phys_to_virt(ttbr);
	dma_sync_single_for_cpu(smmu->dev, (unsigned long)ttbr, PAGE_SIZE, DMA_FROM_DEVICE);
	return pgd;
}
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
void xring_smmu_dump_ste(struct arm_smmu_device *smmu, u32 sid)
{
	int i;
	u64 steval;

	if (sid >= (1 << smmu->sid_bits)) {
		smmu_info(smmu->dev, "sid %u invalid, sid_bits: %u\n",
			sid, smmu->sid_bits);
		return;
	}

	smmu_info(smmu->dev, "Dump sid %u STE:\n", sid);
	for (i = 0; i < STRTAB_STE_DWORDS; i++) {
		steval = smmu_el2_mod_call(get_smmu_driver_hvc(), SMMU_DRIVER_HVC_GET_STE,
				smmu->base, sid, i);
		if (steval == ULLONG_MAX)
			smmu_err(smmu->dev, "SMMU_DRIVER_HVC_GET_STE failed\n");

		smmu_info(smmu->dev, "0x%016llx\n", le64_to_cpu(steval));
	}
}
#else
void xring_smmu_dump_ste(struct arm_smmu_device *smmu, u32 sid)
{
	int i;
	__le64 *step = NULL;
#ifdef XRING_SMMU_TEST_DUMP
	uint64_t ste[2] = {0x200fffffffffffcb, 0x00020000080000d6};
	bool flag = false;
#endif

	if (sid >= (1 << smmu->sid_bits)) {
		smmu_info(smmu->dev, "sid %u invalid, sid_bits: %u\n",
			sid, smmu->sid_bits);
		return;
	}

	step = arm_smmu_get_step_for_sid(smmu, sid);
	if (!step) {
		smmu_err(smmu->dev, "strtab is null\n");
		return;
	}

	smmu_info(smmu->dev, "Dump sid %u STE:\n", sid);
	for (i = 0; i < STRTAB_STE_DWORDS; i++) {
		smmu_info(smmu->dev, "0x%016llx\n", le64_to_cpu(step[i]));
#ifdef XRING_SMMU_TEST_DUMP
		if ((i == 0) && (ste[0] == (step[i] | CD_MASK))) {
			flag = true;
		} else if ((i == 1) && (ste[1] == step[i])) {
			if (!flag)
				smmu_err(smmu->dev, "dump ste err!\n");
			else
				smmu_info(smmu->dev, "dump ste success!\n");
		}
#endif
	}
}
#endif
EXPORT_SYMBOL(xring_smmu_dump_ste);

void xring_smmu_dump_cd(struct arm_smmu_device *smmu,
				u32 sid, u32 ssid)
{
	return _xring_smmu_dump_cd(smmu, sid, ssid, 0, false);
}
EXPORT_SYMBOL(xring_smmu_dump_cd);

void xring_smmu_dump_va_range(struct arm_smmu_device *smmu, unsigned int sid,
		unsigned int ssid, unsigned long iova, unsigned long num_entries)
{
	uint64_t *s1_pgd = NULL, *s2_pgd = NULL;

	xring_smmu_dump_ste(smmu, sid);
	xring_smmu_dump_cd(smmu, sid, ssid);

	s1_pgd = arm_smmu_get_s1_pgd(smmu, sid, ssid, 0, false);
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
	if (!s1_pgd) {
		smmu_err(smmu->dev, "get pgd err! s1_pgd is null!\n");
		return;
	}
#else
	s2_pgd = arm_smmu_get_s2_pgd(smmu, sid);
	if (!s1_pgd && !s2_pgd) {
		smmu_err(smmu->dev, "get pgd err! s1_pgd is null & s2_pgd is null!\n");
		return;
	}
#endif

	xring_smmu_dump_pgtbl_info(smmu, s1_pgd, s2_pgd, iova, 1, num_entries);
}
EXPORT_SYMBOL(xring_smmu_dump_va_range);

void xring_smmu_dump_pgtbl(struct arm_smmu_device *smmu, u64 *evt, int evt_len,
		unsigned long num_entries)
{
	u32 evt_id;
	u32 sid, ssid;
	int lvl = XRING_LPAE_LVL_START;
	uint64_t *s1_pgd = NULL, *s2_pgd = NULL;

	if (evt_len > EVTQ_ENT_DWORDS)
		return;

	evt_id = (evt[0] >> EVTQ_0_ID_SHIFT) & EVTQ_0_ID_MASK;
	if (!evt_id)
		return;
	sid = (evt[0] >> PRIQ_0_SID_SHIFT) & PRIQ_0_SID_MASK;
	ssid = (evt[0] >> EVTQ_0_SSID_SHIFT) & EVTQ_0_SSID_MASK;

	s1_pgd = arm_smmu_get_s1_pgd(smmu, sid, ssid, evt_id, true);
#if IS_ENABLED(CONFIG_XRING_PKVM_SMMU)
	if (!s1_pgd) {
		smmu_err(smmu->dev, "get pgd err! s1_pgd is null!\n");
		return;
	}
#else
	s2_pgd = arm_smmu_get_s2_pgd(smmu, sid);
	if (!s1_pgd && !s2_pgd) {
		smmu_err(smmu->dev, "get pgd err! s1_pgd is null & s2_pgd is null!\n");
		return;
	}
#endif
	xring_smmu_dump_pgtbl_info(smmu, s1_pgd, s2_pgd, evt[2], lvl, num_entries);
}
EXPORT_SYMBOL(xring_smmu_dump_pgtbl);

void xring_smmu_dump_pgtable_vmap(struct iommu_domain *domain, unsigned long iova,
		unsigned long num_entries)
{
	struct io_pgtable_ops *ops = to_smmu_domain(domain)->pgtbl_ops;
	struct xring_io_pgtable *data = iof_pgtable_ops_to_data(ops);
	xring_iopte *pmd_ptep = iopte_pmd_offset(data->pmds, data->base, iova);
	unsigned long pmd_num = GET_PMD_NUM(iova, (iova + (num_entries << PAGE_SHIFT)));
	unsigned long pte_page_currut = (iova >> PMD_SHIFT) + data->pte_pg_index;
	unsigned long pgd_index = iopte_pgd_index(iova);
	unsigned long pte_index = iopte_pte_index(iova);
	unsigned long iova_tmp = iova;

	char *pgtbl_name[4] = {"pgd", "pud", "pmd", "pte"};
	xring_iopte *ptep = NULL, *tmp_ptep = NULL;
	unsigned long entries = num_entries;
	size_t max_entries = 0;

	ptep = vmap(&data->pages[pte_page_currut], pmd_num, VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!ptep) {
		smmu_err(NULL, "vmap ptep is null\n");
		return;
	}

	tmp_ptep = ptep;
	ptep += pte_index;

	for (int i = 0; i < pmd_num; i++) {
		size_t current_entries = iopte_pte_index(iova_tmp);

		smmu_info(NULL, "%s = 0x%llx\n", pgtbl_name[2], *(pmd_ptep + i));
		smmu_info(NULL, "%s = 0x%llx\n",
					pgtbl_name[1], *(data->pgd + pgd_index));
		max_entries = min_t(size_t, (XRING_LPAE_PER_BITS - current_entries), entries);
		for (int j = 0; j < max_entries; j++) {
			smmu_info(NULL, "j:%d, va:0x%lx, %s = 0x%llx\n",
				j, iova_tmp, pgtbl_name[3], ptep[j]);
			iova_tmp += PAGE_SIZE;
		}
		entries -= max_entries;
	}

	vunmap(tmp_ptep);
}
EXPORT_SYMBOL(xring_smmu_dump_pgtable_vmap);

void xring_smmu_dump_struct(struct arm_smmu_device *smmu, u64 *evt, int evt_len)
{
	u32 evt_id;
	u32 sid, ssid;

	if (evt_len > EVTQ_ENT_DWORDS)
		return;

	evt_id = (evt[0] >> EVTQ_0_ID_SHIFT) & EVTQ_0_ID_MASK;
	sid = (evt[0] >> PRIQ_0_SID_SHIFT) & PRIQ_0_SID_MASK;
	ssid = (evt[0] >> EVTQ_0_SSID_SHIFT) & EVTQ_0_SSID_MASK;
	if (!evt_id)
		return;

	xring_smmu_dump_ste(smmu, sid);
	_xring_smmu_dump_cd(smmu, sid, ssid, evt_id, true);
}
EXPORT_SYMBOL(xring_smmu_dump_struct);
