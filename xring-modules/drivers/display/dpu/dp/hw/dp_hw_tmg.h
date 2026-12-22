/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef _DP_HW_TMG_H_
#define _DP_HW_TMG_H_

#include "dp_hw_tmg_ops.h"
#include "dp_parser.h"

struct dp_hw_tmg;

struct dp_hw_tmg_ops {
	/**
	 * config - config timing engine for display
	 * @hw: hardware memory address
	 * @config: timing engine configuration
	 */
	void (*config)(struct dpu_hw_blk *hw, struct dp_hw_tmg_video_config *config);

	/**
	 * enable - enable timing engine
	 * @hw: hardware memory address
	 * @enable: true or false
	 */
	void (*enable)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * get_state - get timing engine state
	 * @hw: hardware memory address
	 * @state: tmg debug state
	 */
	void (*get_state)(struct dp_hw_tmg *hw_tmg, u8 stream_id,
			struct dp_tmg_debug_state *state);

	/**
	 * send_black_frame - send black frame to monitor
	 * @hw: hardware memory address
	 */
	void (*send_black_frame)(struct dpu_hw_blk *hw);

	/**
	 * enable_self_test - enable tmg dp self test mode
	 * @hw: hardware memory address
	 * @mode_idx: self test mode idx, 0 indicates turning off self test
	 * @enable: turn on/off tmg self test
	 * @immediate: if take effect immediately
	 */
	void (*enable_self_test)(struct dpu_hw_blk *hw, u32 mode_idx, bool enable, bool immediate);

	/**
	 * obufen_config - enable the sram of different obuf
	 * @hw_tmg: hardware memory address of tmg
	 * @stream_id: stream id
	 * @obufen: enabled sram of sepecific video stream
	 */
	void (*obufen_config)(struct dp_hw_tmg *hw_tmg, u8 stream_id, u32 obufen, bool enable);

	/**
	 * state_support - the supported state of tmg
	 * @hw_tmg: hardware memory address of tmg
	 * @raw_supported: the supported state of raw
	 * @underflow_dbg_supported: the supported state of underflow debug
	 */
	void (*state_support)(struct dp_hw_tmg *hw_tmg,
			bool *raw_supported, bool *underflow_dbg_supported);
};

/**
 * dp_hw_tmg - handle of timing engine hardware module
 * @hw: hardware memory address
 * @ops: timing engine supported operations
 */
struct dp_hw_tmg {
	struct dpu_hw_blk *hw[DP_MAX_STREAM_COUNT];
	struct dpu_hw_blk *obuf_hw;

	struct dp_hw_tmg_ops *ops;
};

struct dp_hw_tmg *dp_hw_tmg_init(struct dp_parser *parser);

void dp_hw_tmg_deinit(struct dp_hw_tmg *hw_tmg);

#endif
