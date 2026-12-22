// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/slab.h>
#include <linux/of_address.h>
#include <linux/of.h>
#include "../dp_hw_tmg.h"

static void dp_hw_tmg_obufen_config(struct dp_hw_tmg *hw_tmg, u8 stream_id, u32 obufen, bool enable)
{
	_dp_hw_tmg_obufen_config(hw_tmg->obuf_hw, stream_id, obufen, enable);
}

static void dp_hw_tmg_get_state(struct dp_hw_tmg *hw_tmg, u8 stream_id,
		struct dp_tmg_debug_state *state)
{
	_dp_hw_tmg_get_state(hw_tmg->hw[stream_id], hw_tmg->obuf_hw, stream_id, state);
}

static inline void dp_hw_tmg_state_support(struct dp_hw_tmg *hw_tmg,
		bool *raw_supported, bool *underflow_dbg_supported)
{
	*raw_supported = false;
	*underflow_dbg_supported = true;
}

static struct dp_hw_tmg_ops hw_tmg_ops = {
	.enable                        = dp_hw_tmg_enable,
	.config                        = dp_hw_tmg_config,
	.get_state                     = dp_hw_tmg_get_state,
	.send_black_frame              = dp_hw_tmg_send_black_frame,
	.enable_self_test              = dp_hw_tmg_enable_self_test,
	.obufen_config                 = dp_hw_tmg_obufen_config,
	.state_support                 = dp_hw_tmg_state_support,
};

struct dp_hw_tmg *dp_hw_tmg_init(struct dp_parser *parser)
{
	struct dp_hw_tmg *hw_tmg;
	int i;

	hw_tmg = kzalloc(sizeof(*hw_tmg), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_tmg))
		return ERR_PTR(-ENOMEM);

	for (i = 0; i < parser->tmg_hw_len; i++)
		hw_tmg->hw[i] = &parser->tmg_hw[i];

	if (parser->obuf_exist)
		hw_tmg->obuf_hw = &parser->obuf_hw;

	hw_tmg->ops = &hw_tmg_ops;

	return hw_tmg;
}

void dp_hw_tmg_deinit(struct dp_hw_tmg *hw_tmg)
{
	kfree(hw_tmg);
}
