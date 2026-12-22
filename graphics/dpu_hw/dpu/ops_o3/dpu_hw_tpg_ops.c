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
#include "dpu_hw_tpg_ops.h"
#include "dpu_hw_common.h"
#include "dpu_tpg.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

#define TPG_REG_WRITE(hw, id, reg_offset, val) \
	DPU_REG_WRITE_BARE((hw), offset_table[(id)].offset + (reg_offset), (val))

#define BIT_ENABLE 1
#define B_START 0
#define G_START 10
#define R_START 20
#define CHANNEL_WIDTH 10
#define CHESSBOARD_SIZE_DEFAULT 128

struct tpg_offset_table {
	enum tpg_position tpg_pos;
	uint32_t offset;
};

struct tpg_offset_table offset_table[TPG_POS_MAX] = {
	{TPG_POS_G0_PREPQ, 0x420400},
	{TPG_POS_V0_PREPQ, 0x460400},
	{TPG_POS_G1_PREPQ, 0x4a0400},
	{TPG_POS_V1_PREPQ, 0x4e0400},
	{TPG_POS_G2_PREPQ, 0x520400},
	{TPG_POS_G3_PREPQ, 0x560400},
	{TPG_POS_G4_PREPQ, 0x620400},
	{TPG_POS_V2_PREPQ, 0x660400},
	{TPG_POS_V3_PREPQ, 0x6a0400},
	{TPG_POS_G5_PREPQ, 0x6e0400},
	{TPG_POS_MIXER0, 0x800800},
	{TPG_POS_MIXER1, 0x840800},
	{TPG_POS_MIXER2, 0xa40800},
	{TPG_POS_MIXER3, 0xa80800},
	{TPG_POS_MIXER4, 0xac0800},
	{TPG_POS_MIXER5, 0xB00800},
	{TPG_POS_POSTPQ0, 0x83b000},
	{TPG_POS_POSTPQ1, 0xa3b000},
	{TPG_POS_POSTPQ2, 0xa7b000},
	{TPG_POS_POSTPQ3, 0xabb000},
	{TPG_POS_POSTPQ4, 0xafb000},
	{TPG_POS_POSTPQ5, 0xb3b000},
};


static void __tpg_pattern_mode_0_config(
		enum tpg_position tpg_pos,
		struct horizontal_vertical_param *param)
{
	dpu_tpg_tpg_step_size_t step_size = {0};
	dpu_tpg_tpg_repeat_num_t repeat_num = {0};

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos,
		DPU_TPG_PATTERN_MODE, TPG_MODE_0);

	step_size.reg.vert_step_size = param->v_step_size;
	step_size.reg.hori_step_size = param->h_step_size;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_STEP_SIZE, step_size.val);

	repeat_num.reg.hori_repeat_num = param->h_repeat_num;
	repeat_num.reg.vert_repeat_num = param->v_repeat_num;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_REPEAT_NUM, repeat_num.val);
}

static void __tpg_pattern_mode_1_config(
		enum tpg_position tpg_pos,
		 uint16_t width, struct gray_range *value,
		struct horizontal_vertical_param *param)
{
	dpu_tpg_tpg_repeat_num_t repeat_num = {0};
	dpu_tpg_tpg_step_size_t step_size = {0};
	dpu_tpg_tpg_value_t tpg_value = {0};

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos,
		DPU_TPG_PATTERN_MODE, TPG_MODE_1);

	tpg_value.reg.end_value = value->end_value;
	tpg_value.reg.start_value = value->start_value;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_VALUE, tpg_value.val);

	step_size.reg.vert_step_size = param->v_step_size;
	step_size.reg.hori_step_size = param->h_step_size;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_STEP_SIZE, step_size.val);

	repeat_num.reg.hori_repeat_num = param->h_repeat_num;
	repeat_num.reg.vert_repeat_num = param->v_repeat_num;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_REPEAT_NUM, repeat_num.val);
}

static void __tpg_pattern_mode_2_config(
		enum tpg_position tpg_pos,
		 struct rgba_value *rgba)
{
	dpu_tpg_tpg_alpha_t alpha = {0};
	uint32_t rgba_value = 0;

	rgba_value = MERGE_BITS(rgba_value, rgba->b_value, B_START, CHANNEL_WIDTH);
	rgba_value = MERGE_BITS(rgba_value, rgba->g_value, G_START, CHANNEL_WIDTH);
	rgba_value = MERGE_BITS(rgba_value, 0xff, R_START, CHANNEL_WIDTH);

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE, TPG_MODE_2);

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos,  DPU_TPG_TPG_COLOR, rgba_value);

	alpha.reg.alpha_value = rgba->a_value;
	alpha.reg.alpha_type = rgba->a_type;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_ALPHA, alpha.val);
}

static void __tpg_pattern_mode_3_config(
		enum tpg_position tpg_pos, struct chessboard_size *size)
{
	dpu_tpg_tpg_chessboard_size_t chessboard = {0};

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE,
		TPG_MODE_3);

	chessboard.reg.chessboard_height = size->chessboard_height ?
			size->chessboard_height : CHESSBOARD_SIZE_DEFAULT;
	chessboard.reg.chessboard_width = size->chessboard_width ?
			size->chessboard_width : CHESSBOARD_SIZE_DEFAULT;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_CHESSBOARD_SIZE, chessboard.val);
}

static void __tpg_pattern_mode_4_config(
		enum tpg_position tpg_pos,
		 uint16_t width)
{
	dpu_tpg_tpg_repeat_num_t repeat_num = {0};

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE,
		TPG_MODE_4);

	repeat_num.reg.hori_repeat_num = width >> 3;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_REPEAT_NUM, repeat_num.val);
}

static void __tpg_pattern_mode_5_config(
		enum tpg_position tpg_pos,
		 uint16_t width)
{
	dpu_tpg_tpg_repeat_num_t repeat_num = {0};

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE,
		TPG_MODE_5);

	repeat_num.reg.hori_repeat_num = width >> 3;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_REPEAT_NUM, repeat_num.val);
}

static void __tpg_pattern_mode_6_config(
		enum tpg_position tpg_pos,
		 struct switch_param *switch_param)
{
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE,
			TPG_MODE_6);
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_FRM_NUM,
			switch_param->frame_num);
}

static void __tpg_pattern_mode_7_config(
		enum tpg_position tpg_pos,
		struct horizontal_vertical_param *param,
		struct switch_param *switch_param,
		struct rgba_value *rgba)
{
	dpu_tpg_tpg_repeat_num_t repeat_num = {0};
	dpu_tpg_tpg_step_size_t step_size = {0};
	dpu_tpg_tpg_switch_t tpg_switch = {0};
	dpu_tpg_tpg_alpha_t alpha = {0};
	uint32_t rgba_value = 0;

	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_PATTERN_MODE,
			TPG_MODE_7);
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_FRM_NUM,
			switch_param->frame_num);

	rgba_value = MERGE_BITS(rgba_value, rgba->b_value, B_START, CHANNEL_WIDTH);
	rgba_value = MERGE_BITS(rgba_value, rgba->g_value, G_START, CHANNEL_WIDTH);
	rgba_value = MERGE_BITS(rgba_value, rgba->r_value, R_START, CHANNEL_WIDTH);
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_COLOR, rgba_value);

	alpha.reg.alpha_value = rgba->a_value;
	alpha.reg.alpha_type = rgba->a_type;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_ALPHA, alpha.val);

	tpg_switch.reg.switch_mode = switch_param->switch_mode;
	tpg_switch.reg.switch_channel = switch_param->switch_channel;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_SWITCH,
		tpg_switch.val);

	step_size.reg.vert_step_size = param->v_step_size;
	step_size.reg.hori_step_size = param->h_step_size;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_STEP_SIZE, step_size.val);

	repeat_num.reg.hori_repeat_num = param->h_repeat_num;
	repeat_num.reg.vert_repeat_num = param->v_repeat_num;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_REPEAT_NUM, repeat_num.val);
}

void dpu_hw_tpg_enable(DPU_IOMEM iomem_base,
		enum tpg_position tpg_pos, struct tpg_config *config)
{
	dpu_tpg_tpg_outsize_t outsize = {0};

	g_dpu_hw.paddr = DPU_BASE_ADDR;
	g_dpu_hw.vaddr = iomem_base;

	/* tpg enable */
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_EN, config->tpg_enable);

	if (!config->tpg_enable)
		return;

	/* tpg blank cycle */
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_BLANK_CYCLE, config->h_blank);

	/* tpg output size */
	outsize.reg.image_height = config->height;
	outsize.reg.image_width = config->width;
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_OUTSIZE, outsize.val);

	config->bpc = 2;
	/* tpg bit depth */
	TPG_REG_WRITE(&g_dpu_hw, tpg_pos, DPU_TPG_TPG_BIT_DEPTH, config->bpc);

	switch (config->mode_index) {
	case TPG_MODE_0:
		__tpg_pattern_mode_0_config(tpg_pos, &config->h_v_param);
		break;

	case TPG_MODE_1:
		__tpg_pattern_mode_1_config(tpg_pos,
			config->width, &config->range_value, &config->h_v_param);
		break;

	case TPG_MODE_2:
		__tpg_pattern_mode_2_config(tpg_pos, &config->rgba);
		break;

	case TPG_MODE_3:
		__tpg_pattern_mode_3_config(tpg_pos, &config->size);
		break;

	case TPG_MODE_4:
		__tpg_pattern_mode_4_config(tpg_pos, config->width);
		break;

	case TPG_MODE_5:
		__tpg_pattern_mode_5_config(tpg_pos, config->width);
		break;

	case TPG_MODE_6:
		__tpg_pattern_mode_6_config(tpg_pos, &config->switch_param);
		break;

	case TPG_MODE_7:
		__tpg_pattern_mode_7_config(tpg_pos,
			&config->h_v_param, &config->switch_param, &config->rgba);
		break;
	default:
		DPU_ERROR("invalid mode_index: %d\n", config->mode_index);
		break;
	}
}

void dpu_tpg_param_set(struct tpg_config *tpg_cfg,
	uint32_t param)
{
	tpg_cfg->bpc = BPC_10BIT;
	tpg_cfg->h_blank = 0;
	tpg_cfg->rgba.a_value = 255;
	tpg_cfg->rgba.a_type = 1;

	switch (tpg_cfg->mode_index) {
	case TPG_MODE_0:
		tpg_cfg->h_v_param.h_step_size = 1;
		tpg_cfg->h_v_param.v_step_size = 0;
		tpg_cfg->h_v_param.h_repeat_num = 1;
		tpg_cfg->h_v_param.v_repeat_num = 15;
		break;
	case TPG_MODE_1:
		tpg_cfg->h_v_param.h_step_size = 33;
		tpg_cfg->h_v_param.h_repeat_num = 45;
		tpg_cfg->range_value.start_value = 0;
		tpg_cfg->range_value.end_value = 1023;
		break;
	case TPG_MODE_2:
		if (param >> 30 & 0x1) {
			tpg_cfg->rgba.r_value = (param >> 20) & 0x3FF;
			tpg_cfg->rgba.g_value = (param >> 10) & 0x3FF;
			tpg_cfg->rgba.b_value = param & 0x3FF;
		}
		break;
	case TPG_MODE_3:
		if (param >> 30 & 0x2) {
			tpg_cfg->size.chessboard_height = (param >> 20) & 0x3FF;
			tpg_cfg->size.chessboard_width = (param >> 10) & 0x3FF;
		}
		break;
	case TPG_MODE_4:
		tpg_cfg->h_v_param.h_repeat_num = 90;
		break;
	case TPG_MODE_5:
		tpg_cfg->h_v_param.h_repeat_num = 90;
		break;
	case TPG_MODE_6:
		tpg_cfg->switch_param.frame_num = 1;
		break;
	case TPG_MODE_7:
		tpg_cfg->h_v_param.h_step_size = 1;
		tpg_cfg->h_v_param.v_step_size = 0;
		tpg_cfg->h_v_param.h_repeat_num = 1;
		tpg_cfg->h_v_param.v_repeat_num = 15;
		tpg_cfg->rgba.r_value = 1023;
		tpg_cfg->rgba.g_value = 0;
		tpg_cfg->rgba.b_value = 0;
		tpg_cfg->switch_param.frame_num = 1;
		tpg_cfg->switch_param.switch_mode = 0;
		tpg_cfg->switch_param.switch_channel = 0;
		break;
	}
}
