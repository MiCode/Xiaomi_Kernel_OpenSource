/* SPDX-License-Identifier: GPL-2.0 */
#ifndef __KVM_ARM_SMMU_V3_H
#define __KVM_ARM_SMMU_V3_H

#include <asm/kvm_asm.h>

#ifdef __KVM_NVHE_HYPERVISOR__
#include <nvhe/spinlock.h>
#endif

#include <kvm/power_domain.h>

#include "arm-smmu-v3.h"

/*
 * Parameters from the trusted host:
 * @mmio_addr		base address of the SMMU registers
 * @mmio_size		size of the registers resource
 * @features		Features of SMMUv3, subset of the main driver
 *
 * Other members are filled and used at runtime by the SMMU driver.
 * @base		Virtual address of SMMU registers
 * @ias			IPA size
 * @oas			PA size
 * @pgsize_bitmap	Supported page sizes
 * @lock		Lock to protect SMMU
 * @cmdq		CMDQ as observed by HW
 * @strtab_cfg		Stream table as seen by HW
 */
struct hyp_arm_smmu_v3_device {
	phys_addr_t		mmio_addr;
	size_t			mmio_size;
	void __iomem		*base;
	u32			features;
	unsigned long		ias;
	unsigned long		oas;
	unsigned long		pgsize_bitmap;
	u32			lock;
	struct arm_smmu_queue	cmdq;
	struct arm_smmu_strtab_cfg strtab_cfg;
};

struct hyp_arm_smmu_v3_device_pv {
	struct hyp_arm_smmu_v3_device common;
	struct arm_smmu_queue		evtq;
	struct arm_smmu_queue		priq;
	u32				sid_bits;
	u32				ssid_bits;
	bool				power_is_off;
	struct kvm_power_domain		power_domain;
	unsigned long			idmap_ref;
	u64			host_base;
	u64			host_page1;
	int		smmu_id;
};

#define VM_SID_MAX (32)
#define BYPASS_SID_MAX (16)
#define SMMU_MAP_UNMAP_REGION_MAX (16)

enum vm_id {
	VM_HOST,
	VM_DRM,
	VM_TEE,
	VMID_MAX,
};

enum smmu_id {
	SMMU_MEDIA1 = 0,
	SMMU_DPU,
	SMMU_HSS2,
	SMMU_GPU,
	SMMU_PERI,
	SMMU_MEDIA2,
	SMMU_NPU,
	SMMU_NPU_B,
	SMMU_ID_MAX,
};

struct ipa_range {
	uint64_t base;
	uint64_t size;
};

struct smmu_vm {
	uint8_t sid_num[SMMU_ID_MAX];
	uint8_t sid[SMMU_ID_MAX][VM_SID_MAX];
	uint8_t identity_map_mode;
	uint8_t identity_map_num;
	struct ipa_range identity_map[SMMU_MAP_UNMAP_REGION_MAX];
	uint8_t identity_unmap_num;
	struct ipa_range identity_unmap[SMMU_MAP_UNMAP_REGION_MAX];
};

struct hyp_smmu_vms {
	uint8_t vm_num;
	struct smmu_vm vms[VMID_MAX];
	uint8_t idt_no_map_num;
	struct ipa_range idt_no_map[SMMU_MAP_UNMAP_REGION_MAX];
	uint8_t s2_bypass_sid_num;
	uint8_t s2_bypass_sid[BYPASS_SID_MAX];
};

extern size_t kvm_nvhe_sym(kvm_hyp_arm_smmu_v3_pv_count);
#define kvm_hyp_arm_smmu_v3_pv_count kvm_nvhe_sym(kvm_hyp_arm_smmu_v3_pv_count)

extern struct hyp_arm_smmu_v3_device_pv *kvm_nvhe_sym(kvm_hyp_arm_smmu_v3_pv_smmus);
#define kvm_hyp_arm_smmu_v3_pv_smmus kvm_nvhe_sym(kvm_hyp_arm_smmu_v3_pv_smmus)

extern struct hyp_smmu_vms *kvm_nvhe_sym(xring_hyp_smmu_vms);
#define xring_hyp_smmu_vms kvm_nvhe_sym(xring_hyp_smmu_vms)

#define CMDQ_TLBI_VMID_SHIFT 32

struct mapunmap_param {
	enum vm_id vmid;
	phys_addr_t paddr;
	size_t pgsize;
	size_t pgcount;
	size_t nents;
	unsigned long pglist_pfn;
	int pglist_pgcnt;
	int prot;
	u64 ffa_handle;
	int heap_type;
	bool is_map;
	bool use_sg;
	bool use_ffa;
};

extern void kvm_nvhe_sym(smmu_driver_hyp_hvc)(struct user_pt_regs *regs);
extern void kvm_nvhe_sym(smmu_stage2_mapunmap_hyp_hvc)(struct user_pt_regs *regs);
extern void kvm_nvhe_sym(smmu_debugfs_hyp_hvc)(struct user_pt_regs *regs);

#ifdef MODULE
int smmu_init_hyp_module(const struct pkvm_module_ops *ops);
#endif

#ifdef __KVM_NVHE_HYPERVISOR__
static inline hyp_spinlock_t *kvm_smmu_get_lock(struct hyp_arm_smmu_v3_device *smmu)
{
	/* See struct kvm_hyp_iommu */
	BUILD_BUG_ON(sizeof(smmu->lock) != sizeof(hyp_spinlock_t));
	return (hyp_spinlock_t *)(&smmu->lock);
}

static inline void kvm_smmu_lock_init(struct hyp_arm_smmu_v3_device *smmu)
{
	hyp_spin_lock_init(kvm_smmu_get_lock(smmu));
}

static inline void kvm_smmu_lock(struct hyp_arm_smmu_v3_device *smmu)
{
	hyp_spin_lock(kvm_smmu_get_lock(smmu));
}

static inline void kvm_smmu_unlock(struct hyp_arm_smmu_v3_device *smmu)
{
	hyp_spin_unlock(kvm_smmu_get_lock(smmu));
}
#endif

enum kvm_arm_smmu_domain_type {
	KVM_ARM_SMMU_DOMAIN_S1 = KVM_IOMMU_DOMAIN_ANY_TYPE,
	KVM_ARM_SMMU_DOMAIN_S2,
	KVM_ARM_SMMU_DOMAIN_MAX,
};

// peri_crg mainbus_autogt: only for GPU software constraints
#define PERI_CRG_BASE					0xDE850000
#define PERI_CRG_BASE_SIZE				0x4000
#define PERI_CRG_MAINBUS_AUTOGT_OFFSET			0x614
#define PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_BIT		(1 << 11)
#define PERI_CRG_MAINBUS_AUTOGT_PKVM_SMMU_MASK		(1 << 27)

#define PERI_CRG_MAINBUS_CLK_OFFSET			0x302c
#define PERI_CRG_MAINBUS_CLK_BIT			(1 << 0)
#define PERI_CRG_MAINBUS_CLK_ENABLE			0x1

#endif /* __KVM_ARM_SMMU_V3_H */
