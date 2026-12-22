// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 Google LLC
 * Author: Mostafa Saleh <smostafa@google.com>
 */

#include <asm/kvm_host.h>
#include <asm/kvm_mmu.h>
#include <asm/kvm_pkvm.h>

#include <linux/io-pgtable.h>
#include <linux/of_platform.h>
#include <linux/pm_runtime.h>
#include <linux/platform_device.h>
#include <linux/of_address.h>
#include <linux/of_reserved_mem.h>

#include <asm/cacheflush.h>
#include "arm_smmu_v3.h"
#include "arm-smmu-v3.h"
#include "io-pgtable-arm.h"

#include "xring-smmu-debugfs-kvm.h"
#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"

extern struct kvm_iommu_ops kvm_nvhe_sym(smmu_pv_ops);

static pkvm_handle_t hyp_drv_id;

#define to_kvm_smmu_domain(_domain) \
	container_of(_domain, struct kvm_arm_smmu_domain, domain)

#ifdef MODULE
#define ksym_ref_addr_nvhe(x) \
	((typeof(kvm_nvhe_sym(x)) *)(pkvm_el2_mod_va(&kvm_nvhe_sym(x))))

int kvm_nvhe_sym(smmu_init_hyp_module)(const struct pkvm_module_ops *ops);
#else
#define ksym_ref_addr_nvhe(x) \
	((typeof(kvm_nvhe_sym(x)) *)(kern_hyp_va(lm_alias(&kvm_nvhe_sym(x)))))
#endif

static size_t				kvm_arm_smmu_cur;
static size_t				kvm_arm_smmu_count;
static struct hyp_arm_smmu_v3_device_pv	*kvm_arm_smmu_array;

static struct hyp_smmu_vms *xring_kvm_smmu_vms;

static void xring_flush_dcache_range(void *addr, size_t size)
{
	unsigned long end = (unsigned long)addr + size;
	unsigned long addr_align = (unsigned long)addr & ~(cache_line_size() - 1);

	for (; addr_align < end; addr_align += cache_line_size())
		asm volatile("dc civac, %0" : : "r" (addr_align) : "memory");
	dsb(sy);
}

const char *smmu_str[SMMU_ID_MAX] = {
	"media1_smmu",
	"dpu_smmu",
	"hss2_smmu",
	"gpu_smmu",
	"peri_smmu",
	"media2_smmu",
	"npu_smmu",
	"npu_bell_smmu",
};

static int smmu_driver_hvc;
int get_smmu_driver_hvc(void)
{
	return smmu_driver_hvc;
}
EXPORT_SYMBOL(get_smmu_driver_hvc);

static int smmu_stage2_mapunmap_hvc;
int get_smmu_hvc(void)
{
	return smmu_stage2_mapunmap_hvc;
}

static int smmu_debugfs_hvc;
int get_smmu_debugfs_hvc(void)
{
	return smmu_debugfs_hvc;
}

static size_t smmu_hyp_pgt_pages(void)
{
	/*
	 * SMMUv3 uses the same format as stage-2 and hence have the same memory
	 * requirements, we add extra 500 pages for L2 ste.
	 * For modules, we can't use host_s2_pgtable_pages(), so we return 1 page,
	 * and rely on the vendor passing the right commandline arg.
	 */
	if (of_find_compatible_node(NULL, NULL, "arm,smmu-v3")) {
#ifdef MODULE
		return 1;
#else
		return host_s2_pgtable_pages() + 500;
#endif
	}
	return 0;
}

static enum smmu_id get_smmu_index_from_fdt(struct device_node *node)
{
	for (int i = 0; i < SMMU_ID_MAX; i++) {
		if (strstr(node->name, smmu_str[i]))
			return i;
	}

	return SMMU_ID_MAX;
}

static bool get_device_reg(struct device_node *node, unsigned int *reg_start, unsigned int *reg_size)
{
	int array_size = 0;
	unsigned int reg[4] = { 0U };

	array_size = of_property_count_u32_elems(node, "reg");
	if (array_size < 0)
		return false;

	if (of_property_read_u32_array(node, "reg", reg, array_size)) {
		pr_info("%s: read reg value fail\n", __func__);
		return false;
	}

	*reg_start = reg[1];
	*reg_size = reg[3];

	return true;
}

static int xring_smmu_device_fdt_probe(struct device_node *node, struct hyp_arm_smmu_v3_device_pv *smmu)
{
	u32 reg;
	bool coherent;
	int ret;

	if (!node || !smmu) {
		pr_err("arm smmu-v3 node is null\n");
		return -EINVAL;
	}

	coherent = smmu->common.features & ARM_SMMU_FEAT_COHERENCY;

	/* IDR0 */
	ret = of_property_read_u32(node, "ARM_SMMU_IDR0", &reg);
	if (ret < 0) {
		pr_err("%s: ARM_SMMU_IDR0 fail\n", __func__);
		return -EINVAL;
	}

	/* 2-level structures */
	if (FIELD_GET(IDR0_ST_LVL, reg) == IDR0_ST_LVL_2LVL)
		smmu->common.features |= ARM_SMMU_FEAT_2_LVL_STRTAB;

	if (reg & IDR0_CD2L)
		smmu->common.features |= ARM_SMMU_FEAT_2_LVL_CDTAB;

	/*
	 * Translation table endianness.
	 * We currently require the same endianness as the CPU, but this
	 * could be changed later by adding a new IO_PGTABLE_QUIRK.
	 */
	switch (FIELD_GET(IDR0_TTENDIAN, reg)) {
	case IDR0_TTENDIAN_MIXED:
		smmu->common.features |= ARM_SMMU_FEAT_TT_LE | ARM_SMMU_FEAT_TT_BE;
		break;
#ifdef __BIG_ENDIAN
	case IDR0_TTENDIAN_BE:
		smmu->common.features |= ARM_SMMU_FEAT_TT_BE;
		break;
#else
	case IDR0_TTENDIAN_LE:
		smmu->common.features |= ARM_SMMU_FEAT_TT_LE;
		break;
#endif
	default:
		pr_err("%s: unknown/unsupported TT endianness!\n", __func__);
		return -ENXIO;
	}

	/* Boolean feature flags */
	if (IS_ENABLED(CONFIG_PCI_PRI) && reg & IDR0_PRI)
		smmu->common.features |= ARM_SMMU_FEAT_PRI;

	if (IS_ENABLED(CONFIG_PCI_ATS) && reg & IDR0_ATS)
		smmu->common.features |= ARM_SMMU_FEAT_ATS;

	if (reg & IDR0_SEV)
		smmu->common.features |= ARM_SMMU_FEAT_SEV;

	if (reg & IDR0_HYP) {
		smmu->common.features |= ARM_SMMU_FEAT_HYP;
		if (cpus_have_cap(ARM64_HAS_VIRT_HOST_EXTN))
			smmu->common.features |= ARM_SMMU_FEAT_E2H;
	}

	/*
	 * The coherency feature as set by FW is used in preference to the ID
	 * register, but warn on mismatch.
	 */
	if (!!(reg & IDR0_COHACC) != coherent)
		pr_warn("%s: IDR0.COHACC overridden by FW configuration (%s)\n",
			__func__, coherent ? "true" : "false");

	switch (FIELD_GET(IDR0_STALL_MODEL, reg)) {
	case IDR0_STALL_MODEL_FORCE:
		smmu->common.features |= ARM_SMMU_FEAT_STALL_FORCE;
		fallthrough;
	case IDR0_STALL_MODEL_STALL:
		smmu->common.features |= ARM_SMMU_FEAT_STALLS;
	}

	if (reg & IDR0_S1P)
		smmu->common.features |= ARM_SMMU_FEAT_TRANS_S1;

	if (reg & IDR0_S2P)
		smmu->common.features |= ARM_SMMU_FEAT_TRANS_S2;

	if (!(reg & (IDR0_S1P | IDR0_S2P))) {
		pr_err("%s: no translation support!\n", __func__);
		return -ENXIO;
	}

	/* We only support the AArch64 table format at present */
	switch (FIELD_GET(IDR0_TTF, reg)) {
	case IDR0_TTF_AARCH32_64:
		smmu->common.ias = 40;
		fallthrough;
	case IDR0_TTF_AARCH64:
		break;
	default:
		pr_err("%s: AArch64 table format not supported!\n", __func__);
		return -ENXIO;
	}

	/* ASID/VMID sizes */
	// smmu->asid_bits = reg & IDR0_ASID16 ? 16 : 8;
	// smmu->vmid_bits = reg & IDR0_VMID16 ? 16 : 8;

	/* IDR1 */
	ret = of_property_read_u32(node, "ARM_SMMU_IDR1", &reg);
	if (ret < 0) {
		pr_err("%s: ARM_SMMU_IDR1 fail\n", __func__);
		return -EINVAL;
	}

	if (reg & (IDR1_TABLES_PRESET | IDR1_QUEUES_PRESET | IDR1_REL)) {
		pr_err("%s: embedded implementation not supported\n", __func__);
		return -ENXIO;
	}

	/* Queue sizes, capped to ensure natural alignment */
	smmu->common.cmdq.llq.max_n_shift = min_t(u32, CMDQ_MAX_SZ_SHIFT,
					     FIELD_GET(IDR1_CMDQS, reg));
	if (smmu->common.cmdq.llq.max_n_shift <= ilog2(CMDQ_BATCH_ENTRIES)) {
		/*
		 * We don't support splitting up batches, so one batch of
		 * commands plus an extra sync needs to fit inside the command
		 * queue. There's also no way we can handle the weird alignment
		 * restrictions on the base pointer for a unit-length queue.
		 */
		pr_err("%s: command queue size <= %d entries not supported\n",
			__func__, CMDQ_BATCH_ENTRIES);
		return -ENXIO;
	}

	smmu->evtq.llq.max_n_shift = min_t(u32, EVTQ_MAX_SZ_SHIFT,
					     FIELD_GET(IDR1_EVTQS, reg));
	smmu->priq.llq.max_n_shift = min_t(u32, PRIQ_MAX_SZ_SHIFT,
					     FIELD_GET(IDR1_PRIQS, reg));

	/* SID/SSID sizes */
	smmu->ssid_bits = FIELD_GET(IDR1_SSIDSIZE, reg);
	smmu->sid_bits = FIELD_GET(IDR1_SIDSIZE, reg);

	/*
	 * If the SMMU supports fewer bits than would fill a single L2 stream
	 * table, use a linear table instead.
	 */
	if (smmu->sid_bits <= STRTAB_SPLIT)
		smmu->common.features &= ~ARM_SMMU_FEAT_2_LVL_STRTAB;

	/* IDR3 */
	ret = of_property_read_u32(node, "ARM_SMMU_IDR3", &reg);
	if (ret < 0) {
		pr_err("%s: ARM_SMMU_IDR3 fail\n", __func__);
		return -EINVAL;
	}

	if (FIELD_GET(IDR3_RIL, reg))
		smmu->common.features |= ARM_SMMU_FEAT_RANGE_INV;

	/* IDR5 */
	ret = of_property_read_u32(node, "ARM_SMMU_IDR5", &reg);
	if (ret < 0) {
		pr_err("%s: ARM_SMMU_IDR5 fail\n", __func__);
		return -EINVAL;
	}

	/* Maximum number of outstanding stalls */
	// smmu->evtq.max_stalls = FIELD_GET(IDR5_STALL_MAX, reg);

	/* Page sizes */
	if (reg & IDR5_GRAN64K)
		smmu->common.pgsize_bitmap |= SZ_64K | SZ_512M;
	if (reg & IDR5_GRAN16K)
		smmu->common.pgsize_bitmap |= SZ_16K | SZ_32M;
	if (reg & IDR5_GRAN4K)
		smmu->common.pgsize_bitmap |= SZ_4K | SZ_2M | SZ_1G;

	/* Input address size */
	if (FIELD_GET(IDR5_VAX, reg) == IDR5_VAX_52_BIT)
		smmu->common.features |= ARM_SMMU_FEAT_VAX;

	/* Output address size */
	switch (FIELD_GET(IDR5_OAS, reg)) {
	case IDR5_OAS_32_BIT:
		smmu->common.oas = 32;
		break;
	case IDR5_OAS_36_BIT:
		smmu->common.oas = 36;
		break;
	case IDR5_OAS_40_BIT:
		smmu->common.oas = 40;
		break;
	case IDR5_OAS_42_BIT:
		smmu->common.oas = 42;
		break;
	case IDR5_OAS_44_BIT:
		smmu->common.oas = 44;
		break;
	case IDR5_OAS_52_BIT:
		smmu->common.oas = 52;
		smmu->common.pgsize_bitmap |= 1ULL << 42; /* 4TB */
		break;
	default:
		pr_info("%s: unknown output address size. Truncating to 48-bit\n",
			__func__);
		fallthrough;
	case IDR5_OAS_48_BIT:
		smmu->common.oas = 48;
	}

	smmu->common.ias = max(smmu->common.ias, smmu->common.oas);

	pr_debug("%s: ias %lu-bit, oas %lu-bit (features 0x%08x)\n",
		__func__, smmu->common.ias, smmu->common.oas, smmu->common.features);
	return 0;
}

static int xring_kvm_smmu_init_one_queue(struct arm_smmu_queue *q,
				   size_t dwords, const char *name)
{
	size_t qsz;

	do {
		qsz = ((1 << q->llq.max_n_shift) * dwords) << 3;
		q->base = (void *)__get_free_pages(GFP_KERNEL, get_order(qsz));
		if (q->base || qsz < PAGE_SIZE)
			break;

		q->llq.max_n_shift--;
	} while (1);

	if (!q->base) {
		pr_err("%s: failed to allocate cmdqueue (0x%zx bytes) for %s\n",
			__func__, qsz, name);
		return -ENOMEM;
	}
	/* Ensure cache coherency before hardware accesses CMDQ buffer */
	xring_flush_dcache_range(q->base, qsz);

	q->base_dma = virt_to_phys(q->base);
	if (!WARN_ON(q->base_dma & (qsz - 1)))
		pr_debug("%s: allocated %u entries for %s\n",
			__func__, 1 << q->llq.max_n_shift, name);

	q->ent_dwords	= dwords;
	q->q_base  = Q_BASE_RWA;
	q->q_base |= q->base_dma & Q_BASE_ADDR_MASK;
	q->q_base |= FIELD_PREP(Q_BASE_LOG2SIZE, q->llq.max_n_shift);

	q->llq.prod = q->llq.cons = 0;
	pr_debug("%s: queue name:%s, q virt base:%llx, q phy base:0x%llx",
		__func__, name, (u64)q->base, q->base_dma);
	return 0;
}

static int xring_kvm_smmu_init_cmdq(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	int ret;

	/* cmdq */
	ret = xring_kvm_smmu_init_one_queue(&smmu->common.cmdq,
					  CMDQ_ENT_DWORDS, "cmdq");
	if (ret)
		pr_err("%s: failed to init cmdq\n", __func__);

	return ret;
}

static int xring_kvm_smmu_init_strtab_2lvl(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	pr_err("%s: Now we don't support 2lvl", __func__);
	return -ENOTSUPP;
}

static int xring_kvm_smmu_init_strtab_linear(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	void *strtab;
	size_t size;
	struct arm_smmu_strtab_cfg *cfg = &smmu->common.strtab_cfg;

	size = (1 << smmu->sid_bits) * (STRTAB_STE_DWORDS << 3);
	strtab = (void *)__get_free_pages(GFP_KERNEL, get_order(size));
	if (!strtab) {
		pr_err("%s: failed to allocate linear stream table (%ld bytes)\n",
			__func__, size);
		return -ENOMEM;
	}

	/* Ensure dirty cache lines from host are written to RAM before
	 * donating pages to hypervisor. Without this, host's cached data
	 * may be evicted after donation and overwrite STE config written
	 * by hyp, causing SMMU hardware to read invalid STE data.
	 */
	xring_flush_dcache_range(strtab, size);

	cfg->linear.table = strtab;
	cfg->linear.ste_dma = virt_to_phys(strtab);
	cfg->linear.num_ents = 1 << smmu->sid_bits;

	pr_debug("%s: strtab base: 0x%llx, 0x%llx, size:%ld strtab_num_entries:%u\n",
			__func__, (u64)cfg->linear.table, cfg->linear.ste_dma, size, cfg->linear.num_ents);

	return 0;
}

static int xring_kvm_smmu_init_strtab(struct hyp_arm_smmu_v3_device_pv *smmu)
{
	// u64 reg;
	int ret;

	if (smmu->common.features & ARM_SMMU_FEAT_2_LVL_STRTAB)
		ret = xring_kvm_smmu_init_strtab_2lvl(smmu);
	else
		ret = xring_kvm_smmu_init_strtab_linear(smmu);

	/* Set the strtab base address */
	// reg  = smmu->common.strtab_cfg.strtab_dma & STRTAB_BASE_ADDR_MASK;
	// reg |= STRTAB_BASE_RA;
	// smmu->common.strtab_cfg.strtab_base = reg;

	return ret;
}

static int get_dev_nums_by_alias(struct device_node *alias_node)
{
	u32 smmu_num = 0;
	int ret;

	ret = of_property_read_u32(alias_node, "xrsmmu_num", &smmu_num);
	if (ret < 0) {
		pr_err("%s: get smmu num by alias failed\n", __func__);
		return ret;
	}

	if (smmu_num > SMMU_ID_MAX) {
		pr_err("%s: smmu num is too big, please check\n", __func__);
		return -EINVAL;
	}
	return smmu_num;
}

static struct device_node *get_dev_node_by_alias(struct device_node *alias_node,
				unsigned int i)
{
	char name[16] = "";
	const char *path = NULL;
	struct device_node *node = NULL;

	if (snprintf(name, 16, "xrsmmu%d", i) < 0)
		return node;

	if (!of_property_read_string(alias_node, name, &path))
		node = of_find_node_by_path(path);
	else
		pr_info("%s: search device node by aliases name :%s fail\n",
			__func__, name);
	return node;
}

static int xring_kvm_smmu_device_probe(struct device_node *smmu_alias_np)
{
	int ret;
	struct hyp_arm_smmu_v3_device_pv *hyp_smmu = NULL;
	enum smmu_id smmu_dev_id;
	unsigned int mmio_addr;
	unsigned int mmio_size;
	struct device_node *np = NULL;

	for (unsigned int i = 0; i < SMMU_ID_MAX; i++) {
		np = get_dev_node_by_alias(smmu_alias_np, i);
		if (np == NULL)
			continue;

		if (kvm_arm_smmu_cur >= kvm_arm_smmu_count) {
			pr_err("%s: probe smmu not match smmu_count\n", __func__);
			return -ENOSPC;
		}
		hyp_smmu = &kvm_arm_smmu_array[kvm_arm_smmu_cur];

		ret = get_device_reg(np, &mmio_addr, &mmio_size);
		if (!ret) {
			pr_err("%s: get smmu device reg failed\n", __func__);
			return ret;
		}

		smmu_dev_id = get_smmu_index_from_fdt(np);
		if (smmu_dev_id == SMMU_ID_MAX) {
			pr_err("%s: get smmu device id failed\n", __func__);
			return -ENOSPC;
		}

		if (of_dma_is_coherent(np))
			hyp_smmu->common.features |= ARM_SMMU_FEAT_COHERENCY;

		ret = xring_smmu_device_fdt_probe(np, hyp_smmu);
		if (ret) {
			pr_err("%s: smmu device hw probe failed\n", __func__);
			return ret;
		}

		/* Initialise in-memory data structures */
		ret = xring_kvm_smmu_init_cmdq(hyp_smmu);
		if (ret) {
			pr_err("%s: Failed to init queues\n", __func__);
			return ret;
		}

		ret = xring_kvm_smmu_init_strtab(hyp_smmu);
		if (ret) {
			pr_err("%s: Failed to init strtab\n", __func__);
			return ret;
		}

		hyp_smmu->common.mmio_addr = mmio_addr;
		hyp_smmu->common.mmio_size = mmio_size;
		hyp_smmu->smmu_id = smmu_dev_id;

		kvm_arm_smmu_cur++;
		pr_debug("%s: smmu_dev_id:%d mmio:0x%x size:%u\n",
			__func__, smmu_dev_id, mmio_addr, mmio_size);
	}
	return 0;
}

static void all_vm_no_map_set(struct device_node *node)
{
	phys_addr_t base, size;
	unsigned int property_size, property_set, i, offset;

	if (of_get_property(node, "vm-no-map-ranges", &property_size)) {
		property_set = property_size / (sizeof(unsigned int) * 4);
		for (i = 0; i < property_set; i++) {
			offset = i * 2;
			if (of_property_read_u64_index(node, "vm-no-map-ranges",
						       offset, &base))
				break;
			if (of_property_read_u64_index(node, "vm-no-map-ranges",
						       offset + 1, &size))
				break;

			xring_kvm_smmu_vms->idt_no_map[i].base = base;
			xring_kvm_smmu_vms->idt_no_map[i].size = size;
			pr_debug("%s: vm-no-map-ranges base: %llx size: %llx\n", __func__,
					xring_kvm_smmu_vms->idt_no_map[i].base,
					xring_kvm_smmu_vms->idt_no_map[i].size);
		}
		xring_kvm_smmu_vms->idt_no_map_num = property_set;
	}
}

static void s2_bypass_sid_set(struct device_node *node)
{
	uint8_t property_array[BYPASS_SID_MAX] = { 0U };
	int array_size = 0;
	int ret = 0;

	array_size = of_property_count_u8_elems(node, "s2-bypass-sid");

	if (array_size <= 0)
		pr_info("%s: s2-bypass-sid property is none\n", __func__);
	else if	(array_size > BYPASS_SID_MAX)
		pr_err("%s: s2-bypass-sid property is too large\n", __func__);
	else {
		ret = of_property_read_u8_array(node, "s2-bypass-sid",
						 property_array, array_size);
		if (ret < 0)
			pr_err("%s: get s2-bypass-sid failed\n", __func__);
		else {
			for (int i = 0; i < array_size; i++) {
				xring_kvm_smmu_vms->s2_bypass_sid[i] = property_array[i];
				pr_debug("%s: s2-bypass-sid: %d\n", __func__,
					xring_kvm_smmu_vms->s2_bypass_sid[i]);
			}
			xring_kvm_smmu_vms->s2_bypass_sid_num = array_size;
		}
	}
}

static void vm_sid_set(struct device_node *node, uint8_t vmidx)
{
	uint8_t property_array[VM_SID_MAX] = { 0U };
	int array_size = 0;
	int ret = 0;

	for (int i = 0; i < SMMU_ID_MAX; i++) {
		array_size = of_property_count_u8_elems(node, smmu_str[i]);
		if (array_size <= 0)
			continue;

		if (array_size > VM_SID_MAX) {
			pr_err("%s: vmid: %d %s sid property is too large\n",
					__func__, vmidx, smmu_str[i]);
			continue;
		}
		ret = of_property_read_u8_array(node, smmu_str[i], property_array, array_size);
		if (ret < 0)
			pr_err("%s: vmid: %d get %s sid failed\n", __func__, vmidx, smmu_str[i]);
		else {
			for (int j = 0; j < array_size; j++) {
				xring_kvm_smmu_vms->vms[vmidx].sid[i][j] = property_array[j];
				pr_debug("%s: vmidx: %d %s sid: %d\n",
					__func__, vmidx, smmu_str[i],
					xring_kvm_smmu_vms->vms[vmidx].sid[i][j]);
			}
			xring_kvm_smmu_vms->vms[vmidx].sid_num[i] = array_size;
		}
	}
}

static void vm_idmap_mode_set(struct device_node *node, uint8_t vmidx)
{
	int ret;
	unsigned int property_value;

	ret = of_property_read_u32(node, "identity-map-mode", &property_value);
	if (ret) {
		pr_info("%s: vmidx: %d identity-map-mode is none\n", __func__, vmidx);
		return;
	}

	xring_kvm_smmu_vms->vms[vmidx].identity_map_mode = property_value;
	pr_debug("%s: vmidx: %d idmap_map_mode: %d\n", __func__,
			vmidx, xring_kvm_smmu_vms->vms[vmidx].identity_map_mode);
}

static void vm_idmap_set(struct device_node *node, uint8_t vmidx)
{
	phys_addr_t base, size;
	unsigned int property_size, property_set, i, offset;

	if (of_get_property(node, "identity-map", &property_size)) {
		property_set = property_size / (sizeof(unsigned int) * 4);
		for (i = 0; i < property_set; i++) {
			offset = i * 2;
			if (of_property_read_u64_index(node, "identity-map",
						       offset, &base))
				break;

			if (of_property_read_u64_index(node, "identity-map",
						       offset + 1, &size))
				break;

			xring_kvm_smmu_vms->vms[vmidx].identity_map[i].base = base;
			xring_kvm_smmu_vms->vms[vmidx].identity_map[i].size = size;

			pr_debug("%s: vmidx: %d identity_map base: %llx size: %llx\n",
			__func__, vmidx,
			xring_kvm_smmu_vms->vms[vmidx].identity_map[i].base,
			xring_kvm_smmu_vms->vms[vmidx].identity_map[i].size);
		}
		xring_kvm_smmu_vms->vms[vmidx].identity_map_num = property_set;
	}
}

static void vm_idunmap_set(struct device_node *node, uint8_t vmidx)
{
	phys_addr_t base, size;
	unsigned int property_size, property_set, i, offset;

	if (of_get_property(node, "identity-unmap", &property_size)) {
		property_set = property_size / (sizeof(unsigned int) * 4);
		for (i = 0; i < property_set; i++) {
			offset = i * 2;
			if (of_property_read_u64_index(node, "identity-unmap",
						       offset, &base))
				break;
			if (of_property_read_u64_index(node, "identity-unmap",
						       offset + 1, &size))
				break;

			xring_kvm_smmu_vms->vms[vmidx].identity_unmap[i].base = base;
			xring_kvm_smmu_vms->vms[vmidx].identity_unmap[i].size = size;

			pr_debug("%s: vmidx: %d identity_unmap base: %llx size: %llx\n", __func__,
			vmidx, xring_kvm_smmu_vms->vms[vmidx].identity_unmap[i].base,
			xring_kvm_smmu_vms->vms[vmidx].identity_unmap[i].size);
		}
		xring_kvm_smmu_vms->vms[vmidx].identity_unmap_num = property_set;
	}
}

static int xring_isp_faceid_cma_get(phys_addr_t *base, phys_addr_t *size)
{
	struct reserved_mem *rmem;
	struct device_node *np;

	np = of_find_node_by_path("/reserved-memory/xring_isp_faceid");
	if (!np) {
		pr_err("%s: xring_isp_faceid node is null\n", __func__);
		return -ENODEV;
	}

	rmem = of_reserved_mem_lookup(np);
	of_node_put(np);
	if (!rmem) {
		pr_err("%s: xring_isp_faceid rmem is null\n", __func__);
		return -ENODEV;
	}

	*base = rmem->base;
	*size = rmem->size;
	pr_debug("xring isp faceid cma base: 0x%llx, size: 0x%llx\n", *base, *size);

	return 0;
}

static int xring_kvm_smmu_vminfo_probe(struct device_node *smmu_vms_np)
{
	struct device_node *child = NULL;
	uint8_t vm_num;
	phys_addr_t base, size;
	uint8_t idx;
	int ret;

	if (!smmu_vms_np) {
		pr_err("%s: smmu_vms_np is null\n", __func__);
		return -EINVAL;
	}

	all_vm_no_map_set(smmu_vms_np);
	s2_bypass_sid_set(smmu_vms_np);

	/* set each vm specific info */
	vm_num = 0;
	for_each_child_of_node(smmu_vms_np, child) {
		if (vm_num >= VMID_MAX) {
			pr_err("%s: vm_num is out of range\n", __func__);
			return -EINVAL;
		}
		/* Probe vm info and provide those info to HYP */
		vm_sid_set(child, vm_num);
		vm_idmap_mode_set(child, vm_num);
		vm_idmap_set(child, vm_num);
		vm_idunmap_set(child, vm_num);
		if (vm_num == VM_DRM) {
			ret = xring_isp_faceid_cma_get(&base, &size);
			if (ret)
				return ret;

			idx = xring_kvm_smmu_vms->vms[VM_DRM].identity_unmap_num++;
			xring_kvm_smmu_vms->vms[VM_DRM].identity_unmap[idx].base = base;
			xring_kvm_smmu_vms->vms[VM_DRM].identity_unmap[idx].size = size;
		}
		vm_num++;
	}
	if (!vm_num)
		pr_err("%s: vm_num is zero\n", __func__);

	xring_kvm_smmu_vms->vm_num = vm_num;

	return 0;
}

static int xring_kvm_smmu_array_alloc(struct device_node *smmu_alias_np)
{
	int smmu_order;
	int ret;

	ret = get_dev_nums_by_alias(smmu_alias_np);
	if (ret <= 0)
		return -EINVAL;

	kvm_arm_smmu_count = ret;

	/* Allocate the parameter list shared with the hypervisor */
	smmu_order = get_order(kvm_arm_smmu_count * sizeof(*kvm_arm_smmu_array));
	kvm_arm_smmu_array = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO,
						      smmu_order);
	if (!kvm_arm_smmu_array)
		return -ENOMEM;

	return 0;
}

static void xring_kvm_smmu_array_free(void)
{
	int smmu_order;

	smmu_order = get_order(kvm_arm_smmu_count * sizeof(*kvm_arm_smmu_array));
	free_pages((unsigned long)kvm_arm_smmu_array, smmu_order);
}

static int xring_kvm_smmu_vms_alloc(void)
{
	/* Allocate the parameter list shared with the hypervisor */
	xring_kvm_smmu_vms = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO,
						      get_order(sizeof(*xring_kvm_smmu_vms)));
	if (!xring_kvm_smmu_vms)
		return -ENOMEM;

	return 0;
}

static void xring_kvm_smmu_vms_free(void)
{
	int smmu_vms_order = get_order(sizeof(*xring_kvm_smmu_vms));

	free_pages((unsigned long)xring_kvm_smmu_vms, smmu_vms_order);
}

static int xring_kvm_register_hvc(void)
{
	int ret;

	ret =  pkvm_register_el2_mod_call(kvm_nvhe_sym(smmu_driver_hyp_hvc));
	if (ret < 0)
		return ret;
	smmu_driver_hvc = ret;

	ret =  pkvm_register_el2_mod_call(kvm_nvhe_sym(smmu_stage2_mapunmap_hyp_hvc));
	if (ret < 0)
		return ret;
	smmu_stage2_mapunmap_hvc = ret;

	ret =  pkvm_register_el2_mod_call(kvm_nvhe_sym(smmu_debugfs_hyp_hvc));
	if (ret < 0)
		return ret;
	smmu_debugfs_hvc = ret;

	return 0;
}

static int kvm_arm_smmu_v3_init_drv(void)
{
	int ret;
	struct device_node *smmu_alias_np = NULL;
	struct device_node *smmu_vms_np = NULL;

	smmu_alias_np = of_find_compatible_node(NULL, NULL, "xring,smmu_aliases");
	if (!smmu_alias_np) {
		pr_err("%s: search smmu alias fail\n", __func__);
		return -ENODEV;
	}

	smmu_vms_np = of_find_compatible_node(NULL, NULL, "xring,smmu-hyp-vms");
	if (!smmu_vms_np) {
		pr_err("%s: search smmu alias fail\n", __func__);
		return -ENODEV;
	}

	/*
	 * Check whether any device owned by the host is behind an SMMU.
	 */
	ret = xring_kvm_smmu_array_alloc(smmu_alias_np);
	if (ret || !kvm_arm_smmu_count) {
		pr_err("%s: Failed to alloc smmu_array %d or kvm_arm_smmu_count %lu\n",
			__func__, ret, kvm_arm_smmu_count);
		return ret;
	}

	ret = xring_kvm_smmu_device_probe(smmu_alias_np);
	if (ret) {
		pr_err("%s: Failed to probe smmu devices: %d\n", __func__, ret);
		goto err_free_smmu_array;
	}

	if (kvm_arm_smmu_cur != kvm_arm_smmu_count) {
		/* A device exists but failed to probe */
		pr_err("%s: A device exists but failed to probe\n", __func__);
		ret = -EUNATCH;
		goto err_free_smmu_array;
	}

	ret = xring_kvm_smmu_vms_alloc();
	if (ret) {
		pr_err("%s: Failed to alloc smmu_vms %d\n", __func__, ret);
		goto err_free_smmu_array;
	}

	ret = xring_kvm_smmu_vminfo_probe(smmu_vms_np);
	if (ret) {
		pr_err("%s: Failed to probe smmu_vminfo %d\n", __func__, ret);
		goto err_free_vms;
	}

	ret = xring_kvm_smmu_debugfs_init(xring_kvm_smmu_vms);
	if (ret) {
		pr_err("%s: Failed to init smmu debugfs %d\n", __func__, ret);
		goto err_free_vms;
	}

	/*
	 * These variables are stored in the nVHE image, and won't be accessible
	 * after KVM initialization. Ownership of kvm_arm_smmu_array will be
	 * transferred to the hypervisor as well.
	 */
	kvm_hyp_arm_smmu_v3_pv_smmus = kvm_arm_smmu_array;
	kvm_hyp_arm_smmu_v3_pv_count = kvm_arm_smmu_count;
	xring_hyp_smmu_vms = xring_kvm_smmu_vms;

	ret = kvm_iommu_register_hyp_ops(ksym_ref_addr_nvhe(smmu_pv_ops), &hyp_drv_id);
	if (ret)
		goto err_debugfs_exit;

	ret = xring_kvm_register_hvc();
	if (ret) {
		pr_err("%s: Failed to register hvc: %d\n", __func__, ret);
		goto err_debugfs_exit;
	}

	return 0;

err_debugfs_exit:
	xring_kvm_smmu_debugfs_exit();
err_free_vms:
	xring_kvm_smmu_vms_free();
err_free_smmu_array:
	xring_kvm_smmu_array_free();
	return ret;
}

static int kvm_arm_v3_id_by_of(struct device_node *np, pkvm_handle_t *out_id)
{
	enum smmu_id smmu_dev_id;

	smmu_dev_id = get_smmu_index_from_fdt(np);
	if (smmu_dev_id == SMMU_ID_MAX) {
		pr_err("%s: get smmu id by of failed\n", __func__);
		return -ENODEV;
	}

	*out_id = smmu_dev_id;
	return 0;
}

static int kvm_arm_smmu_v3_num_ids(struct device *dev)
{
	struct iommu_fwspec *fwspec = dev_iommu_fwspec_get(dev);

	if (!fwspec)
		return 0;

	return fwspec->num_ids;
}

static int kvm_arm_smmu_v3_device_id(struct device *dev, u32 idx,
				     pkvm_handle_t *out_iommu, u32 *out_sid)
{
	struct iommu_fwspec *fwspec = dev_iommu_fwspec_get(dev);
	struct arm_smmu_master *master = dev_iommu_priv_get(dev);
	int ret;

	if (!fwspec || !master)
		return -ENODEV;
	if (idx >= fwspec->num_ids)
		return -ENOENT;

	ret = kvm_arm_v3_id_by_of(master->smmu->dev->of_node, out_iommu);
	if (ret) {
		pr_err("%s: get smmu device id failed\n", __func__);
		return -ENODEV;
	}

	*out_sid = fwspec->ids[idx];

	return 0;
}

static int kvm_arm_smmu_v3_endpoint(struct of_phandle_args *iommu_spec,
					 u64 *out_endpoint)
{
	if (!iommu_spec || !out_endpoint)
		return -EINVAL;

	*out_endpoint = iommu_spec->args[0];

	return 0;
}

static struct kvm_iommu_driver kvm_smmu_v3_ops = {
	.init_driver = kvm_arm_smmu_v3_init_drv,
	.get_iommu_id_by_of = kvm_arm_v3_id_by_of,
	.get_device_iommu_num_ids = kvm_arm_smmu_v3_num_ids,
	.get_device_iommu_id = kvm_arm_smmu_v3_device_id,
	.get_iommu_endpoint = kvm_arm_smmu_v3_endpoint,
};

static int kvm_arm_smmu_v3_register(void)
{
	int ret;

	if (!is_protected_kvm_enabled())
		return 0;

#ifdef MODULE
	ret = pkvm_load_el2_module(kvm_nvhe_sym(smmu_init_hyp_module));
	if (ret) {
		pr_err("Failed to load SMMUv3 IOMMU EL2 module: %d\n", ret);
		return ret;
	}
#endif

	return kvm_iommu_register_driver(&kvm_smmu_v3_ops, smmu_hyp_pgt_pages());
};

/*
 * Register must be run before de-privliage before kvm_iommu_init_driver
 * for module case, it should be loaded using pKVM early loading which
 * loads it before this point.
 * For builtin drivers we use core_initcall
 */
#ifdef MODULE
module_init(kvm_arm_smmu_v3_register);
#else
core_initcall(kvm_arm_smmu_v3_register);
#endif
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("xring pkvm smmu");
