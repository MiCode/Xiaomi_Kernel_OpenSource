// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 Google LLC
 * Author: Mostafa Saleh <smostafa@google.com>
 */
#include <asm/kvm_hyp.h>
#include <nvhe/alloc.h>
#include <nvhe/iommu.h>
#include <nvhe/mem_protect.h>
#include <nvhe/trap_handler.h>

#include "arm_smmu_v3.h"
#include "arm-smmu-v3-lib-hyp.h"
#include "arm-smmu-v3-module.h"

#include <linux/io-pgtable.h>
#include "io-pgtable-arm.h"
#include "xring-shmem-common.h"
#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"

static unsigned long shm_addr;
static size_t shm_size;
static unsigned long *shm_bitmap;
static uint32_t shm_bitmap_bytes;
static uint32_t shm_bitmap_bits;
static struct shm_entry *shm_entries;
static void __iomem *mainbus_autogt_base;
static void __iomem *mainbus_clk_base;
hyp_spinlock_t mainbus_clk_ctrl_lock;

#define KVM_SMMU_UNMAPPED_MAX		511

struct kvm_smmu_unmapped {
	unsigned short ptr;
	u64 phys[KVM_SMMU_UNMAPPED_MAX];
	size_t size[KVM_SMMU_UNMAPPED_MAX];
};

static struct kvm_smmu_unmapped kvm_smmu_deferred_unuse[NR_CPUS];
#define smmu_this_cpu_ptr(arr)         (&((arr)[hyp_smp_processor_id()]))

#ifdef MODULE
void *memset(void *dst, int c, size_t count)
{
	return CALL_FROM_OPS(memset, dst, c, count);
}

void *__memset(void *dst, int c, size_t count)
{
	return memset(dst, c, count);
}

void *memcpy(void *dst, const void *src, size_t count)
{
	return CALL_FROM_OPS(memcpy, dst, src, count);
}
#ifdef CONFIG_LIST_HARDENED
bool __list_add_valid_or_report(struct list_head *new,
				struct list_head *prev,
				struct list_head *next)
{
	return CALL_FROM_OPS(list_add_valid_or_report, new, prev, next);
}

bool __list_del_entry_valid_or_report(struct list_head *entry)
{
	return CALL_FROM_OPS(list_del_entry_valid_or_report, entry);
}
#endif

int pkvm_init_hvc_pd(struct kvm_power_domain *pd, const struct kvm_power_domain_ops *ops)
{
	return CALL_FROM_OPS(init_hvc_pd, pd, ops);
}

const struct pkvm_module_ops		*mod_ops;
#endif

size_t __ro_after_init kvm_hyp_arm_smmu_v3_pv_count;
struct hyp_arm_smmu_v3_device_pv *kvm_hyp_arm_smmu_v3_pv_smmus;
struct hyp_smmu_vms *xring_hyp_smmu_vms;

/* Protected by host_mmu.lock from core code. */
static struct io_pgtable *idmap_pgtable;
static struct io_pgtable *drm_idmap_pgtable;
static struct io_pgtable *tee_idmap_pgtable;
hyp_spinlock_t	host_pgt_lock;
hyp_spinlock_t	drm_pgt_lock;
hyp_spinlock_t	tee_pgt_lock;

#define for_each_smmu(smmu) \
	for ((smmu) = kvm_hyp_arm_smmu_v3_pv_smmus; \
	     (smmu) != &kvm_hyp_arm_smmu_v3_pv_smmus[kvm_hyp_arm_smmu_v3_pv_count]; \
	     (smmu)++)
/*
 * SMMUv3 domain:
 * @domain: Pointer to the IOMMU domain.
 * @smmu: SMMU owner of the domain
 * @type: Type of domain (S1, S2)
 * @pgt_lock: Lock for page table
 * @pgtable: io_pgtable instance for this domain
 */
struct hyp_arm_smmu_v3_domain {
	struct kvm_hyp_iommu_domain     	*domain;
	struct hyp_arm_smmu_v3_device_pv 	*smmu;
	u32					type;
	hyp_spinlock_t				pgt_lock;
	struct io_pgtable			*pgtable;
};

static int smmu_create_mainbus_mapping(void)
{
	unsigned long peri_crg_base_addr;
	int ret = 0;

	ret = hyp_create_private_mapping(PERI_CRG_BASE, PERI_CRG_BASE_SIZE, PAGE_HYP_DEVICE, &peri_crg_base_addr);
	if (ret)
		return ret;

	mainbus_autogt_base = (void __iomem *)(peri_crg_base_addr + PERI_CRG_MAINBUS_AUTOGT_OFFSET);
	mainbus_clk_base = (void __iomem *)(peri_crg_base_addr + PERI_CRG_MAINBUS_CLK_OFFSET);

	return ret;
}

static int xring_smmu_mainbus_ctrl_power(bool clk_on)
{
	uint32_t reg_val = 0;
	int ret = 0;

	reg_val = readl(mainbus_autogt_base);
	if (clk_on) {
		reg_val = ((reg_val | PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_BIT) |
			PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_MASK);
		writel(reg_val, mainbus_autogt_base);
		if (smmu_wait(false, readl(mainbus_clk_base) & PERI_CRG_MAINBUS_CLK_ENABLE)) {
			hyp_puts("Pkvm smmu error: mainbus_autogt ctrl on failed!");
			hyp_putx64((u64)mainbus_clk_base);
			hyp_putx64((u64)readl(mainbus_clk_base));
			ret = -EBUSY;
		}
	} else {
		reg_val = ((reg_val & ~PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_BIT) |
			PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_MASK);
		writel(reg_val, mainbus_autogt_base);
	}

	return ret;
}

static struct hyp_arm_smmu_v3_device_pv *smmu_id_to_ptr(pkvm_handle_t smmu_id)
{
	if (smmu_id >= kvm_hyp_arm_smmu_v3_pv_count)
		return NULL;

	smmu_id = array_index_nospec(smmu_id, kvm_hyp_arm_smmu_v3_pv_count);
	return &kvm_hyp_arm_smmu_v3_pv_smmus[smmu_id];
}

static int smmu_write_cr0(struct hyp_arm_smmu_v3_device *smmu, u32 val)
{
	writel_relaxed(val, smmu->base + ARM_SMMU_CR0);
	return smmu_wait(false, readl_relaxed(smmu->base + ARM_SMMU_CR0ACK) == val);
}
static int smmu_write_reg_sync(struct hyp_arm_smmu_v3_device *smmu, u32 val,
					unsigned int reg_off, unsigned int ack_off)
{
	writel_relaxed(val, smmu->base + reg_off);
	return smmu_wait(false, readl_relaxed(smmu->base + ack_off) == val);
}

static int smmu_send_cmd(struct hyp_arm_smmu_v3_device_pv *smmu,
			 struct arm_smmu_cmdq_ent *cmd)
{
	int ret;

	if (smmu->power_is_off)
		return 0;

	if (smmu->smmu_id == SMMU_GPU) {
		hyp_spin_lock(&mainbus_clk_ctrl_lock);
		ret = xring_smmu_mainbus_ctrl_power(true);
		if (ret) {
			hyp_spin_unlock(&mainbus_clk_ctrl_lock);
			return ret;
		}
	}

	ret = smmu_add_cmd(&smmu->common, cmd);
	if (ret)
		goto out;

	ret = smmu_sync_cmd(&smmu->common);

out:
	if (smmu->smmu_id == SMMU_GPU) {
		xring_smmu_mainbus_ctrl_power(false);
		hyp_spin_unlock(&mainbus_clk_ctrl_lock);
	}

	return ret;

}

static int smmu_submit_batch_sync(struct hyp_arm_smmu_v3_device *smmu,
				struct arm_smmu_cmdq_batch *cmds)
{
	int i;
	int ret;
	bool use_wfe = smmu->features & ARM_SMMU_FEAT_SEV;

	ret = smmu_wait(use_wfe, smmu_cmdq_has_space(&smmu->cmdq, cmds->num));
	if (ret)
		return ret;

	for (i = 0; i < cmds->num; i++)
		smmu_add_cmd_raw(smmu, &cmds->cmds[i]);

	return smmu_sync_cmd(smmu);
}

static void __smmu_add_cmd(void *__opaque, struct arm_smmu_cmdq_batch *cmds,
				struct arm_smmu_cmdq_ent *cmd)
{
	struct hyp_arm_smmu_v3_device *smmu = (struct hyp_arm_smmu_v3_device *)__opaque;
	int index;

	if (cmds->num == CMDQ_BATCH_ENTRIES) {
		smmu_submit_batch_sync(smmu, cmds);
		cmds->num = 0;
	}

	WARN_ON(smmu_add_cmd(smmu, cmd));
	index = cmds->num * CMDQ_ENT_DWORDS;

	WARN_ON(arm_smmu_cmdq_build_cmd(&cmds->cmds[index], cmd));
	cmds->num++;
}

static void smmu_inv_domain(struct hyp_arm_smmu_v3_device_pv *smmu,
			    struct hyp_arm_smmu_v3_domain *smmu_domain)
{
	struct kvm_hyp_iommu_domain *domain = smmu_domain->domain;
	struct arm_smmu_cmdq_ent cmd = {};

	if (smmu_domain->type == KVM_ARM_SMMU_DOMAIN_S1) {
		cmd.opcode = CMDQ_OP_TLBI_NH_ASID;
		cmd.tlbi.asid = domain->domain_id;
	} else {
		cmd.opcode = CMDQ_OP_TLBI_S12_VMALL;
		cmd.tlbi.vmid = domain->domain_id;
	}

	WARN_ON(smmu_send_cmd(smmu, &cmd));
}

static void smmu_tlb_flush_all(void *cookie)
{
	struct kvm_hyp_iommu_domain *domain = cookie;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_domain->smmu;

	kvm_smmu_lock(&smmu->common);
	smmu_inv_domain(smmu, smmu_domain);
	kvm_smmu_unlock(&smmu->common);
}

static int smmu_tlb_inv_range_smmu(struct hyp_arm_smmu_v3_device_pv *smmu,
				   struct io_pgtable *pgtable,
				   struct arm_smmu_cmdq_ent *cmd,
				   unsigned long iova, size_t size, size_t granule)
{
	struct arm_smmu_cmdq_batch cmds;
	int ret;

	if (smmu->smmu_id == SMMU_GPU) {
		hyp_spin_lock(&mainbus_clk_ctrl_lock);
		ret = xring_smmu_mainbus_ctrl_power(true);
		if (ret) {
			hyp_spin_unlock(&mainbus_clk_ctrl_lock);
			return ret;
		}
	}

	cmds.num = 0;
	arm_smmu_tlb_inv_build(cmd, iova, size, granule,
			       pgtable->cfg.pgsize_bitmap,
			       smmu->common.features & ARM_SMMU_FEAT_RANGE_INV,
			       smmu, __smmu_add_cmd, &cmds);

	ret = smmu_submit_batch_sync(&smmu->common, &cmds);

	if (smmu->smmu_id == SMMU_GPU) {
		xring_smmu_mainbus_ctrl_power(false);
		hyp_spin_unlock(&mainbus_clk_ctrl_lock);
	}

	return ret;
}

static void smmu_tlb_inv_range(struct kvm_hyp_iommu_domain *domain,
			       unsigned long iova, size_t size, size_t granule,
			       bool leaf)
{
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	unsigned long end = iova + size;
	struct arm_smmu_cmdq_ent cmd;
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_domain->smmu;

	cmd.tlbi.leaf = leaf;
	if (smmu_domain->type == KVM_ARM_SMMU_DOMAIN_S1) {
		cmd.opcode = CMDQ_OP_TLBI_NH_VA;
		cmd.tlbi.asid = domain->domain_id;
		cmd.tlbi.vmid = 0;
	} else {
		cmd.opcode = CMDQ_OP_TLBI_S2_IPA;
		cmd.tlbi.vmid = domain->domain_id;
	}
	/*
	 * There are no mappings at high addresses since we don't use TTB1, so
	 * no overflow possible.
	 */
	BUG_ON(end < iova);
	kvm_smmu_lock(&smmu->common);
	if (smmu->power_is_off) {
		kvm_smmu_unlock(&smmu->common);
		return;
	}
	WARN_ON(smmu_tlb_inv_range_smmu(smmu, smmu_domain->pgtable,
					&cmd, iova, size, granule));
	kvm_smmu_unlock(&smmu->common);
}

static void smmu_tlb_flush_walk(unsigned long iova, size_t size,
				size_t granule, void *cookie)
{
	smmu_tlb_inv_range(cookie, iova, size, granule, false);
}

static void smmu_tlb_add_page(struct iommu_iotlb_gather *gather,
			      unsigned long iova, size_t granule,
			      void *cookie)
{
	if (gather)
		kvm_iommu_iotlb_gather_add_page(cookie, gather, iova, granule);
	else
		smmu_tlb_inv_range(cookie, iova, granule, granule, true);
}

static const struct iommu_flush_ops smmu_tlb_ops = {
	.tlb_flush_all  = smmu_tlb_flush_all,
	.tlb_flush_walk = smmu_tlb_flush_walk,
	.tlb_add_page	= smmu_tlb_add_page,
};

static void smmu_iotlb_sync(struct kvm_hyp_iommu_domain *domain,
			    struct iommu_iotlb_gather *gather)
{
	size_t size;

	if (!gather->pgsize)
		return;
	size = gather->end - gather->start + 1;
	smmu_tlb_inv_range(domain, gather->start, size,  gather->pgsize, true);
}

static int smmu_sync_ste(struct hyp_arm_smmu_v3_device_pv *smmu, __le64 *step, u32 sid)
{
	struct arm_smmu_cmdq_ent cmd = {
		.opcode = CMDQ_OP_CFGI_STE,
		.cfgi.sid = sid,
		.cfgi.leaf = true,
	};

	if (!(smmu->common.features & ARM_SMMU_FEAT_COHERENCY))
		kvm_flush_dcache_to_poc(step, STRTAB_STE_DWORDS << 3);

	return smmu_send_cmd(smmu, &cmd);
}

static int smmu_sync_cd(struct hyp_arm_smmu_v3_device_pv *smmu, u64 *cd, u32 sid, u32 ssid)
{
	struct arm_smmu_cmdq_ent cmd = {
		.opcode = CMDQ_OP_CFGI_CD,
		.cfgi.sid	= sid,
		.cfgi.ssid	= ssid,
		.cfgi.leaf = true,
	};

	if (!(smmu->common.features & ARM_SMMU_FEAT_COHERENCY))
		kvm_flush_dcache_to_poc(cd, CTXDESC_CD_DWORDS << 3);

	return smmu_send_cmd(smmu, &cmd);
}

static int smmu_alloc_l2_strtab(struct hyp_arm_smmu_v3_device *smmu, u32 sid)
{
	struct arm_smmu_strtab_cfg *cfg = &smmu->strtab_cfg;
	struct arm_smmu_strtab_l1 *l1_desc;
	struct arm_smmu_strtab_l2 *l2table;
	u32 l1_idx = arm_smmu_strtab_l1_idx(sid);

	if (l1_idx >= cfg->l2.num_l1_ents)
		return -EINVAL;

	l1_desc = &cfg->l2.l1tab[l1_idx];
	if (l1_desc->l2ptr)
		return 0;

	l2table = kvm_iommu_donate_pages(get_order(sizeof(*l2table)), 0);
	if (!l2table)
		return -ENOMEM;

	/* Ensure the empty stream table is visible before the descriptor write */
	if (!(smmu->features & ARM_SMMU_FEAT_COHERENCY))
		kvm_flush_dcache_to_poc(l2table, sizeof(*l2table));
	wmb();
	arm_smmu_write_strtab_l1_desc(l1_desc, hyp_virt_to_phys(l2table));
	return 0;
}

static struct arm_smmu_ste *
smmu_get_ste_ptr(struct hyp_arm_smmu_v3_device *smmu, u32 sid)
{
	struct arm_smmu_strtab_cfg *cfg = &smmu->strtab_cfg;

	if (smmu->features & ARM_SMMU_FEAT_2_LVL_STRTAB) {
		u32 l1_idx = arm_smmu_strtab_l1_idx(sid);
		struct arm_smmu_strtab_l2 *l2ptr;

		if (l1_idx >= cfg->l2.num_l1_ents)
			return NULL;
		l2ptr = hyp_phys_to_virt(cfg->l2.l1tab[l1_idx].l2ptr & STRTAB_L1_DESC_L2PTR_MASK);
		/* Two-level walk */
		return &l2ptr->stes[arm_smmu_strtab_l2_idx(sid)];
	}

	if (sid >= cfg->linear.num_ents)
		return NULL;
	/* Simple linear lookup */
	return &cfg->linear.table[sid];
}

static struct arm_smmu_ste *
smmu_get_alloc_ste_ptr(struct hyp_arm_smmu_v3_device *smmu, u32 sid)
{
	if (smmu->features & ARM_SMMU_FEAT_2_LVL_STRTAB) {
		int ret = smmu_alloc_l2_strtab(smmu, sid);

		if (ret)
			return NULL;
	}
	return smmu_get_ste_ptr(smmu, sid);
}

static u64 *smmu_get_cd_ptr(u64 *cdtab, u32 ssid)
{
	/* Only linear supported for now. */
	return cdtab + ssid * CTXDESC_CD_DWORDS;
}

static u64 *smmu_alloc_cd(struct hyp_arm_smmu_v3_device *smmu, u32 pasid_bits)
{
	u64 *cd_table;
	u32 requested_order = get_order((1 << pasid_bits) *
					(CTXDESC_CD_DWORDS << 3));

	/*
	 * We support max of 64K linear tables only, this should be enough
	 * for 128 pasids
	 */
	if (WARN_ON(requested_order > 4))
		return NULL;

	cd_table = kvm_iommu_donate_pages(requested_order, 0);
	if (!cd_table)
		return NULL;
	return (u64 *)hyp_virt_to_phys(cd_table);
}

static void smmu_free_cd(u64 *cd_table, u32 pasid_bits)
{
	u32 order = get_order((1 << pasid_bits) *
			      (CTXDESC_CD_DWORDS << 3));

	kvm_iommu_reclaim_pages(cd_table, order);
}

static void smmu_flush_deferred_unuse(struct kvm_smmu_unmapped *unmapped)
{
	while (unmapped->ptr) {
		unmapped->ptr--;
		WARN_ON(iommu_pkvm_unuse_dma(unmapped->phys[unmapped->ptr],
					      unmapped->size[unmapped->ptr]));
	}
}

/*
 * This is called just before the PTE is cleared, and before any TLB invalidation.
 * So, it is not possible to decrement the page count from here as it can still
 * be accessible through DMA.
 * Doint invalidation before this defeats the point of iotlb_gather and issues
 * extra commands hurting perfromance.
 * Instead, we keep track of those pages, and unuse them once TLBs are invalidated.
 */
static void smmu_put_pages(void *cookie, u64 phys, size_t size, struct iommu_iotlb_gather *gather)
{
	struct kvm_smmu_unmapped *unmapped = smmu_this_cpu_ptr(kvm_smmu_deferred_unuse);
	struct kvm_hyp_iommu_domain *domain = cookie;

	if (unmapped->ptr == KVM_SMMU_UNMAPPED_MAX) {
		/*
		 * Invalidate TLBs then flush requests.
		 * If gather is NULL that means page table is destroyed, and no devices are
		 * attached so we ignore TLB invalidation.
		 */
		if (gather) {
			smmu_iotlb_sync(domain, gather);
			iommu_iotlb_gather_init(gather);
		}
		smmu_flush_deferred_unuse(unmapped);
	}

	if (unmapped->ptr &&
	    (unmapped->phys[unmapped->ptr - 1] + unmapped->size[unmapped->ptr - 1]) == phys) {
		unmapped->size[unmapped->ptr - 1] += size;
	} else {
		unmapped->phys[unmapped->ptr] = phys;
		unmapped->size[unmapped->ptr] = size;
		unmapped->ptr++;
	}
}

static int smmu_domain_finalise(struct hyp_arm_smmu_v3_device_pv *smmu,
				struct kvm_hyp_iommu_domain *domain)
{
	struct io_pgtable_cfg cfg;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	enum io_pgtable_fmt fmt;
	struct io_pgtable_ops *ops;

	if (smmu_domain->type == KVM_ARM_SMMU_DOMAIN_S1) {
		size_t ias = (smmu->common.features & ARM_SMMU_FEAT_VAX) ? 52 : 48;

		fmt = ARM_64_LPAE_S1;
		cfg = (struct io_pgtable_cfg) {
			.pgsize_bitmap = smmu->common.pgsize_bitmap,
			.ias = min_t(unsigned long, ias, VA_BITS),
			.oas = smmu->common.ias,
			.coherent_walk = smmu->common.features & ARM_SMMU_FEAT_COHERENCY,
			.tlb = &smmu_tlb_ops,
			.put_pages = smmu_put_pages,
		};
	} else {
		fmt = ARM_64_LPAE_S2;
		cfg = (struct io_pgtable_cfg) {
			.pgsize_bitmap = smmu->common.pgsize_bitmap,
			.ias = smmu->common.ias,
			.oas = smmu->common.oas,
			.coherent_walk = smmu->common.features & ARM_SMMU_FEAT_COHERENCY,
			.tlb = &smmu_tlb_ops,
			.put_pages = smmu_put_pages,
		};
	}

	ops = kvm_alloc_io_pgtable_ops(fmt, &cfg, domain);
	if (!ops)
		return -ENOMEM;
	smmu_domain->pgtable = io_pgtable_ops_to_pgtable(ops);
	return 0;
}

static int smmu_domain_config_s2(struct io_pgtable_cfg *cfg,
				 struct arm_smmu_ste *ste, u32 vmid)
{
	u64 ts, sl, ic, oc, sh, tg, ps;

	ps = cfg->arm_lpae_s2_cfg.vtcr.ps;
	tg = cfg->arm_lpae_s2_cfg.vtcr.tg;
	sh = cfg->arm_lpae_s2_cfg.vtcr.sh;
	oc = cfg->arm_lpae_s2_cfg.vtcr.orgn;
	ic = cfg->arm_lpae_s2_cfg.vtcr.irgn;
	sl = cfg->arm_lpae_s2_cfg.vtcr.sl;
	ts = cfg->arm_lpae_s2_cfg.vtcr.tsz;

	ste->data[0] = cpu_to_le64(STRTAB_STE_0_V |
		FIELD_PREP(STRTAB_STE_0_CFG, STRTAB_STE_0_CFG_S2_TRANS));
	ste->data[1] = cpu_to_le64(FIELD_PREP(STRTAB_STE_1_SHCFG, STRTAB_STE_1_SHCFG_INCOMING));
	ste->data[2] = cpu_to_le64(FIELD_PREP(STRTAB_STE_2_VTCR,
			FIELD_PREP(STRTAB_STE_2_VTCR_S2PS, ps) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2TG, tg) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2SH0, sh) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2OR0, oc) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2IR0, ic) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2SL0, sl) |
			FIELD_PREP(STRTAB_STE_2_VTCR_S2T0SZ, ts)) |
		 FIELD_PREP(STRTAB_STE_2_S2VMID, vmid) |
		 STRTAB_STE_2_S2AA64 | STRTAB_STE_2_S2R);
	ste->data[3] = cpu_to_le64(cfg->arm_lpae_s2_cfg.vttbr & STRTAB_STE_3_S2TTB_MASK);

	return 0;
}

static u64 *smmu_domain_config_s1_ste(struct hyp_arm_smmu_v3_device_pv *smmu,
				      u32 pasid_bits, struct arm_smmu_ste *ste)
{
	u64 *cd_table;

	cd_table = smmu_alloc_cd(&smmu->common, pasid_bits);
	if (!cd_table)
		return NULL;

	ste->data[1] = FIELD_PREP(STRTAB_STE_1_S1DSS, STRTAB_STE_1_S1DSS_SSID0) |
		FIELD_PREP(STRTAB_STE_1_S1CIR, STRTAB_STE_1_S1C_CACHE_WBRA) |
		FIELD_PREP(STRTAB_STE_1_S1COR, STRTAB_STE_1_S1C_CACHE_WBRA) |
		FIELD_PREP(STRTAB_STE_1_S1CSH, ARM_SMMU_SH_ISH);
	ste->data[0] = ((u64)cd_table & STRTAB_STE_0_S1CTXPTR_MASK) |
		FIELD_PREP(STRTAB_STE_0_CFG, STRTAB_STE_0_CFG_S1_TRANS) |
		FIELD_PREP(STRTAB_STE_0_S1CDMAX, pasid_bits) |
		FIELD_PREP(STRTAB_STE_0_S1FMT, STRTAB_STE_0_S1FMT_LINEAR) |
		STRTAB_STE_0_V;

	return cd_table;
}

/*
 * This function handles configuration for pasid and non-pasid domains
 * with the following assumptions:
 * - pasid 0 always attached first, this should be the typicall flow
 *   for the kernel where attach_dev is always called before set_dev_pasid.
 *   In that case only pasid 0 is allowed to allocate memory for the CD,
 *   and other pasids would expect to find the tabel.
 * - pasid 0 is detached last, also guaranteed from the kernel.
 */
static int smmu_domain_config_s1(struct hyp_arm_smmu_v3_device_pv *smmu,
				 struct kvm_hyp_iommu_domain *domain,
				 u32 sid, u32 pasid, u32 pasid_bits,
				 struct arm_smmu_ste *ste)
{
	struct arm_smmu_ste *dst;
	u64 val;
	u64 *cd_entry, *cd_table;
	struct io_pgtable_cfg *cfg;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;

	cfg = &smmu_domain->pgtable->cfg;
	dst = smmu_get_ste_ptr(&smmu->common, sid);
	val = dst->data[0];

	if (FIELD_GET(STRTAB_STE_0_CFG, val) == STRTAB_STE_0_CFG_S2_TRANS)
		return -EBUSY;

	if (pasid == 0) {
		/* Must be first attach after a detach. */
		if (val)
			return -EBUSY;

		cd_table = smmu_domain_config_s1_ste(smmu, pasid_bits, ste);
		if (!cd_table)
			return -ENOMEM;
	} else {
		u32 nr_entries;

		cd_table = (u64 *)(FIELD_GET(STRTAB_STE_0_S1CTXPTR_MASK, val) << 6);
		if (!cd_table)
			return -EINVAL;
		nr_entries = 1 << FIELD_GET(STRTAB_STE_0_S1CDMAX, val);
		if (pasid >= nr_entries)
			return -E2BIG;
	}

	/* Write CD. */
	cd_entry = smmu_get_cd_ptr(hyp_phys_to_virt((u64)cd_table), pasid);

	/* CD already used by another device. */
	if (cd_entry[0])
		return -EBUSY;

	cd_entry[1] = cpu_to_le64(cfg->arm_lpae_s1_cfg.ttbr & CTXDESC_CD_1_TTB0_MASK);
	cd_entry[2] = 0;
	cd_entry[3] = cpu_to_le64(cfg->arm_lpae_s1_cfg.mair);

	/* STE is live. */
	if (pasid)
		smmu_sync_cd(smmu, cd_entry, sid, pasid);
	val =  FIELD_PREP(CTXDESC_CD_0_TCR_T0SZ, cfg->arm_lpae_s1_cfg.tcr.tsz) |
	       FIELD_PREP(CTXDESC_CD_0_TCR_TG0, cfg->arm_lpae_s1_cfg.tcr.tg) |
	       FIELD_PREP(CTXDESC_CD_0_TCR_IRGN0, cfg->arm_lpae_s1_cfg.tcr.irgn) |
	       FIELD_PREP(CTXDESC_CD_0_TCR_ORGN0, cfg->arm_lpae_s1_cfg.tcr.orgn) |
	       FIELD_PREP(CTXDESC_CD_0_TCR_SH0, cfg->arm_lpae_s1_cfg.tcr.sh) |
	       FIELD_PREP(CTXDESC_CD_0_TCR_IPS, cfg->arm_lpae_s1_cfg.tcr.ips) |
	       CTXDESC_CD_0_TCR_EPD1 | CTXDESC_CD_0_AA64 |
	       CTXDESC_CD_0_R | CTXDESC_CD_0_A |
	       CTXDESC_CD_0_ASET |
	       FIELD_PREP(CTXDESC_CD_0_ASID, domain->domain_id) |
	       CTXDESC_CD_0_V;
	WRITE_ONCE(cd_entry[0], cpu_to_le64(val));
	/* STE is live. */
	if (pasid)
		smmu_sync_cd(smmu, cd_entry, sid, pasid);
	return 0;
}

static int smmu_detach_dev(pkvm_handle_t iommu, struct kvm_hyp_iommu_domain *domain,
			   u32 sid, u32 pasid)
{
	struct arm_smmu_ste *dst;
	int i, ret;
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_id_to_ptr(iommu);
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	u32 pasid_bits = 0;
	u64 *cd_table = NULL, *cd;
	u32 domain_id, ste_cfg;

	if (!smmu)
		return -ENODEV;

	kvm_smmu_lock(&smmu->common);
	dst = smmu_get_ste_ptr(&smmu->common, sid);
	if (!dst) {
		ret = -ENODEV;
		goto out_unlock;
	}

	ste_cfg = FIELD_GET(STRTAB_STE_0_CFG, le64_to_cpu(dst->data[0]));
	/*
	 * For stage-1:
	 * - The kernel has to detach pasid = 0 the last.
	 * - This will free the CD.
	 */
	if (smmu_domain->type == KVM_ARM_SMMU_DOMAIN_S1) {
		if (ste_cfg != STRTAB_STE_0_CFG_S1_TRANS) {
			ret = -EACCES;
			goto out_unlock;
		}
		pasid_bits = FIELD_GET(STRTAB_STE_0_S1CDMAX, le64_to_cpu(dst->data[0]));
		if (pasid >= (1 << pasid_bits)) {
			ret = -E2BIG;
			goto out_unlock;
		}
		cd_table = (u64 *)(le64_to_cpu(dst->data[0]) & STRTAB_STE_0_S1CTXPTR_MASK);
		if (WARN_ON(!cd_table)) {
			ret = -ENODEV;
			goto out_unlock;
		}

		cd_table = hyp_phys_to_virt((phys_addr_t)cd_table);
		if (pasid == 0) {
			int j;

			/* Ensure other pasids are detached. */
			for (j = 1 ; j < (1 << pasid_bits) ; ++j) {
				cd = smmu_get_cd_ptr(cd_table, j);
				if (le64_to_cpu(cd[0]) & CTXDESC_CD_0_V) {
					ret = -EINVAL;
					goto out_unlock;
				}
			}

			cd = smmu_get_cd_ptr(cd_table, 0);
			domain_id = FIELD_GET(CTXDESC_CD_0_ASID, le64_to_cpu(cd[0]));
			if (domain->domain_id != domain_id) {
				ret = -EACCES;
				goto out_unlock;
			}
		} else {
			cd = smmu_get_cd_ptr(cd_table, pasid);
			if (!(le64_to_cpu(cd[0]) & CTXDESC_CD_0_V)) {
				/* The device is not actually attached! */
				ret = -ENOENT;
				goto out_unlock;
			}
			domain_id = FIELD_GET(CTXDESC_CD_0_ASID, le64_to_cpu(cd[0]));
			if (domain->domain_id != domain_id) {
				ret = -EACCES;
				goto out_unlock;
			}
			cd[0] = 0;
			smmu_sync_cd(smmu, cd, sid, pasid);
			cd[1] = 0;
			cd[2] = 0;
			cd[3] = 0;
			ret = smmu_sync_cd(smmu, cd, sid, pasid);
			goto out_unlock;
		}
	} else {
		domain_id = FIELD_GET(STRTAB_STE_2_S2VMID, le64_to_cpu(dst->data[2]));
		if ((ste_cfg != STRTAB_STE_0_CFG_S2_TRANS) ||
		    domain->domain_id != domain_id) {
			ret = -EACCES;
			goto out_unlock;
		}
	}
	/* For stage-2 and pasid = 0 */
	dst->data[0] = 0;
	ret = smmu_sync_ste(smmu, dst->data, sid);
	if (ret)
		goto out_unlock;
	for (i = 1; i < STRTAB_STE_DWORDS; i++)
		dst->data[i] = 0;

	ret = smmu_sync_ste(smmu, dst->data, sid);

	/* Free CD table as it was cleared. */
	if (cd_table)
		smmu_free_cd(cd_table, pasid_bits);
out_unlock:
	kvm_smmu_unlock(&smmu->common);
	return ret;
}

static int smmu_attach_dev(pkvm_handle_t iommu, struct kvm_hyp_iommu_domain *domain,
			   u32 sid, u32 pasid, u32 pasid_bits, unsigned long flags)
{
	int i;
	int ret;
	struct arm_smmu_ste *dst;
	struct arm_smmu_ste ste = {};
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_id_to_ptr(iommu);
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;

	if (!smmu)
		return -ENODEV;
	if (smmu_domain->smmu != smmu)
		return -EBUSY;

	kvm_smmu_lock(&smmu->common);
	dst = smmu_get_alloc_ste_ptr(&smmu->common, sid);
	if (!dst) {
		ret = -ENOMEM;
		goto out_unlock;
	}

	if (smmu_domain->type == KVM_ARM_SMMU_DOMAIN_S1) {
		/*
		 * Allocate and config CD, and update CD if possible.
		 */
		pasid_bits = min(pasid_bits, smmu->ssid_bits);
		ret = smmu_domain_config_s1(smmu, domain, sid, pasid,
					    pasid_bits, &ste);
	} else {
		/* Device already attached or pasid for s2. */
		if (dst->data[0] || pasid) {
			ret = -EBUSY;
			goto out_unlock;
		}
		ret = smmu_domain_config_s2(&smmu_domain->pgtable->cfg, &ste, domain->domain_id);
	}
	/* We don't update STEs for pasid domains. */
	if (ret || pasid)
		goto out_unlock;

	/*
	 * The SMMU may cache a disabled STE.
	 * Initialize all fields, sync, then enable it.
	 */
	for (i = 1; i < STRTAB_STE_DWORDS; i++)
		dst->data[i] = ste.data[i];

	ret = smmu_sync_ste(smmu, dst->data, sid);
	if (ret)
		goto out_unlock;

	WRITE_ONCE(dst->data[0], ste.data[0]);
	ret = smmu_sync_ste(smmu, dst->data, sid);
	WARN_ON(ret);

out_unlock:
	kvm_smmu_unlock(&smmu->common);
	return ret;
}

static int smmu_set_identity(pkvm_handle_t iommu, pkvm_handle_t sid,
				bool on, unsigned long flags)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_id_to_ptr(iommu);
	struct arm_smmu_ste *dst;
	struct arm_smmu_ste ste = {};
	int ret, i;

	if (!smmu)
		return -ENODEV;

	kvm_smmu_lock(&smmu->common);
	dst = smmu_get_alloc_ste_ptr(&smmu->common, sid);
	if (!dst) {
		ret = -ENOMEM;
		goto out_unlock;
	}

	if (on) {
		if (dst->data[0]) {
			ret = -EBUSY;
			goto out_unlock;
		}

		ret = smmu_domain_config_s2(&idmap_pgtable->cfg, &ste, 0);
		if (ret)
			goto out_unlock;

		for (i = 1; i < STRTAB_STE_DWORDS; i++)
			dst->data[i] = ste.data[i];

		ret = smmu_sync_ste(smmu, dst->data, sid);
		if (ret)
			goto out_unlock;

		WRITE_ONCE(dst->data[0], ste.data[0]);
		/* Max number of SIDs is 32 bits, so no overflow. */
		smmu->idmap_ref++;
	} else {
		if (le64_to_cpu(dst->data[0]) != (STRTAB_STE_0_V |
			FIELD_PREP(STRTAB_STE_0_CFG, STRTAB_STE_0_CFG_S2_TRANS)))
			return -EINVAL;
		if (FIELD_GET(STRTAB_STE_2_S2VMID, le64_to_cpu(dst->data[2])))
			return -EINVAL;

		dst->data[0] = 0;
		ret = smmu_sync_ste(smmu, dst->data, sid);
		if (ret)
			goto out_unlock;
		for (i = 1; i < STRTAB_STE_DWORDS; i++)
			dst->data[i] = 0;
		smmu->idmap_ref--;
	}

	ret = smmu_sync_ste(smmu, dst->data, sid);
	WARN_ON(ret);
out_unlock:
	kvm_smmu_unlock(&smmu->common);
	return ret;

}

static int smmu_dev_block_dma(pkvm_handle_t iommu, u32 sid, bool is_host2guest)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_id_to_ptr(iommu);
	static struct arm_smmu_ste *dst;
	int ret = 0;


	if (!smmu)
		return -ENODEV;

	kvm_smmu_lock(&smmu->common);
	dst = smmu_get_ste_ptr(&smmu->common, sid);

	/*
	 * VFIO will attach the device to a blocking domain, this will make the
	 * kernel driver detach the device which should be have zeroed STE.
	 * So, if this is not the current state of the device, something
	 * went wrong.
	 * For guests, we need to do more as guests might not exit cleanly
	 * and the device might be translating, so we have to actually block
	 * the device and clean the STE/CD.
	 */
	if (dst->data[0]) {
		if (is_host2guest) {
			ret = -EINVAL;
		} else {
			int i = 0;
			u32 cfg = FIELD_GET(STRTAB_STE_0_CFG, le64_to_cpu(dst->data[0]));

			if (cfg == STRTAB_STE_0_CFG_S1_TRANS) {
				size_t nr_entries, cd_sz;
				u64 *cd_table;

				cd_table = hyp_phys_to_virt(le64_to_cpu(dst->data[0]) & STRTAB_STE_0_S1CTXPTR_MASK);
				nr_entries = 1 << FIELD_GET(STRTAB_STE_0_S1CDMAX, le64_to_cpu(dst->data[0]));
				cd_sz = (1 << nr_entries) * (CTXDESC_CD_DWORDS << 3);
				kvm_iommu_reclaim_pages(cd_table, get_order(cd_sz));
			}

			for (i = 0; i < STRTAB_STE_DWORDS; i++)
				dst->data[i] = 0;
			ret = smmu_sync_ste(smmu, dst->data, sid);
		}
	}

	kvm_smmu_unlock(&smmu->common);
	return ret;
}

static int smmu_map_pages(struct kvm_hyp_iommu_domain *domain, unsigned long iova,
			  phys_addr_t paddr, size_t pgsize,
			  size_t pgcount, int prot, size_t *total_mapped)
{
	size_t mapped;
	size_t granule;
	int ret = 0;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	struct io_pgtable *pgtable = smmu_domain->pgtable;
	size_t size = pgsize * pgcount;

	if (!pgtable)
		return -EINVAL;

	granule = 1UL << __ffs(smmu_domain->pgtable->cfg.pgsize_bitmap);
	if (!IS_ALIGNED(iova | paddr | pgsize, granule))
		return -EINVAL;

	ret = iommu_pkvm_use_dma(paddr, size);
	if (ret)
		return ret;

	hyp_spin_lock(&smmu_domain->pgt_lock);

	while (pgcount) {
		mapped = 0;
		ret = pgtable->ops.map_pages(&pgtable->ops, iova, paddr,
					     pgsize, pgcount, prot, 0, &mapped);
		pgcount -= mapped / pgsize;
		*total_mapped += mapped;
		iova += mapped;
		paddr += mapped;
		if (ret)
			break;
	}

	hyp_spin_unlock(&smmu_domain->pgt_lock);
	if (*total_mapped != size)
		WARN_ON(iommu_pkvm_unuse_dma(paddr, size - *total_mapped));

	return ret;
}

static size_t smmu_unmap_pages(struct kvm_hyp_iommu_domain *domain, unsigned long iova,
			       size_t pgsize, size_t pgcount, struct iommu_iotlb_gather *gather)
{
	size_t granule, unmapped, total_unmapped = 0;
	size_t size = pgsize * pgcount;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	struct io_pgtable *pgtable = smmu_domain->pgtable;

	if (!pgtable)
		return 0;

	granule = 1UL << __ffs(smmu_domain->pgtable->cfg.pgsize_bitmap);
	if (!IS_ALIGNED(iova | pgsize, granule))
		return 0;

	hyp_spin_lock(&smmu_domain->pgt_lock);
	while (total_unmapped < size) {
		unmapped = pgtable->ops.unmap_pages(&pgtable->ops, iova, pgsize,
						    pgcount, gather);
		if (!unmapped)
			break;
		iova += unmapped;
		total_unmapped += unmapped;
		pgcount -= unmapped / pgsize;
	}
	hyp_spin_unlock(&smmu_domain->pgt_lock);
	smmu_flush_deferred_unuse(smmu_this_cpu_ptr(kvm_smmu_deferred_unuse));
	return total_unmapped;
}

static phys_addr_t smmu_iova_to_phys(struct kvm_hyp_iommu_domain *domain,
				     unsigned long iova)
{
	phys_addr_t paddr;
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;
	struct io_pgtable *pgtable = smmu_domain->pgtable;

	if (!pgtable)
		return -EINVAL;

	hyp_spin_lock(&smmu_domain->pgt_lock);
	paddr = pgtable->ops.iova_to_phys(&pgtable->ops, iova);
	hyp_spin_unlock(&smmu_domain->pgt_lock);

	return paddr;
}

static void smmu_free_domain(struct kvm_hyp_iommu_domain *domain)
{
	struct hyp_arm_smmu_v3_domain *smmu_domain = domain->priv;

	if (smmu_domain->pgtable)
		kvm_arm_io_pgtable_free(smmu_domain->pgtable);

	smmu_flush_deferred_unuse(smmu_this_cpu_ptr(kvm_smmu_deferred_unuse));
	hyp_free(smmu_domain);
}

/*
 * alloc_domain will only allocate the page table and add the IOMMU to domain
 * tracking.
 * However, it doesn't interact with the STE, that is left for attach_dev.
 */
static int smmu_alloc_domain(pkvm_handle_t iommu,
			     struct kvm_hyp_iommu_domain *domain, int type)
{
	struct hyp_arm_smmu_v3_domain *smmu_domain;
	struct hyp_arm_smmu_v3_device_pv *smmu = smmu_id_to_ptr(iommu);
	int ret;

	/* domain 0 not used and ID reserved for HOSTVM vmid. */
	/* domain 1 not used and ID reserved for DRM vmid. */
	/* domain 2 not used and ID reserved for TEE vmid. */
	if (domain->domain_id <= 2)
		return -EPERM;

	if (!smmu)
		return -ENODEV;

	if (type >= KVM_ARM_SMMU_DOMAIN_MAX)
		return -EINVAL;

	smmu_domain = hyp_alloc(sizeof(*smmu_domain));
	if (!smmu_domain) {
		kvm_iommu_request_hyp_alloc();
		return -ENOMEM;
	}

	smmu_domain->domain = domain;
	smmu_domain->type = type;
	smmu_domain->smmu = smmu;
	hyp_spin_lock_init(&smmu_domain->pgt_lock);
	domain->priv = (void *)smmu_domain;

	/* No lock needed, alloc_domain is locked from core code. */
	ret = smmu_domain_finalise(smmu, domain);
	if (ret)
		goto out_free_domain;
	return 0;

out_free_domain:
	hyp_free(smmu_domain);
	return ret;
}

static bool smmu_dabt_handler(struct user_pt_regs *regs, u64 esr, u64 addr)
{
	struct hyp_arm_smmu_v3_device_pv *smmu;

	for_each_smmu(smmu) {
		if (addr < smmu->common.mmio_addr ||
		    addr >= smmu->common.mmio_addr + smmu->common.mmio_size)
			continue;
		hyp_puts("Pkvm smmu error: SMMU DABT should not entered, something wrong?");
		hyp_putx64(esr);
		hyp_putx64(addr);
	}
	return false;
}

static int smmu_init_strtab(struct hyp_arm_smmu_v3_device *smmu)
{
	size_t strtab_size;
	u64 strtab_base;
	struct arm_smmu_strtab_cfg *cfg = &smmu->strtab_cfg;
	enum kvm_pgtable_prot prot = PAGE_HYP;
	int ret;

	if (!(smmu->features & ARM_SMMU_FEAT_COHERENCY))
		prot |= KVM_PGTABLE_PROT_NORMAL_NC;

	if (smmu->features & ARM_SMMU_FEAT_2_LVL_STRTAB) {
		strtab_size = PAGE_ALIGN(cfg->l2.num_l1_ents * sizeof(struct arm_smmu_strtab_l1));
		strtab_base = (u64)cfg->l2.l1_dma;
		cfg->l2.l1tab = hyp_phys_to_virt(strtab_base);
	} else {
		strtab_size = PAGE_ALIGN(cfg->linear.num_ents * sizeof(struct arm_smmu_ste));
		strtab_base = (u64)cfg->linear.ste_dma;
		cfg->linear.table = hyp_phys_to_virt(strtab_base);
	}

	ret = ___pkvm_host_donate_hyp_prot(hyp_phys_to_pfn(strtab_base),
				       strtab_size >> PAGE_SHIFT, false, prot);
	if (ret)
		return ret;

	if (smmu->features & ARM_SMMU_FEAT_2_LVL_STRTAB)
		memset(cfg->l2.l1tab, 0, strtab_size);
	else
		memset(cfg->linear.table, 0, strtab_size);

	return 0;
}

static int smmu_init_cmdq(struct hyp_arm_smmu_v3_device *smmu)
{
	size_t cmdq_size;
	int ret;
	enum kvm_pgtable_prot prot = PAGE_HYP;

	cmdq_size = (1 << (smmu->cmdq.llq.max_n_shift)) *
		     CMDQ_ENT_DWORDS * 8;

	if (!(smmu->features & ARM_SMMU_FEAT_COHERENCY))
		prot |= KVM_PGTABLE_PROT_NORMAL_NC;

	ret = ___pkvm_host_donate_hyp_prot(smmu->cmdq.base_dma >> PAGE_SHIFT,
				      PAGE_ALIGN(cmdq_size) >> PAGE_SHIFT, false, prot);
	if (ret)
		return ret;

	smmu->cmdq.base = hyp_phys_to_virt(smmu->cmdq.base_dma);
	smmu->cmdq.prod_reg = smmu->base + ARM_SMMU_CMDQ_PROD;
	smmu->cmdq.cons_reg = smmu->base + ARM_SMMU_CMDQ_CONS;
	memset(smmu->cmdq.base, 0, cmdq_size);

	return 0;
}

static int smmu_setup_irqs(struct hyp_arm_smmu_v3_device *smmu)
{
	int ret = 0;
	u32 irqen_flags = IRQ_CTRL_EVTQ_IRQEN | IRQ_CTRL_GERROR_IRQEN;

	/* Disable IRQs first */
	ret = smmu_write_reg_sync(smmu, 0, ARM_SMMU_IRQ_CTRL,
				      ARM_SMMU_IRQ_CTRLACK);
	if (ret) {
		hyp_puts("Pkvm smmu error: failed to disable irqs");
		return ret;
	}

	if (smmu->features & ARM_SMMU_FEAT_PRI)
		irqen_flags |= IRQ_CTRL_PRIQ_IRQEN;

	/* Enable interrupt generation on the SMMU */
	ret = smmu_write_reg_sync(smmu, irqen_flags,
				      ARM_SMMU_IRQ_CTRL, ARM_SMMU_IRQ_CTRLACK);
	if (ret)
		hyp_puts("Pkvm smmu error: failed to enable irqs");

	return 0;
}

static int smmu_update_gbpa(struct hyp_arm_smmu_v3_device *smmu, u32 set, u32 clr)
{
	u32 val;

	val = readl_relaxed(smmu->base + ARM_SMMU_GBPA);
	if (val & GBPA_UPDATE)
		return -EBUSY;

	val &= ~clr;
	val |= set;
	writel_relaxed(val, smmu->base + ARM_SMMU_GBPA);
	return smmu_wait(false, (readl_relaxed(smmu->base + ARM_SMMU_GBPA) & GBPA_UPDATE) == 0);
}

static int smmu_disable_device(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	int ret;

	ret = smmu_write_cr0(&smmu->common, 0);
	if (ret)
		hyp_puts("Pkvm smmu error: failed to disable device");
	return ret;
}

static void arm_smmu_write_strtab_hyp(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	struct arm_smmu_strtab_cfg *cfg = &smmu->common.strtab_cfg;
	dma_addr_t dma;
	u32 reg;

	if (smmu->common.features & ARM_SMMU_FEAT_2_LVL_STRTAB) {
		reg = FIELD_PREP(STRTAB_BASE_CFG_FMT,
				 STRTAB_BASE_CFG_FMT_2LVL) |
		      FIELD_PREP(STRTAB_BASE_CFG_LOG2SIZE,
				 ilog2(cfg->l2.num_l1_ents) + STRTAB_SPLIT) |
		      FIELD_PREP(STRTAB_BASE_CFG_SPLIT, STRTAB_SPLIT);
		dma = cfg->l2.l1_dma;
	} else {
		reg = FIELD_PREP(STRTAB_BASE_CFG_FMT,
				 STRTAB_BASE_CFG_FMT_LINEAR) |
		      FIELD_PREP(STRTAB_BASE_CFG_LOG2SIZE, smmu->sid_bits);
		dma = cfg->linear.ste_dma;
	}
	writeq_relaxed((dma & STRTAB_BASE_ADDR_MASK) | STRTAB_BASE_RA,
		       smmu->common.base + ARM_SMMU_STRTAB_BASE);
	writel_relaxed(reg, smmu->common.base + ARM_SMMU_STRTAB_BASE_CFG);
}

static int smmu_reset_device(struct hyp_arm_smmu_v3_device_pv *smmu,
			bool bypass, bool disable_bypass)
{
	int ret;
	u32 enables;
	u64 val;
	unsigned long page1_off = (smmu->host_base == smmu->host_page1) ? 0 : SZ_64K;
	struct arm_smmu_cmdq_ent cfgi_cmd = {
		.opcode = CMDQ_OP_CFGI_ALL,
	};
	struct arm_smmu_cmdq_ent tlbi_hyp_cmd = {
			.opcode = CMDQ_OP_TLBI_EL2_ALL,
	};
	struct arm_smmu_cmdq_ent tlbi_cmd = {
		.opcode = CMDQ_OP_TLBI_NSNH_ALL,
	};

	/* Clear CR0 and sync (disables SMMU and queue processing) */
	val = readl_relaxed(smmu->common.base + ARM_SMMU_CR0);
	if (val & CR0_SMMUEN) {
		hyp_puts("Pkvm smmu error: smmu currently enabled! Resetting...");
		smmu_update_gbpa(&smmu->common, GBPA_ABORT, 0);
	}

	ret = smmu_disable_device(smmu);
	if (ret)
		return ret;

	/* CR1 (table and queue memory attributes) */
	val = FIELD_PREP(CR1_TABLE_SH, ARM_SMMU_SH_ISH) |
	      FIELD_PREP(CR1_TABLE_OC, CR1_CACHE_WB) |
	      FIELD_PREP(CR1_TABLE_IC, CR1_CACHE_WB) |
	      FIELD_PREP(CR1_QUEUE_SH, ARM_SMMU_SH_ISH) |
	      FIELD_PREP(CR1_QUEUE_OC, CR1_CACHE_WB) |
	      FIELD_PREP(CR1_QUEUE_IC, CR1_CACHE_WB);
	writel_relaxed(val, smmu->common.base + ARM_SMMU_CR1);

	/* CR2 (random crap) */
	val = CR2_PTM | CR2_RECINVSID;
	if (smmu->common.features & ARM_SMMU_FEAT_E2H)
		val |= CR2_E2H;
	writel_relaxed(val, smmu->common.base + ARM_SMMU_CR2);

	/* Stream table */
	arm_smmu_write_strtab_hyp(smmu);

	/* Command queue */
	writeq_relaxed(smmu->common.cmdq.q_base, smmu->common.base + ARM_SMMU_CMDQ_BASE);
	writel_relaxed(smmu->common.cmdq.llq.prod, smmu->common.base + ARM_SMMU_CMDQ_PROD);
	writel_relaxed(smmu->common.cmdq.llq.cons, smmu->common.base + ARM_SMMU_CMDQ_CONS);

	enables = CR0_CMDQEN;
	ret = smmu_write_cr0(&smmu->common, enables);
	if (ret)
		return ret;

	ret = smmu_add_cmd(&smmu->common, &cfgi_cmd);
	if (ret)
		goto err_disable_cmdq;


	if (smmu->common.features & ARM_SMMU_FEAT_HYP) {
		ret = smmu_add_cmd(&smmu->common, &tlbi_hyp_cmd);
		if (ret)
			goto err_disable_cmdq;
	}

	ret = smmu_add_cmd(&smmu->common, &tlbi_cmd);
	if (ret)
		goto err_disable_cmdq;

	ret = smmu_sync_cmd(&smmu->common);
	if (ret)
		goto err_disable_cmdq;

	/* Event queue */
	writeq_relaxed(smmu->evtq.q_base, smmu->common.base + ARM_SMMU_EVTQ_BASE);
	writel_relaxed(smmu->evtq.llq.prod, smmu->common.base + page1_off + ARM_SMMU_EVTQ_PROD);
	writel_relaxed(smmu->evtq.llq.cons, smmu->common.base + page1_off + ARM_SMMU_EVTQ_CONS);

	enables |= CR0_EVTQEN;
	ret = smmu_write_cr0(&smmu->common, enables);
	if (ret)
		return ret;

	/* PRI queue */
	if (smmu->common.features & ARM_SMMU_FEAT_PRI) {
		writeq_relaxed(smmu->priq.q_base,
				smmu->common.base + ARM_SMMU_PRIQ_BASE);
		writel_relaxed(smmu->priq.llq.prod,
				smmu->common.base + page1_off + ARM_SMMU_PRIQ_PROD);
		writel_relaxed(smmu->priq.llq.cons,
				smmu->common.base + page1_off + ARM_SMMU_PRIQ_CONS);

		enables |= CR0_PRIQEN;
		ret = smmu_write_cr0(&smmu->common, enables);
		if (ret)
			return ret;
	}

	if (smmu->common.features & ARM_SMMU_FEAT_ATS) {
		enables |= CR0_ATSCHK;
		ret = smmu_write_cr0(&smmu->common, enables);
		if (ret)
			return ret;
	}

	ret = smmu_setup_irqs(&smmu->common);
	if (ret)
		return ret;

	/* Enable the SMMU interface, or ensure bypass */
	if (!bypass && disable_bypass)
		enables |= CR0_SMMUEN;
	else {
		ret = smmu_update_gbpa(&smmu->common, 0, GBPA_ABORT);
		if (ret)
			return ret;
	}

	/* Enable translation */
	return smmu_write_cr0(&smmu->common, enables);

err_disable_cmdq:
	return smmu_write_cr0(&smmu->common, 0);
}

static int smmu_init_device(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	int i, ret;
	size_t nr_pages;

	if (!PAGE_ALIGNED(smmu->common.mmio_addr | smmu->common.mmio_size))
		return -EINVAL;

	nr_pages = smmu->common.mmio_size >> PAGE_SHIFT;
	for (i = 0 ; i < nr_pages ; ++i) {
		u64 pfn = (smmu->common.mmio_addr >> PAGE_SHIFT) + i;

		/*
		 * This should never happen, so it's fine to be strict to avoid
		 * complicated error handling.
		 */
		WARN_ON(___pkvm_host_donate_hyp(pfn, 1, true));
	}
	smmu->common.base = hyp_phys_to_virt(smmu->common.mmio_addr);

	ret = smmu_init_cmdq(&smmu->common);
	if (ret)
		return ret;

	ret = smmu_init_strtab(&smmu->common);
	if (ret)
		return ret;

	smmu->idmap_ref++;
	smmu->power_is_off = true;

	if (smmu->smmu_id == SMMU_GPU) {
		ret = smmu_create_mainbus_mapping();
		if (ret)
			return ret;
		hyp_spin_lock_init(&mainbus_clk_ctrl_lock);
	}

	return 0;
}

static void smmu_tlb_flush_all_vm(int vmid)
{
	struct hyp_arm_smmu_v3_device_pv *smmu;
	struct arm_smmu_cmdq_ent cmd = {
		.opcode = CMDQ_OP_TLBI_S12_VMALL,
		.tlbi.vmid = vmid,
	};

	if (vmid < VM_HOST || vmid > VM_TEE)
		return;

	for_each_smmu(smmu) {
		if (!xring_hyp_smmu_vms->vms[vmid].sid_num[smmu->smmu_id])
			continue;

		kvm_smmu_lock(&smmu->common);
		if (smmu->power_is_off) {
			kvm_smmu_unlock(&smmu->common);
			continue;
		}
		if (smmu_send_cmd(smmu, &cmd)) {
			hyp_puts("issue flush all cmd failed!");
			hyp_putx64((u64)vmid);
			hyp_putx64((u64)smmu->smmu_id);
		}
		kvm_smmu_unlock(&smmu->common);
	}
}

static size_t smmu_pgsize_idmap(size_t size, u64 paddr, size_t pgsize_bitmap)
{
	size_t pgsizes;

	/* Remove page sizes that are larger than the current size */
	pgsizes = pgsize_bitmap & GENMASK_ULL(__fls(size), 0);

	/* Remove page sizes that the address is not aligned to. */
	if (likely(paddr))
		pgsizes &= GENMASK_ULL(__ffs(paddr), 0);

	WARN_ON(!pgsizes);

	/* Return the larget page size that fits. */
	return BIT(__fls(pgsizes));
}

static int smmu_drm_stage2_idmap_rdonly(phys_addr_t start, phys_addr_t end, int prot)
{
	size_t size = end - start;
	size_t pgsize, pgcount;
	size_t mapped, unmapped;
	int ret;
	struct io_pgtable *pgtable = drm_idmap_pgtable;

	end = min(end, BIT(pgtable->cfg.oas));
	if (start >= end)
		return 0;

	hyp_spin_lock(&drm_pgt_lock);
	if (prot) {
		prot &= ~IOMMU_WRITE;
		if (!(prot & IOMMU_MMIO))
			prot |= IOMMU_CACHE;

		while (size) {
			mapped = 0;
			pgsize = smmu_pgsize_idmap(size, start, pgtable->cfg.pgsize_bitmap);
			pgcount = size / pgsize;
			ret = pgtable->ops.map_pages(&pgtable->ops, start, start,
						     pgsize, pgcount, prot, 0, &mapped);
			if (!mapped || ret) {
				hyp_spin_unlock(&drm_pgt_lock);
				return 0;
			}

			size -= mapped;
			start += mapped;
		}
	} else {
		while (size) {
			pgsize = smmu_pgsize_idmap(size, start, pgtable->cfg.pgsize_bitmap);
			pgcount = size / pgsize;
			unmapped = pgtable->ops.unmap_pages(&pgtable->ops, start,
							    pgsize, pgcount, NULL);
			if (!unmapped)
				break;

			size -= unmapped;
			start += unmapped;
		}
		smmu_tlb_flush_all_vm(VM_DRM);
		/* Some memory were not unmapped. */
		if (WARN_ON(size)) {
			hyp_spin_unlock(&drm_pgt_lock);
			return -EINVAL;
		}
	}
	hyp_spin_unlock(&drm_pgt_lock);
	return 0;
}

static int smmu_host_stage2_idmap(phys_addr_t start, phys_addr_t end, int prot)
{
	size_t size = end - start;
	size_t pgsize, pgcount;
	size_t mapped, unmapped;
	int ret;
	struct io_pgtable *pgtable = idmap_pgtable;

	// protected master can access normal memory with rdonly for gpu/npu.
	ret = smmu_drm_stage2_idmap_rdonly(start, end, prot);
	if (ret) {
		hyp_puts("Pkvm smmu error: drm idmap rdonly fail");
		return ret;
	}

	end = min(end, BIT(pgtable->cfg.oas));
	if (start >= end)
		return 0;

	hyp_spin_lock(&host_pgt_lock);
	if (prot) {
		if (!(prot & IOMMU_MMIO))
			prot |= IOMMU_CACHE;

		while (size) {
			mapped = 0;
			pgsize = smmu_pgsize_idmap(size, start, pgtable->cfg.pgsize_bitmap);
			pgcount = size / pgsize;
			ret = pgtable->ops.map_pages(&pgtable->ops, start, start,
						     pgsize, pgcount, prot, 0, &mapped);
			/*
			 * Failing to map isn't compromising security. Make sure we don't crash for
			 * that.
			 */
			if (ret || !mapped) {
				hyp_spin_unlock(&host_pgt_lock);
				return 0;
			}

			size -= mapped;
			start += mapped;
		}
	} else {
		while (size) {
			pgsize = smmu_pgsize_idmap(size, start, pgtable->cfg.pgsize_bitmap);
			pgcount = size / pgsize;
			unmapped = pgtable->ops.unmap_pages(&pgtable->ops, start,
							    pgsize, pgcount, NULL);
			if (!unmapped)
				break;

			size -= unmapped;
			start += unmapped;
		}
		smmu_tlb_flush_all_vm(VM_HOST);
		/* Some memory were not unmapped. */
		if (WARN_ON(size)) {
			hyp_spin_unlock(&host_pgt_lock);
			return -EINVAL;
		}
	}
	hyp_spin_unlock(&host_pgt_lock);
	return 0;
}

static void smmu_tlb_inv_range_idmap(unsigned long iova, size_t size, size_t granule,
				     bool leaf)
{
	struct hyp_arm_smmu_v3_device_pv *smmu;
	struct arm_smmu_cmdq_ent cmd = {
		.opcode = CMDQ_OP_TLBI_S2_IPA,
		.tlbi = {
			.leaf = leaf,
			.vmid = 0,
		},
	};

	for_each_smmu(smmu) {
		kvm_smmu_lock(&smmu->common);
		if (!smmu->idmap_ref || smmu->power_is_off) {
			kvm_smmu_unlock(&smmu->common);
			continue;
		}
		if (smmu_tlb_inv_range_smmu(smmu, idmap_pgtable,
					&cmd, iova, size, granule)) {
			hyp_puts("issue inv range cmd failed!");
			hyp_putx64((u64)smmu->smmu_id);
			hyp_putx64((u64)iova);
			hyp_putx64((u64)size);
		}
		kvm_smmu_unlock(&smmu->common);
	}
}

static void smmu_idmap_tlb_flush_walk(unsigned long iova, size_t size,
				      size_t granule, void *cookie)
{
	smmu_tlb_inv_range_idmap(iova, size, granule, false);
}

static void smmu_idmap_tlb_add_page(struct iommu_iotlb_gather *gather,
				    unsigned long iova, size_t granule,
				    void *cookie)
{
	smmu_tlb_inv_range_idmap(iova, granule, granule, true);
}

static const struct iommu_flush_ops smmu_idmap_tlb_ops = {
	.tlb_flush_walk = smmu_idmap_tlb_flush_walk,
	.tlb_add_page	= smmu_idmap_tlb_add_page,
};

static int smmu_init_idmap(int vmid)
{
	/* Default values overridden based on SMMUs common features. */
	struct io_pgtable_cfg cfg = (struct io_pgtable_cfg) {
		.pgsize_bitmap = -1,
		.ias = 48,
		.oas = 48,
		.coherent_walk = true,
		.quirks = IO_PGTABLE_QUIRK_NO_WARN | IO_PGTABLE_QUIRK_IDMAP,
	};
	struct hyp_arm_smmu_v3_device_pv *smmu;
	struct io_pgtable_ops *ops;

	for_each_smmu(smmu) {
		cfg.ias = min(cfg.ias, smmu->common.ias);
		cfg.oas = min(cfg.oas, smmu->common.oas);
		cfg.pgsize_bitmap &= smmu->common.pgsize_bitmap;
		cfg.coherent_walk &= !!(smmu->common.features & ARM_SMMU_FEAT_COHERENCY);
	}

	/* At least PAGE_SIZE must be supported by all SMMUs*/
	if ((cfg.pgsize_bitmap & PAGE_SIZE) == 0)
		return -EINVAL;

	ops = kvm_alloc_io_pgtable_ops(ARM_64_LPAE_S2, &cfg, NULL);
	if (!ops)
		return -ENOMEM;

	switch (vmid) {
	case VM_HOST:
		hyp_spin_lock_init(&host_pgt_lock);
		idmap_pgtable = io_pgtable_ops_to_pgtable(ops);
		break;
	case VM_DRM:
		hyp_spin_lock_init(&drm_pgt_lock);
		drm_idmap_pgtable = io_pgtable_ops_to_pgtable(ops);
		break;
	case VM_TEE:
		hyp_spin_lock_init(&tee_pgt_lock);
		tee_idmap_pgtable = io_pgtable_ops_to_pgtable(ops);
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

static int smmu_init(pkvm_handle_t drv_id)
{
	int ret;
	struct hyp_arm_smmu_v3_device_pv *smmu;
	size_t smmu_arr_size = PAGE_ALIGN(sizeof(*kvm_hyp_arm_smmu_v3_pv_smmus) *
					  kvm_hyp_arm_smmu_v3_pv_count);
	int smmu_vms_size = PAGE_ALIGN(sizeof(*xring_hyp_smmu_vms));

	ret = hyp_create_private_mapping(XR_PKVM_SHMEM_BASE, 0x10000,
							PAGE_HYP_RO, &shm_addr);
	if (ret)
		return ret;
	shm_size = 0x10000;

	kvm_hyp_arm_smmu_v3_pv_smmus = kern_hyp_va(kvm_hyp_arm_smmu_v3_pv_smmus);
	ret = smmu_take_pages(hyp_virt_to_phys(kvm_hyp_arm_smmu_v3_pv_smmus),
			      smmu_arr_size);
	if (ret)
		return ret;

	xring_hyp_smmu_vms = kern_hyp_va(xring_hyp_smmu_vms);
	ret = smmu_take_pages(hyp_virt_to_phys(xring_hyp_smmu_vms),
			      smmu_vms_size);
	if (ret)
		goto out_reclaim_smmu;

	for_each_smmu(smmu) {
		ret = smmu_init_device(smmu);
		if (ret)
			goto out_reclaim_smmu_vms;
	}

	kvm_iommu_register_pviommu_drv(drv_id);

	ret = smmu_init_idmap(VM_HOST);
	if (ret)
		goto out_reclaim_smmu_vms;

	ret = smmu_init_idmap(VM_DRM);
	if (ret)
		goto out_reclaim_smmu_vms;

	ret = smmu_init_idmap(VM_TEE);
	if (ret)
		goto out_reclaim_smmu_vms;

	return 0;

out_reclaim_smmu_vms:
	smmu_reclaim_pages(hyp_virt_to_phys(xring_hyp_smmu_vms), smmu_vms_size);
out_reclaim_smmu:
	smmu_reclaim_pages(hyp_virt_to_phys(kvm_hyp_arm_smmu_v3_pv_smmus),
			   smmu_arr_size);
	return ret;
}

static int smmu_id_to_token(pkvm_handle_t smmu_id, u64 *out_token)
{
	if (smmu_id >= kvm_hyp_arm_smmu_v3_pv_count)
		return -EINVAL;

	smmu_id = array_index_nospec(smmu_id, kvm_hyp_arm_smmu_v3_pv_count);
	*out_token = kvm_hyp_arm_smmu_v3_pv_smmus[smmu_id].common.mmio_addr;
	return 0;
}

#ifdef MODULE
int smmu_init_hyp_module(const struct pkvm_module_ops *ops)
{
	if (!ops)
		return -EINVAL;

	mod_ops = ops;
	return 0;
}
#endif

/* Shared with the kernel driver in EL1 */
struct kvm_iommu_ops smmu_pv_ops = {
	.init                           = smmu_init,
	.alloc_domain			= smmu_alloc_domain,
	.free_domain			= smmu_free_domain,
	.iotlb_sync			= smmu_iotlb_sync,
	.attach_dev			= smmu_attach_dev,
	.detach_dev			= smmu_detach_dev,
	.map_pages			= smmu_map_pages,
	.unmap_pages			= smmu_unmap_pages,
	.iova_to_phys			= smmu_iova_to_phys,
	.dabt_handler			= smmu_dabt_handler,
	.host_stage2_idmap		= smmu_host_stage2_idmap,
	.set_identity			= smmu_set_identity,
	.dev_block_dma			= smmu_dev_block_dma,
	.get_iommu_token_by_id	= smmu_id_to_token,
};

static u32 smmu_driver_readl(u64 reg, u32 relaxed)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;
	u32 ret;

	for_each_smmu(smmu) {
		if ((reg >= smmu->host_base) &&
			(reg < smmu->host_base + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_base;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				ret = readl_relaxed(smmu->common.base + reg_off);
			else
				ret = readl(smmu->common.base + reg_off);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}

		if ((reg >= smmu->host_page1) &&
			(reg < smmu->host_page1 + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_page1;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				ret = readl_relaxed(smmu->common.base + SZ_64K + reg_off);
			else
				ret = readl(smmu->common.base + SZ_64K + reg_off);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}
	}
	return UINT_MAX;
}

static u64 smmu_driver_readq(u64 reg, u32 relaxed)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;
	u64 ret;

	for_each_smmu(smmu) {
		if ((reg >= smmu->host_base) &&
			(reg < smmu->host_base + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_base;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				ret = readq_relaxed(smmu->common.base + reg_off);
			else
				ret = readq(smmu->common.base + reg_off);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}

		if ((reg >= smmu->host_page1) &&
			(reg < smmu->host_page1 + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_page1;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				ret = readq_relaxed(smmu->common.base + SZ_64K + reg_off);
			else
				ret = readq(smmu->common.base + SZ_64K + reg_off);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}
	}
	return ULLONG_MAX;
}

static int smmu_driver_writel(u32 val, u64 reg, u32 relaxed)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if ((reg >= smmu->host_base) &&
			(reg < smmu->host_base + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_base;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				writel_relaxed(val, smmu->common.base + reg_off);
			else
				writel(val, smmu->common.base + reg_off);
			kvm_smmu_unlock(&smmu->common);

			return 0;
		}

		if ((reg >= smmu->host_page1) &&
			(reg < smmu->host_page1 + ARM_SMMU_REG_SZ)) {
			u32 reg_off = reg - smmu->host_page1;

			kvm_smmu_lock(&smmu->common);
			if (relaxed)
				writel_relaxed(val, smmu->common.base + SZ_64K + reg_off);
			else
				writel(val, smmu->common.base + SZ_64K + reg_off);
			kvm_smmu_unlock(&smmu->common);
			return 0;
		}
	}
	return -EINVAL;
}

static int smmu_driver_rec_hostbase(u64 phys, u64 hostbase, u64 hostpage1)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->common.mmio_addr == phys) {
			smmu->host_base = hostbase;
			smmu->host_page1 = hostpage1;
			return 0;
		}
	}
	return -EINVAL;
}

static void smmu_domain_config_bypass(struct arm_smmu_ste *ste)
{
	ste->data[0] = STRTAB_STE_0_V | FIELD_PREP(STRTAB_STE_0_CFG, STRTAB_STE_0_CFG_BYPASS);
	ste->data[1] = 0;
	ste->data[2] = 0;
	ste->data[3] = 0;
}

static int smmu_strtab_vm_init(struct hyp_arm_smmu_v3_device_pv *smmu, int vmid)
{
	struct io_pgtable *pgtable = NULL;
	int smmu_id = smmu->smmu_id;
	struct arm_smmu_ste *dst = NULL;
	struct arm_smmu_ste ste = {};
	int ret;

	switch (vmid) {
	case VM_HOST:
		pgtable = idmap_pgtable;
		break;
	case VM_DRM:
		pgtable = drm_idmap_pgtable;
		break;
	case VM_TEE:
		pgtable = tee_idmap_pgtable;
		break;
	default:
		return -EINVAL;
	}

	ret = smmu_domain_config_s2(&pgtable->cfg, &ste, vmid);
	if (ret)
		return ret;

	for (int i = 0; i < xring_hyp_smmu_vms->vms[vmid].sid_num[smmu_id] ; i++) {
		uint8_t sid = xring_hyp_smmu_vms->vms[vmid].sid[smmu_id][i];

		dst = smmu_get_ste_ptr(&smmu->common, sid);
		for (int j = 1; j < STRTAB_STE_DWORDS; j++)
			dst->data[j] = ste.data[j];

		ret = smmu_sync_ste(smmu, dst->data, sid);
		if (ret)
			return ret;

		WRITE_ONCE(dst->data[0], ste.data[0]);
		ret = smmu_sync_ste(smmu, dst->data, sid);
		if (ret)
			return ret;
	}

	return 0;
}

static int smmu_stage2_map_pages(int vmid,
			  unsigned long iova, phys_addr_t paddr, size_t pgsize,
			  size_t pgcount, int prot, size_t *total_mapped);

static size_t smmu_stage2_unmap_pages(int vmid,
			  unsigned long iova, size_t pgsize, size_t pgcount,
			  struct iommu_iotlb_gather *gather);

static int smmu_vm_idt_mapunmap_init(void)
{
	uint64_t base, size;
	size_t mapped = 0, unmapped;
	uint8_t prot;
	int ret;

	for (int i = 0; i < xring_hyp_smmu_vms->vm_num; i++) {
		for (int j = 0; j < xring_hyp_smmu_vms->idt_no_map_num; j++) {
			base = xring_hyp_smmu_vms->idt_no_map[j].base;
			size = xring_hyp_smmu_vms->idt_no_map[j].size;

			if (!IS_ALIGNED(base, PAGE_SIZE) || !IS_ALIGNED(size, PAGE_SIZE)) {
				hyp_puts("idt_no_map base/size not page aligned");
				return -EINVAL;
			}

			unmapped = smmu_stage2_unmap_pages(i, base, PAGE_SIZE, size >> PAGE_SHIFT, NULL);
			smmu_tlb_flush_all_vm(i);
			if (unmapped != size) {
				hyp_puts("idt_no_map unmap failed");
				return -EINVAL;
			}
		}

		for (int j = 0; j < xring_hyp_smmu_vms->vms[i].identity_map_num; j++) {
			base = xring_hyp_smmu_vms->vms[i].identity_map[j].base;
			size = xring_hyp_smmu_vms->vms[i].identity_map[j].size;
			prot = xring_hyp_smmu_vms->vms[i].identity_map_mode;

			if (!IS_ALIGNED(base, PAGE_SIZE) || !IS_ALIGNED(size, PAGE_SIZE)) {
				hyp_puts("vm identity_map base/size not page aligned");
				return -EINVAL;
			}

			if ((prot & ~(IOMMU_READ | IOMMU_WRITE | IOMMU_CACHE | IOMMU_NOEXEC | IOMMU_MMIO | IOMMU_PRIV)) != 0) {
				hyp_puts("vm identity_map_mode set error");
				return -EINVAL;
			}

			ret = smmu_stage2_map_pages(i, base, base, PAGE_SIZE, size >> PAGE_SHIFT, prot, &mapped);
			if (ret) {
				hyp_puts("vm identity_map failed");
				return -EINVAL;
			}
		}

		for (int j = 0; j < xring_hyp_smmu_vms->vms[i].identity_unmap_num; j++) {
			base = xring_hyp_smmu_vms->vms[i].identity_unmap[j].base;
			size = xring_hyp_smmu_vms->vms[i].identity_unmap[j].size;

			if (!IS_ALIGNED(base, PAGE_SIZE) || !IS_ALIGNED(size, PAGE_SIZE)) {
				hyp_puts("vm identity_unmap base/size not page aligned");
				return -EINVAL;
			}

			unmapped = smmu_stage2_unmap_pages(i, base, PAGE_SIZE, size >> PAGE_SHIFT, NULL);
			smmu_tlb_flush_all_vm(i);
			if (unmapped != size) {
				hyp_puts("vm identity_unmap failed");
				return -EINVAL;
			}
		}
	}
	return 0;
}

static int smmu_driver_init_strtab(u64 hostbase)
{
	int ret;
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;
	struct arm_smmu_ste *dst = NULL;
	struct arm_smmu_ste ste = {};
	static atomic_t idt_init = ATOMIC_INIT(0);

	if (!atomic_cmpxchg(&idt_init, 0, 1)) {
		ret = smmu_vm_idt_mapunmap_init();
		if (ret)
			return ret;
	}

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase) {
			kvm_smmu_lock(&smmu->common);
			smmu_domain_config_bypass(&ste);
			for (int i = 0; i < xring_hyp_smmu_vms->s2_bypass_sid_num; i++) {
				uint8_t sid = xring_hyp_smmu_vms->s2_bypass_sid[i];

				dst = smmu_get_ste_ptr(&smmu->common, sid);
				for (int j = 1; j < STRTAB_STE_DWORDS; j++)
					dst->data[j] = ste.data[j];

				ret = smmu_sync_ste(smmu, dst->data, sid);
				if (ret)
					goto out_unlock;

				WRITE_ONCE(dst->data[0], ste.data[0]);
				ret = smmu_sync_ste(smmu, dst->data, sid);
				if (ret)
					goto out_unlock;
			}

			for (int i = 0; i < xring_hyp_smmu_vms->vm_num; i++) {
				ret = smmu_strtab_vm_init(smmu, i);
				if (ret)
					goto out_unlock;
			}
			kvm_smmu_unlock(&smmu->common);
			break;
		}
	}

	return 0;
out_unlock:
	kvm_smmu_unlock(&smmu->common);
	return ret;
}

static int smmu_update_qinfo(struct hyp_arm_smmu_v3_device_pv *smmu,
				u32 max_n_shift, u64 q_base, u32 prod,
				u32 cons, enum smmu_qtype type)
{
	if (type == SMMU_Q_TYPE_EVT) {
		smmu->evtq.llq.max_n_shift = max_n_shift;
		smmu->evtq.q_base = q_base;
		smmu->evtq.llq.prod = prod;
		smmu->evtq.llq.cons = cons;
	} else if (type == SMMU_Q_TYPE_PRI) {
		smmu->priq.llq.max_n_shift = max_n_shift;
		smmu->evtq.q_base = q_base;
		smmu->evtq.llq.prod = prod;
		smmu->evtq.llq.cons = cons;
	} else
		return -EINVAL;

	return 0;
}

static int smmu_driver_update_qinfo(u64 hostbase, u32 max_n_shift, u64 q_base,
				u32 prod, u32 cons, enum smmu_qtype type)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase)
			return smmu_update_qinfo(smmu, max_n_shift,
					q_base, prod, cons, type);
	}

	return -EINVAL;
}

static int smmu_driver_reset_device(u64 hostbase, bool bypass, bool disable_bypass)
{
	int ret;
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase) {
			kvm_smmu_lock(&smmu->common);
			smmu->power_is_off = false;
			ret = smmu_reset_device(smmu, bypass, disable_bypass);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}
	}
	return -EINVAL;
}

static int smmu_driver_disable_device(u64 hostbase)
{
	int ret;
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase) {
			kvm_smmu_lock(&smmu->common);
			smmu->power_is_off = true;
			ret = smmu_disable_device(smmu);
			kvm_smmu_unlock(&smmu->common);
			return ret;
		}
	}
	return -EINVAL;
}

#define STRTAB_STE_0_V (1UL << 0)
#define STRTAB_STE_0_S2_CFG (1UL << 2)
#define STRTAB_STE_0_PASS_CFG (1UL << 3)
#define STRTAB_STE_2_S2_SETTING (~(0x0UL))
#define STRTAB_STE_3_S2_SETTING (~(0x0UL))

static int smmu_update_stage1(struct hyp_arm_smmu_v3_device_pv *smmu, u64 sid,
				u64 ste0, u64 ste1, u64 ste2, u64 ste3)
{
	uint64_t stage1_ste_mask[STRTAB_STE_DWORDS] = { 0ULL };
	u64 guest_ste[STRTAB_STE_DWORDS] = {ste0, ste1, ste2, ste3};
	struct arm_smmu_ste *dst = smmu_get_ste_ptr(&smmu->common, sid);
	int ret;

	stage1_ste_mask[0] = STRTAB_STE_0_V | STRTAB_STE_0_S2_CFG |
				STRTAB_STE_0_PASS_CFG;
	stage1_ste_mask[1] = STRTAB_STE_1_SHCFG;
	stage1_ste_mask[2] = STRTAB_STE_2_S2_SETTING;
	stage1_ste_mask[3] = STRTAB_STE_3_S2_SETTING;

	kvm_smmu_lock(&smmu->common);
	for (int i = 1; i < STRTAB_STE_DWORDS; i++) {
		guest_ste[i] &= (~stage1_ste_mask[i]);
		dst->data[i] = (dst->data[i] & stage1_ste_mask[i]) + guest_ste[i];
	}

	guest_ste[0] &= (~stage1_ste_mask[0]);
	ret = smmu_sync_ste(smmu, dst->data, sid);
	if (ret) {
		kvm_smmu_unlock(&smmu->common);
		return ret;
	}

	WRITE_ONCE(dst->data[0], (dst->data[0] & stage1_ste_mask[0]) + guest_ste[0]);
	ret = smmu_sync_ste(smmu, dst->data, sid);
	if (ret) {
		kvm_smmu_unlock(&smmu->common);
		return ret;
	}

	kvm_smmu_unlock(&smmu->common);
	return 0;
}

static int smmu_driver_update_stage1(u64 hostbase, u64 sid,
				u64 ste0, u64 ste1, u64 ste2, u64 ste3)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase)
			return smmu_update_stage1(smmu, sid, ste0, ste1, ste2, ste3);
	}
	return -EINVAL;
}

static int smmu_issue_cmd(struct hyp_arm_smmu_v3_device *smmu, u64 *cmd)
{
	int ret;

	ret = smmu_wait(smmu->features & ARM_SMMU_FEAT_SEV,
					!smmu_cmdq_full(&smmu->cmdq));
	if (ret)
		return ret;

	smmu_add_cmd_raw(smmu, cmd);
	writel(smmu->cmdq.llq.prod, smmu->cmdq.prod_reg);
	return 0;
}

static int smmu_issue_cmds(struct hyp_arm_smmu_v3_device_pv *smmu,
				u64 cmd0, u64 cmd1, u32 sync)
{
	u64 cmd[CMDQ_ENT_DWORDS] = {0ULL, 0ULL};
	int ret;

	cmd[0] = cmd0;
	cmd[1] = cmd1;

	kvm_smmu_lock(&smmu->common);
	if (smmu->power_is_off) {
		kvm_smmu_unlock(&smmu->common);
		return 0;
	}

	ret = smmu_issue_cmd(&smmu->common, cmd);
	if (ret) {
		kvm_smmu_unlock(&smmu->common);
		return ret;
	}

	if (sync) {
		ret = smmu_sync_cmd(&smmu->common);
		kvm_smmu_unlock(&smmu->common);
		return ret;
	}
	kvm_smmu_unlock(&smmu->common);
	return 0;
}

static int smmu_driver_issue_cmd(u64 hostbase, u64 cmd0, u64 cmd1, u32 sync)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase)
			return smmu_issue_cmds(smmu, cmd0, cmd1, sync);
	}
	return -EINVAL;
}

static u64 smmu_cmdq_read(struct hyp_arm_smmu_v3_device_pv *smmu, u32 idx)
{
	u32 smmu_cons;
	u64 *slot;
	u64 ret;

	kvm_smmu_lock(&smmu->common);
	smmu_cons = readl_relaxed(smmu->common.base + ARM_SMMU_CMDQ_CONS);
	slot = smmu->common.cmdq.base + Q_IDX(&smmu->common.cmdq.llq, smmu_cons) * CMDQ_ENT_DWORDS;
	if (idx < CMDQ_ENT_DWORDS) {
		ret = slot[idx];
		kvm_smmu_unlock(&smmu->common);
		return ret;
	}
	kvm_smmu_unlock(&smmu->common);
	return ULLONG_MAX;
}

static u64 smmu_driver_cmdq_read(u64 hostbase, u32 idx)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase)
			return smmu_cmdq_read(smmu, idx);
	}
	return ULLONG_MAX;
}

static int smmu_cmdq_write(struct hyp_arm_smmu_v3_device_pv *smmu,
			u64 cmd0, u64 cmd1)
{
	u64 cmd[CMDQ_ENT_DWORDS] = {cmd0, cmd1};
	u32 smmu_cons;
	u64 *slot;

	kvm_smmu_lock(&smmu->common);
	smmu_cons = readl_relaxed(smmu->common.base + ARM_SMMU_CMDQ_CONS);
	slot = smmu->common.cmdq.base + Q_IDX(&smmu->common.cmdq.llq, smmu_cons) * CMDQ_ENT_DWORDS;
	for (int i = 0; i < CMDQ_ENT_DWORDS; i++)
		slot[i] = cmd[i];
	kvm_smmu_unlock(&smmu->common);

	return 0;
}

static int smmu_driver_cmdq_write(u64 hostbase, u64 cmd0, u64 cmd1)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase)
			return smmu_cmdq_write(smmu, cmd0, cmd1);
	}
	return -EINVAL;
}

static u64 smmu_driver_get_ste(u64 hostbase, u64 sid, u32 idx)
{
	struct hyp_arm_smmu_v3_device_pv *smmu = NULL;
	struct arm_smmu_ste *dst = NULL;

	for_each_smmu(smmu) {
		if (smmu->host_base == hostbase) {
			dst = smmu_get_ste_ptr(&smmu->common, sid);
			if (!dst) {
				hyp_puts("Pkvm smmu error: smmu_get_ste fail");
				return ULLONG_MAX;
			}
			if (idx < STRTAB_STE_DWORDS)
				return dst->data[idx];
			else
				return ULLONG_MAX;
		}
	}
	return ULLONG_MAX;
}

void smmu_driver_hyp_hvc(struct user_pt_regs *regs)
{
	u64 type = regs->regs[1];

	regs->regs[0] = SMCCC_RET_SUCCESS;
	switch (type) {
	case SMMU_DRIVER_HVC_READL:
		regs->regs[1] = smmu_driver_readl(regs->regs[2], regs->regs[3]);
		break;
	case SMMU_DRIVER_HVC_READQ:
		regs->regs[1] = smmu_driver_readq(regs->regs[2], regs->regs[3]);
		break;
	case SMMU_DRIVER_HVC_WRITEL:
		regs->regs[1] = smmu_driver_writel(regs->regs[2], regs->regs[3],
			regs->regs[4]);
		break;
	case SMMU_DRIVER_HVC_REC_HOST_BASE:
		regs->regs[1] = smmu_driver_rec_hostbase(regs->regs[2], regs->regs[3],
			regs->regs[4]);
		break;
	case SMMU_DRIVER_HVC_INIT_STRTAB:
		regs->regs[1] = smmu_driver_init_strtab(regs->regs[2]);
		break;
	case SMMU_DRIVER_HVC_UPDATE_QINFO:
		regs->regs[1] = smmu_driver_update_qinfo(regs->regs[2], regs->regs[3],
			regs->regs[4], regs->regs[5], regs->regs[6], regs->regs[7]);
		break;
	case SMMU_DRIVER_HVC_RESET_DEVICE:
		regs->regs[1] = smmu_driver_reset_device(regs->regs[2], regs->regs[3],
			regs->regs[4]);
		break;
	case SMMU_DRIVER_HVC_DISABLE_DEVICE:
		regs->regs[1] = smmu_driver_disable_device(regs->regs[2]);
		break;
	case SMMU_DRIVER_HVC_UPDATE_STAGE1:
		regs->regs[1] = smmu_driver_update_stage1(regs->regs[2], regs->regs[3],
			regs->regs[4], regs->regs[5], regs->regs[6], regs->regs[7]);
		break;
	case SMMU_DRIVER_HVC_ISSUE_CMD:
		regs->regs[1] = smmu_driver_issue_cmd(regs->regs[2], regs->regs[3],
			regs->regs[4], regs->regs[5]);
		break;
	case SMMU_DRIVER_HVC_CMDQ_READ:
		regs->regs[1] = smmu_driver_cmdq_read(regs->regs[2], regs->regs[3]);
		break;
	case SMMU_DRIVER_HVC_CMDQ_WRITE:
		regs->regs[1] = smmu_driver_cmdq_write(regs->regs[2], regs->regs[3],
			regs->regs[4]);
		break;
	case SMMU_DRIVER_HVC_GET_STE:
		regs->regs[1] = smmu_driver_get_ste(regs->regs[2], regs->regs[3],
			regs->regs[4]);
		break;
	default:
		regs->regs[1] = -EINVAL;
		break;
	}
}

static int smmu_stage2_map_pages(int vmid,
			  unsigned long iova, phys_addr_t paddr, size_t pgsize,
			  size_t pgcount, int prot, size_t *total_mapped)
{
	struct io_pgtable *pgtable;
	hyp_spinlock_t	*pgt_lock;
	size_t mapped;
	size_t granule;
	int ret = 0;

	switch (vmid) {
	case VM_HOST:
		pgtable = idmap_pgtable;
		pgt_lock = &host_pgt_lock;
		break;
	case VM_DRM:
		pgtable = drm_idmap_pgtable;
		pgt_lock = &drm_pgt_lock;
		break;
	case VM_TEE:
		pgtable = tee_idmap_pgtable;
		pgt_lock = &tee_pgt_lock;
		break;
	default:
		return -EINVAL;
	}

	granule = 1UL << __ffs(pgtable->cfg.pgsize_bitmap);
	if (!IS_ALIGNED(iova | paddr | pgsize, granule))
		return -EINVAL;

	hyp_spin_lock(pgt_lock);
	while (pgcount) {
		mapped = 0;
		ret = pgtable->ops.map_pages(&pgtable->ops, iova, paddr,
					     pgsize, pgcount, prot, 0, &mapped);
		pgcount -= mapped / pgsize;
		*total_mapped += mapped;
		iova += mapped;
		paddr += mapped;
		if (ret)
			break;
	}
	hyp_spin_unlock(pgt_lock);

	return ret;
}

static size_t smmu_stage2_unmap_pages(int vmid,
			  unsigned long iova, size_t pgsize, size_t pgcount,
			  struct iommu_iotlb_gather *gather)
{
	struct io_pgtable *pgtable;
	hyp_spinlock_t	*pgt_lock;
	size_t granule, unmapped, total_unmapped = 0;
	size_t size = pgsize * pgcount;

	switch (vmid) {
	case VM_HOST:
		pgtable = idmap_pgtable;
		pgt_lock = &host_pgt_lock;
		break;
	case VM_DRM:
		pgtable = drm_idmap_pgtable;
		pgt_lock = &drm_pgt_lock;
		break;
	case VM_TEE:
		pgtable = tee_idmap_pgtable;
		pgt_lock = &tee_pgt_lock;
		break;
	default:
		return -EINVAL;
	}

	granule = 1UL << __ffs(pgtable->cfg.pgsize_bitmap);
	if (!IS_ALIGNED(iova | pgsize, granule))
		return 0;

	hyp_spin_lock(pgt_lock);
	while (total_unmapped < size) {
		unmapped = pgtable->ops.unmap_pages(&pgtable->ops, iova, pgsize,
						    pgcount, gather);
		if (!unmapped)
			break;
		iova += unmapped;
		total_unmapped += unmapped;
		pgcount -= unmapped / pgsize;
	}
	hyp_spin_unlock(pgt_lock);
	return total_unmapped;
}

static int smmu_stage2_map_sg(int vmid,
			  unsigned long pglist_pfn, int pglist_pgcnt, size_t pgsize,
			  size_t nents, int prot)
{
	uint32_t entry, *pmm_page;
	int ret, i, j;
	enum kvm_pgtable_prot hyp_prot = PAGE_HYP;

	ret = ___pkvm_host_donate_hyp_prot(pglist_pfn, pglist_pgcnt, false, hyp_prot);
	if (ret) {
		hyp_puts("Pkvm smmu error: smmu stage2_map_sg donate mem fail");
		return -EINVAL;
	}

	pmm_page = hyp_phys_to_virt((phys_addr_t)(pglist_pfn << PAGE_SHIFT));
	for (i = 0; i < nents; i++) {
		phys_addr_t paddr;
		unsigned int order;
		unsigned long mapped = 0;

		entry = pmm_page[i];
		if (entry == 0) {
			hyp_puts("Pkvm smmu error: smmu stage2_map_sg got entry zero");
			ret = -EINVAL;
			goto out_err;
		}

		order = GET_PMM_ENTRY_ORDER(entry);
		paddr = GET_PMM_ENTRY_PA(entry);

		ret = smmu_stage2_map_pages(vmid, paddr, paddr,
				pgsize, 1UL << order, prot, &mapped);
		if (ret) {
			hyp_puts("Pkvm smmu error: smmu stage2_map_sg map pages fail");
			goto out_err;
		}
	}

	if (__pkvm_hyp_donate_host(pglist_pfn, pglist_pgcnt))
		hyp_puts("Pkvm smmu error: smmu stage2_map_sg undonate mem fail");

	return ret;

out_err:
	for (j = 0; j < i; j++) {
		phys_addr_t paddr;
		unsigned int order;

		entry = pmm_page[j];
		order = GET_PMM_ENTRY_ORDER(entry);
		paddr = GET_PMM_ENTRY_PA(entry);

		smmu_stage2_unmap_pages(vmid, paddr,
				pgsize, 1UL << order, NULL);
	}

	smmu_tlb_flush_all_vm(vmid);

	if (__pkvm_hyp_donate_host(pglist_pfn, pglist_pgcnt))
		hyp_puts("Pkvm smmu error: smmu stage2_map_sg undonate mem fail");
	return ret;
}

static size_t smmu_stage2_unmap_sg(int vmid,
			  unsigned long pglist_pfn, int pglist_pgcnt, size_t pgsize,
			  size_t nents)
{
	size_t total_unmapped = 0;
	uint32_t entry, *pmm_page;
	int i, ret;
	enum kvm_pgtable_prot hyp_prot = PAGE_HYP;

	ret = ___pkvm_host_donate_hyp_prot(pglist_pfn, pglist_pgcnt, false, hyp_prot);
	if (ret) {
		hyp_puts("Pkvm smmu error: smmu stage2_map_sg donate mem fail");
		return -EINVAL;
	}

	pmm_page = hyp_phys_to_virt((phys_addr_t)(pglist_pfn << PAGE_SHIFT));
	for (i = 0; i < nents; i++) {
		phys_addr_t paddr;
		unsigned int order;
		size_t unmapped = 0;

		entry = pmm_page[i];
		if (entry == 0) {
			hyp_puts("Pkvm smmu error: smmu stage2_unmap_sg got entry zero");
			break;
		}

		order = GET_PMM_ENTRY_ORDER(entry);
		paddr = GET_PMM_ENTRY_PA(entry);

		unmapped = smmu_stage2_unmap_pages(vmid, paddr,
				pgsize, 1UL << order, NULL);
		total_unmapped += unmapped;
		if (unmapped != pgsize << order) {
			hyp_puts("Pkvm smmu error: smmu stage2_unmap_sg unmap pages fail");
			break;
		}
	}

	smmu_tlb_flush_all_vm(vmid);

	if (__pkvm_hyp_donate_host(pglist_pfn, pglist_pgcnt))
		hyp_puts("Pkvm smmu error: smmu stage2_map_sg undonate mem fail");

	return total_unmapped;
}

static int parse_check_parameters(struct user_pt_regs *regs, struct mapunmap_param *params)
{
	params->is_map = false;
	params->use_sg = false;
	params->use_ffa = true;

	switch (regs->regs[1]) {
	case SMMU_HVC_S2_MAP_PAGE_DRM:
	case SMMU_HVC_S2_UNMAP_PAGE_DRM:
	case SMMU_HVC_S2_MAP_SG_DRM:
	case SMMU_HVC_S2_UNMAP_SG_DRM:
		params->vmid = VM_DRM;
		params->heap_type = CPA_HEAP;
		break;
	case SMMU_HVC_S2_MAP_PAGE_TEE:
	case SMMU_HVC_S2_UNMAP_PAGE_TEE:
	case SMMU_HVC_S2_MAP_SG_TEE:
	case SMMU_HVC_S2_UNMAP_SG_TEE:
		params->vmid = VM_TEE;
		params->heap_type = SGA_HEAP;
		break;
	default:
		return -EINVAL;
	}

	switch (regs->regs[1]) {
	case SMMU_HVC_S2_MAP_PAGE_DRM:
	case SMMU_HVC_S2_MAP_PAGE_TEE:
		params->is_map = true;
		params->prot = regs->regs[5];
		fallthrough;
	case SMMU_HVC_S2_UNMAP_PAGE_DRM:
	case SMMU_HVC_S2_UNMAP_PAGE_TEE:
		params->paddr = regs->regs[2];
		params->pgsize = regs->regs[3];
		params->pgcount = regs->regs[4];
		if (params->is_map)
			params->ffa_handle = regs->regs[6];
		else
			params->ffa_handle = regs->regs[5];

		if (!params->ffa_handle)
			params->use_ffa = false;
		break;
	case SMMU_HVC_S2_MAP_SG_DRM:
	case SMMU_HVC_S2_MAP_SG_TEE:
		params->is_map = true;
		params->prot = regs->regs[6];
		fallthrough;
	case SMMU_HVC_S2_UNMAP_SG_DRM:
	case SMMU_HVC_S2_UNMAP_SG_TEE:
		params->use_sg = true;
		params->pglist_pfn = regs->regs[2];
		params->pglist_pgcnt = regs->regs[3];
		params->pgsize = regs->regs[4];
		params->nents = regs->regs[5];
		if (params->is_map)
			params->ffa_handle = regs->regs[7];
		else
			params->ffa_handle = regs->regs[6];
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

static int ffa_shmem_init(void)
{
	static bool initialized;

	if (initialized)
		return 0;

	if (!shm_addr || !shm_size) {
		hyp_puts("Pkvm smmu error: shm addr map failed");
		return -EINVAL;
	}

	shm_bitmap_bytes = ((struct shm_header *)shm_addr)->bitmap_bytes;
	shm_bitmap_bits = ((struct shm_header *)shm_addr)->capacity;
	if (!shm_bitmap_bytes || !shm_bitmap_bits ||
		((shm_bitmap_bits * sizeof(struct shm_entry)) >= shm_size) ||
		(shm_bitmap_bytes > ((shm_bitmap_bits + BITS_PER_LONG) >> 3))) {
		hyp_puts("Pkvm smmu error: smmu get shm bitmap bytes or bits failed");
		return -EINVAL;
	}

	shm_bitmap = (unsigned long *)((char *)shm_addr + sizeof(struct shm_header));
	shm_entries = (struct shm_entry *)((char *)shm_addr +
					sizeof(struct shm_header) + shm_bitmap_bytes);

	initialized = true;
	return 0;
}

void smmu_stage2_mapunmap_hyp_hvc(struct user_pt_regs *regs)
{
	size_t total_mapped = 0;
	int idx;
	struct mapunmap_param params;
	int ret;

	regs->regs[0] = SMCCC_RET_SUCCESS;

	if (parse_check_parameters(regs, &params)) {
		regs->regs[1] = -EINVAL;
		return;
	}

	if (params.use_ffa) {
		int heap_type = 0;

		if (ffa_shmem_init()) {
			regs->regs[1] = -EINVAL;
			return;
		}
		kvm_flush_dcache_to_poc((void *)shm_addr, shm_size);

		for_each_set_bit(idx, shm_bitmap, shm_bitmap_bits) {
			if (shm_entries[idx].key == params.ffa_handle) {
				heap_type = shm_entries[idx].value;
				break;
			}
		}
		if (heap_type != params.heap_type) {
			regs->regs[1] = -EINVAL;
			return;
		}

		// for ffa lend dont update iommu map/unmap on 6.18, so we do here.
		if (params.is_map) {
			if (!params.use_sg) {
				regs->regs[1] = smmu_stage2_unmap_pages(VM_HOST, params.paddr,
						params.pgsize, params.pgcount, NULL);
				smmu_tlb_flush_all_vm(VM_HOST);
				if (regs->regs[1] != params.pgsize * params.pgcount) {
					hyp_puts("Pkvm smmu error: host pre unmap pages fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			} else {
				regs->regs[1] = smmu_stage2_unmap_sg(VM_HOST, params.pglist_pfn,
							params.pglist_pgcnt, params.pgsize, params.nents);
				if (!regs->regs[1]) {
					hyp_puts("Pkvm smmu error: host pre unmap sg fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}
		}
	}

	if (params.is_map) {
		if (!params.use_sg) {
			if (params.vmid == VM_DRM) {
				regs->regs[1] = smmu_stage2_unmap_pages(params.vmid, params.paddr,
						params.pgsize, params.pgcount, NULL);
				smmu_tlb_flush_all_vm(params.vmid);
				if (regs->regs[1] != params.pgsize * params.pgcount) {
					hyp_puts("Pkvm smmu error: drm pre unmap pages fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}

			regs->regs[1] = smmu_stage2_map_pages(params.vmid, params.paddr, params.paddr,
						params.pgsize, params.pgcount, params.prot, &total_mapped);
			if (regs->regs[1]) {
				hyp_puts("Pkvm smmu error: map pages fail");
				return;
			}
		} else {
			if (params.vmid == VM_DRM) {
				regs->regs[1] = smmu_stage2_unmap_sg(params.vmid, params.pglist_pfn,
						params.pglist_pgcnt, params.pgsize, params.nents);
				if (!regs->regs[1]) {
					hyp_puts("Pkvm smmu error: drm pre unmap sg fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}

			regs->regs[1] = smmu_stage2_map_sg(params.vmid, params.pglist_pfn,
						params.pglist_pgcnt, params.pgsize, params.nents, params.prot);
			if (regs->regs[1]) {
				hyp_puts("Pkvm smmu error: map sg fail");
				return;
			}
		}
	} else {
		if (!params.use_sg) {
			regs->regs[1] = smmu_stage2_unmap_pages(params.vmid, params.paddr,
						params.pgsize, params.pgcount, NULL);
			smmu_tlb_flush_all_vm(params.vmid);
			if (regs->regs[1] != params.pgsize * params.pgcount) {
				hyp_puts("Pkvm smmu error: unmap pages fail");
				return;
			}

			if (params.vmid == VM_DRM) {
				ret = smmu_stage2_map_pages(params.vmid, params.paddr, params.paddr,
						params.pgsize, params.pgcount, IOMMU_READ, &total_mapped);
				if (ret) {
					hyp_puts("Pkvm smmu error: drm post map pages fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}
		} else {
			regs->regs[1] = smmu_stage2_unmap_sg(params.vmid, params.pglist_pfn,
						params.pglist_pgcnt, params.pgsize, params.nents);
			if (!regs->regs[1]) {
				hyp_puts("Pkvm smmu error: unmap sg fail");
				return;
			}

			if (params.vmid == VM_DRM) {
				ret = smmu_stage2_map_sg(params.vmid, params.pglist_pfn,
						params.pglist_pgcnt, params.pgsize, params.nents, IOMMU_READ);
				if (ret) {
					hyp_puts("Pkvm smmu error: drm post map sg fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}
		}
	}

	if (params.use_ffa) {
		// for ffa lend dont update iommu map/unmap on 6.18, so we do here.
		if (!params.is_map) {
			if (!params.use_sg) {
				ret = smmu_stage2_map_pages(VM_HOST, params.paddr, params.paddr,
						params.pgsize, params.pgcount, IOMMU_READ | IOMMU_WRITE, &total_mapped);
				if (ret) {
					hyp_puts("Pkvm smmu error: host post map pages fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			} else {
				ret = smmu_stage2_map_sg(VM_HOST, params.pglist_pfn,
							params.pglist_pgcnt, params.pgsize, params.nents, IOMMU_READ | IOMMU_WRITE);
				if (ret) {
					hyp_puts("Pkvm smmu error: host post map sg fail");
					regs->regs[1] = -EINVAL;
					return;
				}
			}
		}
	}
}

int xring_smmu_s2_map_pages_host(phys_addr_t paddr,
			  size_t pgsize, size_t pgcount, int prot)
{
	size_t total_mapped = 0;
	int ret;

	ret = smmu_stage2_map_pages(VM_HOST, paddr, paddr,
					pgsize, pgcount, prot, &total_mapped);
	if (ret)
		hyp_puts("Pkvm smmu error: Host stage2 map pages fail");

	return ret;
}

size_t xring_smmu_s2_unmap_pages_host(phys_addr_t paddr,
			  size_t pgsize, size_t pgcount)
{
	size_t unmapped;

	unmapped = smmu_stage2_unmap_pages(VM_HOST,
					paddr, pgsize, pgcount, NULL);
	smmu_tlb_flush_all_vm(VM_HOST);
	if (unmapped != pgsize * pgcount)
		hyp_puts("Pkvm smmu error: Host stage2 unmap pages fail");

	return unmapped;
}

int xring_smmu_s2_map_sg_host(unsigned long pglist_pfn,
			  int pglist_pgcnt, size_t pgsize,
			  size_t nents, int prot)
{
	int ret;

	ret = smmu_stage2_map_sg(VM_HOST, pglist_pfn,
				pglist_pgcnt, pgsize, nents, prot);
	if (ret)
		hyp_puts("Pkvm smmu error: Host stage2 map sg fail");
	return ret;
}

size_t xring_smmu_s2_unmap_sg_host(unsigned long pglist_pfn,
			  int pglist_pgcnt, size_t pgsize, size_t nents)
{
	size_t unmapped;

	unmapped = smmu_stage2_unmap_sg(VM_HOST, pglist_pfn,
				pglist_pgcnt, pgsize, nents);
	return unmapped;
}

static int xring_kvm_smmu_get_ste(enum vm_id vmid, enum smmu_id smmuid, u32 sid, phys_addr_t ste_pa)
{
	struct hyp_arm_smmu_v3_device_pv *smmu;
	u64 *ste_hva;
	struct arm_smmu_ste *dst;
	enum kvm_pgtable_prot prot = PAGE_HYP;

	smmu = &kvm_hyp_arm_smmu_v3_pv_smmus[smmuid];
	dst = smmu_get_alloc_ste_ptr(&smmu->common, sid);
	if (!dst) {
		hyp_puts("Pkvm smmu error: smmu_get_ste ste null");
		return -EINVAL;
	}

	if (___pkvm_host_donate_hyp_prot(hyp_phys_to_pfn(ste_pa), 1, false, prot)) {
		hyp_puts("Pkvm smmu error: smmu_get_ste host_donate_hyp mem fail");
		return -EINVAL;
	}

	ste_hva = hyp_phys_to_virt(ste_pa);

	for (int i = 0; i < STRTAB_STE_DWORDS; i++)
		ste_hva[i] = dst->data[i];

	if (__pkvm_hyp_donate_host(hyp_phys_to_pfn(ste_pa), 1))
		hyp_puts("Pkvm smmu error: smmu_get_ste hyp_donate_host mem fail");

	return 0;
}

static u64 xring_get_page_index(u64 ipa, int level)
{
	switch (level) {
	case XRING_LPAE_LEVEL_PGD: return xring_pgd_index(ipa);
	case XRING_LPAE_LEVEL_PUD: return xring_pud_index(ipa);
	case XRING_LPAE_LEVEL_PMD: return xring_pmd_index(ipa);
	case XRING_LPAE_LEVEL_PTE: return xring_pte_index(ipa);
	default: return 0;
	}
}

static int xring_kvm_smmu_get_pgt(enum vm_id vmid, enum smmu_id smmuid, u32 sid, u64 ipa, phys_addr_t pgt_pa)
{
	struct hyp_arm_smmu_v3_device_pv *smmu;
	u64 pt_phys;
	u64 *pgt_hva;
	struct arm_smmu_ste *dst;
	u64 *ptep;
	int i, ret = 0;
	enum kvm_pgtable_prot prot = PAGE_HYP;

	smmu = &kvm_hyp_arm_smmu_v3_pv_smmus[smmuid];
	dst = smmu_get_alloc_ste_ptr(&smmu->common, sid);
	if (!dst) {
		hyp_puts("Pkvm smmu error: smmu_get_ste ste null");
		return -EINVAL;
	}

	pt_phys = (dst->data[3] & S2_PGD_MASK);
	if (!pt_phys) {
		hyp_puts("Pkvm smmu error: smmu_get_pgt pgd_phys null");
		return -EINVAL;
	}
	ptep = hyp_phys_to_virt(pt_phys);

	if (___pkvm_host_donate_hyp_prot(hyp_phys_to_pfn(pgt_pa), 1, false, prot)) {
		hyp_puts("Pkvm smmu error: smmu_get_pgt host_donate_hyp mem fail");
		return -EINVAL;
	}
	pgt_hva = hyp_phys_to_virt(pgt_pa);

	for (i = XRING_S2_LPAE_START_LEVEL; i < XRING_LPAE_MAX_LEVELS; i++) {
		ptep += xring_get_page_index(ipa, i);

		pt_phys = *ptep;
		pgt_hva[i - XRING_S2_LPAE_START_LEVEL + 1] = pt_phys;
		if ((pt_phys & XRING_LPAE_VALID) == XRING_LPAE_INVALID)
			break;

		if ((pt_phys & XRING_LPAE_TYPE) == XRING_LPAE_BLOCK_TYPE)
			break;

		pt_phys = pt_phys & DUMP_PGTABLE_MASK;
		if (!pt_phys) {
			hyp_puts("Pkvm smmu error: next level pt_phys is null");
			ret = -EINVAL;
			goto out;
		}
		ptep = hyp_phys_to_virt((uint64_t)pt_phys);
	}
	if (i >= XRING_LPAE_MAX_LEVELS)
		pgt_hva[0] = XRING_LPAE_MAX_LEVELS - XRING_S2_LPAE_START_LEVEL;
	else
		pgt_hva[0] = i - XRING_S2_LPAE_START_LEVEL + 1;

out:
	if (__pkvm_hyp_donate_host(hyp_phys_to_pfn(pgt_pa), 1))
		hyp_puts("Pkvm smmu error: smmu_get_pgt hyp_donate_host mem fail");

	return ret;
}

static int xring_kvm_smmu_get_sid(enum vm_id vmid, enum smmu_id smmuid, phys_addr_t sids_pa)
{
	u32 *sid_hva;
	u32 sid_cnt;
	enum kvm_pgtable_prot prot = PAGE_HYP;

	if (___pkvm_host_donate_hyp_prot(hyp_phys_to_pfn(sids_pa), 1, false, prot)) {
		hyp_puts("Pkvm smmu error: smmu_get_sid host_donate_hyp mem fail");
		return -EINVAL;
	}

	sid_hva = hyp_phys_to_virt(sids_pa);
	sid_cnt = xring_hyp_smmu_vms->vms[vmid].sid_num[smmuid];
	sid_hva[0] = sid_cnt;

	for (int i = 0; i < sid_cnt; i++)
		sid_hva[i + 1] = xring_hyp_smmu_vms->vms[vmid].sid[smmuid][i];

	if (__pkvm_hyp_donate_host(hyp_phys_to_pfn(sids_pa), 1))
		hyp_puts("Pkvm smmu error: smmu_get_sid hyp_donate_host mem fail");

	return 0;
}

void smmu_debugfs_hyp_hvc(struct user_pt_regs *regs)
{
	u64 type = regs->regs[1];

	regs->regs[0] = SMCCC_RET_SUCCESS;
	switch (type) {
	case SMMU_HVC_DEBUGFS_GET_SID:
		regs->regs[1] = xring_kvm_smmu_get_sid(regs->regs[2], regs->regs[3],
					regs->regs[4]);
		break;
	case SMMU_HVC_DEBUGFS_GET_STE:
		regs->regs[1] = xring_kvm_smmu_get_ste(regs->regs[2], regs->regs[3],
					regs->regs[4], regs->regs[5]);
		break;
	case SMMU_HVC_DEBUGFS_GET_PGT:
		regs->regs[1] = xring_kvm_smmu_get_pgt(regs->regs[2], regs->regs[3],
					regs->regs[4], regs->regs[5], regs->regs[6]);
		break;
	default:
		regs->regs[1] = -EINVAL;
		break;
	}
}
