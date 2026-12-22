// SPDX-License-Identifier: GPL-2.0-only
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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"
#include "dpu_hw_post_rc.h"

void postpq_rc_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;

	hw_post_pipe_top = postpq->hw_post_pipe_top;

	if (!hw_post_pipe_top || !hw_cfg->value)
		return;

	hw_post_pipe_top->ops.rc_stream_config(&hw_post_pipe_top->hw,
			hw_cfg->data);
	hw_post_pipe_top->ops.rc_config(&hw_post_pipe_top->hw,
			hw_cfg->data);
}

void postpq_rc_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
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
