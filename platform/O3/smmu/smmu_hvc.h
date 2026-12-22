/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#ifndef __SMMU_HVC_H__
#define __SMMU_HVC_H__

#include <linux/arm-smccc.h>
#include <linux/iommu.h>
#include <asm/kvm_asm.h>

#define smmu_el2_mod_call(id, ...)			\
	({						\
		struct arm_smccc_res res;		\
							\
		arm_smccc_1_1_hvc(KVM_HOST_SMCCC_ID(id),\
				##__VA_ARGS__, &res);	\
		WARN_ON(res.a0 != SMCCC_RET_SUCCESS);	\
							\
		res.a1;					\
	})

enum smmu_qtype {
	SMMU_Q_TYPE_EVT,
	SMMU_Q_TYPE_PRI,
};

enum smmu_driver_hvc_type {
	SMMU_DRIVER_HVC_READL,
	SMMU_DRIVER_HVC_READQ,
	SMMU_DRIVER_HVC_WRITEL,
	SMMU_DRIVER_HVC_REC_HOST_BASE,
	SMMU_DRIVER_HVC_INIT_STRTAB,
	SMMU_DRIVER_HVC_UPDATE_QINFO,
	SMMU_DRIVER_HVC_RESET_DEVICE,
	SMMU_DRIVER_HVC_DISABLE_DEVICE,
	SMMU_DRIVER_HVC_UPDATE_STAGE1,
	SMMU_DRIVER_HVC_ISSUE_CMD,
	SMMU_DRIVER_HVC_CMDQ_READ,
	SMMU_DRIVER_HVC_CMDQ_WRITE,
	SMMU_DRIVER_HVC_GET_STE,
};

enum smmu_hvc_type {
	SMMU_HVC_S2_MAP_PAGE_DRM,
	SMMU_HVC_S2_MAP_PAGE_TEE,
	SMMU_HVC_S2_MAP_SG_DRM,
	SMMU_HVC_S2_MAP_SG_TEE,
	SMMU_HVC_S2_UNMAP_PAGE_DRM,
	SMMU_HVC_S2_UNMAP_PAGE_TEE,
	SMMU_HVC_S2_UNMAP_SG_DRM,
	SMMU_HVC_S2_UNMAP_SG_TEE,
};

enum smmu_debugfs_hvc_type {
	SMMU_HVC_DEBUGFS_GET_SID,
	SMMU_HVC_DEBUGFS_GET_STE,
	SMMU_HVC_DEBUGFS_GET_PGT,
};

extern int get_smmu_driver_hvc(void);
extern int get_smmu_hvc(void);

extern int pkvm_smmu_s2_map_pages(enum smmu_hvc_type type, phys_addr_t paddr, size_t pgsize,
				size_t pgcount, int prot, u64 ffa_handle);
extern size_t pkvm_smmu_s2_unmap_pages(enum smmu_hvc_type type, phys_addr_t paddr,
				size_t pgsize, size_t pgcount, u64 ffa_handle);
extern int pkvm_smmu_s2_map_sg(enum smmu_hvc_type type, struct sg_table *sgt,
				int prot, u64 ffa_handle);
extern size_t pkvm_smmu_s2_unmap_sg(enum smmu_hvc_type type, struct sg_table *sgt,
				u64 ffa_handle);

extern int xring_smmu_s2_map_pages_host(phys_addr_t paddr,
			  size_t pgsize, size_t pgcount, int prot);
extern size_t xring_smmu_s2_unmap_pages_host(phys_addr_t paddr,
			  size_t pgsize, size_t pgcount);
extern int xring_smmu_s2_map_sg_host(unsigned long pglist_pfn,
			  int pglist_pgcnt, size_t pgsize, size_t nents, int prot);
extern size_t xring_smmu_s2_unmap_sg_host(unsigned long pglist_pfn,
			  int pglist_pgcnt, size_t pgsize, size_t nents);
#endif
