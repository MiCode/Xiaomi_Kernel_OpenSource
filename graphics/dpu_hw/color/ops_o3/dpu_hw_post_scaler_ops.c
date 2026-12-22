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

#include "dpu_color_common.h"
#include "dpu_hw_post_scaler_ops.h"
#include "dpu_hw_pre_scaler_ops.h"
#include "dpu_scl_2d.h"

void dpu_hw_post_scaler_enable(struct dpu_hw_blk *hw, bool enable)
{
	dpu_hw_pre_scaler_enable(hw, enable);
}

void dpu_hw_post_scaler_dump_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_ERROR("No implementation!\n");
}

void dpu_hw_post_scaler_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct prepq_hw_cfg cfg;
	cfg.data = hw_cfg->data;
	cfg.len = hw_cfg->len;
	dpu_hw_pre_scaler_set(hw, &cfg);
}

void dpu_hw_post_scaler_flush(struct dpu_hw_blk *hw)
{
	dpu_hw_pre_scaler_flush(hw);
}

void dpu_hw_post_scaler_get(struct dpu_hw_blk *hw,
		uint16_t base_idx, uint16_t end_idx, void *data)
{
	DPU_ERROR("No implementation!\n");
}

void dpu_hw_post_scaler_status_dump(struct dpu_hw_blk *hw)
{
	dpu_scl_2d_scl_2d_enable_t enable;
	dpu_scl_2d_in_image_t in_img;
	dpu_scl_2d_out_image_t out_img;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_SCL_2D_SCL_2D_ENABLE);
	in_img.val = DPU_REG_READ(hw, DPU_SCL_2D_IN_IMAGE);
	out_img.val = DPU_REG_READ(hw, DPU_SCL_2D_OUT_IMAGE);

	DPU_COLOR_INFO("post_scaler: en=%d, in=%dx%d, out=%dx%d\n",
		enable.reg.scaler_2d_en,
		in_img.reg.in_width,
		in_img.reg.in_height,
		out_img.reg.out_width,
		out_img.reg.out_height);
}
