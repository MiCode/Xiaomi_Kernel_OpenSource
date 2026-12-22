// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2024 XRing Technologies Co., Ltd.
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

#include "dpu_hw_prepipe_top.h"
#include "dpu_hw_prepipe_top_ops.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"
#include "dpu_hw_base_ops.h"
#include "dpu_pre_color.h"

static inline void dpu_vprepipe_top_ops_init(struct dpu_hw_prepipe_top_ops *ops)
{
	ops->feature_enable = dpu_hw_vprepipe_top_feature_enable;
	ops->dither_lite_enable = dpu_hw_vprepipe_top_dither_lite_enable;
	ops->set_r2y = dpu_hw_vprepipe_rgb2yuv_set;
	ops->set_y2r = dpu_hw_vprepipe_yuv2rgb_set;
	ops->set_nonpre_alpha = dpu_hw_vprepipe_non_prealpha_set;
	ops->flush = dpu_hw_vprepipe_top_flush;
	ops->crc_enable = dpu_hw_vprepipe_crc_enable;
	ops->set_crc = dpu_hw_vprepipe_crc_set;
	ops->get_crc_data = dpu_hw_vprepipe_crc_get;
}

static inline void dpu_gprepipe_top_ops_init(struct dpu_hw_prepipe_top_ops *ops)
{
	ops->feature_enable = dpu_hw_gprepipe_top_feature_enable;
	ops->dither_lite_enable = dpu_hw_gprepipe_top_dither_lite_enable;
	ops->set_r2y = dpu_hw_gprepipe_rgb2yuv_set;
	ops->set_y2r = dpu_hw_gprepipe_yuv2rgb_set;
	ops->set_nonpre_alpha = dpu_hw_gprepipe_non_prealpha_set;
	ops->flush = dpu_hw_gprepipe_top_flush;
	ops->crc_enable = dpu_hw_gprepipe_crc_enable;
	ops->set_crc = dpu_hw_gprepipe_crc_set;
	ops->get_crc_data = dpu_hw_gprepipe_crc_get;
}

static inline int test_bit(int nr, const volatile unsigned long *addr)
{
    return (addr[nr >> 5] & (1UL << (nr & 31))) != 0;
}

struct dpu_hw_blk *dpu_hw_prepipe_top_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_prepipe_top *prepipe_top;
	struct dpu_prepipe_top_cap *cap;
	int ret;

	cap = &dpu_cap->prepipe_top[cap_idx];
	prepipe_top = dpu_mem_alloc(sizeof(struct dpu_hw_prepipe_top));
	dpu_check_and_return(!prepipe_top, NULL, "prepipe_top is null\n");

	ret = dpu_hw_pq_base_cap_init(&prepipe_top->hw, &cap->base, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init prepipe_top hw blk %d\n",
				cap->base.id);
		dpu_mem_free(prepipe_top);
		return NULL;
	}

	if (test_bit(PREPIPE_TOP_FULL, &prepipe_top->hw.features))
		dpu_vprepipe_top_ops_init(&prepipe_top->ops);
	else
		dpu_gprepipe_top_ops_init(&prepipe_top->ops);

	return &prepipe_top->hw;
}

void dpu_hw_prepipe_top_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_prepipe_top(hw));
}

void dpu_pre_y2r_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(PLANE_COLOR_Y2R_EN);
	bool y2r_enable;

	if (!color->hw_prepipe_top || !hw_cfg->value)
		return;

	struct layer_config current_layer_config;
	y2r_enable = !!hw_cfg->value;
	if (y2r_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;

	if (y2r_enable) {
		color->hw_prepipe_top->ops.set_y2r(&color->hw_prepipe_top->hw, hw_cfg, &current_layer_config);
	}
}

void dpu_pre_r2y_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(PLANE_COLOR_R2Y_EN);
	bool r2y_enable;

	if (!color->hw_prepipe_top || !hw_cfg->value)
		return;

	struct layer_config current_layer_config;
	r2y_enable = !!hw_cfg->value;
	if (r2y_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;

	if (r2y_enable) {
		color->hw_prepipe_top->ops.set_r2y(&color->hw_prepipe_top->hw, hw_cfg, &current_layer_config);
	}
}

void dpu_pre_alpha_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(PLANE_COLOR_PREALPHA_EN);
	bool alpha_enable;

	if (!color->hw_prepipe_top || !hw_cfg->value)
		return;

	alpha_enable = !!hw_cfg->value;
	if (alpha_enable)
		color->enabled_features |= feature;
	else
		color->enabled_features &= ~feature;
}

void dpu_non_pre_alpha_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	uint32_t feature = BIT(PLANE_COLOR_NON_PREALPHA_EN);
	bool non_prealpha_enable;

	if (!color->hw_prepipe_top || !hw_cfg->value)
		return;

	struct layer_config current_layer_config;
	non_prealpha_enable = !!hw_cfg->value;
	if (non_prealpha_enable) {
		color->enabled_features |= feature;
		color->hw_prepipe_top->ops.set_nonpre_alpha(&color->hw_prepipe_top->hw,
				hw_cfg, &current_layer_config);
	} else {
		color->enabled_features &= ~feature;
	}
}

void dpu_pre_dither_lite_commit(struct plane_color *color,
		struct prepq_hw_cfg *hw_cfg)
{
	bool dither_lite_en;

	if (!color->hw_prepipe_top || !hw_cfg->value)
		return;

	dither_lite_en = !!hw_cfg->value;
	color->hw_prepipe_top->ops.dither_lite_enable(&color->hw_prepipe_top->hw, dither_lite_en);
}

void dpu_prepq_top_enable(struct plane_color *color)
{
	struct prepq_feature_ctrl ctrl_info;

	if (!color->hw_prepipe_top)
		return;

	ctrl_info.enabled_features = color->enabled_features;
	ctrl_info.left_right_reuse = false;
	color->hw_prepipe_top->ops.feature_enable(&color->hw_prepipe_top->hw, &ctrl_info);
}