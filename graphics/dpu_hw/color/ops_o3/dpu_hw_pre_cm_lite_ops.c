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
#include "dpu_hw_pre_cm_lite_ops.h"
#include "dpu_cm_lite.h"

void dpu_hw_pre_cm_lite_enable(struct dpu_hw_blk *hw, bool enable,
		struct layer_config *config)
{
	if (!hw) {
		DPU_ERROR("invlaid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_CM_LITE_CM_LITE_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_pre_cm_lite_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg,
		struct layer_config *config)
{
	struct dpu_cm_lite_cfg *cfg;
	int i;
	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}
	if (!hw_cfg->data)
	return;
	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n", hw_cfg->len, sizeof(*cfg));
		return;
	}
	cfg = hw_cfg->data;

	uint32_t val = 0;
	val = MERGE_MASK_BITS(val, cfg->luma_correction_enable,
			DPU_CM_LITE_LUMA_CORRECTION_EN_LUMA_CORRECTION_EN_SHIFT,
			DPU_CM_LITE_CM_LITE_EN_ENABLE_MASK);
	DPU_REG_WRITE(hw, DPU_CM_LITE_LUMA_CORRECTION_EN, val, CMDLIST_WRITE);

	for (i = 0; i < 65; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->gain_curve[i],
				DPU_CM_LITE_ARRAY_GAIN_CURVE_4_ARRAY_GAIN_CURVE_4_SHIFT,
				DPU_CM_LITE_ARRAY_GAIN_CURVE_4_ARRAY_GAIN_CURVE_4_MASK);
		DPU_REG_WRITE(hw, ARRAY_GAIN_CURVE_BASE_0 + (i << 2), val, CMDLIST_WRITE);
	}

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->thr_low,
			DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_LOW_SHIFT,
			DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_LOW_MASK);
	val = MERGE_MASK_BITS(val, cfg->thr_high,
			DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_SHIFT,
			DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_MASK);
	DPU_REG_WRITE(hw, DPU_CM_LITE_SAT_THRLOW_THRHIGH, val,CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->thr_reciprocal,
			DPU_CM_LITE_SAT_THR_RECIPROCAL_SAT_THR_RECIPROCAL_SHIFT,
			DPU_CM_LITE_SAT_THR_RECIPROCAL_SAT_THR_RECIPROCAL_MASK);
	DPU_REG_WRITE(hw, DPU_CM_LITE_SAT_THR_RECIPROCAL, val, CMDLIST_WRITE);

	for (i = 0; i < 3; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->luma_weight[i],
				DPU_CM_LITE_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_SHIFT,
				DPU_CM_LITE_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_MASK);
		DPU_REG_WRITE(hw, ARRAY_LUMA_WEIGHT_BASE_0 + (i << 2), val, CMDLIST_WRITE);
	}

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->blender,
			DPU_CM_LITE_BLENDER_BLENDER_SHIFT,
			DPU_CM_LITE_BLENDER_BLENDER_MASK);
	DPU_REG_WRITE(hw, DPU_CM_LITE_BLENDER, val, CMDLIST_WRITE);
}

void dpu_hw_pre_cm_lite_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
	DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_CM_LITE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_pre_cm_lite_status_dump(struct dpu_hw_blk *hw)
{
	dpu_cm_lite_cm_lite_en_t enable;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_CM_LITE_CM_LITE_EN);

	DPU_COLOR_INFO("pre_cm_lite: en=%d\n", enable.reg.enable);
}
