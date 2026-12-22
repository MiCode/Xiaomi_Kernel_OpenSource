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
#include "dpu_hw_post_cm_ops.h"
#include "dpu_cm.h"

void dpu_hw_post_cm_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_CM_CM_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_post_cm_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_cm_cfg *cfg;
	int i;
	uint32_t val;

	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}
	if (!hw_cfg->data) {
		DPU_ERROR("invalid data pointer in hw_cfg\n");
		return;
	}
	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("data size mismatch: expected %lu, got %d\n", sizeof(*cfg), hw_cfg->len);
		return;
	}
	cfg = hw_cfg->data;
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->roi_en,
			DPU_CM_ROI_EN_ROI_EN_SHIFT,
			DPU_CM_ROI_EN_ROI_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_ROI_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->memory_color_en,
			DPU_CM_MEMORY_COLOR_EN_MEMORY_COLOR_EN_SHIFT,
			DPU_CM_MEMORY_COLOR_EN_MEMORY_COLOR_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_MEMORY_COLOR_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->skin_adj_en,
			DPU_CM_SKIN_ADJ_EN_SKIN_ADJ_EN_SHIFT,
			DPU_CM_SKIN_ADJ_EN_SKIN_ADJ_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_SKIN_ADJ_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->greenery_adj_en,
			DPU_CM_GREENERY_ADJ_EN_GREENERY_ADJ_EN_SHIFT,
			DPU_CM_GREENERY_ADJ_EN_GREENERY_ADJ_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_GREENERY_ADJ_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->sky_adj_en,
			DPU_CM_SKY_ADJ_EN_SKY_ADJ_EN_SHIFT,
			DPU_CM_SKY_ADJ_EN_SKY_ADJ_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_SKY_ADJ_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->hue_proc_en,
			DPU_CM_HUE_PROC_EN_HUE_PROC_EN_SHIFT,
			DPU_CM_HUE_PROC_EN_HUE_PROC_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_HUE_PROC_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->sat_proc_en,
			DPU_CM_SAT_PROC_EN_SAT_PROC_EN_SHIFT,
			DPU_CM_SAT_PROC_EN_SAT_PROC_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_SAT_PROC_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->val_proc_en,
			DPU_CM_VAL_PROC_EN_VAL_PROC_EN_SHIFT,
			DPU_CM_VAL_PROC_EN_VAL_PROC_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_VAL_PROC_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->adaptive_enhance_en,
			DPU_CM_ADAPTIVE_ENHANCE_EN_ADAPTIVE_ENHANCE_EN_SHIFT,
			DPU_CM_ADAPTIVE_ENHANCE_EN_ADAPTIVE_ENHANCE_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_ADAPTIVE_ENHANCE_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->luma_correction_en,
			DPU_CM_LUMA_CORRECTION_EN_LUMA_CORRECTION_EN_SHIFT,
			DPU_CM_LUMA_CORRECTION_EN_LUMA_CORRECTION_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_LUMA_CORRECTION_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->ink_mode_en,
			DPU_CM_INK_MODE_EN_INK_MODE_EN_SHIFT,
			DPU_CM_INK_MODE_EN_INK_MODE_EN_MASK);
	DPU_REG_WRITE(hw, DPU_CM_INK_MODE_EN, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->fixed_crtl_pts,
			DPU_CM_FIXED_CTRL_PTS_FIXED_CTRL_PTS_SHIFT,
			DPU_CM_FIXED_CTRL_PTS_FIXED_CTRL_PTS_MASK);
	DPU_REG_WRITE(hw, DPU_CM_FIXED_CTRL_PTS, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->roi_h_start,
			DPU_CM_ROI_H_START_HSIZE_ROI_H_START_SHIFT,
			DPU_CM_ROI_H_START_HSIZE_ROI_H_START_MASK);
	val = MERGE_MASK_BITS(val, cfg->roi_h_size,
			DPU_CM_ROI_H_START_HSIZE_ROI_H_SIZE_SHIFT,
			DPU_CM_ROI_H_START_HSIZE_ROI_H_SIZE_MASK);
	DPU_REG_WRITE(hw, DPU_CM_ROI_H_START_HSIZE, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->roi_v_start,
			DPU_CM_ROI_V_START_VSIZE_ROI_V_START_SHIFT,
			DPU_CM_ROI_V_START_VSIZE_ROI_V_START_MASK);
	val = MERGE_MASK_BITS(val, cfg->roi_v_size,
			DPU_CM_ROI_V_START_VSIZE_ROI_V_SIZE_SHIFT,
			DPU_CM_ROI_V_START_VSIZE_ROI_V_SIZE_MASK);
	DPU_REG_WRITE(hw, DPU_CM_ROI_V_START_VSIZE, val, CMDLIST_WRITE);

		// Skin
		for (i = 0; i < DPU_CM_ARRAY_WGT_HUE_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->skin_wgt_hue[i],
						DPU_CM_ARRAY_SKIN_WGT_HUE_68_ARRAY_SKIN_WGT_HUE_68_SHIFT,
						DPU_CM_ARRAY_SKIN_WGT_HUE_68_ARRAY_SKIN_WGT_HUE_68_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKIN_WGT_HUE_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_SAT_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->skin_wgt_sat[i],
						DPU_CM_ARRAY_SKIN_WGT_SAT_27_ARRAY_SKIN_WGT_SAT_27_SHIFT,
						DPU_CM_ARRAY_SKIN_WGT_SAT_27_ARRAY_SKIN_WGT_SAT_27_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKIN_WGT_SAT_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_VAL_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->skin_wgt_val[i],
						DPU_CM_ARRAY_SKIN_WGT_VAL_8_ARRAY_SKIN_WGT_VAL_8_SHIFT,
						DPU_CM_ARRAY_SKIN_WGT_VAL_8_ARRAY_SKIN_WGT_VAL_8_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKIN_WGT_VAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		// Greenery
		for (i = 0; i < DPU_CM_ARRAY_WGT_HUE_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->greenery_wgt_hue[i],
						DPU_CM_ARRAY_GREENERY_WGT_HUE_14_ARRAY_GREENERY_WGT_HUE_14_SHIFT,
						DPU_CM_ARRAY_GREENERY_WGT_HUE_14_ARRAY_GREENERY_WGT_HUE_14_MASK);
				DPU_REG_WRITE(hw, ARRAY_GREENERY_WGT_HUE_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_SAT_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->greenery_wgt_sat[i],
						DPU_CM_ARRAY_GREENERY_WGT_SAT_20_ARRAY_GREENERY_WGT_SAT_20_SHIFT,
						DPU_CM_ARRAY_GREENERY_WGT_SAT_20_ARRAY_GREENERY_WGT_SAT_20_MASK);
				DPU_REG_WRITE(hw, ARRAY_GREENERY_WGT_SAT_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_VAL_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->greenery_wgt_val[i],
						DPU_CM_ARRAY_GREENERY_WGT_VAL_4_ARRAY_GREENERY_WGT_VAL_4_SHIFT,
						DPU_CM_ARRAY_GREENERY_WGT_VAL_4_ARRAY_GREENERY_WGT_VAL_4_MASK);
				DPU_REG_WRITE(hw, ARRAY_GREENERY_WGT_VAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		// Sky
		for (i = 0; i < DPU_CM_ARRAY_WGT_HUE_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->sky_wgt_hue[i],
						DPU_CM_ARRAY_SKY_WGT_HUE_2_ARRAY_SKY_WGT_HUE_2_SHIFT,
						DPU_CM_ARRAY_SKY_WGT_HUE_2_ARRAY_SKY_WGT_HUE_2_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKY_WGT_HUE_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_SAT_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->sky_wgt_sat[i],
								DPU_CM_ARRAY_SKY_WGT_SAT_27_ARRAY_SKY_WGT_SAT_27_SHIFT,
								DPU_CM_ARRAY_SKY_WGT_SAT_27_ARRAY_SKY_WGT_SAT_27_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKY_WGT_SAT_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_WGT_VAL_SIZE; i++) {
				val = 0;
				val = MERGE_MASK_BITS(val, cfg->sky_wgt_val[i],
								DPU_CM_ARRAY_SKY_WGT_VAL_12_ARRAY_SKY_WGT_VAL_12_SHIFT,
								DPU_CM_ARRAY_SKY_WGT_VAL_12_ARRAY_SKY_WGT_VAL_12_MASK);
				DPU_REG_WRITE(hw, ARRAY_SKY_WGT_VAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->skin_hue_offset,
						DPU_CM_SKIN_HUE_OFFSET_SKIN_HUE_OFFSET_SHIFT,
						DPU_CM_SKIN_HUE_OFFSET_SKIN_HUE_OFFSET_MASK);
		DPU_REG_WRITE(hw, DPU_CM_SKIN_HUE_OFFSET, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->skin_val_gain,
						DPU_CM_SKIN_SATGAIN_VALGAIN_SKIN_VAL_GAIN_SHIFT,
						DPU_CM_SKIN_SATGAIN_VALGAIN_SKIN_VAL_GAIN_MASK);
		val = MERGE_MASK_BITS(val, cfg->skin_sat_gain,
			DPU_CM_SKIN_SATGAIN_VALGAIN_SKIN_SAT_GAIN_SHIFT,
			DPU_CM_SKIN_SATGAIN_VALGAIN_SKIN_SAT_GAIN_MASK);
		DPU_REG_WRITE(hw, DPU_CM_SKIN_SATGAIN_VALGAIN, val, CMDLIST_WRITE);

		// Greenery
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->greenery_hue_offset,
						DPU_CM_GREENERY_HUE_OFFSET_GREENERY_HUE_OFFSET_SHIFT,
						DPU_CM_GREENERY_HUE_OFFSET_GREENERY_HUE_OFFSET_MASK);
		DPU_REG_WRITE(hw, DPU_CM_GREENERY_HUE_OFFSET, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->greenery_val_gain,
						DPU_CM_GREENERY_SATGAIN_VALGAIN_GREENERY_VAL_GAIN_SHIFT,
						DPU_CM_GREENERY_SATGAIN_VALGAIN_GREENERY_VAL_GAIN_MASK);
		val = MERGE_MASK_BITS(val, cfg->greenery_sat_gain,
						DPU_CM_GREENERY_SATGAIN_VALGAIN_GREENERY_SAT_GAIN_SHIFT,
						DPU_CM_GREENERY_SATGAIN_VALGAIN_GREENERY_SAT_GAIN_MASK);
		DPU_REG_WRITE(hw, DPU_CM_GREENERY_SATGAIN_VALGAIN, val, CMDLIST_WRITE);

		// Sky
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->sky_hue_offset,
						DPU_CM_SKY_HUE_OFFSET_SKY_HUE_OFFSET_SHIFT,
						DPU_CM_SKY_HUE_OFFSET_SKY_HUE_OFFSET_MASK);
		DPU_REG_WRITE(hw, DPU_CM_SKY_HUE_OFFSET, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->sky_val_gain,
						DPU_CM_SKY_SATGAIN_VALGAIN_SKY_VAL_GAIN_SHIFT,
						DPU_CM_SKY_SATGAIN_VALGAIN_SKY_VAL_GAIN_MASK);
		val = MERGE_MASK_BITS(val, cfg->sky_sat_gain,
						DPU_CM_SKY_SATGAIN_VALGAIN_SKY_SAT_GAIN_SHIFT,
						DPU_CM_SKY_SATGAIN_VALGAIN_SKY_SAT_GAIN_MASK);
		DPU_REG_WRITE(hw, DPU_CM_SKY_SATGAIN_VALGAIN, val, CMDLIST_WRITE);

		for (i = 0; i < DPU_CM_ARRAY_HUE_HUE_PTS_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_hue_pts[i],
					DPU_CM_ARRAY_HUE_HUE_PTS_9_ARRAY_HUE_HUE_PTS_9_SHIFT,
					DPU_CM_ARRAY_HUE_HUE_PTS_9_ARRAY_HUE_HUE_PTS_9_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_HUE_PTS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_HUE_SAT_PTS_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_sat_pts[i],
					DPU_CM_ARRAY_HUE_SAT_PTS_15_ARRAY_HUE_SAT_PTS_15_SHIFT,
					DPU_CM_ARRAY_HUE_SAT_PTS_15_ARRAY_HUE_SAT_PTS_15_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_SAT_PTS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_HUE_VAL_PTS_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_val_pts[i],
					DPU_CM_ARRAY_HUE_VAL_PTS_0_ARRAY_HUE_VAL_PTS_0_SHIFT,
					DPU_CM_ARRAY_HUE_VAL_PTS_0_ARRAY_HUE_VAL_PTS_0_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_VAL_PTS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_HUE_PTS_RECI_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_pts_reciprocal[i],
					DPU_CM_ARRAY_HUE_PTS_RECIPROCAL_13_ARRAY_HUE_PTS_RECIPROCAL_13_SHIFT,
					DPU_CM_ARRAY_HUE_PTS_RECIPROCAL_13_ARRAY_HUE_PTS_RECIPROCAL_13_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_PTS_RECIPROCAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_SAT_PTS_RECI_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->sat_pts_reciprocal[i],
					DPU_CM_ARRAY_SAT_PTS_RECIPROCAL_4_ARRAY_SAT_PTS_RECIPROCAL_4_SHIFT,
					DPU_CM_ARRAY_SAT_PTS_RECIPROCAL_4_ARRAY_SAT_PTS_RECIPROCAL_4_MASK);
			DPU_REG_WRITE(hw, ARRAY_SAT_PTS_RECIPROCAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_VAL_PTS_RECI_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->val_pts_reciprocal[i],
					DPU_CM_ARRAY_VAL_PTS_RECIPROCAL_16_ARRAY_VAL_PTS_RECIPROCAL_16_SHIFT,
					DPU_CM_ARRAY_VAL_PTS_RECIPROCAL_16_ARRAY_VAL_PTS_RECIPROCAL_16_MASK);
			DPU_REG_WRITE(hw, ARRAY_VAL_PTS_RECIPROCAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_HUE_HUE_OFFSET_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_hue_offset[i],
					DPU_CM_ARRAY_HUE_HUE_OFFS_0_ARRAY_HUE_HUE_OFFS_0_SHIFT,
					DPU_CM_ARRAY_HUE_HUE_OFFS_0_ARRAY_HUE_HUE_OFFS_0_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_HUE_OFFS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_EDGE_CTRL_PTS_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->sat_edge_ctrl_pts[i],
					DPU_CM_ARRAY_SAT_EDGE_CTRL_PTS_0_ARRAY_SAT_EDGE_CTRL_PTS_0_SHIFT,
					DPU_CM_ARRAY_SAT_EDGE_CTRL_PTS_0_ARRAY_SAT_EDGE_CTRL_PTS_0_MASK);
			DPU_REG_WRITE(hw, ARRAY_SAT_EDGE_CTRL_PTS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_sat_gain_low[i],
					DPU_CM_ARRAY_HUE_SAT_GAIN_LOW_10_ARRAY_HUE_SAT_GAIN_LOW_10_SHIFT,
					DPU_CM_ARRAY_HUE_SAT_GAIN_LOW_10_ARRAY_HUE_SAT_GAIN_LOW_10_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_SAT_GAIN_LOW_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_sat_gain_mid[i],
					DPU_CM_ARRAY_HUE_SAT_GAIN_MID_6_ARRAY_HUE_SAT_GAIN_MID_6_SHIFT,
					DPU_CM_ARRAY_HUE_SAT_GAIN_MID_6_ARRAY_HUE_SAT_GAIN_MID_6_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_SAT_GAIN_MID_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_sat_gain_high[i],
					DPU_CM_ARRAY_HUE_SAT_GAIN_HIGH_9_ARRAY_HUE_SAT_GAIN_HIGH_9_SHIFT,
					DPU_CM_ARRAY_HUE_SAT_GAIN_HIGH_9_ARRAY_HUE_SAT_GAIN_HIGH_9_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_SAT_GAIN_HIGH_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_RECIPROCAL_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->sat_smt_reciprocal[i],
					DPU_CM_ARRAY_SAT_SMT_RECIPROCAL_0_ARRAY_SAT_SMT_RECIPROCAL_0_SHIFT,
					DPU_CM_ARRAY_SAT_SMT_RECIPROCAL_0_ARRAY_SAT_SMT_RECIPROCAL_0_MASK);
			DPU_REG_WRITE(hw, ARRAY_SAT_SMT_RECIPROCAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		for (i = 0; i < DPU_CM_ARRAY_EDGE_CTRL_PTS_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->val_edge_ctrl_pts[i],
					DPU_CM_ARRAY_VAL_EDGE_CTRL_PTS_2_ARRAY_VAL_EDGE_CTRL_PTS_2_SHIFT,
					DPU_CM_ARRAY_VAL_EDGE_CTRL_PTS_2_ARRAY_VAL_EDGE_CTRL_PTS_2_MASK);
			DPU_REG_WRITE(hw, ARRAY_VAL_EDGE_CTRL_PTS_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_val_gain_low[i],
					DPU_CM_ARRAY_HUE_VAL_GAIN_LOW_2_ARRAY_HUE_VAL_GAIN_LOW_2_SHIFT,
					DPU_CM_ARRAY_HUE_VAL_GAIN_LOW_2_ARRAY_HUE_VAL_GAIN_LOW_2_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_VAL_GAIN_LOW_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_val_gain_mid[i],
					DPU_CM_ARRAY_HUE_VAL_GAIN_MID_15_ARRAY_HUE_VAL_GAIN_MID_15_SHIFT,
					DPU_CM_ARRAY_HUE_VAL_GAIN_MID_15_ARRAY_HUE_VAL_GAIN_MID_15_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_VAL_GAIN_MID_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_GAIN_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->hue_val_gain_high[i],
				DPU_CM_ARRAY_HUE_VAL_GAIN_HIGH_11_ARRAY_HUE_VAL_GAIN_HIGH_11_SHIFT,
				DPU_CM_ARRAY_HUE_VAL_GAIN_HIGH_11_ARRAY_HUE_VAL_GAIN_HIGH_11_MASK);
			DPU_REG_WRITE(hw, ARRAY_HUE_VAL_GAIN_HIGH_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}
		for (i = 0; i < DPU_CM_ARRAY_RECIPROCAL_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->val_smt_reciprocal[i],
					DPU_CM_ARRAY_VAL_SMT_RECIPROCAL_1_ARRAY_VAL_SMT_RECIPROCAL_1_SHIFT,
					DPU_CM_ARRAY_VAL_SMT_RECIPROCAL_1_ARRAY_VAL_SMT_RECIPROCAL_1_MASK);
			DPU_REG_WRITE(hw, ARRAY_VAL_SMT_RECIPROCAL_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		// adaptive_mode
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->adaptive_mode,
				DPU_CM_ADAPTIVE_MODE_ADAPTIVE_MODE_SHIFT,
				DPU_CM_ADAPTIVE_MODE_ADAPTIVE_MODE_MASK);
		DPU_REG_WRITE(hw, DPU_CM_ADAPTIVE_MODE, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->value_mean_reciptocal,
				DPU_CM_VAL_MEAN_MEANRECIPROCAL_VALUE_MEAN_RECIPROCAL_SHIFT,
				DPU_CM_VAL_MEAN_MEANRECIPROCAL_VALUE_MEAN_RECIPROCAL_MASK);
		val = MERGE_MASK_BITS(val, cfg->value_mean,
				DPU_CM_VAL_MEAN_MEANRECIPROCAL_VALUE_MEAN_SHIFT,
				DPU_CM_VAL_MEAN_MEANRECIPROCAL_VALUE_MEAN_MASK);
		DPU_REG_WRITE(hw, DPU_CM_VAL_MEAN_MEANRECIPROCAL, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, (uint16_t)cfg->mean_gain,
				DPU_CM_MEAN_GAIN_MEAN_GAIN_SHIFT,
				DPU_CM_MEAN_GAIN_MEAN_GAIN_MASK);
		DPU_REG_WRITE(hw, DPU_CM_MEAN_GAIN, val, CMDLIST_WRITE);

		for (i = 0; i < GAIN_CURVE_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->gain_curve[i],
					DPU_CM_ARRAY_GAIN_CURVE_1_ARRAY_GAIN_CURVE_1_SHIFT,
					DPU_CM_ARRAY_GAIN_CURVE_1_ARRAY_GAIN_CURVE_1_MASK);
			DPU_REG_WRITE(hw, ARRAY_GAIN_CURVE_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->sat_thr_high,
				DPU_CM_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_SHIFT,
				DPU_CM_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_MASK);
		val = MERGE_MASK_BITS(val, cfg->sat_thr_low,
				DPU_CM_SAT_THRLOW_THRHIGH_SAT_THR_LOW_SHIFT,
				DPU_CM_SAT_THRLOW_THRHIGH_SAT_THR_LOW_MASK);
		DPU_REG_WRITE(hw, DPU_CM_SAT_THRLOW_THRHIGH, val, CMDLIST_WRITE);

		val = (uint32_t)cfg->sat_thr_reciprocal;
		DPU_REG_WRITE(hw, DPU_CM_SAT_THR_RECIPROCAL, val, CMDLIST_WRITE);

		for (i = 0; i < LUMA_WEIGHT_SIZE; ++i) {
			val = 0;
			val = MERGE_MASK_BITS(val, cfg->luma_weight[i],
					DPU_CM_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_SHIFT,
					DPU_CM_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_MASK);
			DPU_REG_WRITE(hw, ARRAY_LUMA_WEIGHT_BASE_0 + (i * 4), val, CMDLIST_WRITE);
		}

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->blender,
				DPU_CM_BLENDER_BLENDER_SHIFT,
				DPU_CM_BLENDER_BLENDER_MASK);
		DPU_REG_WRITE(hw, DPU_CM_BLENDER, val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, cfg->ink_thr,
				DPU_CM_INK_MODE_INK_THR_SHIFT,
				DPU_CM_INK_MODE_INK_THR_MASK);
		DPU_REG_WRITE(hw, DPU_CM_INK_MODE, val, CMDLIST_WRITE);
		DPU_DEBUG("PostCM Set done");
}

void dpu_hw_post_cm_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_CM_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_post_cm_status_dump(struct dpu_hw_blk *hw)
{
	dpu_cm_cm_en_t en_ctrl;
	dpu_cm_roi_en_t roi_en;
	dpu_cm_roi_h_start_hsize_t hstart_hsize;
	dpu_cm_roi_v_start_vsize_t vstart_vsize;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_CM_CM_EN);
	roi_en.val = DPU_REG_READ(hw, DPU_CM_ROI_EN);
	hstart_hsize.val = DPU_REG_READ(hw, DPU_CM_ROI_H_START_HSIZE);
	vstart_vsize.val = DPU_REG_READ(hw, DPU_CM_ROI_V_START_VSIZE);

	DPU_COLOR_INFO("cm: en=%d, roi_en=%d, h_start=%d, h_size=%d, v_start=%d, v_size=%d\n",
		en_ctrl.reg.enable, roi_en.reg.roi_en,
		hstart_hsize.reg.roi_h_start, hstart_hsize.reg.roi_h_size,
		vstart_vsize.reg.roi_v_start, vstart_vsize.reg.roi_v_size);
}