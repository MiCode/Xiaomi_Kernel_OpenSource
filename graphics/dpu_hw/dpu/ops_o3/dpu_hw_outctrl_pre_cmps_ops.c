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

#include "dpu_outctrl_pre_cmps.h"
#include "dpu_outctrl_pre0_cmps0.h"
#include "dpu_outctrl_pre1_cmps1.h"
#include "dpu_hw_post_pipe_top_ops.h"
#include "dpu_hw_outctrl_pre_cmps_ops.h"

#define CMDLIST_RESET_RESERVE_CFG        0x3c

static uint32_t dpu_post_pipe_pack_format_get(struct post_pipe_cfg *cfg)
{
	uint32_t pack_format;

	switch (cfg->pack_format) {
	case POSTPIPE_PACK_FMT_RGB666:
	case POSTPIPE_PACK_FMT_RGB888:
		pack_format = 3;
		break;
	case POSTPIPE_PACK_FMT_RGB101010:
		pack_format = 2;
		break;
	case POSTPIPE_PACK_FMT_DSC_BYTE:
		pack_format = 2;
		break;
	case POSTPIPE_PACK_FMT_SPR888:
		pack_format = 1;
		break;
	case POSTPIPE_PACK_FMT_SPR101010:
		pack_format = 0;
		break;
	default:
		pack_format = 2;
	}

	return pack_format;
}

static void dpu_post_pipe_crop_setup(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg, bool flag)
{
	dpu_outctrl_pre_cmps_crop_x_t crop_x = {0};
	dpu_outctrl_pre_cmps_crop_y_t crop_y = {0};
	uint16_t crop_w;

	crop_w = cfg->sbs_mode ? (cfg->crop_w >> 1) : cfg->crop_w;
	crop_x.reg.crop0_x_left = cfg->crop_x;
	crop_x.reg.crop0_x_right = cfg->crop_x + crop_w - 1;
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_CROP_X, crop_x.val, flag);

	crop_y.reg.crop0_y_top = cfg->crop_y;
	crop_y.reg.crop0_y_bot = cfg->crop_y + cfg->crop_h - 1;
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_CROP_Y, crop_y.val, flag);
}

void dpu_hw_outctrl_pre_cmps_port_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre_cmps_pack_data_format_t pack_format = {0};
	dpu_outctrl_pre_cmps_outctrl_size_t outctrl_size = {0};
	dpu_outctrl_pre_cmps_crop_en_t crop = {0};

	bool flag;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	flag = cfg->debug_ctrl.crossbar_en ? CMDLIST_WRITE : DIRECT_WRITE;

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_REG_DEFAULT_NS, 0x1, flag);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, 0, flag);

	crop.reg.crop_en = cfg->crop_en;
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_CROP_EN, crop.val, flag);
	if (cfg->crop_en)
		dpu_post_pipe_crop_setup(hw, cfg, flag);

	outctrl_size.reg.outctrl_hsize = cfg->debug_ctrl.outctrl_hsize;
	outctrl_size.reg.outctrl_vsize = cfg->debug_ctrl.outctrl_vsize;
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_OUTCTRL_SIZE, outctrl_size.val, flag);

	pack_format.reg.pack_data_formt = dpu_post_pipe_pack_format_get(cfg);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_PACK_DATA_FORMAT, pack_format.val, flag);
}

void dpu_hw_outctrl_inspect_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	DPU_COLOR_DEBUG("write enable %d register address 0x%x\n", enable, DPU_OUTCTRL_PRE_CMPS_INSPECT_EN);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_outctrl_inspect_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct post_pipe_inspect_cfg *cfg;
	if (!hw || !hw_cfg) {
		DPU_ERROR("invaild hw %pK, hw_cfg %pK\n", hw, hw_cfg);
		return;
	}
	if (!hw_cfg->data)
		return;
	if (hw_cfg->len != sizeof(*cfg)) {
		DPU_ERROR("invalid data size %d, expectd size %lu\n",
				hw_cfg->len, sizeof(*cfg));
	}
	cfg = hw_cfg->data;
	uint32_t val = 0;
	val = MERGE_MASK_BITS(val, cfg->roi_x_left,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_X_LEFT_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_X_LEFT_MASK);
	val = MERGE_MASK_BITS(val, cfg->roi_y_top,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_Y_TOP_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY_INSPECT0_Y_TOP_MASK);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->roi_width,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_HSIZE_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_HSIZE_MASK);
	val = MERGE_MASK_BITS(val, cfg->roi_height,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_VSIZE_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE_INSPECT0_WIN_VSIZE_MASK);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->sub_roi_x_left,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_X_LEFT_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_X_LEFT_MASK);
	val = MERGE_MASK_BITS(val, cfg->sub_roi_y_top,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_Y_TOP_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY_INSPECT0_SUB_RETC_Y_TOP_MASK);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_XY, val, CMDLIST_WRITE);
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->sub_roi_width,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_HSIZE_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_HSIZE_MASK);
	val = MERGE_MASK_BITS(val, cfg->sub_roi_height,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_VSIZE_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE_INSPECT0_SUB_WIN_VSIZE_MASK);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_SUB_ROI_SIZE, val, CMDLIST_WRITE);
	val = 0;
	if (cfg->win_size_g > 65535) {
		DPU_ERROR("invalid roi size\n");
		return;
	}
	val = MERGE_MASK_BITS(val, cfg->win_size_rb,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_RB_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_RB_MASK);
	val = MERGE_MASK_BITS(val, cfg->win_size_g,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_G_SHIFT,
			DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE_INSPECT0_WIN_SIZE_G_MASK);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_WIN_SIZE, val, CMDLIST_WRITE);
}

void dpu_hw_outctrl_inspect_get(struct dpu_hw_blk *hw, void *data)
{
	struct dpu_inspect_data *inspect;

	if (!hw || !data) {
		DPU_ERROR("invaild parameter\n");
		return;
	}

	inspect = (struct dpu_inspect_data *)data;
	inspect->data[0] = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_AVG_DATA(INSPECT_AVG_DATA_BASE_0));
	inspect->data[1] = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_AVG_DATA(INSPECT_AVG_DATA_BASE_1));
	inspect->data[2] = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_AVG_DATA(INSPECT_AVG_DATA_BASE_2));
	DPU_COLOR_DEBUG("current R/G/B value: %d %d %d\n", inspect->data[0], inspect->data[1], inspect->data[2]);
}

void dpu_hw_outctrl_inspect_status_dump(struct dpu_hw_blk *hw)
{
	dpu_outctrl_pre_cmps_inspect_en_t enable;
	dpu_outctrl_pre_cmps_inspect_roi_xy_t roi_xy;
	dpu_outctrl_pre_cmps_inspect_roi_size_t roi_size;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	enable.val   = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_EN);
	roi_xy.val   = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_XY);
	roi_size.val  = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_INSPECT_ROI_SIZE);

	DPU_COLOR_INFO("inspect: en=%d, roi=(%d, %d, %d, %d)\n",
		enable.reg.inspect_en,
		roi_xy.reg.inspect0_x_left,
		roi_xy.reg.inspect0_y_top,
		roi_size.reg.inspect0_win_hsize,
		roi_size.reg.inspect0_win_vsize);
}

static void dpu_post_crop_status_dump(struct dpu_hw_blk *hw)
{
	dpu_outctrl_pre_cmps_crop_x_t crop_x;
	dpu_outctrl_pre_cmps_crop_y_t crop_y;

	crop_x.val = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_CROP_X);
	crop_y.val = DPU_REG_READ(hw, DPU_OUTCTRL_PRE_CMPS_CROP_Y);

	DPU_COLOR_INFO("post_pipe_crop: x_left=%d, x_right=%d, y_bot=%d, y_top=%d\n",
		crop_x.reg.crop0_x_left, crop_x.reg.crop0_x_right,
		crop_y.reg.crop0_y_bot, crop_y.reg.crop0_y_top);
}

void dpu_hw_outctrl_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_post_crop_status_dump(hw);
}
