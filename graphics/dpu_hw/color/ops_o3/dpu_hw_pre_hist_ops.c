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
#include "dpu_hw_pre_hist_ops.h"
#include "dpu_histogram.h"

void dpu_hw_pre_hist_enable_update(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_READ_DONE, 1, DIRECT_WRITE);
}

void dpu_hw_pre_hist_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_DEBUG("pre hist enable : %d", enable);
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ENABLE, enable, CMDLIST_WRITE);
}

static void dpu_hw_hist_roi_set(struct dpu_hw_blk *hw,
		struct dpu_hist_region cfg)
{
	uint32_t val;

	val = 0;
	val = MERGE_MASK_BITS(val, cfg.x_begin,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.x_end,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_END_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_X_HIST_ROI_PQ_POS_X_END_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ROI_PQ_POS_X, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg.y_begin,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.y_end,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_END_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y_HIST_ROI_PQ_POS_Y_END_MASK);
 DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y, val, CMDLIST_WRITE);
}

static void dpu_hw_hist_blk_set(struct dpu_hw_blk *hw,
		struct dpu_hist_region cfg)
{
	uint32_t val;

	val = 0;
	val = MERGE_MASK_BITS(val, cfg.x_begin,
			DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.x_end,
			DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_END_SHIFT,
			DPU_HISTOGRAM_HIST_BLK_POS_X_HIST_BLK_POS_X_END_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_BLK_POS_X, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg.y_begin,
			DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.y_end,
			DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_END_SHIFT,
			DPU_HISTOGRAM_HIST_BLK_POS_Y_HIST_BLK_POS_Y_END_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_BLK_POS_Y, val, CMDLIST_WRITE);
}

static void __maybe_unused dpu_hw_hist_roi_sec_set(struct dpu_hw_blk *hw,
		struct dpu_hist_region cfg)
{
	uint32_t val;

	val = 0;
	val = MERGE_MASK_BITS(val, cfg.x_begin,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.x_end,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_END_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_X_HIST_ROI_SEC_POS_X_END_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ROI_SEC_POS_X, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg.y_begin,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_BGN_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_BGN_MASK);
	val = MERGE_MASK_BITS(val, cfg.y_end,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_END_SHIFT,
			DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y_HIST_ROI_SEC_POS_Y_END_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ROI_SEC_POS_Y, val, CMDLIST_WRITE);
}

static void dpu_hw_hist_mode_set(struct dpu_hw_blk *hw,
		struct dpu_hist_mode cfg)
{
	uint32_t val;
	val = 0;
	val = MERGE_MASK_BITS(val, cfg.hist_chnl,
			DPU_HISTOGRAM_HIST_MODE_HIST_CHNL_SHIFT,
			DPU_HISTOGRAM_HIST_MODE_HIST_CHNL_MASK);
	val = MERGE_MASK_BITS(val, cfg.hist_cal_mode,
			DPU_HISTOGRAM_HIST_MODE_HIST_MODE_SHIFT,
			DPU_HISTOGRAM_HIST_MODE_HIST_MODE_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_MODE, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg.hist_cal_weight[0],
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF0_SHIFT,
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF0_MASK);
	val = MERGE_MASK_BITS(val, cfg.hist_cal_weight[1],
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF1_SHIFT,
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF01_HIST_MODE_WGT_COEF1_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_MODE_WGT_COEF01, val, CMDLIST_WRITE);

	val = 0;
	val = MERGE_MASK_BITS(val, cfg.hist_cal_weight[2],
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF2_HIST_MODE_WGT_COEF2_SHIFT,
			DPU_HISTOGRAM_HIST_MODE_WGT_COEF2_HIST_MODE_WGT_COEF2_MASK);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_MODE_WGT_COEF2, val, CMDLIST_WRITE);
}

void dpu_hw_pre_hist_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_hist_cfg *cfg;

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

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_POS, cfg->hist_pos, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_BIT_DEPTH, cfg->hist_input_bit, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_READ_MODE, cfg->read_mode, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_PQ_ROI_EN, cfg->roi_enable, CMDLIST_WRITE);
	if (cfg->roi_enable)
		dpu_hw_hist_roi_set(hw, cfg->roi_region);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_BLK_EN, cfg->blk_enable, CMDLIST_WRITE);
	if (cfg->blk_enable)
		dpu_hw_hist_blk_set(hw, cfg->blk_region);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_SEC_EN, cfg->roi_se_enable, CMDLIST_WRITE);
	if (cfg->roi_se_enable)
		dpu_hw_hist_roi_sec_set(hw, cfg->roi_se_region);

	dpu_hw_hist_mode_set(hw, cfg->mode_cfg);

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_USE_LEFT, cfg->hist_left, CMDLIST_WRITE);
}

void dpu_hw_pre_hist_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_pre_hist_get(struct dpu_hw_blk *hw, int base_idx, int end_idx, void *data)
{
	struct dpu_hist_data *hist;
	int i;

	if (!hw || !data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	hist = (struct dpu_hist_data *)data;
	end_idx = end_idx > HIST_DATA_SIZE ? HIST_DATA_SIZE : end_idx;
	base_idx = base_idx < 0 ? 0 : base_idx;

	DPU_COLOR_DEBUG("pre hist read done = 0x%x\n",
	DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_READ_DONE));

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_ADDR, base_idx, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_RE_READ_BIN, 0, DIRECT_WRITE);

	for (i = base_idx; i < end_idx; i++) {
		hist->data[i] = DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_BINN);
		DPU_COLOR_DEBUG("hist[%d] = %d\n", i, hist->data[i]);
	}

	DPU_REG_WRITE(hw, DPU_HISTOGRAM_HIST_READ_DONE, 1, DIRECT_WRITE);
}

void dpu_hw_pre_hist_status_dump(struct dpu_hw_blk *hw)
{
	dpu_histogram_hist_enable_t en_ctrl;
	dpu_histogram_hist_pq_roi_en_t pq_roi_en;
	dpu_histogram_hist_roi_pq_pos_x_t roi_pos_x;
	dpu_histogram_hist_roi_pq_pos_y_t roi_pos_y;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_ENABLE);
	pq_roi_en.val = DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_PQ_ROI_EN);
	roi_pos_x.val = DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_ROI_PQ_POS_X);
	roi_pos_y.val = DPU_REG_READ(hw, DPU_HISTOGRAM_HIST_ROI_PQ_POS_Y);


	DPU_COLOR_INFO("pre_hist: en=%d, pq_roi_en=%d, roi_x_bgn=%d, roi_x_end=%d, roi_y_bgn=%d, roi_y_end=%d\n",
		en_ctrl.reg.hist_en, pq_roi_en.reg.hist_roi_pq_en,
		roi_pos_x.reg.hist_roi_pq_pos_x_bgn, roi_pos_x.reg.hist_roi_pq_pos_x_end,
		roi_pos_y.reg.hist_roi_pq_pos_y_bgn, roi_pos_y.reg.hist_roi_pq_pos_y_end);
}

