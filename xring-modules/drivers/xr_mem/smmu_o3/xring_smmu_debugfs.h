/* SPDX-License-Identifier: GPL-2.0 */
/*
 * SMMU pagetable dump.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#ifndef __XRING_SMMU_DEBUGFS_H__
#define __XRING_SMMU_DEBUGFS_H__

#include "xring_smmu.h"
#include "xring_smmu_wrapper_reg.h"

#define SMMU_INFO_MAX		8
#define SMMU_NAME_LEN		256

enum dump_type {
	DUMP_STE = 1,
	DUMP_CD = 2,
	DUMP_STRTAB = 4,
};

struct xring_smmu_debugfs_info {
	struct arm_smmu_device *smmu;
	char name[SMMU_NAME_LEN];
};

int xring_smmu_debugfs_init(struct arm_smmu_device *smmu);
void xring_smmu_debugfs_exit(void);

#endif /* __XRING_SMMU_DEBUGFS_H__ */
