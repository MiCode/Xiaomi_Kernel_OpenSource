// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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
#include <linux/bitops.h>
#include "display/xring_wb.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_node.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_cmdlist_hw_info.h"
#include "xupe_wb_core.h"
#include "veu_hw_def.h"
#include "xupe_cmdlist.h"
#include "dpu_dbg.h"

static bool is_cmdlist_node_available(s64 id)
{
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};

	WB_DEBUG("+\n");

	node = get_cmdlist_node(id);
	if (unlikely(!node)) {
		WB_ERROR("get_cmdlist_node failed");
		return false;
	}

	WB_DEBUG("node: %hhu:%u\n", cid.channel, cid.seq);
	return true;
}

static enum cmdlist_top_subsys get_xupe_cmdlist_top_subsys(void)
{
	return CMDLIST_TOP_VEU;
}

u8 get_cmdlist_channel_id(s64 node_id)
{
	struct cmdlist_id cid = {.id = node_id};

	WB_DEBUG("node id = %lld, channel id = %d", node_id, cid.channel);
	return cid.channel;
}

static int xupe_get_cmdlist_channel_count(void)
{
	struct cmdlist_base *base = get_cmdlist_instance(CMDLIST_TOP_VEU);

	if (!base) {
		WB_ERROR("base is nullptr\n");
		return 0;
	}

	return base->channel_count;
}

static bool is_rch_channel(u8 ch_id) // platform dependent ？
{
	if (ch_id < VEU_RCH_MAX)
		return true;
	else
		return false;
}

static bool is_mixer_channel(u8 ch_id)
{
	if (ch_id >= VEU_RCH_MAX && ch_id < xupe_get_cmdlist_channel_count())
		return true;
	else
		return false;
}

static u64 xupe_get_wait_event(s64 node_id)
{
	u64 wait_event = 0;

	u8 ch_id = get_cmdlist_channel_id(node_id);

	if (is_rch_channel(ch_id))
		wait_event = VEU_RDMA_RELOAD | VEU_PREPQ_RELOAD;
	if (is_mixer_channel(ch_id))
		wait_event = VEU_CMPS_RELOAD | VEU_WB_RELOAD;

	return wait_event;
}

static u32 xupe_cfg_rdy_type(s64 node_id)
{
	u8 ch_id = get_cmdlist_channel_id(node_id);
	u32 cfg_rdy = 0;

	if (is_rch_channel(ch_id))
		cfg_rdy = CMDLIST_RDMA_CFG_RDY(ch_id) | CMDLIST_PREPQ_CFG_RDY(ch_id);
	else if (is_mixer_channel(ch_id))
		cfg_rdy = CMDLIST_CMPS_CFG_RDY(ch_id - VEU_RCH_MAX) | CMDLIST_WB_CFG_RDY(1) /* wb0 post cfg rdy */;

	return cfg_rdy;
}

static s64 xupe_create_cmdlist_frame(void)
{
	return cmdlist_frame_create(get_xupe_cmdlist_top_subsys());
}

static void xupe_set_cmdlist_channel(u32 channel_mask, bool enable)
{
	struct cmdlist_base *base = get_cmdlist_instance(CMDLIST_TOP_VEU);
	u32 i;

	WB_DEBUG("+\n");
	if (!base) {
		WB_ERROR("base is nullptr\n");
		return;
	}

	if (!channel_mask) {
		WB_DEBUG("channel_mask is null\n");
		return;
	}

	enable = g_dpu_cmdlist_enable ? enable : false;
	for (i = 0; i < base->channel_count; i++) {
		if (BIT(i) & channel_mask)
			cmdlist_config_enable(base, i, enable);
	}

	WB_DEBUG("-\n");
}

static int xupe_enable_cmdlist_channels(struct xupe_data *priv)
{
	xupe_set_cmdlist_channel(priv->cmdlist_channels, true);
	return 0;
}

static void xupe_disable_cmdlist_channels(struct xupe_data *priv)
{
	xupe_set_cmdlist_channel(priv->cmdlist_channels, false);
}

/**
 * TODO: This is a temporary implementation.
 * The correct logic should be: return true if the node is the last node
 * on its cmdlist channel, indicating that cfg_rdy and wait_event need to
 * be configured for that node.
 */
static bool xupe_need_cfg_event(int node_index, int node_count)
{
	return node_index == 0 || node_index == node_count - 1;
}

static int xupe_assemble_cmdlist_frame(struct xupe_data *priv)
{
	WB_DEBUG("Command list assemble started");

	for (int i = 0; i < priv->cmdlist_node_count; i++) {
		/* TODO: qos cfg and y set if needed */

		if (xupe_need_cfg_event(i, priv->cmdlist_node_count)) {
			cmdlist_wait_event_update(priv->node_id[i],
				xupe_get_wait_event(priv->node_id[i]));

			cmdlist_cfg_rdy_set(priv->node_id[i],
				xupe_cfg_rdy_type(priv->node_id[i]));
		}

		cmdlist_frame_node_append(priv->cmdlist_frame_id, &(priv->node_id[i]), DELETE_WITH_FRAME);
	}

	WB_DEBUG("Command list assemble completed");
	return 0;
}

static int xupe_cmdlist_frame_commit(s64 frame_id)
{
	int ret;

	if (g_dpu_cmdlist_enable) {
		ret = cmdlist_frame_commit(frame_id);
		if (ret)
			return ret;
		return 0;
	} else {
		return cmdlist_frame_commit_cpu(frame_id);
	}
}

static int xupe_cmdlist_node_validation(struct xupe_data *priv)
{
	WB_DEBUG("Using %d command list nodes for processing", priv->cmdlist_node_count);

	if (priv->cmdlist_node_count <= 0) {
		WB_ERROR("Invalid cmdlist_node_count %d", priv->cmdlist_node_count);
		return -EINVAL;
	}

	for (int i = 0; i < priv->cmdlist_node_count; i++) {
		if (!is_cmdlist_node(priv->node_id[i])) {
			WB_ERROR("Invalid cmdlist node id %lld of index %d", priv->node_id[i], i);
			return -EINVAL;
		}
		if (!is_cmdlist_node_available(priv->node_id[i])) {
			WB_ERROR("Cmdlist node id %lld is not available", priv->node_id[i]);
			return -EINVAL;
		}
	}

	return 0;
}

/**
 * @brief commit cmdlist frame. This function build, config and commit cmdlist frame.
 * @param xupe_data: xupe data
 * @return int: 0 success, others
 */
int xupe_cmdlist_commit(struct xupe_data *xupe_data)
{
	int ret = 0;

	/* step 0. validate cmdlist node id */
	ret = xupe_cmdlist_node_validation(xupe_data);
	wb_check_and_return(ret != 0, ret, "Invalid cmdlist node id");

	/* step 1. create cmdlist frame, and destroy old one if exist */
	if (is_cmdlist_node(xupe_data->cmdlist_frame_id))
		xupe_cmdlist_cleanup(xupe_data);

	xupe_data->cmdlist_frame_id = xupe_create_cmdlist_frame();
	wb_check_and_return(xupe_data->cmdlist_frame_id < 0, -ENOMEM, "Failed to create cmdlist frame");

	/* step 2. enable cmdlist channel */
	ret = xupe_enable_cmdlist_channels(xupe_data);
	wb_check_and_return(ret != 0, ret, "Failed to enable cmdlist channel");

	/* step 3. cfg_rdy all cmdlist nodes and append to cmdlist frame*/
	ret = xupe_assemble_cmdlist_frame(xupe_data);
	wb_check_and_return(ret != 0, ret, "Failed to assemble cmdlist frame");


	/* step 4. cmdlist_frame_commit */
	ret = xupe_cmdlist_frame_commit(xupe_data->cmdlist_frame_id);
	wb_check_and_return(ret != 0, ret, "Failed to commit cmdlist frame");

	/* step 5. dump cmdlist frame */
	cmdlist_frame_dump(xupe_data->cmdlist_frame_id, xupe_data->cmdlist_frame_id);

	return 0;
}

static void xupe_destroy_cmdlist_frame(struct xupe_data *xupe_data)
{
	if (xupe_data->cmdlist_frame_id >= 0) {
		cmdlist_frame_destroy(xupe_data->cmdlist_frame_id);
	}
}

void xupe_cmdlist_cleanup(struct xupe_data *xupe_data)
{
	xupe_disable_cmdlist_channels(xupe_data);
	xupe_destroy_cmdlist_frame(xupe_data);
}

void xupe_cmdlist_dump(struct xupe_data *xupe_data)
{
	u8 dump_cnt = 1;
	u64 frame_no = xupe_data->cmdlist_frame_id; /* TODO: how to get frame_no ? */

	dpu_cmdlist_frame_set_dump_cnt(dump_cnt);
	dpu_cmdlist_frame_dump_to_file(xupe_data->cmdlist_frame_id, frame_no,
			0U, NORMAL_DUMP);
}
