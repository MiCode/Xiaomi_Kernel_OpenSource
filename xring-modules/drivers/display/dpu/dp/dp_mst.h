/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DP_MST_H_
#define _DP_MST_H_

#include <drm/display/drm_dp_mst_helper.h>
#include <drm/display/drm_dp_helper.h>
#include "dp_display.h"

#define DP_MST_MAX_PAYLOAD_COUNT 4

struct dp_mst_payload_alloc_unit {
	u8 start;
	u8 count;
};

struct dp_mst_payload_table {
	struct dp_mst_payload_alloc_unit unit[DP_MST_MAX_PAYLOAD_COUNT];
	u8 slots[DP_MST_PAYLOAD_TABLE_SIZE];
};

struct dp_mst {
	struct dp_display *display;

	struct drm_dp_mst_topology_mgr mst_mgr;

	/* current existed connector in link */
	u8 connector_count;
	struct drm_connector *connector[DP_MAX_STREAM_COUNT];

	u8 avail_slot_count;
	u32 pbn_per_slot;
	u8 payload_cnt;
	struct dp_mst_payload_table payload_table;

	/* used for polling sink irq */
	struct task_struct *task;
	struct kthread_worker worker;
	struct kthread_work work;
};

static inline struct drm_dp_mst_topology_state *get_topology_state(struct dp_mst *mst)
{
	return to_drm_dp_mst_topology_state(mst->mst_mgr.base.state);
}

u32 dp_mst_video_pbn(u32 pixel_clk_khz, u32 color_depth, bool fec_en);

u32 dp_mst_slot_pbn(u8 lane_count, u8 link_rate);

int dp_mst_allocate_payload_without_swap(struct dp_mst *mst,
		int stream_id, struct drm_display_mode *mode);

void dp_mst_release_time_slot_without_swap(struct dp_mst *mst, struct drm_dp_mst_port *port);

void dp_mst_remove_payload_without_swap(struct dp_mst *mst, struct drm_dp_mst_port *port);

int dp_mst_payload_check(struct dp_mst *mst, struct drm_dp_mst_topology_state *topology_state);

int dp_mst_check_prepare_payload(struct dp_mst *mst, struct drm_atomic_state *state,
		struct drm_connector *connector);

int dp_mst_update_source_payload_table(struct dp_mst *mst,
		struct drm_dp_mst_topology_state *topology_state);

bool dp_mst_port_connected_status(struct drm_dp_mst_port *port);

void dp_mst_dump_tx_msg_queue(struct drm_dp_mst_topology_mgr *mgr);

int dp_mst_send_sideband_msg(struct dp_mst *mst, bool up, u8 *msg, int len);

int dp_mst_payload_update(struct dp_mst *mst);

int dp_mst_mgr_init(struct dp_display *display);

void dp_mst_mgr_deinit(struct dp_mst *mst);

#endif
