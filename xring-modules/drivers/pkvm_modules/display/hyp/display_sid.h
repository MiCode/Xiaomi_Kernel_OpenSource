/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: EL2 DISPLAY dpu sid config
 * Create time: 2025-10-21
 */

#ifndef __DISPLAY_SID_H
#define __DISPLAY_SID_H

#include <asm/kvm_pkvm_module.h>

enum dpu_smmu_enable_type {
	INIT_NML_STAGE_TWO,
	STREAM_BYPASS,
};

void dpu_rch_sid_config(unsigned long dpu_sid_config_start_addr,
		uint32_t rch_id, bool flag);

void dpu_wb_sid_config(unsigned long dpu_sid_config_start_addr,
		uint32_t wb_id, bool flag);

void veu_sid_config(unsigned long dpu_sid_config_start_addr, bool flag);

void dpu_sid_config(const struct pkvm_module_ops *ops,
		    unsigned long dpu_sid_config_start_addr, uint32_t type);

#endif
