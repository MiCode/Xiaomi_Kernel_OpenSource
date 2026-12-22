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
#include <linux/module.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/wait.h>
#include <linux/platform_device.h>
#include <linux/overflow.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#include "wb_log.h"
#include "display/xring_wb.h"
#include "xupe_cmdlist.h"
#include "xupe_wb_core.h"
#include "xupe_present.h"

static int xupe_frame_info_validation(struct frame_info *frame_info)
{
	if ((frame_info->stripe_count <= 0) || (frame_info->stripe_count > WB_STRIPE_NUM_MAX)) {
		WB_ERROR("Invalid stripe_count: %d (max allowed: %d)",
			frame_info->stripe_count, WB_STRIPE_NUM_MAX);
		return -EINVAL;
	}

	WB_INFO("XUPE Processing frame with %d stripes", frame_info->stripe_count);
	return 0;
}

static void xupe_get_rch_id(struct xupe_data *priv)
{
	u8 ch_id;

	priv->cmdlist_channels = 0;
	for (int i = 0; i < priv->cmdlist_node_count; i++) {
		ch_id = get_cmdlist_channel_id(priv->node_id[i]);
		priv->cmdlist_channels |= BIT(ch_id);
		WB_INFO("ch_id[%d] is %u", i, ch_id);
	}
	WB_INFO("cmdlist_channels is 0x%x", priv->cmdlist_channels);
}

static int xupe_copy_cmdlist_nodes(struct xupe_data *priv, struct frame_info *info)
{
	u32 node_num;
	size_t bytes;

	node_num = info->cmdlist.node_num;
	if (node_num == 0 || node_num > CMDLIST_CH_MAX_NODE_COUNT) {
		WB_ERROR("Invalid cmdlist node_num: %u (max allowed: %d)",
			node_num, CMDLIST_CH_MAX_NODE_COUNT);
		return -EINVAL;
	}

	if (check_mul_overflow((size_t)node_num, sizeof(priv->node_id[0]), &bytes))
		return -EOVERFLOW;

	/* TODO: priv->stripe_last_node_mask = info->stripe_last_node_mask; */
	if (copy_from_user(priv->node_id, info->cmdlist.node_ids, bytes)) {
		WB_ERROR("xupe get cmdlist id from userspace fail");
		return -EFAULT;
	}

	priv->cmdlist_node_count = node_num;

	WB_INFO("cmdlist node count: %u", node_num);

	/* get rch id from cmdlist node id */
	xupe_get_rch_id(priv);

	/* Dump all copied node IDs */
	for (int i = 0; i < node_num; i++)
		WB_INFO("node_id[%d] = 0x%016llx", i, priv->node_id[i]);

	return 0;
}

static void xupe_present_timeout_handle(struct xupe_data *priv)
{
	WB_WARN("XUPE timeout detected");

	/* dump regs */
	if (priv->hw_ops && priv->hw_ops->regs_dump)
		priv->hw_ops->regs_dump(priv);

	/* dump cmdlist */
	xupe_cmdlist_dump(priv);

	/* reset xupe */
	pm_runtime_put(priv->pm_dev);
	pm_runtime_get_sync(priv->pm_dev);
}

int xupe_present(struct xupe_data *priv, struct frame_info *frame_info)
{
	int ret;

	WB_DEBUG("XUPE Enter frame presentation request");
	wb_check_and_return(!priv || !frame_info, -EINVAL,
		"Invalid parameters: priv=%p, frame=%p", priv, frame_info);

	if (!priv->hw_ops) {
		WB_ERROR("Hardware ops not registered");
		return -EINVAL;
	}

	/* Check if device is powered on */
	wb_check_and_return(!priv->is_power_on, -EAGAIN, "XUPE device is not powered on");

	mutex_lock(&priv->present_lock);

	ret = xupe_frame_info_validation(frame_info);
	if (ret)
		goto out_unlock;

	ret = xupe_copy_cmdlist_nodes(priv, frame_info);
	if (ret)
		goto out_unlock;

	priv->irq_info.frm_done_flag = 0;

	if (priv->hw_ops->trigger_start_pre)
		priv->hw_ops->trigger_start_pre(priv, true);

	xupe_cmdlist_commit(priv);

	if (priv->hw_ops->trigger_start)
		priv->hw_ops->trigger_start(priv, true);

	/* Wait for frame completion interrupt */
	if (priv->hw_ops && priv->hw_ops->is_wb_done) {
		ret = priv->hw_ops->is_wb_done(priv);
		if (ret != 0) {
			WB_ERROR("wait for frm done irq timeout, sw clear begin");
			if (priv->hw_ops->trigger_start)
				priv->hw_ops->trigger_start(priv, false);
			if (priv->hw_ops->trigger_start_pre)
				priv->hw_ops->trigger_start_pre(priv, false);
			xupe_present_timeout_handle(priv);
			ret = -EIO;
			goto out_unlock;
		}
	}

	if (priv->hw_ops->trigger_start)
		priv->hw_ops->trigger_start(priv, false);
	if (priv->hw_ops->trigger_start_pre)
		priv->hw_ops->trigger_start_pre(priv, false);

	if (priv->hw_ops && priv->hw_ops->clear_irq_status)
		priv->hw_ops->clear_irq_status(priv);

	/* dump regs */
	if (priv->hw_ops && priv->hw_ops->regs_dump)
		priv->hw_ops->regs_dump(priv);

	xupe_cmdlist_cleanup(priv);
	ret = 0;
	WB_INFO("XUPE Frame processing completed successfully");

out_unlock:
	mutex_unlock(&priv->present_lock);

	WB_DEBUG("Frame presentation completed with result: %d", ret);
	return ret;
}
