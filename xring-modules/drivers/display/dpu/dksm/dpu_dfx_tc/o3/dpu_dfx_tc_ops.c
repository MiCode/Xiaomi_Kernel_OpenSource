// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * DFX Trace-Capture (TC) platform ops - O3.
 */

#include <linux/slab.h>

#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_exception.h"
#include "dpu_trace.h"
#include "dpu_cmdlist.h"
#include "dpu_intr_core.h"
#include "dpu_hw_dfx.h"
#include "dpu_dfx_tc.h"

/* --- Platform ops table --- */

static const struct dpu_dfx_tc_ops dpu_dfx_tc_ops_o3 = {
};

const struct dpu_dfx_tc_ops *dpu_dfx_tc_get_ops(void)
{
	return &dpu_dfx_tc_ops_o3;
}
