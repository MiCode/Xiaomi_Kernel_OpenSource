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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include <linux/kernel.h>
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_post_rc.h"
#include "dpu_crtc.h"

void postpq_rc_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq)
{
	color_crtc_create_blob_property(crtc, postpq, "DPU_CRTC_POSTPQ_RC",
			DPU_CRTC_POSTPQ_RC, sizeof(struct dpu_rc_cfg));

	color_crtc_create_range_property(crtc, postpq,
			"DPU_CRTC_POSTPQ_RC_REGION",
			DPU_CRTC_POSTPQ_RC_REGION, 0, U64_MAX);
}

void postpq_rc_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;

	if (!hw_post_pipe_top)
		return;

	hw_post_pipe_top->ops.rc_stream_config(&hw_post_pipe_top->hw,
			hw_cfg->data);
	hw_post_pipe_top->ops.rc_config(&hw_post_pipe_top->hw,
			hw_cfg->data);
}

void postpq_rc_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	if (hw_cfg->value > 0) {
		postpq->enabled_features |= BIT(DPU_CRTC_POSTPQ_RC_REGION);
		postpq->rc_region.x = hw_cfg->value;
		postpq->rc_region.y = hw_cfg->value >> 16;
		postpq->rc_region.w = hw_cfg->value >> 32;
		postpq->rc_region.h = hw_cfg->value >> 48;
	} else {
		postpq->enabled_features &= ~BIT(DPU_CRTC_POSTPQ_RC_REGION);
		postpq->rc_region.x = 0;
		postpq->rc_region.y = 0;
		postpq->rc_region.w = 0;
		postpq->rc_region.h = 0;
	}
}
