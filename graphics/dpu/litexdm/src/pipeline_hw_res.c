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
#include "pipeline_hw_res.h"
#include "dpu_log.h"

extern struct pipeline_hw_res g_pipeline_hw_res[SCENE_ID_MAX];

static int g_scene_id_array[SCENE_ID_MAX] = {-1};
static uint32_t g_scene_id_size = 0;
static bool g_comp_used[MIXER_CNT] = {false};
static bool g_conn_used[CONNECTOR_MAX] = {false};

void dpu_init_scene_id_array()
{
	int i;

	for (i = 0; i < SCENE_ID_MAX; i++) {
		g_scene_id_array[i] = -1;
	}
}

void dpu_free_scene_id(uint32_t scene_id, int32_t external_con_id)
{
	int i;

	if (external_con_id > 0) {
		g_conn_used[external_con_id] = false;
	}

	g_comp_used[g_pipeline_hw_res[scene_id].comp_id] = false;
	g_conn_used[g_pipeline_hw_res[scene_id].conn_id] = false;

	for (i = 0; i < SCENE_ID_MAX; i++) {
		if (g_scene_id_array[i] == scene_id) {
			g_scene_id_array[i] = -1;
			g_scene_id_size--;
			break;
		}
	}
}

int dpu_alloc_scene_id(int32_t mixer_id, uint32_t connector_id, int32_t external_con_id)
{
	int i;
	int scene_id = -1;
	int res_conn_id = 0;
	int res_comp_id = 0;
	bool is_wb_con = (connector_id == CONNECTOR_WB0) || (connector_id == CONNECTOR_WB1);

	if (external_con_id > 0 && external_con_id < CONNECTOR_MAX) {
		g_conn_used[external_con_id] = true;
	}

	for (i = 0; i < SCENE_ID_MAX; i++) {
		res_conn_id = g_pipeline_hw_res[i].conn_id;
		res_comp_id = g_pipeline_hw_res[i].comp_id;

		if (connector_id != res_conn_id) {
			continue;
		}

		/* mixer_id equals -1 means auto alloc scene id */
		if (mixer_id >= 0 && mixer_id != res_comp_id) {
			continue;
		}

		if (!g_conn_used[res_conn_id] && (!g_comp_used[res_comp_id] || is_wb_con)) {
			g_comp_used[res_comp_id] = true;
			g_conn_used[res_conn_id] = true;
			scene_id = i;
			break;
		}

	}

	if (scene_id == -1) {
		DPU_INFO("alloc con id %u, ext con id %d fail\n", connector_id, external_con_id);
		g_conn_used[external_con_id] = false;
		return -1;
	}

	for (i = 0; i < SCENE_ID_MAX; i++) {
		if (g_scene_id_array[i] == -1) {
			g_scene_id_array[i] = scene_id;
			g_scene_id_size = i + 1;
			break;
		}
	}

	DPU_DEBUG("connector id %u, alloc scene id %d, size %u\n", connector_id, scene_id, g_scene_id_size);
	return scene_id;
}

int *dpu_get_scene_id_array(uint32_t *out_size)
{
	*out_size = g_scene_id_size;
	return g_scene_id_array;
}

static bool is_hw_res_existed(struct hw_list hw_list_t, uint32_t hw_id)
{
	uint32_t i;

	for (i = 0; i < hw_list_t.res_num; i++) {
		if (hw_id == hw_list_t.res_list[i])
			return true;
	}
	return false;
}

struct hw_list get_support_conn_res(void)
{
	struct hw_list conn_hw_list = {0};
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(g_pipeline_hw_res); i++) {
		struct pipeline_hw_res hw_res = g_pipeline_hw_res[i];
		if (is_hw_res_existed(conn_hw_list, hw_res.conn_id))
			continue;
		conn_hw_list.res_list[conn_hw_list.res_num++] = hw_res.conn_id;
	}
	return conn_hw_list;
}

struct hw_list get_support_comp_res(void)
{
	struct hw_list comp_hw_list = {0};
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(g_pipeline_hw_res); i++) {
		struct pipeline_hw_res hw_res = g_pipeline_hw_res[i];
		if (is_hw_res_existed(comp_hw_list, hw_res.comp_id))
			continue;
		comp_hw_list.res_list[comp_hw_list.res_num++] = hw_res.comp_id;
	}
	return comp_hw_list;
}

uint32_t get_conn_id_from_scene_id(uint32_t scene_id)
{
	return g_pipeline_hw_res[scene_id].conn_id;
}

uint32_t get_comp_id_from_scene_id(uint32_t scene_id)
{
	return g_pipeline_hw_res[scene_id].comp_id;
}

bool is_dsi_connector(uint32_t scene_id)
{
	uint32_t conn_id = g_pipeline_hw_res[scene_id].conn_id;
	return ((conn_id == CONNECTOR_DSI0) || (conn_id == CONNECTOR_DSI1)) ? true : false;
}

bool is_wb_connector(uint32_t scene_id)
{
	uint32_t conn_id = g_pipeline_hw_res[scene_id].conn_id;
	return ((conn_id == CONNECTOR_WB0) || (conn_id == CONNECTOR_WB1)) ? true : false;
}

bool is_offline_scene(uint32_t scene_id)
{
	return g_pipeline_hw_res[scene_id].scene_type == OFFLINE_SCENE;
}
