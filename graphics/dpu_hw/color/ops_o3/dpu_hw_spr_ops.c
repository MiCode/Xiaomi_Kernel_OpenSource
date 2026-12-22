// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#include "dpu_spr.h"
#include "dpu_hw_spr_ops.h"
#include "dpu_color_common.h"

void dpu_hw_spr_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SPR_SPR_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_spr_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_spr_cfg *cfg;
	uint32_t val = 0;
	int i = 0;

	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
	}

	cfg = hw_cfg->data;

	DPU_REG_WRITE(hw, DPU_SPR_SPR_EOTF_EN, cfg->eotf_enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SPR_SPR_OETF_EN, cfg->eotf_enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SPR_SPR_ARRANGEMENT, cfg->arrangement_mode, CMDLIST_WRITE);

	// filter_coef
	val = 0;
	val = MERGE_BITS(val, cfg->filter_coef[0],
			DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->filter_coef[1],
			DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_1_SHIFT, 8);
	val = MERGE_BITS(val, cfg->filter_coef[2],
			DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->filter_coef[3],
			DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_1_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_SPR_SPR_FILTER_COEF, val, CMDLIST_WRITE);

	// up border ratio
	val = 0;
	val = MERGE_BITS(val, cfg->up_border_ratio[0],
			DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->up_border_ratio[1],
			DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_1_SHIFT, 8);
	val = MERGE_BITS(val, cfg->up_border_ratio[2],
			DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_2_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_SPR_UP_BORDERRATIO, val, CMDLIST_WRITE);

	// down border ratio
	val = 0;
	val = MERGE_BITS(val, cfg->down_border_ratio[0],
			DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->down_border_ratio[1],
			DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_1_SHIFT, 8);
	val = MERGE_BITS(val, cfg->down_border_ratio[2],
			DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_2_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_SPR_DOWN_BORDERRATIO, val, CMDLIST_WRITE);

	// left border ratio
	val = 0;
	val = MERGE_BITS(val, cfg->left_border_ratio[0],
			DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->left_border_ratio[1],
			DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_1_SHIFT, 8);
	val = MERGE_BITS(val, cfg->left_border_ratio[2],
			DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_2_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_SPR_LEFT_BORDERRATIO, val, CMDLIST_WRITE);

	// right border ratio
	val = 0;
	val = MERGE_BITS(val, cfg->right_border_ratio[0],
			DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_0_SHIFT, 8);
	val = MERGE_BITS(val, cfg->right_border_ratio[1],
			DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_1_SHIFT, 8);
	val = MERGE_BITS(val, cfg->right_border_ratio[2],
			DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_2_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_SPR_RIGHT_BORDERRATIO, val, CMDLIST_WRITE);

	// curve
	if (cfg->eotf_enable) {
		for (i = 0; i < TM_TRANSFER_LUT_SIZE; i++)
			DPU_REG_WRITE(hw, GAMMA_CURVE_0_BASE_0 + (i << 2),
					cfg->eotf_tbl[i], CMDLIST_WRITE);
	}

	// image size
	val = 0;
	val = MERGE_BITS(val, cfg->img_width,
			DPU_SPR_SPR_IMG_SIZE_IMG_WIDTH_SHIFT, 16);
	val = MERGE_BITS(val, cfg->img_height,
			DPU_SPR_SPR_IMG_SIZE_IMG_HEIGHT_SHIFT, 16);
	DPU_REG_WRITE(hw, DPU_SPR_SPR_IMG_SIZE, val, CMDLIST_WRITE);
}

void dpu_hw_spr_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SPR_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);

	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_spr_status_dump(struct dpu_hw_blk *hw)
{
	dpu_spr_spr_en_t enable;
	dpu_spr_spr_eotf_en_t eotf_enable;
	dpu_spr_spr_oetf_en_t oetf_enable;
	dpu_spr_spr_img_size_t img_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val = DPU_REG_READ(hw, DPU_SPR_SPR_EN);
	eotf_enable.val = DPU_REG_READ(hw, DPU_SPR_SPR_EOTF_EN);
	oetf_enable.val = DPU_REG_READ(hw, DPU_SPR_SPR_OETF_EN);
	img_size.val = DPU_REG_READ(hw, DPU_SPR_SPR_IMG_SIZE);

	DPU_COLOR_INFO("spr: en=%d, eotf_en=%d, oetf_en=%d, img_size=%dx%d\n",
		enable.reg.enable, eotf_enable.reg.eotf_en, oetf_enable.reg.oetf_en,
		img_size.reg.img_width, img_size.reg.img_height);
}

