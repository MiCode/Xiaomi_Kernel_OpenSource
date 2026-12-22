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
#include "dpu_hw_post_lpus_ops.h"
#include "dpu_lpus.h"

void dpu_hw_post_lpus_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invlaid parameter\n");
		return;
	}

	DPU_DEBUG("hw post lpus enable:%d\n", enable);
	DPU_REG_WRITE(hw, DPU_LPUS_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_post_lpus_set(struct dpu_hw_blk *hw, struct postpq_hw_cfg  *hw_cfg)
{
	struct dpu_lpus_cfg *cfg;
	int i;
	uint32_t val;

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

	DPU_DEBUG("hw post lpus start setting!\n");
	cfg = hw_cfg->data;

	/* CENTER_COOR */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->x_center,
		DPU_LPUS_CENTER_COOR_X_CENTER_SHIFT, DPU_LPUS_CENTER_COOR_X_CENTER_MASK);
	val =  MERGE_MASK_BITS(val, cfg->y_center,
		DPU_LPUS_CENTER_COOR_Y_CENTER_SHIFT, DPU_LPUS_CENTER_COOR_Y_CENTER_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_CENTER_COOR, val, CMDLIST_WRITE);

	/* MAX_LEN */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->max_len,
		DPU_LPUS_MAX_LEN_MAX_LEN_SHIFT, DPU_LPUS_MAX_LEN_MAX_LEN_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_MAX_LEN, val, CMDLIST_WRITE);

	/* LFT_RADIUS */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->max_left_radius,
		DPU_LPUS_LFT_RADIUS_MAX_LFT_RADIUS_SHIFT, DPU_LPUS_LFT_RADIUS_MAX_LFT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_left_radius,
		DPU_LPUS_LFT_RADIUS_MID_LFT_RADIUS_SHIFT, DPU_LPUS_LFT_RADIUS_MID_LFT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->min_left_radius,
		DPU_LPUS_LFT_RADIUS_MIN_LFT_RADIUS_SHIFT, DPU_LPUS_LFT_RADIUS_MIN_LFT_RADIUS_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_LFT_RADIUS, val, CMDLIST_WRITE);

	/* RGT_RADIUS */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->max_right_radius,
		DPU_LPUS_RGT_RADIUS_MAX_RGT_RADIUS_SHIFT, DPU_LPUS_RGT_RADIUS_MAX_RGT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_right_radius,
		DPU_LPUS_RGT_RADIUS_MID_RGT_RADIUS_SHIFT, DPU_LPUS_RGT_RADIUS_MID_RGT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->min_right_radius,
		DPU_LPUS_RGT_RADIUS_MIN_RGT_RADIUS_SHIFT, DPU_LPUS_RGT_RADIUS_MIN_RGT_RADIUS_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_RGT_RADIUS, val, CMDLIST_WRITE);

	/* TOP_RADIUS */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->max_top_radius,
		DPU_LPUS_TOP_RADIUS_MAX_TOP_RADIUS_SHIFT, DPU_LPUS_TOP_RADIUS_MAX_TOP_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_top_radius,
		DPU_LPUS_TOP_RADIUS_MID_TOP_RADIUS_SHIFT, DPU_LPUS_TOP_RADIUS_MID_TOP_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->min_top_radius,
		DPU_LPUS_TOP_RADIUS_MIN_TOP_RADIUS_SHIFT, DPU_LPUS_TOP_RADIUS_MIN_TOP_RADIUS_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_TOP_RADIUS, val, CMDLIST_WRITE);

	/* BOT_RADIUS */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->max_bot_radius,
		DPU_LPUS_BOT_RADIUS_MAX_BOT_RADIUS_SHIFT, DPU_LPUS_BOT_RADIUS_MAX_BOT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_bot_radius,
		DPU_LPUS_BOT_RADIUS_MID_BOT_RADIUS_SHIFT, DPU_LPUS_BOT_RADIUS_MID_BOT_RADIUS_MASK);
	val =  MERGE_MASK_BITS(val, cfg->min_bot_radius,
		DPU_LPUS_BOT_RADIUS_MIN_BOT_RADIUS_SHIFT, DPU_LPUS_BOT_RADIUS_MIN_BOT_RADIUS_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_BOT_RADIUS, val, CMDLIST_WRITE);

	/* CNT_PARA */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->outer_top_cnt,
		DPU_LPUS_CNT_PARA_OUTER_TOP_CNT_SHIFT, DPU_LPUS_CNT_PARA_OUTER_TOP_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_top_cnt,
		DPU_LPUS_CNT_PARA_MID_TOP_CNT_SHIFT, DPU_LPUS_CNT_PARA_MID_TOP_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_cnt,
		DPU_LPUS_CNT_PARA_MID_CNT_SHIFT, DPU_LPUS_CNT_PARA_MID_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->inner_cnt,
		DPU_LPUS_CNT_PARA_INNER_CNT_SHIFT, DPU_LPUS_CNT_PARA_INNER_CNT_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_CNT_PARA, val, CMDLIST_WRITE);

	/* LINE_CNT_PARA */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->outer_top_line_cnt,
		DPU_LPUS_LINE_CNT_PARA_OUTER_TOP_LINE_CNT_SHIFT, DPU_LPUS_LINE_CNT_PARA_OUTER_TOP_LINE_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->outer_mid_line_cnt,
		DPU_LPUS_LINE_CNT_PARA_OUTER_MID_LINE_CNT_SHIFT, DPU_LPUS_LINE_CNT_PARA_OUTER_MID_LINE_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_top_line_cnt,
		DPU_LPUS_LINE_CNT_PARA_MID_TOP_LINE_CNT_SHIFT, DPU_LPUS_LINE_CNT_PARA_MID_TOP_LINE_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_mid_line_cnt,
		DPU_LPUS_LINE_CNT_PARA_MID_MID_LINE_CNT_SHIFT, DPU_LPUS_LINE_CNT_PARA_MID_MID_LINE_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->inner_line_cnt,
		DPU_LPUS_LINE_CNT_PARA_INNER_LINE_CNT_SHIFT, DPU_LPUS_LINE_CNT_PARA_INNER_LINE_CNT_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_LINE_CNT_PARA, val, CMDLIST_WRITE);

	/* POW_LUT */
	for (i = 0; i < LPUS_POW_LUT_SIZE; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->pow_lut[i], 0, 20);
		DPU_REG_WRITE(hw, POW_LUT_BASE_0 + (i << 2), val, CMDLIST_WRITE);
	}

	/* PARA_CNT */
	val = 0;
	val =  MERGE_MASK_BITS(val, cfg->outer_para_cnt,
		DPU_LPUS_PARA_CNT_OUTER_PARA_CNT_SHIFT, DPU_LPUS_PARA_CNT_OUTER_PARA_CNT_MASK);
	val =  MERGE_MASK_BITS(val, cfg->mid_para_cnt,
		DPU_LPUS_PARA_CNT_MID_PARA_CNT_SHIFT, DPU_LPUS_PARA_CNT_MID_PARA_CNT_MASK);
	DPU_REG_WRITE(hw, DPU_LPUS_PARA_CNT, val, CMDLIST_WRITE);

	/* DPU_LPUS_LUT */
	for (i = 0; i < LPUS_LUT_SIZE; i++) {
		val = 0;
		val = MERGE_BITS(val, cfg->parse_lut[i], 0, 16);
		DPU_REG_WRITE(hw, 0x0800 + (i << 2), val, CMDLIST_WRITE);
	}
	DPU_REG_WRITE(hw, DPU_LPUS_CFG_DONE_SRAM, 1, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("lpus Set done!\n");
}

void dpu_hw_post_lpus_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_LPUS_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);

	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_post_lpus_get(struct dpu_hw_blk *hw, void *data)
{
	uint64_t high_addr_val;
	uint64_t low_add_val;
	uint64_t final_val;
	struct dpu_lpus_data *tbl_data;
	if (!hw || !data) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	tbl_data = (struct dpu_lpus_data *)data;
	/* RED_CNT */
	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_1_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_1_H) & DPU_LPUS_RED_CNT_1_H_RED_CNT_1_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->red_cnt[0] = final_val;
	DPU_DEBUG("red_cnt[0] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_2_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_2_H) & DPU_LPUS_RED_CNT_2_H_RED_CNT_2_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->red_cnt[1] = final_val;
	DPU_DEBUG("red_cnt[1] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_3_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_3_H) & DPU_LPUS_RED_CNT_3_H_RED_CNT_3_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->red_cnt[2] = final_val;
	DPU_DEBUG("red_cnt[2] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_4_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_RED_CNT_4_H) & DPU_LPUS_RED_CNT_4_H_RED_CNT_4_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->red_cnt[3] = final_val;
	DPU_DEBUG("red_cnt[3] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	/* GREEN_CNT */
	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_1_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_1_H) & DPU_LPUS_GREEN_CNT_1_H_GREEN_CNT_1_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->green_cnt[0] = final_val;
	DPU_DEBUG("green_cnt[0] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_2_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_2_H) & DPU_LPUS_GREEN_CNT_2_H_GREEN_CNT_2_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->green_cnt[1] = final_val;
	DPU_DEBUG("green_cnt[1] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_3_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_3_H) & DPU_LPUS_GREEN_CNT_3_H_GREEN_CNT_3_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->green_cnt[2] = final_val;
	DPU_DEBUG("green_cnt[2] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_4_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_GREEN_CNT_4_H) & DPU_LPUS_GREEN_CNT_4_H_GREEN_CNT_4_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->green_cnt[3] = final_val;
	DPU_DEBUG("green_cnt[3] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	/* BLUE_CNT */
	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_1_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_1_H) & DPU_LPUS_BLUE_CNT_1_H_BLUE_CNT_1_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->blue_cnt[0] = final_val;
	DPU_DEBUG("blue_cnt[0] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_2_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_2_H) & DPU_LPUS_BLUE_CNT_2_H_BLUE_CNT_2_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->blue_cnt[1] = final_val;
	DPU_DEBUG("blue_cnt[1] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_3_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_3_H) & DPU_LPUS_BLUE_CNT_3_H_BLUE_CNT_3_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->blue_cnt[2] = final_val;
	DPU_DEBUG("blue_cnt[2] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);

	final_val = 0;
	low_add_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_4_L);
	high_addr_val = DPU_REG_READ(hw, DPU_LPUS_BLUE_CNT_4_H) & DPU_LPUS_BLUE_CNT_4_H_BLUE_CNT_4_H_MASK;
	final_val = (high_addr_val << 32 | low_add_val);
	tbl_data->blue_cnt[3] = final_val;
	DPU_DEBUG("blue_cnt[3] low_add_val:0x%llx, high_addr_val:0x%llx, final_val:0x%llx\n", low_add_val, high_addr_val, final_val);
}

void dpu_hw_post_lpus_status_dump(struct dpu_hw_blk *hw)
{
	dpu_lpus_en_t en_ctrl;
	dpu_lpus_center_coor_t center_coor;
	dpu_lpus_lft_radius_t lft_radius;
	dpu_lpus_rgt_radius_t rgt_radius;
	dpu_lpus_top_radius_t top_radius;
	dpu_lpus_bot_radius_t bot_radius;


	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_LPUS_EN);
	center_coor.val = DPU_REG_READ(hw, DPU_LPUS_CENTER_COOR);
	lft_radius.val = DPU_REG_READ(hw, DPU_LPUS_LFT_RADIUS);
	rgt_radius.val = DPU_REG_READ(hw, DPU_LPUS_RGT_RADIUS);
	top_radius.val = DPU_REG_READ(hw, DPU_LPUS_TOP_RADIUS);
	bot_radius.val = DPU_REG_READ(hw, DPU_LPUS_BOT_RADIUS);


	DPU_COLOR_INFO("post_lpus: en=%d, x_center=%d, y_center=%d, left_max_radius=%d, right_max_radius=%d, top_max_radius=%d, bottom_max_radius=%d\n",
		en_ctrl.reg.enable,
		center_coor.reg.x_center, center_coor.reg.y_center,
		lft_radius.reg.max_lft_radius, rgt_radius.reg.max_rgt_radius,
		top_radius.reg.max_top_radius, bot_radius.reg.max_bot_radius);
}
