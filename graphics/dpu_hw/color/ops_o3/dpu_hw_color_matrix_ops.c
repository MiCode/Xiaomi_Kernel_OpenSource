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
#include "dpu_color_matrix.h"
#include "dpu_postpipe.h"
#include "dpu_hw_color_matrix_ops.h"

void dpu_hw_color_matrix_enable(struct dpu_hw_blk *hw,
		bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	if (!enable) {
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_IGC_ENABLE, enable, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_CSCMATRIX_ENABLE, enable, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_ENABLE, enable, CMDLIST_WRITE);
	}
}

void dpu_hw_color_matrix_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_color_martix_cfg *cfg;
	uint32_t val;
	int i;
	if (!hw || !hw_cfg) {
		DPU_ERROR("invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg));
	}

	cfg = hw_cfg->data;
	/* igc */
	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_IGC_ENABLE, cfg->igc_enable, CMDLIST_WRITE);
	for (i = 0; i < (IGC_LUT_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->igc.lut[i << 1], DPU_COLOR_MATRIX_IGC_GAMMA_CURVE0_ARRAY_IGAMMA_CURVE_0_SHIFT,
				DPU_COLOR_MATRIX_IGC_GAMMA_CURVE0_ARRAY_LENGTH);
		val = MERGE_BITS(val, cfg->igc.lut[(i << 1) + 1],DPU_COLOR_MATRIX_IGC_GAMMA_CURVE0_ARRAY_IGAMMA_CURVE_1_SHIFT,
				DPU_COLOR_MATRIX_IGC_GAMMA_CURVE0_ARRAY_LENGTH);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_IGC_GAMMA_CURVE0 + (i << 2), val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_IGC_GAMMA_CURVE35, cfg->igc.lut[IGC_LUT_SIZE - 1], CMDLIST_WRITE);

	/* matrix */
	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_CSCMATRIX_ENABLE, cfg->matrix_enable, CMDLIST_WRITE);
	for (i = 0; i < POST_MATRIX_3X4_SIZE - 1; i = i + 2) {
		val = 0;
		val = MERGE_BITS(val, cfg->matrix.matrix[i],
				DPU_COLOR_MATRIX_CSCMATRIX_MATRIX0_ARRAY_MATRIX_0_SHIFT, 16);
		val = MERGE_BITS(val, cfg->matrix.matrix[i + 1],
				DPU_COLOR_MATRIX_CSCMATRIX_MATRIX0_ARRAY_MATRIX_1_SHIFT, 16);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_CSCMATRIX_MATRIX0 + (i << 1), val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_CSCMATRIX_MATRIX4,
			cfg->matrix.matrix[POST_MATRIX_3X4_SIZE - 1], CMDLIST_WRITE);

	for (i = 0; i < POST_MATRIX_3X4_OFFSET_SIZE; i++) {
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_CSCMATRIX_OFFSET0 + (i << 2),
				cfg->matrix.offset_tbl[i], CMDLIST_WRITE);
	}

	/* gc */
	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_ENABLE, cfg->gc_enable, CMDLIST_WRITE);
	for (i = 0; i < (GC_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->gc.r[i << 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_R0_ARRAY_GAMMA_CURVE_R_0_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		val = MERGE_BITS(val, cfg->gc.r[(i << 1) + 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_R0_ARRAY_GAMMA_CURVE_R_1_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_R0 + (i << 2), val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_BITS(val, cfg->gc.g[i << 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_G0_ARRAY_GAMMA_CURVE_G_0_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		val = MERGE_BITS(val, cfg->gc.g[(i << 1) + 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_G0_ARRAY_GAMMA_CURVE_G_1_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_G0 + (i << 2), val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_BITS(val, cfg->gc.b[i << 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_B0_ARRAY_GAMMA_CURVE_B_0_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		val = MERGE_BITS(val, cfg->gc.b[(i << 1) + 1], DPU_COLOR_MATRIX_GC_GAMMA_CURVE_B0_ARRAY_GAMMA_CURVE_B_1_SHIFT,
				DPU_COLOR_MATRIX_GC_GAMMA_CURVE_ARRAY_LENGTH);
		DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_B0 + (i << 2), val, CMDLIST_WRITE);
	}

	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_R147, cfg->gc.r[GC_SIZE - 1], CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_G147, cfg->gc.g[GC_SIZE - 1], CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_COLOR_MATRIX_GC_GAMMA_CURVE_B147, cfg->gc.b[GC_SIZE - 1], CMDLIST_WRITE);
}

void dpu_hw_color_matrix_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_color_matrix_status_dump(struct dpu_hw_blk *hw)
{
	dpu_color_matrix_igc_enable_t igc_en_ctrl;
	dpu_color_matrix_cscmatrix_enable_t cscmatrix_en_ctrl;
	dpu_color_matrix_gc_enable_t gc_en_ctrl;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	igc_en_ctrl.val = DPU_REG_READ(hw, DPU_COLOR_MATRIX_IGC_ENABLE);
	cscmatrix_en_ctrl.val = DPU_REG_READ(hw, DPU_COLOR_MATRIX_CSCMATRIX_ENABLE);
	gc_en_ctrl.val = DPU_REG_READ(hw, DPU_COLOR_MATRIX_GC_ENABLE);


	DPU_COLOR_INFO("color_matrix: igc_en=%d, cscmatrix_en=%d, gc_en=%d\n",
		igc_en_ctrl.reg.igc_enable,
		cscmatrix_en_ctrl.reg.cscmatrix_enable,
		gc_en_ctrl.reg.gc_enable);
}
