// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: pKVM host display driver
 * Modify time: 2025-11-13
 */

#include <asm/alternative-macros.h>
#include <asm/barrier.h>
#include <asm/kvm_pkvm_module.h>
#include <asm/io.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <dt-bindings/xring/platform-specific/xhee_memory_def.h>
#include <dt-bindings/xring/common/pkvm_hvc/hvc_id.h>
#include "display_hyp.h"
#include "display_def.h"
#include "display_sid.h"

static unsigned long g_dpu_sid_config_start_addr;
const struct pkvm_module_ops *g_display_pkvm_ops;

void display_driver_hyp_hvc(struct user_pt_regs *regs)
{
	regs->regs[0] = SMCCC_RET_SUCCESS;
	switch (regs->regs[1]) {
	case FID_DPU_HVC_RCH_SID_CONFIG:
		dpu_rch_sid_config(g_dpu_sid_config_start_addr, regs->regs[2], regs->regs[3]);
		break;
	case FID_DPU_HVC_WB_SID_CONFIG:
		dpu_wb_sid_config(g_dpu_sid_config_start_addr, regs->regs[2], regs->regs[3]);
		break;
	case FID_VEU_HVC_SID_CONFIG:
		veu_sid_config(g_dpu_sid_config_start_addr, regs->regs[2]);
		break;
	case FID_DPU_HVC_SID_CONFIG:
		dpu_sid_config(g_display_pkvm_ops, g_dpu_sid_config_start_addr, regs->regs[2]);
		break;
	default:
		break;
	}
}

int display_hyp_init(const struct pkvm_module_ops *ops)
{
	int ret;

	ret = ops->create_private_mapping(DPU_SID_CONFIG_START_ADDR, DPU_SID_CONFIG_SIZE,
			PAGE_HYP_DEVICE, &g_dpu_sid_config_start_addr);
	if (ret)
		return ret;

	g_display_pkvm_ops = ops;
	ops->puts("pKVM DISPLAY EL2 init done");
	return 0;
}
