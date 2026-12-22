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
#include "dpu_hw_prepipe_top_ops.h"
#include "dpu_v_pre_pipe_top.h"
#include "dpu_g_pre_pipe_top.h"

void dpu_hw_vprepipe_top_feature_enable(struct dpu_hw_blk *hw,
		struct prepq_feature_ctrl *ctrl)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_COLOR_DEBUG("vprepipe feature enable\n");

	if (ctrl->enabled_features & BIT(PLANE_COLOR_ALPHA_EN))
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE, 0, CMDLIST_WRITE);

	if (ctrl->left_right_reuse)
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_SBS_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_SBS_EN, 0, CMDLIST_WRITE);

	if (ctrl->enabled_features & BIT(PLANE_COLOR_R2Y_EN))
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_R2Y_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_R2Y_EN, 0, CMDLIST_WRITE);

	if (ctrl->enabled_features & BIT(PLANE_COLOR_Y2R_EN))
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_Y2R_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_Y2R_EN, 0, CMDLIST_WRITE);

	if (ctrl->enabled_features & BIT(PLANE_COLOR_PREALPHA_EN))
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_PREALPHA_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_PREALPHA_EN, 0, CMDLIST_WRITE);

	if (ctrl->enabled_features & BIT(PLANE_COLOR_NON_PREALPHA_EN))
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN, 0, CMDLIST_WRITE);
}

void dpu_hw_vprepipe_top_dither_lite_enable(struct dpu_hw_blk *hw,
		bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_DITHER_LITE_EN,
			enable, CMDLIST_WRITE);
}

void dpu_hw_vprepipe_rgb2yuv_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
	struct dpu_csc_matrix_cfg *matrix_cfg;
	uint32_t val;
	int i;

	if (!hw_cfg) {
		DPU_ERROR("invalid hw_cfg %pK\n", hw_cfg);
		return;
	}

	if (!hw_cfg->data || hw_cfg->len != sizeof(*matrix_cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*matrix_cfg));
		return;
	}

	matrix_cfg = hw_cfg->data;

	for (i = 0; i < (CSC_MATRIX_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_BITS(val, matrix_cfg->matrix[i << 1],
				DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX00_SHIFT,
				16);
		val = MERGE_BITS(val, matrix_cfg->matrix[(i << 1) + 1],
				DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01_RGB2YUV_MATRIX01_SHIFT,
				16);
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_R2Y_MATRIX_00_01 + (i << 2),
				val, CMDLIST_WRITE);
	}
}

void dpu_hw_vprepipe_yuv2rgb_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
	struct dpu_csc_matrix_cfg *matrix_cfg;
	uint32_t val;
	int i;

	if (!hw_cfg) {
		DPU_ERROR("invalid hw_cfg %pK\n", hw_cfg);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*matrix_cfg)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*matrix_cfg));
		return;
	}

	matrix_cfg = hw_cfg->data;

	for (i = 0; i < (CSC_MATRIX_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_BITS(val, matrix_cfg->matrix[i << 1],
				DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX00_SHIFT,
				16);
		val = MERGE_BITS(val, matrix_cfg->matrix[(i << 1) + 1],
				DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01_YUV2RGB_MATRIX01_SHIFT,
				16);
		DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_Y2R_MATRIX_00_01 + (i << 2),
				val, CMDLIST_WRITE);
	}
}

void dpu_hw_vprepipe_non_prealpha_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
	struct dpu_none_prealpha_offset *offsets;
	uint32_t val = 0;

	if (!hw) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(struct dpu_none_prealpha_offset)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_none_prealpha_offset));
		return;
	}

	offsets = hw_cfg->data;
	val = MERGE_BITS(val, offsets->offset0, DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET0_SHIFT, 10);
	val = MERGE_BITS(val, offsets->offset1, DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET1_SHIFT, 10);
	val = MERGE_BITS(val, offsets->offset1, DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET2_SHIFT, 10);
	DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_NONPREALPHA_OFFSET, val, CMDLIST_WRITE);
}

void dpu_hw_vprepipe_top_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_V_PRE_PIPE_TOP_FORCE_PULSE, 1, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

static void dpu_hw_pre_crc_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
			DPU_ERROR("invalid parameter\n");
			return;
	}
	DPU_DEBUG("dpu_hw_pre_crc_enable:%d", enable);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_MANAGER_EN, enable, CMDLIST_WRITE);
}

static void dpu_hw_pre_crc_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_pre_crc_cfg *cfg;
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

	DPU_DEBUG("hw pre crc start setting!\n");
	cfg = hw_cfg->data;

	/* CRC_MUX_SEL */
	val = 0;
	val = MERGE_MASK_BITS(val, cfg->crc_mux_sel.w38_4p_mux_sel,
		DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_4P_MUX_SEL_SHIFT, DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_4P_MUX_SEL_MASK);
	val = MERGE_MASK_BITS(val, cfg->crc_mux_sel.w38_2p_mux_sel,
		DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_2P_MUX_SEL_SHIFT, DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W38_2P_MUX_SEL_MASK);
	val = MERGE_MASK_BITS(val, cfg->crc_mux_sel.w44_2p_mux_sel,
		DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W44_2P_MUX_SEL_SHIFT, DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL_DATA_W44_2P_MUX_SEL_MASK);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_MUX_SEL, val, CMDLIST_WRITE);

	/* CRC_INIT_4PW38_LOW_32 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_4p.p0_init, 0, 16);
	val = MERGE_BITS(val, cfg->w38_4p.p1_init, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_INIT_4PW38_LOW_32, val, CMDLIST_WRITE);

	/* CRC_INIT_4PW38_HIGH_32 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_4p.p2_init, 0, 16);
	val = MERGE_BITS(val, cfg->w38_4p.p3_init, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_INIT_4PW38_HIGH_32, val, CMDLIST_WRITE);
	/* CRC_XOR_4PW38_LOW_32 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_4p.p0_xor, 0, 16);
	val = MERGE_BITS(val, cfg->w38_4p.p1_xor, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_XOR_4PW38_LOW_32, val, CMDLIST_WRITE);


	/* CRC_XOR_4PW38_HIGH_32 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_4p.p2_xor, 0, 16);
	val = MERGE_BITS(val, cfg->w38_4p.p3_xor, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_XOR_4PW38_HIGH_32, val, CMDLIST_WRITE);

	/* CRC_INIT_2PW44 */
	val = 0;
	val = MERGE_BITS(val, cfg->w44_2p.p0_init, 0, 16);
	val = MERGE_BITS(val, cfg->w44_2p.p1_init, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_INIT_2PW44, val, CMDLIST_WRITE);
	/* CRC_XOR_2PW44 */
	val = 0;
	val = MERGE_BITS(val, cfg->w44_2p.p0_xor, 0, 16);
	val = MERGE_BITS(val, cfg->w44_2p.p1_xor, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_XOR_2PW44, val, CMDLIST_WRITE);

	/* CRC_INIT_2PW38 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_2p.p0_init, 0, 16);
	val = MERGE_BITS(val, cfg->w38_2p.p1_init, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_INIT_2PW38, val, CMDLIST_WRITE);

	/* CRC_XOR_2PW38 */
	val = 0;
	val = MERGE_BITS(val, cfg->w38_2p.p0_xor, 0, 16);
	val = MERGE_BITS(val, cfg->w38_2p.p1_xor, 16, 16);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_CRC_XOR_2PW38, val, CMDLIST_WRITE);
	DPU_DEBUG("hw pre crc setting end!\n");
}

static void dpu_hw_pre_crc_get(struct dpu_hw_blk *hw, void *data)
{
	uint32_t val;
	struct dpu_pre_crc_data *tbl_data;

	if (!hw || !data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	tbl_data = (struct dpu_pre_crc_data *)data;

	/* CRC_RES_4PW38_LOW_32 */
	val = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_CRC_RES_4PW38_LOW_32);
	tbl_data->w38_4p_res.p0_out = val & 0xFFFF;
	tbl_data->w38_4p_res.p1_out = (val >> 16) & 0xFFFF;
	DPU_DEBUG("w38_4p_res.p0_out:0x%x, w38_4p_res.p1_out:0x%x\n",
		tbl_data->w38_4p_res.p0_out, tbl_data->w38_4p_res.p1_out);

	/* CRC_RES_4PW38_HIGH_32 */
	val = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_CRC_RES_4PW38_HIGH_32);
	tbl_data->w38_4p_res.p2_out = val & 0xFFFF;
	tbl_data->w38_4p_res.p3_out = (val >> 16) & 0xFFFF;
	DPU_DEBUG("w38_4p_res.p2_out:0x%x, w38_4p_res.p3_out:0x%x\n",
		tbl_data->w38_4p_res.p2_out, tbl_data->w38_4p_res.p3_out);

	/* CRC_RES_2PW44 */
	val = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_CRC_RES_2PW44);
	tbl_data->w44_2p_res.p0_out = val & 0xFFFF;
	tbl_data->w44_2p_res.p1_out = (val >> 16) & 0xFFFF;
	DPU_DEBUG("w44_2p_res.p0_out:0x%x, w44_2p_res.p1_out:0x%x\n",
		tbl_data->w44_2p_res.p0_out, tbl_data->w44_2p_res.p1_out);

	/* CRC_RES_2PW38 */
	val = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_CRC_RES_2PW38);
	tbl_data->w38_2p_res.p0_out = val & 0xFFFF;
	tbl_data->w38_2p_res.p1_out = (val >> 16) & 0xFFFF;
	DPU_DEBUG("w38_2p_res.p0_out:0x%x, w38_2p_res.p1_out:0x%x\n",
		tbl_data->w38_2p_res.p0_out, tbl_data->w38_2p_res.p1_out);
}

void dpu_hw_vprepipe_crc_enable(struct dpu_hw_blk *hw, bool enable) {
	dpu_hw_pre_crc_enable(hw, enable);
}

void dpu_hw_vprepipe_crc_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg) {
	dpu_hw_pre_crc_set(hw, hw_cfg);
}

void dpu_hw_vprepipe_crc_get(struct dpu_hw_blk *hw, void *data) {
	dpu_hw_pre_crc_get(hw, data);
}

void dpu_hw_vprepipe_status_dump(struct dpu_hw_blk *hw)
{
	dpu_v_pre_pipe_top_alpha_disable_t alpha_disable;
	dpu_v_pre_pipe_top_sbs_en_t sbs_enable;
	dpu_v_pre_pipe_top_r2y_en_t r2y_enable;
	dpu_v_pre_pipe_top_y2r_en_t y2r_enable;
	dpu_v_pre_pipe_top_prealpha_en_t prealpha_enable;
	dpu_v_pre_pipe_top_nonprealpha_en_t nonprealpha_enable;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	alpha_disable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_ALPHA_DISABLE);
	sbs_enable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_SBS_EN);
	r2y_enable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_R2Y_EN);
	y2r_enable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_Y2R_EN);
	prealpha_enable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_PREALPHA_EN);
	nonprealpha_enable.val = DPU_REG_READ(hw, DPU_V_PRE_PIPE_TOP_NONPREALPHA_EN);

	DPU_COLOR_INFO("vprepipe top: alpha_disable=%d, sbs_enable=%d, r2y_enable=%d, y2r_enable=%d, prealpha_enable=%d, nonprealpha_enable=%d\n",
		alpha_disable.reg.alpha_disable,
		sbs_enable.reg.sbs_en,
		r2y_enable.reg.r2y_en,
		y2r_enable.reg.y2r_en,
		prealpha_enable.reg.prealpha_en,
		nonprealpha_enable.reg.non_prealpha_en);

}

// g prepipe top
void dpu_hw_gprepipe_top_feature_enable(struct dpu_hw_blk *hw,
		struct prepq_feature_ctrl *ctrl)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_COLOR_DEBUG("gprepipe feature enable\n");

	if (ctrl->enabled_features & BIT(PLANE_COLOR_ALPHA_EN))
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_ALPHA_DISABLE, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_ALPHA_DISABLE, 0, CMDLIST_WRITE);

	if (ctrl->left_right_reuse)
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_SBS_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_SBS_EN, 0, CMDLIST_WRITE);

	if (ctrl->enabled_features & BIT(PLANE_COLOR_NON_PREALPHA_EN))
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_NONPREALPHA_EN, 1, CMDLIST_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_NONPREALPHA_EN, 0, CMDLIST_WRITE);
}

void dpu_hw_gprepipe_top_dither_lite_enable(struct dpu_hw_blk *hw,
		bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_DITHER_LITE_EN,
		enable, CMDLIST_WRITE);
}

void dpu_hw_gprepipe_rgb2yuv_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
}

void dpu_hw_gprepipe_yuv2rgb_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
}

void dpu_hw_gprepipe_non_prealpha_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
	struct dpu_none_prealpha_offset *offsets;
	uint32_t val = 0;

	if (!hw) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(struct dpu_none_prealpha_offset)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_none_prealpha_offset));
		return;
	}

	offsets = hw_cfg->data;

	val = MERGE_BITS(val, offsets->offset0, DPU_G_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET0_SHIFT, 10);
	val = MERGE_BITS(val, offsets->offset1, DPU_G_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET1_SHIFT, 10);
	val = MERGE_BITS(val, offsets->offset1, DPU_G_PRE_PIPE_TOP_NONPREALPHA_OFFSET_OFFSET2_SHIFT, 10);
	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_NONPREALPHA_OFFSET, val, CMDLIST_WRITE);
}

void dpu_hw_gprepipe_top_flush(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter!\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_G_PRE_PIPE_TOP_FORCE_PULSE, 1, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_gprepipe_crc_enable(struct dpu_hw_blk *hw, bool enable) {
	dpu_hw_pre_crc_enable(hw, enable);
}

void dpu_hw_gprepipe_crc_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg) {
	dpu_hw_pre_crc_set(hw, hw_cfg);
}

void dpu_hw_gprepipe_crc_get(struct dpu_hw_blk *hw, void *data) {
	dpu_hw_pre_crc_get(hw, data);
}

void dpu_hw_gprepipe_status_dump(struct dpu_hw_blk *hw)
{
	dpu_g_pre_pipe_top_alpha_disable_t alpha_disable;
	dpu_g_pre_pipe_top_sbs_en_t sbs_enable;
	dpu_g_pre_pipe_top_dither_lite_en_t dither_lite_enable;
	dpu_g_pre_pipe_top_nonprealpha_en_t nonprealpha_enable;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	alpha_disable.val   = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_ALPHA_DISABLE);
	sbs_enable.val   = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_SBS_EN);
	dither_lite_enable.val   = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_DITHER_LITE_EN);
	nonprealpha_enable.val   = DPU_REG_READ(hw, DPU_G_PRE_PIPE_TOP_NONPREALPHA_EN);

	DPU_COLOR_INFO("gprepipe top: alpha_disable=%d, sbs_enable=%d, dither_lite_enable=%d, nonprealpha_enable=%d\n",
		alpha_disable.reg.alpha_disable,
		sbs_enable.reg.sbs_en,
		dither_lite_enable.reg.dither_en,
		nonprealpha_enable.reg.non_prealpha_en);
}
