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
#include "dpu_drv.h"
#include "dpu_format.h"
#include "dpu_hw_rdma_ops.h"
#include "dpu_hw_wb_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dsi_hw_tmg_ops.h"
#include "dpu_flow_ctrl.h"
#include "dpu_flow_ctrl_common.h"

struct dpu_flow_ctrl *dpu_flow_ctrl_get(struct drm_device *drm_dev)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	if (!drm_dev) {
		DPU_ERROR("drm_dev is null\n");
		return NULL;
	}
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	return dpu_kms->flow_ctrl;
}

void dpu_flow_qos_get(u32 qos_master_type, void *input_data, void *out_data)
{
	if (!out_data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	switch (qos_master_type) {
	case FLOW_QOS_CMDLIST:
		dpu_flow_qos_cmdlist_get(input_data, out_data);
		break;
	case FLOW_QOS_MMU:
		dpu_flow_qos_mmu_get(input_data, out_data);
		break;
	case FLOW_QOS_DSC_RDMA:
		dpu_flow_qos_dsc_rdma_get(input_data, out_data);
		break;
	case FLOW_QOS_DSC_WDMA:
		dpu_flow_qos_dsc_wdma_get(input_data, out_data);
		break;
	case FLOW_QOS_WB_WDMA:
		dpu_flow_qos_wb_wdma_get(input_data, out_data);
		break;
	case FLOW_QOS_RCH_RDMA:
		dpu_flow_qos_rch_rdma_get(input_data, out_data);
		break;
	default:
		DPU_WARN("unspport qos type %u\n", qos_master_type);
		break;
	}
	FLOWCTRL_DEBUG("Exit, type %d\n", qos_master_type);
}

void dpu_flow_line_buf_level_cfg(struct dpu_flow_ctrl *flow_ctrl, struct dpu_hw_blk *hw,
	u32 line_buf_level_type, void *data)
{
	struct obuf_parms obuf_cfg;

	FLOWCTRL_DEBUG("Enter, type %d\n", line_buf_level_type);

	if (!flow_ctrl) {
		DPU_ERROR("flow ctrl is null\n");
		return;
	}

	if (!hw) {
		DPU_ERROR("hw is null\n");
		return;
	}

	struct dpu_hw_buf_lvl_ops *buf_lvl_ops = &flow_ctrl->buf_lvl_ops;

	switch (line_buf_level_type) {
	case FLOW_OBUF_LEVEL_DSI:
		dpu_flow_obuf_level_get(data, &obuf_cfg);
		if (buf_lvl_ops->dsi_obuf_level_config)
			buf_lvl_ops->dsi_obuf_level_config(hw, &obuf_cfg);
		break;
	case FLOW_OBUF_LEVEL_DP:
		dpu_flow_obuf_level_get(data, &obuf_cfg);
		if (buf_lvl_ops->dp_obuf_level_config)
			buf_lvl_ops->dp_obuf_level_config(hw, &obuf_cfg);
		break;
	case FLOW_LBUF_LEVEL_RDMA:
		if (buf_lvl_ops->rch_line_buf_level_config)
			buf_lvl_ops->rch_line_buf_level_config(hw);
		break;
	default:
		DPU_WARN("unsupported line buf type %u\n", line_buf_level_type);
		break;
	}
	FLOWCTRL_DEBUG("Exit, type %d\n", line_buf_level_type);
}

void dpu_flow_static_module_cfg(struct dpu_flow_ctrl *flow_ctrl, u32 part_id)
{
	if (flow_ctrl->tpc_ops.tpc_config)
		flow_ctrl->tpc_ops.tpc_config(part_id);

	if (flow_ctrl->ub_ops.ub_config)
		flow_ctrl->ub_ops.ub_config();
}

int dpu_flow_ctrl_init(struct dpu_flow_ctrl **flow_ctrl, struct drm_device *dev,
		struct dpu_kms *dpu_kms)
{
	struct dpu_flow_ctrl *dpu_flow_ctrl = NULL;
	DPU_IOMEM dpu_base;

	if (*flow_ctrl) {
		DPU_ERROR("dpu flowctrl has been initialized\n");
		return -EINVAL;
	}

	dpu_flow_ctrl = kzalloc(sizeof(struct dpu_flow_ctrl), GFP_KERNEL);
	if (!dpu_flow_ctrl)
		return -ENOMEM;

	dpu_flow_ctrl->dev = dev;

	dpu_flow_line_buf_init(dpu_flow_ctrl);

	dpu_base = dpu_kms->res_mgr_ctx->dpu_cap.dpu_mem.base;
	dpu_flow_static_module_init(dpu_flow_ctrl, dpu_base);

	*flow_ctrl = dpu_flow_ctrl;

	return 0;
}

int dpu_flow_ctrl_deinit(struct dpu_flow_ctrl *flow_ctrl)
{
	if (!flow_ctrl) {
		DPU_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	kfree(flow_ctrl);
	return 0;
}

