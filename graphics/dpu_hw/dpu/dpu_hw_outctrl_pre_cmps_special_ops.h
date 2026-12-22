/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_OUTCTRL_PRE_CMPS_SPECIAL_OPS_H_
#define _DPU_HW_OUTCTRL_PRE_CMPS_SPECIAL_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_hw_format.h"
#include "dpu_hw_color.h"
#include "dpu_hw_post_pipe_top_ops.h"

struct obuf_crossbar_addr_map {
	enum obuf_type obuf_type;
	uint32_t addr;
};

struct dsc_crossbar_addr_map {
	enum dsc_pq_type dsc_pq_type;
	uint32_t addr;
};

void dpu_hw_outctrl_obuf_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dsc_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dsc_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_sbs_cfg(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_tpg_tmg_test_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dd_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_crossbar_status_dump(struct dpu_hw_blk *pre0_cmps0_hw,
		struct dpu_hw_blk *pre1_cmps1_hw);

void dpu_hw_outctrl_obuf0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_obuf1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_obuf2_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_obuf3_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_obuf4_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_obuf5_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer0_dsc0_p0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer0_dsc0_p1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer1_dsc0_p0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer1_dsc0_p1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer1_dsc1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_mixer2_dsc1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dsc0_p0_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dsc0_p1_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

void dpu_hw_outctrl_dsc1_p0_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

uint32_t dpu_hw_outctrl_dsc_crc_get(void);
#endif
