/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 */
#ifndef __DISPLAY_HVC_H__
#define __DISPLAY_HVC_H__

#include <linux/arm-smccc.h>
#include <asm/kvm_asm.h>

#define display_el2_mod_call(id, ...)			\
	do { \
		struct arm_smccc_res res; \
		arm_smccc_1_1_hvc(KVM_HOST_SMCCC_ID(id), ##__VA_ARGS__, &res); \
		WARN_ON(res.a0 != SMCCC_RET_SUCCESS); \
	} while (0)

extern int get_display_driver_hvc(void);

#endif
