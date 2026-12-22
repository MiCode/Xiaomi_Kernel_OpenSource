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


#include "dpu_osal.h"
#include "dsi_hw_tmg_ops.h"
#include "dsi_tmg_reg.h"
#include "dpu_obuf_reg.h"
#include "dsi_hw_tmg.h"

/* HW DVFS slow mode threshold */
#define DPU_DVFS_L_THRE_VALUE                                         0x9F7
#define DPU_DVFS_H_THRE_VALUE                                         0x14D8
#define TMG_1S_NS                                                 1000000000
#define T_120HZ_NS                                                   8333333
#define TMG_AT_ONCE_DEADLINE                                               2

#define DPU_TMG_TMG_DEBUG_CRC_SET_VAL                             0xFFFF0000

#define DEEP_LP11_EXIT_TIME_NS                                         30000
#define DEEP_LP11_GAP_TIME_NS                                          20000

struct dsi_hw_tmg_hw_cfg_info {
	struct dsi_sync_timing timing;

	/**
	 * vtotal = vsa + vbp + actual_vact + vfp;
	 * if partital update enable
	 *    actual_vact = partial.height;
	 * else
	 *    actual_vact = timing.vact;
	 */
	uint32_t vtotal;
	uint32_t htotal;
	uint32_t actual_vact;
	uint32_t skip_num;

	/* cmdlist cfg win */
	uint32_t cmdlist_ln_start;
	uint32_t cmdlist_ln_end;

	/* ddr act dvfs win */
	uint32_t ddr_act_dvfs_ln_start;
	uint32_t ddr_act_dvfs_ln_end;
	uint32_t ddr_dvfs_ok_ln_trig;

	/* power up/down win */
	uint32_t pwup_en;
	uint32_t pwdw_en;
	uint32_t pwdw_dly_fm;
	uint32_t pwdw_ln_trig;
	uint32_t dpu_ctrl_pwup_thre;

	/* ulps win */
	uint32_t ulps_en;
	uint32_t ulps_ln_enter;
	uint32_t ulps_dly_fm;
	uint32_t ulps_ln_exit;
	uint32_t ulps_pre_fm;

	/* doze win */
	uint32_t doze_dly_fm;
	uint32_t doze_pre_fm;
	uint32_t doze_ln_start;
	uint32_t doze_ln_end;

	/* sof cfg */
	uint32_t sof_cfg_ln_num;

	/* CWU */
	uint8_t cfg_window_mode;
	uint32_t cwu_num;
	uint32_t cwu_index;
	uint32_t cwu_unit;
	uint32_t cwu_rem;
	uint32_t base_cwu_num;
	uint32_t cwu_index_start_pos;
	uint32_t cwu_base_start_pos;
};

static void _get_tmg_cmdlist_cfg_info(struct dpu_hw_blk *hw,
	struct dsi_tmg_cfg *cfg, struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info);
static void _get_tmg_base_timing_info(struct dpu_hw_blk *hw,
	struct dsi_tmg_cfg *cfg, struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info);
void dsi_hw_tmg_timing_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

int dsi_hw_tmg_at_once_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	dpu_tmg_vrr_at_once_en_t at_once_en = {0};

	if (!hw) {
		DSI_ERROR("hw is NULL %pK\n", hw);
		return -EINVAL;
	}

	if (!cfg->at_once) {
		DSI_DEBUG("no need to set at once\n");
		return 0;
	}

	/* Keep the default value of "at once deadline" as 2 */

	/* at once only can be setted by cpu when config is ready */
	at_once_en.reg.vrr_at_once = cfg->at_once;
	DPU_REG_WRITE(hw, DPU_TMG_VRR_AT_ONCE_EN, at_once_en.val, DIRECT_WRITE);

	return 0;
}

static uint32_t __maybe_unused get_skip_frame(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	uint32_t skip;

	/* exception protection for division */
	if (cfg->fps_update == 0) {
		DSI_ERROR("fps_update is zero\n");
		return 0;
	}
	skip = cfg->fps_base / cfg->fps_update - 1;

	return skip;
}

static void __maybe_unused get_current_base_timing(struct dsi_sync_timing *tm,
		struct dsi_tmg_cfg *cfg)
{
	if (cfg->current_base > TMG_BASE_3) {
		DSI_ERROR("curren base out of range: %d\n", cfg->current_base);
		return;
	}

	switch (cfg->current_base) {
	case TMG_BASE_0:
		*tm = cfg->base.base0;
		break;
	case TMG_BASE_1:
		*tm = cfg->base.base1;
		break;
	case TMG_BASE_2:
		*tm = cfg->base.base2;
		break;
	case TMG_BASE_3:
		*tm = cfg->base.base3;
		break;
	default:
		*tm = cfg->base.base0;
		break;
	}
}

static uint32_t get_line_time(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	struct dsi_sync_timing tm = {0};
	uint32_t vtotal, t_line_ns, fps;

	get_current_base_timing(&tm, cfg);

	fps = cfg->fps_base;

	vtotal = tm.vsa + tm.vbp + tm.vfp + tm.vact;

	if ((fps == 0) || (vtotal == 0)) {
		DSI_ERROR("The divisor cannot be 0, fps: %d, vtotal: %d\n",
			cfg->fps_base, vtotal);
		return 0;
	}

	t_line_ns = TMG_1S_NS / (fps * vtotal);

	return t_line_ns;
}

static uint32_t get_line_count(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg, uint32_t t_ns)
{
	uint32_t t_line, line_count;

	t_line = get_line_time(hw, cfg);

	if (t_line == 0) {
		DSI_ERROR("t_line cannot be 0!: %d\n", t_line);

		t_line = TMG_T_LINE_NS_DEFAULTE;
	}

	line_count = DIV_ROUND_UP(t_ns, t_line);

	DSI_DEBUG("t_line %d, t_ns %d, line %d\n", t_line, t_ns, line_count);

	return line_count;
}

static uint32_t get_frame_time_ns(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	uint32_t t_frame_ns;

	if (cfg->fps_base == 0) {
		DSI_ERROR("fps_base cannot be 0!: %d\n", cfg->fps_base);

		return 0;
	}

	t_frame_ns = TMG_1S_NS / cfg->fps_base;

	DSI_DEBUG("t_frame_ns %d base %d\n", t_frame_ns, cfg->fps_base);

	return t_frame_ns;
}

static uint32_t __maybe_unused get_clk_time_ns(uint32_t clk)
{
	uint32_t t_clk;

	if (clk == 0) {
		DSI_ERROR("The divisor cannot be 0, clk: %d\n", clk);
		return -1;
	}

	t_clk = TMG_1S_NS / clk;

	DSI_DEBUG("t_clk %d clk %d\n", t_clk, clk);

	return t_clk;
}

void dsi_hw_tmg_timing_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	struct base_timing *base;
	enum dsi_pixel_format format;
	uint32_t hact_fsm;
	uint8_t flag;

	base = &cfg->base;
	format = cfg->format;
	flag = cfg->cmdlist_flag;

	if (format == DSI_FMT_DSC || format == DSI_FMT_SPR888 || format == DSI_FMT_SPR101010)
		hact_fsm = DIV_ROUND_UP(base->base0.hact, 6);
	else
		hact_fsm = base->base0.hact;

	DPU_REG_WRITE(hw, DPU_TMG_H_RESOLUTION, base->base0.hact, flag);
	DPU_REG_WRITE(hw, DPU_TMG_H_RESOLUTION_FSM, hact_fsm, flag);
	DPU_REG_WRITE(hw, DPU_TMG_V_RESOLUTION, base->base0.vact, flag);

	/* base0 */
	DPU_REG_WRITE(hw, DPU_TMG_HSA_0, base->base0.hsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HBP_0, base->base0.hbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HFP_0, base->base0.hfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VSA_0, base->base0.vsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VBP_0, base->base0.vbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_0, base->base0.vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_0, base->base0.vfp - base->base0.ext_vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_EXT_VFP_0, base->base0.ext_vfp, flag);

	/* base1 */
	DPU_REG_WRITE(hw, DPU_TMG_HSA_1, base->base1.hsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HBP_1, base->base1.hbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HFP_1, base->base1.hfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VSA_1, base->base1.vsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VBP_1, base->base1.vbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_1, base->base1.vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_1, base->base1.vfp - base->base1.ext_vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_EXT_VFP_1, base->base1.ext_vfp, flag);

	/* base2 */
	DPU_REG_WRITE(hw, DPU_TMG_HSA_2, base->base2.hsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HBP_2, base->base2.hbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HFP_2, base->base2.hfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VSA_2, base->base2.vsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VBP_2, base->base2.vbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_2, base->base2.vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_2, base->base2.vfp - base->base2.ext_vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_EXT_VFP_2, base->base2.ext_vfp, flag);

	/* base3 */
	DPU_REG_WRITE(hw, DPU_TMG_HSA_3, base->base3.hsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HBP_3, base->base3.hbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_HFP_3, base->base3.hfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VSA_3, base->base3.vsa, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VBP_3, base->base3.vbp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_3, base->base3.vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_VFP_3, base->base3.vfp - base->base3.ext_vfp, flag);
	DPU_REG_WRITE(hw, DPU_TMG_EXT_VFP_3, base->base3.ext_vfp, flag);

	/* hsync_mask_start is a shadow register, it needs to be synchronized with the timing update */
	DPU_REG_WRITE(hw, DPU_TMG_HSYNC_MASK_START, base->base0.vtotal - base->base0.hsync_mask, flag);
}

static void dsi_hw_tmg_dvfs_cfg(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_TMG_IDLE_DVFS_GAP, 0x0, DIRECT_WRITE);
}

static void dsi_hw_tmg_deep_lp11_init(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	dpu_tmg_deep_lp11_exit_t deep_lp11_exit = {0};
	dpu_tmg_deep_lp11_gap_num_t deep_lp11_gap_num = {0};
	struct dsi_hw_tmg_hw_cfg_info hw_cfg_info = {0};
	uint32_t h_time_ns;

	_get_tmg_base_timing_info(hw, cfg, &hw_cfg_info);
	_get_tmg_cmdlist_cfg_info(hw, cfg, &hw_cfg_info);

	h_time_ns = hw_cfg_info.htotal / 4 * get_clk_time_ns(cfg->ipi_clk);

	deep_lp11_exit.reg.deep_lp11_exit_ln_num = hw_cfg_info.cmdlist_ln_start -
			DEEP_LP11_EXIT_TIME_NS / h_time_ns - 1;
	DPU_REG_WRITE(hw, DPU_TMG_DEEP_LP11_EXIT, deep_lp11_exit.val, DIRECT_WRITE);

	deep_lp11_gap_num.reg.deep_lp11_gap_num = DEEP_LP11_GAP_TIME_NS / h_time_ns + 1;
	DPU_REG_WRITE(hw, DPU_TMG_DEEP_LP11_GAP_NUM, deep_lp11_gap_num.val, DIRECT_WRITE);

	DSI_DEBUG("deep_lp11_exit_ln_num %d, deep_lp11_gap_num %d\n",
			deep_lp11_exit.reg.deep_lp11_exit_ln_num,
			deep_lp11_gap_num.reg.deep_lp11_gap_num);
}

void dsi_hw_tmg_deep_lp11_en(struct dpu_hw_blk *hw, bool enable)
{
	int ret;
	dpu_tmg_deep_lp11_en_t deep_lp11_en = {0};
	dpu_tmg_deep_lp11_flag_t deep_lp11_flag = {0};

	if (enable) {
		ret = DPU_READ_POLL_TIMEOUT(hw, DPU_TMG_DEEP_LP11_FLAG, deep_lp11_flag.val,
				(deep_lp11_flag.reg.deep_lp11_flag_for_sw == 0), 1000, 100000);
		if (ret < 0) {
			DSI_ERROR("deep lp11 enable wait flag timeout, val 0x%x\n",
					deep_lp11_flag.reg.deep_lp11_flag_for_sw);
			goto end;
		}
		deep_lp11_en.reg.deep_lp11_en = 1;
	} else {
		deep_lp11_en.reg.deep_lp11_en = 0;
	}

	DPU_REG_WRITE(hw, DPU_TMG_DEEP_LP11_EN, deep_lp11_en.val, DIRECT_WRITE);

end:
	return;
}

static void dsi_hw_tmg_static_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	uint32_t ipi_format, ipi_depth, tmg_mode, tmg_format;
	uint32_t half_frame_sel, cfg_int_ln;
	struct dsi_sync_timing cur_timing = {0};
	uint8_t flag;
	dpu_tmg_ipi_data_format_t ipi_data_format = {0};
	dpu_tmg_tmg_prefetch_t tmg_prefetch = {0};
	dpu_tmg_underflow_lp_enable_t underflow_lp_en = {0};

	get_current_base_timing(&cur_timing, cfg);
	flag = cfg->cmdlist_flag;

	ipi_format = TMG_FMT_DSC;
	ipi_depth  = TMG_IPI_DEPTH_888;
	tmg_format = 0;
	tmg_mode = TMG_COMMAND_MODE;

	switch (cfg->format) {
	case DSI_FMT_RGB888:
		ipi_format = TMG_FMT_RGB;
		ipi_depth  = TMG_IPI_DEPTH_888;
		tmg_format = 0;
		break;
	case DSI_FMT_RGB101010:
		ipi_format = TMG_FMT_RGB;
		ipi_depth  = TMG_IPI_DEPTH_101010;
		tmg_format = 1;
		break;
	case DSI_FMT_DSC:
	case DSI_FMT_SPR888:
	case DSI_FMT_SPR101010:
		ipi_format = TMG_FMT_DSC;
		ipi_depth  = TMG_IPI_DEPTH_888;
		tmg_format = 2;
		break;
	default:
		DSI_ERROR("Unsupported pixel format: %d\n", cfg->format);
		/* default set RGB888 */
		ipi_format = TMG_FMT_RGB;
		ipi_depth = TMG_IPI_DEPTH_888;
		break;
	}

	if (cfg->tmg_mode == DSI_VIDEO_MODE)
		tmg_mode = TMG_VIDEO_MODE;
	else if (cfg->tmg_mode == DSI_CMD_MODE)
		tmg_mode = TMG_COMMAND_MODE;
	else
		DSI_ERROR("Unsupported tmg_mode: %d\n", cfg->tmg_mode);

	/* TMG data format */
	DPU_REG_WRITE(hw, DPU_TMG_TMG_DATA_FORMAT, tmg_format, flag);

	/* IPI data format */
	ipi_data_format.reg.ipi_format = ipi_format;
	ipi_data_format.reg.ipi_color_depth = ipi_depth;
	DPU_REG_WRITE(hw, DPU_TMG_IPI_DATA_FORMAT, ipi_data_format.val, flag);

	/* TMG screen mode: video mode/command mode */
	DPU_REG_WRITE(hw, DPU_TMG_TMG_SCREEN_MODE_SET, tmg_mode, flag);

	/* TMG sbs */
	DPU_REG_WRITE(hw, DPU_TMG_TMG_SBS_SET, cfg->sbs_en, flag);

	/* select current base */
	DPU_REG_WRITE(hw, DPU_TMG_BASE_FRAME_SEL, cfg->current_base, flag);

	/* TMG init line number */
	DPU_REG_WRITE(hw, DPU_TMG_INIT_TIMING, TMG_CORE_INIT_LN_CFG_NUM, flag);

	/* prefetch */
	if (cfg->tmg_mode == DSI_VIDEO_MODE)
		tmg_prefetch.reg.prefetch_pos_sel = 1;
	else
		tmg_prefetch.reg.prefetch_pos_sel = 0;
	tmg_prefetch.reg.prefetch_set = 24;
	DPU_REG_WRITE(hw, DPU_TMG_TMG_PREFETCH, tmg_prefetch.val, flag);

	/* vact cfg line */
	DPU_REG_WRITE(hw, DPU_TMG_VACT_CFG_LN, 0x1, flag);

	/* vact hof int */
	half_frame_sel = 2;
	DPU_REG_WRITE(hw, DPU_TMG_VACT_HOF, half_frame_sel, flag);

	/* vact cfg line int: 0 same as vact interrupt */
	cfg_int_ln = 0;
	DPU_REG_WRITE(hw, DPU_TMG_VACT_CFG_LN, cfg_int_ln, flag);

	/* underflow lp enable */
	underflow_lp_en.reg.underflow_lp_en = 0xff;
	DPU_REG_WRITE(hw, DPU_TMG_UNDERFLOW_LP_ENABLE, underflow_lp_en.val, flag);

	dsi_hw_tmg_dvfs_cfg(hw);

	/* config window mode, switch cfg window mode dynamically is not supported */
	DPU_REG_WRITE(hw, DPU_TMG_CFG_WINDOW_MODE, cfg->cfg_window_mode, flag);

	/* tmg debug enable */
	DPU_REG_WRITE(hw, DPU_TMG_TMG_DEBUG_EN, 0x3F, flag);
}

static uint8_t dsi_hw_get_te_mode_reg_value(enum dsi_te_mode te_mode) {
	switch (te_mode) {
	case DSI_TE_MODE_0:
	case DSI_TE_MODE_1:
		return 0;
	case DSI_TE_MODE_2:
		return 1;
	case DSI_TE_MODE_3:
		return 2;
	case DSI_TE_MODE_4:
		return 3;
	default:
		return 0;
	}
}

static uint32_t dsi_hw_ddic_vact_det_thre_get(struct dsi_tmg_cfg *cfg)
{
	uint32_t vact_det_thre_min, vact_det_thre_min_1, vact_det_thre_min_2;
	uint32_t vact_det_thre_max,vact_det_thre, tolerance;
	uint32_t hact_fsm, em_period_ns, t_ipi_clk_ns;
	struct dsi_sync_timing *base0;
	enum dsi_pixel_format format;

	if (cfg->vrr_cmd.te_mode == DSI_TE_MODE_1) {
		/* TODO: revise right period for multi TE;
		 * now 1000000 means 1ms period window for check TE;
		 * 1000000000UL / cfg->ipi_clk means T_ipi_clk; */
		vact_det_thre = 1000000 / (1000000000UL / cfg->ipi_clk);
		DSI_DEBUG("vact_det_thre: %d\n", vact_det_thre);
		return vact_det_thre;
	}

	base0 = &cfg->base.base0;
	format = cfg->format;
	if (format == DSI_FMT_DSC || format == DSI_FMT_SPR888 || format == DSI_FMT_SPR101010)
		hact_fsm = DIV_ROUND_UP(base0->hact, 6);
	else
		hact_fsm = base0->hact;

	DSI_DEBUG("hact_fsm: %d, base_vfp: %d\n", hact_fsm, cfg->vrr_cmd.base_vfp);
	vact_det_thre_max = (hact_fsm + base0->hsa + base0->hbp + base0->hfp) / 4;
	DSI_DEBUG("vact_det_thre_max %d\n", vact_det_thre_max);
	vact_det_thre_min_2 = cfg->vrr_cmd.base_vfp * 2 * vact_det_thre_max;
	DSI_DEBUG("vact_det_thre_min_2 %d\n", vact_det_thre_min_2);
	vact_det_thre_max *= (base0->vact / 2);
	DSI_DEBUG("vact_det_thre_max %d\n", vact_det_thre_max);

	if (!cfg->vrr_cmd.ddic_em_en || cfg->vrr_cmd.te_mode != DSI_TE_MODE_4) {
		vact_det_thre_min_1 = vact_det_thre_min_2;
	} else {
		em_period_ns = ((TMG_1S_NS / cfg->fps_update) - T_120HZ_NS) /
				cfg->vrr_cmd.cmd_skip_te_next;
		t_ipi_clk_ns = get_clk_time_ns(cfg->ipi_clk);
		DSI_DEBUG("em_period_ns: %d, t_ipi_clk_ns: %d\n",
				em_period_ns, t_ipi_clk_ns);
		vact_det_thre_min_1 = em_period_ns / t_ipi_clk_ns;
	}
	DSI_DEBUG("vact_det_thre_min_1 %d\n", vact_det_thre_min_1);

	vact_det_thre_min = vact_det_thre_min_1 > vact_det_thre_min_2 ?
			vact_det_thre_min_1 : vact_det_thre_min_2;
	DSI_DEBUG("vact_det_thre_min %d\n", vact_det_thre_min);

	tolerance = vact_det_thre_min_2;
	DSI_DEBUG("tolerance %d\n", tolerance);
	while (vact_det_thre_min + tolerance > vact_det_thre_max && tolerance != 0) {
		tolerance = tolerance >> 1;
		if (vact_det_thre_min > vact_det_thre_max) {
			DSI_WARN("get invalid vact_det_thre_min %d\n",
					vact_det_thre_min);
			break;
		}
	}

	/**
	 * Due to bandwidth limitations, the calculated vact_det_thre_min
	 * may be an unexpected value. Use vact_det_thre_max instead.
	 */
	vact_det_thre = vact_det_thre_min > vact_det_thre_max ?
			vact_det_thre_max : vact_det_thre_min + tolerance;
	DSI_DEBUG("vact_det_thre: %d, vact_det_thre_min1:%d, vact_det_thre_min2: %d, vact_det_thre_max:%d\n",
			vact_det_thre, vact_det_thre_min_1,
			vact_det_thre_min_2, vact_det_thre_max);

	return vact_det_thre;
}

static void dsi_hw_tmg_cmd_mode_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	struct dsi_hw_tmg_hw_cfg_info hw_cfg_info = {0};
	uint32_t t_clk, cmd_wait_data_tout;
	uint8_t flag;
	dpu_tmg_cmd_wt_data_set_t cmd_wr_data_set = {0};
	dpu_tmg_cmd_te_sel_t cmd_te_sel = {0};
	dpu_tmg_cmd_te_det_sel_t cmd_te_det_sel = {0};
	dpu_tmg_ipi_if_cmd_t ipi_if_cmd = {0};
	dpu_tmg_ddic_vact_det_t ddic_vact_det = {0};
	dpu_tmg_ddic_te_tout_t ddic_te_tout = {0};

	flag = cfg->cmdlist_flag;

	t_clk = get_clk_time_ns(cfg->ipi_clk);
	cmd_wait_data_tout = DIV_ROUND_UP(TMG_CMD_WAIT_50MS, t_clk);

	DSI_DEBUG("cmd_wait_data_en:%d, cmd_wait_data_tout: %d\n",
		 cfg->cmd_wait_data_en, cmd_wait_data_tout);

	/* blurred screen function */
	cmd_wr_data_set.reg.cmd_wait_data_en = cfg->cmd_wait_data_en;
	cmd_wr_data_set.reg.cmd_wait_data_tout = cmd_wait_data_tout;
	DPU_REG_WRITE(hw, DPU_TMG_CMD_WT_DATA_SET, cmd_wr_data_set.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_WT_DATA_MIS_TE_HTRE, 0x0, flag);

	/* select te */
	if (cfg->te_sel == TMG_TE_FROM_GPIO) {
		cmd_te_sel.reg.te_src_sel = 0; // ddic te

		ddic_vact_det.reg.ddic_vact_det_en = 1;
		ddic_vact_det.reg.ddic_vact_det_thre =
				dsi_hw_ddic_vact_det_thre_get(cfg);
		// for debug
		if (unlikely(cfg->ddic_vact_det_thre != 0))
			ddic_vact_det.reg.ddic_vact_det_thre = cfg->ddic_vact_det_thre;

	} else if (cfg->te_sel == TMG_TE_FROM_DSI) {
		ipi_if_cmd.reg.ipi_tear_en = 1;

		cmd_te_sel.reg.te_src_sel = 1; // dsi te

		ddic_vact_det.reg.ddic_vact_det_en = 0;
	} else if (cfg->te_sel == TMG_TE_FROM_SW) {
		cmd_te_sel.reg.te_src_sel = 2; // sw te

		ddic_vact_det.reg.ddic_vact_det_en = 0;
	} else if (cfg->te_sel == TMG_TE_NO_DETECT) {
		cmd_te_det_sel.reg.te_det_sel = 1;  // no detect te
	}
	cmd_te_sel.reg.te_mode = dsi_hw_get_te_mode_reg_value(cfg->vrr_cmd.te_mode);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_TE_SEL, cmd_te_sel.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_TE_DET_SEL, cmd_te_det_sel.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_IPI_IF_CMD, ipi_if_cmd.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_DDIC_VACT_DET, ddic_vact_det.val, flag);

	/* te debounce */
	DPU_REG_WRITE(hw, DPU_TMG_DDIC_TE_DEBOUNCE_BYPASS, 1, flag); // bypass

	/* detect te timeout */
	_get_tmg_base_timing_info(hw, cfg, &hw_cfg_info);
	ddic_te_tout.reg.ddic_te_tout_det_en = 1;
	ddic_te_tout.reg.ddic_te_tout_det_thre = hw_cfg_info.vtotal * 3 / 2;  // vtotal * 1.5
	DPU_REG_WRITE(hw, DPU_TMG_DDIC_TE_TOUT, ddic_te_tout.val, flag);

	/* vrr */
	DPU_REG_WRITE(hw, DPU_TMG_VRR_EN_SET, TMG_VRR_DISABLE, flag);

	/* cmd mode select, 0: manual mode, 1: auto mode */
	DPU_REG_WRITE(hw, DPU_TMG_CMD_MODE_SEL, 0, flag);
}

void dsi_hw_tmg_te_det_sel_force_update(struct dpu_hw_blk *hw, enum dsi_tmg_te_source te_sel)
{
	dpu_tmg_cmd_te_sel_t cmd_te_sel = {0};
	dpu_tmg_cmd_te_det_sel_t cmd_te_det_sel = {0};
	dpu_tmg_force_pulse_t force_pulse = {0};

	cmd_te_sel.val = DPU_REG_READ(hw, DPU_TMG_CMD_TE_SEL);
	cmd_te_det_sel.val = DPU_REG_READ(hw, DPU_TMG_CMD_TE_DET_SEL);

	switch (te_sel) {
	case TMG_TE_FROM_GPIO:
		cmd_te_sel.reg.te_src_sel = 0;
		cmd_te_det_sel.reg.te_det_sel = 0;
		break;
	case TMG_TE_FROM_DSI:
		cmd_te_sel.reg.te_src_sel = 1;
		cmd_te_det_sel.reg.te_det_sel = 0;
		break;
	case TMG_TE_FROM_SW:
		cmd_te_sel.reg.te_src_sel = 2;
		cmd_te_det_sel.reg.te_det_sel = 0;
		break;
	case TMG_TE_NO_DETECT:
		cmd_te_det_sel.reg.te_det_sel = 1;
		break;
	default:
		DSI_ERROR("unsupported te_sel %d\n", te_sel);
		return;
	}

	DPU_REG_WRITE(hw, DPU_TMG_CMD_TE_SEL, cmd_te_sel.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_TE_DET_SEL, cmd_te_det_sel.val, DIRECT_WRITE);

	force_pulse.reg.force_update_pulse = 1;
	DPU_REG_WRITE(hw, DPU_TMG_FORCE_PULSE, force_pulse.val, DIRECT_WRITE);

	DSI_INFO("te_sel=%d, te_src_sel=%u, te_det_sel=%u (forced)\n",
			te_sel, cmd_te_sel.reg.te_src_sel, cmd_te_det_sel.reg.te_det_sel);
}

static void dsi_hw_tmg_vg_test(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	struct vg_parms vg;
	uint8_t flag;
	dpu_tmg_auto_test_mode_t auto_test_mode = {0};

	flag = cfg->cmdlist_flag;
	vg = cfg->vg;

	DSI_DEBUG("dsi_hw_tmg_vg_test\n");

	auto_test_mode.val = DPU_REG_READ(hw, DPU_TMG_AUTO_TEST_MODE);
	auto_test_mode.reg.auto_selftest_en = 1;
	auto_test_mode.reg.auto_selftest_src = vg.src;
	auto_test_mode.reg.auto_selftest_mode = vg.pat_sel;
	DPU_REG_WRITE(hw, DPU_TMG_AUTO_TEST_MODE, auto_test_mode.val, flag);

	DPU_REG_WRITE(hw, DPU_TMG_AUTO_TEST_MANU, vg.user_pattern, flag);

	DPU_REG_WRITE(hw, DPU_TMG_AUTO_GEN_RELOAD, 1, flag);
}

static void dsi_hw_tmg_hibernate_cfg(struct dpu_hw_blk *hw,
	struct dsi_tmg_cfg *cfg)
{
	uint8_t flag;
	struct dsi_sync_timing timing = {0};
	struct dsi_hw_tmg_hw_cfg_info hw_cfg_info = {0};
	dpu_tmg_ipi_hibernate_enter_t hbnt_enter = {0};
	dpu_tmg_ipi_hibernate_exit_t hbnt_exit = {0};

	DSI_DEBUG("+\n");

	flag = cfg->cmdlist_flag;

	get_current_base_timing(&timing, cfg);

	hbnt_enter.reg.ipi_hibernate_en = cfg->vrr_vid.hibernate_en;
	/* hibernate enter line num must be configured
	 * within the vact of the display frame */
	hbnt_enter.reg.hibernate_enter_ln_num = timing.vsa + timing.vbp + 1;
	DPU_REG_WRITE(hw, DPU_TMG_IPI_HIBERNATE_ENTER, hbnt_enter.val, flag);

	_get_tmg_base_timing_info(hw, cfg, &hw_cfg_info);
	_get_tmg_cmdlist_cfg_info(hw, cfg, &hw_cfg_info);

	/* hibernate exit line num must equal to CMDLIST_END_LN_NUM */
	hbnt_exit.reg.hibernate_exit_ln_num = hw_cfg_info.cmdlist_ln_end;
	DPU_REG_WRITE(hw, DPU_TMG_IPI_HIBERNATE_EXIT, hbnt_exit.val, flag);

	DSI_DEBUG("-\n");
}

static void dsi_hw_tmg_video_mode_vrr_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	uint8_t flag;

	DSI_DEBUG("+\n");

	flag = cfg->cmdlist_flag;

	DPU_REG_WRITE(hw, DPU_TMG_BASE_FRAME_SEL, cfg->current_base, flag);

	DPU_REG_WRITE(hw, DPU_TMG_VRR_EN_SET, cfg->vrr_en, flag);

	if (cfg->vrr_mode == TMG_VRR_SKIP_FRAME_MODE) {
		DPU_REG_WRITE(hw, DPU_TMG_VID_VRR_SKIP, cfg->vrr_vid.video_skip_frame_num, flag);

		dsi_hw_tmg_hibernate_cfg(hw, cfg);
	}

	DPU_REG_WRITE(hw, DPU_TMG_VID_VRR_ARP_EN, cfg->vrr_vid.video_det_te_en, flag);

	if ((cfg->sbs_en == 1) && (cfg->at_once == 1))
		DSI_ERROR("MIPI dual port does not support at_once exit.\n");
	else if (cfg->at_once == 1)
		DPU_REG_WRITE(hw, DPU_TMG_VRR_AT_ONCE_EN, TMG_ENABLE, DIRECT_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_TMG_VRR_AT_ONCE_EN, TMG_DISABLE, DIRECT_WRITE);

	DSI_DEBUG("-\n");
}

static void dsi_hw_tmg_command_mode_vrr_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	dpu_tmg_cmd_vrr_skip_frame_t skip_frame = {0};
	dpu_tmg_cmd_vrr_skip_em_t  skip_em = {0};
	dpu_tmg_mi_sync_set_t mi_sync = {0};
	dpu_tmg_dimming_cfg0_t dimming_cfg0 = {0};
	dpu_tmg_dimming_cfg1_t dimming_seq = {0};
	int dimming_cfg_offset = 4;
	enum dsi_te_mode te_mode;
	uint8_t flag, te_mode_reg_val;
	uint32_t value, i;

	flag = cfg->cmdlist_flag;

	te_mode_reg_val = dsi_hw_get_te_mode_reg_value(cfg->vrr_cmd.te_mode);
	te_mode = cfg->vrr_cmd.te_mode;

	/* FRAN3A-4389: the ext_vfp must > 0 in te mode 1 */
	if (te_mode == DSI_TE_MODE_1 && !cfg->base.base0.ext_vfp)
		DSI_ERROR("the ext_vfp must > 0 in te mode 1\n");

	/* set current frame base */
	DPU_REG_WRITE(hw, DPU_TMG_BASE_FRAME_SEL, cfg->current_base, flag);

	/* enable */
	DPU_REG_WRITE(hw, DPU_TMG_VRR_EN_SET, cfg->vrr_en, flag);

	/* update te mode */
	value = DPU_REG_READ(hw, DPU_TMG_CMD_TE_SEL);
	value = MERGE_MASK_BITS(value, te_mode_reg_val,
			DPU_TMG_CMD_TE_SEL_TE_MODE_SHIFT,
			DPU_TMG_CMD_TE_SEL_TE_MODE_MASK);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_TE_SEL, value, flag);

	DPU_REG_WRITE(hw, DPU_TMG_VRR_DDIC_EM_SET, cfg->vrr_cmd.ddic_em_en, flag);

	/* skip frame/em */
	if (te_mode == DSI_TE_MODE_1 || te_mode == DSI_TE_MODE_2) {
		skip_frame.reg.cmd_skip_te_num = cfg->vrr_cmd.cmd_skip_te_next;
	} else if (te_mode == DSI_TE_MODE_3 && cfg->vrr_cmd.ddic_em_en) {
		skip_em.reg.cmd_act_skip_em_num = cfg->vrr_cmd.cmd_act_skip_em_num;
		skip_em.reg.cmd_blk_skip_em_num = cfg->vrr_cmd.cmd_blk_skip_em_num;
	} else if (te_mode == DSI_TE_MODE_4) {
		skip_em.reg.cmd_act_skip_em_num = cfg->vrr_cmd.cmd_act_skip_em_num;
		skip_em.reg.cmd_blk_skip_em_num = cfg->vrr_cmd.cmd_blk_skip_em_num;
		skip_frame.reg.cmd_skip_te_num = cfg->vrr_cmd.cmd_skip_te_next;
	}

	if (cfg->vrr_cmd.ddic_em_en) {
		mi_sync.reg.mi_sync_en = cfg->vrr_cmd.mi_sync_en;
		mi_sync.reg.ms_cwu_tout_thre = cfg->vrr_cmd.ms_cwu_tout_thre;
	}

	DPU_REG_WRITE(hw, DPU_TMG_CMD_VRR_SKIP_FRAME, skip_frame.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_VRR_SKIP_EM, skip_em.val, flag);
	DPU_REG_WRITE(hw, DPU_TMG_MI_SYNC_SET, mi_sync.val, flag);

	dimming_cfg0.reg.dimming_en = cfg->vrr_cmd.dimming_en;
	dimming_cfg0.reg.dimming_seq_num = cfg->vrr_cmd.dimming_seq_num;
	DPU_REG_WRITE(hw, DPU_TMG_DIMMING_CFG0, dimming_cfg0.val, flag);

	for (i = 0; i < cfg->vrr_cmd.dimming_seq_num; i+=2) {
		dimming_seq.val = 0;
		dimming_seq.reg.seq0_tout_thre = cfg->vrr_cmd.dimming_tout_thre[i];
		dimming_seq.reg.seq0_repeat_times = cfg->vrr_cmd.dimming_repeat_times[i];
		if (i + 1 < cfg->vrr_cmd.dimming_seq_num) {
			dimming_seq.reg.seq1_tout_thre = cfg->vrr_cmd.dimming_tout_thre[i+1];
			dimming_seq.reg.seq1_repeat_times = cfg->vrr_cmd.dimming_repeat_times[i+1];
		}
		DPU_REG_WRITE(hw, DPU_TMG_DIMMING_CFG1 + (i/2) * dimming_cfg_offset,
				dimming_seq.val, flag);
	}
}

static void _get_tmg_base_timing_info(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;
	uint32_t hact_fsm;

	get_current_base_timing(timing, cfg);

	if (timing->vfp < TMG_MIN_VFP)
		DSI_ERROR("vfp must be >= %d, vfp: %d\n", TMG_MIN_VFP, timing->vfp);

	hw_cfg_info->actual_vact = timing->vact;

	hw_cfg_info->vtotal = timing->vsa + timing->vbp +
			hw_cfg_info->actual_vact + timing->vfp;

	if (cfg->format == DSI_FMT_DSC || cfg->format == DSI_FMT_SPR888 || cfg->format == DSI_FMT_SPR101010)
		hact_fsm = DIV_ROUND_UP(timing->hact, 6);
	else
		hact_fsm = timing->hact;

	hw_cfg_info->htotal = hact_fsm + timing->hbp + timing->hsa + timing->hfp;

	hw_cfg_info->skip_num = get_skip_frame(hw, cfg);

	DSI_DEBUG("skip %d %d, fps %d %d\n",
			hw_cfg_info->skip_num,
			cfg->vrr_cmd.cmd_skip_te_next,
			cfg->fps_base,
			cfg->fps_update);
}

static void _get_cmdlist_cfg_info_in_active(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info,
		uint32_t *cmdlist_ln_end)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;
	uint32_t base_frame_time, cmdlist_pre_time;
	uint32_t line_count;

	base_frame_time = get_frame_time_ns(hw, cfg);
	if (base_frame_time == 0) {
		DSI_WARN("base_frame_time cannot be 0, set to 8.3 ms \n");

		base_frame_time = T_120HZ_NS;
	}

	cmdlist_pre_time = TMG_T_PWUP_THRE_NS + TMG_T_ULPS_EXIT_NS;

	if (cmdlist_pre_time > base_frame_time) {
		DSI_ERROR("cmdlist overflow, pre %d, base %d\n",
				cmdlist_pre_time, base_frame_time);

		cmdlist_pre_time = base_frame_time;
	}

	line_count = get_line_count(hw, cfg, base_frame_time - cmdlist_pre_time);
	/* cfg win must be in vtotal region, if partital update on, vtotal maybe very small */
	if (line_count >= hw_cfg_info->vtotal - timing->vfp - 1)
		line_count = hw_cfg_info->vtotal - timing->vfp - 2;

	*cmdlist_ln_end = line_count;

	DSI_DEBUG("base %d, pre %d, line_count %d, vtotal %d\n",
			base_frame_time,
			cmdlist_pre_time,
			line_count,
			hw_cfg_info->vtotal);
}

static bool _need_enable_frame_power_ctrl(struct dsi_tmg_cfg *cfg,
	struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	if ((hw_cfg_info->skip_num >= 1) && cfg->frame_power_en &&
			(cfg->fps_update <= cfg->frame_power_max_refresh_rate))
		return true;
	else
		return false;
}

static bool need_enable_hw_ulps(struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	if ((hw_cfg_info->skip_num >= 1) && cfg->need_hw_ulps &&
			(cfg->fps_update <= cfg->hw_ulps_max_refresh_rate))
		return true;
	else
		return false;
}

static void _get_tmg_cmdlist_cfg_info(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;
	uint32_t ln_end_long_v1, ln_end_long_v2;
	uint32_t cmdlist_ln_end, cmdlist_ln_start;
	uint32_t v_total;
	uint32_t lm_ln_end;
	uint32_t lm_cycle = 4000;
	uint32_t ppc_core = 2;

	ln_end_long_v1 = hw_cfg_info->vtotal - 100;
	ln_end_long_v2 = hw_cfg_info->vtotal - timing->vfp + 6;

	/* make sure master DSI cfg win smaller then slave DSI */
	if ((cfg->sbs_en == 1) && (hw->blk_id == TMG_BLOCK_0)) {
			if (_need_enable_frame_power_ctrl(cfg, hw_cfg_info)) {
				_get_cmdlist_cfg_info_in_active(hw, cfg, hw_cfg_info,
						&cmdlist_ln_end);
				cmdlist_ln_end--;
			} else {
				cmdlist_ln_end = ((ln_end_long_v1 - 1) >= ln_end_long_v2) ?
						(ln_end_long_v1 - 1) : ln_end_long_v2;
			}

		cmdlist_ln_start = cmdlist_ln_end - 3;
	} else {
		if (_need_enable_frame_power_ctrl(cfg, hw_cfg_info) ||
					need_enable_hw_ulps(cfg, hw_cfg_info)) {
			_get_cmdlist_cfg_info_in_active(hw, cfg, hw_cfg_info,
						&cmdlist_ln_end);
		} else {
			cmdlist_ln_end = (ln_end_long_v1 >= (ln_end_long_v2 + 1)) ?
					ln_end_long_v1 : (ln_end_long_v2 + 1);
		}

		lm_ln_end = (lm_cycle * ppc_core + timing->hact - 1) / timing->hact;
		cmdlist_ln_end = lm_ln_end > cmdlist_ln_end ? lm_ln_end : cmdlist_ln_end;
		cmdlist_ln_start = cmdlist_ln_end - 5;
	}

	DSI_DEBUG("cmdlist v1 %d, v2 %d, start %d, end %d\n",
			ln_end_long_v1,
			ln_end_long_v2,
			cmdlist_ln_start,
			cmdlist_ln_end);

	/* update cmdlist cfg info */
	hw_cfg_info->cmdlist_ln_end = cmdlist_ln_end;
	hw_cfg_info->cmdlist_ln_start = cmdlist_ln_start;

	/* update cfg window info */
	hw_cfg_info->cfg_window_mode = cfg->cfg_window_mode;
	DSI_DEBUG("cfg_window_mode %d\n", hw_cfg_info->cfg_window_mode);
	if (cfg->cfg_window_mode != DSI_CFG_WINDOW_CWU)
		return;

	if (unlikely(cfg->cwu_unit == 0)) {
		DSI_ERROR("cwu_unit must be > 0, set as default 1\n");
		cfg->cwu_unit = 1;
	}
	hw_cfg_info->cwu_unit = cfg->cwu_unit;
	v_total = hw_cfg_info->vtotal;
	hw_cfg_info->cwu_num = v_total / hw_cfg_info->cwu_unit;
	/* set the cwu index */
	hw_cfg_info->cwu_index = hw_cfg_info->cwu_num;
	hw_cfg_info->cwu_rem = v_total % hw_cfg_info->cwu_unit;
	hw_cfg_info->base_cwu_num = cfg->base_cwu_num;

	hw_cfg_info->cwu_base_start_pos = cfg->cwu_unit *
			(cfg->base_cwu_num - 1) +
			hw_cfg_info->cwu_rem;

	hw_cfg_info->cwu_index_start_pos = cfg->cwu_unit *
			(hw_cfg_info->cwu_index - 1) +
			hw_cfg_info->cwu_rem;
}

static void _get_tmg_doze_cfg_info(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;
	uint32_t doze_ln_start, doze_ln_end, doze_dly_fm, doze_pre_fm;
	uint32_t line_count;

	line_count = get_line_count(hw, cfg, TMG_T_DOZE_END_NS);
	doze_ln_start = 2;
	doze_dly_fm = 1;
	doze_pre_fm = 0;

	if (hw_cfg_info->cmdlist_ln_start > line_count) {
		doze_ln_end = hw_cfg_info->cmdlist_ln_start - line_count;
	} else {
		DSI_ERROR("ln_start %d, line_count %d\n", hw_cfg_info->cmdlist_ln_start, line_count);
		doze_ln_end = doze_ln_start + 1;
	}

	if (timing->vfp >= timing->vact) {
		doze_ln_start = timing->vsa + timing->vbp + timing->vact + 2;
		doze_dly_fm = 0;
	}

	if (hw_cfg_info->skip_num >= 1) {
		doze_ln_end -= TMG_AT_ONCE_DEADLINE;
	}

	DSI_DEBUG("doze: ln_start %d ln end %d dly_fm %d, pre_fm %d, line_count %d\n",
			doze_ln_start,
			doze_ln_end,
			doze_dly_fm,
			doze_pre_fm,
			line_count);

	/* update tmg doze cfg info */
	hw_cfg_info->doze_dly_fm = doze_dly_fm;
	hw_cfg_info->doze_pre_fm = doze_pre_fm;
	hw_cfg_info->doze_ln_start = doze_ln_start;
	hw_cfg_info->doze_ln_end = doze_ln_end;
}

static void _get_tmg_power_cfg_info(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	if (_need_enable_frame_power_ctrl(cfg, hw_cfg_info)) {
		hw_cfg_info->pwup_en = 1;
		hw_cfg_info->pwdw_en = 1;
		hw_cfg_info->pwdw_dly_fm = 1;
		hw_cfg_info->pwdw_ln_trig = 1;
		hw_cfg_info->dpu_ctrl_pwup_thre = get_line_count(hw, cfg, TMG_T_PWUP_THRE_NS);
	}

	DSI_DEBUG("pwup_en %d, pwdw_en %d pwdw_dly_fm %d pwdw_ln_trig %d dpu_ctrl_pwup_thre %d\n",
			hw_cfg_info->pwup_en,
			hw_cfg_info->pwdw_en,
			hw_cfg_info->pwdw_dly_fm,
			hw_cfg_info->pwdw_ln_trig,
			hw_cfg_info->dpu_ctrl_pwup_thre);
}

static void _get_tmg_ddr_cfg_info(struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;

	hw_cfg_info->ddr_dvfs_ok_ln_trig = 0xFFFFF;
	/* TODO : how to cfg dvfs */
	hw_cfg_info->ddr_act_dvfs_ln_start = timing->vsa + timing->vbp + TMG_DVFS_LINE_CNT;
	hw_cfg_info->ddr_act_dvfs_ln_end = timing->vsa + timing->vbp +
			hw_cfg_info->actual_vact - TMG_DVFS_LINE_CNT;
}

static void _get_tmg_sof_cfg_info(struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	struct dsi_sync_timing *timing = &hw_cfg_info->timing;
	uint32_t vblk, sof_cfg_ref, sof_cfg_ln_num;

	vblk = timing->vsa + timing->vbp;

	sof_cfg_ref = (vblk >= 80) ? 80 : vblk;

	if (vblk >= 80) {
		sof_cfg_ln_num = 80;
	} else {
		sof_cfg_ref = 80 - vblk;
		sof_cfg_ln_num = ((hw_cfg_info->vtotal - hw_cfg_info->cmdlist_ln_end - 1) < sof_cfg_ref) ?
			(hw_cfg_info->vtotal - hw_cfg_info->cmdlist_ln_end - 1 + vblk) : 80;
	}

	hw_cfg_info->sof_cfg_ln_num = sof_cfg_ln_num;

	DSI_DEBUG("sof_cfg_ln_num %d\n", hw_cfg_info->sof_cfg_ln_num);
}

static void _do_tmg_hw_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg,
		struct dsi_hw_tmg_hw_cfg_info *hw_cfg_info)
{
	dpu_tmg_cwu_unit_t cwu_unit = {0};
	int val = 0;
	// struct dsi_sync_timing *timing = &hw_cfg_info->timing;

	dpu_tmg_ulps_enter_t ulps_enter = {0};
	dpu_tmg_pwdw_rising_t pwdw_rising = {0};
	dpu_tmg_pw_ready_thre_t pw_ready_thre = {0};
	dpu_tmg_auto_cg_set_t auto_cg_set = {0};

	ulps_enter.reg.ulps_en = hw_cfg_info->ulps_en;
	// ulps_enter.reg.ulps_enter_ln_start = 25;
	// ulps_enter.reg.ulps_enter_dly_fm = 1;
	DPU_REG_WRITE(hw, DPU_TMG_ULPS_ENTER, ulps_enter.val, cfg->cmdlist_flag);

	pwdw_rising.reg.part_pw_en = hw_cfg_info->ulps_en;
	// pwdw_rising.reg.part_pwdw_ln_start = 27;
	// pwdw_rising.reg.part_pwdw_dly_fm = 1;
	// pw_ready_thre.reg.pw_ready_thre = 2;
	DPU_REG_WRITE(hw, DPU_TMG_PWDW_RISING, pwdw_rising.val, cfg->cmdlist_flag);
	DPU_REG_WRITE(hw, DPU_TMG_PW_READY_THRE, pw_ready_thre.val, cfg->cmdlist_flag);

	auto_cg_set.val = DPU_REG_READ(hw, DPU_TMG_AUTO_CG_SET);
	auto_cg_set.reg.top_cg_gap_num = 100;
	DPU_REG_WRITE(hw, DPU_TMG_AUTO_CG_SET, auto_cg_set.val, cfg->cmdlist_flag);

#if 0
	// DPU_REG_WRITE(hw, PWUP_EN_OFFSET, hw_cfg_info->pwup_en, cfg->cmdlist_flag);
	// DPU_REG_WRITE(hw, PWDW_EN_OFFSET, hw_cfg_info->pwdw_en, cfg->cmdlist_flag);

	// value = DPU_REG_READ(hw, PWDW_LN_TRIG_OFFSET);
	// value = MERGE_BITS(value, hw_cfg_info->pwdw_dly_fm,
	// 	PWDW_DLY_FM_SHIFT, PWDW_DLY_FM_LENGTH);
	// value = MERGE_BITS(value, hw_cfg_info->pwdw_ln_trig,
	// 	PWDW_LN_TRIG_SHIFT, PWDW_LN_TRIG_LENGTH);
	// DPU_REG_WRITE(hw, PWDW_LN_TRIG_OFFSET, value, cfg->cmdlist_flag);

	// DPU_REG_WRITE(hw, DPU_CTRL_PWUP_THRE_OFFSET, hw_cfg_info->dpu_ctrl_pwup_thre,
	// 		cfg->cmdlist_flag);

	/* PWUP_PRE_EN and PWUP_LN TRIGE keep default value */
#endif

	/* cmdlist setting */
	DPU_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_START,
			hw_cfg_info->cmdlist_ln_start, cfg->cmdlist_flag);
	DPU_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_END,
			hw_cfg_info->cmdlist_ln_end, cfg->cmdlist_flag);
	DPU_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_START, 0, cfg->cmdlist_flag);
	DPU_REG_WRITE(hw, DPU_TMG_NML_CMDLIST_CYCLE_END, 0, cfg->cmdlist_flag);

	/* config window mode, switch cfg window mode dynamically is not supported */
	DPU_REG_WRITE(hw, DPU_TMG_CFG_WINDOW_MODE,
			hw_cfg_info->cfg_window_mode, cfg->cmdlist_flag);
	if (hw_cfg_info->cfg_window_mode == DSI_CFG_WINDOW_CWU) {
		val = MERGE_MASK_BITS(val, hw_cfg_info->cwu_num,
				DPU_TMG_CWU_NUM_INDEX_CWU_NUM_SHIFT,
				DPU_TMG_CWU_NUM_INDEX_CWU_NUM_MASK);
		val = MERGE_MASK_BITS(val, hw_cfg_info->cwu_index,
				DPU_TMG_CWU_NUM_INDEX_CWU_INDEX_SHIFT,
				DPU_TMG_CWU_NUM_INDEX_CWU_INDEX_MASK);
		DPU_REG_WRITE(hw, DPU_TMG_CWU_NUM_INDEX, val, cfg->cmdlist_flag);

		cwu_unit.reg.cwu_unit = hw_cfg_info->cwu_unit;
		cwu_unit.reg.cwu_rem = hw_cfg_info->cwu_rem;
		DPU_REG_WRITE(hw, DPU_TMG_CWU_UNIT, cwu_unit.val,
				cfg->cmdlist_flag);

		DPU_REG_WRITE(hw, DPU_TMG_CWU_BASE_LAST_CWU,
				hw_cfg_info->base_cwu_num,
				cfg->cmdlist_flag);
		DPU_REG_WRITE(hw, DPU_TMG_CWU_INDEX_START_POSITION,
				hw_cfg_info->cwu_index_start_pos,
				cfg->cmdlist_flag);
		DPU_REG_WRITE(hw, DPU_TMG_CWU_BASE_START_POSITION,
				hw_cfg_info->cwu_base_start_pos,
				cfg->cmdlist_flag);
	}


	val = DPU_REG_READ(hw, DPU_TMG_DOZE_RISING);
	val = MERGE_MASK_BITS(val, hw_cfg_info->doze_dly_fm,
			DPU_TMG_DOZE_RISING_DOZE_DLY_FM_SHIFT,
			DPU_TMG_DOZE_RISING_DOZE_DLY_FM_MASK);
	val = MERGE_MASK_BITS(val, hw_cfg_info->doze_ln_start,
			DPU_TMG_DOZE_RISING_DOZE_LN_START_SHIFT,
			DPU_TMG_DOZE_RISING_DOZE_LN_START_MASK);
	DPU_REG_WRITE(hw, DPU_TMG_DOZE_RISING, val, cfg->cmdlist_flag);
	val = DPU_REG_READ(hw, DPU_TMG_DOZE_FALLING);
	val = MERGE_MASK_BITS(val, hw_cfg_info->doze_pre_fm,
			DPU_TMG_DOZE_FALLING_DOZE_PRE_FM_SHIFT,
			DPU_TMG_DOZE_FALLING_DOZE_PRE_FM_MASK);
	val = MERGE_MASK_BITS(val, hw_cfg_info->doze_ln_end,
			DPU_TMG_DOZE_FALLING_DOZE_LN_END_SHIFT,
			DPU_TMG_DOZE_FALLING_DOZE_LN_END_MASK);
	DPU_REG_WRITE(hw, DPU_TMG_DOZE_FALLING, val, cfg->cmdlist_flag);
#if 0
	// value = DPU_REG_READ(hw, DDR_ACT_DVFS_LN_START_OFFSET);
	// value = MERGE_BITS(value, hw_cfg_info->ddr_act_dvfs_ln_end,
	// 	DDR_ACT_DVFS_LN_END_SHIFT, DDR_ACT_DVFS_LN_END_LENGTH);
	// value = MERGE_BITS(value, hw_cfg_info->ddr_act_dvfs_ln_start,
	// 	DDR_ACT_DVFS_LN_START_SHIFT, DDR_ACT_DVFS_LN_START_LENGTH);
	// 	DPU_REG_WRITE(hw, DDR_ACT_DVFS_LN_START_OFFSET, value, cfg->cmdlist_flag);

	// DPU_REG_WRITE(hw, TMG_DSI_DDR_DVFS_OK_LN_TRIG_OFFSET,
	// 	hw_cfg_info->ddr_dvfs_ok_ln_trig, cfg->cmdlist_flag);

	// if (timing->vbp + timing->vsa > hw_cfg_info->sof_cfg_ln_num)
	// 	value = (TMG_SOF_CFG_SELECT_VACT_START << 16) | hw_cfg_info->sof_cfg_ln_num;
	// else
	// 	value = (TMG_SOF_CFG_SELECT_VSYNC_RISING << 16) |
	// 			(hw_cfg_info->sof_cfg_ln_num - timing->vbp - timing->vsa);

	// DPU_REG_WRITE(hw, TMG_DSI_SOF_CFG_LN_NUM_OFFSET, value, cfg->cmdlist_flag);
#endif
}

static void dsi_hw_tmg_cmdlist_cfg(struct dpu_hw_blk *hw,
		struct dsi_tmg_cfg *cfg)
{
	struct dsi_hw_tmg_hw_cfg_info hw_cfg_info = {0};

	_get_tmg_base_timing_info(hw, cfg, &hw_cfg_info);

	_get_tmg_cmdlist_cfg_info(hw, cfg, &hw_cfg_info);

	_get_tmg_doze_cfg_info(hw, cfg, &hw_cfg_info);

	_get_tmg_power_cfg_info(hw, cfg, &hw_cfg_info);

	_get_tmg_ddr_cfg_info(cfg, &hw_cfg_info);

	_get_tmg_sof_cfg_info(cfg, &hw_cfg_info);

	_do_tmg_hw_cfg(hw, cfg, &hw_cfg_info);
}

void dsi_hw_tmg_reset(struct dpu_hw_blk *hw)
{
	DSI_DEBUG("dsi_hw_tmg_reset\n");
}

void dsi_hw_tmg_enable(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_TMG_TMG_ENABLE, TMG_ENABLE, DIRECT_WRITE);
}

void dsi_hw_tmg_disable(struct dpu_hw_blk *hw)
{
	DPU_REG_WRITE(hw, DPU_TMG_DOZE_RISING, TMG_DOZE_DISABLE, DIRECT_WRITE);

	DPU_REG_WRITE(hw, DPU_TMG_TMG_ENABLE, TMG_DISABLE, DIRECT_WRITE);
}

void dsi_hw_tmg_doze_enable(struct dpu_hw_blk *hw)
{
	dpu_tmg_doze_rising_t doze_rising = {0};

	doze_rising.val = DPU_REG_READ(hw, DPU_TMG_DOZE_RISING);
	doze_rising.reg.doze_enter_en = TMG_DOZE_ENABLE;
	DPU_REG_WRITE(hw, DPU_TMG_DOZE_RISING, doze_rising.val, DIRECT_WRITE);
}

int dsi_hw_tmg_ulps_entry(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
#if 0
	uint32_t ulps_ln_enter, ulps_dly_fm, ulps_pre_fm, ulps_ln_exit;
	struct dsi_sync_timing timing = {0};
	uint32_t hibernate_en;
	uint32_t value;
	uint8_t flag;

	flag = cfg->cmdlist_flag;

	get_current_base_timing(&timing, cfg);

	if (cfg->partial_en)
		timing.vact = cfg->partial.height;

	if (cfg->tmg_mode == DSI_VIDEO_MODE)
	{
		if (cfg->vrr_mode == TMG_VRR_SKIP_FRAME_MODE) {
			hibernate_en = 1;
			ulps_dly_fm = 0;
			ulps_pre_fm = 0;
			ulps_ln_enter = timing.vsa + timing.vbp + 1;
			ulps_ln_exit = timing.vsa + timing.vbp +
				timing.vact + timing.vfp - 2;
		} else {
			hibernate_en = 0;
			ulps_dly_fm = 0;
			ulps_pre_fm = 0;
			ulps_ln_enter = 0;
			ulps_ln_exit = 0;
			DSI_ERROR("video vrr is nont supported ulps\n");
		}
	} else {
		hibernate_en = 0;
		ulps_pre_fm = 0;
		ulps_ln_enter = 1;
		ulps_ln_exit = timing.vsa + timing.vbp + timing.vact +
			timing.vfp - 2;
		/* TODO: other vrr mode how to cfg?/ */
		if (cfg->vrr_mode == TMG_VRR_SKIP_FRAME_MODE)
			ulps_dly_fm = 1;
		else
			ulps_dly_fm = 0;
	}

	/* hibernate en: video mode enter ulps */
	if (cfg->tmg_mode == DSI_VIDEO_MODE)
		DPU_BIT_WRITE(hw, IPI_SHUTD_EN_OFFSET, 1,
			IPI_HIBERNATE_EN_SHIFT, IPI_HIBERNATE_EN_LENGTH, flag);

	/* ulps irq : 0- off, 1-on */
	DPU_BIT_WRITE(hw, CMD_ULPS_EN_OFFSET, 0,
		CMD_ULPS_EN_SHIFT, CMD_ULPS_EN_LENGTH, flag);

	value = DPU_REG_READ(hw, ULPS_LN_ENTER_OFFSET);

	value = MERGE_BITS(value, ulps_ln_enter,
		ULPS_LN_ENTER_SHIFT, ULPS_LN_ENTER_LENGTH);
	value = MERGE_BITS(value, ulps_dly_fm,
		ULPS_DLY_FM_SHIFT, ULPS_DLY_FM_LENGTH);
	DPU_REG_WRITE(hw, ULPS_LN_ENTER_OFFSET, value, flag);

	value = DPU_REG_READ(hw, ULPS_LN_EXIT_OFFSET);

	value = MERGE_BITS(value, ulps_ln_exit,
		ULPS_LN_EXIT_SHIFT, ULPS_LN_EXIT_LENGTH);
	value = MERGE_BITS(value, ulps_pre_fm,
		ULPS_PRE_FM_SHIFT, ULPS_PRE_FM_LENGTH);
	DPU_REG_WRITE(hw, ULPS_LN_EXIT_OFFSET, value, flag);
#endif
	return 0;
}

int dsi_hw_tmg_ulps_exit(struct dpu_hw_blk *hw, uint8_t flag)
{
#if 0
	/* hibernate en: video mode enter ulps */
	DPU_BIT_WRITE(hw, IPI_SHUTD_EN_OFFSET, 0,
		IPI_HIBERNATE_EN_SHIFT, IPI_HIBERNATE_EN_LENGTH, flag);

	/* ulps irq : 0- off, 1-on */
	DPU_BIT_WRITE(hw, CMD_ULPS_EN_OFFSET, 0,
		CMD_ULPS_EN_SHIFT, CMD_ULPS_EN_LENGTH, flag);
#endif
	return 0;
}

void dsi_hw_tmg_partial_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	enum dsi_pixel_format format;
	uint32_t hact_fsm_par;
	uint32_t value;
	uint8_t flag;

	flag = cfg->cmdlist_flag;
	format = cfg->format;

	if (!cfg->partial_en) {
		DPU_REG_WRITE(hw, DPU_TMG_CMD_PART_UPDATE_V, 0, flag);
		return;
	}

	if (format == DSI_FMT_DSC || format == DSI_FMT_SPR888 || format == DSI_FMT_SPR101010)
		hact_fsm_par = DIV_ROUND_UP(cfg->partial.width, 6);
	else
		hact_fsm_par = cfg->partial.width;

	DPU_REG_WRITE(hw, DPU_TMG_CMD_PART_UPDATE_H, cfg->partial.width, flag);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_PART_UPDATE_H_FSM, hact_fsm_par, flag);

	value = 0;
	value = MERGE_MASK_BITS(value, 1,
			DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_SHIFT,
			DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_MASK);
	value = MERGE_MASK_BITS(value,  cfg->partial.height,
			DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_SHIFT,
			DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_MASK);
	DPU_REG_WRITE(hw, DPU_TMG_CMD_PART_UPDATE_V, value, flag);
}

static uint64_t gray_to_bcd(uint64_t gray)
{
	/* binary-code decimal */
	uint64_t bcd;
	uint8_t size = 63;
	uint8_t i = 0;

	bcd = BIT(63) & gray;

	for (i = size; i > 0; i --)
		bcd |= (((bcd >> i) & 0x01) ^ ((gray >> (i - 1)) & 0x01)) << (i - 1);

	return bcd;
}

uint64_t dsi_hw_tmg_timestamp_get(struct dpu_hw_blk *hw)
{
	uint64_t val1, val2, gray;

	val1 = DPU_REG_READ_NO_LOG(hw, DPU_TMG_TIMSTAMP_HIGH);
	val2 = DPU_REG_READ_NO_LOG(hw, DPU_TMG_TIMSTAMP_LOW);

	gray = (val1 << 32) | val2;

	return gray_to_bcd(gray) * T_VSYNC_TIMESTAMP_CLK / 100;
}

void dsi_hw_tmg_obuf_perf_stat_config(struct dpu_hw_blk *hw, struct obuf_parms *cfg)
{
	dpu_obuf_obuf_perf_stat_cfg_t stat_cfg = {0};

	stat_cfg.val = DPU_REG_READ(hw, DPU_OBUF_OBUF_PERF_STAT_CFG);
	if (cfg->stat_sel0 > -1)
		stat_cfg.reg.cfg_obuf_stat_sel0 = cfg->stat_sel0;
	if (cfg->stat_sel1 > -1)
		stat_cfg.reg.cfg_obuf_stat_sel1 = cfg->stat_sel1;
	if (cfg->cnt_max0 > 0)
		stat_cfg.reg.cfg_obufcnt_max0 = cfg->cnt_max0;
	if (cfg->cnt_max1 > 0)
		stat_cfg.reg.cfg_obufcnt_max1 = cfg->cnt_max1;
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF_PERF_STAT_CFG, stat_cfg.val, DIRECT_WRITE);
}

void dsi_hw_tmg_obufen_config(struct dpu_hw_blk *hw, struct obuf_parms *cfg)
{
	uint32_t obufen;

	dpu_obuf_obuf0_en_t obuf0_en = {0};
	dpu_obuf_obuf1_en_t obuf1_en = {0};

	obufen = cfg->obufen;

	if (cfg->split_en) {
		obuf0_en.reg.obuf0_sbs_sel = 1;
	}

	DSI_DEBUG("obuf id %u, enable %u, obufen 0x%x\n", cfg->obuf_id, cfg->core_fm_timing_en, obufen);
	if (cfg->obuf_id == DSI_TMG_OBUF0) {
		if (cfg->core_fm_timing_en) {
			obuf0_en.reg.obuf0_en = 1;
			obuf0_en.reg.obuf0_mem0_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF0_EN_OBUF0_MEM0_EN_SHIFT);
			obuf0_en.reg.obuf0_mem1_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF0_EN_OBUF0_MEM1_EN_SHIFT);
			obuf0_en.reg.obuf0_mem2_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF0_EN_OBUF0_MEM2_EN_SHIFT);
			obuf0_en.reg.obuf0_mem3_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF0_EN_OBUF0_MEM3_EN_SHIFT);
		}

		DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_EN, obuf0_en.val, DIRECT_WRITE);
	} else if (cfg->obuf_id == DSI_TMG_OBUF1) {
		if (cfg->core_fm_timing_en) {
			obuf1_en.reg.obuf1_en = 1;
			obuf1_en.reg.obuf1_mem4_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF1_EN_OBUF1_MEM4_EN_SHIFT);
			obuf1_en.reg.obuf1_mem5_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF1_EN_OBUF1_MEM5_EN_SHIFT);
			obuf1_en.reg.obuf1_mem6_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF1_EN_OBUF1_MEM6_EN_SHIFT);
			obuf1_en.reg.obuf1_mem7_en = GET_BIT_VAL(obufen, DPU_OBUF_OBUF1_EN_OBUF1_MEM7_EN_SHIFT);
		}

		DPU_REG_WRITE(hw, DPU_OBUF_OBUF1_EN, obuf1_en.val, DIRECT_WRITE);
	} else {
		DSI_ERROR("invalid obuf blk index\n");
	}
}

void dsi_hw_tmg_obuf_level_config(struct dpu_hw_blk *hw, struct obuf_parms *obuf)
{
	uint32_t obuf_id;
	dpu_obuf_obuf0_urgent_en_t urgent_en = {0};
	dpu_obuf_obuf0_qos_lvl_cfg0_t lvl_cfg0 = {0};
	dpu_obuf_obuf0_qos_lvl_cfg1_t lvl_cfg1 = {0};
	dpu_obuf_obuf0_urgent_lvl_cfg_t urgent_lvl = {0};
	dpu_obuf_obuf0_ddr_dfc_lvl_cfg_t ddr_dfc_lvl = {0};
	dpu_obuf_obuf0_dpu_dvfs_lvl_cfg_t dpu_dvfs_lvl = {0};

	obuf_id = obuf->obuf_id;

	urgent_en.val = obuf->core_urgent_vld_en_buf;
	lvl_cfg0.reg.obuf0_qos_lvl_thre0 = obuf->core_obuf_lvl_thre_buf0;
	lvl_cfg0.reg.obuf0_qos_lvl_thre1 = obuf->core_obuf_lvl_thre_buf1;
	lvl_cfg1.reg.obuf0_qos_lvl_thre2 = obuf->core_obuf_lvl_thre_buf2;
	lvl_cfg1.reg.obuf0_qos_lvl_th = obuf->core_obuf_th_buf;
	urgent_lvl.reg.obuf0_dpu_urgent_l_thre = obuf->core_urgent_l_thre_buf;
	urgent_lvl.reg.obuf0_dpu_urgent_h_thre = obuf->core_urgent_h_thre_buf;
	ddr_dfc_lvl.reg.obuf0_ddr_dfc_l_thre = obuf->core_dfc_l_thre_buf;
	ddr_dfc_lvl.reg.obuf0_ddr_dfc_h_thre = obuf->core_dfc_h_thre_buf;
	dpu_dvfs_lvl.reg.obuf0_dpu_dvfs_l_thre = obuf->core_dpu_dvfs_l_thre_buf;
	dpu_dvfs_lvl.reg.obuf0_dpu_dvfs_h_thre = obuf->core_dpu_dvfs_h_thre_buf;

	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_URGENT_EN + obuf_id * 0x40, urgent_en.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_QOS_LVL_CFG0 + obuf_id * 0x40, lvl_cfg0.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_QOS_LVL_CFG1 + obuf_id * 0x40, lvl_cfg1.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_URGENT_LVL_CFG + obuf_id * 0x40, urgent_lvl.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG + obuf_id * 0x40, ddr_dfc_lvl.val, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG + obuf_id * 0x40, dpu_dvfs_lvl.val, DIRECT_WRITE);

}

void dsi_hw_tmg_init(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	DSI_DEBUG("dsi_hw_tmg_init, vg:%d\n", cfg->vg_en);

	cfg->partial_en = 0;

	if ((cfg->cmdlist_flag != CMDLIST_WRITE) &&
		(cfg->cmdlist_flag != DIRECT_WRITE)) {
		DSI_ERROR("cmdlist flag error, %d\n", cfg->cmdlist_flag);
		return;
	}

	DSI_DEBUG("fps, base:%d, update:%d\n", cfg->fps_base, cfg->fps_update);
	DSI_DEBUG("h:%d, v:%d\n", cfg->base.base0.hact, cfg->base.base0.vact);

	dsi_hw_tmg_partial_update(hw, cfg);

	/* cmd mode static config */
	if (cfg->tmg_mode == DSI_CMD_MODE)
		dsi_hw_tmg_cmd_mode_cfg(hw, cfg);

	dsi_hw_tmg_timing_update(hw, cfg);

	dsi_hw_tmg_static_cfg(hw, cfg);

	if (cfg->tmg_mode == DSI_VIDEO_MODE)
		dsi_hw_tmg_video_mode_vrr_cfg(hw, cfg);
	else if (cfg->tmg_mode == DSI_CMD_MODE)
		dsi_hw_tmg_command_mode_vrr_cfg(hw, cfg);
	else
		DSI_ERROR("Unsupported mode: %d\n", cfg->tmg_mode);

	dsi_hw_tmg_cmdlist_cfg(hw, cfg);

	dsi_hw_tmg_deep_lp11_init(hw, cfg);
}

void dsi_hw_tmg_frame_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	if ((cfg->cmdlist_flag != CMDLIST_WRITE) &&
		(cfg->cmdlist_flag != DIRECT_WRITE)) {
		DSI_ERROR("cmdlist flag error, %d\n", cfg->cmdlist_flag);
		return;
	}

	dsi_hw_tmg_timing_update(hw, cfg);

	dsi_hw_tmg_partial_update(hw, cfg);

	if (cfg->tmg_mode == DSI_VIDEO_MODE)
		dsi_hw_tmg_video_mode_vrr_cfg(hw, cfg);
	else
		dsi_hw_tmg_command_mode_vrr_cfg(hw, cfg);

	dsi_hw_tmg_cmdlist_cfg(hw, cfg);

	dsi_hw_tmg_deep_lp11_init(hw, cfg);

	if (cfg->vg_en)
		dsi_hw_tmg_vg_test(hw, cfg);
}

void dsi_hw_tmg_dyn_freq_update(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	DPU_REG_WRITE(hw, DPU_TMG_HFP_0, cfg->base.base0.hfp, DIRECT_WRITE);
}

static void dsi_hw_tmg_shadow_read_ctrl(struct dpu_hw_blk *hw, bool enable)
{
	dpu_tmg_reload_en_ns_t reload_en_ns = {0};
	reload_en_ns.val = DPU_REG_READ(hw, DPU_TMG_RELOAD_EN_NS);
	reload_en_ns.reg.shadow_read_en = enable;
	DPU_REG_WRITE(hw, DPU_TMG_RELOAD_EN_NS, reload_en_ns.val, DIRECT_WRITE);
	DSI_INFO("shadow read %s\n", enable ? "enable >>>>" : "disable <<<<");
}

bool dsi_hw_tmg_debug_v_status_error(struct dpu_hw_blk *hw)
{
	uint32_t tmg_dbg_v0, tmg_dbg_h0, tmg_dbg_v1, tmg_dbg_h1;
	uint32_t val;
	uint32_t bit_len = 4;

	tmg_dbg_v0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_V);
	tmg_dbg_h0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_H);
	usleep_range(2000, 2000);
	tmg_dbg_v1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_V);
	tmg_dbg_h1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_H);
	if (tmg_dbg_v0 == tmg_dbg_v1 && tmg_dbg_h0 == tmg_dbg_h1)
		DSI_INFO("tmg_debug_v 0x%x, h 0x%x\n", tmg_dbg_v0, tmg_dbg_h0);
	else
		DSI_INFO("tmg_debug_v 0x%x, h 0x%x -> v 0x%x, h 0x%x\n",
				tmg_dbg_v0, tmg_dbg_h0, tmg_dbg_v1, tmg_dbg_h1);

	val = GET_BITS_VAL(tmg_dbg_v0, DPU_TMG_TMG_DEBUG_V_FSM_DEBUG_SHIFT, bit_len);
	if ((val == 0x1) || (val == 0x2))
		return true;
	else
		return false;
}

uint32_t dsi_hw_tmg_status_dump(struct dpu_hw_blk *hw)
{
	uint32_t value, crc_val0, crc_val1, sbs_crc_val0, sbs_crc_val1;
	uint32_t tmg_dbg_v0, tmg_dbg_h0, tmg_dbg_v1, tmg_dbg_h1;
	uint32_t misync_set, dbg_misync0, dbg_misync1;
	uint32_t height, width;
	uint32_t vrr_en_set, vrr_skip_frame, vrr_skip;
	uint32_t cmdlist_start, cmdlist_end, cmdlist_cycle_start, cmdlist_cycle_end;
	uint32_t cwu_base_last_cwu, cwu_index_start_pos, cwu_base_start_pos;
	uint32_t tmg_debug_work_en, tmg_debug_unflow, tmg_debug_ipi_if, tmg_debug_ip, tmg_debug_lp;
	uint32_t tmg_debug_te_defit, tmg_debug_wait_data, tmg_debug_ipi_ctrl;
	uint32_t te_sel_val, te_det_sel_val;
	dpu_tmg_cwu_num_index_t cwu_num_index = {0};
	dpu_tmg_cwu_unit_t cwu_unit = {0};

	/* tmg cfg dump */
	width = DPU_REG_READ(hw, DPU_TMG_H_RESOLUTION);
	height = DPU_REG_READ(hw, DPU_TMG_V_RESOLUTION);
	DSI_INFO("tmg frame timing width x height: %d x %d\n", width, height);

	value = DPU_REG_READ(hw, DPU_TMG_CMD_WT_DATA_SET);
	DSI_INFO("cmd_wait_data_en: %s, tout 0x%x\n",
			(value & DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_EN_MASK) ? "enable" : "disable",
			value >> DPU_TMG_CMD_WT_DATA_SET_CMD_WAIT_DATA_TOUT_SHIFT);

	width = DPU_REG_READ(hw, DPU_TMG_CMD_PART_UPDATE_H);
	height = DPU_REG_READ(hw, DPU_TMG_CMD_PART_UPDATE_V);
	DSI_INFO("partial update: %s, w x h: %d x %d\n",
			(height & DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_MASK) ? "enable" : "disable",
			width,
			height >> DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_SHIFT);

	misync_set = DPU_REG_READ(hw, DPU_TMG_MI_SYNC_SET);
	vrr_en_set = DPU_REG_READ(hw, DPU_TMG_VRR_EN_SET);
	vrr_skip_frame = DPU_REG_READ(hw, DPU_TMG_CMD_VRR_SKIP_FRAME);
	vrr_skip = DPU_REG_READ(hw, DPU_TMG_VID_VRR_SKIP);
	DSI_INFO("vrr_en: %s, skip_frame: cmd %d, video %d, "
			"mi-sync: %s, thre 0x%x\n",
			vrr_en_set ? "enable" : "disable",
			vrr_skip_frame,
			vrr_skip,
			(misync_set & DPU_TMG_MI_SYNC_SET_MI_SYNC_EN_MASK) ? "enable" : "disable",
			misync_set >> DPU_TMG_MI_SYNC_SET_MS_CWU_TOUT_THRE_SHIFT);

	if (DPU_REG_READ(hw, DPU_TMG_CFG_WINDOW_MODE) == DSI_CFG_WINDOW_NORMAL) {
		cmdlist_start = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_START);
		cmdlist_end = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_END);
		cmdlist_cycle_start = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_CYCLE_START);
		cmdlist_cycle_end = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_CYCLE_END);

		DSI_INFO("normal cmdlist ln_start %d, ln_end %d, cycle_start %d, cycle_end %d\n",
				cmdlist_start, cmdlist_end, cmdlist_cycle_start, cmdlist_cycle_end);
	} else {
		cwu_num_index.val = DPU_REG_READ(hw, DPU_TMG_CWU_NUM_INDEX);
		cwu_unit.val = DPU_REG_READ(hw, DPU_TMG_CWU_UNIT);
		cwu_base_last_cwu = DPU_REG_READ(hw, DPU_TMG_CWU_BASE_LAST_CWU);
		cwu_index_start_pos = DPU_REG_READ(hw, DPU_TMG_CWU_INDEX_START_POSITION);
		cwu_base_start_pos = DPU_REG_READ(hw, DPU_TMG_CWU_BASE_START_POSITION);
		DSI_INFO("cwu num %d, idx %d, unit %d, rem %d, base_last_cwu %d, "
				"idx_start_pos %d, base_start_pos %d\n",
				cwu_num_index.reg.cwu_num,
				cwu_num_index.reg.cwu_index,
				cwu_unit.reg.cwu_unit,
				cwu_unit.reg.cwu_rem,
				cwu_base_last_cwu,
				cwu_index_start_pos,
				cwu_base_start_pos);
	}

	te_sel_val = DPU_REG_READ(hw, DPU_TMG_CMD_TE_SEL);
	te_det_sel_val = DPU_REG_READ(hw, DPU_TMG_CMD_TE_DET_SEL);
	value = DPU_REG_READ(hw, DPU_TMG_DDIC_VACT_DET);
	DSI_INFO("te_sel: %d, te_det_sel: %d, ddic_vact_det: %s, thre %d\n",
			te_sel_val, te_det_sel_val,
			(value & DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_EN_MASK) ? "enable" : "disable",
			value >> DPU_TMG_DDIC_VACT_DET_DDIC_VACT_DET_THRE_SHIFT);

	dsi_hw_tmg_shadow_read_ctrl(hw, true);

	width = DPU_REG_READ(hw, DPU_TMG_CMD_PART_UPDATE_H);
	height = DPU_REG_READ(hw, DPU_TMG_CMD_PART_UPDATE_V);
	DSI_INFO("partial update: %s, w x h: %d x %d\n",
			(height & DPU_TMG_CMD_PART_UPDATE_V_PARTIAL_MODE_EN_MASK) ? "enable" : "disable",
			width,
			height >> DPU_TMG_CMD_PART_UPDATE_V_VACT_PAR_SHIFT);

	misync_set = DPU_REG_READ(hw, DPU_TMG_MI_SYNC_SET);
	vrr_en_set = DPU_REG_READ(hw, DPU_TMG_VRR_EN_SET);
	vrr_skip_frame = DPU_REG_READ(hw, DPU_TMG_CMD_VRR_SKIP_FRAME);
	vrr_skip = DPU_REG_READ(hw, DPU_TMG_VID_VRR_SKIP);
	DSI_INFO("vrr_en: %s, skip_frame: cmd %d, video %d, "
			"mi-sync: %s, thre 0x%x\n",
			vrr_en_set ? "enable" : "disable",
			vrr_skip_frame,
			vrr_skip,
			(misync_set & DPU_TMG_MI_SYNC_SET_MI_SYNC_EN_MASK) ? "enable" : "disable",
			misync_set >> DPU_TMG_MI_SYNC_SET_MS_CWU_TOUT_THRE_SHIFT);

	if (DPU_REG_READ(hw, DPU_TMG_CFG_WINDOW_MODE) == DSI_CFG_WINDOW_NORMAL) {
		cmdlist_start = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_START);
		cmdlist_end = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_END);
		cmdlist_cycle_start = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_CYCLE_START);
		cmdlist_cycle_end = DPU_REG_READ(hw, DPU_TMG_NML_CMDLIST_CYCLE_END);
		DSI_INFO("normal cmdlist ln_start %d, ln_end %d, cycle_start %d, cycle_end %d\n",
				cmdlist_start, cmdlist_end, cmdlist_cycle_start, cmdlist_cycle_end);
	} else {
		cwu_num_index.val = DPU_REG_READ(hw, DPU_TMG_CWU_NUM_INDEX);
		cwu_unit.val = DPU_REG_READ(hw, DPU_TMG_CWU_UNIT);
		cwu_base_last_cwu = DPU_REG_READ(hw, DPU_TMG_CWU_BASE_LAST_CWU);
		cwu_index_start_pos = DPU_REG_READ(hw, DPU_TMG_CWU_INDEX_START_POSITION);
		cwu_base_start_pos = DPU_REG_READ(hw, DPU_TMG_CWU_BASE_START_POSITION);
		DSI_INFO("cwu num %d, idx %d, unit %d, rem %d, base_last_cwu %d, "
				"idx_start_pos %d, base_start_pos %d\n",
				cwu_num_index.reg.cwu_num,
				cwu_num_index.reg.cwu_index,
				cwu_unit.reg.cwu_unit,
				cwu_unit.reg.cwu_rem,
				cwu_base_last_cwu,
				cwu_index_start_pos,
				cwu_base_start_pos);
	}

	dsi_hw_tmg_shadow_read_ctrl(hw, false);

	/* tmg debug status dump */
	crc_val0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC01);
	crc_val1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC23);
	sbs_crc_val0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC01_SBS);
	sbs_crc_val1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC23_SBS);
	// DSI_INFO("tmg_debug_crc01 0x%x, crc23 0x%x, sbs_crc01 0x%x, crc23 0x%x\n",
	// 		crc_val0, crc_val1, sbs_crc_val0, sbs_crc_val1);

	tmg_debug_work_en = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_WORK_EN);
	tmg_debug_unflow = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_UNDERFLOW);
	tmg_debug_ipi_if = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_IPI_IF);
	tmg_debug_ip = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_IP);
	tmg_debug_lp = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_LP);
	tmg_debug_te_defit = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_TE_DEFIT);
	tmg_debug_wait_data = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_WAIT_DATA);
	tmg_debug_ipi_ctrl = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_IPI_CTRL);

	DSI_INFO("tmg_debug_work_en 0x%x, underflow 0x%x, ipi_if 0x%x, ipi 0x%x, "
			"lp 0x%x, te_defit 0x%x, wait_data 0x%x, ipi_ctrl 0x%x\n",
			tmg_debug_work_en, tmg_debug_unflow, tmg_debug_ipi_if,
			tmg_debug_ip, tmg_debug_lp, tmg_debug_te_defit,
			tmg_debug_wait_data, tmg_debug_ipi_ctrl);

	tmg_dbg_v0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_V);
	tmg_dbg_h0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_H);
	usleep_range(2000, 2000);
	tmg_dbg_v1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_V);
	tmg_dbg_h1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_H);
	if (tmg_dbg_v0 == tmg_dbg_v1 && tmg_dbg_h0 == tmg_dbg_h1)
		DSI_INFO("tmg_debug_v 0x%x, h 0x%x\n", tmg_dbg_v0, tmg_dbg_h0);
	else
		DSI_INFO("tmg_debug_v 0x%x, h 0x%x -> v 0x%x, h 0x%x\n",
				tmg_dbg_v0, tmg_dbg_h0, tmg_dbg_v1, tmg_dbg_h1);

	dbg_misync0 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_MI_SYNC);
	usleep_range(2000, 2000);
	dbg_misync1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_MI_SYNC);
	if (dbg_misync0 == dbg_misync1)
		DSI_INFO("tmg_debug_mi_sync 0x%x\n", dbg_misync0);
	else
		DSI_INFO("tmg_debug_mi_sync 0x%x -> 0x%x\n", dbg_misync0, dbg_misync1);

	value = crc_val0 ^ crc_val1;
	return value;
}

void dsi_hw_obuf_status_dump(struct dpu_hw_blk *hw)
{
	uint32_t obuf0_en, obuf1_en, obuf2_en;
	uint32_t obuf0_status, obuf1_status, obuf2_status;
	uint32_t obuf_dbg_irq0, obuf_dbg_irq1;

	obuf0_en = DPU_REG_READ(hw, DPU_OBUF_OBUF0_EN);
	obuf1_en = DPU_REG_READ(hw, DPU_OBUF_OBUF1_EN);
	obuf2_en = DPU_REG_READ(hw, DPU_OBUF_OBUF2_EN);

	obuf0_status = DPU_REG_READ(hw, DPU_OBUF_OBUF0_EMPTY_FULL_ST);
	obuf1_status = DPU_REG_READ(hw, DPU_OBUF_OBUF1_EMPTY_FULL_ST);
	obuf2_status = DPU_REG_READ(hw, DPU_OBUF_OBUF2_EMPTY_FULL_ST);

	obuf_dbg_irq0 = DPU_REG_READ(hw, DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW, obuf_dbg_irq0, DIRECT_WRITE);
	obuf_dbg_irq1 = DPU_REG_READ(hw, DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW);
	DPU_REG_WRITE(hw, DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW, obuf_dbg_irq1, DIRECT_WRITE);

	DSI_INFO("obuf_en: 0 0x%x, 1 0x%x, 2 0x%x, "
			"obuf_status: 0 0x%x, 1 0x%x, 2 0x%x, "
			"obuf_dbg_irq: 0 0x%x, 1 0x%x\n",
			obuf0_en, obuf1_en, obuf2_en,
			obuf0_status, obuf1_status, obuf2_status,
			obuf_dbg_irq0, obuf_dbg_irq1);
}

void dsi_hw_tmg_suspend_set(struct dpu_hw_blk *hw, uint8_t enable)
{
	dpu_tmg_suspend_en_t suspend_en = {0};

	suspend_en.reg.suspend_en = enable;
	DPU_REG_WRITE(hw, DPU_TMG_SUSPEND_EN, suspend_en.val, DIRECT_WRITE);
}

uint32_t dsi_hw_tmg_ipi_hsync_get(struct dpu_hw_blk *hw)
{
	uint32_t value;

	value = DPU_REG_READ(hw, DPU_TMG_HSYNC_MASK_START);

	return value;
}

void dsi_hw_tmg_ipi_hsync_set(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg)
{
	dpu_tmg_hsync_mask_num_t hsync_mask_num = {0};

	hsync_mask_num.reg.ipi_hsync_mask_num = cfg->ipi_hs_mask.mask_num;

	DPU_REG_WRITE(hw, DPU_TMG_HSYNC_MASK_NUM, hsync_mask_num.val, DIRECT_WRITE);
}

void dsi_hw_tmg_crc_enable(struct dpu_hw_blk *hw) {
	DPU_REG_WRITE(hw, DPU_TMG_TMG_DEBUG_CRC_SET,
		DPU_TMG_TMG_DEBUG_CRC_SET_VAL, DIRECT_WRITE);
}

void dsi_hw_tmg_crc_get(struct dpu_hw_blk *hw, struct dsi_tmg_crc *out) {
	out->val1 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC01);
	out->val2 = DPU_REG_READ(hw, DPU_TMG_TMG_DEBUG_CRC23);
}
