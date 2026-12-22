// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <linux/spinlock.h>
#include <drm/drm_connector.h>
#include <drm/drm_crtc.h>
#include <drm/drm_mode.h>

#include "dpu_kms.h"
#include "dpu_obuf.h"
#include "dpu_log.h"
#include "dpu_hw_obuf.h"
#include "dsi_hw_tmg_ops.h"

static u32 g_obuf_mem_layout[MAX_OBUF_NUM] = {0};
static bool g_obuf_mem_initialized;

int dpu_obuf_parse_mem_layout(struct platform_device *pdev,
		struct device_node *np)
{
	struct device_node *obuf_layout_node;
	struct device_node *child_node;
	u32 mem_size;
	u32 mem_id;
	u32 obuf_id;
	int i;

	if (g_obuf_mem_initialized) {
		DPU_INFO("obuf mem layout has been initialized\n");
		return 0;
	}

	obuf_layout_node = of_get_child_by_name(np, "obuf_mem_layout");
	if (!obuf_layout_node) {
		DPU_ERROR("node obuf_mem_layout is null\n");
		return -1;
	}

	for_each_child_of_node(obuf_layout_node, child_node) {
		of_property_read_u32(child_node, "index", &obuf_id);
		if (obuf_id < 0 || obuf_id >= MAX_OBUF_NUM) {
			DPU_ERROR("invalid obuf id\n");
			return -1;
		}
		of_property_read_u32(child_node, "mem_size", &mem_size);
		for (i = 0; i < mem_size; i++) {
			of_property_read_u32_index(child_node, "mem_ids", i, &mem_id);
			if (mem_id >= MAX_MEM_NUM)
				DPU_ERROR("invalid obuf mem id %u\n", mem_id);

			g_obuf_mem_layout[obuf_id] |= BIT(mem_id);
		}
	}

	g_obuf_mem_initialized = true;

	return 0;
}

/**
 * dpu_obuf_get_obufen - get obuf mem en by obuf id
 * @client: unused in O3 platform
 * @obuf_id: obuf id of hardware
 */
u32 dpu_obuf_get_obufen(enum dpu_obuf_client client, u32 obuf_id)
{
	return g_obuf_mem_layout[obuf_id];
}

/* obufen do not need update in O3 platform */
u32 dpu_obuf_check_obufen(enum dpu_obuf_client client, bool *obufen_updated)
{
	*obufen_updated = false;
	return 0;
}

/* unused function in O3 platform */
void dpu_obuf_update_obufen_cmt(enum dpu_obuf_client client, bool updated)
{
}

void dpu_obuf_update_obufen_done(enum dpu_obuf_client client)
{
}

void dpu_obuf_scene_trigger_dsi_port(enum dpu_obuf_scene_dsi_port scene)
{
}

void dpu_obuf_scene_trigger_dp_plug(enum dpu_obuf_secne_dp_plug scene)
{
}

void dpu_update_obufen_status(struct drm_crtc *crtc,
		struct drm_crtc_state *old_state)
{
}

bool need_copy_obuf_blk(void)
{
	return false;
}

void dpu_obuf_perf_stat_config(struct dpu_hw_blk *hw, struct obuf_parms *obuf_cfg)
{
	int i = 0;
	int stat_sel = -1;
	u32 max_cnt = 0;
	u32 obuf_depth = 0;

	for (i = 0; i < MAX_MEM_NUM; i++)
		obuf_depth += (GET_BIT_VAL(obuf_cfg->obufen, i) * OBUF_MEMORY_SIZE);

	max_cnt = obuf_depth / 1024 + 1;
	stat_sel = obuf_cfg->obuf_id / 2;

	if (obuf_cfg->obuf_id % 2 == 0) {
		obuf_cfg->cnt_max0 = max_cnt;
		obuf_cfg->stat_sel0 = stat_sel;
	} else {
		obuf_cfg->cnt_max1 = max_cnt;
		obuf_cfg->stat_sel1 = stat_sel;
	}

	dsi_hw_tmg_obuf_perf_stat_config(hw, obuf_cfg);
}

