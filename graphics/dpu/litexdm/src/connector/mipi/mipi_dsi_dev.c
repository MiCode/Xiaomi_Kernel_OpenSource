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

#include "dpu_pipeline.h"
#include "dpu_conn_mgr.h"
#include "platform_device.h"
#include "pipeline_hw_res.h"
#include "dpu_hw_dsi.h"
#include "dsi_hw_ctrl_ops.h"
#include "dsi_hw_tmg_ops.h"
#include "dsi_hw_phy_ops.h"
#include "dpu_hw_post_pipe_top_ops.h"
#include "dsi_hw_ctrl.h"
#include "dpu_hw_power_ops.h"
#include "dpu_res_mgr.h"
#include "mipi_dsi_dev.h"
#include "dpu_log.h"
#include "panel_mgr.h"
#include "panel.h"
#include "dpu_lcd_type.h"
#include "dpu_comp_mgr.h"
#include "dpu_conn_mgr.h"
#include "dpu_flow_ctrl.h"

#define DSI_REG_ARRAY_SIZE_MAX 128

void get_dsi_tmg_hw(struct connector *connector, struct tmg_hw_res *hw)
{
	hw->tmg_blk = connector->tmg_hw_res.tmg_blk;
	hw->obuf_blk = connector->tmg_hw_res.obuf_blk;
}

static inline void dsi_ctrl_get_dsi_msg(struct dsi_cmd_desc *cmd_desc,
		struct dsi_msg *msg)
{
	msg->channel = cmd_desc->msg.channel;
	msg->type = cmd_desc->msg.type;
	msg->flags = cmd_desc->msg.flags;

	msg->tx_len = cmd_desc->msg.tx_len;
	msg->tx_buf = cmd_desc->msg.tx_buf;

	msg->rx_len = cmd_desc->msg.rx_len;
	msg->rx_buf = cmd_desc->msg.rx_buf;
}

static int dsi_ctrl_read_cmd_desc(struct dsi_ctrl_hw_blk *hw,
		struct dsi_cmd_desc *cmd_desc)
{
	struct dsi_msg dsi_msg;
	const uint8_t *tx;
	int ret;

	dsi_ctrl_get_dsi_msg(cmd_desc, &dsi_msg);
	if (dsi_hw_ctrl_cri_is_busy(hw, DEFAULT_WAIT_TIMEOUT_MS)) {
		tx = dsi_msg.tx_buf;
		DPU_ERROR("wait cri busy timeout, cnt %zu, 0x%x\n",
			dsi_msg.tx_len, tx[0]);
	}

	ret = dsi_hw_ctrl_read_pkt_pre_tx(hw, &dsi_msg);
	if (ret) {
		DPU_ERROR("failed to send read_pkt_pre_tx\n");
		return -1;
	}

	ret = dsi_hw_ctrl_read_pkt(hw, &dsi_msg, DEFAULT_WAIT_TIMEOUT_MS);
	if (ret) {
		DPU_ERROR("failed to read pkt\n");
		return -1;
	}

	return 0;
}

static int dsi_ctrl_send_cmd_desc(struct dsi_ctrl_hw_blk *hw,
		struct dsi_cmd_desc *cmd_desc)
{
	struct dsi_msg dsi_msg;
	const uint8_t *tx;
	int ret;

	dsi_ctrl_get_dsi_msg(cmd_desc, &dsi_msg);

	if (dsi_hw_ctrl_cri_is_busy(hw, DEFAULT_WAIT_TIMEOUT_MS)) {
		tx = dsi_msg.tx_buf;
		DPU_ERROR("wait cri busy timeout, cnt %zu, 0x%x, 0x%x, 0x%x, 0x%x\n",
			dsi_msg.tx_len, tx[0], tx[1], tx[2], tx[3]);
	}

	ret = dsi_hw_ctrl_send_pkt(hw, &dsi_msg);
	if (ret) {
		DPU_ERROR("failed to send pkt\n");
		return ret;
	}

	return 0;
}

int dsi_ctrl_cmd_desc_transfer(struct dsi_ctrl_hw_blk *hw,
		struct dsi_cmd_desc *cmd_desc)
{
	int ret = -1;

	if (!cmd_desc->msg.rx_len && !cmd_desc->msg.tx_len) {
		DPU_ERROR("error message format\n");
		return -1;;
	}

	if (cmd_desc->msg.rx_len > 0) {
		ret = dsi_ctrl_read_cmd_desc(hw, cmd_desc);
		if (ret)
			DPU_ERROR("read message failed, ret=%d\n", ret);
	} else {
		ret = dsi_ctrl_send_cmd_desc(hw, cmd_desc);
		if (ret)
			DPU_ERROR("send message failed, ret=%d\n", ret);
	}

	return ret;
}

void display_to_dsi(struct connector *connector, struct dsi_ctrl_cfg *ctrl)
{
	struct dpu_panel_info *pinfo;
	struct panel_timing *timing;
	bool dsc_en = false;

	pinfo = connector->pinfo;
	timing = &connector->timing;
	dpu_check_and_no_retval(!timing, "timing is null\n");
	dpu_check_and_no_retval(!connector->pinfo, "connector->pinfo is null\n");
	dsc_en = connector->pinfo->dsc_parms.dsc_en;

	ctrl->ctrl_mode = pinfo->display_type;
	ctrl->manual_mode_en = 0;
	ctrl->auto_calc_en = dsi_ctrl_need_auto_cal(ctrl->ctrl_mode);
	ctrl->vg_en = 0;
	ctrl->vg_te_mode = 2; // ddic te
	ctrl->vg_dpmode = 0; // horizontal color bar
	ctrl->hs_link_en = 1; // only for cmd mode
	ctrl->ipi_clk = pinfo->pixel_clk_rate;
	ctrl->ipi_clk_div = pinfo->pixel_clk_div;
	ctrl->phy_parms.lanes_num = pinfo->lane_num;
	ctrl->phy_parms.phy_type = pinfo->phy_type;
	ctrl->phy_parms.sys_clk = pinfo->sys_clk_rate;
	ctrl->phy_parms.phy_lp_speed = pinfo->phy_lp_speed;
	ctrl->phy_parms.phy_hs_speed = pinfo->phy_lane_rate;
	ctrl->phy_parms.clk_type = pinfo->phy_clk_type;
	ctrl->phy_parms.phy_sel = connector->phy_sel;
	ctrl->phy_parms.ppi_width = connector->ppi_width;
	ctrl->phy_parms.phy_amplitude = pinfo->phy_amplitude;
	ctrl->phy_parms.phy_oa_setr = pinfo->phy_oa_setr;
	ctrl->phy_parms.phy_eqa = pinfo->phy_eqa;
	ctrl->phy_parms.phy_eqb = pinfo->phy_eqb;

	ctrl->bta_en = pinfo->bta_en;
	ctrl->eotp_en = pinfo->eotp_en;
	ctrl->virtual_channel = 0;

	ctrl->video_mode_type = pinfo->burst_mode;
	ctrl->pixel_fomat = dsc_en ? DSI_FMT_DSC : DSI_FMT_RGB888;

	if (pinfo->ipi_pll_sel == DSI_PIXEL_CLOCK_PHY_PLL)
		ctrl->ipi_clk_from_phy = 1;
	else
		ctrl->ipi_clk_from_phy = 0;

	ctrl->timing.hsa = timing->hpw;
	ctrl->timing.hbp = timing->hbp;
	ctrl->timing.hfp = timing->hfp;
	ctrl->timing.hact = timing->hdisplay;

	ctrl->timing.vsa = timing->vpw;
	ctrl->timing.vbp = timing->vbp;
	ctrl->timing.vfp = timing->vfp;
	ctrl->timing.ext_vfp = timing->ext_vfp;
	ctrl->timing.vact = timing->vdisplay;

	ctrl->tear.tear_scanline = 0;
	ctrl->tear.tear_on = 0;
	ctrl->tear.te_type = 0;
	ctrl->tear.auto_tear_bta_en = 0;
}

static void display_to_tmg(struct connector *connector,
		struct dsi_tmg_cfg *tmg)
{
	struct dpu_panel_info *pinfo;
	struct panel_timing *timing;
	bool dsc_en = false;

	pinfo = connector->pinfo;
	timing = &connector->timing;
	dpu_check_and_no_retval(!timing, "timing is null\n");

	dpu_check_and_no_retval(!connector->pinfo, "connector->pinfo is null\n");
	dsc_en = connector->pinfo->dsc_parms.dsc_en;
	tmg->tmg_mode = pinfo->display_type;
	tmg->vg_en = 0;
	tmg->sbs_en = pinfo->dual_port;
	tmg->vg_dpmode = 0;
	tmg->partial_en = 0;
	tmg->cmd_wait_data_en  = DPU_CMD_WAITE_DATA_CTRL;
	tmg->ipi_clk = pinfo->pixel_clk_rate;
	DPU_DEBUG("ipi_clk: %d\n", tmg->ipi_clk);

	tmg->fps_base = timing->framerate;
	tmg->fps_update = timing->framerate;
	tmg->current_base = 0;
	tmg->te_sel = TMG_TE_FROM_GPIO;
	tmg->base.base0.hsa = timing->hpw;
	tmg->base.base0.hbp = timing->hbp;
	tmg->base.base0.hfp = timing->hfp;
	tmg->base.base0.hact = timing->hdisplay;

	tmg->base.base0.vsa = timing->vpw;
	tmg->base.base0.vbp = timing->vbp;
	tmg->base.base0.vfp = timing->vfp;
	tmg->base.base0.ext_vfp = timing->ext_vfp;
	tmg->base.base0.vact = timing->vdisplay;

	tmg->format = dsc_en ? DSI_FMT_DSC : DSI_FMT_RGB888;

	tmg->vrr_mode = CMD_MODE_MANUAL_VRR;
	tmg->vrr_cmd.cmd_skip_te_next = 0;
	tmg->vrr_en = 0;
	tmg->ddic_vact_det_thre = tmg->base.base0.vact / 2;

	tmg->vg.pat_sel = 1;
	tmg->vg.user_pattern = 0xFFFFFF;
	tmg->cmdlist_flag = true;
}

static void display_to_obuf(struct dsi_tmg_cfg *tmg_cfg, int blk_id,
	struct obuf_parms *obuf_cfg)
{
	obuf_cfg->obuf_id = blk_id;
	obuf_cfg->split_en = tmg_cfg->sbs_en;
	obuf_cfg->obufen = dsi_flow_tmg_obufen_get(blk_id, tmg_cfg->sbs_en);
	obuf_cfg->core_fm_timing_en = 1;

	dsi_flow_tmg_obuf_level_get(tmg_cfg, obuf_cfg);
}

static void dsi_tmg_init(struct connector *connector)
{
	struct dsi_tmg_cfg cfg = {0};
	struct obuf_parms obuf_cfg = {0};
	struct tmg_hw_res hw = {0};
	struct tmg_hw_res hw_bind = {0};

	get_dsi_tmg_hw(connector, &hw);
	display_to_tmg(connector, &cfg);
	display_to_obuf(&cfg, hw.tmg_blk.blk_id, &obuf_cfg);

	dsi_hw_tmg_obufen_config(&hw.obuf_blk, &obuf_cfg);
	dsi_hw_tmg_obuf_level_config(&hw.obuf_blk, &obuf_cfg);
	dsi_hw_tmg_init(&hw.tmg_blk, &cfg);
	dsi_hw_tmg_enable(&hw.tmg_blk);

	if (connector->bind_connector) {
		get_dsi_tmg_hw(connector->bind_connector, &hw_bind);
		display_to_tmg(connector, &cfg);
		display_to_obuf(&cfg, hw_bind.tmg_blk.blk_id, &obuf_cfg);

		dsi_hw_tmg_obufen_config(&hw_bind.obuf_blk, &obuf_cfg);
		dsi_hw_tmg_obuf_level_config(&hw_bind.obuf_blk, &obuf_cfg);
		dsi_hw_tmg_init(&hw_bind.tmg_blk, &cfg);
		dsi_hw_tmg_enable(&hw_bind.tmg_blk);
	}
}

static int32_t dsi_ctrl_enable(struct connector *connector, struct dsi_ctrl_cfg *cfg)
{
	struct dsi_ctrl_hw_blk hw = {0};
	struct dsi_ctrl_hw_blk hw_bind = {0};
	int32_t ret;

	get_dsi_ctrl_hw(connector, &hw);
	ret = dsi_hw_ctrl_enable(&hw, cfg);
	dsi_hw_sctrl_vg_en(hw.sctrl_blk, cfg);

	if (connector->bind_connector) {
		get_dsi_ctrl_hw(connector->bind_connector, &hw_bind);
		ret = dsi_hw_ctrl_enable(&hw_bind, cfg);
		dsi_hw_sctrl_vg_en(hw_bind.sctrl_blk, cfg);
	}
	return ret;
}

void mipi_dsi_init(struct platform_device *pdev, struct connector *connector, struct dsi_ctrl_cfg *ctrl_cfg)
{
	struct dsi_ctrl_hw_blk hw = {0};
	struct dsi_ctrl_hw_blk hw_bind = {0};
	int32_t ret;

	get_dsi_ctrl_hw(connector, &hw);

	ret = dsi_hw_init(&hw, ctrl_cfg);
	if (ret)
		DPU_ERROR("dsi ctrl init failled\n");

	if (connector->bind_connector) {
		get_dsi_ctrl_hw(connector->bind_connector, &hw_bind);
		ret = dsi_hw_init(&hw_bind, ctrl_cfg);
		if (ret)
			DPU_ERROR("dsi ctrl init failled\n");
	}

	if (pipeline_next_ops_handle(pdev, "need_reset_after_lp11", connector->id, NULL)) {
		DPU_DEBUG("reset_after_lp11\n");
		pipeline_next_ops_handle(pdev, "panel_reset_flush", connector->id, NULL);
	}

	dsi_hw_wait_ready(&hw, ctrl_cfg);

	if (connector->bind_connector) {
		get_dsi_ctrl_hw(connector->bind_connector, &hw_bind);
		dsi_hw_wait_ready(&hw_bind, ctrl_cfg);
	}

	DPU_INFO("mipi_dsi_init success!\n");
}

static int32_t mipi_dsi_on(struct platform_device *pdev, struct connector *connector, uint32_t scene_id)
{
	struct dsi_ctrl_cfg ctrl_cfg = {0};

	DPU_DEBUG("conn id:%u +\n", connector->id);

	pipeline_next_on(pdev, &connector->id);

	display_to_dsi(connector, &ctrl_cfg);

	mipi_dsi_init(pdev, connector, &ctrl_cfg);

	pipeline_next_ops_handle(pdev, "lcd_send_initial_cmd", connector->id, NULL);

	pipeline_next_ops_handle(pdev, "lcd_panel_power_reg_read", connector->id, NULL);

	pipeline_next_ops_handle(pdev, "update_lockdown_info", connector->id, NULL);

	pipeline_next_ops_handle(pdev, "update_wp_info", connector->id, NULL);

	pipeline_next_ops_handle(pdev, "lcd_send_timing_switch_cmd", connector->id, NULL);

	dsi_ctrl_enable(connector, &ctrl_cfg);

	dsi_tmg_init(connector);

	DPU_DEBUG("-\n");

	return 0;
}

static int32_t mipi_dsi_off(struct platform_device *pdev, struct connector *connector, uint32_t scene_id)
{
	DPU_DEBUG("conn id:%u+\n", connector->id);

	pipeline_next_ops_handle(pdev, "lcd_send_display_off_cmd", connector->id, NULL);
	pipeline_next_off(pdev, &connector->id);

	DPU_DEBUG("conn id:%u-\n", connector->id);
	return 0;
}

int32_t mipi_set_backlight(struct platform_device *pdev, uint32_t id, void *value)
{
	pipeline_next_ops_handle(pdev, "set_backlight", id, value);
	return 0;
}

int get_conn_phy_info(struct connector *connector)
{
	int32_t offset;
	void *fdt;
	int ret;
	const char *hw_platform;
	uint32_t ppi_width;

	if (!connector) {
		DPU_ERROR("connector is null\n");
		return -1;
	}
	fdt = dpu_get_fdt();
	if (!fdt) {
		DPU_ERROR("dpu_get_fdt fail\n");
		return -1;
	}

	offset = dpu_get_fdt_offset(fdt, PHY_DTS_PATH);
	if (offset < 0) {
		DPU_ERROR("get invalid offset, path:%a\n", PHY_DTS_PATH);
		return -1;
	}

	ret = dpu_dts_parse_string(fdt, offset, "hw-platform", &hw_platform);
	if (ret < 0) {
		DPU_ERROR("parse dsi hw-platform failed\n");
		return -1;
	} else if (!dpu_str_cmp(hw_platform, "snps_asic")) {
		connector->phy_sel = SNPS_CDPHY_ASIC;
	} else {
		DPU_ERROR("get invalid hw-platform:%s\n", hw_platform);
		return -1;
	}

	ret = dpu_dts_parse_u32(fdt, offset, "ppi-width", &ppi_width);
	if (ret) {
		DPU_ERROR("parse ppi-width failed\n");
		return -1;
	}

	switch (ppi_width) {
	case 8:
		connector->ppi_width = PHY_PPI_WIDTH_8BIT;
		break;
	case 16:
		connector->ppi_width = PHY_PPI_WIDTH_16BIT;
		break;
	case 32:
		connector->ppi_width = PHY_PPI_WIDTH_32BIT;
		break;
	default:
		DPU_ERROR("get invalid ppi_width:%s\n", ppi_width);
		return -1;
	}
	DPU_DEBUG("phy hw-platform:%a, ppi-width:%u\n",
			hw_platform, ppi_width);

	return 0;
}

void dpu_get_dsi_iomem_base(struct dpu_hw_blk *hw_blk, enum CONN_BLK_TYPE blk_type, const char *path)
{
	uint32_t reg[DSI_REG_ARRAY_SIZE_MAX] = { 0 };
	uint32_t reg_array_size;
	int32_t offset;
	void *fdt;
	int ret;
	struct dpu_iomem *dpu_mem;

	fdt = dpu_get_fdt();
	if (!fdt) {
		DPU_ERROR("dpu_get_fdt fail\n");
		return;
	}

	offset = dpu_get_fdt_offset(fdt, path);
	if (offset < 0) {
		DPU_ERROR("get invalid offset, path:%a\n", path);
		return;
	}

	ret = dpu_dts_parse_u32_array(fdt, offset, "reg", reg);
	if (offset < 0) {
		DPU_ERROR("parse reg array failed\n");
		return;
	}

	reg_array_size = dpu_dts_get_u32_array_size(fdt, offset, "reg");
	if (reg_array_size >= DSI_REG_ARRAY_SIZE_MAX) {
		DSI_ERROR("get invalid reg array size %d\n", reg_array_size);
		return;
	}

	if (blk_type == BLK_DSI_SCTRL_WRAP) {
		hw_blk->iomem_base = reg[9];
		hw_blk->blk_offset = 0;
		hw_blk->blk_len = reg[11];
	} else if (blk_type == BLK_DSI_SCTRL_TOP || blk_type == BLK_DSI_SCTRL) {
		hw_blk->iomem_base = reg[5];
		hw_blk->blk_offset = 0;
		hw_blk->blk_len = reg[7];
	} else if (blk_type == BLK_PHY || blk_type == BLK_DSI_CTRL || blk_type == BLK_OBUF){
		hw_blk->iomem_base = reg[1];
		hw_blk->blk_offset = 0;
		hw_blk->blk_len = reg[3];
	} else if (blk_type == BLK_TMG) {
		dpu_mem = get_dpu_mem();
		hw_blk->iomem_base = dpu_mem->base;
		hw_blk->blk_offset = reg[1];
		hw_blk->blk_len = reg[3];
	}

	DPU_DEBUG("blk_id:%u, iomem_base:0x%x, blk_offset:0x%x, blk_len:0x%x\n",
			hw_blk->blk_id, hw_blk->iomem_base, hw_blk->blk_offset, hw_blk->blk_len);
	return;
}

void mipi_ops_set_up(struct connector *connector)
{
	get_mipi_hw_res(connector);

	connector->on = mipi_dsi_on;
	connector->off = mipi_dsi_off;
}

void mipi_ops_remove(struct connector *connector)
{
	connector->on = NULL;
	connector->off = NULL;
}

uint32_t dsi_ipi_clk_mode_get(struct dpu_power_panel_info *pinfo)
{
	enum dsi_ipi_clk_mode mode;

	if (pinfo->ipi_pll_sel == DSI_PIXEL_CLOCK_DPU_PLL) {
		if (pinfo->dual_port)
			mode = DSI_IPI_BACKUP_DUAL_PORT;
		else
			mode = (pinfo->connector_id == 0) ? DSI_IPI_BACKUP_PORT0 : DSI_IPI_BACKUP_PORT1;
	} else {
		if (pinfo->dual_port)
			mode = DSI_IPI_MAIN_DUAL_PORT;
		else
			mode = (pinfo->connector_id == 0) ? DSI_IPI_MAIN_PORT0 : DSI_IPI_MAIN_PORT1;
	}

	return mode;
}
