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

#include "dpu_plane_sec.h"
#include "dt-bindings/xring/platform-specific/display/display_hvc.h"
#include <dt-bindings/xring/common/pkvm_hvc/hvc_id.h>

#define NEED_DELAY_FRAME_NUM 1

void dpu_sec_drm_rdma_cfg(struct drm_plane *plane,
		struct rch_channel_param *channel_param)
{
	struct dpu_plane_state *dpu_plane_state;
	enum protected_status drm_enable_status = HOLD;

	dpu_plane_state = to_dpu_plane_state(plane->state);

	if (dpu_plane_state->is_protected_buffer) {
		channel_param->delay_frame_num = 0;
		if (!channel_param->drm_enable) {
			drm_enable_status = SWITCH_ON;
			channel_param->drm_enable = true;
		}
	} else if (channel_param->drm_enable) {
		channel_param->delay_frame_num++;
		if (channel_param->delay_frame_num > NEED_DELAY_FRAME_NUM) {
			drm_enable_status = SWITCH_OFF;
			channel_param->drm_enable = false;
		}
	}

	channel_param->protect_status = (uint8_t)drm_enable_status;
}

void dpu_sec_layer_protect_status(struct dpu_hw_blk *hw,
		struct rch_channel_param *channel_param)
{
	uint8_t rch_id;
	enum protected_status status;

	if (!hw || !channel_param)
		return;

	status = (enum protected_status)channel_param->protect_status;
	if (status == HOLD)
		return;

	rch_id = (uint8_t)hw->blk_id;
	display_el2_mod_call(get_display_driver_hvc(),
		FID_DPU_HVC_RCH_SID_CONFIG, rch_id, status);
}
