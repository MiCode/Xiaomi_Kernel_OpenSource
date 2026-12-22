// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2021 ARM Ltd.
 */

#include <linux/printk.h>

#include "common.h"

/*
 * The ffa_fn prototype (see common.h) is defined by the FF-A driver's
 * invocation convention and expects the SMCCC register snapshot to be passed
 * by value. The 144-byte struct is copied onto the stack once here and then
 * forwarded to arm_smccc_1_2_{smc,hvc}() by reference. Changing the prototype
 * would require touching every invoke_ffa_fn() call site, so the pass-by-value
 * Coverity warning is suppressed for these two wrappers only.
 */
static void __arm_ffa_fn_smc(ffa_value_t args, ffa_value_t *res)
{
	arm_smccc_1_2_smc(&args, res);
}

static void __arm_ffa_fn_hvc(ffa_value_t args, ffa_value_t *res)
{
	arm_smccc_1_2_hvc(&args, res);
}

int __init ffa_transport_init(ffa_fn **invoke_ffa_fn)
{
	enum arm_smccc_conduit conduit;

	if (arm_smccc_get_version() < ARM_SMCCC_VERSION_1_2)
		return -EOPNOTSUPP;

	conduit = arm_smccc_1_1_get_conduit();
	if (conduit == SMCCC_CONDUIT_NONE) {
		pr_err("%s: invalid SMCCC conduit\n", __func__);
		return -EOPNOTSUPP;
	}

	if (conduit == SMCCC_CONDUIT_SMC)
		*invoke_ffa_fn = __arm_ffa_fn_smc;
	else
		*invoke_ffa_fn = __arm_ffa_fn_hvc;

	return 0;
}
