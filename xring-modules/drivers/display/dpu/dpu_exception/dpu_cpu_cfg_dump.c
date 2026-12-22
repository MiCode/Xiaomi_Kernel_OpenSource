// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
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

#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/compiler.h>
#include <linux/moduleparam.h>

#include "dpu_cpu_cfg_dump.h"
#include "dpu_reg_ops.h"
#include "dpu_virt_pipe.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_exception_dump.h"

int dpu_cpu_cfg_trace_init(struct dpu_cpu_cfg_trace **trace, u32 pipe_count)
{
	if (trace)
		*trace = NULL;
	return 0;
}

void dpu_cpu_cfg_trace_deinit(struct dpu_cpu_cfg_trace **trace)
{
}

void dpu_cpu_cfg_trace_log(u8 op, struct dpu_hw_blk *hw,
		u32 reg_offset, u32 value)
{
}

void dpu_cpu_cfg_dump_to_file(struct dpu_virt_pipeline *pipeline,
		struct dpu_crtc_state *dpu_crtc_state,
		enum dpu_hw_cfg_dump_type type)
{
}

void dpu_manual_cfg_dump(struct dpu_kms *kms, u32 pipe_id, const char *type)
{
}

void dpu_cpu_cfg_trace_frame_start(struct dpu_commit_ctx *commit_ctx)
{
}

