/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#ifndef _DPU_CMDLIST_H_
#define _DPU_CMDLIST_H_

#include <linux/types.h>
#include <drm/drm_crtc.h>
#include "dksm_mem_pool.h"
#include "dpu_plane.h"

struct dpu_kms_module_param;

/**
 * dpu_hw_cmdlist_enable - control cmdlist ch enable or disable
 *
 * @channel_mask: bit mask of cmdlist channel
 * @enable: true or false
 */
void dpu_hw_cmdlist_enable(u32 channel_mask, bool enable);

/**
 * dpu_cmdlist_prepare - create new cmdlist_frame, create cmdlist_node for each
 * plane and crtc
 * @param: the dpu kms module param pointer
 */
void dpu_cmdlist_prepare(struct dpu_kms_module_param *param);

/**
 * dpu_cmdlist_commit - add all cmdlist_node to cmdlist_frame
 * @param: the dpu kms module param pointer
 */
void dpu_cmdlist_commit(struct dpu_kms_module_param *param);

/**
 * dpu_cmdlist_plane_node_update - if un down reuse, update hw_blk->cmd_node
 * @dpu_plane: the structure pointer of dpu plane
 */
void dpu_cmdlist_plane_node_update(struct dpu_plane *dpu_plane);

/**
 * dpu_cmdlist_node_wait_for_sync - wait cmdlist node sync
 * @id: the cmdlist node id
 */
int dpu_cmdlist_node_wait_for_sync(s64 id);

/**
 * dpu_cmdlist_node_wait_event_for_lp - wait event for lowpower
 */
u32 dpu_cmdlist_node_wait_event_for_lp(void);

static inline struct drm_connector *find_connector(struct drm_device *drm_dev,
		u32 connector_mask, int conn_type)
{
	struct list_head *connector_list;
	struct drm_connector *connector;

	connector_list = &drm_dev->mode_config.connector_list;

	list_for_each_entry(connector, connector_list, head) {
		if (((connector_mask) & drm_connector_mask(connector)) &&
				connector->connector_type == conn_type)
			return connector;
	}

	return NULL;
}

#endif
