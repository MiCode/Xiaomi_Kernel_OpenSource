/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DP_HW_SCTRL_H_
#define _DP_HW_SCTRL_H_

#include "dp_hw_sctrl_ops.h"
#include "dp_hw_hss1_ops.h"
#include "dp_hw_ctrl_ops.h"
#include "dp_parser.h"

struct dp_hw_sctrl;

struct dp_hw_sctrl_ops {
	/**
	 * default_config - dptx default configuration after power on
	 * @hw: hardware memory address
	 *
	 * default configuration incudes closing pll and aux to save power,
	 * set aux orientation.
	 */
	void (*default_config)(struct dp_hw_sctrl *hw_sctrl, u8 max_stream_count);
	void (*reset_module)(struct dpu_hw_blk *hw);
	void (*hpd_trigger)(struct dpu_hw_blk *hw, bool high);
	void (*enable_self_test)(struct dpu_hw_blk *hw, u8 stream_id,
			struct dp_hw_sctrl_vg_config *config, bool enable);
	void (*power_manage_ext_sdp)(struct dpu_hw_blk *hw, u8 stream_id, bool enable);
	void (*send_ext_sdp)(struct dpu_hw_blk *hw, u8 stream_id, struct dp_sdp_packet *sdp, u8 count);
	void (*suspend_ext_sdp)(struct dpu_hw_blk *hw, u8 stream_id);
	void (*aux_enable)(struct dpu_hw_blk *hw, bool enable);
	int (*pll_request)(struct dpu_hw_blk *hw, u8 req);
	bool (*vg_checkboard_support)(struct dpu_hw_blk *hw);
};

struct dp_hw_sctrl {
	struct dpu_hw_blk *hw;
	struct dpu_hw_blk *hss1_hw;
	struct dpu_hw_blk *ctrl_hw;

	struct dp_hw_sctrl_ops *ops;
};

struct dp_hw_sctrl *dp_hw_sctrl_init(struct dp_parser *parser);
void dp_hw_sctrl_deinit(struct dp_hw_sctrl *sctrl);

#endif
