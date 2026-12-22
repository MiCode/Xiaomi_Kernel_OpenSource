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
#include "dpu_hw_outctrl_pre_cmps_special_ops.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

#define DPU_OUTCTRL_PRE0_CMPS0_OFFSET 0x804200
void dpu_hw_outctrl_obuf0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf0_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	/* obuf0_sel bitX decide pq0 will trans to which obufX */
	if (cfg->debug_ctrl.crossbar_en) {
		obuf_crossbar.reg.obuf0_sel = BIT(cfg->port0_sel);
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR, obuf_crossbar.val, flag);
}

void dpu_hw_outctrl_obuf1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf1_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		obuf_crossbar.reg.obuf1_sel = BIT(cfg->port0_sel);
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR, obuf_crossbar.val, flag);
}

void dpu_hw_outctrl_obuf2_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf2_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		obuf_crossbar.reg.obuf2_sel = BIT(cfg->port0_sel);
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR, obuf_crossbar.val, flag);
}
void dpu_hw_outctrl_obuf3_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf3_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		flag = CMDLIST_WRITE;
		obuf_crossbar.reg.obuf3_sel = BIT(cfg->port0_sel);
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR, obuf_crossbar.val, flag);
}

void dpu_hw_outctrl_obuf4_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf4_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		obuf_crossbar.reg.obuf4_sel = BIT(cfg->port0_sel);
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR, obuf_crossbar.val, flag);
}

void dpu_hw_outctrl_obuf5_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_obuf5_crossbar_t obuf_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		obuf_crossbar.reg.obuf5_sel = BIT(cfg->port0_sel);
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR, obuf_crossbar.val, flag);
}

void dpu_hw_outctrl_obuf_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	switch (cfg->dsc_crossbar_cfg.dsc_pq_type) {
	case PQ_0:
		dpu_hw_outctrl_obuf0_crossbar_config(hw, cfg);
		break;
	case PQ_1:
		dpu_hw_outctrl_obuf1_crossbar_config(hw, cfg);
		break;
	case PQ_2:
		dpu_hw_outctrl_obuf2_crossbar_config(hw, cfg);
		break;
	case PQ_3:
		dpu_hw_outctrl_obuf3_crossbar_config(hw, cfg);
		break;
	case PQ_4:
		dpu_hw_outctrl_obuf4_crossbar_config(hw, cfg);
		break;
	case PQ_5:
		dpu_hw_outctrl_obuf5_crossbar_config(hw, cfg);
		break;
	default:
		DPU_ERROR("invalid crtc type for dsc crossbar\n");
		break;
	}
}

void dpu_hw_outctrl_mixer0_dsc0_p0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_pq0_crossbar_t dsc0_pq0_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc0_pq0_crossbar.reg.dsc0_pq0_crop0_sel = BIT(0); //bit(0)表示p0为出口，bit(1)表示p1为出口，进口是mixer0
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR, dsc0_pq0_crossbar.val, flag);
}

void dpu_hw_outctrl_mixer0_dsc0_p1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_pq0_crossbar_t dsc0_pq0_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc0_pq0_crossbar.reg.dsc0_pq0_crop0_sel = BIT(1); //bit(0)表示p0为出口，bit(1)表示p1为出口，进口是mixer0
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR, dsc0_pq0_crossbar.val, flag);
}

void dpu_hw_outctrl_mixer1_dsc0_p0_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_pq1_crossbar_t dsc0_pq1_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc0_pq1_crossbar.reg.dsc0_pq1_sel = BIT(0); //bit(0)表示p0为出口，bit(1)表示p1为出口，进口是mixer1
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR, dsc0_pq1_crossbar.val, flag);
}

void dpu_hw_outctrl_mixer1_dsc0_p1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_pq1_crossbar_t dsc0_pq1_crossbar = {0};
	bool flag= DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc0_pq1_crossbar.reg.dsc0_pq1_sel = BIT(1); //bit(0)表示p0为出口，bit(1)表示p1为出口，进口是mixer1
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR, dsc0_pq1_crossbar.val, flag);
}

void dpu_hw_outctrl_mixer1_dsc1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre1_cmps1_dsc1_pq1_crossbar_t  dsc1_pq1_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc1_pq1_crossbar.reg.dsc1_pq1_sel = 0x1;
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR, dsc1_pq1_crossbar.val, flag);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR, 0, flag);
}

void dpu_hw_outctrl_mixer2_dsc1_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre1_cmps1_dsc1_pq2_crossbar_t  dsc1_pq2_crossbar = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		dsc1_pq2_crossbar.reg.dsc1_pq2_sel = 0x1;
		flag = CMDLIST_WRITE;
	}

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR, 0, flag);
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR, dsc1_pq2_crossbar.val, flag);
}

void dpu_hw_outctrl_sbs_cfg(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_pq0_crossbar_t dsc0_pq0_crossbar = {0};
	dpu_outctrl_pre0_cmps0_crop_x_t crop_x = {0};
	dpu_outctrl_pre0_cmps0_crop_y_t crop_y = {0};
	bool flag;

	flag = cfg->debug_ctrl.crossbar_en ? CMDLIST_WRITE : DIRECT_WRITE;

	if (cfg->debug_ctrl.split_en) {
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN, 8, flag);

		dpu_hw_outctrl_dd_crossbar_config(hw, cfg);

		dsc0_pq0_crossbar.reg.dsc0_pq0_crop1_sel = 2;
		dsc0_pq0_crossbar.reg.dsc0_pq0_crop0_sel = 1;
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR, dsc0_pq0_crossbar.val, flag);

		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR, 0x1, flag);
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR, 0x2, flag);
	}

	if (cfg->debug_ctrl.split_en && cfg->crop_en) {
		crop_x.reg.crop1_x_left = cfg->crop_x;
		crop_x.reg.crop1_x_right = (cfg->crop_w >> 1) - 1;
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_CROP_X, crop_x.val, flag);

		crop_y.reg.crop1_y_top = cfg->crop_y;
		crop_y.reg.crop1_y_bot = cfg->crop_y + cfg->crop_h - 1;
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_CROP_Y, crop_y.val, flag);
	}

}

void dpu_hw_outctrl_dsc_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	enum mixer_id mixer_id = cfg->dsc_crossbar_cfg.mixer_id;

	switch (cfg->dsc_crossbar_cfg.dsc_pq_type) {
	case PQ_0:
		if (mixer_id == MIXERID_0)
			dpu_hw_outctrl_mixer0_dsc0_p0_crossbar_config(hw, cfg);
		else if (mixer_id == MIXERID_1)
			dpu_hw_outctrl_mixer1_dsc0_p0_crossbar_config(hw, cfg);
		break;
	case PQ_1:
		if (mixer_id == MIXERID_0)
			dpu_hw_outctrl_mixer0_dsc0_p1_crossbar_config(hw, cfg);
		else if (mixer_id == MIXERID_1)
			dpu_hw_outctrl_mixer1_dsc0_p1_crossbar_config(hw, cfg);
		break;
	case PQ_2:
		if (mixer_id == MIXERID_1)
			dpu_hw_outctrl_mixer1_dsc1_crossbar_config(hw, cfg);
		else if (mixer_id == MIXERID_2)
			dpu_hw_outctrl_mixer2_dsc1_crossbar_config(hw, cfg);
		break;
	default:
		DPU_ERROR("invalid crtc type for dsc crossbar\n");
		break;
	}
}

void dpu_hw_outctrl_tpg_tmg_test_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	bool flag;

	flag = cfg->debug_ctrl.crossbar_en ? CMDLIST_WRITE : DIRECT_WRITE;

	/* tmg selftest from tpg */
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST, cfg->debug_ctrl.tpg_tmg_test, flag);
}

void dpu_hw_outctrl_dd_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc_dbr_crossbar_t dsc_dbr = {0};

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dsc_dbr.val = DPU_REG_READ(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR);

	switch (cfg->dd_crossbar) {
		case DD_CROSSBAR_DSC:
			dsc_dbr.reg.dsc_sel = 1;
			break;
		case DD_CROSSBAR_DEBURNIN:
			dsc_dbr.reg.dbr_sel = 1;
			break;
		default:
			break;
	}
	dsc_dbr.reg.single_sbs_sel = cfg->sbs_mode;

	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR, dsc_dbr.val, DIRECT_WRITE);
}

void dpu_hw_outctrl_dsc0_p0_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_p0_en_t dsc0_p0_en = {0};
	dpu_outctrl_pre0_cmps0_dsc0_p0_time_t dsc0_p0_time = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		if (cfg->dsc_cfg.valid)
			dsc0_p0_en.reg.dsc0_p0_en =
					(cfg->dsc_crossbar_cfg.dsc_port_type == DSC0_PORT0) ? 1 : 0;
		dsc0_p0_en.reg.dsc0_p0_clr_per_frm_en = cfg->dsc_cfg.dsc_clr_per_frm_en;
		dsc0_p0_time.reg.dsc0_p0_reload_cnt_max = 0x190;
		dsc0_p0_time.reg.dsc0_p0_clr_cnt_max = 0xc8;
		flag = CMDLIST_WRITE;

		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN, dsc0_p0_en.val, flag);
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME, dsc0_p0_time.val, flag);
	} else {
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN, dsc0_p0_en.val, flag);
	}
}

void dpu_hw_outctrl_dsc0_p1_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre0_cmps0_dsc0_p1_en_t dsc0_p1_en = {0};
	dpu_outctrl_pre0_cmps0_dsc0_p1_time_t dsc0_p1_time = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		if (cfg->dsc_cfg.valid)
			dsc0_p1_en.reg.dsc0_p1_en =
					(cfg->dsc_crossbar_cfg.dsc_port_type == DSC0_PORT1) ? 1 : 0;
		dsc0_p1_en.reg.dsc0_p1_clr_per_frm_en = cfg->dsc_cfg.dsc_clr_per_frm_en;
		dsc0_p1_time.reg.dsc0_p1_reload_cnt_max = 0x190;
		dsc0_p1_time.reg.dsc0_p1_clr_cnt_max = 0xc8;
		flag = CMDLIST_WRITE;

		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN, dsc0_p1_en.val, flag);
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME, dsc0_p1_time.val, flag);
	} else {
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN, dsc0_p1_en.val, flag);
	}
}

void dpu_hw_outctrl_dsc1_p0_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	dpu_outctrl_pre1_cmps1_dsc1_en_t dsc1_en = {0};
	dpu_outctrl_pre1_cmps1_dsc1_time_t dsc1_time = {0};
	bool flag = DIRECT_WRITE;

	if (cfg->debug_ctrl.crossbar_en) {
		if (cfg->dsc_cfg.valid)
			dsc1_en.reg.dsc1_p0_en =
					(cfg->dsc_crossbar_cfg.dsc_port_type == DSC1_PORT0) ? 1 : 0;
		dsc1_en.reg.dsc1_clr_per_frm_en = cfg->dsc_cfg.dsc_clr_per_frm_en;

		dsc1_time.reg.dsc1_reload_cnt_max = 0x190;
		dsc1_time.reg.dsc1_clr_cnt_max = 0xc8;
		flag = CMDLIST_WRITE;

		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN, dsc1_en.val, flag);
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME, dsc1_time.val, flag);
	} else {
		DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN, dsc1_en.val, flag);
	}
}

void dpu_hw_outctrl_dsc_enable(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
	if (cfg->debug_ctrl.split_en) {
		cfg->dsc_crossbar_cfg.dsc_port_type = DSC0_PORT0;
		dpu_hw_outctrl_dsc0_p0_enable(hw, cfg);
		cfg->dsc_crossbar_cfg.dsc_port_type = DSC0_PORT1;
		dpu_hw_outctrl_dsc0_p1_enable(hw, cfg);
		return;
	}

	switch (cfg->dsc_crossbar_cfg.dsc_port_type) {
	case DSC0_PORT0:
		dpu_hw_outctrl_dsc0_p0_enable(hw, cfg);
		break;
	case DSC0_PORT1:
		dpu_hw_outctrl_dsc0_p1_enable(hw, cfg);
		break;
	case DSC1_PORT0:
		dpu_hw_outctrl_dsc1_p0_enable(hw, cfg);
		break;
	default:
		break;
	}
}

uint32_t dpu_hw_outctrl_dsc_crc_get(void)
{
	uint32_t val;

	val = DPU_REG_READ_BARE(&g_dpu_hw, DPU_OUTCTRL_PRE0_CMPS0_OFFSET + DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC);
	DPU_COLOR_DEBUG("dsc0 crc val: %d\n", val);

	return val;
}

static void dsi_hw_outctrl_pre0_cmps0_shadow_read_ctrl(struct dpu_hw_blk *hw, bool enable)
{
	dpu_outctrl_pre0_cmps0_reload_en_ns_t reload_en_ns = {0};
	reload_en_ns.val = DPU_REG_READ(hw, DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS);
	reload_en_ns.reg.shadow_read_en = enable;
	DPU_REG_WRITE(hw, DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS, reload_en_ns.val, DIRECT_WRITE);
	DSI_INFO("shadow read %s\n", enable ? "enable >>>>" : "disable <<<<");
}

static void dpu_hw_outctrl_pre0_cmps0_status_dump(struct dpu_hw_blk *pre0_cmps0_hw)
{
	char s[256];
	dpu_outctrl_pre0_cmps0_split_en_t split_en;
	uint32_t dsc0_p0_en, dsc0_p1_en;
	uint32_t dsc0_p0_time, dsc0_p1_time, dsc0_p0_spr, dsc0_p1_spr;
	uint32_t dsc0_p0_crossbar, dsc0_p1_crossbar, dsc_dbr_crossbar;
	uint32_t obuf0_sel, obuf1_sel, obuf2_sel, obuf3_sel;
	uint32_t obuf4_sel, obuf5_sel, tpg_src_sel;
	uint32_t outctrl_pre0_int;

	split_en.val = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN);
	dsc0_p0_en = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN);
	dsc0_p1_en = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN);
	dsc0_p0_time = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME);
	dsc0_p1_time = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME);
	dsc0_p0_spr = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR);
	dsc0_p1_spr = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR);
	dsc0_p0_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR);
	dsc0_p1_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR);
	dsc_dbr_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR);

	obuf0_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR);
	obuf1_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR);
	obuf2_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR);
	obuf3_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR);
	obuf4_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR);
	obuf5_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR);
	tpg_src_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST);

	outctrl_pre0_int = DPU_REG_READ(pre0_cmps0_hw,
			DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW);
	DPU_REG_WRITE(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW,
			outctrl_pre0_int, DIRECT_WRITE);

	DPU_DFX_INFO("outctrl_cmps", 0, s,
			"split_en: %d, dsc0: p0_en 0x%x, p1_en 0x%x, p0_tm 0x%x, p1_tm 0x%x, "
			"p0_spr 0x%x, p1_spr 0x%x, dsc_crossbar: p0 0x%x, p1 0x%x, dbr 0x%x\n",
			split_en.reg.split_en, dsc0_p0_en, dsc0_p1_en, dsc0_p0_time,
			dsc0_p1_time, dsc0_p0_spr, dsc0_p1_spr, dsc0_p0_crossbar,
			dsc0_p1_crossbar, dsc_dbr_crossbar);
	DPU_DFX_INFO("outctrl_cmps", 0, s,
			"obuf_sel: 0 0x%x, 1 0x%x, 2 0x%x, 3 0x%x, 4 0x%x, 5 0x%x, "
			"tpg_sel: 0x%x, pre0_int: 0x%x\n",
			obuf0_sel, obuf1_sel, obuf2_sel, obuf3_sel, obuf4_sel, obuf5_sel,
			tpg_src_sel, outctrl_pre0_int);

	dsi_hw_outctrl_pre0_cmps0_shadow_read_ctrl(pre0_cmps0_hw, true);

	split_en.val = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN);
	dsc0_p0_en = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN);
	dsc0_p1_en = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN);
	dsc0_p0_time = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME);
	dsc0_p1_time = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME);
	dsc0_p0_spr = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR);
	dsc0_p1_spr = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR);
	dsc0_p0_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR);
	dsc0_p1_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR);
	dsc_dbr_crossbar = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR);

	obuf0_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR);
	obuf1_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR);
	obuf2_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR);
	obuf3_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR);
	obuf4_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR);
	obuf5_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR);
	tpg_src_sel = DPU_REG_READ(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST);

	outctrl_pre0_int = DPU_REG_READ(pre0_cmps0_hw,
			DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW);
	DPU_REG_WRITE(pre0_cmps0_hw, DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW,
			outctrl_pre0_int, DIRECT_WRITE);

	DPU_DFX_INFO("outctrl_cmps", 0, s,
			"split_en: %d, dsc0: p0_en 0x%x, p1_en 0x%x, p0_tm 0x%x, p1_tm 0x%x, "
			"p0_spr 0x%x, p1_spr 0x%x, dsc_crossbar: p0 0x%x, p1 0x%x, dbr 0x%x\n",
			split_en.reg.split_en, dsc0_p0_en, dsc0_p1_en, dsc0_p0_time,
			dsc0_p1_time, dsc0_p0_spr, dsc0_p1_spr, dsc0_p0_crossbar,
			dsc0_p1_crossbar, dsc_dbr_crossbar);
	DPU_DFX_INFO("outctrl_cmps", 0, s,
			"obuf_sel: 0 0x%x, 1 0x%x, 2 0x%x, 3 0x%x, 4 0x%x, 5 0x%x, "
			"tpg_sel: 0x%x, pre0_int: 0x%x\n",
			obuf0_sel, obuf1_sel, obuf2_sel, obuf3_sel, obuf4_sel, obuf5_sel,
			tpg_src_sel, outctrl_pre0_int);

	dsi_hw_outctrl_pre0_cmps0_shadow_read_ctrl(pre0_cmps0_hw, false);
}

static void dpu_hw_outctrl_pre1_cmps1_status_dump(struct dpu_hw_blk *pre1_cmps1_hw)
{
	char s[256];
	uint32_t dsc1_en, dsc1_pq1_crossbar, dsc1_pq2_crossbar;
	uint32_t outctrl_pre1_int;

	dsc1_en = DPU_REG_READ(pre1_cmps1_hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN);
	dsc1_pq1_crossbar = DPU_REG_READ(pre1_cmps1_hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR);
	dsc1_pq2_crossbar = DPU_REG_READ(pre1_cmps1_hw, DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR);

	outctrl_pre1_int = DPU_REG_READ(pre1_cmps1_hw,
			DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW);
	DPU_REG_WRITE(pre1_cmps1_hw, DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW,
			outctrl_pre1_int, DIRECT_WRITE);

	DPU_DFX_INFO("outctrl_cmps", 1, s,
			"dsc1_en: 0x%x, dsc_crossbar: pq1 0x%x, pq2 0x%x, pre1_int: 0x%x\n",
			dsc1_en, dsc1_pq1_crossbar, dsc1_pq2_crossbar, outctrl_pre1_int);
}

void dpu_hw_outctrl_crossbar_status_dump(struct dpu_hw_blk *pre0_cmps0_hw,
		struct dpu_hw_blk *pre1_cmps1_hw)
{
	dpu_hw_outctrl_pre0_cmps0_status_dump(pre0_cmps0_hw);
	dpu_hw_outctrl_pre1_cmps1_status_dump(pre1_cmps1_hw);
}