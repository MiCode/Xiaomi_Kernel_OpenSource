// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include "dpu_idle_utils.h"

void dpu_clk_ctrl_on_demand(struct dpu_idle_ctx *idle_ctx, u32 part_id, bool enable)
{

}

void dpu_idle_power_disable(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_virt_pipeline *pipeline;
	struct drm_crtc *crtc;
	u32 crtc_power_mask;
	u32 idle_policy;
	u32 mask = 0;
	u32 index;

	idle_policy = idle_ctx->curr_disp_info->idle_policy;
	if (!(idle_policy &
			(IDLE_P0_POWER_OFF | IDLE_P1_POWER_OFF | IDLE_P2_POWER_OFF | IDLE_P3_POWER_OFF)))
		return;

	crtc = idle_ctx->curr_disp_info->crtc;
	index = drm_crtc_index(crtc);
	pipeline = &idle_ctx->dpu_kms->virt_pipeline[index];

	crtc_power_mask = get_crtc_desired_power_mask(idle_ctx->dpu_kms, crtc);

	if (pipeline->power_ctrl.frame_ctrl_enabled)
		DPU_WARN("why frame power ctrl is enabled\n");

	if ((idle_policy & IDLE_P3_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_3))
		mask |= BIT(DPU_PARTITION_3);

	if ((idle_policy & IDLE_P2_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_2))
		mask |= BIT(DPU_PARTITION_2);

	if ((idle_policy & IDLE_P1_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_1))
		mask |= BIT(DPU_PARTITION_1);

	if ((idle_policy & IDLE_P0_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_0))
		mask |= BIT(DPU_PARTITION_0);

	IDLE_DEBUG("mask is 0x%x\n", mask);
	dpu_power_disable_for_crtc(crtc, mask, IDLE_POWER_REQUEST);

	if ((idle_policy & IDLE_P0_POWER_OFF) && is_dpu_powered_on()) {
		DPU_INFO("DPU is not power down\n");
		idle_ctx->dsi_power_off = false;
	} else {
		idle_ctx->dsi_power_off = true;
	}
}

void dpu_idle_power_enable(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_virt_pipeline *pipeline;
	struct drm_crtc *crtc;
	u32 crtc_power_mask;
	u32 idle_policy;
	u32 mask = 0;
	u32 index;

	crtc = idle_ctx->curr_disp_info->crtc;
	index = drm_crtc_index(crtc);
	pipeline = &idle_ctx->dpu_kms->virt_pipeline[index];

	crtc_power_mask = get_crtc_desired_power_mask(idle_ctx->dpu_kms, crtc);

	if (pipeline->power_ctrl.frame_ctrl_enabled)
		DPU_WARN("why frame power ctrl is enabled\n");

	idle_policy = idle_ctx->curr_disp_info->idle_policy;
	if ((idle_policy & IDLE_P3_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_3))
		mask |= BIT(DPU_PARTITION_3);

	if ((idle_policy & IDLE_P2_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_2))
		mask |= BIT(DPU_PARTITION_2);

	if ((idle_policy & IDLE_P1_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_1))
		mask |= BIT(DPU_PARTITION_1);

	if ((idle_policy & IDLE_P0_POWER_OFF) &&
			crtc_power_mask & BIT(DPU_PARTITION_0))
		mask |= BIT(DPU_PARTITION_0);
	IDLE_DEBUG("mask is 0x%x\n", mask);

	dpu_power_enable_for_crtc(crtc, mask, IDLE_POWER_REQUEST);
}
