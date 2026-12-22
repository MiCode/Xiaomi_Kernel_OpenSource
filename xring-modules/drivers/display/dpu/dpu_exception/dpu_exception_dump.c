// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#include <linux/dma-buf.h>
#include <linux/mm.h>
#include <linux/io.h>
#include <linux/timekeeping.h>
#include <drm/drm_plane.h>
#include <drm/drm_atomic.h>
#include <drm/drm_device.h>
#include <linux/kobject.h>
#include <linux/namei.h>

#include "dpu_exception_dump.h"
#include "dksm_mem_pool.h"
#include "dpu_virt_pipe.h"
#include "dpu_crtc.h"
#include "dsi_encoder.h"
#include "dpu_log.h"
#include "dpu_exception.h"
#include "dpu_kms.h"
#include "dpu_plane.h"
#include "dpu_gem.h"
#include "dpu_virt_pipe.h"
#include "dpu_format.h"
#include "dsi_encoder.h"
#include "dsi_connector.h"
#include "dpu_core_perf.h"
#include "dpu_power_mgr.h"
#include "dpu_cmdlist_dbg.h"

#include "dpu_hw_rch.h"
#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_ctl_top.h"
#include "dpu_hw_rch_top.h"
#include "dpu_hw_wb_top.h"
#include "dpu_hw_mixer.h"
#include "dpu_hw_dsc_rdma_top.h"
#include "dpu_hw_dsc_rdma.h"
#include "dpu_hw_dsc_wdma.h"
#include "dpu_intr_core.h"
#include "dpu_hw_ulps.h"
#include "dsi_deeplp11.h"
#include "dpu_hw_dfx.h"

void dpu_encoder_status_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_virt_pipe_state *working_state = &pipeline->working_state;
	struct dpu_virt_pipe_state *pending_state = &pipeline->pending_state;
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;
	struct drm_connector *connector;
	u32 connectror_mask;

	DPU_INFO("cfg ts %12lld(us) curr ts %12lld(us)\n",
			ktime_to_us(pipeline->cfg_timestamp),
			ktime_to_us(ktime_get()));

	connectror_mask = pending_state->new_connector_mask | pending_state->old_connector_mask |
			working_state->new_connector_mask | working_state->old_connector_mask;
	for (connector = __find_connector(pipeline->dpu_kms->drm_dev, &connectror_mask);
			connector; connector = __find_connector(
			pipeline->dpu_kms->drm_dev, &connectror_mask)) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			dsi_encoder = to_dsi_encoder(dsi_connector->encoder);
			dsi_encoder_status_dump(dsi_encoder);
		}
	}
}

static void __dpu_plane_state_dump(const char *label,
		struct drm_plane_state *plane_state,
		struct dpu_plane_state *dpu_state)
{
	const char *none = "-";

	if (!plane_state || !dpu_state) {
		DPU_INFO("[%s] rch=%s z=%s rot=%s src=%s dst=%s ext=%s",
			 label, none, none, none, none, none, none);
		return;
	}

	DPU_INFO("  [%s] rch=%d z=%u rot=(%s%s%s%s) dst:(0x%x,0x%x,0x%x,0x%x) ext=%d",
			 label,
			 dpu_state->rch_id,
			 plane_state->zpos,
			 (plane_state->rotation & DRM_MODE_ROTATE_0) ? "ROT0" : "",
			 (plane_state->rotation & DRM_MODE_ROTATE_90) ? "ROT90" : "",
			 (plane_state->rotation & DRM_MODE_REFLECT_X) ? "FLIP_H" : "",
			 (plane_state->rotation & DRM_MODE_REFLECT_Y) ? "FLIP_V" : "",
			 plane_state->crtc_x,
			 plane_state->crtc_y,
			 plane_state->crtc_x + plane_state->crtc_w,
			 plane_state->crtc_y + plane_state->crtc_h,
			 dpu_state->extender_mode);
}

static void dpu_plane_state_dump(struct drm_atomic_state *old_state)
{
	struct drm_plane_state *old_plane_state, *new_plane_state;
	struct dpu_plane_state *dpu_old_plane_state, *dpu_new_plane_state;
	struct drm_plane *plane;
	int i;

	if (!old_state) {
		DPU_ERROR("invalid atomic state\n");
		return;
	}

	for_each_oldnew_plane_in_state(old_state, plane, old_plane_state, new_plane_state, i) {
		if (!plane || !new_plane_state) {
			DPU_WARN("skip invalid plane[%d]\n", i);
			continue;
		}

		dpu_new_plane_state = to_dpu_plane_state(new_plane_state);
		dpu_old_plane_state = old_plane_state ? to_dpu_plane_state(old_plane_state) : NULL;

		DPU_INFO("plane[%d]:\n", i);
		__dpu_plane_state_dump("new", new_plane_state, dpu_new_plane_state);
		__dpu_plane_state_dump("old", old_plane_state, dpu_old_plane_state);
	}
}

void dpu_hw_status_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_outctrl_pre_cmps *hw_outctrl_pre_cmps;
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_intr_context *intr_ctx;
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct dpu_hw_rch_top *hw_rch_top;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_hw_rch *hw_rch;
	struct dpu_pre_color_hw_blks *hw_prepq;
	struct dpu_crtc *dpu_crtc;
	enum dpu_intr_type intr_type;
	int ret;
	int i;
	int mask = 0;

	dpu_crtc = to_dpu_crtc(crtc_state->crtc);
	hw_mixer = dpu_crtc->hw_mixer;
	hw_ctl_top = pipeline->dpu_kms->virt_ctrl.hw_ctl_top;
	hw_wb_top = pipeline->dpu_kms->virt_ctrl.hw_wb_top;
	hw_scene_ctl = pipeline->hw_scene_ctl;
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	hw_outctrl_pre_cmps = dpu_crtc->hw_outctrl_pre_cmps;
	hw_mixer = dpu_crtc->hw_mixer;
	intr_ctx = pipeline->dpu_kms->virt_ctrl.intr_ctx;

	if (hw_ctl_top)
		hw_ctl_top->ops.status_dump(&hw_ctl_top->hw);

	if (hw_scene_ctl)
		hw_scene_ctl->ops.status_dump(&hw_scene_ctl->hw);

	if (dpu_crtc->postpq)
		dpu_crtc->postpq->funcs->status_dump(crtc_state->crtc);

	if (hw_post_pipe_top)
		hw_post_pipe_top->ops.status_dump(&hw_post_pipe_top->hw);

	if (hw_outctrl_pre_cmps)
		hw_outctrl_pre_cmps->ops.status_dump(&hw_outctrl_pre_cmps->hw);

	if (hw_wb_top) {
		hw_wb_top->ops.debug_enable(&hw_wb_top->hw, false);
		hw_wb_top->ops.status_dump(&hw_wb_top->hw);
	}

	if (dpu_crtc->platform_ops && dpu_crtc->platform_ops->post_pipe_status_dump)
		dpu_crtc->platform_ops->post_pipe_status_dump(crtc_state->crtc);

	if (hw_mixer)
		hw_mixer->ops.status_dump(&hw_mixer->hw);

	if (dpu_crtc->hw_dsc_rdma_top)
		dpu_crtc->hw_dsc_rdma_top->ops.status_dump(&dpu_crtc->hw_dsc_rdma_top->hw);

	if (dpu_crtc->hw_dsc_rdma)
		dpu_crtc->hw_dsc_rdma->ops.status_dump(&dpu_crtc->hw_dsc_rdma->hw);
	if (dpu_crtc->hw_dsc_rdma_demura)
		dpu_crtc->hw_dsc_rdma_demura->ops.status_dump(&dpu_crtc->hw_dsc_rdma_demura->hw);

	if (dpu_crtc->hw_dsc_wdma)
		dpu_crtc->hw_dsc_wdma->ops.status_dump(&dpu_crtc->hw_dsc_wdma->hw);

	if (intr_ctx->hw_intr)
		intr_ctx->hw_intr->ops.status_dump(&intr_ctx->hw_intr->hw);

	dpu_idle_status_dump();
	dpu_virt_pipe_sw_start_dump(pipeline);

	dpu_hw_tmg_mclk_auto_cg_dump();
	dpu_hw_ulps_status_dump(crtc_state);
	dsi_deeplp11_status_dump(crtc_state);

	/* cancel the call to dpu_kms_hw_status_clear if needed */
	DPU_INFO("working rch status dump\n");
	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = pipeline->working_state.rch[i];
		hw_rch_top = pipeline->working_state.rch_top[i];
		hw_prepq = &pipeline->working_state.prepq[i];

		if (!hw_rch)
			continue;

		mask |= BIT(i);
		hw_rch->ops.status_dump(&hw_rch->hw);
		// hw_rch_top->ops.status_dump(&hw_rch_top->hw);
		dpu_pre_color_status_dump(hw_prepq);
	}

	DPU_INFO("pending rch status dump\n");
	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = pipeline->pending_state.rch[i];
		hw_rch_top = pipeline->pending_state.rch_top[i];
		hw_prepq = &pipeline->pending_state.prepq[i];

		if (!hw_rch || BIT(i) & mask)
			continue;
		hw_rch->ops.status_dump(&hw_rch->hw);
		// hw_rch_top->ops.status_dump(&hw_rch_top->hw);
		dpu_pre_color_status_dump(hw_prepq);
	}
	dpu_plane_state_dump(pipeline->commit_ctx.state);

	ret = dpu_intr_type_get(crtc_state->crtc, &intr_type);
	if (!ret)
		dpu_interrupt_status_dump(intr_ctx, intr_type);

	dpu_encoder_status_dump(pipeline, crtc_state);
}

void dpu_send_exception_dump_event(struct drm_crtc *crtc)
{
	struct drm_device *dev = crtc->dev;
	char event[32];
	char *envp[2];
	bool need_dump = true;
	int ret;

	/* notify HWC for exception dump event*/
	snprintf(event, sizeof(event), "NEED_EXCEPTION_DUMP=%d", need_dump);

	envp[0] = event;
	envp[1] = NULL;

	ret = kobject_uevent_env(&dev->primary->kdev->kobj, KOBJ_CHANGE, envp);
	if (ret)
		DPU_INFO("send event fail");

	DPU_INFO("send uevent: NEED_EXCEPTION_DUMP\n");
}

void dpu_frame_info_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_virt_pipe_state *working_state = &pipeline->working_state;
	struct dpu_virt_pipe_state *pending_state = &pipeline->pending_state;

	DPU_INFO("pending mode info vrefresh new %d(hz) old %d(hz)\n",
			pending_state->new_vrefresh_rate, pending_state->old_vrefresh_rate);

	DPU_INFO("working mode info vrefresh new %d(hz) old %d(hz)\n",
			working_state->new_vrefresh_rate, working_state->old_vrefresh_rate);

	DPU_INFO("new rch: 0x%x old rch: 0x%x\n",
			pending_state->rch_mask,
			working_state->rch_mask);

	if (working_state->partial_update)
		DPU_INFO("old partial update cfg height 0x%x to 0x%x\n",
				working_state->old_height,
				working_state->new_height);

	if (pending_state->partial_update)
		DPU_INFO("new partial update cfg height 0x%x to 0x%x\n",
				pending_state->old_height,
				pending_state->new_height);

	for (int idx = 0; idx < MAX_PIPELINE_COUNT; idx++) {
		struct dpu_virt_pipeline *vp = &pipeline->dpu_kms->virt_pipeline[idx];

		working_state = &vp->working_state;
		if (!working_state->rch_mask || (idx == pipeline->index))
			continue;

		DPU_INFO("pipe[%d] working frame: %llu rch_mask=0x%x ts=%d (us)\n",
			idx, working_state->new_frame_num, working_state->rch_mask,
			working_state->present_timestamp);
	}
}

void dpu_core_perf_dump(struct dpu_kms *dpu_kms)
{
	struct dpu_core_perf *core_perf;

	if (!dpu_kms || !dpu_kms->core_perf)
		return;

	core_perf = dpu_kms->core_perf;

	if (core_perf->platform_ops && core_perf->platform_ops->dump)
		core_perf->platform_ops->dump(dpu_kms);
}

void dpu_dvfs_status_dump(struct dpu_kms *dpu_kms)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;

	if (!dpu_kms || !dpu_kms->core_perf)
		return;

	dvfs_mgr = &dpu_kms->core_perf->hw_dvfs_mgr;

	if (dvfs_mgr && dvfs_mgr->platform_ops->dvfs_status_dump)
		dvfs_mgr->platform_ops->dvfs_status_dump(dvfs_mgr, 1);
}

void dpu_exception_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_hw_rch *hw_rch;
	struct dpu_crtc *dpu_crtc;
	struct drm_plane *plane;
	struct drm_plane_state *old_pstate;
	struct drm_plane_state *new_pstate;
	struct dpu_plane_state *dpu_pstate;
	struct dpu_gem_object *gem_obj;
	struct dpu_pre_color_hw_blks *hw_prepq;
	struct drm_atomic_state *state;
	int i;

	if (!pipeline || !crtc_state) {
		DPU_ERROR("invalid parameter %pK, %pK\n",
				pipeline, crtc_state);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc_state->crtc);
	hw_mixer = dpu_crtc->hw_mixer;
	state = pipeline->commit_ctx.state;

	dpu_core_perf_dump(pipeline->dpu_kms);
	dpu_ddr_dvfs_ok_dump(pipeline->dpu_kms->ddr_dvfsok_info);
	dpu_frame_info_dump(pipeline, crtc_state);
	dpu_idle_status_dump();
	dpu_virt_pipe_sw_start_dump(pipeline);

	for_each_oldnew_plane_in_state(state, plane, old_pstate, new_pstate, i) {
		if (!new_pstate->fb || !new_pstate->fb->obj[0])
			continue;

		gem_obj = to_dpu_gem_obj(new_pstate->fb->obj[0]);
		if (!gem_obj->dmabuf)
			continue;

		dpu_pstate = to_dpu_plane_state(new_pstate);
		DPU_INFO("rch[%d] buf=%s\n", dpu_pstate->rch_id,
				gem_obj->dmabuf->name);
	}

	dpu_power_get_helper(DPU_ALL_PARTITIONS);

	dpu_dvfs_status_dump(pipeline->dpu_kms);

	if (hw_mixer)
		hw_mixer->ops.status_dump(&hw_mixer->hw);

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = pipeline->working_state.rch[i];
		hw_prepq = &pipeline->working_state.prepq[i];

		if (!hw_rch)
			continue;

		hw_rch->ops.status_dump(&hw_rch->hw);
		dpu_pre_color_status_dump(hw_prepq);
	}

	dpu_power_put_helper(DPU_ALL_PARTITIONS);
}
