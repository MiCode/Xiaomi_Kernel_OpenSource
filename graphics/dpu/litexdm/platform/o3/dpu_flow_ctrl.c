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
#include <Library/UpdateDeviceTree.h>
#include <flowctrl_cfg_define.h>

#include "dpu_log.h"
#include "dpu_hw_rch.h"
#include "dpu_hw_obuf.h"
#include "dsi_hw_tmg_ops.h"
#include "pipeline_hw_res.h"
#include "dpu_hw_ub_module_ops.h"

#define MAX_OBUF_NUM 6
#define MAX_MEM_NUM 9
#define OBUF_MEMORY_SIZE 588

static uint32_t g_obuf_mem_layout[MAX_OBUF_NUM] = {0};

void dpu_flow_rdma_lbuf_level_ops_init(struct dpu_hw_rch_ops *ops)
{
	ops->layer_line_buf_level_config = dpu_hw_rch_line_buf_level_config;
}

void dpu_flow_rdma_qos_get(struct rdma_qos_level *cfg, uint32_t scene_id)
{
	const unsigned int (*obuf_arqos_level)[4] = g_dpu_qos_table[DPU_LAYER_RDMA_QOS_LVL_ID].mode_val;

	if (is_offline_scene(scene_id)) {
		cfg->obuf_arqos_level0 = obuf_arqos_level[DPU_NRT_QOS_PAT][0];
		cfg->obuf_arqos_level1 = obuf_arqos_level[DPU_NRT_QOS_PAT][1];
		cfg->obuf_arqos_level2 = obuf_arqos_level[DPU_NRT_QOS_PAT][2];
		cfg->obuf_arqos_level3 = obuf_arqos_level[DPU_NRT_QOS_PAT][3];
	} else {
		cfg->obuf_arqos_level0 = obuf_arqos_level[DPU_RT_QOS_PAT][0];
		cfg->obuf_arqos_level1 = obuf_arqos_level[DPU_RT_QOS_PAT][1];
		cfg->obuf_arqos_level2 = obuf_arqos_level[DPU_RT_QOS_PAT][2];
		cfg->obuf_arqos_level3 = obuf_arqos_level[DPU_RT_QOS_PAT][3];
	}
}

int dsi_flow_obuf_mem_layout_get(const char *path)
{
	int32_t child_offset = 0;
	uint32_t mem_size;
	uint32_t obuf_id;
	uint32_t mem_id;
	int32_t offset;
	void *fdt;

	int ret;
	int i;

	fdt = dpu_get_fdt();
	if (!fdt) {
		DPU_ERROR("dpu_get_fdt fail\n");
		return -1;
	}

	offset = dpu_get_fdt_offset(fdt, path);
	if (offset < 0) {
		DPU_ERROR("get invalid offset, path:%a\n", path);
		return -1;
	}

	offset = dpu_get_subnode_offset(fdt, offset, "obuf_mem_layout");
	if (offset < 0) {
		DPU_ERROR("failed to get obuf_mem_layout\n");
		return -1;
	}

	fdt_for_each_subnode(child_offset, fdt, offset) {
		ret = dpu_dts_parse_u32(fdt, child_offset, "index", &obuf_id);
		if (ret) {
			DPU_ERROR("failed to get index\n");
			return ret;
		}

		ret = dpu_dts_parse_u32(fdt, child_offset, "mem_size", &mem_size);
		if (ret) {
			DPU_ERROR("failed to get mem_size\n");
			return ret;
		}

		for (i = 0; i < mem_size; i++) {
			ret = dpu_dts_parse_u32_index(fdt, child_offset, "mem_ids", i, &mem_id);
			if (ret) {
				DPU_ERROR("failed to get mem_ids\n");
				return ret;
			}
			if (mem_id >= MAX_MEM_NUM) {
				DPU_ERROR("invalid obuf mem id\n");
			}

			g_obuf_mem_layout[obuf_id] |= BIT(mem_id);
		}
	}

	return 0;
}

uint32_t dsi_flow_tmg_obufen_get(uint32_t blk_id, bool sbs_en)
{
	return g_obuf_mem_layout[blk_id];
}

void dsi_flow_tmg_obuf_level_get(struct dsi_tmg_cfg *tmg, struct obuf_parms *obuf)
{
	uint32_t obuf_depth = 0;
	int i;

	DPU_INFO("obuf id %u\n", obuf->obuf_id);
	for (i = 0; i < MAX_MEM_NUM; i++) {
		obuf_depth += (GET_BIT_VAL(obuf->obufen, i) * OBUF_MEMORY_SIZE);
		DPU_DEBUG("obuf mem %d en:%u\n",  i, GET_BIT_VAL(obuf->obufen, i));
	}

	obuf->core_obuf_lvl_thre_buf0 = obuf_depth * 9 / 20;
	obuf->core_obuf_lvl_thre_buf1 = obuf_depth * 6 / 10;
	obuf->core_obuf_lvl_thre_buf2 = obuf_depth * 3 / 4;
	obuf->core_obuf_th_buf = obuf_depth / 20;
	obuf->core_urgent_vld_en_buf = 1;

	obuf->core_urgent_h_thre_buf = obuf_depth * 5 / 10;
	obuf->core_urgent_l_thre_buf = obuf_depth * 4 / 10;
	obuf->core_dfc_h_thre_buf = obuf_depth / 2;
	obuf->core_dfc_l_thre_buf = obuf_depth * 9 / 20;
	obuf->core_dpu_dvfs_h_thre_buf = obuf_depth * 4 / 5;
	obuf->core_dpu_dvfs_l_thre_buf = obuf_depth * 3 / 5;

	DPU_DEBUG("obuf_depth %u\n", obuf_depth);
	DPU_DEBUG("core_urgent_vld_en_buf %u\n", obuf->core_urgent_vld_en_buf);
	DPU_DEBUG("core_dfc_l_thre_buf %u\n", obuf->core_dfc_l_thre_buf);
	DPU_DEBUG("core_dfc_h_thre_buf %u\n", obuf->core_dfc_h_thre_buf);
	DPU_DEBUG("core_urgent_l_thre_buf %u\n", obuf->core_urgent_l_thre_buf);
	DPU_DEBUG("core_urgent_h_thre_buf %u\n", obuf->core_urgent_h_thre_buf);
	DPU_DEBUG("core_obuf_lvl_thre_buf0 %u\n", obuf->core_obuf_lvl_thre_buf0);
	DPU_DEBUG("core_obuf_lvl_thre_buf1 %u\n", obuf->core_obuf_lvl_thre_buf1);
	DPU_DEBUG("core_obuf_lvl_thre_buf2 %u\n", obuf->core_obuf_lvl_thre_buf2);
	DPU_DEBUG("core_obuf_th_buf %u\n", obuf->core_obuf_th_buf);
}

void dpu_flow_static_module_cfg(uint32_t part_id)
{
	dpu_hw_ub_qos_cfg();
}

void dpu_flow_static_module_init(DPU_IOMEM dpu_base)
{
	dpu_hw_ub_module_init(dpu_base);
}

