// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "../flowctrl_vote_internal.h"

#undef pr_fmt
#define pr_fmt(fmt) "[flowctrl_vote]:%s:%d " fmt, __func__, __LINE__

int xring_flowctrl_vote_platform_init(struct platform_device *pdev)
{
	pr_info("O1 platform init\n");
	return 0;
}

void xring_flowctrl_vote_platform_exit(void)
{
	pr_info("O1 platform exit\n");
}


int xring_flowctrl_vote_process(unsigned int vote_id)
{
	struct arm_smccc_res res = {0xff};

	arm_smccc_smc(FID_BL31_PERF_FLOWCTRL_VOTE, vote_id, 0, 0, 0, 0, 0, 0, &res);

	pr_info("SMC call done, vote_id=%d\n", vote_id);

	return 0;
}
