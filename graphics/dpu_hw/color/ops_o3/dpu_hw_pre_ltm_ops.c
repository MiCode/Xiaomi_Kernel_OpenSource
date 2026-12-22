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

#include "dpu_reg_ops.h"
#include "dpu_preltm.h"
#include "dpu_color_common.h"
#include "dpu_hw_pre_ltm_ops.h"


void dpu_hw_pre_ltm_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_PRELTM_ENABLE_CTRL, enable, CMDLIST_WRITE);
	if (enable) {
		// DPU_REG_WRITE(hw, DPU_PRELTM_FIRST_FRAME_CTRL, 0x01, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, DPU_PRELTM_HIST_READ_DONE, 0x01, CMDLIST_WRITE);
	}
}

void dpu_hw_pre_ltm_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	uint32_t pingpong;
	dpu_hw_pre_ltm_read_ping_pong(hw, &pingpong);
	DPU_DEBUG("PRELTM PINGPONG %u", pingpong);
	struct dpu_pre_ltm_cfg *cfg;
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

	DPU_REG_WRITE(hw, DPU_PRELTM_FIRST_FRAME_CTRL, cfg->is_first_frame, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->block_num_h,
			DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_H_SHIFT,
			DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_H_MASK);
	val = MERGE_MASK_BITS(val, cfg->block_num_w,
			DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_W_SHIFT,
			DPU_PRELTM_BLOCK_NUM_BLOCK_NUM_W_MASK);
	DPU_REG_WRITE(hw, DPU_PRELTM_BLOCK_NUM, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->block_height,
			DPU_PRELTM_BLOCK_SIZE_BLOCK_HEIGHT_SHIFT,
			DPU_PRELTM_BLOCK_SIZE_BLOCK_HEIGHT_MASK);
	val = MERGE_MASK_BITS(val, cfg->block_width,
			DPU_PRELTM_BLOCK_SIZE_BLOCK_WIDTH_SHIFT,
			DPU_PRELTM_BLOCK_SIZE_BLOCK_WIDTH_MASK);
	DPU_REG_WRITE(hw, DPU_PRELTM_BLOCK_SIZE, val, CMDLIST_WRITE);

	val =0;
	val = MERGE_MASK_BITS(val, cfg->block_h_reci,
			DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_H_RECI_SHIFT,
			DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_H_RECI_MASK);
	val = MERGE_MASK_BITS(val, cfg->block_w_reci,
			DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_W_RECI_SHIFT,
			DPU_PRELTM_BLOCK_SIZE_RECI_BLOCK_W_RECI_MASK);
	DPU_REG_WRITE(hw, DPU_PRELTM_BLOCK_SIZE_RECI, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg->sample_h_ratio,
			DPU_PRELTM_SAMPLE_RATIO_SAMPLE_H_RATIO_SHIFT,
			DPU_PRELTM_SAMPLE_RATIO_SAMPLE_H_RATIO_MASK);
	val = MERGE_MASK_BITS(val, cfg->sample_w_ratio,
			DPU_PRELTM_SAMPLE_RATIO_SAMPLE_W_RATIO_SHIFT,
			DPU_PRELTM_SAMPLE_RATIO_SAMPLE_W_RATIO_MASK);
	DPU_REG_WRITE(hw, DPU_PRELTM_SAMPLE_RATIO, val, CMDLIST_WRITE);

	for (i = 0; i < PRE_LTM_RGB_MATRIX_SIZE; ++i) {
		DPU_REG_WRITE(hw, RGB_MATRIX_BASE_0 + (i << 2), cfg->rgb_matrix[i], CMDLIST_WRITE);
	}

	for (i = 0; i < PRE_LTM_LOCAL_CURVE_ARRAY_SIZE / 2; ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, cfg->local_curve[i * 2],
				DPU_PRELTM_ARRAY_LOCAL_CURVE_EVEN_SHIFT,
				DPU_PRELTM_ARRAY_LOCAL_CURVE_EVEN_MASK);
		val = MERGE_MASK_BITS(val, cfg->local_curve[i * 2 + 1],
				DPU_PRELTM_ARRAY_LOCAL_CURVE_ODD_SHIFT,
				DPU_PRELTM_ARRAY_LOCAL_CURVE_ODD_MASK);
		DPU_REG_WRITE(hw, ARRAY_LOCAL_CURVE_BASE + (i << 2), val, CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_PRELTM_CURVE_WRITE_DONE, 0x01, CMDLIST_WRITE);
}

void dpu_hw_pre_ltm_get_hist(struct dpu_hw_blk *hw, void *data)
{
	DPU_COLOR_DEBUG("PRELTM OPS GET HIST");
	int i;
	uint32_t val;
	struct ltm_hist_data *hist_data;
	if (!hw || !data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	hist_data = (struct ltm_hist_data*)data;
	for (i = 0; i < PRE_LTM_LOCAL_HIST_ARRAY_SIZE / 2; ++i) {
		val = DPU_REG_READ(hw, ARRAY_LOCAL_HIST_BASE + (i << 2));
		DPU_COLOR_DEBUG("READ: %u", val);
		hist_data->local_hist[2 * i] = val & DPU_PRELTM_ARRAY_LOCAL_HIST_EVEN_MASK;
		hist_data->local_hist[2 * i + 1] = val >> DPU_PRELTM_ARRAY_LOCAL_HIST_ODD_SHIFT;
		DPU_COLOR_DEBUG("PreLTM Hist: %hu , %hu",
				hist_data->local_hist[2 * i], hist_data->local_hist[2 * i + 1]);
	}
	DPU_REG_WRITE(hw, DPU_PRELTM_HIST_READ_DONE, 0x01, DIRECT_WRITE);
}

void dpu_hw_pre_ltm_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_PRELTM_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_pre_ltm_set_power_on_recovery(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	if (enable) {
		DPU_REG_WRITE(hw, DPU_PRELTM_POWER_ON_CTRL, 0x01, CMDLIST_WRITE);
		return;
	}
	DPU_REG_WRITE(hw, DPU_PRELTM_POWER_ON_CTRL, 0x00, CMDLIST_WRITE);
}

void dpu_hw_pre_ltm_read_ping_pong(struct dpu_hw_blk *hw, uint32_t *val)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	*val = DPU_REG_READ(hw, DPU_PRELTM_SRAM_CURVE_PING_PONG);
}

void dpu_hw_pre_ltm_write_ping_pong(struct dpu_hw_blk *hw, uint32_t val)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_PRELTM_SRAM_CURVE_PING_PONG, val, CMDLIST_WRITE);
}

void dpu_hw_pre_ltm_status_dump(struct dpu_hw_blk *hw)
{
	dpu_preltm_enable_ctrl_t en_ctrl;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_PRELTM_ENABLE_CTRL);

	DPU_COLOR_INFO("pre_ltm: en=%d\n", en_ctrl.reg.enable);
}
