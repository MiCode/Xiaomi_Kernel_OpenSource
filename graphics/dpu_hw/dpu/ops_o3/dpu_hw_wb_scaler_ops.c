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

#include "dpu_hw_wb_scaler_ops.h"
#include "dpu_scaler_8x6tap.h"

#define GET_SCALER_REG_ADDR(base, index)    ((base) + (index) * 0x4)
#define M_NSCL_VER_ENABLE_SHIFT 1
#define M_NSCL_VER_ENABLE_LENGTH 1
#define CMDLIST_RESET_RESERVE_CFG        0x3c

static void dpu_hw_wb_scaler_update(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_RELOAD_EN_NS, 0x2, CMDLIST_WRITE);
}

static void dpu_hw_wb_scaler_reset(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_REG_DEFAULT_NS, 1, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, 0, CMDLIST_WRITE);
}

void dpu_hw_wb_scaler_enable(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;

	dpu_hw_wb_scaler_reset(hw);

	value = MERGE_BITS(enable, enable,
		M_NSCL_VER_ENABLE_SHIFT, M_NSCL_VER_ENABLE_LENGTH);

	DPU_DEBUG("enable:%d, value:%d\n", enable, value);
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_EN, enable, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_VH_ENABLE, value, CMDLIST_WRITE);
}

static void dpu_hw_wb_conf_scaler_hor_ver_coef(struct dpu_hw_blk *hw,
		int32_t *hor_coef, int32_t *ver_coef)
{
	uint32_t offset;
	dpu_scaler_8x6tap_scl_coef_0_t  hor_value = {0};
	dpu_scaler_8x6tap_scl_coef_56_t ver_value = {0};
	int i;

	for (i = 0; i < SR_8_TAP_COEF_SIZE / 2; ++i) {
		hor_value.reg.m_nscl_hor_coef0 = hor_coef[2 * i];
		hor_value.reg.m_nscl_hor_coef1 = hor_coef[2 * i + 1];
		offset = GET_SCALER_REG_ADDR(DPU_SCALER_8X6TAP_SCL_COEF_0, i);
		DPU_REG_WRITE(hw, offset, hor_value.val, CMDLIST_WRITE);
	}

	for (i = 0; i < SR_6_TAP_COEF_SIZE / 2; ++i) {
		ver_value.reg.m_nscl_ver_coef0 = ver_coef[2 * i];
		ver_value.reg.m_nscl_ver_coef1 = ver_coef[2 * i + 1];

		offset = GET_SCALER_REG_ADDR(DPU_SCALER_8X6TAP_SCL_COEF_56, i);
		DPU_REG_WRITE(hw, offset, ver_value.val, CMDLIST_WRITE);
	}
}

void dpu_hw_wb_scaler_set(struct dpu_hw_blk *hw,
		struct dpu_1d_scaler_cfg *scaler)
{
	dpu_scaler_8x6tap_scl_inputsize_t        inputsize = {0};
	dpu_scaler_8x6tap_scl_outputsize_t       outputsize = {0};
	dpu_scaler_8x6tap_scl_h_init_phase1_t    h_init_phase1_t = {0};
	dpu_scaler_8x6tap_scl_h_init_phase32_t   h_init_phase32_t = {0};
	dpu_scaler_8x6tap_scl_v_init_phase1_t    v_init_phase1_t = {0};
	dpu_scaler_8x6tap_scl_v_init_phase32_t   v_init_phase32_t = {0};
	dpu_scaler_8x6tap_scl_h_delta_phase_t    h_delta_phase_t = {0};
	dpu_scaler_8x6tap_scl_v_delta_phase_t    v_delta_phase_t = {0};
	DPU_INFO("scaler->input_width:%d, scaler->input_height:%d\n",
			scaler->input_width, scaler->input_height);
	DPU_INFO("scaler->output_width:%d, scaler->output_height):%d\n",
			scaler->output_width, scaler->output_height);

	inputsize.reg.m_nscl_input_height = scaler->input_height;
	inputsize.reg.m_nscl_input_width = scaler->input_width;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_INPUTSIZE, inputsize.val, CMDLIST_WRITE);


	outputsize.reg.m_nscl_output_height = scaler->output_height;
	outputsize.reg.m_nscl_output_width = scaler->output_width;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_OUTPUTSIZE, outputsize.val, CMDLIST_WRITE);

	// the offset DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE1 match to hor_init_phase_l32b in O3
	h_init_phase1_t.reg.m_nscl_hor_init_phase_l32b = scaler->hor_init_phase_l32b;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE1,
			h_init_phase1_t.val, CMDLIST_WRITE);

	// the offset DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE32 match to hor_init_phase_h1b in O3
	h_init_phase32_t.reg.m_nscl_hor_init_phase_h1b = (scaler->hor_init_phase_h1b & 0x00000001);
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_H_INIT_PHASE32, h_init_phase32_t.val,
			CMDLIST_WRITE);

	// the offset DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE1 match to ver_init_phase_l32b in O3
	v_init_phase1_t.reg.m_nscl_ver_init_phase_l32b = scaler->ver_init_phase_l32b;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE1,
			v_init_phase1_t.val, CMDLIST_WRITE);

	// the offset DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE32 match to ver_init_phase_h1b in O3
	v_init_phase32_t.reg.m_nscl_ver_init_phase_h1b = (scaler->ver_init_phase_h1b & 0x00000001);
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_V_INIT_PHASE32, v_init_phase32_t.val,
			CMDLIST_WRITE);

	h_delta_phase_t.reg.m_nscl_hor_delta_phase = scaler->hor_delta_phase;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_H_DELTA_PHASE, h_delta_phase_t.val,
			CMDLIST_WRITE);

	v_delta_phase_t.reg.m_nscl_ver_delta_phase = scaler->ver_delta_phase;
	DPU_REG_WRITE(hw, DPU_SCALER_8X6TAP_SCL_V_DELTA_PHASE, v_delta_phase_t.val,
			CMDLIST_WRITE);

	dpu_hw_wb_conf_scaler_hor_ver_coef(hw, scaler->hor_coef, scaler->ver_coef);
	dpu_hw_wb_scaler_update(hw);
}

