/* SPDX-License-Identifier: GPL-2.0 */
/*
 * SMMU pagetable dump.
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __KVM_XRING_SMMU_DEBUGFS_H__
#define __KVM_XRING_SMMU_DEBUGFS_H__

extern const char *smmu_str[SMMU_ID_MAX];

extern int get_smmu_debugfs_hvc(void);

int xring_kvm_smmu_debugfs_init(struct hyp_smmu_vms *hyp_vms);
void xring_kvm_smmu_debugfs_exit(void);

#endif /* __KVM_XRING_SMMU_DEBUGFS_H__ */
