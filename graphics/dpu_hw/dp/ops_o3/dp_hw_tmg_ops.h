/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef _DP_HW_TMG_OPS_H_
#define _DP_HW_TMG_OPS_H_

#include "dp_hw_common.h"
#include "dpu_hw_obuf.h"

#define DP_TMG_MIN_H_FRONT_PORCH                     9
#define DP_TMG_MIN_H_SYNC_WIDTH                      4
#define DP_TMG_MIN_H_BACK_PORCH                      4
#define DP_TMG_MIN_H_BLANK                           17

struct dp_hw_tmg_dsc_timing {
	uint32_t hsa_compressed;
	uint32_t hbp_compressed;
	uint32_t hfp_compressed;
	uint32_t h_act_compressed;
	uint32_t h_blank_compressed;
	uint32_t h_active;
};

struct dp_hw_tmg_video_config {
	struct dp_display_timing *timing;
	struct dp_hw_tmg_dsc_timing dsc_timing;
	bool dsc_en;
};

void dp_hw_tmg_prepare_dsc_timing(struct dp_display_timing *timing,
		struct dp_hw_tmg_dsc_timing *dsc_timing);
void dp_hw_tmg_enable(struct dpu_hw_blk *hw, bool enable);
void dp_hw_tmg_config(struct dpu_hw_blk *hw, struct dp_hw_tmg_video_config *config);
void _dp_hw_tmg_get_state(struct dpu_hw_blk *tmg_hw, struct dpu_hw_blk *obuf_hw,
		uint8_t stream_id, struct dp_tmg_debug_state *state);
void dp_hw_tmg_enable_self_test(struct dpu_hw_blk *hw, uint32_t mode_idx, bool enable, bool immediate);
void dp_hw_tmg_send_black_frame(struct dpu_hw_blk *hw);
void _dp_hw_tmg_obufen_config(struct dpu_hw_blk *obuf_hw, uint8_t stream_id, uint32_t obufen, bool enable);
void dp_hw_tmg_change_timing(struct dpu_hw_blk *hw, uint32_t vfp);

/**
 * dp_hw_tmg_obuf_level_config - config dp obuffer level
 *
 * @hw: hw res of dp
 * @obuffer: obuffer paramters to config
 */
void dp_hw_tmg_obuf_level_config(struct dpu_hw_blk *hw, struct obuf_parms *obuf);
uint32_t dp_hw_tmg_line_of_240_num(uint32_t h_active, enum dp_bpc bpc);
void dp_hw_tmg_config_dsc(struct dpu_hw_blk *hw, struct dp_hw_tmg_dsc_timing *dsc_timing);
#endif /* _DP_HW_TMG_OPS_H_ */
