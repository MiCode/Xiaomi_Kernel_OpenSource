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

#include <flowctrl_cfg_define.h>

#include "dpu_log.h"
#include "dpu_hw_rdma_ops.h"
#include "dpu_hw_wb_ops.h"
#include "dsi_hw_tmg_ops.h"
#include "dp_hw_tmg_ops.h"
#include "dpu_flow_ctrl_common.h"
#include "dpu_hw_ub_module_ops.h"

void dpu_flow_static_module_init(struct dpu_flow_ctrl *flow_ctrl, DPU_IOMEM dpu_base)
{
	dpu_hw_ub_module_init(dpu_base);
	flow_ctrl->tpc_ops.tpc_config = NULL;
	flow_ctrl->ub_ops.ub_config = dpu_hw_ub_qos_cfg;
}

void dpu_flow_line_buf_init(struct dpu_flow_ctrl *flow_ctrl)
{
	flow_ctrl->buf_lvl_ops.dsi_obuf_level_config = dsi_hw_tmg_obuf_level_config;
	flow_ctrl->buf_lvl_ops.dp_obuf_level_config = dp_hw_tmg_obuf_level_config;
	flow_ctrl->buf_lvl_ops.rch_line_buf_level_config = NULL;
}

void dpu_flow_obuf_level_get(void *data, struct obuf_parms *obuf_cfg)
{
	struct obuf_depth_info *info;
	u32 obuf_depth = 0;
	int i;

	if (!data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	info = (struct obuf_depth_info *)data;

	obuf_cfg->obuf_id = info->obuf_id;
	FLOWCTRL_DEBUG("obuf id %d\n", obuf_cfg->obuf_id);
	for (i = 0; i < MAX_MEM_NUM; i++) {
		obuf_depth += (GET_BIT_VAL(info->obufen, i) * OBUF_MEMORY_SIZE);
		FLOWCTRL_DEBUG("obuf mem%d en: %u\n", i, GET_BIT_VAL(info->obufen, i));
	}

	obuf_cfg->core_obuf_lvl_thre_buf0 = obuf_depth * 9 / 20;
	obuf_cfg->core_obuf_lvl_thre_buf1 = obuf_depth * 6 / 10;
	obuf_cfg->core_obuf_lvl_thre_buf2 = obuf_depth * 3 / 4;
	obuf_cfg->core_obuf_th_buf = obuf_depth / 20;

	obuf_cfg->core_urgent_vld_en_buf = 1;
	if (info->obuf_id < DP_TMG_OBUF2) {
		obuf_cfg->core_urgent_h_thre_buf = obuf_depth * 5 / 10;
		obuf_cfg->core_urgent_l_thre_buf = obuf_depth * 4 / 10;

		obuf_cfg->core_dfc_h_thre_buf = obuf_depth / 2;
		obuf_cfg->core_dfc_l_thre_buf = obuf_depth * 9 / 20;

		obuf_cfg->core_dpu_dvfs_h_thre_buf = obuf_depth * 4 / 5;
		obuf_cfg->core_dpu_dvfs_l_thre_buf = obuf_depth * 3 / 5;
	} else {
		obuf_cfg->core_urgent_h_thre_buf = obuf_depth / 2;
		obuf_cfg->core_urgent_l_thre_buf = obuf_depth / 5;

		obuf_cfg->core_dfc_h_thre_buf = obuf_depth * 19 / 20;
		obuf_cfg->core_dfc_l_thre_buf = obuf_depth * 9 / 10;

		obuf_cfg->core_dpu_dvfs_h_thre_buf = obuf_depth * 19 / 20;
		obuf_cfg->core_dpu_dvfs_l_thre_buf = obuf_depth * 9 / 10;
	}

	FLOWCTRL_DEBUG("obuf_depth %u\n", obuf_depth);
	FLOWCTRL_DEBUG("core_urgent_vld_en_buf %u\n", obuf_cfg->core_urgent_vld_en_buf);
	FLOWCTRL_DEBUG("core_dfc_l_thre_buf %u\n", obuf_cfg->core_dfc_l_thre_buf);
	FLOWCTRL_DEBUG("core_dfc_h_thre_buf %u\n", obuf_cfg->core_dfc_h_thre_buf);
	FLOWCTRL_DEBUG("core_urgent_l_thre_buf %u\n", obuf_cfg->core_urgent_l_thre_buf);
	FLOWCTRL_DEBUG("core_urgent_h_thre_buf %u\n", obuf_cfg->core_urgent_h_thre_buf);
	FLOWCTRL_DEBUG("core_obuf_lvl_thre_buf0 %u\n", obuf_cfg->core_obuf_lvl_thre_buf0);
	FLOWCTRL_DEBUG("core_obuf_lvl_thre_buf1 %u\n", obuf_cfg->core_obuf_lvl_thre_buf1);
	FLOWCTRL_DEBUG("core_obuf_lvl_thre_buf2 %u\n", obuf_cfg->core_obuf_lvl_thre_buf2);
	FLOWCTRL_DEBUG("core_obuf_th_buf %u\n", obuf_cfg->core_obuf_th_buf);
}

void dpu_flow_qos_cmdlist_get(void *in_data, void *out_data)
{
	if (!out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	*(u32 *)out_data = 0xe;
	FLOWCTRL_DEBUG("cmdlist qos %u", *(u32 *)out_data);
}

void dpu_flow_qos_mmu_get(void *in_data, void *out_data)
{
	if (!out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	*(u32 *)out_data = 0xd;
	FLOWCTRL_DEBUG("mmu qos %u", *(u32 *)out_data);
}

void dpu_flow_qos_dsc_rdma_get(void *in_data, void *out_data)
{
	if (!out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	*(u32 *)out_data = 0x9;
	FLOWCTRL_DEBUG("dsc rdma qos %u", *(u32 *)out_data);
}

void dpu_flow_qos_dsc_wdma_get(void *in_data, void *out_data)
{
	if (!out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	*(u32 *)out_data = 0x9;
	FLOWCTRL_DEBUG("dsc wdma qos %u", *(u32 *)out_data);
}

void dpu_flow_qos_wb_wdma_get(void *in_data, void *out_data)
{
	bool is_offline = false;

	if (!in_data || !out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	is_offline = *((bool *)in_data);

	if (is_offline) {
		*(u32 *)out_data = g_dpu_qos_table[DPU_WB_WDMA_QOS_ID].mode_val[DPU_NRT_QOS_PAT][0];
		FLOWCTRL_DEBUG("offline wb wdma qos %u", *(u32 *)out_data);
	} else {
		*(u32 *)out_data = g_dpu_qos_table[DPU_WB_WDMA_QOS_ID].mode_val[DPU_RT_QOS_PAT][0];
		FLOWCTRL_DEBUG("online wb wdma qos %u", *(u32 *)out_data);
	}
}

void dpu_flow_qos_rch_rdma_get(void *in_data, void *out_data)
{
	bool is_offline = false;
	struct rdma_qos_level *cfg = NULL;
	const unsigned int (*obuf_arqos_level)[4] = g_dpu_qos_table[DPU_LAYER_RDMA_QOS_LVL_ID].mode_val;

	if (!in_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	cfg = out_data;

	is_offline = *((bool *)in_data);
	if (is_offline) {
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

	FLOWCTRL_DEBUG("rdma_qos_lvl: %u %u %u %u\n",
		cfg->rdma_arqos_level0,
		cfg->rdma_arqos_level1,
		cfg->rdma_arqos_level2,
		cfg->rdma_arqos_level3);

	FLOWCTRL_DEBUG("obuf_qos_lvl: %u %u %u %u\n",
		cfg->obuf_arqos_level0,
		cfg->obuf_arqos_level1,
		cfg->obuf_arqos_level2,
		cfg->obuf_arqos_level3);
}

