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

#include "osal.h"
#include "litexdm.h"
#include "pipeline_hw_res.h"
#include "dpu_comp_mgr.h"
#include "dpu_conn_mgr.h"
#include "dpu_power.h"
#include "panel_mgr.h"
#include "dpu_lcd_type.h"
#include "dpu_log.h"
#include "dpu_res_mgr.h"

static struct dpu_ops g_dpu_ops;
static bool g_is_dpu_inited;

static int32_t dpu_scene_power_on(struct dpu_frame *frame)
{
	int32_t ret;

	frame->profile_id = g_dpu_ops.profile_id;
	frame->volt_level = g_dpu_ops.volt_level;
	frame->volt_val = g_dpu_ops.volt_val;

	ret = comp_mgr_power_on(frame);
	if (ret) {
		DPU_ERROR("scene:%u profile_id:%u comp_mgr_on failed\n",
				g_dpu_ops.scene_id, g_dpu_ops.profile_id);
		return -1;
	}

	return 0;
}

static int32_t dpu_scene_enable(struct dpu_frame *frame)
{
	int32_t ret;

	ret = comp_mgr_enable(frame);
	if (ret) {
		DPU_ERROR("scene:%u comp_mgr_on failed\n", frame->scene_id);
		return -1;
	}

	return 0;
}

static int32_t dpu_scene_power_off(struct dpu_frame *frame)
{
	int32_t ret;

	ret = comp_mgr_power_off(frame);

	return ret;
}

static int32_t dpu_scene_present(struct dpu_frame *frame)
{
	return comp_mgr_present(frame);
}

static int32_t dpu_get_panel_info(struct panel_base_info *out_pinfo, uint32_t scene_id)
{
	return comp_mgr_get_panel_info(out_pinfo, scene_id);
}

static int32_t dpu_scene_ops_handle(char *ops_type, void *data)
{
	return 0;
}

static int32_t dpu_dump_info(struct dpu_frame *frame, bool debug_en)
{
	return composer_dump(frame, debug_en);
}

static bool is_dpu_scene_power_on()
{
	return is_comp_mgr_power_on();
}

static int32_t dpu_scene_display_off_one_panel(enum PANEL_ID panel_id)
{
	uint32_t scene_id, conn_id;
	struct comp_mgr *comp_mgr;
	int ret;

	scene_id = get_panel_scene_id(panel_id);
	conn_id = get_conn_id_from_scene_id(scene_id);

	comp_mgr = comp_mgr_get();
	if (!comp_mgr) {
		DPU_ERROR("display_off: comp_mgr is null\n");
		return -1;
	}

	ret = pipeline_next_ops_handle(comp_mgr->pdev, "lcd_send_display_off_cmd",
			conn_id, NULL);
	if (ret) {
		DPU_ERROR("display_off: failed for panel_id=%d, ret=%d\n", panel_id, ret);
		return ret;
	}

	DPU_INFO("display_off (panel_id=%d) success\n", panel_id);
	return 0;
}

static int32_t dpu_scene_display_off(void)
{
	int32_t ret = 0;

	DPU_INFO("display_off before reboot\n");

	if (!g_is_dpu_inited) {
		DPU_ERROR("display_off: dpu not initialized\n");
		return -1;
	}

	/* primary panel */
	ret = dpu_scene_display_off_one_panel(PANEL_PRIMARY);
	if (ret)
		return ret;

	/* secondary panel (dual-screen) */
	if (is_dual_dsi_display_used()) {
		DPU_INFO("display_off: dual-screen, sending to secondary panel\n");
		ret = dpu_scene_display_off_one_panel(PANEL_SECONDARY);
		if (ret)
			return ret;
	}

	DPU_INFO("display_off all panel(s) done\n");
	return 0;
}

static void init_dpu_ops(void)
{
	g_dpu_ops.get_scene_ids = dpu_get_scene_id_array;
	g_dpu_ops.power_on = dpu_scene_power_on;
	g_dpu_ops.power_off = dpu_scene_power_off;
	g_dpu_ops.enable = dpu_scene_enable;
	g_dpu_ops.present = dpu_scene_present;
	g_dpu_ops.get_panel_info = dpu_get_panel_info;
	g_dpu_ops.ops_handle = dpu_scene_ops_handle;
	g_dpu_ops.dump_info = dpu_dump_info;
	g_dpu_ops.update_dts_info = dpu_update_dts_info;
	g_dpu_ops.is_power_on = is_dpu_scene_power_on;
	g_dpu_ops.display_off = dpu_scene_display_off;
}

uint32_t dpu_get_boot_up_profile()
{
	struct panel_drv_private *priv;
	struct panel_dev *panel;
	uint32_t bootup_profile;

	panel = get_panel_dev(PANEL_PRIMARY);
	if (!panel) {
		DPU_ERROR("failed to get panel dev, set bootup profile to PROFILE_0\n");
		return DPU_PROFILE_0;
	}

	priv = to_panel_priv(platform_get_drvdata(panel->pdev));
	bootup_profile = priv->base.bootup_profile;
	DPU_DEBUG("get bootup profile %d\n", bootup_profile);

	return bootup_profile;
}

static int32_t dpu_mgrs_init(void)
{
	int32_t ret;

	init_dpu_ops();

	ret = dpu_res_mgr_init();
	dpu_check_and_return(ret != 0, ret, "res mgr init failed\n");

	ret = dpu_comp_mgr_init();
	dpu_check_and_return(ret != 0, ret, "dpu_comp_mgr_init failed\n");

	ret = dpu_conn_mgr_init();
	dpu_check_and_return(ret != 0, ret, "dpu_conn_mgr_init failed\n");

	ret = dpu_panel_mgr_init();
	dpu_check_and_return(ret != 0, ret, "dpu_panel_mgr_init failed\n");

	dpu_power_init();
	dpu_init_scene_id_array();

	return ret;
}

int32_t litexdm_init(void)
{
	int32_t ret;

	DPU_INFO("+\n");
	if (g_is_dpu_inited)
		return 0;

	ret = dpu_mgrs_init();
	dpu_check_and_return(ret != 0, ret, "dpu_mgrs_init failed\n");

	ret = dpu_panel_res_register();
	dpu_check_and_return(ret != 0, ret, "get_lcd_type failed\n");

	g_dpu_ops.profile_id = 0;
	g_dpu_ops.volt_level = 0;
	g_dpu_ops.volt_val = 0;
	g_dpu_ops.scene_id = get_panel_scene_id(PANEL_PRIMARY);

	g_is_dpu_inited = true;
	DPU_INFO("-\n");
	return ret;
}

struct dpu_ops *get_dpu_ops(void)
{
	return (g_is_dpu_inited) ? &g_dpu_ops : NULL;
}
