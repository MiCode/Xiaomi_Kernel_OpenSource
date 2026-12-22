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
#include "dp_hw_ctrl.h"
#include "dp_hw_sctrl.h"
#include "dp_hw_msgbus.h"

static enum dp_link_rate last_link_rate = DP_LINK_RATE_RBR;

void dp_hw_ctrl_reset_last_link_rate(void)
{
	last_link_rate = DP_LINK_RATE_RBR;
}

static int dp_hw_ctrl_set_per_lane_power_mode(struct dp_hw_ctrl *hw_ctrl, u8 power_mode);

static inline int dp_hw_ctrl_wait_phy_busy(struct dp_hw_ctrl *hw_ctrl)
{
	return _dp_hw_sctrl_wait_phy_status(hw_ctrl->sctrl_hw);
}

static int dp_hw_ctrl_set_lane_count_link_rate(struct dp_hw_ctrl *hw_ctrl,
		enum dp_lane_count lane_count, enum dp_link_rate link_rate)
{
	int ret;

	DP_INFO("set lane count %d, link rate %u\n", lane_count, link_rate);

	dp_hw_ctrl_enable_xmit(hw_ctrl->hw, lane_count, false);

	/* close training pattern transmission, transmit idle pattern now */
	dp_hw_ctrl_set_pattern(hw_ctrl->hw, TPS_IDLE);

	/**
	 * 1. set lane count
	 *
	 * if lane count = 1, sequence change to be
	 * a) set phyifctrl.lanecount = 2
	 * b) set phyifctrl.phyrate
	 * c) restart pll
	 * d) set phyifctrl.lanecount = 1
	 */
	_dp_hw_ctrl_set_lane_count(hw_ctrl->hw,
			lane_count == DP_LANE_COUNT_1 ? DP_LANE_COUNT_2 : lane_count);

	/**
	 * We bypass link rate change if link rate is the same with last
	 * time, cause maxpclkchange_ok will not be asserted in such condition.
	 */
	if (last_link_rate != link_rate) {
		/* 2. change power mode to p2 */
		ret = dp_hw_ctrl_set_per_lane_power_mode(hw_ctrl, PHY_POWERDOWN_STATE_INTER_P2_POWER);
		if (ret) {
			DP_ERROR("failed to set lane power mode, ret %d\n", ret);
			return ret;
		}

		/* add delay here to avoid wait pclkchange_ok 1 timeout */
		DPU_MDELAY(5);

		/* 3. set phy rate */
		_dp_hw_ctrl_set_link_rate(hw_ctrl->hw, link_rate);

		/* 4. restart combo phy PLL for rate change, if ASIC */
		ret = _dp_hw_sctrl_restart_combo_phy_pll(hw_ctrl->sctrl_hw);
		if (ret) {
			DP_ERROR("failed to restart combo phy pll for rate change\n");
			return ret;
		}

		last_link_rate = link_rate;

		/* 5. change power mode to power_on */
		ret = dp_hw_ctrl_set_per_lane_power_mode(hw_ctrl, PHY_POWERDOWN_STATE_POWER_ON);
		if (ret) {
			DP_ERROR("failed to set lane power mode, ret %d\n", ret);
			return ret;
		}
	} else {
		DP_INFO("bypass same link rate\n");
	}

	if (lane_count == DP_LANE_COUNT_1)
		_dp_hw_ctrl_set_lane_count(hw_ctrl->hw, lane_count);

	/* close unused usb tx and reserve used usb tx */
	dp_hw_msgbus_reserve_usb_tx_lane(hw_ctrl->msgbus_hw, lane_count);

	dp_hw_ctrl_enable_xmit(hw_ctrl->hw, lane_count, true);

	return 0;
}

static void dp_hw_ctrl_set_vswing_preemp(
		struct dp_hw_ctrl *hw_ctrl,
		u32 (*signal_table)[4][3],
		u8 lane_count,
		u8 swing_level[DP_LANE_COUNT_MAX],
		u8 preemp_level[DP_LANE_COUNT_MAX])
{
	dp_hw_msgbus_set_vswing_preemp(hw_ctrl->msgbus_hw, signal_table,
			swing_level, preemp_level);
}

static int dp_hw_ctrl_set_per_lane_power_mode(struct dp_hw_ctrl *hw_ctrl, u8 power_mode)
{
	int ret;

	/**
	 * 1, wait phy busy
	 * 2, set power mode
	 * 3, wait phy busy
	 */
	ret = dp_hw_ctrl_wait_phy_busy(hw_ctrl);
	if (ret) {
		DP_ERROR("phy is busy before set power mode\n");
		return ret;
	}

	_dp_hw_ctrl_set_power_mode(hw_ctrl->hw, power_mode);

	ret = dp_hw_ctrl_wait_phy_busy(hw_ctrl);
	if (ret) {
		DP_ERROR("phy is busy after set power mode\n");
		return ret;
	}

	return 0;
}

static int dp_hw_ctrl_reset_module(struct dp_hw_ctrl *hw_ctrl, u32 modules)
{
	_dp_hw_ctrl_reset_module(hw_ctrl->hw, modules);

	return dp_hw_ctrl_wait_phy_busy(hw_ctrl);
}

static struct dp_hw_ctrl_ops dp_hw_ctrl_ops = {
	/* aux */
	.read_aux_data                        = dp_hw_ctrl_read_aux_data,
	.write_aux_data                       = dp_hw_ctrl_write_aux_data,
	.send_aux_request                     = dp_hw_ctrl_send_aux_request,
	.get_aux_reply_status                 = dp_hw_ctrl_get_aux_reply_status,
	.set_aux_wait_timeout                 = dp_hw_ctrl_set_aux_wait_timeout,

	/* audio and video transfer */
	.enable_dsc                           = dp_hw_ctrl_enable_dsc,
	.config_video                         = dp_hw_ctrl_config_video,
	.enable_video_transfer                = dp_hw_ctrl_enable_video_transfer,
	.config_audio_info                    = dp_hw_ctrl_config_audio_info,
	.enable_audio_transfer                = dp_hw_ctrl_enable_audio_transfer,

	/* sdp */
	.disable_sdp                          = dp_hw_ctrl_disable_sdp,
	.send_sdp                             = dp_hw_ctrl_send_sdp,

	/* interrupt */
	.enable_intr                          = dp_hw_ctrl_enable_intr,
	.get_intr_state                       = dp_hw_ctrl_get_intr_state,
	.clear_intr_state                     = dp_hw_ctrl_clear_intr_state,
	.get_dsc_intr_status                  = dp_hw_ctrl_get_dsc_intr_status,

	/* mst */
	.mst_en                               = dp_hw_ctrl_mst_en,
	.act_trigger                          = dp_hw_ctrl_act_trigger,
	.alloc_payload_table                  = dp_hw_ctrl_alloc_payload_table,

	/* phy and control */
	.reset_module                         = dp_hw_ctrl_reset_module,
	.set_per_lane_power_mode              = dp_hw_ctrl_set_per_lane_power_mode,
	.disable_fast_link_training           = dp_hw_ctrl_disable_fast_link_training,
	.enable_xmit                          = dp_hw_ctrl_enable_xmit,
	.set_80b_custom_pattern               = dp_hw_ctrl_set_80b_custom_pattern,
	.set_pattern                          = dp_hw_ctrl_set_pattern,
	.disable_ssc                          = dp_hw_ctrl_disable_ssc,
	.enable_enhance_framing               = dp_hw_ctrl_enable_enhance_framing,
	.enable_fec                           = dp_hw_ctrl_enable_fec,
	.enable_enhance_frame_with_fec        = dp_hw_ctrl_enable_enhance_frame_with_fec,
	.set_lane_count_link_rate             = dp_hw_ctrl_set_lane_count_link_rate,
	.set_vswing_preemp                    = dp_hw_ctrl_set_vswing_preemp,
};

struct dp_hw_ctrl *dp_hw_ctrl_init(struct dp_parser *parser)
{
	struct dp_hw_ctrl *hw_ctrl;

	hw_ctrl = kzalloc(sizeof(*hw_ctrl), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(hw_ctrl))
		return ERR_PTR(-ENOMEM);

	hw_ctrl->hw = &parser->ctrl_hw;
	hw_ctrl->sctrl_hw = &parser->sctrl_hw;
	hw_ctrl->msgbus_hw = &parser->msgbus_hw;

	hw_ctrl->ops = &dp_hw_ctrl_ops;

	return hw_ctrl;
}

void dp_hw_ctrl_deinit(struct dp_hw_ctrl *hw_ctrl)
{
	kfree(hw_ctrl);
}
