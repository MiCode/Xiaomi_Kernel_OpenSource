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

#include "dpu_hw_pre_de_ops.h"
#include "dpu_de.h"
#include "dpu_color_common.h"

void dpu_hw_pre_de_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_DE_DE_EN, enable, CMDLIST_WRITE);
}

static void de_pyramid_filter(struct dpu_hw_blk *hw,
		struct dpu_de_cfg *de_cfg)
{
	int i;
	uint32_t val = 0;

	/* 0x54 shift bit weight */
	val = MERGE_MASK_BITS(val, de_cfg->sft_bit_weight.lyr_0,
			DPU_DE_LYR01_SFT_BIT_WGT_FIRST_SHIFT_BIT_WEIGHT_SHIFT,
			DPU_DE_LYR01_SFT_BIT_WGT_FIRST_SHIFT_BIT_WEIGHT_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->sft_bit_weight.lyr_1,
			DPU_DE_LYR01_SFT_BIT_WGT_SECOND_SHIFT_BIT_WEIGHT_SHIFT,
			DPU_DE_LYR01_SFT_BIT_WGT_SECOND_SHIFT_BIT_WEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_DE_LYR01_SFT_BIT_WGT, val, CMDLIST_WRITE);

	/* 0x46c shift bit */
	val = 0;
	val = MERGE_MASK_BITS(val, de_cfg->sft_bit.lyr_0,
			DPU_DE_LYR01_BIT_SFT_FIRST_BIT_SFT_SHIFT,
			DPU_DE_LYR01_BIT_SFT_FIRST_BIT_SFT_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->sft_bit.lyr_1,
			DPU_DE_LYR01_BIT_SFT_SECOND_BIT_SFT_SHIFT,
			DPU_DE_LYR01_BIT_SFT_SECOND_BIT_SFT_MASK);
	DPU_REG_WRITE(hw, DPU_DE_LYR01_BIT_SFT, val, CMDLIST_WRITE);

	/* pryamid gauss filter */
	for (i = 0; i < GAUSS_KERNEL_NUM_3X3; ++i) {
		DPU_REG_WRITE(hw, LYR0_GS_FLT_WGT_BASE_0 + (i << 2),
				de_cfg->gauss_kernel.lyr0_gauss_kernel[i],
				CMDLIST_WRITE);
	}

	for (i = 0; i < GAUSS_KERNEL_NUM_3X5; ++i) {
		DPU_REG_WRITE(hw, LYR1_GS_FLT_WGT_BASE_0 + (i << 2),
				de_cfg->gauss_kernel.lyr1_gauss_kernel[i],
				CMDLIST_WRITE);
	}
}

static void de_tow_band_intensity_adjustment(struct dpu_hw_blk *hw,
		struct dpu_de_cfg *de_cfg)
{
	uint32_t val = 0;
	int i;

	// if (de_cfg->ink_mode_en) {
	// 	DPU_COLOR_DEBUG("skip intensity adjustment for ink mode\n");
	// 	return;
	// }

	/* luma/contrast lut */
	for (i = 0; i < DE_LUMA_LUT_SIZE; ++i) {
		DPU_REG_WRITE(hw, ARRAY_LUMA_BASE_0 + (i << 2),
				de_cfg->luma_lut[i],
				CMDLIST_WRITE);

		DPU_REG_WRITE(hw, ARRAY_CONTRAST_BASE_0 + (i << 2),
				de_cfg->contrast_lut[i],
				CMDLIST_WRITE);
	}

	/* pryamid residual lut */
	for (i = 0; i < DE_UV_LUT_SIZE; ++i) {
		DPU_REG_WRITE(hw, ARRAY_LYR0_MAP_BASE_0 + (i << 2),
				de_cfg->lyr0_map[i],
				CMDLIST_WRITE);

		DPU_REG_WRITE(hw, ARRAY_LYR1_MAP_BASE_0 + (i << 2),
				de_cfg->lyr1_map[i],
				CMDLIST_WRITE);
	}

	/*  0x470 edge contrase smooth ratio */
	val = MERGE_MASK_BITS(val, de_cfg->edge_ratio,
			DPU_DE_CONTRAST_SMOOTH_RATIO_EDGE_RATIO_SHIFT,
			DPU_DE_CONTRAST_SMOOTH_RATIO_EDGE_RATIO_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->contrast_smooth_ratio,
			DPU_DE_CONTRAST_SMOOTH_RATIO_CONTRAST_SMOOTH_RATIO_SHIFT,
			DPU_DE_CONTRAST_SMOOTH_RATIO_CONTRAST_SMOOTH_RATIO_MASK);
	DPU_REG_WRITE(hw, DPU_DE_CONTRAST_SMOOTH_RATIO, val, CMDLIST_WRITE);
}

static void de_amplitude_control(struct dpu_hw_blk *hw,
		struct dpu_de_cfg *de_cfg)
{
	// if (de_cfg->ink_mode_en) {
	// 	DPU_COLOR_DEBUG("skip intensity adjustment for ink mode\n");
	// 	return;
	// }

	DPU_REG_WRITE(hw, ARRAY_LYR_BLK_CLP_BASE_0, de_cfg->blk_clp.lyr_0,
			CMDLIST_WRITE);
	DPU_REG_WRITE(hw, ARRAY_LYR_BLK_CLP_BASE_1, de_cfg->blk_clp.lyr_1,
			CMDLIST_WRITE);

	DPU_REG_WRITE(hw, ARRAY_LYR_WHT_CLP_BASE_0, de_cfg->wht_clp.lyr_0,
			CMDLIST_WRITE);
	DPU_REG_WRITE(hw, ARRAY_LYR_WHT_CLP_BASE_1, de_cfg->wht_clp.lyr_1,
			CMDLIST_WRITE);
}

static void de_tow_band_fusion(struct dpu_hw_blk *hw,
		struct dpu_de_cfg *de_cfg)
{
	uint32_t val = 0;
	int i;

	// if (de_cfg->ink_mode_en) {
	// 	DPU_COLOR_DEBUG("skip de_tow_band_fusion for ink mode\n");
	// 	return;
	// }

	if (de_cfg->outlier_remove_en) {
		DPU_COLOR_DEBUG("outlier remove is enabled\n");
		val = MERGE_MASK_BITS(val, de_cfg->inlier_threshold,
				DPU_DE_INLIER_OUTLIER_THD_NUM_INLIER_THRESHOLD_SHIFT,
				DPU_DE_INLIER_OUTLIER_THD_NUM_INLIER_THRESHOLD_MASK);
		val = MERGE_MASK_BITS(val, de_cfg->outlier_threshold,
				DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_SHIFT,
				DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_MASK);
		val = MERGE_MASK_BITS(val, de_cfg->outliter_threshold_number,
				DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_NUM_SHIFT,
				DPU_DE_INLIER_OUTLIER_THD_NUM_OUTLIER_THRESHOLD_NUM_MASK);
		DPU_REG_WRITE(hw, DPU_DE_INLIER_OUTLIER_THD_NUM, val, CMDLIST_WRITE);
	} else {
		DPU_COLOR_DEBUG("outlier remove is disabled\n");
	}

	if (de_cfg->uv_proc_en) {
		/* 0x480 ublend ration */
		DPU_REG_WRITE(hw, DPU_DE_UBLEND_RATIO, de_cfg->ublend_ratio,
				CMDLIST_WRITE);

		/* 0x 484 * 65 UV lut */
		for (i = 0; i < DE_UV_LUT_SIZE; ++i) {
			DPU_REG_WRITE(hw, ARRAY_UV_MAP_BASE_0 + (i << 2),
					de_cfg->uv_lut[i], CMDLIST_WRITE);
		}
		DPU_COLOR_DEBUG("uv_proc_en is enabled\n");

	} else {
		DPU_COLOR_DEBUG("uv_proc_en is disabled\n");
	}
}

static void de_smooth_output(struct dpu_hw_blk *hw,
		struct dpu_de_cfg *de_cfg)
{
	uint32_t val = 0;

	/* 0x474 */
	val = MERGE_MASK_BITS(val, de_cfg->noise_value,
			DPU_DE_NOISE_MEDIAN_RATIO_NOISE_VALUE_SHIFT,
			DPU_DE_NOISE_MEDIAN_RATIO_NOISE_VALUE_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->median_ratio,
			DPU_DE_NOISE_MEDIAN_RATIO_MEDIAN_RATIO_SHIFT,
			DPU_DE_NOISE_MEDIAN_RATIO_MEDIAN_RATIO_MASK);
	DPU_REG_WRITE(hw, DPU_DE_NOISE_MEDIAN_RATIO, val, CMDLIST_WRITE);

	/* 0x478 */
	DPU_REG_WRITE(hw, DPU_DE_LAP_RATIO, de_cfg->lap_ratio, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, de_cfg->lyr_max_offset,
			DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MAX_OFFSET_SHIFT,
			DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MAX_OFFSET_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->lyr_min_offset,
			DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MIN_OFFSET_SHIFT,
			DPU_DE_LYR_MAX_MIN_OFFSET_LYR_MIN_OFFSET_MASK);
	DPU_REG_WRITE(hw, DPU_DE_LYR_MAX_MIN_OFFSET, val, CMDLIST_WRITE);
}

static void dpu_pre_de_dump(struct dpu_de_cfg *de_cfg)
{
	DPU_COLOR_DEBUG("input size %dx%d\n", de_cfg->img_width, de_cfg->img_height);

	DPU_COLOR_DEBUG("contrast_lut:\n");
	for (int i = 0; i < DE_LUMA_LUT_SIZE; ++i) {
		DPU_COLOR_DEBUG("%d,\n", de_cfg->contrast_lut[i]);
	}

	DPU_COLOR_DEBUG("luma_lut:\n");
	for (int i = 0; i < DE_LUMA_LUT_SIZE; ++i) {
		DPU_COLOR_DEBUG("%d,\n", de_cfg->luma_lut[i]);
	}

	DPU_COLOR_DEBUG("gauss_kernel 0:\n");
	for (int i = 0; i < GAUSS_KERNEL_NUM_3X3; ++i) {
		DPU_COLOR_DEBUG("%d,\n", de_cfg->gauss_kernel.lyr0_gauss_kernel[i]);
	}

	DPU_COLOR_DEBUG("lyr0_map\n");
	for (int i = 0; i < DE_UV_LUT_SIZE; ++i) {
		DPU_COLOR_DEBUG("%d,\n", de_cfg->lyr0_map[i]);
	}

	DPU_COLOR_DEBUG("gauss_kernel 1\n");
	for (int i = 0; i < GAUSS_KERNEL_NUM_3X5; ++i) {
		DPU_COLOR_DEBUG("%d,", de_cfg->gauss_kernel.lyr1_gauss_kernel[i]);
	}

	DPU_COLOR_DEBUG("lyr1_map:\n");
	for (int i = 0; i < DE_UV_LUT_SIZE; ++i) {
		DPU_COLOR_DEBUG("%d,\n", de_cfg->lyr1_map[i]);
	}

	DPU_COLOR_DEBUG("blk_clp:\n");
	DPU_COLOR_DEBUG("%d,\n", de_cfg->blk_clp.lyr_0);
	DPU_COLOR_DEBUG("%d,\n", de_cfg->blk_clp.lyr_1);


	DPU_COLOR_DEBUG("offset_low:\n");
	DPU_COLOR_DEBUG("%d,\n", de_cfg->offset_low.lyr_0);
	DPU_COLOR_DEBUG("%d,\n", de_cfg->offset_low.lyr_1);


	DPU_COLOR_DEBUG("thd_high:\n");
	DPU_COLOR_DEBUG("%d,\n", de_cfg->thd_high.lyr_0);
	DPU_COLOR_DEBUG("%d,\n", de_cfg->thd_high.lyr_1);


	DPU_COLOR_DEBUG("wht_clp:\n");
	DPU_COLOR_DEBUG("%d,\n", de_cfg->wht_clp.lyr_0);
	DPU_COLOR_DEBUG("%d,\n", de_cfg->wht_clp.lyr_1);

	DPU_COLOR_DEBUG("uv_lut:");
	for (int i = 0; i < DE_UV_LUT_SIZE; ++i) {
		DPU_COLOR_DEBUG("%d,", de_cfg->uv_lut[i]);
	}

	DPU_COLOR_DEBUG("contrast_smooth_ratio: %d\n", de_cfg->contrast_smooth_ratio);

	DPU_COLOR_DEBUG("edge_ratio: %d\n", de_cfg->edge_ratio);

	DPU_COLOR_DEBUG("sft_bit first: %d\n", de_cfg->sft_bit.lyr_0);
	DPU_COLOR_DEBUG("sft_bit_weight first: %d\n", de_cfg->sft_bit_weight.lyr_0);

	DPU_COLOR_DEBUG("ink_mode_en: %d\n", de_cfg->ink_mode_en);

	DPU_COLOR_DEBUG("ink_lf_thd: %d\n", de_cfg->ink_lf_thd);

	DPU_COLOR_DEBUG("ink_mf_thd: %d\n", de_cfg->ink_mf_thd);

	DPU_COLOR_DEBUG("inlier_threshold\n: %d", de_cfg->inlier_threshold);

	DPU_COLOR_DEBUG("lap_ratio: %d\n", de_cfg->lap_ratio);

	DPU_COLOR_DEBUG("lyr_max_offset: %d\n", de_cfg->lyr_max_offset);

	DPU_COLOR_DEBUG("lyr_min_offset: %d\n", de_cfg->lyr_min_offset);

	DPU_COLOR_DEBUG("median_ratio: %d\n", de_cfg->median_ratio);

	DPU_COLOR_DEBUG("noise_value: %d\n", de_cfg->noise_value);

	DPU_COLOR_DEBUG("ns_en: %d\n", de_cfg->ns_en);

	DPU_COLOR_DEBUG("outlier_remove_en: %d\n", de_cfg->outlier_remove_en);

	DPU_COLOR_DEBUG("outlier_threshold: %d\n", de_cfg->outlier_threshold);

	DPU_COLOR_DEBUG("outliter_threshold_number: %d\n", de_cfg->outliter_threshold_number);

	DPU_COLOR_DEBUG("sft_bit second: %d\n", de_cfg->sft_bit.lyr_1);
	DPU_COLOR_DEBUG("sft_bit_weight second: %d\n", de_cfg->sft_bit_weight.lyr_1);

	DPU_COLOR_DEBUG("ublend_ratio: %d\n", de_cfg->ublend_ratio);

	DPU_COLOR_DEBUG("uv_proc_en: %d\n", de_cfg->uv_proc_en);
}

void dpu_hw_pre_de_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_de_cfg *de_cfg;
	uint32_t val = 0;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (unlikely(!hw_cfg->data || hw_cfg->len != sizeof(struct dpu_de_cfg))) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_de_cfg));
		return;
	}

	de_cfg = hw_cfg->data;

	DPU_COLOR_DEBUG("set pre_de\n");
	dpu_pre_de_dump(de_cfg);
	/* input size */
	val = MERGE_MASK_BITS(val, de_cfg->img_height,
			DPU_DE_DE_IMG_SIZE_IMG_HEIGHT_SHIFT,
			DPU_DE_DE_IMG_SIZE_IMG_HEIGHT_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->img_width,
			DPU_DE_DE_IMG_SIZE_IMG_WIDTH_SHIFT,
			DPU_DE_DE_IMG_SIZE_IMG_WIDTH_MASK);
	DPU_REG_WRITE(hw, DPU_DE_DE_IMG_SIZE, val, CMDLIST_WRITE);

	/* array_lyr_offset_low */
	DPU_REG_WRITE(hw, ARRAY_LYR_OFFSET_LOW_BASE_0, de_cfg->offset_low.lyr_0,
			CMDLIST_WRITE);
	DPU_REG_WRITE(hw, ARRAY_LYR_OFFSET_LOW_BASE_1, de_cfg->offset_low.lyr_1,
			CMDLIST_WRITE);

	/* array_lyr_thd_high */
	DPU_REG_WRITE(hw, ARRAY_LYR_THD_HIGH_BASE_0, de_cfg->thd_high.lyr_0,
			CMDLIST_WRITE);
	DPU_REG_WRITE(hw, ARRAY_LYR_THD_HIGH_BASE_1, de_cfg->thd_high.lyr_1,
			CMDLIST_WRITE);

	/* enable sub feature */
	DPU_REG_WRITE(hw, DPU_DE_UV_PROC_EN, de_cfg->uv_proc_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_DE_OUTLIER_REMOVE_EN, de_cfg->outlier_remove_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_DE_NS_EN, de_cfg->ns_en, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_DE_INK_MODE_EN, de_cfg->ink_mode_en, CMDLIST_WRITE);

	de_pyramid_filter(hw, de_cfg);

	de_tow_band_intensity_adjustment(hw, de_cfg);
	de_amplitude_control(hw, de_cfg);

	de_tow_band_fusion(hw, de_cfg);

	de_smooth_output(hw, de_cfg);

	/* 0x58c */
	val = 0;
	val = MERGE_MASK_BITS(val, de_cfg->ink_lf_thd,
			DPU_DE_LF_MF_THD_INK_LF_THD_SHIFT,
			DPU_DE_LF_MF_THD_INK_LF_THD_MASK);
	val = MERGE_MASK_BITS(val, de_cfg->ink_mf_thd,
			DPU_DE_LF_MF_THD_INK_MF_THD_SHIFT,
			DPU_DE_LF_MF_THD_INK_MF_THD_MASK);
	DPU_REG_WRITE(hw, DPU_DE_LF_MF_THD, val, CMDLIST_WRITE);
}

void dpu_hw_pre_de_flush(struct dpu_hw_blk *hw)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_DE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_pre_de_status_dump(struct dpu_hw_blk *hw)
{
	dpu_de_de_en_t en_ctrl;
	dpu_de_de_img_size_t img_size;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_DE_DE_EN);
	img_size.val = DPU_REG_READ(hw, DPU_DE_DE_IMG_SIZE);

	DPU_COLOR_INFO("pre_de: en=%d, img_size=%dx%d\n",
		en_ctrl.reg.enable,
		img_size.reg.img_width,
		img_size.reg.img_height);
}
