// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/err.h>
#include <linux/module.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "hpc_internal.h"

int hpc_smc_set_boot_info(struct hpc_mem_info *hbm, u32 hbmsz)
{
	struct arm_smccc_res res = {0};
	struct hpc_mem_info *info;

	info = &hbm[HBM_IMG_TYPE];
	arm_smccc_smc(FID_BL31_HPC_BOOT_INFO, 0, info->size,
		info->da, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		hpcerr("set img mem info failed\n");
		return -EINVAL;
	}

	info = &hbm[HBM_IMG_TYPE + 1];
#ifdef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	arm_smccc_smc(FID_BL31_HPC_BOOT_INFO, 1, hbmsz,
		info->pa, 0, 0, 0, 0, &res);
#else
	arm_smccc_smc(FID_BL31_HPC_BOOT_INFO, 1, hbmsz,
		info->da, 0, 0, 0, 0, &res);
#endif
	if (res.a0 != 0) {
		hpcerr("set share mem info failed\n");
		return -EINVAL;
	}

	info = &hbm[HBM_HMDR_TYPE];
#ifdef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	arm_smccc_smc(FID_BL31_HPC_BOOT_INFO, 2, info->size,
		info->pa, 0, 0, 0, 0, &res);
#else
	arm_smccc_smc(FID_BL31_HPC_BOOT_INFO, 2, info->size,
		info->da, 0, 0, 0, 0, &res);
#endif
	if (res.a0 != 0) {
		hpcerr("set dfx mem info failed\n");
		return -EINVAL;
	}

	return 0;
}

int hpc_smc_boot(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_BOOT, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		hpcerr("hpc smc boot failed: %ld\n", res.a0);

	return res.a0;
}

int hpc_smc_shutdown(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_SHUTDOWN, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		hpcerr("hpc smc shutdown failed: %ld\n", res.a0);

	return res.a0;
}

int hpc_smc_bell_top_pwon(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_BELL_TOP_PWUP, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		hpcerr("hpc smc bell top pwon failed: %ld\n", res.a0);

	return res.a0;
}

int hpc_smc_bell_top_pwdn(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_BELL_TOP_PWDN, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		hpcerr("hpc smc bell top pwdn failed: %ld\n", res.a0);

	return res.a0;
}

MODULE_AUTHOR("High Performance Computing Group");
MODULE_DESCRIPTION("HPC ATF Driver");
MODULE_LICENSE("GPL v2");
