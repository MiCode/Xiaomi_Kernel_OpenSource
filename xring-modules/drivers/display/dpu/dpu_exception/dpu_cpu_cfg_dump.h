/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_CPU_CFG_DUMP_H_
#define _DPU_CPU_CFG_DUMP_H_

#include <linux/types.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include "dpu_exception_dump.h"

struct dpu_hw_blk;
struct dpu_kms;
struct dpu_virt_pipeline;
struct dpu_crtc_state;
struct dpu_commit_ctx;

#define DPU_CPU_CFG_FRAMES 3
#define DPU_CPU_CFG_MAX_REC 256

struct dpu_cpu_cfg_rec {
	u32 seq;
	u8 op; /* 'R' or 'W' */
	u32 addr;
	u32 value;
};

struct dpu_cpu_cfg_frame {
	u64 frame_no;
	u32 count;
	bool overflow;
	struct dpu_cpu_cfg_rec rec[DPU_CPU_CFG_MAX_REC];
};

struct dpu_cpu_cfg_trace {
	struct task_struct *commit_task;
	u32 head; /* [0..DPU_CPU_CFG_FRAMES-1] current write slot */
	u32 seq;  /* per-frame monotonic sequence */
	struct dpu_cpu_cfg_frame frames[DPU_CPU_CFG_FRAMES];
};

int dpu_cpu_cfg_trace_init(struct dpu_cpu_cfg_trace **trace, u32 pipe_count);
void dpu_cpu_cfg_trace_deinit(struct dpu_cpu_cfg_trace **trace);

void dpu_cpu_cfg_trace_log(u8 op, struct dpu_hw_blk *hw,
		u32 reg_offset, u32 value);

void dpu_cpu_cfg_dump_to_file(struct dpu_virt_pipeline *pipeline,
		struct dpu_crtc_state *dpu_crtc_state,
		enum dpu_hw_cfg_dump_type type);

void dpu_manual_cfg_dump(struct dpu_kms *kms, u32 pipe_id, const char *type);

void dpu_cpu_cfg_trace_frame_start(struct dpu_commit_ctx *commit_ctx);

#endif /* _DPU_CPU_CFG_DUMP_H_ */
