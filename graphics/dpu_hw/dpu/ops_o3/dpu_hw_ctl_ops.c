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
#include "dpu_hw_ctl_ops.h"
#include "dpu_ctl_top.h"
#include "dpu_scene_ctl.h"
#include "dpu_cmdlist_top.h"
#include "dpu_hw_dsi.h"

#define DPU_SCENE_CTRL_IDLE_STATUS	(0x1fffffc1)

#define CMDLIST_TOP_AND_TOP_CTL_OFFSET 0x4000

#define GET_BIT(x, bit) ((x & (1 << (bit))) >> (bit))

void dpu_hw_wb_input_position_setup(struct dpu_hw_blk *hw,
		enum dpu_wb_id wb_id, enum dpu_hw_wb_position position)
{
	uint32_t offset;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	offset = wb_id > WB0 ? DPU_CTL_TOP_DPU_CTL_WB1_SEL : DPU_CTL_TOP_DPU_CTL_WB0_SEL;
	DPU_REG_WRITE(hw, offset, position, DIRECT_WRITE);
}

/* dpu sence ctl */
void dpu_hw_rch_mount(struct dpu_hw_blk *hw, uint32_t rch_mask)
{
	dpu_scene_ctl_dpu_ctl_module_en_t module_en;
	dpu_scene_ctl_dpu_ctl_dbg_mod_en_t ctl_dbg_mode;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}
	module_en.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	module_en.reg.nml_rch_en = rch_mask;

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, module_en.val, DIRECT_WRITE);

	ctl_dbg_mode.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN);
	ctl_dbg_mode.reg.dbg_reg_det = 1;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN, ctl_dbg_mode.val, DIRECT_WRITE);
}

void dpu_hw_rch_vrt_config(struct dpu_hw_blk *hw, uint32_t rch_id, bool enable)
{
	dpu_scene_ctl_dpu_ctl_rch_reuse_nml_t resue_nml;
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	resue_nml.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_RCH_REUSE_NML);
	resue_nml.reg.nml_rch_vrt_reuse |= enable << rch_id;

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_RCH_REUSE_NML, resue_nml.val, DIRECT_WRITE);
}

void dpu_hw_wb_mount(struct dpu_hw_blk *hw, uint32_t wb_mask, bool enable)
{
	dpu_scene_ctl_dpu_ctl_wb_dscw_en_t wb_mount;
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	wb_mount.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN);

	wb_mount.reg.nml_wb_en = wb_mask;

	DPU_DEBUG("wb_mask = %d\n", wb_mask);
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN, wb_mount.val, DIRECT_WRITE);
}

void dpu_hw_dsc_rdma_mount(struct dpu_hw_blk *hw, uint32_t mask)
{
	dpu_scene_ctl_dpu_ctl_module_en_t module_en;
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	module_en.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	module_en.reg.nml_dscr_en = mask;
	DPU_DEBUG("dsc rdma mount:%d\n", mask);

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, module_en.val, DIRECT_WRITE);
}

void dpu_hw_dsc_wdma_mount(struct dpu_hw_blk *hw, uint32_t mask)
{
	dpu_scene_ctl_dpu_ctl_wb_dscw_en_t wb_mount;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	wb_mount.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN);
	wb_mount.reg.nml_dscw_en = mask;

	DPU_DEBUG("mask = %d\n", mask);
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN, wb_mount.val, DIRECT_WRITE);
}

void dpu_hw_timing_engine_mode_set(struct dpu_hw_blk *hw,
		bool is_cmd_mode, bool auto_refresh_enable)
{
	dpu_scene_ctl_dpu_ctl_video_mod_t video_mod;
	dpu_scene_ctl_dpu_ctl_cmd_auto_ref_en_t cmd_auto_ref;
	uint8_t display_mode;

	if (is_cmd_mode)
		display_mode = MIPI_DSI_COMMAND_MODE;
	else
		display_mode = MIPI_DSI_VIDEO_MODE;

	video_mod.val = 0;
	video_mod.reg.video_mod = display_mode;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_VIDEO_MOD, video_mod.val, DIRECT_WRITE);

	cmd_auto_ref.val = 0;
	cmd_auto_ref.reg.cmd_auto_refresh_en = auto_refresh_enable;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_CMD_AUTO_REF_EN, cmd_auto_ref.val, DIRECT_WRITE);
}

void dpu_hw_outctrl_mount(struct dpu_hw_blk *hw, bool enable)
{
	dpu_scene_ctl_dpu_ctl_module_en_t module_en;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	module_en.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	module_en.reg.nml_outctl_en = enable;
	DPU_DEBUG("outctrl mount:%d\n", enable);

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, module_en.val, DIRECT_WRITE);
}

void dpu_hw_timing_engine_mount(struct dpu_hw_blk *hw, uint32_t tmg_mask)
{
	dpu_scene_ctl_dpu_ctl_module_en_t module_en;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}
	module_en.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	module_en.reg.nml_frm_timing_en = tmg_mask;
	module_en.reg.nml_outctl_en = (tmg_mask ? true : false);
	module_en.reg.nml_pretmg_en = tmg_mask;

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, module_en.val, DIRECT_WRITE);
}

void dpu_hw_scene_cfg_ready_update(struct dpu_hw_blk *hw, bool update_en, bool tui_en)
{
	dpu_scene_ctl_dpu_ctl_updt_en_t ctl_updt_en;
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	ctl_updt_en.val = 0;
	ctl_updt_en.reg.nml_cmd_updt_en = update_en ? 1 : 0;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_UPDT_EN, ctl_updt_en.val, DIRECT_WRITE);
}

bool dpu_hw_scene_cfg_ready_status(struct dpu_hw_blk *hw, bool tui_en)
{
	return false;
}

void dpu_hw_top_ctl_cfg_rdy(struct dpu_hw_blk *hw, int blk_id, bool tui_en)
{
	dpu_ctl_top_dpu_ctl_cfg_rdy_both_t cfg_rdy;
	uint32_t addr;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	cfg_rdy.val = (1 << blk_id);
	if (tui_en)
		addr = DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML;
	else
		addr = DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH;

	DPU_DEBUG("cfg_rdy.val = 0x%x\n", cfg_rdy.val);
	DPU_REG_WRITE(hw, addr, cfg_rdy.val, DIRECT_WRITE);
}

bool dpu_hw_top_ctl_cfg_rdy_status(struct dpu_hw_blk *hw, int blk_id, bool tui_en)
{
	uint32_t value, addr;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return false;
	}

	if (tui_en)
		addr = DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU;
	else
		addr = DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH;

	value = DPU_REG_READ_NO_LOG(hw, addr);

	if (value & (1 << blk_id))
		return true;
	else
		return false;

}

void dpu_hw_scene_init_en(struct dpu_hw_blk *hw, bool init_en)
{
	dpu_scene_ctl_dpu_ctl_init_en_nml_t ctl_init_en;
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	ctl_init_en.val = 0;
	ctl_init_en.reg.nml_init_en = init_en;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_INIT_EN_NML, ctl_init_en.val, DIRECT_WRITE);
}

void dpu_hw_first_frame_start(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_SW_START, 1, DIRECT_WRITE);
}

void dpu_hw_scene_reset(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	// TODO: for continue
	// DPU_REG_WRITE(hw, REG_NML_VALUE_RST_OFFSET, REG_BANK_RESET_VAL, DIRECT_WRITE);
	// DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_INTER, 0x464600, DIRECT_WRITE);
}

int dpu_hw_scene_ctrl_sw_clear(struct dpu_hw_blk *hw, uint32_t timeout_us)
{
	dpu_scene_ctl_dpu_ctl_updt_en_t ctl_updt_en;
	dpu_scene_ctl_dpu_ctl_sw_clr_t sw_clr;

	uint32_t clear_status;
	uint32_t mount_value;
	uint32_t clr_st_mask;
	int ret = -1;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return 0;
	}

	ctl_updt_en.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_UPDT_EN);
	ctl_updt_en.reg.nml_cmd_updt_en = 0;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_UPDT_EN, ctl_updt_en.val, DIRECT_WRITE);

	mount_value = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, 0, DIRECT_WRITE);

	if (hw->blk_id == 3)
		DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_SW_CLR, 0x2, DIRECT_WRITE); /* set dbg_clr 1 */

	sw_clr.val = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_SW_CLR);
	sw_clr.reg.sw_clr = 0x1;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_SW_CLR, sw_clr.val, DIRECT_WRITE);

	clr_st_mask = DPU_SCENE_CTL_DPU_CTL_SW_CLR_ST_SW_CLR_ST_MASK;
	ret = DPU_READ_POLL_TIMEOUT(hw, DPU_SCENE_CTL_DPU_CTL_SW_CLR_ST, clear_status,
			(clear_status & clr_st_mask) == 0, timeout_us / 10, timeout_us);

	DPU_REG_WRITE(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN, mount_value, DIRECT_WRITE);
	return ret;
}

void dpu_hw_obuf_crossbar_config(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg)
{
}

void dpu_hw_ctl_frm_new_delay_cfg(struct dpu_hw_blk *hw)
{
}

static void dpu_hw_ctrl_top_parse_slice(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG);
	if (!value)
		return;

	DPU_DUMP_REG("ctrl_top", hw->blk_id, DPU_CTL_TOP_DPU_CTL_DBG_REG);

	value = DPU_BIT_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG,
			DPU_CTL_TOP_DPU_CTL_DBG_REG_WB0_STRIPE_CNT_SHIFT, 5);
	DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "wb0 complete %d stripe\n", value);

	value = DPU_BIT_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG,
			DPU_CTL_TOP_DPU_CTL_DBG_REG_WB1_STRIPE_CNT_SHIFT, 5);
	DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "wb1 complete %d stripe\n", value);

	value = DPU_BIT_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG,
			DPU_CTL_TOP_DPU_CTL_DBG_REG_WB_BUSY_SHIFT, 2);
	for (i = 0; i < 2; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "wb%d is busy\n", i);
	}

	value = DPU_BIT_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG,
			DPU_CTL_TOP_DPU_CTL_DBG_REG_LM_BUSY_SHIFT, 2);
	for (i = 0; i < 2; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "lm%d is busy\n", i);
	}

	value = DPU_BIT_READ(hw, DPU_CTL_TOP_DPU_CTL_DBG_REG,
			DPU_CTL_TOP_DPU_CTL_DBG_REG_DSCW_BUSY_SHIFT, 2);
	for (i = 0; i < 2; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "dscw%d is busy\n", i);
	}
}

static void dpu_hw_ctrl_top_parse_int(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW);
	if (!value)
		return;

	DPU_DUMP_REG("ctrl_top", hw->blk_id, DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW);
	for (i = 0; i < DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_LM_TIMEOUT_INTS_RAW_SHIFT; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "rch%d conflict\n", i);
	}

	for (i = 0; i < 1; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_LM_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "lm%d timeout\n", i);
	}

	for (i = 0; i < 2; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_WB_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "online wb%d timeout\n", i);
	}

	for (i = 0; i < 10; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_RDMA_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist rdma%d cfg timeout\n", i);
	}

	for (i = 0; i < 10; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist prepq%d cfg timeout\n", i);
	}

	for (i = 0; i < 2; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_WB_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist wb%d cfg timeout\n", i);
	}
}

static void dpu_hw_ctrl_top_parse_act(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW);
	if (!value)
		return;

	DPU_DUMP_REG("ctrl_top", hw->blk_id, DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW);
	for (i = 0; i < 6; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist cmps onl%d cfg timeout\n", i);
	}

	for (i = 0; i < 10; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist rdma%d 1st cfg timeout\n", i);
	}

	for (i = 0; i < 10; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist prepq%d 1st cfg timeout\n", i);
	}

	for (i = 0; i < 2; i++) {
		if (value & BIT(i + DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT))
			DPU_DFX_INFO("ctrl_top", hw->blk_id, s, "cmdlist wb%d onl cfg timeout\n", i);
	}
}

static void dpu_hw_ctrl_top_parse_cmdlist_cfg_rdy(struct dpu_hw_blk *hw)
{
	DPU_DUMP_REG("ctrl_top", hw->blk_id, DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY);
}

static void dpu_hw_cmdlist_top_parse_err_int0(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT0_INT_RAW);
	if (!value)
		return;

	DPU_DUMP_REG("cmdlist_top", hw->blk_id, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT0_INT_RAW);
	DPU_REG_WRITE(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT0_INT_RAW, value, DIRECT_WRITE);

	for (i = 0; i < 2; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "the cmdlist chn transfered to group%d, node strb set err\n", i);
	}

	for (i = 0; i < 16; i++) {
		if (value & BIT(i + 16))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d clear timeout\n", i);
	}
}

static void dpu_hw_cmdlist_top_parse_err_int1(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT1_INT_RAW);
	if (!value)
		return;

	DPU_DUMP_REG("cmdlist_top", hw->blk_id, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT1_INT_RAW);
	DPU_REG_WRITE(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT1_INT_RAW, value, DIRECT_WRITE);

	for (i = 0; i < 16; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d node burst len config err\n", i);
	}

	for (i = 0; i < 16; i++) {
		if (value & BIT(i + 16))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d node_type err\n", i);
	}
}

static void dpu_hw_cmdlist_top_parse_err_int2(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];

	value = DPU_REG_READ(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT2_INT_RAW);
	if (!value)
		return;

	DPU_DUMP_REG("cmdlist_top", hw->blk_id, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT2_INT_RAW);
	DPU_REG_WRITE(hw, DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT2_INT_RAW, value, DIRECT_WRITE);

	for (i = 0; i < 16; i++) {
		if (value & BIT(i))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d nod addr is not 16B alignment\n", i);
	}

	for (i = 0; i < 16; i++) {
		if (value & BIT(i + 16))
			DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d nod addr exceeding the sec address space, "
					"or sec_sel is non-compliant with secure node storage location\n", i);
	}
}

#define DPU_CMDLIST_CH_STATE_IDLE_DEFAULT 0x11
static void dpu_hw_cmdlist_top_parse_dbg(struct dpu_hw_blk *hw)
{
	uint32_t value, value1;
	uint32_t state_val[16] = {0};
	uint32_t event_no_get[16] = {0};
	int i;
	char s[128];

	/*
	 * Reduce log spam: only dump channels whose state is not idle-default,
	 * or whose event_no_get is non-zero.
	 */
	for (i = 0; i < 8; i++) {
		value = DPU_REG_READ(hw, DPU_CMDLIST_TOP_CH_DBG + i * 0x4);
		state_val[2 * i] = value & 0xFFFF;
		state_val[2 * i + 1] = value >> 16;
	}

	for (i = 0; i < 16; i++)
		event_no_get[i] = DPU_REG_READ(hw, DPU_CMDLIST_TOP_EVENT_NO_GET_DBG + i * 0x4);

	for (i = 0; i < 16; i++) {
		bool dump;

		dump = (state_val[i] != DPU_CMDLIST_CH_STATE_IDLE_DEFAULT) || (event_no_get[i] != 0);
		if (!dump)
			continue;

		DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d state val = 0x%x\n", i, state_val[i]);

		value = DPU_REG_READ(hw, DPU_CMDLIST_CUR_NOD_ADDRL_NML_DBG + i * 0x4);
		DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d is reading nod index:%d\n", i, value & 0xF);

		value1 = DPU_REG_READ(hw, DPU_CMDLIST_CUR_NOD_ADDRH_NML_DBG + i * 0x4);
		DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d is reading nod addr = 0x%x\n", i, (value1 << 28) | (value >> 4));

		value = DPU_REG_READ(hw, DPU_CMDLIST_CUR_NOD_ADDRL_SEC_DBG + i * 0x4);
		value1 = DPU_REG_READ(hw, DPU_CMDLIST_CUR_NOD_ADDRH_SEC_DBG + i * 0x4);
		DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d is reading sec nod addr = 0x%x\n", i, (value1 << 28) | (value >> 4));

		DPU_DFX_INFO("cmdlist_top", hw->blk_id, s, "cmdlist chn%d event not get debug val = 0x%x\n", i, event_no_get[i]);
	}
}

static void dpu_hw_cmdlist_status_dump(struct dpu_hw_blk *hw)
{
	// cmdlist has no hw_blk, get base_addr from ctrl_top
	hw->blk_offset += CMDLIST_TOP_AND_TOP_CTL_OFFSET;

	dpu_hw_cmdlist_top_parse_err_int0(hw);
	dpu_hw_cmdlist_top_parse_err_int1(hw);
	dpu_hw_cmdlist_top_parse_err_int2(hw);
	dpu_hw_cmdlist_top_parse_dbg(hw);
	hw->blk_offset -= CMDLIST_TOP_AND_TOP_CTL_OFFSET;
}

void dpu_hw_ctrl_top_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	DPU_INFO("both_cfg_rdy 0x%x\n",
			DPU_REG_READ(hw, DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH));
	dpu_hw_ctrl_top_parse_act(hw);
	dpu_hw_ctrl_top_parse_int(hw);
	dpu_hw_ctrl_top_parse_slice(hw);
	dpu_hw_ctrl_top_parse_cmdlist_cfg_rdy(hw);
	dpu_hw_cmdlist_status_dump(hw);
}

void dpu_hw_ctrl_top_status_clear(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	DPU_REG_WRITE_NO_LOG(hw, DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW, 0x7FFFFFF);
	DPU_REG_WRITE_NO_LOG(hw, DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW, 0x7FFFFFF);

	DPU_REG_WRITE_NO_LOG(hw, CMDLIST_TOP_AND_TOP_CTL_OFFSET + DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT0_INT_RAW,
			0xFFFFFFFF);
	DPU_REG_WRITE_NO_LOG(hw, CMDLIST_TOP_AND_TOP_CTL_OFFSET + DPU_CMDLIST_TOP_DPU_CMDLIST_ERR_INT1_INT_RAW,
			0xFFFFFFFF);
}

static void dsi_hw_scene_ctrl_shadow_read_ctrl(struct dpu_hw_blk *hw, bool enable)
{
	dpu_scene_ctl_reload_en_ns_t reload_en_ns = {0};
	reload_en_ns.val = DPU_REG_READ(hw, DPU_SCENE_CTL_RELOAD_EN_NS);
	reload_en_ns.reg.shadow_read_en = enable;
	DPU_REG_WRITE(hw, DPU_SCENE_CTL_RELOAD_EN_NS, reload_en_ns.val, DIRECT_WRITE);
}

static void dpu_hw_scene_ctrl_parse_module_en_rld_dbg(struct dpu_hw_blk *hw)
{
	uint32_t value;
	int i;
	char s[128];
	uint32_t mount_value;
	char buf[256];
	int len = 0;

	DPU_INFO("[scene_ctrl%d: module_en] 0x%03x=0x%08x", hw->blk_id,
			DPU_SCENE_CTL_DPU_CTL_MODULE_EN, DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN));

	dsi_hw_scene_ctrl_shadow_read_ctrl(hw, true);
	DPU_INFO("[scene_ctrl%d: module_en shadow] 0x%03x=0x%08x", hw->blk_id,
			DPU_SCENE_CTL_DPU_CTL_MODULE_EN, DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN));
	dsi_hw_scene_ctrl_shadow_read_ctrl(hw, false);

	DPU_INFO("[scene_ctrl%d: module_en_reload] 0x%03x=0x%08x", hw->blk_id,
			DPU_SCENE_CTL_DPU_CTL_MODULE_EN_RLD_DBG, DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN_RLD_DBG));

	mount_value = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN);
	value = DPU_REG_READ(hw, DPU_SCENE_CTL_DPU_CTL_MODULE_EN_RLD_DBG);
	for (i = 0; i < 10; i++) {
		if ((value & BIT(i)) != (mount_value & BIT(i)))
			DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_rdma%d_en_rld miss\n", i);
	}

	for (i = 0; i < 6; i++) {
		if ((value & BIT(i + 10)) != (mount_value & BIT(i + 10)))
			DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_pretmg%d_en_rld miss\n", i);
	}

	for (i = 0; i < 2; i++) {
		if ((value & BIT(i + 16)) != (mount_value & BIT(i + 16)))
			DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_wb%d_en_rld miss\n", i);
	}

	if ((value & BIT(18)) != (mount_value & BIT(18)))
		DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_outctl_en_rld miss\n");

	if ((value & BIT(19)) != (mount_value & BIT(19)))
		DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_dscw_en_rld miss\n");

	if ((value & BIT(20)) != (mount_value & BIT(20)))
		DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_dscr_en_rld miss\n");

	for (i = 0; i < 6; i++) {
		if ((value & BIT(i + 21)) != (mount_value & BIT(i + 21)))
			DPU_DFX_INFO("scene_ctrl", hw->blk_id, s, "num_frm_timing%d_en_rld miss\n", i);
	}

	for (i = 0; i <= 0x20; i += 0x4) {
		uint32_t reg = DPU_SCENE_CTL_DPU_CTL_DBG0 + i;
		uint32_t v = DPU_REG_READ(hw, reg);
		int n;

		if (!i)
			n = snprintf(buf + len, sizeof(buf) - (size_t)len,
				"[scene_ctrl%d dbg] 0x%03x: 0x%08x", hw->blk_id, reg, v);
		else
			n = snprintf(buf + len, sizeof(buf) - (size_t)len,
				", 0x%03x: 0x%08x", reg, v);

		if (n < 0)
			break;

		if ((size_t)n >= sizeof(buf) - (size_t)len) {
			len = (int)sizeof(buf) - 1;
			break;
		}

		len += n;
	}
	DPU_INFO("%s", buf);
}

void dpu_hw_scene_ctrl_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	dpu_hw_scene_ctrl_parse_module_en_rld_dbg(hw);
}

bool is_dpu_hw_scene_ctrl_idle(struct dpu_hw_blk *hw, uint32_t *hw_status)
{
	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return false;
	}

	// *hw_status = DPU_REG_READ(hw, SCENE_CTL_DBG0_OFFSET);

	// return *hw_status == DPU_SCENE_CTRL_IDLE_STATUS;

	return true;
}
