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
#include "dpu_hw_pre_scaler_1d_ops.h"
#include "dpu_scaler_8x8tap.h"

void dpu_hw_pre_scaler_1d_enable(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t val;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_EN, enable, CMDLIST_WRITE);

	val = MERGE_MASK_BITS(enable, enable,
			DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_VER_ENABLE_SHIFT,
			DPU_SCALER_8X8TAP_VH_ENABLE_M_NSCL_VER_ENABLE_MASK);
	/* TODO: enable ver or hor direction scaler according to the step */
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_VH_ENABLE, val, CMDLIST_WRITE);
}

static void dpu_hw_pre_1d_scaler_coef_set(struct dpu_hw_blk *hw,
	struct dpu_1d_scaler_8x8_cfg *scl_cfg)
{
	int i;
	uint32_t val;
	uint32_t reg_addr;

	for (i = 0; i < (SR_8_TAP_COEF_SIZE >> 1); ++i) {
		val = 0;
		val = MERGE_MASK_BITS(val, scl_cfg->hor_coef[i << 1],
				DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF0_SHIFT,
				DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF0_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->hor_coef[(i << 1) + 1],
				DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF1_SHIFT,
				DPU_SCALER_8X8TAP_SCL_COEF_0_M_NSCL_HOR_COEF1_MASK);
		DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_COEF_0 + (i << 2),
				val, CMDLIST_WRITE);

		val = 0;
		val = MERGE_MASK_BITS(val, scl_cfg->ver_coef[i << 1],
				DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF0_SHIFT,
				DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF0_MASK);
		val = MERGE_MASK_BITS(val, scl_cfg->ver_coef[(i << 1) + 1],
				DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF1_SHIFT,
				DPU_SCALER_8X8TAP_SCL_COEF_56_M_NSCL_VER_COEF1_MASK);
		if (i > 40) {
			reg_addr = DPU_SCALER_8X8TAP_SCL_COEF_97 + (i - 41) / 2 * 0x100;
			reg_addr += ((i & 0x1) ? 0x0 : 0x4);
		} else {
			reg_addr = DPU_SCALER_8X8TAP_SCL_COEF_56 + (i << 2);
		}
		DPU_REG_WRITE(hw, reg_addr, val, CMDLIST_WRITE);
	}
}

static void __maybe_unused dpu_hw_pre_scaler_1d_dump(struct dpu_1d_scaler_8x8_cfg *scl_cfg)
{
	int i;

	DPU_INFO("input(WxH): %dx%d\n", scl_cfg->input_width, scl_cfg->input_height);
	DPU_INFO("output(WxH): %dx%d\n", scl_cfg->output_width, scl_cfg->output_height);
	DPU_INFO("init phase hor: 0x%x%x,ver: 0x%x%x\n",
			scl_cfg->hor_init_phase_h1b, scl_cfg->hor_init_phase_l32b,
			scl_cfg->ver_init_phase_h1b, scl_cfg->ver_init_phase_l32b);
	DPU_INFO("delta phase hor: %d, ver:%d\n", scl_cfg->hor_delta_phase, scl_cfg->ver_delta_phase);

	DPU_INFO("hor_coef:\n");
	for (i = 0; i < SR_8_TAP_COEF_SIZE; ++i) {
		DPU_INFO("%d,\n", scl_cfg->hor_coef[i]);
	}

	DPU_INFO("ver_coef:\n");
	for (i = 0; i < SR_8_TAP_COEF_SIZE; ++i) {
		DPU_INFO("%d,\n", scl_cfg->ver_coef[i]);
	}
}

void dpu_hw_pre_scaler_1d_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg)
{
	struct dpu_1d_scaler_8x8_cfg *scl_cfg;
	uint32_t val = 0;

	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (unlikely(!hw_cfg->data || hw_cfg->len != sizeof(struct dpu_1d_scaler_8x8_cfg))) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(struct dpu_1d_scaler_8x8_cfg));
		return;
	}

	scl_cfg = hw_cfg->data;
	// dpu_hw_pre_scaler_1d_dump(scl_cfg);

	/* Input size */
	val = 0;
	val = MERGE_MASK_BITS(val, scl_cfg->input_width,
			DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_WIDTH_SHIFT,
			DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->input_height,
			DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_HEIGHT_SHIFT,
			DPU_SCALER_8X8TAP_SCL_INPUTSIZE_M_NSCL_INPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_INPUTSIZE, val, CMDLIST_WRITE);
	/* Output size */
	val = 0;
	val = MERGE_MASK_BITS(val, scl_cfg->output_width,
			DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_WIDTH_SHIFT,
			DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_WIDTH_MASK);
	val = MERGE_MASK_BITS(val, scl_cfg->output_height,
			DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_HEIGHT_SHIFT,
			DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE_M_NSCL_OUTPUT_HEIGHT_MASK);
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE, val, CMDLIST_WRITE);

	/* Init phase */
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE1,
			scl_cfg->hor_init_phase_l32b, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_H_INIT_PHASE32,
			scl_cfg->hor_init_phase_h1b, CMDLIST_WRITE);

	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE1,
			scl_cfg->ver_init_phase_l32b, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_V_INIT_PHASE32,
			scl_cfg->ver_init_phase_h1b, CMDLIST_WRITE);

	/* Delta phase */
	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_H_DELTA_PHASE,
			scl_cfg->hor_delta_phase,
			CMDLIST_WRITE);

			DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_SCL_V_DELTA_PHASE,
			scl_cfg->ver_delta_phase,
			CMDLIST_WRITE);

	/* Coef */
	dpu_hw_pre_1d_scaler_coef_set(hw, scl_cfg);
}

void dpu_hw_pre_scaler_1d_flush(struct dpu_hw_blk *hw)
{
	if (unlikely(!hw)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SCALER_8X8TAP_RELOAD_EN_NS, 0x02, CMDLIST_WRITE);
	DPU_COLOR_DEBUG("Flush done!\n");
}

void dpu_hw_pre_scaler_1d_get(struct dpu_hw_blk *hw,
		uint16_t base_idx, uint16_t end_idx, void *data)
{
	DPU_ERROR("No implementation!\n");
}

void dpu_hw_pre_scaler_1d_status_dump(struct dpu_hw_blk *hw)
{
    dpu_scaler_8x8tap_scl_en_t enable;
    dpu_scaler_8x8tap_scl_inputsize_t in_img;
    dpu_scaler_8x8tap_scl_outputsize_t out_img;

    if (unlikely(!hw)) {
        DPU_ERROR("invalid hw\n");
        return;
    }

    enable.val = DPU_REG_READ(hw, DPU_SCALER_8X8TAP_SCL_EN);
    in_img.val = DPU_REG_READ(hw, DPU_SCALER_8X8TAP_SCL_INPUTSIZE);
    out_img.val = DPU_REG_READ(hw, DPU_SCALER_8X8TAP_SCL_OUTPUTSIZE);

    DPU_COLOR_INFO("pre_scaler_1d: en=%d, in=%dx%d, out=%dx%d\n",
        enable.reg.scl8x8_en,
        in_img.reg.m_nscl_input_width,
        in_img.reg.m_nscl_input_height,
        out_img.reg.m_nscl_output_width,
        out_img.reg.m_nscl_output_height);
}
