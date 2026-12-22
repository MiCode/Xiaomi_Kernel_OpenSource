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
#include "dpu_hw_dcmp_ops.h"

void dpu_hw_dcmp_enable(struct dpu_hw_blk *hw,
		 bool enable)
{
	if (!hw) {
		DPU_ERROR("demura/deburn_in dcmp invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_DEMURA_DCMP_DCMP_ENABLE, enable, CMDLIST_WRITE);
}

void dpu_hw_dcmp_set(struct dpu_hw_blk *hw,
		 struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_demb_cfg *cfg_all;
	struct dpu_dcmp_cfg *cfg;
	uint32_t val;
	int i;
	if (!hw || !hw_cfg) {
		DPU_ERROR("demura/deburn_in dcmp invalid hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*cfg_all)) {
		DPU_ERROR("demura/deburn_in dcmp invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*cfg_all));
	}

	cfg_all = hw_cfg->data;
	cfg = &cfg_all->dcmp;
	if (!cfg) {
		DPU_ERROR("demura/deburn_in dcmp is nullptr\n");
	}

	DPU_COLOR_DEBUG("demura/deburn_in dcmp frame_width %d, frame_height %d, cu_tar_bits %d, cfg->input_layers %d, cfg->block_size %d, pred_offset_3_de[0] %d, pred_offset_2_de[0] %d, long_glb_k[0]%d, short_glb_k[0] %d, pred_offset_3_nu[0]%d, pred_offset_2_nu[0]%d, pred_offset_1[0]%d, pred_offset_0[0]%d\n",
		cfg->frame_width, cfg->frame_height, cfg->cu_tar_bits, cfg->input_layers, cfg->block_size,
		cfg->pred_offset_3_de[0], cfg->pred_offset_2_de[0], cfg->long_glb_k[0], cfg->short_glb_k[0],
		cfg->pred_offset_3_nu[0], cfg->pred_offset_2_nu[0], cfg->pred_offset_1[0], cfg->pred_offset_0[0]);
	 /* DCMP_FRAME */
	val = 0;
	val = MERGE_BITS(val, cfg->frame_width, DPU_DEMURA_DCMP_DCMP_FRAME_FRM_WTH_SHIFT, DPU_DEMURA_DCMP_DCMP_FRAME_FRM_WTH_LENGTH);
	val = MERGE_BITS(val, cfg->frame_height, DPU_DEMURA_DCMP_DCMP_FRAME_FRM_HGT_SHIFT, DPU_DEMURA_DCMP_DCMP_FRAME_FRM_HGT_LENGTH);
	DPU_REG_WRITE(hw, DPU_DEMURA_DCMP_DCMP_FRAME, val, CMDLIST_WRITE);

	 /* DCMP_COMMON */
	val = 0;
	val = MERGE_BITS(val, cfg->input_layers, DPU_DEMURA_DCMP_DCMP_COMMON_INPUT_LAYERS_SHIFT, 3);
	val = MERGE_BITS(val, cfg->block_size, DPU_DEMURA_DCMP_DCMP_COMMON_BLOCK_SIZE_SHIFT, 2);
	DPU_REG_WRITE(hw, DPU_DEMURA_DCMP_DCMP_COMMON, val, CMDLIST_WRITE);

	 /* DCMP_CU_BIT */
	DPU_REG_WRITE(hw, DPU_DEMURA_DCMP_DCMP_CU_BIT, cfg->cu_tar_bits, CMDLIST_WRITE);

	 /* DCMP_CMP0-2 */
	for (i = 0; i < DCMP_ARRAY_COUNT; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->pred_offset_3_de[i], DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_3_DE_4_SHIFT, 4);
		val = MERGE_BITS(val, cfg->pred_offset_2_de[i], DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_PRED_OFFSET_2_DE_4_SHIFT, 4);
		val = MERGE_BITS(val, cfg->long_glb_k[i], DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_LONG_GLB_K_4_SHIFT, 4);
		val = MERGE_BITS(val, cfg->short_glb_k[i], DPU_DEMURA_DCMP_DCMP_CMP0_4_ARRAY_SHORT_GLB_K_4_SHIFT, 4);
		DPU_REG_WRITE(hw, DCMP_CMP0_BASE_0 + (i << 2), val, CMDLIST_WRITE);

		val = 0;
		cfg->pred_offset_3_nu[i] = cfg->pred_offset_3_nu[i] & DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_MASK;
		val = MERGE_BITS(val, cfg->pred_offset_3_nu[i], DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_3_NU_5_SHIFT, 10);
		cfg->pred_offset_2_nu[i] = cfg->pred_offset_2_nu[i] & DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_MASK;
		val = MERGE_BITS(val, cfg->pred_offset_2_nu[i], DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_2_NU_5_SHIFT, 10);
		cfg->pred_offset_1[i] = cfg->pred_offset_1[i] & DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_MASK;
		val = MERGE_BITS(val, cfg->pred_offset_1[i], DPU_DEMURA_DCMP_DCMP_CMP1_5_ARRAY_PRED_OFFSET_1_5_SHIFT, 10);
		DPU_REG_WRITE(hw, DCMP_CMP1_BASE_0 + (i << 2), val, CMDLIST_WRITE);

		DPU_REG_WRITE(hw, DCMP_CMP2_BASE_0 + (i << 2), cfg->pred_offset_0[i], CMDLIST_WRITE);
		DPU_COLOR_DEBUG("demura/deburn_in dcmp pred_offset_3_de[%d] %d, pred_offset_2_de[%d]%d, long_glb_k[%d]%d ,short_glb_k[%d]%d, pred_offset_3_nu[%d]%d, pred_offset_2_nu[%d]%d, pred_offset_1[%d]%d \n",
			i, cfg->pred_offset_3_de[i],
			i, cfg->pred_offset_2_de[i],
			i, cfg->long_glb_k[i],
			i, cfg->short_glb_k[i],
			i, cfg->pred_offset_3_nu[i],
			i, cfg->pred_offset_2_nu[i],
			i, cfg->pred_offset_1[i]);
	}

	 /* DCMP_TIME_CNT */
	DPU_REG_WRITE(hw, DPU_DEMURA_DCMP_DCMP_TIME_CNT, cfg->timeout_cnt, CMDLIST_WRITE);
 }

void dpu_hw_dcmp_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_POSTPIPE_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("demura/deburn_in dcmp flush\n");
}

void dpu_hw_dcmp_status_dump(struct dpu_hw_blk *hw)
{
	dpu_demura_dcmp_dcmp_enable_t en_ctrl;
	dpu_demura_dcmp_dcmp_frame_t frame_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_DEMURA_DCMP_DCMP_ENABLE);
	frame_size.val = DPU_REG_READ(hw, DPU_DEMURA_DCMP_DCMP_FRAME);

	DPU_COLOR_INFO("demura/deburn_in dcmp: en=%d, frm_hgt=%d, frm_wth=%d\n",
		en_ctrl.reg.enable,
		frame_size.reg.frm_hgt, frame_size.reg.frm_wth);
}
