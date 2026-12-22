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
#include "../dp_hw_sctrl.h"

static inline void dp_hw_sctrl_default_config(struct dp_hw_sctrl *hw_sctrl, u8 max_stream_count)
{
	int i;

	/**
	 * turn pll off will not influence combophy mode changing.
	 * here turn pll off to reduce dptx controller stand-by power consumption in
	 * case of only cable is plugged-in, but monitor is not connectted.
	 */
	dp_hw_sctrl_phy_cfg_init(hw_sctrl->hw);

	_dp_hw_sctrl_pll_request(hw_sctrl->hw, DP_MAXPCLKREQ_PLL_OFF_REF_CLK_OFF);

	dp_hw_sctrl_aux_enable(hw_sctrl->hw, false);

	for (i = 0; i < max_stream_count; i++)
		_dp_hw_sctrl_set_ipi_src(hw_sctrl->hw, i);

	_dp_hw_ctrl_set_lane_count(hw_sctrl->ctrl_hw, DP_LANE_COUNT_4);

	_dp_hw_sctrl_set_link_num(hw_sctrl->hw);

#if !IS_ENABLED(CONFIG_SWITCH_FSA4480)
	_dp_hw_sctrl_set_aux_orientation(hw_sctrl->hw);
#endif
}

static inline int dp_hw_sctrl_pll_request(struct dpu_hw_blk *hw, u8 req)
{
	return _dp_hw_sctrl_pll_request(hw, req);
}

struct dp_hw_sctrl_ops hw_sctrl_ops = {
	.default_config             = dp_hw_sctrl_default_config,
	.reset_module               = dp_hw_sctrl_reset_module,
	.hpd_trigger                = dp_hw_sctrl_hpd_trigger,
	.enable_self_test           = dp_hw_sctrl_enable_self_test,
	.power_manage_ext_sdp       = dp_hw_sctrl_power_manage_ext_sdp,
	.send_ext_sdp               = dp_hw_sctrl_send_ext_sdp,
	.suspend_ext_sdp            = dp_hw_sctrl_suspend_ext_sdp,
	.aux_enable                 = dp_hw_sctrl_aux_enable,
	.pll_request                = dp_hw_sctrl_pll_request,
	.vg_checkboard_support      = dp_hw_sctrl_vg_checkboard_support,
};

struct dp_hw_sctrl *dp_hw_sctrl_init(struct dp_parser *parser)
{
	struct dp_hw_sctrl *hw_sctrl;

	hw_sctrl = kzalloc(sizeof(*hw_sctrl), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_sctrl))
		return ERR_PTR(-ENOMEM);

	hw_sctrl->hw = &parser->sctrl_hw;
	hw_sctrl->ctrl_hw = &parser->ctrl_hw;
	hw_sctrl->hss1_hw = &parser->hss1_hw;
	hw_sctrl->ops = &hw_sctrl_ops;

	return hw_sctrl;
}

void dp_hw_sctrl_deinit(struct dp_hw_sctrl *hw_sctrl)
{
	kfree(hw_sctrl);
}
