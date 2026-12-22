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

 #include "dpu_color_common.h"
 #include "dpu_demura.h"
 #include "dpu_demura_dcmp.h"
 #include "dpu_postpipe.h"
#include "dpu_hw_demura_ops.h"

void dpu_hw_demura_enable(struct dpu_hw_blk *hw,
		bool enable)
{
	if (!hw) {
		DPU_ERROR("demura/deburn_in invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_DEMURA_DEMURA_ENABLE, enable, CMDLIST_WRITE);
}

void dpu_hw_demura_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_demb_cfg *cfg_all;
	struct dpu_demura_cfg *cfg;
	uint32_t val;
	int i;
	if (!hw || !hw_cfg) {
		DPU_ERROR("demura/deburn_in invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg_all)) {
		DPU_ERROR("demura/deburn_in invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg_all));
	}
	cfg_all = hw_cfg->data;
	cfg = &cfg_all->demura;
	if (!cfg) {
		DPU_ERROR("demura/deburn_in is nullptr\n");
	}

	DPU_COLOR_DEBUG("demura/deburn_in width %d, height %d, reduce_data %d, dynamic_gain_rang %d, gray_gain_rang %d, offsetdata_precision_sel %d, offset_layer %d",
		cfg->width, cfg->height, cfg->reduce_data, cfg->dynamic_gain_rang, cfg->gray_gain_rang, cfg->offsetdata_precision_sel, cfg->offset_layer);

	/* DEMURA_SIZE */
	val = 0;
	val = MERGE_BITS(val, cfg->width, DPU_DEMURA_DEMURA_SIZE_IMG_WIDTH_SHIFT, DPU_DEMURA_DEMURA_SIZE_IMG_WIDTH_LENGTH);
	val = MERGE_BITS(val, cfg->height, DPU_DEMURA_DEMURA_SIZE_IMG_HEIGHT_SHIFT, DPU_DEMURA_DEMURA_SIZE_IMG_HEIGHT_LENGTH);
	DPU_REG_WRITE(hw, DPU_DEMURA_DEMURA_SIZE, val, CMDLIST_WRITE);

	/* DEMURA_CTRL */
	val = 0;
	val = MERGE_BITS(val, cfg->reduce_data, DPU_DEMURA_DEMURA_CTRL_REDUCE_DATA_SHIFT, 12);
	val = MERGE_BITS(val, cfg->dynamic_gain_rang, DPU_DEMURA_DEMURA_CTRL_DYNAMIC_GAIN_RANGE_SHIFT, 1);
	val = MERGE_BITS(val, cfg->gray_gain_rang, DPU_DEMURA_DEMURA_CTRL_GRAY_GAIN_RANGE_SHIFT, 1);
	val = MERGE_BITS(val, cfg->offsetdata_precision_sel, DPU_DEMURA_DEMURA_CTRL_OFFSETDATA_PRECISION_SEL_SHIFT, 1);
	val = MERGE_BITS(val, cfg->offset_layer, DPU_DEMURA_DEMURA_CTRL_OFFSET_LAYER_SHIFT, 4);
	DPU_REG_WRITE(hw, DPU_DEMURA_DEMURA_CTRL, val, CMDLIST_WRITE);

	/* GL_NODE */
	for (i = 0; i < DEMURA_GL_NODE_LENGTH; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->glnode[i], DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_4_SHIFT, 12);
		val = MERGE_BITS(val, cfg->glnode_diff_coef[i], DPU_DEMURA_GL_NODE_4_ARRAY_GLNODE_DIFF_COEF_4_SHIFT, 16);
		DPU_REG_WRITE(hw, GL_NODE_BASE_0 + (i << 2), val, CMDLIST_WRITE);
		DPU_COLOR_DEBUG("demura/deburn_in glnode[%d] %d, glnode_diff_coef[%d] %d", i, cfg->glnode[i], i, cfg->glnode_diff_coef[i]);
	}

	/* GRAY_NODE & GRAY_GAIN */
	for (i = 0; i < DEMURA_GAIN_LENGTH; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->gray_node[i], DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_3_SHIFT, 12);
		val = MERGE_BITS(val, cfg->gray_node_diff_coef[i], DPU_DEMURA_GRAY_NODE_3_ARRAY_GRAY_NODE_DIFF_COEF_3_SHIFT, 16);
		DPU_REG_WRITE(hw, GRAY_NODE_BASE_0 + (i << 2), val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_BITS(val, cfg->gray_gain_r[i], DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_R_1_SHIFT, 8);
		val = MERGE_BITS(val, cfg->gray_gain_g[i], DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_G_1_SHIFT, 8);
		val = MERGE_BITS(val, cfg->gray_gain_b[i], DPU_DEMURA_GRAY_GAIN_1_ARRAY_GRAY_GAIN_B_1_SHIFT, 8);
		DPU_REG_WRITE(hw, GRAY_GAIN_BASE_0 + (i << 2), val, CMDLIST_WRITE);
		DPU_COLOR_DEBUG("demura/deburn_in gray_node[%d] %d, gray_node_diff_coef[%d] %d, gray_gain_r[%d] %d, gray_gain_g[%d] %d, gray_gain_b[%d] %d",
			i, cfg->gray_node[i], i, cfg->gray_node_diff_coef[i], i, cfg->gray_gain_r[i], i, cfg->gray_gain_g[i], i, cfg->gray_gain_b[i]);
	}

	/* DYNAMIC_GAIN */
	val = 0;
	val = MERGE_BITS(val, cfg->dynamic_gain_r, DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_R_SHIFT, 8);
	val = MERGE_BITS(val, cfg->dynamic_gain_g, DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_G_SHIFT, 8);
	val = MERGE_BITS(val, cfg->dynamic_gain_b, DPU_DEMURA_DYNAMIC_GAIN_DYNAMIC_GAIN_B_SHIFT, 8);
	DPU_REG_WRITE(hw, DPU_DEMURA_DYNAMIC_GAIN, val, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_DEMURA_TIMEOUT_TIME, cfg->timeout_cnt, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("demura/deburn_in dynamic_gain_r %d, dynamic_gain_g %d, dynamic_gain_b %d, timeout_cnt %d",
		cfg->dynamic_gain_r, cfg->dynamic_gain_g, cfg->dynamic_gain_b, cfg->timeout_cnt);
}

void dpu_hw_demura_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("demura/deburn_in invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("demura/deburn_in done\n");
}

void dpu_hw_demura_status_dump(struct dpu_hw_blk *hw)
{
	dpu_demura_demura_enable_t en_ctrl;
	dpu_demura_demura_size_t img_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_DEMURA_DEMURA_ENABLE);
	img_size.val = DPU_REG_READ(hw, DPU_DEMURA_DEMURA_SIZE);

	DPU_COLOR_INFO("demura/deburn_in: en=%d, frm_hgt=%d, frm_wth=%d\n",
		en_ctrl.reg.enable,
		img_size.reg.img_height, img_size.reg.img_width);
}

