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

#include "panel_mgr.h"
#include "panel.h"
#include "dpu_lcd_type.h"
#include "dpu_pipeline.h"
#include "dpu_log.h"

static struct panel_mgr g_panel_mgr;
int32_t g_conn_to_panel_table[CONNECTOR_MAX];
int32_t g_panel_to_mixer_table[PANEL_MAX];

static void init_panel_to_mixer_table()
{
	int i;

	for (i = 0; i < PANEL_MAX; i++) {
		g_panel_to_mixer_table[i] = -1;
	}
}

void set_panel_to_mixer_table(uint32_t panel_id, int32_t mixer_id)
{
	if (mixer_id < MIXER_CNT) {
		g_panel_to_mixer_table[panel_id] = mixer_id;
		DPU_INFO("set panel id %d, mixer id %d\n", panel_id, mixer_id);
	}
}

static void init_conn_to_panel_table(void)
{
	dpu_mem_set(g_conn_to_panel_table, CONNECTOR_NONE, sizeof(g_conn_to_panel_table));
}

int32_t get_panel_id(uint32_t connector_id)
{
	return connector_id >= CONNECTOR_MAX ? -1 : g_conn_to_panel_table[connector_id];
}

struct panel_dev *get_panel_dev(uint32_t panel_id)
{
	return panel_id < PANEL_MAX ? g_panel_mgr.panel_list[panel_id] : NULL;
}

bool is_dual_dsi_display_used()
{
	return g_conn_to_panel_table[CONNECTOR_DSI0] != -1 &&
		g_conn_to_panel_table[CONNECTOR_DSI1] != -1;
}

uint32_t get_panel_scene_id(enum PANEL_ID type)
{
	struct panel_drv_private *priv;
	struct panel_dev *panel;

	panel = get_panel_dev(type);
	if (!panel) {
		DPU_ERROR("failed to get panel dev\n");
		return 0;
	}

	priv = to_panel_priv(platform_get_drvdata(panel->pdev));
	DPU_DEBUG("primary_scene_id %d\n", priv->base.scene_id);
	return priv->base.scene_id;
}

static int32_t panel_mgr_ops_handle_parse(struct platform_device *pdev,
		const char *ops_cmd, uint32_t id, void *value)
{
	struct ops_handle_table *ops_handle;
	struct panel_drv_private *priv;
	struct panel_dev *panel_dev;
	int32_t panel_id;
	uint32_t i;

	DPU_DEBUG("connector id:%u +\n", id);

	panel_id = get_panel_id(id);
	dpu_check_and_return(panel_id < 0, -1, "invalid panel id %d\n", panel_id);
	DPU_DEBUG("panel id:%u +\n", panel_id);

	panel_dev = get_panel_dev(panel_id);
	dpu_check_and_return(!panel_dev, -1, "panel_dev is null\n");

	priv = to_panel_priv(platform_get_drvdata(panel_dev->pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	if (priv->is_fake_panel)
		return 0;

	ops_handle = panel_dev->handle_table;
	dpu_check_and_return(!ops_handle, -1, "ops_handle is null\n");
	for (i = 0; i < panel_dev->ops_size; i++) {
		if (!dpu_str_cmp(ops_cmd, ops_handle[i].ops_cmd) && ops_handle[i].handle_func)
			return ops_handle[i].handle_func(panel_dev->pdev, id, value);
	}

	return -1;
}

int32_t register_panel(enum PANEL_ID panel_id, const char *panel_name)
{
	struct platform_device *this_dev;
	struct panel_dev *panel_dev;
	int32_t ret;

	DPU_DEBUG("register %a id:%u +\n", panel_name, panel_id);
	panel_dev = dpu_mem_alloc(sizeof(*panel_dev));
	if (!panel_dev) {
		DPU_ERROR("panel %u dev alloc failed\n", panel_id);
		return -1;
	}
	g_panel_mgr.panel_list[panel_id] = panel_dev;

	this_dev = platform_device_alloc(panel_name, panel_id);
	if (!this_dev) {
		DPU_ERROR("%a id:%u alloc dev failed\n", panel_name, panel_id);
		return -1;
	}

	ret = panel_probe(this_dev);
	if (ret) {
		DPU_ERROR("device add failed\n");
		return -1;
	}
	panel_dev->pdev = this_dev;
	DPU_DEBUG("-\n");
	return ret;
}

static void panel_remove(struct platform_device *pdev)
{
	struct panel_drv_private *priv;

	if (!pdev) {
		DPU_INFO("pdev is null!");
		return;
	}

	DPU_DEBUG("+\n");
	priv = (struct panel_drv_private *)platform_get_drvdata(pdev);

	unregister_connector(priv->base.connector_id);

	g_conn_to_panel_table[priv->base.connector_id] = CONNECTOR_NONE;
	if (priv->base.external_connector_id != CONNECTOR_NONE)
		g_conn_to_panel_table[priv->base.external_connector_id] = CONNECTOR_NONE;
	dpu_free_scene_id(priv->base.scene_id, priv->base.external_connector_id);

	unprepare_panel_data(pdev);
	platform_set_drvdata(pdev, NULL);
	dpu_mem_free(priv);

	DPU_DEBUG("-\n");
}

void unregister_panel(enum PANEL_ID panel_id)
{
	struct panel_dev *panel_dev;
	DPU_DEBUG("+\n");

	panel_dev = g_panel_mgr.panel_list[panel_id];
	panel_remove(panel_dev->pdev);

	dpu_mem_free(panel_dev->pdev);
	g_panel_mgr.panel_list[panel_id] = NULL;
	dpu_mem_free(panel_dev);
	DPU_DEBUG("-\n");
}

int32_t panel_probe(struct platform_device *pdev)
{
	struct panel_drv_private *priv;
	int32_t ret;
	int32_t mixer_id;

	if (!pdev) {
		DPU_INFO("pdev is null!");
		return -1;
	}

	DPU_DEBUG("pdev name:%a, id:%u +\n", pdev->name, pdev->id);
	priv = dpu_mem_alloc(sizeof(*priv));
	if (!priv) {
		DPU_ERROR("alloc failed\n");
		return -1;
	}
	priv->pdev = pdev;
	platform_set_drvdata(pdev, &(priv->base));

	ret = prepare_panel_data(pdev, get_panel_dev(pdev->id));
	if (ret != 0) {
		DPU_ERROR("prepare_panel_data failed\n");
		return -1;
	}

	DPU_DEBUG("connector id %u\n", priv->base.connector_id);

	g_conn_to_panel_table[priv->base.connector_id] = pdev->id;
	if (priv->base.dual_port) {
		g_conn_to_panel_table[priv->base.external_connector_id] = pdev->id;
	}

	mixer_id = g_panel_to_mixer_table[pdev->id];
	priv->base.scene_id = dpu_alloc_scene_id(mixer_id, priv->base.connector_id,
			priv->base.external_connector_id);
	if (priv->base.scene_id < 0)
		return -1;

	ret = register_connector(g_panel_mgr.pdev, &priv->base);
	if (ret != 0) {
		DPU_ERROR("register_connector failed\n");
		return -1;
	}

	return ret;
}

static int32_t panel_mgr_on(struct platform_device *pdev, void *value)
{
	struct panel_drv_private *priv;
	struct panel_dev *panel_dev;
	uint32_t connector_id;
	int32_t panel_id;
	int32_t ret;

	connector_id = *(uint32_t *)value;
	DPU_DEBUG("connector id:%u +\n", connector_id);

	panel_id = get_panel_id(connector_id);
	dpu_check_and_return(panel_id < 0, -1, "invalid panel id\n");

	DPU_DEBUG("panel_id:%u +\n", panel_id);

	panel_dev = get_panel_dev(panel_id);
	dpu_check_and_return(!panel_dev, -1, "panel_dev is null\n");

	priv = to_panel_priv(platform_get_drvdata(panel_dev->pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	if (priv->is_fake_panel)
		return 0;

	if (panel_dev->on) {
		ret = panel_dev->on(panel_dev->pdev);
		if (ret) {
			DPU_ERROR("panel %u on failed\n", panel_id);
			return -1;
		}
	}
	return 0;
}

static int32_t panel_mgr_off(struct platform_device *pdev, void *value)
{
	struct panel_drv_private *priv;
	struct panel_dev *panel_dev;
	uint32_t connector_id;
	int32_t panel_id;
	int32_t ret;

	connector_id = *(uint32_t *)value;
	DPU_DEBUG("connector id:%u +\n", connector_id);

	panel_id = get_panel_id(connector_id);
	dpu_check_and_return(panel_id < 0, -1, "invalid panel id\n");

	panel_dev = get_panel_dev(panel_id);
	dpu_check_and_return(!panel_dev, -1, "panel_dev is null\n");

	priv = to_panel_priv(platform_get_drvdata(panel_dev->pdev));
	dpu_check_and_return(!priv, -1, "priv is null\n");

	if (priv->is_fake_panel)
		return 0;

	if (panel_dev->off) {
		ret = panel_dev->off(panel_dev->pdev);
		if (ret) {
			DPU_ERROR("panel %u off failed\n", panel_id);
			return -1;
		}
	}
	DPU_DEBUG("-\n");
	return 0;
}

int dpu_panel_res_register(void)
{
	int ret;

	/*TODO: need get display1 first on UDP-fold, can recovery when unused */
	ret = dpu_get_lcd_type(DSI_DISPLAY1_DTS_PATH);
	dpu_check_and_return(ret != 0, ret, "get %s fail\n", DSI_DISPLAY1_DTS_PATH);

	ret = dpu_get_lcd_type(DSI_DISPLAY0_DTS_PATH);
	dpu_check_and_return(ret != 0, ret, "get %s fail\n", DSI_DISPLAY0_DTS_PATH);

	return 0;
}

int32_t dpu_panel_mgr_init(void)
{
	struct platform_device *this_dev;
	struct dpu_device_base *base;
	int32_t ret;

	DPU_DEBUG("+\n");
	this_dev = platform_device_alloc("panel_mgr", 0);
	dpu_check_and_return(!this_dev, -1, "conn mgr dev alloc failed\n");

	g_panel_mgr.pdev = this_dev;

	base = &g_panel_mgr.base;
	base->on_func = panel_mgr_on;
	base->off_func = panel_mgr_off;
	base->ops_handle_func = panel_mgr_ops_handle_parse;
	base->next = NULL;

	ret = platform_device_add_data(g_panel_mgr.pdev, &g_panel_mgr.base, sizeof(struct dpu_device_base));
	dpu_check_and_return(ret != 0, ret, "panel mgr add data failed\n");

	init_conn_to_panel_table();
	init_panel_to_mixer_table();

	DPU_DEBUG("-\n");
	return ret;
}
