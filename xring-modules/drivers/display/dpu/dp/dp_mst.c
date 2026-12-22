// SPDX-License-Identifier: GPL-2.0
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

#include <linux/kernel.h>
#include <linux/types.h>
#include <drm/drm_atomic_state_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_connector.h>
#include <drm/drm_modeset_helper_vtables.h>
#include "dp_mst.h"
#include "dp_connector.h"
#include "dp_link.h"
#include "dp_display.h"

#define DP_MST_SIDEBAND_MSG_SIZE 48
#define CONN_BASE_ID 0

#define for_each_payload_in_state(payload, topology_state) \
	list_for_each_entry(payload, &topology_state->payloads, next)

#define for_each_payload_in_state_safe(payload, tmp_payload, topology_state) \
	list_for_each_entry_safe(payload, tmp_payload, &topology_state->payloads, next)

enum dp_mst_down_msg_type {
	UP_REQUEST,
	DOWN_REPLY,
};

u32 dp_mst_slot_pbn(u8 lane_count, u8 link_rate)
{
	static const u32 pbn_table[][4] = {
		{0, 0, 0, 0},
		{3, 5, 10, 15}, /* 1 lane */
		{6, 10, 20, 30}, /* 2 lane */
		{0, 0, 0, 0},
		{12, 20, 40, 60}, /* 4 lane */
	};

	if (lane_count != DP_LANE_COUNT_1 &&
			lane_count != DP_LANE_COUNT_2 &&
			lane_count != DP_LANE_COUNT_4)
		return 0;

	if (link_rate != DP_LINK_RATE_RBR &&
		link_rate != DP_LINK_RATE_HBR &&
		link_rate != DP_LINK_RATE_HBR2 &&
		link_rate != DP_LINK_RATE_HBR3)
		return 0;

	return pbn_table[lane_count][link_rate];
}

static u32 dfixed_trunc_change(fixed20_12 pbn_div)
{
	return dfixed_trunc(pbn_div);
}

/**
 * pixel_clk * bpp，is bit count per second
 * / 8 * 64 / 54，trans to PBN unit (54/64MBps)
 * * 1006 / 1000，increase bandwidth loss
 * pbn = pixel_clk * bpp / 8 * 64 / 54 * 1006 / 1000
 *     = pixel_clk * bpp * 8 * 1006 / 54000
 */
u32 dp_mst_video_pbn(u32 pixel_clk_khz, u32 color_depth, bool fec_en)
{
	// drm_dp_calc_pbn_mode(pixel_clk_khz, color_depth);

	if (fec_en)
		/* increase %3 bandwidth loss */
		/* pixel_clk * bpp * 8 * 1006 / 54000 * 100 / 97 = pixel_clk * bpp * 8 * 1006 / 540 / 97 */
		return DIV_ROUND_UP((u64)pixel_clk_khz * color_depth * 8 * 1006, (u64)540000 * 97);
	else
		return DIV_ROUND_UP((u64)pixel_clk_khz * color_depth * 8 * 1006, (u64)54000000);
}

static struct drm_display_mode predefined_modes[] = {
	{ DRM_MODE("640x480", DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED,
		25175, 640, 656, 752, 800, 0, 480, 490, 492, 525, 0,
		DRM_MODE_FLAG_NHSYNC | DRM_MODE_FLAG_NVSYNC) },
};

bool dp_mst_port_connected_status(struct drm_dp_mst_port *port)
{
	bool is_connected = false;

	if (!port)
		goto out;

	/* display device plug state */
	if (!port->ddps)
		goto out;

	switch (port->pdt) {
	case DP_PEER_DEVICE_NONE:
		break;
	case DP_PEER_DEVICE_MST_BRANCHING:
		if (!port->mcs)
			is_connected = true;
		break;
	case DP_PEER_DEVICE_SST_SINK:
		is_connected = true;
		break;
	case DP_PEER_DEVICE_DP_LEGACY_CONV:
		/* legacy_device_plug_status */
		if (port->ldps)
			is_connected = true;
		break;
	}

out:
	return is_connected;
}

void dp_mst_remove_payload_without_swap(struct dp_mst *mst, struct drm_dp_mst_port *port)
{
	struct drm_dp_mst_topology_state *topology_state =
			to_drm_dp_mst_topology_state(mst->mst_mgr.base.state);
	struct drm_dp_mst_atomic_payload *new_payload;
	struct drm_dp_mst_atomic_payload old_payload;
	int hold_slot_count;

	new_payload = drm_atomic_get_mst_payload_state(topology_state, port);
	if (!new_payload) {
		DP_INFO("there is no payload associated with port:%p\n", port);
		return;
	}

	old_payload = *new_payload;
	hold_slot_count = new_payload->time_slots;

	drm_dp_remove_payload_part1(&mst->mst_mgr, topology_state, new_payload);
	drm_dp_remove_payload_part2(&mst->mst_mgr, topology_state, &old_payload, new_payload);

	list_del(&new_payload->next);
	kfree(new_payload);

	DP_INFO("available slot count: %d -> %d\n",
			mst->avail_slot_count, mst->avail_slot_count + hold_slot_count);
	mst->avail_slot_count += hold_slot_count;
}

void dp_mst_release_time_slot_without_swap(struct dp_mst *mst, struct drm_dp_mst_port *port)
{
	struct drm_dp_mst_topology_state *topology_state =
			to_drm_dp_mst_topology_state(mst->mst_mgr.base.state);
	struct drm_dp_mst_atomic_payload *payload;

	payload = drm_atomic_get_mst_payload_state(topology_state, port);
	if (!payload)
		return;

	if (!payload->delete) {
		payload->pbn = 0;
		payload->delete = true;
		topology_state->payload_mask &= ~BIT(payload->vcpi - 1);
	}
}

/**
 * Find appropriate time slot count for a port. If the payload of port is not
 * existed, create a payload for the port, init the pbn and time_slot_cnt of
 * the payload. If existed, update the pbn and time_slot_cnt of the payload.
 */
static int dp_mst_find_time_slots_without_swap(
		struct drm_dp_mst_topology_mgr *mgr, struct drm_dp_mst_port *port, int pbn)
{
	struct drm_dp_mst_topology_state *topology_state;
	struct drm_dp_mst_atomic_payload *payload = NULL;
	int prev_slots = 0, prev_bw = 0, req_slots;

	topology_state = to_drm_dp_mst_topology_state(mgr->base.state);
	if (IS_ERR(topology_state))
		return PTR_ERR(topology_state);

	/* Find the current allocation for this port, if any */
	payload = drm_atomic_get_mst_payload_state(topology_state, port);
	if (payload) {
		prev_slots = payload->time_slots;
		prev_bw = payload->pbn;

		/*
		 * This should never happen, unless the driver tries
		 * releasing and allocating the same timeslot allocation,
		 * which is an error
		 */
		if (payload->delete) {
			DP_ERROR("cannot allocate and release time slots on [MST PORT:%p] in the same state\n",
					port);
			return -EINVAL;
		}
	}

	/* TODO: numerator and denominator are both integer, maybe not very precise here */
	req_slots = DIV_ROUND_UP(pbn, dfixed_trunc_change(topology_state->pbn_div));

	DP_INFO("[CONNECTOR:%d:%s] [MST PORT:%p] TU %d -> %d\n",
			port->connector->base.id, port->connector->name,
			port, prev_slots, req_slots);
	DP_INFO("[CONNECTOR:%d:%s] [MST PORT:%p] PBN %d -> %d\n",
			port->connector->base.id, port->connector->name,
			port, prev_bw, pbn);

	/* Add the new allocation to the state, note the VCPI isn't assigned until the end */
	if (!payload) {
		payload = kzalloc(sizeof(*payload), GFP_KERNEL);
		if (!payload)
			return -ENOMEM;

		drm_dp_mst_get_port_malloc(port);
		payload->port = port;
		payload->vc_start_slot = -1;
		payload->payload_allocation_status = DRM_DP_MST_PAYLOAD_ALLOCATION_NONE;
		list_add(&payload->next, &topology_state->payloads);
	}
	payload->time_slots = req_slots;
	payload->pbn = pbn;

	return req_slots;
}

int dp_mst_allocate_payload_without_swap(struct dp_mst *mst, int stream_id, struct drm_display_mode *mode)
{
	struct drm_dp_mst_topology_state *topology_state;
	struct drm_dp_mst_atomic_payload *payload;
	struct dp_display_stream *stream;
	struct dp_connector *dp_conn;
	struct dp_display *display;
	struct dp_panel *panel;
	u32 pbn_needed;
	int slot_needed;
	int ret;

	display = mst->display;
	dp_conn = to_dp_connector(display->connectors[stream_id]);
	stream = dp_conn->stream;
	panel = stream->panel;
	topology_state = to_drm_dp_mst_topology_state(mst->mst_mgr.base.state);
	payload = drm_atomic_get_mst_payload_state(topology_state, dp_conn->port);

	if (payload && payload->vc_start_slot != -1) {
		DP_INFO("already allocated, payload:%p, vcpi:%d\n", payload, payload->vcpi);
		return 0;
	}

	/* check and allocate payload table */
	topology_state->pbn_div.full = dfixed_const(dp_mst_slot_pbn(
			display->link->phy_status.lane_count, display->link->phy_status.link_rate));

	pbn_needed = dp_mst_video_pbn(
			panel->video_info.timing.pixel_clock_khz,
			panel->video_info.timing.color_depth,
			dp_conn->port->fec_capable);

	/* just get needed time slot count, start_slot is not determined */
	slot_needed = dp_mst_find_time_slots_without_swap(&mst->mst_mgr, dp_conn->port, pbn_needed);
	if (slot_needed < 0) {
		DP_STREAM_ERROR("failed to find time slot, ret: %d\n", stream->id, slot_needed);
		return -EPROTO;
	}

	DP_STREAM_INFO("pbn_needed:%d, pbn_div:%d, need to allocate time slot %d\n",
			stream->id, pbn_needed, dfixed_trunc_change(topology_state->pbn_div), slot_needed);

	/* check time slot and pbn, vcpi is determined */
	ret = dp_mst_payload_check(mst, topology_state);
	if (ret) {
		DP_STREAM_ERROR("failed to check mst bandwidth\n", stream->id);
		ret = -EPROTO;
		goto fail;
	}

	payload = drm_atomic_get_mst_payload_state(topology_state, dp_conn->port);
	if (!payload) {
		ret = -EINVAL;
		goto fail;
	}

	/* write dpcd vc payload table, start_slot is determined */
	ret = drm_dp_add_payload_part1(&mst->mst_mgr, topology_state, payload);
	if (ret) {
		DP_STREAM_ERROR("failed to write sink payload table, ret %d\n", stream->id, ret);
		goto fail;
	}

	/* write source payload table, send act trigger */
	ret = dp_mst_update_source_payload_table(mst, topology_state);
	if (ret) {
		DP_STREAM_ERROR("failed to send act sequence, ret %d\n", stream->id, ret);
		goto fail;
	}

	/* send allocate payload sideband message */
	ret = drm_dp_add_payload_part2(&mst->mst_mgr, payload);
	if (ret) {
		DP_STREAM_ERROR("failed to write source payload table, vcpi:%d, ret %d\n",
				stream->id, ret, payload->vcpi);
		goto fail;
	}

	DP_INFO("topology state:%p\n", topology_state);
	list_for_each_entry(payload, &topology_state->payloads, next) {
		DP_INFO("  payload %p, vcpi:%d, pbn:%d, start:%d, count:%d\n",
				payload, payload->vcpi, payload->pbn, payload->vc_start_slot, payload->time_slots);
	}

	DP_INFO("mst available slot count: %d -> %d\n",
			mst->avail_slot_count, mst->avail_slot_count - slot_needed);
	mst->avail_slot_count -= slot_needed;

	return 0;

fail:
	return ret;
}

static void dp_mst_dump_sideband_msg(struct dp_mst *mst, enum dp_mst_down_msg_type type)
{
	u32 base_addr = (type == UP_REQUEST) ?
			DP_SIDEBAND_MSG_UP_REQ_BASE : DP_SIDEBAND_MSG_DOWN_REP_BASE;
	struct dp_aux *aux = mst->display->aux;
	u8 buffer[DP_MST_SIDEBAND_MSG_SIZE] = {0};
	u32 cur_size = 0, done = 0;

	while (done < DP_MST_SIDEBAND_MSG_SIZE) {
		cur_size = min_t(u32, AUX_MAX_BYTES_SIZE, DP_MST_SIDEBAND_MSG_SIZE - done);
		drm_dp_dpcd_read(&aux->base, base_addr + done, buffer + done, cur_size);
		done += cur_size;
	}

	DP_DEBUG("mst sideband msg type: %s, dpcd addr: 0x%x\n",
			type == UP_REQUEST ? "UP_REQUEST" : "DOWN_REPLY",
			base_addr);

	done = 0;
	while (done < DP_MST_SIDEBAND_MSG_SIZE) {
		cur_size = min_t(u32, 16, DP_MST_SIDEBAND_MSG_SIZE - done);
		DP_DEBUG("offset [0x%02x]: %*ph\n", done, cur_size, buffer + done);
		done += cur_size;
	}
}

/**
 * check if time_slot allocation is in limited (maximum 63). Meanwhile assign
 * vcpi for payload
 */
static inline int dp_mst_atomic_check_payload_alloc_limits(
		struct drm_dp_mst_topology_mgr *mgr,
		struct drm_dp_mst_topology_state *mst_state)
{
	struct drm_dp_mst_atomic_payload *payload;
	int avail_slots = mst_state->total_avail_slots, payload_count = 0;

	list_for_each_entry(payload, &mst_state->payloads, next) {
		/* Releasing payloads is always OK-even if the port is gone */
		if (payload->delete) {
			DP_INFO("[MST PORT:%p] releases all time slots\n", payload->port);
			continue;
		}

		DP_INFO("[MST PORT:%p] requires %d time slots\n", payload->port, payload->time_slots);

		avail_slots -= payload->time_slots;
		if (avail_slots < 0) {
			DP_INFO("[MST PORT:%p] not enough time slots in mst state %p (avail=%d)\n",
					payload->port, mst_state, avail_slots + payload->time_slots);
			return -ENOSPC;
		}

		if (++payload_count > mgr->max_payloads) {
			DP_INFO("[MST MGR:%p] state %p has too many payloads (max=%d)\n",
					mgr, mst_state, mgr->max_payloads);
			return -EINVAL;
		}

		/* Assign a VCPI */
		if (!payload->vcpi) {
			payload->vcpi = ffz(mst_state->payload_mask) + 1;
			DP_INFO("[MST PORT:%p] assigned VCPI #%d\n",
					payload->port, payload->vcpi);
			mst_state->payload_mask |= BIT(payload->vcpi - 1);
		}
	}

	if (!payload_count)
		mst_state->pbn_div.full = dfixed_const(0);

	DP_INFO("[MST MGR:%p] mst state %p TU pbn_div=%d avail=%d used=%d\n",
			mgr, mst_state, dfixed_trunc_change(mst_state->pbn_div), avail_slots,
			mst_state->total_avail_slots - avail_slots);

	return 0;
}

static bool drm_dp_mst_port_downstream_of_branch(struct drm_dp_mst_port *port,
						 struct drm_dp_mst_branch *branch)
{
	while (port->parent) {
		if (port->parent == branch)
			return true;

		if (port->parent->port_parent)
			port = port->parent->port_parent;
		else
			break;
	}
	return false;
}

static int drm_dp_mst_atomic_check_mstb_bw_limit(struct drm_dp_mst_branch *mstb,
		struct drm_dp_mst_topology_state *state);

static int drm_dp_mst_atomic_check_port_bw_limit(struct drm_dp_mst_port *port,
		struct drm_dp_mst_topology_state *state)
{
	struct drm_dp_mst_atomic_payload *payload;
	int pbn_used = 0;

	if (port->pdt == DP_PEER_DEVICE_NONE)
		return 0;

	if (dp_mst_port_connected_status(port)) {
		payload = drm_atomic_get_mst_payload_state(state, port);
		if (!payload)
			return 0;

		/*
		 * This could happen if the sink deasserted its HPD line, but
		 * the branch device still reports it as attached (PDT != NONE).
		 */
		if (!port->full_pbn) {
			DP_INFO("[MSTB:%p] [MST PORT:%p] no BW available for the port\n",
					port->parent, port);
			return -EINVAL;
		}

		pbn_used = payload->pbn;
	} else {
		pbn_used = drm_dp_mst_atomic_check_mstb_bw_limit(port->mstb,
								 state);
		if (pbn_used <= 0)
			return pbn_used;
	}

	if (pbn_used > port->full_pbn) {
		DP_INFO("[MSTB:%p] [MST PORT:%p] required PBN of %d exceeds port limit of %d\n",
				port->parent, port, pbn_used, port->full_pbn);
		return -ENOSPC;
	}

	DP_INFO("[MSTB:%p] [MST PORT:%p] uses %d out of %d PBN\n",
			port->parent, port, pbn_used, port->full_pbn);

	return pbn_used;
}

static int drm_dp_mst_atomic_check_mstb_bw_limit(struct drm_dp_mst_branch *mstb,
		struct drm_dp_mst_topology_state *state)
{
	struct drm_dp_mst_atomic_payload *payload;
	struct drm_dp_mst_port *port;
	int pbn_used = 0, ret;
	bool found = false;

	/* Check that we have at least one port in our state that's downstream
	 * of this branch, otherwise we can skip this branch
	 */
	list_for_each_entry(payload, &state->payloads, next) {
		if (!payload->pbn ||
			!drm_dp_mst_port_downstream_of_branch(payload->port, mstb))
			continue;

		found = true;
		break;
	}
	if (!found)
		return 0;

	if (mstb->port_parent)
		DP_INFO("[MSTB:%p] [MST PORT:%p] Checking bandwidth limits on [MSTB:%p]\n",
				mstb->port_parent->parent, mstb->port_parent, mstb);
	else
		DP_INFO("[MSTB:%p] Checking bandwidth limits\n", mstb);

	list_for_each_entry(port, &mstb->ports, next) {
		ret = drm_dp_mst_atomic_check_port_bw_limit(port, state);
		if (ret < 0)
			return ret;

		pbn_used += ret;
	}

	return pbn_used;
}

int dp_mst_payload_check(struct dp_mst *mst, struct drm_dp_mst_topology_state *topology_state)
{
	int ret = 0;

	/* check if total timeslot count of all payloads meet limitation */
	/* if vcpi of one payload doesn`t exist, create a vcpi for it */
	ret = dp_mst_atomic_check_payload_alloc_limits(&mst->mst_mgr, topology_state);
	if (ret)
		return ret;

	mutex_lock(&mst->mst_mgr.lock);
	/* check if payloads bandwidth meet limitation of the associated port. */
	/* check if total bandwidth of ports meet limitation of link bandwidth */
	ret = drm_dp_mst_atomic_check_mstb_bw_limit(mst->mst_mgr.mst_primary,
			topology_state);
	mutex_unlock(&mst->mst_mgr.lock);
	if (ret < 0)
		return ret;

	if (ret > (u32)topology_state->total_avail_slots * dfixed_trunc_change(topology_state->pbn_div)) {
		DP_ERROR("total bandwidth of payloads %d exceeds the limitation %d\n",
				ret, (u32)topology_state->total_avail_slots * dfixed_trunc_change(topology_state->pbn_div));
		return -EINVAL;
	}

	return 0;
}

/* used in encoder_atomic_check() */
int dp_mst_check_prepare_payload(struct dp_mst *mst, struct drm_atomic_state *state,
		struct drm_connector *connector)
{
	struct drm_dp_mst_topology_state *topology_state;
	struct drm_dp_mst_atomic_payload *payload;
	struct dp_display_stream *stream;
	struct dp_connector *dp_conn;
	struct dp_display *display;
	struct dp_panel *panel;
	u32 pbn_needed;
	int slot_needed;
	int ret;

	dp_conn = to_dp_connector(connector);
	display = dp_conn->display;
	stream = dp_conn->stream;
	panel = stream->panel;

	topology_state = drm_atomic_get_mst_topology_state(state, &mst->mst_mgr);
	payload = drm_atomic_get_mst_payload_state(topology_state, dp_conn->port);
	if (payload && payload->vc_start_slot != -1)
		return 0;

	/* check and allocate payload table */
	topology_state->pbn_div.full = dfixed_const(dp_mst_slot_pbn(
			display->link->phy_status.lane_count, display->link->phy_status.link_rate));

	pbn_needed = dp_mst_video_pbn(
			panel->video_info.timing.pixel_clock_khz,
			panel->video_info.timing.color_depth,
			dp_conn->port->fec_capable);

	/* just get needed time slot count, start_slot is not determined */
	slot_needed = drm_dp_atomic_find_time_slots(
			state,
			&mst->mst_mgr,
			dp_conn->port, pbn_needed);
	if (slot_needed < 0) {
		DP_STREAM_ERROR("failed to find time slot, ret: %d\n", stream->id, slot_needed);
		return -EPROTO;
	}

	DP_STREAM_INFO("pbn_needed:%d, pbn_div:%d, need to allocate time slot %d\n",
			stream->id, pbn_needed, dfixed_trunc_change(topology_state->pbn_div), slot_needed);

	/* check time slot and pbn, replace drm_dp_mst_atomic_check */
	ret = dp_mst_payload_check(mst, topology_state);
	if (ret) {
		DP_STREAM_ERROR("failed to check mst bandwidth, ret %d\n", stream->id, ret);
		ret = -EPROTO;
		goto fail;
	}

	payload = drm_atomic_get_mst_payload_state(topology_state, dp_conn->port);
	if (!payload) {
		ret = -EINVAL;
		goto fail;
	}

	/* write dpcd vc payload table */
	ret = drm_dp_add_payload_part1(&mst->mst_mgr, topology_state, payload);
	if (ret) {
		DP_STREAM_ERROR("failed to write sink payload table, ret %d\n", stream->id, ret);
		goto fail;
	}

	/* write source payload table, send act trigger */
	ret = dp_mst_update_source_payload_table(mst, topology_state);
	if (ret) {
		DP_STREAM_ERROR("failed to send act sequence, ret %d\n", stream->id, ret);
		goto fail;
	}

	/* send allocate payload sideband message */
	ret = drm_dp_add_payload_part2(&mst->mst_mgr, payload);
	if (ret) {
		DP_STREAM_ERROR("failed to write source payload table, vcpi:%d, ret %d\n",
				stream->id, ret, payload->vcpi);
		goto fail;
	}

	DP_INFO("topology state:%p\n", topology_state);
	list_for_each_entry(payload, &topology_state->payloads, next) {
		DP_INFO("  payload %p, vcpi:%d, pbn:%d, start:%d, count:%d\n",
				payload, payload->vcpi, payload->pbn, payload->vc_start_slot, payload->time_slots);
	}

	DP_INFO("available slot count: %d -> %d\n",
			mst->avail_slot_count, mst->avail_slot_count - slot_needed);
	mst->avail_slot_count -= slot_needed;

	return 0;

fail:
	slot_needed = drm_dp_atomic_find_time_slots(
			state,
			&mst->mst_mgr,
			dp_conn->port, 0);

	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static __maybe_unused int drm_dp_dpcd_write_payload(struct drm_dp_mst_topology_mgr *mgr,
		int id, u8 start_slot, u8 num_slots)
{
	u8 payload_alloc[3], status;
	int ret;
	int retries = 0;

	drm_dp_dpcd_writeb(mgr->aux, DP_PAYLOAD_TABLE_UPDATE_STATUS,
			   DP_PAYLOAD_TABLE_UPDATED);

	payload_alloc[0] = id;
	payload_alloc[1] = start_slot;
	payload_alloc[2] = num_slots;

	ret = drm_dp_dpcd_write(mgr->aux, DP_PAYLOAD_ALLOCATE_SET, payload_alloc, 3);
	if (ret != 3) {
		DP_INFO("failed to write payload allocation %d\n", ret);
		goto fail;
	}

retry:
	ret = drm_dp_dpcd_readb(mgr->aux, DP_PAYLOAD_TABLE_UPDATE_STATUS, &status);
	if (ret < 0) {
		DP_INFO("failed to read payload table status %d\n", ret);
		goto fail;
	}

	if (!(status & DP_PAYLOAD_TABLE_UPDATED)) {
		retries++;
		if (retries < 20) {
			usleep_range(10000, 20000);
			goto retry;
		}
		DP_INFO("status not set after read payload table status %d\n", status);
		ret = -EINVAL;
		goto fail;
	}
	ret = 0;
fail:
	return ret;
}
#else
int drm_dp_dpcd_write_payload(struct drm_dp_aux *aux,
		int id, u8 start_slot, u8 num_slots)
{
	u8 payload_alloc[3], status;
	int ret;
	int retries = 0;

	drm_dp_dpcd_writeb(aux, DP_PAYLOAD_TABLE_UPDATE_STATUS,
			   DP_PAYLOAD_TABLE_UPDATED);

	payload_alloc[0] = id;
	payload_alloc[1] = start_slot;
	payload_alloc[2] = num_slots;

	ret = drm_dp_dpcd_write(aux, DP_PAYLOAD_ALLOCATE_SET, payload_alloc, 3);
	if (ret != 3) {
		DP_INFO("failed to write payload allocation %d\n", ret);
		goto fail;
	}

retry:
	ret = drm_dp_dpcd_readb(aux, DP_PAYLOAD_TABLE_UPDATE_STATUS, &status);
	if (ret < 0) {
		DP_INFO("failed to read payload table status %d\n", ret);
		goto fail;
	}

	if (!(status & DP_PAYLOAD_TABLE_UPDATED)) {
		retries++;
		if (retries < 20) {
			usleep_range(10000, 20000);
			goto retry;
		}
		DP_INFO("status not set after read payload table status %d\n", status);
		ret = -EINVAL;
		goto fail;
	}
	ret = 0;
fail:
	return ret;
}
#endif

static int __poll_hpd_irq(struct drm_dp_mst_topology_mgr *mgr, enum dp_mst_down_msg_type type)
{
	struct dp_mst *mst = container_of(mgr, struct dp_mst, mst_mgr);
	struct dp_display *display = mst->display;
	bool down_msg_rdy = false;
	bool handled = false;
	u8 esi[4] = {0};
	u8 ack[4] = {0};
	u8 buffer[14];
	u8 byte = 0;
	int ret;
	u32 i;

	drm_dp_dpcd_read(&display->aux->base, 0x201, &byte, 1);
	drm_dp_dpcd_read(&display->aux->base, 0x2002, buffer, 14);

	if (type == DOWN_REPLY) {
		down_msg_rdy = (byte & BIT(4)) && (buffer[1] & BIT(4));
		if (down_msg_rdy)
			DP_DEBUG("DP_DOWN_REP_MSG_RDY\n");

		/* block up_req */
		buffer[1] &= ~BIT(5);
	} else if (type == UP_REQUEST) {
		down_msg_rdy = (byte & BIT(5)) && (buffer[1] & BIT(5));
		if (down_msg_rdy)
			DP_DEBUG("DP_UP_REQUEST_MST_RDY\n");

		/* block down_reply */
		buffer[1] &= ~BIT(4);
	}

	memcpy(esi, buffer, 4);
	memcpy(ack, buffer, 4);

	if (down_msg_rdy) {
		dp_mst_dump_sideband_msg(mst, type);

		drm_dp_mst_hpd_irq_handle_event(&mst->mst_mgr, esi, ack, &handled);

		for (i = 0; i < 3; i++) {
			ret = drm_dp_dpcd_writeb(&display->aux->base, 0x2003, ack[1]);
			if (ret == 1)
				break;
			DPU_MDELAY(1);
		}
		if (i == 3)
			DP_ERROR("failed to ACK DP_DOWN_REP_MSG_RDY, ret %d\n", ret);

		if (handled) {
			drm_dp_mst_hpd_irq_send_new_request(&mst->mst_mgr);
			handled = false;
		}

		return 0;
	}

	return -ETIMEDOUT;
}

static void dp_mst_poll_down_reply(struct drm_dp_mst_topology_mgr *mgr)
{
	__poll_hpd_irq(mgr, DOWN_REPLY);
}

static void dp_mst_poll_down_req(struct kthread_work *work)
{
	struct dp_mst *mst = container_of(work, struct dp_mst, work);

	while (!kthread_should_stop()) {
		DP_INFO("poll irq...\n");
		__poll_hpd_irq(&mst->mst_mgr, UP_REQUEST);
		DPU_UDELAY(200);
	}
}

static void __maybe_unused dp_mst_disable_affected_video_stream(struct dp_mst *mst,
		bool video_en_state[DP_MST_MAX_PAYLOAD_COUNT])
{
	struct drm_dp_mst_topology_state *topology_state =
			to_drm_dp_mst_topology_state(mst->mst_mgr.base.state);
	struct dp_hw_ctrl *hw_ctrl = mst->display->hw_modules.hw_ctrl;
	struct drm_dp_mst_atomic_payload *payload;
	bool changed[DP_MST_MAX_PAYLOAD_COUNT] = {0};
	int i;

	list_for_each_entry(payload, &topology_state->payloads, next) {
		struct drm_dp_mst_atomic_payload *other_payload;

		if (!payload->delete)
			continue;

		/* check payload whose timeslot has changed in sink */
		list_for_each_entry(other_payload, &topology_state->payloads, next) {
			if (other_payload->delete)
				continue;

			if (payload != other_payload && other_payload->vc_start_slot > payload->vc_start_slot) {
				struct dp_connector *dp_conn =
						container_of(other_payload->port->connector, struct dp_connector, base);

				changed[dp_conn->stream->id] = true;
			}
		}
	}

	for (i = 0; i < DP_MST_MAX_PAYLOAD_COUNT; i++)
		video_en_state[i] = dp_hw_ctrl_get_video_en_state(hw_ctrl->hw, i);

	/* close video stream of payload whose timeslot has changed */
	for (i = 0; i < DP_MST_MAX_PAYLOAD_COUNT; i++) {
		if (changed[i])
			dp_hw_ctrl_enable_video_transfer(hw_ctrl->hw, i, false);
	}
}

static void __maybe_unused dp_mst_restore_affected_video_stream(struct dp_mst *mst,
		bool video_en_state[DP_MST_MAX_PAYLOAD_COUNT])
{
	struct dp_hw_ctrl *hw_ctrl = mst->display->hw_modules.hw_ctrl;
	int i;

	/* restore video stream state of payload whose timeslot has changed */
	for (i = 0; i < DP_MST_MAX_PAYLOAD_COUNT; i++)
		dp_hw_ctrl_enable_video_transfer(hw_ctrl->hw, i, video_en_state[i]);
}

static inline void dp_mst_payload_table_clear(struct dp_mst *mst)
{
	memset(&mst->payload_table, 0, sizeof(mst->payload_table));
}

static inline void dp_mst_payload_table_set(struct dp_mst *mst, u8 start,
		u8 count, int id)
{
	mst->payload_table.unit[id].start = start;
	mst->payload_table.unit[id].count = count;

	/* range in [1, 4] */
	memset(mst->payload_table.slots + start, id + 1, count);
}

int dp_mst_update_source_payload_table(struct dp_mst *mst,
		struct drm_dp_mst_topology_state *topology_state)
{
	struct dp_display *display = mst->display;
	struct dp_hw_ctrl *hw_ctrl = display->hw_modules.hw_ctrl;
	struct drm_dp_mst_atomic_payload *payload;
	struct dp_connector *dp_conn;
	int i;

	dp_mst_payload_table_clear(mst);

	list_for_each_entry(payload, &topology_state->payloads, next) {
		if (!payload || payload->delete || payload->vc_start_slot == -1) {
			DP_INFO("invalid payload:%p\n", payload);
			continue;
		}

		DP_INFO("  payload %p, vcpi:%d, pbn:%d, start:%d, count:%d\n",
				payload, payload->vcpi, payload->pbn, payload->vc_start_slot, payload->time_slots);

		for_each_dp_connector(display, dp_conn, i) {
			if (payload->port == dp_conn->port) {
				DP_INFO(" update payload %p\n", payload);
				dp_mst_payload_table_set(mst, payload->vc_start_slot,
						payload->time_slots, dp_conn->stream->id);
				break;
			}
		}
	}

	hw_ctrl->ops->alloc_payload_table(hw_ctrl->hw, mst->payload_table.slots);

	return dp_link_send_act_sequence(mst->display->link);
}

/* drm registered funcs */
static struct dp_connector *find_avail_connector(struct dp_mst *mst)
{
	struct dp_display *display = mst->display;
	struct dp_connector *dp_conn;
	int i;

	for (i = 0; i < display->max_stream_count; i++) {
		dp_conn = to_dp_connector(display->connectors[i]);
		if (!dp_conn->is_used) {
			dp_conn->is_used = true;
			return dp_conn;
		}
	}

	DP_INFO("max connector achieved\n");

	return NULL;
}

static struct drm_connector_state *dp_mst_connector_atomic_duplicate_state(
		struct drm_connector *connector)
{
	struct drm_connector_state *conn_state;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return NULL;
	}

	conn_state = kzalloc(sizeof(*conn_state), GFP_KERNEL);
	if (!conn_state)
		return NULL;

	__drm_atomic_helper_connector_duplicate_state(connector, conn_state);

	return conn_state;
}

static void dp_mst_connector_atomic_destroy_state(
		struct drm_connector *connector,
		struct drm_connector_state *state)
{
	if (!connector || !state) {
		DP_ERROR("invalid parameters, %pK, %pK\n",
				connector, state);
		return;
	}

	__drm_atomic_helper_connector_destroy_state(state);

	kfree(state);
}

static void dp_mst_connector_destroy(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	DP_INFO("unconnectable connector:%p destroy\n", connector);

	dp_conn = to_dp_connector(connector);

	drm_connector_unregister(connector);
	drm_connector_cleanup(connector);

	kfree(dp_conn);
}

static void dump_connector(struct drm_connector *conn)
{
	DP_INFO("dp mst connector id: %d, prt:%p\n", conn->base.id, conn);

	DP_DEBUG("type: %x\n", conn->base.type);
	DP_DEBUG("dev: %p\n", conn->dev);
	DP_DEBUG("kdev: %p\n", conn->kdev);
	DP_DEBUG("attr: %p\n", conn->attr);
	DP_DEBUG("fwnode: %p", conn->fwnode);
	DP_DEBUG("state: %p\n", conn->state);
	DP_DEBUG("encoder: %p\n", conn->encoder);
	DP_DEBUG("ddc: %p\n", conn->ddc);
	DP_DEBUG("name:%s\n", conn->name);
}

static int dp_mst_connector_fill_modes(struct drm_connector *connector,
		uint32_t max_width, uint32_t max_height)
{
	int mode_count;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return 0;
	}

	mode_count = drm_helper_probe_single_connector_modes(connector,
			max_width, max_height);

	return mode_count;
}

static int dp_connector_atomic_set_property(
		struct drm_connector *connector,
		struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t val)
{
	if (!connector || !state || !property) {
		DP_ERROR("invalid parameters, %pK, %pK, %pK\n",
				connector, state, property);
		return -EINVAL;
	}

	DP_DEBUG("dp mst unconnected connector set property %s: %lld\n",
			property->name, val);

	return 0;
}

static int dp_connector_atomic_get_property(
		struct drm_connector *connector,
		const struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t *val)
{
	if (!connector || !state || !property || !val) {
		DP_ERROR("invalid parameters, %pK, %pK, %pK, %pK\n",
				connector, state, property, val);
		return -EINVAL;
	}

	DP_DEBUG("dp mst unconnected connector get property %s: %lld\n",
			property->name, *val);

	return 0;
}

/* rest connector_state */
static void dp_connector_reset(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;
	struct drm_connector_state *drm_conn_state;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dp_conn = to_dp_connector(connector);

	if (connector->state) {
		__drm_atomic_helper_connector_destroy_state(connector->state);

		kfree(connector->state);

		connector->state = NULL;
	}

	drm_conn_state = kzalloc(sizeof(*drm_conn_state), GFP_KERNEL);
	if (!drm_conn_state)
		return;

	/* drm_conn_state->connector = connector */
	__drm_atomic_helper_connector_reset(connector, drm_conn_state);
}

static const struct drm_connector_funcs unconnected_connector_funcs = {
	.atomic_duplicate_state = dp_mst_connector_atomic_duplicate_state,
	.atomic_destroy_state = dp_mst_connector_atomic_destroy_state,
	.destroy = dp_mst_connector_destroy,
	.fill_modes = dp_mst_connector_fill_modes,
	.atomic_set_property = dp_connector_atomic_set_property,
	.atomic_get_property = dp_connector_atomic_get_property,
	.reset = dp_connector_reset,
};

static int dp_connector_get_modes(struct drm_connector *connector)
{
	struct drm_display_mode *mode = NULL;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return -EINVAL;
	}

	dump_connector(connector);

	mode = drm_mode_duplicate(connector->dev, &predefined_modes[0]);
	if (mode)
		drm_mode_probed_add(connector, mode);

	return 1;
}

static int dp_connector_detect_ctx(struct drm_connector *connector,
		struct drm_modeset_acquire_ctx *ctx, bool force)
{
	if (!connector || !ctx) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, ctx);
		return -EINVAL;
	}

	return connector_status_disconnected;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static enum drm_mode_status dp_connector_mode_valid(
		struct drm_connector *connector,
		struct drm_display_mode *mode)
#else
static enum drm_mode_status dp_connector_mode_valid(
		struct drm_connector *connector,
		const struct drm_display_mode *mode)
#endif
{
	if (!connector || !mode) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, mode);
		return MODE_ERROR;
	}

	return MODE_OK;
}

static int dp_connector_atomic_check(struct drm_connector *connector,
		struct drm_atomic_state *state)
{
	struct drm_connector_state *conn_state = NULL;

	DP_INFO("dp mst connector atomic_check\n");

	if (!connector || !state) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, state);
		return -EINVAL;
	}

	conn_state = drm_atomic_get_connector_state(state, connector);

	if (IS_ERR_OR_NULL(conn_state)) {
		DP_ERROR("conn state is NULL\n");
		return -EINVAL;
	}

	return 0;
}

static const struct drm_connector_helper_funcs unconnected_connector_helper_ops = {
	.get_modes = dp_connector_get_modes,
	.detect_ctx = dp_connector_detect_ctx,
	.mode_valid = dp_connector_mode_valid,
	.atomic_check = dp_connector_atomic_check,
};

static struct drm_connector *add_connector(struct drm_dp_mst_topology_mgr *mgr,
		struct drm_dp_mst_port *port, const char *path)
{
	struct dp_mst *mst = container_of(mgr, struct dp_mst, mst_mgr);
	bool is_connectable = false;
	struct dp_connector *dp_conn;
	int ret = 0;

	/* judge if port is a display device */
	is_connectable = dp_mst_port_connected_status(port);
	if (is_connectable) {
		dp_conn = find_avail_connector(mst);
		if (dp_conn) {
			dp_conn->is_connected = true;
			dp_conn->port = port;
			drm_dp_mst_get_port_malloc(port);

			/* keep a ref to avoid mst_mgr destroy connector */
			drm_connector_get(&dp_conn->base);

			if (drm_connector_is_unregistered(&dp_conn->base))
				dp_conn->base.registration_state = DRM_CONNECTOR_INITIALIZING;

			DP_INFO("add connected connector[%d]:%p -> port: %p, ref count:%d\n",
					dp_conn->stream->id,
					&dp_conn->base,
					port,
					kref_read(&dp_conn->base.base.refcount));

			dp_conn->base.funcs->reset(&dp_conn->base);
			goto exit;
		}
	}
	dp_conn = kzalloc(sizeof(*dp_conn), GFP_KERNEL);
	if (!dp_conn)
		return NULL;

	ret = drm_connector_init(mgr->dev, &dp_conn->base,
			&unconnected_connector_funcs, DRM_MODE_CONNECTOR_DisplayPort);
	if (ret) {
		DP_ERROR("failed to init drm connector\n");
		kfree(dp_conn);
		return NULL;
	}

	dp_conn->base.helper_private = &unconnected_connector_helper_ops;
	dp_conn->base.funcs->reset(&dp_conn->base);

	DP_INFO("add unconnectable connector:%p -> port: %p\n",
			&dp_conn->base, port);
exit:
	return &dp_conn->base;
}

static const struct drm_dp_mst_topology_cbs mst_cbs = {
	.add_connector = add_connector,
	.poll_hpd_irq = dp_mst_poll_down_reply,
};

int dp_mst_mgr_init(struct dp_display *display)
{
	struct dp_mst *mst;
	int ret;

	mst = kzalloc(sizeof(struct dp_mst), GFP_KERNEL);
	if (!mst) {
		DP_ERROR("failed to allocate dp mst\n");
		return -ENOMEM;
	}

	DP_DEBUG("dp mst init\n");
	mst->display = display;
	mst->avail_slot_count = 63;
	mst->mst_mgr.cbs = &mst_cbs;
	ret = drm_dp_mst_topology_mgr_init(&mst->mst_mgr,
			display->drm_dev, &display->aux->base,
			AUX_MAX_BYTES_SIZE,
			DP_MST_MAX_PAYLOAD_COUNT, CONN_BASE_ID);
	if (ret) {
		kfree(mst);
		return ret;
	}

	kthread_init_worker(&mst->worker);
	kthread_init_work(&mst->work, dp_mst_poll_down_req);

	display->mst = mst;

	return 0;
}

void dp_mst_mgr_deinit(struct dp_mst *mst)
{
	kthread_flush_work(&mst->work);
	if (mst->task != NULL) {
		kthread_stop(mst->task);
		mst->task = NULL;
	}
	drm_dp_mst_topology_mgr_destroy(&mst->mst_mgr);

	kfree(mst);
}
