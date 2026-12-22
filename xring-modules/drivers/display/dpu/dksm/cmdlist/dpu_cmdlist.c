// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/platform_device.h>
#include <linux/of.h>
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_node.h"
#include "dpu_log.h"
#include "dpu_cmdlist.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_wfd.h"
#include "dpu_wb.h"
#include "dpu_stripe.h"
#include "dsi_connector.h"
#include "dpu_plane.h"
#include "dpu_hw_ulps.h"
#include "dpu_power_helper.h"
#include "dpu_cmdlist_priv.h"
#include "dpu_acquire_fence.h"
#include "dpu_platform_info.h"
#include "dpu_flow_ctrl.h"
#include "dpu_post_color.h"

#define NODE_SPLIT_NUM 16
#define BUF_SYNC_TIMEOUT_MSEC (1 * MSEC_PER_SEC)

static inline struct dpu_wb_connector *to_wb_connector(struct drm_connector *drm_conn)
{
	return to_dpu_wb_connector(drm_connector_to_writeback(drm_conn));
}

static void dpu_hw_rch_blks_prepare(struct dpu_plane *dpu_plane,
		u8 rch_layer_num[RCH_MAX])
{
	struct dpu_plane_state *pstate;
	u32 rch_id;

	rch_id = dpu_plane->hw_rch->hw.blk_id;
	pstate = to_dpu_plane_state(dpu_plane->base.state);

	rch_layer_num[rch_id]++;
	if (pstate->extender_mode == EXTENDER_MODE_V && rch_layer_num[rch_id] > NODE_SPLIT_NUM)
		pstate->color_node_id = cmdlist_node_create(rch_id, NORMAL_TYPE,
				PREPQ_RELOAD, CMDLIST_TOP_DPU);

	if (!is_cmdlist_node(pstate->rch_node_id))
		pstate->rch_node_id = cmdlist_node_create(rch_id, NORMAL_TYPE, 0, CMDLIST_TOP_DPU);
}

static void dpu_hw_pre_comps_special_blks_prepare(struct drm_crtc *crtc,
		s64 *node_id)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_kms->virt_ctrl.virt_hw_pre0_cmps0[drm_crtc_index(crtc)].hw.cmd_node = node_id;
	dpu_kms->virt_ctrl.virt_hw_pre1_cmps1[drm_crtc_index(crtc)].hw.cmd_node = node_id;
	dpu_kms->virt_ctrl.hw_wb_top->hw.cmd_node = node_id;
}

static void dpu_hw_lp_ctrl_blks_prepare(struct drm_crtc *crtc,
		s64 *node_id)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	dpu_kms->virt_ctrl.virt_hw_lpctrl[drm_crtc_index(crtc)].hw.cmd_node = node_id;
}

static u32 dpu_wb_stripe_wait_event_get(struct drm_connector *wb_connector)
{
	struct dpu_wb_connector *dpu_wb;

	if (wb_connector) {
		dpu_wb = to_wb_connector(wb_connector);
		if (dpu_wb->hw_wb) {
			if (dpu_wb->hw_wb->hw.blk_id == WB_ID_0)
				return WB0_RELOAD;
			else if (dpu_wb->hw_wb->hw.blk_id == WB_ID_1)
				return WB1_RELOAD;
		}
	}

	return 0;
}

static u32 dpu_cmp_node_wait_event_get(struct dpu_crtc *dpu_crtc)
{
	struct dpu_power_ctrl *power_ctrl;
	u32 wait_event = CMPS_RELOAD;

	power_ctrl = get_power_ctrl_inst(&dpu_crtc->base);
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_HW_ULPS) ||
			!is_dpu_lp_enabled(DPU_LP_HW_ULPS))
		return wait_event;

	wait_event |= dpu_cmdlist_node_wait_event_for_lp();

	return wait_event;
}

static void dpu_hw_wb_stripe_cmdlist_prepare(struct dpu_crtc *dpu_crtc,
		struct drm_connector *wb_connector)
{
	struct dpu_crtc_state *dpu_crtc_state;
	uint64_t wait_event;
	int index;

	dpu_crtc_state = to_dpu_crtc_state(dpu_crtc->base.state);
	if (!dpu_crtc_state || !dpu_crtc_state->comp_slice.node_count)
		return;

	if (!wb_connector)
		return;

	wait_event = CMPS_RELOAD | dpu_wb_stripe_wait_event_get(wb_connector);
	for (index = 0; index < dpu_crtc_state->comp_slice.node_count; index++) {
		if (is_cmdlist_node(dpu_crtc_state->comp_slice.node_id[index]))
			cmdlist_wait_event_update(dpu_crtc_state->comp_slice.node_id[index], wait_event);
	}
}

static bool dpu_stripe_wb_cmdlist_append(struct dpu_crtc *dpu_crtc,
		struct drm_connector *wb_connector, s64 frame_id, u32 cfg_rdy)
{
	struct dpu_crtc_state *dpu_crtc_state;
	int index;

	if (!wb_connector)
		return false;

	dpu_crtc_state = to_dpu_crtc_state(dpu_crtc->base.state);
	if (!dpu_crtc_state || !dpu_crtc_state->comp_slice.node_count)
		return false;

	for (index = 0; index < dpu_crtc_state->comp_slice.node_count; index++) {
		if (is_cmdlist_node(dpu_crtc_state->comp_slice.node_id[index])) {
			cmdlist_cfg_rdy_set(dpu_crtc_state->comp_slice.node_id[index], cfg_rdy);
			cmdlist_frame_node_append(frame_id, &dpu_crtc_state->comp_slice.node_id[index],
					USED_BY_FRAME);
		}
	}

	return true;
}

static void dpu_hw_mixer_blks_prepare(struct dpu_crtc *dpu_crtc,
		struct drm_connector *wb_connector)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_wb_connector *dpu_wb;

	DPU_CMDLIST_DEBUG("Enter\n");
	dpu_crtc_state = to_dpu_crtc_state(dpu_crtc->base.state);

	dpu_crtc->hw_mixer->hw.cmd_node = &dpu_crtc_state->node_id;
	if (dpu_crtc->hw_post_pipe_top)
		dpu_crtc->hw_post_pipe_top->hw.cmd_node = &dpu_crtc_state->node_id;
	if (dpu_crtc->hw_dsc)
		dpu_crtc->hw_dsc->hw.cmd_node = &dpu_crtc_state->node_id;

	if (dpu_crtc->hw_outctrl_pre_cmps)
		dpu_crtc->hw_outctrl_pre_cmps->hw.cmd_node = &dpu_crtc_state->node_id;

	if (dpu_crtc->hw_dsc_wdma)
		dpu_crtc->hw_dsc_wdma->hw.cmd_node = &dpu_crtc_state->node_id;
	if (dpu_crtc->hw_dsc_rdma_demura)
		dpu_crtc->hw_dsc_rdma_demura->hw.cmd_node = &dpu_crtc_state->node_id;
	if (dpu_crtc->hw_dsc_rdma)
		dpu_crtc->hw_dsc_rdma->hw.cmd_node = &dpu_crtc_state->node_id;
	if (dpu_crtc->hw_dsc_rdma_top)
		dpu_crtc->hw_dsc_rdma_top->hw.cmd_node = &dpu_crtc_state->node_id;

	if (wb_connector) {
		dpu_wb = to_wb_connector(wb_connector);
		if (dpu_wb->hw_wb)
			dpu_wb->hw_wb->hw.cmd_node = &dpu_crtc_state->node_id;
		if (dpu_wb->hw_wb_scaler)
			dpu_wb->hw_wb_scaler->hw.cmd_node = &dpu_crtc_state->node_id;
	}

	dpu_hw_lp_ctrl_blks_prepare(&dpu_crtc->base, &dpu_crtc_state->node_id);
	dpu_hw_pre_comps_special_blks_prepare(&dpu_crtc->base, &dpu_crtc_state->node_id);
	dpu_hw_postpq_blks_prepare(dpu_crtc->postpq, &dpu_crtc_state->node_id);

	if (!is_cmdlist_node(dpu_crtc_state->node_id))
		dpu_crtc_state->node_id = cmdlist_node_create(
				RCH_MAX + dpu_crtc->hw_mixer->hw.blk_id, NORMAL_TYPE,
				dpu_cmp_node_wait_event_get(dpu_crtc), CMDLIST_TOP_DPU);
	else
		cmdlist_wait_event_update(dpu_crtc_state->node_id,
				dpu_cmp_node_wait_event_get(dpu_crtc));
}

static void dpu_connector_blks_prepare(struct drm_connector *connector,
		int cmps_id)
{
	struct dsi_connector_state *dsi_conn_state;
	struct dsi_connector *dsi_conn;
	struct dsi_ctrl *ctrl;
	u32 i;

	DPU_CMDLIST_DEBUG("+\n");
	dsi_conn = to_dsi_connector(connector);
	dsi_conn_state = to_dsi_connector_state(connector->state);

	display_for_each_active_port(i, dsi_conn->display) {
		ctrl = dsi_conn->display->port[i].ctrl;

		ctrl->ctrl_hw.ctrl_blks.dctrl_blk->cmd_node = &dsi_conn_state->node_id;
		ctrl->ctrl_hw.ctrl_blks.dsctrl_blk->cmd_node = &dsi_conn_state->node_id;
		ctrl->ctrl_hw.ctrl_blks.dpu_phy_blk->cmd_node = &dsi_conn_state->node_id;
		dsi_conn->display->port[i].tmg->tmg_hw.hw_blk.cmd_node = &dsi_conn_state->node_id;
	}
	dsi_conn_state->node_id = cmdlist_node_create(RCH_MAX + cmps_id,
			NORMAL_TYPE, 0, CMDLIST_TOP_DPU);

	DPU_CMDLIST_DEBUG("-\n");
}

void dpu_hw_cmdlist_enable(u32 channel_mask, bool enable)
{
	struct cmdlist_base *base = get_cmdlist_instance(CMDLIST_TOP_DPU);
	u32 i;

	DPU_CMDLIST_DEBUG("+\n");
	if (!base) {
		DPU_CMDLIST_ERROR("base is nullptr\n");
		return;
	}

	if (!channel_mask) {
		DPU_CMDLIST_DEBUG("channel_mask is null\n");
		return;
	}

	enable = g_dpu_cmdlist_enable ? enable : false;
	for (i = 0; i < base->channel_count; i++) {
		if (BIT(i) & channel_mask)
			cmdlist_config_enable(base, i, enable);
	}

	DPU_CMDLIST_DEBUG("-\n");
}

static void dpu_cmdlist_enable(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_crtc *dpu_crtc;
	struct cmdlist_base *cmdlist;
	u32 new_rch_mask, old_rch_mask;
	u32 channel_mask = 0;
	u32 pipe_id;
	int i;

	DPU_CMDLIST_DEBUG("+\n");
	/* step1, do cmdlist rch channel configure */
	new_rch_mask = to_dpu_crtc_state(new_state)->rch_mask;
	old_rch_mask = to_dpu_crtc_state(old_state)->rch_mask;
	pipe_id = drm_crtc_index(new_state->crtc);
	cmdlist = get_cmdlist_instance(CMDLIST_TOP_DPU);

	spin_lock(&cmdlist->channel_mask_lock);
	cmdlist->channel_mask[pipe_id] = new_rch_mask;
	for (i = 0; i < MAX_PIPELINE_COUNT; i++)
		channel_mask |= cmdlist->channel_mask[i];

	channel_mask = old_rch_mask & ~channel_mask;
	spin_unlock(&cmdlist->channel_mask_lock);

	DPU_CMDLIST_DEBUG("new_rch_mask=%u old_rch_mask=%u channel_mask=%u\n",
			new_rch_mask, old_rch_mask, channel_mask);

	dpu_hw_cmdlist_enable(new_rch_mask, true);
	dpu_hw_cmdlist_enable(channel_mask, false);

	/* step2, do cmdlist mixer channel configure */
	dpu_crtc = to_dpu_crtc(new_state->crtc);
	hw_mixer = dpu_crtc->hw_mixer;
	channel_mask = BIT(hw_mixer->hw.blk_id + RCH_MAX);

	dpu_hw_cmdlist_enable(channel_mask, true);

	if (need_disable_crtc(new_state))
		dpu_hw_cmdlist_enable(channel_mask, false);

	DPU_CMDLIST_DEBUG("-\n");
}

static inline u32 sort_plane(struct drm_device *dev, u32 plane_mask,
		struct dpu_plane *sorted_dpu_plane[MAX_PLANE_COUNT])
{
	struct dpu_plane *dpu_plane;
	struct drm_plane *plane;
	u32 valid_plane_count = 0;
	u8 i = 0;
	u8 j = 0;
	u32 m = 0;
	u32 n = 0;

	drm_for_each_plane_mask(plane, dev, plane_mask) {
		dpu_plane = to_dpu_plane(plane);
		if (!dpu_plane->hw_rch)
			continue;

		sorted_dpu_plane[valid_plane_count++] = dpu_plane;
	}

	/* sort plane order by dpu_plane_state.base.crtc_y */
	for (i = 0; i < valid_plane_count; i++) {
		for (j = i + 1; j < valid_plane_count; j++) {
			m = sorted_dpu_plane[i]->base.state->crtc_y;
			n = sorted_dpu_plane[j]->base.state->crtc_y;
			if (n < m)
				swap(sorted_dpu_plane[i], sorted_dpu_plane[j]);
		}
	}

	return valid_plane_count;
}

void dpu_cmdlist_prepare(struct dpu_kms_module_param *param)
{
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *crtc_state = param->new_state;
	struct drm_connector *connector;
	struct dpu_plane *dpu_plane;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	struct drm_plane *plane;
	u8 rch_layer_num[RCH_MAX];
	u32 mask;

	dpu_kms = to_dpu_drm_dev(crtc->dev)->dpu_kms;
	dpu_crtc = to_dpu_crtc(crtc);
	memset(rch_layer_num, 0, sizeof(rch_layer_num[0]) * RCH_MAX);

	mask = crtc_state->plane_mask;
	drm_for_each_plane_mask(plane, dpu_kms->drm_dev, mask) {
		dpu_plane = to_dpu_plane(plane);
		if (!dpu_plane->hw_rch)
			continue;

		dpu_hw_rch_blks_prepare(dpu_plane, rch_layer_num);

		dpu_hw_plane_stripe_cmdlist_prepare(plane);
	}

	mask = crtc_state->connector_mask;
	connector = find_connector(dpu_kms->drm_dev, mask, DRM_MODE_CONNECTOR_WRITEBACK);
	dpu_hw_mixer_blks_prepare(dpu_crtc, connector);
	dpu_hw_wb_stripe_cmdlist_prepare(dpu_crtc, connector);

	connector = find_connector(dpu_kms->drm_dev, mask, DRM_MODE_CONNECTOR_DSI);
	if (connector)
		dpu_connector_blks_prepare(connector, dpu_crtc->hw_mixer->hw.blk_id);
}

void dpu_cmdlist_commit(struct dpu_kms_module_param *param)
{
	struct drm_atomic_state *state = param->state;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_plane *sorted_dpu_plane[MAX_PLANE_COUNT];
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dsi_connector_state *dsi_conn_state;
	struct dpu_wb_connector *dpu_wb_conn;
	struct dpu_virt_pipeline *pipeline;
	struct drm_connector *connector;
	struct dpu_plane *dpu_plane;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	u32 valid_plane_count;
	u8 append_flag;
	u8 extender_mode;
	u32 cmps_id;
	u32 cfg_rdy;
	u32 rch_id;
	u32 mask;
	u32 qos;
	u32 i;

	DPU_CMDLIST_DEBUG("Enter\n");

	dpu_kms = to_dpu_drm_dev(crtc->dev)->dpu_kms;
	dpu_crtc_state = to_dpu_crtc_state(new_state);
	pipeline = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];

	dpu_crtc = to_dpu_crtc(crtc);
	cmps_id = dpu_crtc->hw_mixer->hw.blk_id;

	if (pipeline->actived_cmdlist_frame_id)
		cmdlist_frame_destroy(pipeline->actived_cmdlist_frame_id);
	pipeline->actived_cmdlist_frame_id = pipeline->cmdlist_frame_id;
	pipeline->cmdlist_frame_id = cmdlist_frame_create(CMDLIST_TOP_DPU);

	dpu_cmdlist_enable(dpu_kms, state, old_state, new_state);

	dpu_hw_ulps_disable_with_cmdlist(new_state);

	valid_plane_count = sort_plane(dpu_kms->drm_dev, new_state->plane_mask,
			sorted_dpu_plane);

	dpu_flow_qos_get(FLOW_QOS_CMDLIST, NULL, &qos);

	for (i = 0; i < valid_plane_count; i++) {
		dpu_plane = sorted_dpu_plane[i];
		dpu_plane_state = to_dpu_plane_state(dpu_plane->base.state);
		extender_mode = dpu_plane_state->extender_mode;

		cmdlist_layer_y_pos_set(dpu_plane_state->rch_node_id, dpu_plane_state->base.crtc_y);

		if (extender_mode == EXTENDER_MODE_RIGHT) {
			dpu_plane_state->rch_node_id = 0;
			continue;
		}

		if (!dpu_plane->hw_rch) {
			DPU_WARN("hw_rch is null\n");
			return;
		}
		rch_id = dpu_plane->hw_rch->hw.blk_id;

		append_flag = dpu_plane_state->is_usr_node ? USED_BY_FRAME : DELETE_WITH_FRAME;
		cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
				&dpu_plane_state->rch_node_id, append_flag);
		if (dpu_plane_state->color_node_id) {
			cmdlist_cfg_rdy_set(dpu_plane_state->color_node_id,
					CMDLIST_PREPQ_CFG_RDY(rch_id));
			cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
					&dpu_plane_state->color_node_id, DELETE_WITH_FRAME);
		}

		if (dpu_wfd_sink_cmdlist_append(&dpu_plane->base, pipeline->cmdlist_frame_id) ||
				dpu_stripe_plane_cmdlist_append(&dpu_plane->base,
				pipeline->cmdlist_frame_id)) {
			cmdlist_wait_event_update(dpu_plane_state->rch_node_id, 0);
			cmdlist_cfg_rdy_set(dpu_plane_state->rch_node_id, 0);
		} else {
			cfg_rdy = CMDLIST_RDMA_CFG_RDY(rch_id);
			if (!dpu_plane_state->color_node_id)
				cfg_rdy |= CMDLIST_PREPQ_CFG_RDY(rch_id);

			cmdlist_cfg_rdy_set(dpu_plane_state->rch_node_id, cfg_rdy);
			cmdlist_wait_event_update(dpu_plane_state->rch_node_id, RDMA_RELOAD | PREPQ_RELOAD);
		}

		dpu_plane->hw_rch->hw.cmd_node = NULL;

		cmdlist_qos_config(get_cmdlist_instance(CMDLIST_TOP_DPU), rch_id, qos);
	}

	mask = new_state->connector_mask;
	cfg_rdy = CMDLIST_CMPS_CFG_RDY(cmps_id);
	connector = find_connector(dpu_kms->drm_dev, mask, DRM_MODE_CONNECTOR_WRITEBACK);
	if (connector) {
		dpu_wb_conn = to_wb_connector(connector);
		if (dpu_wb_conn->hw_wb)
			cfg_rdy |= CMDLIST_WB_CFG_RDY(dpu_wb_conn->hw_wb->hw.blk_id);
	}

	connector = find_connector(dpu_kms->drm_dev, mask, DRM_MODE_CONNECTOR_DSI);
	if (connector) {
		dsi_cmd_cmdlist_node_append(connector, pipeline->cmdlist_frame_id);

		dsi_conn_state = to_dsi_connector_state(connector->state);
		cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
			&dsi_conn_state->node_id, DELETE_WITH_FRAME);
	}

	cmdlist_cfg_rdy_set(dpu_crtc_state->node_id, cfg_rdy);
	append_flag = dpu_crtc_state->is_usr_node ? USED_BY_FRAME : DELETE_WITH_FRAME;
	cmdlist_frame_node_append(pipeline->cmdlist_frame_id,
			&dpu_crtc_state->node_id, append_flag);

	connector = find_connector(dpu_kms->drm_dev, mask, DRM_MODE_CONNECTOR_WRITEBACK);
	if (connector) {
		if (dpu_stripe_wb_cmdlist_append(dpu_crtc, connector, pipeline->cmdlist_frame_id, cfg_rdy)) {
			cmdlist_wait_event_update(dpu_crtc_state->node_id, 0);
			cmdlist_cfg_rdy_set(dpu_crtc_state->node_id, 0);
		}
	}

	dpu_crtc->hw_mixer->hw.cmd_node = NULL;

	dpu_hw_ulps_enable_with_cmdlist(new_state);

	cmdlist_qos_config(get_cmdlist_instance(CMDLIST_TOP_DPU), cmps_id + RCH_MAX, qos);

	if (g_dpu_cmdlist_enable)
		cmdlist_frame_commit(pipeline->cmdlist_frame_id);
	else
		cmdlist_frame_commit_cpu(pipeline->cmdlist_frame_id);
	cmdlist_frame_dump(pipeline->cmdlist_frame_id, dpu_crtc_state->frame_no);

	dpu_exception_status_update(dpu_kms, crtc, false);

	DPU_CMDLIST_DEBUG("Exit\n");
}

void dpu_cmdlist_plane_node_update(struct dpu_plane *dpu_plane)
{
	struct dpu_plane_state *pstate;
	struct plane_color *color;
	s64 *color_node;

	pstate = to_dpu_plane_state(dpu_plane->base.state);
	dpu_plane->hw_rch->hw.cmd_node = pstate->is_usr_node ? NULL : &pstate->rch_node_id;

	color = dpu_plane->color;
	if (!color)
		return;

	color_node = pstate->color_node_id ? &pstate->color_node_id : &pstate->rch_node_id;
	dpu_pre_color_set_cmd_node(color, color_node);
}

int dpu_cmdlist_node_wait_for_sync(s64 id)
{
	struct cmdlist_node *node = NULL;
	int rc = 0;

	DPU_CMDLIST_DEBUG("+");

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	if (!node->fence)
		return 0;

	rc = dpu_acquire_fence_wait((struct dma_fence *)node->fence, BUF_SYNC_TIMEOUT_MSEC);
	if (rc != 0) {
		DPU_CMDLIST_ERROR("wait for fence: %pK fail", node->fence);
	} else {
		dpu_acquire_fence_signal_release((struct dma_fence *)node->fence);
		node->fence = NULL;
	}

	DPU_CMDLIST_DEBUG("-");
	return 0;
}
