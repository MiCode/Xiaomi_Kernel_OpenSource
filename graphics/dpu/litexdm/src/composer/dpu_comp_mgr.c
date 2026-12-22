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

#include <stddef.h>
#include "osal.h"
#include <string.h>

#include "platform_device.h"
#include "pipeline_hw_res.h"
#include "dpu_hw_power_ops.h"
#include "dpu_comp_mgr.h"
#include "dpu_pipeline.h"
#include "dpu_comp_dev.h"
#include "dpu_log.h"
#include "panel_mgr.h"
#include "dpu_res_mgr.h"
#include "dpu_present.h"
#include "dpu_hw_outctrl.h"
#include "dpu_power.h"

static struct comp_mgr g_comp_mgr;

struct composer *get_composer(uint32_t comp_id)
{
	if (comp_id >= MIXER_CNT) {
		DPU_ERROR("comp_id %u out of bounds\n", comp_id);
		return NULL;
	}
	return g_comp_mgr.comp_list[comp_id];
}

uint32_t composer_dump(struct dpu_frame *frame, bool debug_en)
{
	struct composer *composer = NULL;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_wb_scaler *hw_wb_scaler;
	struct dpu_hw_wb *hw_wb;
	struct dpu_hw_blk *hw_blk;
	struct connector *conn;
	uint32_t conn_id;
	uint32_t comp_id;
	uint32_t wb_id;

	comp_id = get_comp_id_from_scene_id(frame->scene_id);
	composer = get_composer(comp_id);

	conn_id = get_conn_id_from_scene_id(frame->scene_id);
	conn = get_connector(conn_id);
	dpu_check_and_return(!composer || !conn, -1, "composer or conn is null\n");

	if (debug_en) {
		wb_id = (conn_id == CONNECTOR_WB0) ? 0 : 1;
		hw_blk = get_hw_blk(BLK_WB_TOP, wb_id);
		hw_wb_top = to_dpu_hw_wb_top(hw_blk);

		hw_blk = get_hw_blk(BLK_WB, wb_id);
		hw_wb = to_dpu_hw_wb(hw_blk);

		hw_blk = get_hw_blk(BLK_WB_SCALER, wb_id);
		hw_wb_scaler = to_dpu_hw_wb_scaler(hw_blk);

		if (composer->hw_mixer)
			dpu_hw_blk_reg_dump(&composer->hw_mixer->hw);

		if (composer->hw_scene_ctl)
			dpu_hw_blk_reg_dump(&composer->hw_scene_ctl->hw);

		if (composer->postpq.hw_post_pipe_top)
			dpu_hw_blk_reg_dump(&composer->postpq.hw_post_pipe_top->hw);

		if (composer->hw_dsc)
			dpu_hw_blk_reg_dump(&composer->hw_dsc->hw);

		 if (hw_wb_top)
			dpu_hw_blk_reg_dump(&hw_wb_top->hw);

		if (hw_wb)
			dpu_hw_blk_reg_dump(&hw_wb->hw);

		if (hw_wb_scaler)
			dpu_hw_blk_reg_dump(&hw_wb_scaler->hw);
	}

	if (conn->status_dump)
		return conn->status_dump(&conn->tmg_hw_res.tmg_blk);
	else
		return dpu_post_pipe_top_crc_read(composer);
}

bool is_comp_mgr_power_on()
{
	struct dpu_power_mgr *pwr_mgr;

	pwr_mgr = dpu_get_power_mgr();
	return pwr_mgr->dpu_power_cnt != 0;
}

static struct dpu_panel_info *get_panel_info(uint32_t scene_id)
{
	struct list_head *pos = NULL;
	uint32_t conn_id;

	conn_id = get_conn_id_from_scene_id(scene_id);

	list_for_each(pos, &g_comp_mgr.panel_list) {
		struct panel_info_entry *pinfo_entry = container_of(pos, struct panel_info_entry, list);
		dpu_check_and_return((!pinfo_entry || !pinfo_entry->pinfo), NULL,
			"pinfo_entry or pinfo is null\n");

		DPU_DEBUG("pinfo_entry->pinfo->connector_id = %d\n", pinfo_entry->pinfo->connector_id);
		if ((pinfo_entry->pinfo->connector_id == conn_id) ||
			(pinfo_entry->pinfo->external_connector_id == conn_id)) {
				return pinfo_entry->pinfo;
		}
	}

	DPU_ERROR("scene_id = %d, conn_id = %d\n", scene_id, conn_id);
	return NULL;
}

int32_t dpu_get_single_power_panel_info(struct dpu_power_panel_info *ppinfo,
	uint32_t connector_id)
{
	struct dpu_panel_info *pinfo;
	struct connector *connector;

	connector = get_connector(connector_id);
	pinfo = connector->pinfo;

	dpu_check_and_return(!pinfo, -1, "get panel info failed\n");

	ppinfo->connector_id = pinfo->connector_id;
	ppinfo->dsc_en = pinfo->dsc_en;
	ppinfo->spr_en = pinfo->spr_en;
	ppinfo->dual_port = pinfo->dual_port;
	ppinfo->ipi_pll_sel = pinfo->ipi_pll_sel;
	ppinfo->lowpower_ctrl = pinfo->lowpower_ctrl;
	ppinfo->pixel_clk_rate = pinfo->pixel_clk_rate;

	return 0;
}

int32_t dpu_get_power_panel_info(struct dpu_power_panel_info *ppinfo,
	struct dpu_frame *frame)
{
	int *scene_ids = NULL;
	int dsi_cnt = 0;
	int i;
	uint32_t size;
	struct dpu_panel_info *pinfo;

	dpu_check_and_return(!ppinfo || !frame, -1, "get panel info failed\n");

	pinfo = get_panel_info(frame->scene_id);
	dpu_check_and_return(!pinfo, -1, "get pinfo failed\n");

	ppinfo->connector_id = pinfo->connector_id;
	ppinfo->dual_port = pinfo->dual_port;
	ppinfo->spr_en = pinfo->spr_en;
	ppinfo->ipi_pll_sel = pinfo->ipi_pll_sel;
	ppinfo->pixel_clk_rate = pinfo->pixel_clk_rate;

	pinfo = NULL;

	scene_ids = dpu_get_scene_id_array(&size);
	dpu_check_and_return(!scene_ids, -1, "get scene id array failed\n");

	/* Get the highest common power requirements based on all panel */
	for (i = 0; i < size; i++) {
		if (is_dsi_connector(scene_ids[i])) {
			dsi_cnt++;
		}
		pinfo = get_panel_info(scene_ids[i]);
		if (pinfo) {
			ppinfo->dsc_en |= pinfo->dsc_en;
			ppinfo->lowpower_ctrl |= pinfo->lowpower_ctrl;
		}
	}

	DPU_DEBUG("connector_id %d\n", ppinfo->connector_id);
	DPU_DEBUG("dual_port %d\n", ppinfo->dual_port);
	DPU_DEBUG("ipi_pll_sel %d\n", ppinfo->ipi_pll_sel);
	DPU_DEBUG("pixel_clk_rate %d\n", ppinfo->pixel_clk_rate);
	DPU_DEBUG("dsc_en %d\n", ppinfo->dsc_en);
	DPU_DEBUG("lowpower_ctrl 0x%x\n", ppinfo->lowpower_ctrl);

	return 0;
}

static int32_t composer_ops_set_up(struct composer *composer, struct dpu_frame *frame)
{
	DPU_DEBUG("comp:%u\n", composer->id);

	composer->enable = composer_enable;
	if (is_offline_scene(frame->scene_id))
		composer->present = dpu_offline_present;
	else
		composer->present = dpu_online_present;

	if (frame->postpq_enable)
		dpu_mixer_color_postpq_init(&composer->postpq, frame->post_color);

	return 0;
}

static int32_t get_dsc_id_from_composer(uint32_t id)
{
	int32_t dsc_id = 0;

	if (id == MIXER_0) {
		dsc_id = DSC0_P0;
	} else if (id == MIXER_1) {
		dsc_id = DSC0_P1;
	} else if (id == MIXER_2) {
		dsc_id = DSC1_P0;
	} else {
		dsc_id = -1;
	}

	return dsc_id;
}

static int32_t composer_resource_get(struct composer *composer, uint32_t scene_id)
{
	struct dpu_hw_blk *hw_blk;
	int32_t ret;
	uint32_t conn_id;
	int32_t dsc_id;

	conn_id = get_conn_id_from_scene_id(scene_id);

	DPU_DEBUG("composer->id:%u, conn_id:%u, scene_id:%u\n",
		composer->id, conn_id, scene_id);
	composer->scene_id = scene_id;

	composer->pinfo = get_panel_info(scene_id);
	dpu_check_and_return(!composer->pinfo, -1, "get panel info failed\n");

	hw_blk = get_hw_blk(BLK_MIXER, composer->id);
	dpu_check_and_return(!hw_blk, -1, "get mixer blk failed\n");
	composer->hw_mixer = to_dpu_hw_mixer(hw_blk);

	dsc_id = get_dsc_id_from_composer(composer->id);
	if (dsc_id != -1) {
		DPU_DEBUG("dsc id: %d\n", dsc_id);
		hw_blk = get_hw_blk(BLK_DSC, dsc_id);
		dpu_check_and_return(!hw_blk, -1, "get dsc blk failed\n");
		composer->hw_dsc = to_dpu_hw_dsc(hw_blk);
	}

	hw_blk = get_hw_blk(BLK_SCENE_CTL, composer->id);
	dpu_check_and_return(!hw_blk, -1, "get scene ctrl blk failed\n");
	composer->hw_scene_ctl = to_dpu_hw_scene_ctl(hw_blk);

	// only one ctrl top in hardware
	hw_blk = get_hw_blk(BLK_CTL_TOP, 0);
	dpu_check_and_return(!hw_blk, -1, "get ctrl top hw blk failed\n");
	composer->hw_ctl_top = to_dpu_hw_ctl_top(hw_blk);

	hw_blk = get_hw_blk(BLK_POST_PIPE_TOP, composer->id);
	dpu_check_and_return(!hw_blk, -1, "get post pipe top hw blk failed\n");
	composer->hw_post_pipe_top = to_dpu_hw_post_pipe_top(hw_blk);

	if (is_dsi_connector(scene_id)) {
		ret = postpq_hw_blk_resource_get(&composer->postpq, composer->id);
		dpu_check_and_return(ret, -1, "get post pq resource failed\n");
	}

	DPU_DEBUG("comp:%u -\n", composer->id);
	return 0;
}

static void comp_mgr_reset(struct composer *comp)
{
	comp->scene_id = 0;
	comp->pinfo = NULL;
	comp->hw_intr = NULL;
	comp->hw_mixer = NULL;
	comp->hw_ctl_top = NULL;
	comp->hw_scene_ctl = NULL;
	comp->hw_dsc = NULL;

	dpu_mem_set(&comp->hw_outctrl_conn, 0, sizeof(struct dpu_outctrl_conn));
	dpu_mem_set(&comp->postpq, 0, sizeof(struct color_postpq));
	dpu_mem_set(&comp->dsc_cfg, 0, sizeof(struct dpu_dsc_config));
}

int32_t comp_mgr_enable(struct dpu_frame *frame)
{
	struct composer *comp;
	uint32_t scene_id = frame->scene_id;
	uint32_t comp_id;
	int32_t ret;

	DPU_DEBUG("+\n");

	comp_id = get_comp_id_from_scene_id(scene_id);
	comp = get_composer(comp_id);
	dpu_check_and_return(!comp, -1, "comp is null\n");

	comp_mgr_reset(comp);

	composer_ops_set_up(comp, frame);
	ret = composer_resource_get(comp, scene_id);
	dpu_check_and_return(ret != 0, -1, "comp resource get failed\n");

	conn_mgr_prepare(scene_id);

	if (comp->enable) {
		ret = comp->enable(comp);
		if (ret) {
			DPU_ERROR("comp:%u on fail\n", comp_id);
			return -1;
		}
	}

	DPU_DEBUG("comp:%u -\n", comp_id);
	return 0;
}

int32_t comp_mgr_power_on(struct dpu_frame *frame)
{
	struct dpu_power_mgr *pwr_mgr;
	uint32_t conn_id;
	int ret;

	dpu_check_and_return(!frame, -1, "frame is null\n");

	pwr_mgr = dpu_get_power_mgr();

	ret = dpu_get_power_panel_info(&pwr_mgr->power_pinfo, frame);
	dpu_check_and_return(ret != 0, -1, "dpu_get_power_panel_info failed\n");

	pwr_mgr->profile_id = frame->profile_id;
	pwr_mgr->volt_level = frame->volt_level;
	pwr_mgr->volt_val = frame->volt_val;

	conn_id = get_conn_id_from_scene_id(frame->scene_id);

	dpu_check_and_return(pwr_mgr->platform_ops == NULL, -1,
			"pwr_mgr->platform_ops is NULL\n");
	pwr_mgr->dpu_power_cnt++;
	if (pwr_mgr->dpu_power_cnt == 1) {
		DPU_DEBUG("do dpu power on\n");
		ret = dpu_power_on(pwr_mgr);
		dpu_check_and_return(ret != 0, -1, "dpu power on fail\n");
	}

	DPU_INFO("dpu power on success, cnt %d\n", pwr_mgr->dpu_power_cnt);

	if (is_dsi_connector(frame->scene_id)) {
		pwr_mgr->dsi_power_cnt++;
		if (pwr_mgr->dsi_power_cnt == 1) {
			DPU_DEBUG("do dsi power on\n");
			ret = dsi_power_on(pwr_mgr);
			dpu_check_and_return(ret != 0, -1, "dsi power on fail\n");
		}

		DPU_INFO("dsi power on success, cnt %d\n", pwr_mgr->dsi_power_cnt);

		pwr_mgr->conn_power_cnt_list[conn_id]++;
		if (pwr_mgr->conn_power_cnt_list[conn_id] == 1) {
			dpu_ipi_clk_enable(pwr_mgr);

			/* Open on and init the rear module */
			pipeline_next_on(g_comp_mgr.pdev, &frame->scene_id);
		}
	}

	return 0;
}

int32_t comp_mgr_power_off(struct dpu_frame *frame)
{
	struct dpu_power_mgr *pwr_mgr;
	uint32_t conn_id;
	uint32_t comp_id;
	int ret;

	pwr_mgr = dpu_get_power_mgr();
	comp_id = get_comp_id_from_scene_id(frame->scene_id);
	DPU_DEBUG("comp:%u +\n", comp_id);

	conn_id = get_conn_id_from_scene_id(frame->scene_id);

	pwr_mgr->conn_power_cnt_list[conn_id]--;
	if (pwr_mgr->conn_power_cnt_list[conn_id] == 0) {
		/* Power off the rear module */
		pipeline_next_off(g_comp_mgr.pdev, &frame->scene_id);
	}

	dpu_check_and_return(pwr_mgr->platform_ops == NULL, -1,
			"pwr_mgr->platform_ops is NULL\n");

	pwr_mgr->dpu_power_cnt--;
	if (pwr_mgr->dpu_power_cnt == 0) {
		ret = dpu_power_off(pwr_mgr);
		DPU_INFO("do dpu power off\n");
		dpu_check_and_return(ret != 0, -1, "dpu power off fail\n");
	}

	if (is_dsi_connector(frame->scene_id)) {
		pwr_mgr->dsi_power_cnt--;
		if (pwr_mgr->dsi_power_cnt == 0) {
			ret = dsi_power_off(pwr_mgr);
			DPU_INFO("do dsi power off\n");
			dpu_check_and_return(ret != 0, -1, "dsi power off fail\n");
		}
	}

	return 0;
}

int32_t comp_mgr_present(struct dpu_frame *frame)
{
	struct dpu_power_mgr *pwr_mgr;
	struct composer *comp;
	uint32_t comp_id;
	int32_t ret = 0;

	pwr_mgr = dpu_get_power_mgr();
	if (pwr_mgr->dpu_power_cnt == 0) {
		DPU_WARN("power is not on\n");
		return -1;
	}

	comp_id = get_comp_id_from_scene_id(frame->scene_id);
	DPU_DEBUG("comp:%u +\n", comp_id);

	comp = get_composer(comp_id);
	dpu_check_and_return(!comp, -1, "comp is null\n");

	if (comp->present)
		ret = comp->present(comp, frame);

	if (!is_offline_scene(frame->scene_id)) {
		pipeline_next_ops_handle(g_comp_mgr.pdev, "backlight_power_on",
				get_conn_id_from_scene_id(frame->scene_id), NULL);
		pipeline_next_ops_handle(g_comp_mgr.pdev, "set_backlight",
				get_conn_id_from_scene_id(frame->scene_id), NULL);
	}

	DPU_DEBUG("comp:%u -\n", comp_id);
	return ret;
}

int32_t comp_mgr_get_panel_info(struct panel_base_info *out_pinfo, uint32_t scene_id)
{
	struct composer *comp;
	uint32_t comp_id;

	dpu_check_and_return(!out_pinfo, -1, "out_pinfo is null\n");

	comp_id = get_comp_id_from_scene_id(scene_id);
	comp = get_composer(comp_id);
	dpu_check_and_return(!comp || !comp->pinfo, -1,
			"comp or comp->pinfo is null\n");

	out_pinfo->xres = comp->pinfo->xres;
	out_pinfo->yres = comp->pinfo->yres;
	return 0;
}

int32_t dpu_comp_mgr_init(void)
{
	struct platform_device *this_dev;
	struct hw_list comp_hw_list;
	uint32_t i;

	DPU_DEBUG("+\n");
	this_dev = platform_device_alloc("comp_mgr", 0);
	dpu_check_and_return(!this_dev, -1, "comp mgr dev alloc failed\n");

	INIT_LIST_HEAD(&g_comp_mgr.panel_list);
	g_comp_mgr.pdev = this_dev;
	comp_hw_list = get_support_comp_res();
	for (i = 0; i < comp_hw_list.res_num; i++) {
		struct composer *comp = dpu_mem_alloc(sizeof(*comp));
		dpu_check_and_return(!comp, -1, "comp is null\n");

		comp->id = comp_hw_list.res_list[i];
		comp->parent_dev = this_dev;
		g_comp_mgr.comp_list[i] = comp;
	}

	DPU_DEBUG("-\n");
	return 0;
}

int32_t register_composer(struct platform_device *next_pdev,
	struct dpu_panel_info *panel_info)
{
	struct panel_info_entry *pinfo_entry;
	int32_t ret;

	DPU_DEBUG("+\n");
	dpu_check_and_return(!panel_info, -1, "panel_info is null\n");

	pinfo_entry = dpu_mem_alloc(sizeof(struct panel_info_entry));
	dpu_check_and_return(!pinfo_entry, -1, "panel_info_entry alloc failed\n");

	pinfo_entry->pinfo = panel_info;
	DPU_DEBUG("add panel %a\n", pinfo_entry->pinfo->name);
	list_add_tail(&pinfo_entry->list, &g_comp_mgr.panel_list);
	g_comp_mgr.base.next = next_pdev;

	ret = platform_device_add_data(g_comp_mgr.pdev, &g_comp_mgr.base,
			sizeof(struct dpu_device_base));
	dpu_check_and_return(ret != 0, -1, "comp mgr add data failed\n");

	DPU_DEBUG("-\n");
	return ret;
}

void unregister_composer(uint32_t conn_id)
{
	struct panel_info_entry *pinfo_entry;
	struct list_head *pos, *next_pos;
	struct list_head *list_head;

	DPU_DEBUG("+\n");
	g_comp_mgr.pdev->platform_data = NULL;
	g_comp_mgr.base.next = NULL;

	list_head = &g_comp_mgr.panel_list;
	pos = list_head->next;
	while (pos != list_head) {
		next_pos = pos->next;
		pinfo_entry = container_of(pos, struct panel_info_entry, list);
		dpu_check_and_no_retval(!pinfo_entry, "pinfo_entry or pinfo is null\n");
		if (pinfo_entry->pinfo->connector_id == conn_id) {
			list_del(pos);
			dpu_mem_free(pinfo_entry);
		}
		pos = next_pos;
	}

	DPU_DEBUG("-\n");
}

struct comp_mgr *comp_mgr_get(void)
{
	return &g_comp_mgr;
}
