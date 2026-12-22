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

#include "dpu_hw_common.h"
#include "dpu_tmg.h"
#include "dpu_obuf_reg.h"
#include "dp_hw_tmg_ops.h"

// hw recommended value: 100
#define CORE_INIT_LN_CFG_NUM_VALUE                   100

#define TMG_FORMAT_DSC                               2
#define IPI_COLOR_DEPTH_DSC                          0xE
#define IPI_FORMAT_DSC                               0xB
#define TMG_DP_SELFTEST_COLOR_RGB_DEFAULT            0x81C995
#define TMG_DP_SELFTEST_COLOR_RGB_BLACK              0x0
#define TMG_DP_SELFTEST_MODE_CUSTOM                  0x3
#define TMG_DP_SOF_CFG_SELECT_VSYNC                  1
#define TMG_DP_SOF_CFG_LN_NUM                        24

static uint8_t dp_hw_tmg_ipi_color_depth_code(enum dp_bpc bpc)
{
	switch (bpc) {
	case DP_BPC_10:
		return 0x6;
	case DP_BPC_8:
		return 0x5;
	default:
		return 0x5;
	}
}

uint32_t dp_hw_tmg_line_of_240_num(uint32_t h_active, enum dp_bpc bpc)
{
	switch (bpc) {
	case DP_BPC_6:
	case DP_BPC_8:
		return DIV_ROUND_UP(h_active, 10);
	case DP_BPC_10:
		return DIV_ROUND_UP(h_active, 8);
	default:
		return DIV_ROUND_UP(h_active, 10);
	}
}

static uint8_t dp_hw_tmg_tmg_format_code(enum dp_bpc bpc)
{
	switch (bpc) {
	case DP_BPC_8:
		return 0;
	case DP_BPC_10:
		return 1;
	default:
		return 0;
	}
}

/**
 * tmg limitation: hbp, hfp, hsa should not be less than the minium value.
 * This function is to move partition of which is larger than the minium value
 * to those less than the minium value. We should satisfy the limitation by the
 * priority order of hsa, hbp, hfp.
 */
static void dp_hw_tmg_adjust_h_blank(uint32_t *hfp, uint32_t *hsa, uint32_t *hbp)
{
	int hfp_compensation = (int)(*hfp) - DP_TMG_MIN_H_FRONT_PORCH;
	int hsa_compensation = (int)(*hsa) - DP_TMG_MIN_H_SYNC_WIDTH;
	int hbp_compensation = (int)(*hbp) - DP_TMG_MIN_H_BACK_PORCH;
	/* the value all of three components should be compensated to minium value */
	int compensation = 0;

	/* hfp is less than limitation and should be compensated */
	if (hfp_compensation < 0) {
		compensation += abs(hfp_compensation);
		hfp_compensation = 0;
	}

	if (hsa_compensation < 0) {
		compensation += abs(hsa_compensation);
		hsa_compensation = 0;
	}

	if (hbp_compensation < 0) {
		compensation += abs(hbp_compensation);
		hbp_compensation = 0;
	}

	if (compensation == 0) {
		/* no partition need to be adjusted */
		return;
	}

	/* hfp is larger than limitation and can compensate to other component */
	if (hfp_compensation > 0) {
		/* the real compensated value from hfp */
		int tmp_comp = min_t(int, hfp_compensation, compensation);
		hfp_compensation -= tmp_comp;
		compensation -= tmp_comp;
	}

	if (hbp_compensation > 0 && compensation > 0) {
		int tmp_comp = min_t(int, hbp_compensation, compensation);
		hbp_compensation -= tmp_comp;
		compensation -= tmp_comp;
	}

	if (hsa_compensation > 0 && compensation > 0) {
		int tmp_comp = min_t(int, hsa_compensation, compensation);
		hsa_compensation -= tmp_comp;
		compensation -= tmp_comp;
	}

	if (*hfp != DP_TMG_MIN_H_FRONT_PORCH + hfp_compensation ||
			*hsa != DP_TMG_MIN_H_SYNC_WIDTH + hsa_compensation ||
			*hbp != DP_TMG_MIN_H_BACK_PORCH + hbp_compensation) {
		DP_INFO("original, hfp:%d, hsa:%d, hbp:%d, h_blank:%d\n",
				*hfp, *hsa, *hbp, *hfp + *hsa + *hbp);

		*hfp = DP_TMG_MIN_H_FRONT_PORCH + hfp_compensation;
		*hsa = DP_TMG_MIN_H_SYNC_WIDTH + hsa_compensation;
		*hbp = DP_TMG_MIN_H_BACK_PORCH + hbp_compensation;

		DP_INFO("adjusted, hfp:%d, hsa:%d, hbp:%d, h_blank:%d\n",
				*hfp, *hsa, *hbp, *hfp + *hsa + *hbp);
	}
}

void dp_hw_tmg_prepare_dsc_timing(struct dp_display_timing *timing,
		struct dp_hw_tmg_dsc_timing *dsc_timing)
{
	uint32_t h_act_compressed, h_blank_compressed, h_total_compressed;
	uint32_t hfp_compressed, hsa_compressed, hbp_compressed;

	h_act_compressed = DIV_ROUND_UP(timing->h_active, 6);
	h_total_compressed = DIV_ROUND_UP(timing->h_total, 6);
	h_blank_compressed = h_total_compressed - h_act_compressed;

	hfp_compressed = DIV_ROUND_UP(timing->h_front_porch, 6);
	hsa_compressed = DIV_ROUND_UP(timing->h_sync_width, 6);
	hbp_compressed = h_blank_compressed - hfp_compressed - hsa_compressed;

	dp_hw_tmg_adjust_h_blank(&hfp_compressed, &hsa_compressed, &hbp_compressed);

	dsc_timing->hsa_compressed = hsa_compressed;
	dsc_timing->hbp_compressed = hbp_compressed;
	dsc_timing->hfp_compressed = hfp_compressed;
	dsc_timing->h_act_compressed = h_act_compressed;
	dsc_timing->h_blank_compressed = h_blank_compressed;
	dsc_timing->h_active = timing->h_active;
}

void dp_hw_tmg_change_timing(struct dpu_hw_blk *hw, uint32_t vfp)
{
	dpu_tmg_vfp_0_t tmg_vfp;
	tmg_vfp.reg.vfp0 = vfp;
	DP_REG_WRITE(hw, DPU_TMG_VFP_0, tmg_vfp.val);
}

static inline uint32_t __polarity_code(bool polarity)
{
	return polarity == DP_TIMING_POLARITY_ACTIVE_HIGH ? 0 : 1;
}

static void dp_hw_tmg_config_video(struct dpu_hw_blk *hw,
		struct dp_display_timing *timing)
{
	uint32_t cmdlist_ln_start, cmdlist_ln_end;
	uint32_t hfp, hsa, hbp;

	hfp = timing->h_front_porch;
	hsa = timing->h_sync_width;
	hbp = timing->h_back_porch;
	dp_hw_tmg_adjust_h_blank(&hfp, &hsa, &hbp);

	/* tmg debug en */
	DP_REG_WRITE(hw, DPU_TMG_TMG_DEBUG_EN, 0x3f);

	dpu_tmg_tmg_obuf_debug_0_t debug0;
	debug0.reg.obuf_lvl_cnt_start = timing->v_sync_width + timing->v_back_porch + 1;
	DP_REG_WRITE(hw, DPU_TMG_TMG_OBUF_DEBUG_0, debug0.val);

	dpu_tmg_tmg_obuf_debug_1_t debug1;
	debug1.reg.obuf_lvl_cnt_end = timing->v_sync_width + timing->v_back_porch + 10;
	DP_REG_WRITE(hw, DPU_TMG_TMG_OBUF_DEBUG_1, debug1.val);

	/* config timing engine */
	/* fix to video mode */
	DP_REG_WRITE(hw, DPU_TMG_TMG_SCREEN_MODE_SET, 0x1);

	/* timing */
	dpu_tmg_hsa_0_t tmg_hsa;
	tmg_hsa.reg.hsa0 = hsa;
	DP_REG_WRITE(hw, DPU_TMG_HSA_0, tmg_hsa.val);

	dpu_tmg_hbp_0_t tmg_hbp;
	tmg_hbp.reg.hbp0 = hbp;
	DP_REG_WRITE(hw, DPU_TMG_HBP_0, tmg_hbp.val);

	dpu_tmg_hfp_0_t tmg_hfp;
	tmg_hfp.reg.hfp0 = hfp;
	DP_REG_WRITE(hw, DPU_TMG_HFP_0, tmg_hfp.val);

	dpu_tmg_h_resolution_t h_resolution;
	h_resolution.reg.hact = timing->h_active;
	DP_REG_WRITE(hw, DPU_TMG_H_RESOLUTION, h_resolution.val);

	dpu_tmg_vsa_0_t tmg_vsa;
	tmg_vsa.reg.vsa0 = timing->v_sync_width;
	DP_REG_WRITE(hw, DPU_TMG_VSA_0, tmg_vsa.val);

	dpu_tmg_vbp_0_t tmg_vbp;
	tmg_vbp.reg.vbp0 = timing->v_back_porch;
	DP_REG_WRITE(hw, DPU_TMG_VBP_0, tmg_vbp.val);

	dpu_tmg_vfp_0_t tmg_vfp;
	tmg_vfp.reg.vfp0 = timing->v_front_porch;
	DP_REG_WRITE(hw, DPU_TMG_VFP_0, tmg_vfp.val);

	dpu_tmg_v_resolution_t v_resolution;
	v_resolution.reg.vact = timing->v_active;
	DP_REG_WRITE(hw, DPU_TMG_V_RESOLUTION, v_resolution.val);

	/* HACT_FSM */
	dpu_tmg_h_resolution_fsm_t h_resolution_fsm;
	h_resolution_fsm.reg.hact_fsm = timing->h_active;
	DP_REG_WRITE(hw, DPU_TMG_H_RESOLUTION_FSM, h_resolution_fsm.val);

	/* core_int_ln_cfg_num */
	dpu_tmg_init_timing_t init_timing;
	init_timing.reg.init_ln_num = CORE_INIT_LN_CFG_NUM_VALUE;
	DP_REG_WRITE(hw, DPU_TMG_INIT_TIMING, init_timing.val);

	/* ipi pixel format and color depth */
	dpu_tmg_tmg_data_format_t tmg_format;
	tmg_format.reg.tmg_format = dp_hw_tmg_tmg_format_code(timing->bpc);
	DP_REG_WRITE(hw, DPU_TMG_TMG_DATA_FORMAT, tmg_format.val);

	dpu_tmg_ipi_data_format_t data_format;
	data_format.reg.ipi_color_depth = dp_hw_tmg_ipi_color_depth_code(timing->bpc);
	data_format.reg.ipi_format = 0; /* RGB */
	DP_REG_WRITE(hw, DPU_TMG_IPI_DATA_FORMAT, data_format.val);

	/* ipi polarity */
	dpu_tmg_ipi_if_pol_t ipi_pol;
	ipi_pol.reg.ipi_hsync_pol = __polarity_code(timing->h_sync_polarity);
	ipi_pol.reg.ipi_vsync_pol = __polarity_code(timing->v_sync_polarity);
	DP_REG_WRITE(hw, DPU_TMG_IPI_IF_POL, ipi_pol.val);

	/*
	 * pre fetch 24 line for flow ctrl
	 * Constraint: when VFP=1, REG_PREFETCH_POS_SEL must be 0 (reference VACT_START)
	 */
	dpu_tmg_tmg_prefetch_t prefetch;
	prefetch.reg.prefetch_pos_sel = (timing->v_front_porch == 1) ? 0 : 1;
	prefetch.reg.prefetch_set = 24;
	DP_REG_WRITE(hw, DPU_TMG_TMG_PREFETCH, prefetch.val);

	/* cg gap */
	dpu_tmg_auto_cg_set_t cg_set;
	cg_set.reg.cg_gap_num = 5;
	cg_set.reg.top_cg_gap_num = 15;
	DP_REG_WRITE(hw, DPU_TMG_AUTO_CG_SET, cg_set.val);

	/* cmdlist_ln_start and end */
	if (timing->v_front_porch == 1) {
		cmdlist_ln_start = timing->v_active + timing->v_blank
				- timing->v_front_porch;
		cmdlist_ln_end = cmdlist_ln_start;
		/* cmdlist cycle start and end */
		dpu_tmg_nml_cmdlist_cycle_start_t cycle_start;
		cycle_start.reg.cmdlist_cycle_start = DIV_ROUND_UP(timing->h_total, 8);
		DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_START, cycle_start.val);

		dpu_tmg_nml_cmdlist_cycle_end_t cycle_end;
		cycle_end.reg.cmdlist_cycle_end = DIV_ROUND_UP(timing->h_total, 8) + 20;
		DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_END, cycle_end.val);
	} else if (timing->v_front_porch == 2) {
		cmdlist_ln_start = timing->v_active + timing->v_blank
				- timing->v_front_porch + 1;
		cmdlist_ln_end = 0;
	} else {
		cmdlist_ln_start = timing->v_active + timing->v_blank
				- timing->v_front_porch + 1;
		cmdlist_ln_end = cmdlist_ln_start + 1;
	}

	dpu_tmg_nml_cmdlist_start_t cmdlist_start;
	cmdlist_start.reg.cmdlist_ln_start = cmdlist_ln_start;
	DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_START, cmdlist_start.val);

	dpu_tmg_nml_cmdlist_end_t cmdlist_end;
	cmdlist_end.reg.cmdlist_ln_end = cmdlist_ln_end;
	DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_END, cmdlist_end.val);
}

void dp_hw_tmg_config_dsc(struct dpu_hw_blk *hw, struct dp_hw_tmg_dsc_timing *dsc_timing)
{
	/* h_back_porch and h_sync_active */
	dpu_tmg_hsa_0_t tmg_hsa;
	tmg_hsa.reg.hsa0 = dsc_timing->hsa_compressed;
	DP_REG_WRITE(hw, DPU_TMG_HSA_0, tmg_hsa.val);

	dpu_tmg_hbp_0_t tmg_hbp;
	tmg_hbp.reg.hbp0 = dsc_timing->hbp_compressed;
	DP_REG_WRITE(hw, DPU_TMG_HBP_0, tmg_hbp.val);

	/* h_front_porch and h_active */
	dpu_tmg_hfp_0_t tmg_hfp;
	tmg_hfp.reg.hfp0 = dsc_timing->hfp_compressed;
	DP_REG_WRITE(hw, DPU_TMG_HFP_0, tmg_hfp.val);

	dpu_tmg_h_resolution_t h_resolution;
	h_resolution.reg.hact = dsc_timing->h_active;
	DP_REG_WRITE(hw, DPU_TMG_H_RESOLUTION, h_resolution.val);

	/* HACT_FSM */
	dpu_tmg_h_resolution_fsm_t h_resolution_fsm;
	h_resolution_fsm.reg.hact_fsm = dsc_timing->h_act_compressed;
	DP_REG_WRITE(hw, DPU_TMG_H_RESOLUTION_FSM, h_resolution_fsm.val);

	/**
	 * line of 240 num & tmg format
	 * line_of_240 = hact_bits / 240 = hact * bpp / 240 = hact * 8 / 240
	 */

	/* ipi format & color depth */
	dpu_tmg_tmg_data_format_t tmg_format;
	tmg_format.reg.tmg_format = TMG_FORMAT_DSC;
	DP_REG_WRITE(hw, DPU_TMG_TMG_DATA_FORMAT, tmg_format.val);

	dpu_tmg_ipi_data_format_t data_format;
	data_format.reg.ipi_color_depth = IPI_COLOR_DEPTH_DSC;
	data_format.reg.ipi_format = IPI_FORMAT_DSC;
	DP_REG_WRITE(hw, DPU_TMG_IPI_DATA_FORMAT, data_format.val);
}

void dp_hw_tmg_config(struct dpu_hw_blk *hw, struct dp_hw_tmg_video_config *config)
{
	if (!hw) {
		DP_ERROR("hardware block pointer is NULL\n");
		return;
	}

	if (!config->timing) {
		DP_ERROR("timing is NULL\n");
		return;
	}

	dp_hw_tmg_config_video(hw, config->timing);

	if (config->dsc_en) {
		DP_DEBUG("overwrite dsc related register\n");
		dp_hw_tmg_config_dsc(hw, &config->dsc_timing);

		/* DSC mode: override cycle with /48 */
		if (config->timing->v_front_porch == 1) {
			dpu_tmg_nml_cmdlist_cycle_start_t cycle_start;
			cycle_start.reg.cmdlist_cycle_start =
					DIV_ROUND_UP(config->dsc_timing.h_active, 48);
			DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_START, cycle_start.val);

			dpu_tmg_nml_cmdlist_cycle_end_t cycle_end;
			cycle_end.reg.cmdlist_cycle_end =
					DIV_ROUND_UP(config->dsc_timing.h_active, 48) + 20;
			DP_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_END, cycle_end.val);
		}
	}
}

static void _dp_hw_tmg_enable_self_test(struct dpu_hw_blk *hw, uint32_t mode_idx,
		uint32_t color_rgb, bool enable, bool immediate)
{
	if (enable) {
		if (mode_idx > TMG_DP_SELFTEST_MODE_CUSTOM) {
			DP_ERROR("tmg self test idx (%d) is out of range (0 - 3).\n",
					mode_idx);
			return;
		}

		/* selftest user-defined color */
		dpu_tmg_auto_test_manu_t manu = {0};
		manu.reg.auto_selftest_man_rgb = color_rgb;
		DP_REG_WRITE(hw, DPU_TMG_AUTO_TEST_MANU, manu.val);

		/* selftest src is tmg */
		dpu_tmg_auto_test_mode_t test_mode = {0};
		test_mode.reg.auto_selftest_en = 0x1;
		test_mode.reg.auto_selftest_src = 0x0;
		test_mode.reg.auto_selftest_mode = mode_idx;
		DP_REG_WRITE(hw, DPU_TMG_AUTO_TEST_MODE, test_mode.val);

		/* reload signal */
		if (immediate) {
			dpu_tmg_auto_gen_reload_t auto_reload = {0};
			auto_reload.reg.self_gen_reload_pls = 0x1;
			DP_REG_WRITE(hw, DPU_TMG_AUTO_GEN_RELOAD, auto_reload.val);
		}
	} else {
		/* test mode */
		DP_REG_WRITE(hw, DPU_TMG_AUTO_TEST_MODE, 0);

		if (immediate) {
			/* reload signal */
			dpu_tmg_auto_gen_reload_t auto_reload = {0};
			auto_reload.reg.self_gen_reload_pls = 0x1;
			DP_REG_WRITE(hw, DPU_TMG_AUTO_GEN_RELOAD, auto_reload.val);
		}
	}
}

void dp_hw_tmg_enable_self_test(struct dpu_hw_blk *hw, uint32_t mode_idx, bool enable, bool immediate)
{
	if (enable)
		DP_INFO("tmg mode idx:%d, enable:%d\n", mode_idx, enable);

	_dp_hw_tmg_enable_self_test(hw, mode_idx - 1,
			TMG_DP_SELFTEST_COLOR_RGB_DEFAULT, enable, immediate);
}

void dp_hw_tmg_send_black_frame(struct dpu_hw_blk *hw)
{
	_dp_hw_tmg_enable_self_test(hw, TMG_DP_SELFTEST_MODE_CUSTOM,
			TMG_DP_SELFTEST_COLOR_RGB_BLACK, true, false);
}

void dp_hw_tmg_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DP_ERROR("hardware block pointer is NULL\n");
		return;
	}

	DP_REG_WRITE(hw, DPU_TMG_TMG_ENABLE, enable);
}

static uint32_t OBUF_EN_OFFSET[DP_MAX_STREAM_COUNT] = {
	DPU_OBUF_OBUF2_EN, DPU_OBUF_OBUF3_EN, DPU_OBUF_OBUF4_EN, DPU_OBUF_OBUF5_EN,
};

static uint32_t OBUF_EMPTY_FULL_OFFSET[DP_MAX_STREAM_COUNT] = {
	DPU_OBUF_OBUF2_EMPTY_FULL_ST, DPU_OBUF_OBUF3_EMPTY_FULL_ST,
	DPU_OBUF_OBUF4_EMPTY_FULL_ST, DPU_OBUF_OBUF5_EMPTY_FULL_ST
};

void _dp_hw_tmg_get_state(struct dpu_hw_blk *tmg_hw, struct dpu_hw_blk *obuf_hw,
	uint8_t stream_id, struct dp_tmg_debug_state *state)
{
	uint32_t value;

	if (stream_id >= DP_MAX_STREAM_COUNT) {
		DP_ERROR("invalid stream_id: %d\n", stream_id);
		return;
	}

	state->tmg_en = !!(DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_WORK_EN) &
			BIT(DPU_TMG_TMG_DEBUG_WORK_EN_TMG_WORK_EN_SHIFT));

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_EN);
	state->underflow_dbg_en = GET_BIT_VAL(value, DPU_TMG_TMG_DEBUG_EN_UNDERFLOW_CNT_EN_SHIFT);
	state->crc_dbg_en = GET_BIT_VAL(value, DPU_TMG_TMG_DEBUG_EN_IPI_CRC_EN_SHIFT);

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_UNDERFLOW);
	state->underflow_frame_cnt = GET_BITS_VAL(value, 0, 14);
	state->underflow_cnt_per_frame = GET_BITS_VAL(value, 16, 14);

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_V);
	state->v_state = GET_BITS_VAL(value, 20, 4);
	state->v_cnt = GET_BITS_VAL(value, 0, 20);

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_H);
	state->h_state = GET_BITS_VAL(value, 20, 4);
	state->h_cnt = GET_BITS_VAL(value, 0, 20);

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_CRC01);
	state->ipi_crc = (state->ipi_crc & ((uint64_t)0xffff << 32)) | value;

	value = DP_REG_READ(tmg_hw, DPU_TMG_TMG_DEBUG_CRC23);
	state->ipi_crc = (state->ipi_crc & (uint64_t)0xffff) | ((uint64_t)value << 32);

	value = DP_REG_READ(obuf_hw, OBUF_EN_OFFSET[stream_id]);
	state->obuf_en = GET_BIT_VAL(value, 16);
	state->obuf_sram = GET_BITS_VAL(value, 0, 16);

	value = DP_REG_READ(obuf_hw, OBUF_EMPTY_FULL_OFFSET[stream_id]);
	state->obuf_empty = GET_BIT_VAL(value, 0);
	state->obuf_full = GET_BIT_VAL(value, 1);
}

void _dp_hw_tmg_obufen_config(struct dpu_hw_blk *obuf_hw, uint8_t stream_id, uint32_t obufen, bool enable)
{
	uint32_t obuf_id = 0;
	dpu_obuf_obuf2_en_t obuf2_en = {0};
	dpu_obuf_obuf3_en_t obuf3_en = {0};
	dpu_obuf_obuf4_en_t obuf4_en = {0};
	dpu_obuf_obuf5_en_t obuf5_en = {0};

	obuf_id = stream_id + DP_TMG_OBUF2;

	/* skip obuf close during power-off to avoid underflow */
	if (!enable)
		return;

	switch (obuf_id) {
	case DP_TMG_OBUF2:
		if (enable) {
			obuf2_en.reg.obuf2_en = 1;
			obuf2_en.reg.obuf2_mem3_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF2_EN_OBUF2_MEM3_EN_SHIFT);
			obuf2_en.reg.obuf2_mem7_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF2_EN_OBUF2_MEM7_EN_SHIFT);
			obuf2_en.reg.obuf2_mem8_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF2_EN_OBUF2_MEM8_EN_SHIFT);
		}

		DP_REG_WRITE(obuf_hw, DPU_OBUF_OBUF2_EN, obuf2_en.val);
		break;
	case DP_TMG_OBUF3:
		if (enable) {
			obuf3_en.reg.obuf3_en = 1;
			obuf3_en.reg.obuf3_mem1_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF3_EN_OBUF3_MEM1_EN_SHIFT);
			obuf3_en.reg.obuf3_mem2_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF3_EN_OBUF3_MEM2_EN_SHIFT);
			obuf3_en.reg.obuf3_mem3_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF3_EN_OBUF3_MEM3_EN_SHIFT);
			obuf3_en.reg.obuf3_mem5_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF3_EN_OBUF3_MEM5_EN_SHIFT);
			obuf3_en.reg.obuf3_mem6_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF3_EN_OBUF3_MEM6_EN_SHIFT);
		}

		DP_REG_WRITE(obuf_hw, DPU_OBUF_OBUF3_EN, obuf3_en.val);
		break;
	case DP_TMG_OBUF4:
		if (enable) {
			obuf4_en.reg.obuf4_en = 1;
			obuf4_en.reg.obuf4_mem5_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF4_EN_OBUF4_MEM5_EN_SHIFT);
			obuf4_en.reg.obuf4_mem6_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF4_EN_OBUF4_MEM6_EN_SHIFT);
			obuf4_en.reg.obuf4_mem7_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF4_EN_OBUF4_MEM7_EN_SHIFT);
		}

		DP_REG_WRITE(obuf_hw, DPU_OBUF_OBUF4_EN, obuf4_en.val);
		break;
	case DP_TMG_OBUF5:
		if (enable) {
			obuf5_en.reg.obuf5_en = 1;
			obuf5_en.reg.obuf5_mem2_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF5_EN_OBUF5_MEM2_EN_SHIFT);
			obuf5_en.reg.obuf5_mem5_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF5_EN_OBUF5_MEM5_EN_SHIFT);
		}

		DP_REG_WRITE(obuf_hw, DPU_OBUF_OBUF5_EN, obuf5_en.val);
		break;
	default:
		DP_ERROR("invalid obuf id %u, stream id %u\n", obuf_id, stream_id);
	}
}

void dp_hw_tmg_obuf_level_config(struct dpu_hw_blk *hw, struct obuf_parms *obuf)
{
	uint32_t obuf_id = 0;
	dpu_obuf_obuf0_urgent_en_t urgent_en = {0};
	dpu_obuf_obuf0_qos_lvl_cfg0_t lvl_cfg0 = {0};
	dpu_obuf_obuf0_qos_lvl_cfg1_t lvl_cfg1 = {0};
	dpu_obuf_obuf0_urgent_lvl_cfg_t urgent_lvl = {0};
	dpu_obuf_obuf0_ddr_dfc_lvl_cfg_t ddr_dfc_lvl = {0};

	if (!hw) {
		DP_ERROR("hardware block pointer is NULL\n");
		return;
	}

	obuf_id = obuf->obuf_id;
	if (obuf_id < DP_TMG_OBUF2 || obuf_id > DP_TMG_OBUF5) {
		DP_ERROR("invalid dp obuf id %u\n", obuf_id);
		return;
	}

	urgent_en.val = obuf->core_urgent_vld_en_buf;
	lvl_cfg0.reg.obuf0_qos_lvl_thre0 = obuf->core_obuf_lvl_thre_buf0;
	lvl_cfg0.reg.obuf0_qos_lvl_thre1 = obuf->core_obuf_lvl_thre_buf1;
	lvl_cfg1.reg.obuf0_qos_lvl_thre2 = obuf->core_obuf_lvl_thre_buf2;
	lvl_cfg1.reg.obuf0_qos_lvl_th = obuf->core_obuf_th_buf;
	urgent_lvl.reg.obuf0_dpu_urgent_l_thre = obuf->core_urgent_l_thre_buf;
	urgent_lvl.reg.obuf0_dpu_urgent_h_thre = obuf->core_urgent_h_thre_buf;
	ddr_dfc_lvl.reg.obuf0_ddr_dfc_l_thre = obuf->core_dfc_l_thre_buf;
	ddr_dfc_lvl.reg.obuf0_ddr_dfc_h_thre = obuf->core_dfc_h_thre_buf;

	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_URGENT_EN + obuf_id * 0x40, urgent_en.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_QOS_LVL_CFG0 + obuf_id * 0x40, lvl_cfg0.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_QOS_LVL_CFG1 + obuf_id * 0x40, lvl_cfg1.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_URGENT_LVL_CFG + obuf_id * 0x40, urgent_lvl.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG + obuf_id * 0x40, ddr_dfc_lvl.val, DIRECT_WRITE);
}
