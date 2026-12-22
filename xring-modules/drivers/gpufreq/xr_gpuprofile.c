// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <soc/xring/xr_gpuprofile.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/printk.h>

int xr_gpu_info_get(struct gpu_profile_info *info)
{
	struct arm_smccc_res res;

	if (info == NULL)
		return -EINVAL;

	arm_smccc_smc(FID_BL31_GPU_POWER_GET, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0) {
		pr_debug("get gpu power state fail\n");
		return -ECOMM;
	}

	info->gpu_exist = res.a1;
	info->gpu_subchip_on = res.a2;
	info->gpu_subsys_on = res.a3;

	return 0;
}
EXPORT_SYMBOL(xr_gpu_info_get);

int xr_gpu_profile_info_get(unsigned int dev_id, struct gpu_profile_dev_info *info)
{
	struct arm_smccc_1_2_regs para;
	struct arm_smccc_1_2_regs profile_res;

	if (info == NULL)
		return -EINVAL;

	para.a0 = FID_BL31_GPU_PROFILE_GET;
	para.a1 = dev_id;
	arm_smccc_1_2_smc(&para, &profile_res);
	if (profile_res.a0) {
		pr_debug("get gpu profile state fail\n");
		return -ECOMM;
	}

	info->gpu_max_freq_khz = profile_res.a1;
	info->gpu_min_freq_khz = profile_res.a2;
	info->gpu_freq_khz = profile_res.a3;
	info->gpu_logic_volt_mv = profile_res.a4;
	info->gpu_mem_volt_mv = profile_res.a5;

	return 0;
}
EXPORT_SYMBOL(xr_gpu_profile_info_get);
