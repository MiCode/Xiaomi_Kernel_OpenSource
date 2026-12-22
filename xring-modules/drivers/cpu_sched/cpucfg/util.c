// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include <linux/printk.h>
#include <linux/errno.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "util.h"

u64 read_sysreg64(enum sysreg_id id)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_SYSREG, id, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Failed to read from sysreg id %u.\n", id);
		return 0;
	}
	return (u64)res.a1;
}

void write_sysreg64(enum sysreg_id id, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_SYSREG, id, val, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("Failed to write to sysreg id %u, val 0x%llx\n", id, val);
}

u64 read_extreg64(u32 offset)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_EXTREG, offset, 64, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Read extreg64 fail. Offset: 0x%x\n", offset);
		return -EINVAL;
	}
	return (u64)res.a1;
}

int write_extreg64(u32 offset, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_EXTREG, offset, 64, val, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Write extreg64 fail. Offset: 0x%x, val: 0x%llx\n", offset, val);
		return -EINVAL;
	}
	return 0;
}
