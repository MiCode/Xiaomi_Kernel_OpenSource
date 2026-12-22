// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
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

#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_node.h"
#include "dpu_hw_cmdlist_ops.h"
#include "veu_wb_core.h"
#include "wb_log.h"
#include "config/veu_defs_common.h"

/**
 * veu_cmdlist_wait_event_update - Update wait events for command list
 * @priv: VEU private data
 */
void veu_cmdlist_wait_event_update(struct veu_data *priv)
{
	u64 wait_event;

	WB_DEBUG("Command list wait event update started");
	wb_check_and_no_retval(!priv, "Private data is null");

	wait_event = veu_cmdlist_event_get(false);
	for (int i = 0; i < priv->cmdlist_node_count; i++) {
		if (i == (priv->cmdlist_node_count - 1))
			wait_event = veu_cmdlist_event_get(true);

		if ((i % 2) == 1)
			cmdlist_wait_event_update(priv->node_id[i], wait_event);
	}

	WB_DEBUG("Command list wait event update completed");
}

/**
 * veu_cmdlist_append - Append command list nodes to frame
 * @priv: VEU private data
 */
static int veu_cmdlist_append(struct veu_data *priv)
{
	uint32_t cfg_rdy = CMDLIST_RDMA_CFG_RDY(0) | CMDLIST_PREPQ_CFG_RDY(0) |
			CMDLIST_WB_CFG_RDY(0);

	WB_DEBUG("Command list append started");

	for (int i = 0; i < priv->cmdlist_node_count; i++) {
		WB_DEBUG("Setting up command list node ID: %d", i);
		if (!is_cmdlist_node(priv->node_id[i])) {
			WB_ERROR("Invalid node ID at index: %d", i);
			return -EINVAL;
		}
		if ((i % 2) == 1)
			cmdlist_cfg_rdy_set(priv->node_id[i], cfg_rdy);

		int ret = cmdlist_frame_node_append(priv->cmdlist_frame_id, &(priv->node_id[i]), DELETE_WITH_FRAME);

		if (ret) {
			WB_ERROR("cmdlist_frame_node_append failed at index %d: %d", i, ret);
			return ret;
		}
	}

	WB_DEBUG("Command list append completed");
	return 0;
}

/**
 * veu_cmdlist_commit - Commit command list to hardware
 * @priv: VEU private data
 */
int veu_cmdlist_commit(struct veu_data *priv)
{
	int ret;

	WB_DEBUG("[VEU_CMDLIST] Command list commit started\n");
	wb_check_and_return(!priv, -EINVAL, "Private data is null");

	if (is_cmdlist_node(priv->cmdlist_frame_id))
		cmdlist_frame_destroy(priv->cmdlist_frame_id);

	priv->cmdlist_frame_id = cmdlist_frame_create(CMDLIST_TOP_VEU);
	if (!is_cmdlist_node(priv->cmdlist_frame_id)) {
		WB_WARN("cmdlist frame id invalid");
		return -ENOMEM;
	}

	ret = veu_cmdlist_append(priv);
	if (ret) {
		WB_ERROR("veu_cmdlist_append failed: %d", ret);
		cmdlist_frame_destroy(priv->cmdlist_frame_id);
		priv->cmdlist_frame_id = 0;
		return ret;
	}
	cmdlist_frame_commit(priv->cmdlist_frame_id);
	cmdlist_config_enable(get_cmdlist_instance(CMDLIST_TOP_VEU), 0, true);

	cmdlist_frame_dump(priv->cmdlist_frame_id, priv->cmdlist_frame_id);

	WB_DEBUG("[VEU_CMDLIST] Command list commit completed\n");

	return 0;
}
