// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * Description: ras driver
 */

#define pr_fmt(fmt)				 "RAS: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/arm-smccc.h>
#include <asm/daifflags.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "./ras.h"

void ras_pseudo_fault_generate(u32 err_selr_id, u32 err_type)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_RAS_FAULT_INJECT, err_selr_id, err_type, 0,
		0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("smc return fail.\n");
}
EXPORT_SYMBOL(ras_pseudo_fault_generate);

void ras_smc_interrupt_op(u64 op, u64 intr)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_RAS_INTERRUPT_OP, op, intr, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("smc return fail.\n");
}
EXPORT_SYMBOL(ras_smc_interrupt_op);

