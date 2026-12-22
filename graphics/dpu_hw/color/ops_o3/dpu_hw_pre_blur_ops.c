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
#include "dpu_hw_blur_scl_wrapper.h"
#include "dpu_color_common.h"
#include "dpu_hw_pre_blur_ops.h"

void dpu_hw_pre_blur_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_BLUR_EN, enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_EN, enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_EN, enable, CMDLIST_WRITE);
}

static void dpu_hw_blur_set(struct dpu_hw_blk *hw, struct dpu_blur_cfg *blur_cfg)
{
	uint32_t val = 0;
	int i;

	/* 0x48 input size */
	val = MERGE_MASK_BITS(val, blur_cfg->in_width,
			DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_WIDTH_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, blur_cfg->in_height,
			DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_HEIGHT_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG_BLUR_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG,
			val, CMDLIST_WRITE);

	/* 0x4c * 7 blur weight & offset */
	for (i = 0; i < BLUR_ARRAY_SIZE; ++i) {
		DPU_REG_WRITE(hw, BLUR_WEIGHT_BASE_0 + (i << 2),
				blur_cfg->blur_weight[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, BLUR_OFFSET_BASE_0 + (i << 2),
				blur_cfg->blur_offset[i], CMDLIST_WRITE);
	}
}

static void dpu_hw_scl_blur_set(struct dpu_hw_blk *hw, struct dpu_blur_cfg *blur_cfg)
{
	int i;
	uint32_t val = 0;

	/* 0x98 input size */
	val = MERGE_MASK_BITS(val, blur_cfg->in_width,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_WIDTH_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, blur_cfg->in_height,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_HEIGHT_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG_SCL_UPBLUR_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG, val, CMDLIST_WRITE);

	/* 0x9c output size */
	val = 0;
	val = MERGE_MASK_BITS(val, blur_cfg->out_width,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_WIDTH_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, blur_cfg->out_height,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_HEIGHT_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG_SCL_UPBLUR_OUTPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG, val, CMDLIST_WRITE);

	/* 0xa0 step hor */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_HORI,
			blur_cfg->step_hor, CMDLIST_WRITE);
	/* 0xa4 step ver */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_STEP_VERT,
			blur_cfg->step_ver, CMDLIST_WRITE);


	for (i = 0; i < SCL_BLUR_LUT_SIZE; ++i) {
		/* 0xa8 * 128 lut coef 0 */
		DPU_REG_WRITE(hw, SCL_LUT_COEF_0_BASE_0 + (i << 2),
				blur_cfg->lut_coef_0[i], CMDLIST_WRITE);

		/* 0x2a8 * 128 lut coef 1 */
		DPU_REG_WRITE(hw, SCL_LUT_COEF_1_BASE_0 + (i << 2),
				blur_cfg->lut_coef_1[i], CMDLIST_WRITE);

		/* 0x4a8 * 128 lut coef 2 */
		DPU_REG_WRITE(hw, SCL_LUT_COEF_2_BASE_0 + (i << 2),
				blur_cfg->lut_coef_2[i], CMDLIST_WRITE);

		/* 0x6a8 * 128 lut coef 3 */
		DPU_REG_WRITE(hw, SCL_LUT_COEF_3_BASE_0 + (i << 2),
				blur_cfg->lut_coef_3[i], CMDLIST_WRITE);
	}
}

static void dpu_hw_noise_blur_set(struct dpu_hw_blk *hw, struct dpu_blur_cfg *blur_cfg)
{
	int i;
	uint32_t val = 0;

	/* 0x8c8 input size */
	val = MERGE_MASK_BITS(val, blur_cfg->out_width,
			DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_WIDTH_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, blur_cfg->out_height,
			DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_HEIGHT_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG_NOISE_BLUR_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG,
			val, CMDLIST_WRITE);

	/* 0x8cc mono mode enable */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_MONO_MODE,
			blur_cfg->mono_mode_en, CMDLIST_WRITE);
	/* 0x8d0 gauss mode enable */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_GAUSS_MODE,
			blur_cfg->gauss_mode_en, CMDLIST_WRITE);
	/* 0x8d4 init seed */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_INIT_SEED,
			blur_cfg->init_seed, CMDLIST_WRITE);
	/* 0x8d8 gain strength */
	DPU_REG_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_GRAIN_STRE,
			blur_cfg->gain_strength, CMDLIST_WRITE);

	for (i = 0; i < NOISE_BLUR_LUT_SIZE; ++i) {
		DPU_REG_WRITE(hw, NOISE_LUT_Y_BASE_0 + (i << 2),
				blur_cfg->noise_lut.lut_y[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, NOISE_LUT_CB_BASE_0 + (i << 2),
				blur_cfg->noise_lut.lut_cb[i], CMDLIST_WRITE);
		DPU_REG_WRITE(hw, NOISE_LUT_CR_BASE_0 + (i << 2),
				blur_cfg->noise_lut.lut_cr[i], CMDLIST_WRITE);
	}
}

void dpu_hw_pre_blur_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_blur_cfg *blur_cfg;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (unlikely(!hw_cfg->data || hw_cfg->len != sizeof(struct dpu_blur_cfg))) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_blur_cfg));
		return;
	}

	blur_cfg = hw_cfg->data;

	dpu_hw_blur_set(hw, blur_cfg);

	dpu_hw_scl_blur_set(hw, blur_cfg);

	dpu_hw_noise_blur_set(hw, blur_cfg);
}

void dpu_hw_pre_blur_flush(struct dpu_hw_blk *hw)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_BITMASK_WRITE(hw, DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS, 0x1,
			DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT,
			DPU_HW_BLUR_SCL_WRAPPER_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK,
			DIRECT_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_pre_blur_status_dump(struct dpu_hw_blk *hw)
{
	dpu_hw_blur_scl_wrapper_blur_en_t enable;
	dpu_hw_blur_scl_wrapper_blur_in_img_t in_img;
	dpu_hw_blur_scl_wrapper_scl_en_t scl_enable;
	dpu_hw_blur_scl_wrapper_scl_in_img_t scl_in_img;
	dpu_hw_blur_scl_wrapper_scl_out_img_t scl_out_img;
	dpu_hw_blur_scl_wrapper_noise_en_t noise_enable;
	dpu_hw_blur_scl_wrapper_noise_in_img_t noise_in_img;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_BLUR_EN);
	in_img.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_BLUR_IN_IMG);

	scl_enable.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_EN);
	scl_in_img.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_IN_IMG);
	scl_out_img.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_SCL_OUT_IMG);

	noise_enable.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_EN);
	noise_in_img.val = DPU_REG_READ(hw, DPU_HW_BLUR_SCL_WRAPPER_NOISE_IN_IMG);

	DPU_COLOR_INFO("pre_blur: en=%d, in_img=%dx%d, scl_en=%d, scl_in_img=%dx%d, scl_out_img=%dx%d, noise_en=%d, noise_in_img=%dx%d\n",
		enable.reg.blur_enable,
		in_img.reg.blur_input_width, in_img.reg.blur_input_height,
		scl_enable.reg.scl_upblur_enable,
		scl_in_img.reg.scl_upblur_input_width, scl_in_img.reg.scl_upblur_input_height,
		scl_out_img.reg.scl_upblur_output_width, scl_out_img.reg.scl_upblur_output_height,
		noise_enable.reg.noise_blur_enable,
		noise_in_img.reg.noise_blur_input_width, noise_in_img.reg.noise_blur_input_height);

}
