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
#include <uapi/linux/sched/types.h>
#include <linux/of.h>
#include <linux/kernel.h>
#include <drm/drm_atomic.h>
#include <drm/drm_plane.h>
#include <drm/drm_crtc.h>
#include <drm/drm_vblank.h>
#include <drm/drm_atomic_helper.h>

#include <soc/xring/perf_actuator.h>

#include "dpu_drv.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_plane.h"
#include "dpu_wb.h"
#include "dsi_connector.h"
#include "dsi_encoder.h"
#include "dsi_display.h"
#include "dsi_tmg.h"
#include "dpu_cmdlist.h"
#include "dpu_color.h"
#include "dpu_res_helper.h"
#include "dpu_idle_helper.h"
#include "dpu_power_mgr.h"
#include "dpu_power_helper.h"
#include "dpu_cont_display.h"
#include "dp_connector.h"
#include "dpu_core_perf.h"
#include "dpu_exception.h"
#include "dpu_mdr.h"
#include "dksm_mem_pool.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_cpu_cfg_dump.h"
#include "dpu_flow_ctrl.h"
#include "dsi_display.h"
#include "dpu_stripe.h"
#include "dpu_obuf.h"
#include "dpu_tui.h"
#include "dpu_gem.h"
#include "dksm_iommu.h"
#include "dpu_wfd.h"
#include "dpu_isr.h"
#include "dpu_acquire_fence.h"
#include "dpu_release_fence.h"
#include "dpu_buf_sync.h"
#include "dpu_hw_ulps.h"
#include "dpu_intr_core.h"
#include "dpu_smmu.h"
#include "dpu_dscw.h"
#include "dpu_dscr.h"
#include "dpu_sensorhub.h"

#define CREATE_TRACE_POINTS
#include "dpu_trace.h"
#undef CREATE_TRACE_POINTS

struct dpu_kms *to_dpu_kms(struct drm_device *drm_dev)
{
	struct dpu_drm_device *dpu_drm_dev;

	dpu_drm_dev = container_of(drm_dev, struct dpu_drm_device, drm_dev);

	return dpu_drm_dev->dpu_kms;
}

bool is_clone_mode(struct drm_atomic_state *state,
		struct drm_connector_state *connector_state)
{
	struct drm_crtc_state *crtc_state;

	if (!state || !connector_state || !connector_state->crtc)
		return false;

	crtc_state = drm_atomic_get_new_crtc_state(state,
			connector_state->crtc);

	return !!(hweight32(crtc_state->connector_mask) > 1);
}

int get_cloned_connector_type(struct drm_atomic_state *state,
		struct drm_connector_state *connector_state, int *id)
{
	struct drm_connector *connector;
	struct drm_crtc_state *crtc_state;
	u32 mask;

	if (!state || !connector_state || !connector_state->crtc)
		return -EINVAL;

	crtc_state = drm_atomic_get_new_crtc_state(state,
			connector_state->crtc);

	if (!is_clone_mode(state, connector_state))
		return -EINVAL;

	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type != DRM_MODE_CONNECTOR_WRITEBACK) {
			if (id)
				*id = connector->connector_type_id;
			return connector->connector_type;
		}
	}

	return DRM_MODE_CONNECTOR_Unknown;
}

int dpu_kms_register_module(struct dpu_kms *dpu_kms,
		struct dpu_kms_module *module)
{
	if (!dpu_kms || !module)
		return -EINVAL;

	if (module->stage >= DPU_KMS_STAGE_MAX)
		return -EINVAL;

	DPU_DEBUG("register module %s\n", module->name);

	list_add_tail(&module->list, &dpu_kms->modules[module->stage]);

	return 0;
}

void dpu_kms_unregister_modules(struct dpu_kms *dpu_kms)
{
	struct dpu_kms_module *mod, *tmp;
	int i;

	if (!dpu_kms)
		return;

	for (i = 0; i < DPU_KMS_STAGE_MAX; i++) {
		list_for_each_entry_safe(mod, tmp, &dpu_kms->modules[i], list) {
			list_del(&mod->list);
		}
	}
}

static int dpu_kms_execute_modules(struct dpu_kms_module_param *module_param,
		enum dpu_kms_stage_type stage)
{
	struct dpu_kms_module *module;
	struct dpu_kms *dpu_kms;

	if (!module_param || stage >= DPU_KMS_STAGE_MAX)
		return -EINVAL;

	dpu_kms = module_param->virt_pipe->dpu_kms;
	list_for_each_entry(module, &dpu_kms->modules[stage], list) {
		DPU_DEBUG("stage %s, module %s\n",
				dpu_kms_stage_type_name(module->stage),
				module->name);
		module->execute(module_param);
	}

	return 0;
}

void dpu_force_refresh_event_notify(struct drm_connector *connector)
{
	struct dpu_drm_event_notify event = {0};
	bool flag = true;

	if (!connector || !connector->dev) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	event.type = DRM_PRIVATE_EVENT_FORCE_REFRESH;
	event.length = sizeof(flag);
	event.object_id = connector->base.id;
	event.object_type = DRM_MODE_OBJECT_CONNECTOR;
	dpu_drm_event_notify(connector->dev, &event, (u8 *)&flag);
	DPU_INFO("force refresh event success\n");
}

static int dpu_kms_components_init(struct drm_device *drm_dev)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_crtc *temp_crtc;
	struct drm_plane *temp_plane;
	enum drm_plane_type plane_type;
	u32 possible_crtcs;
	int ret;
	int i;

	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	possible_crtcs = BIT(MAX_CRTC_COUNT) - 1;

	for (i = 0; i < MAX_PLANE_COUNT; i++) {
		if (i < MAX_CRTC_COUNT)
			plane_type = DRM_PLANE_TYPE_PRIMARY;
		else
			plane_type = DRM_PLANE_TYPE_OVERLAY;

		temp_plane = dpu_plane_init(drm_dev,
				possible_crtcs, plane_type);
		if (IS_ERR_OR_NULL(temp_plane)) {
			DPU_ERROR("failed to init dpu plane %d\n", i);
			ret = PTR_ERR(temp_plane);
			goto error;
		}

		if (i >= MAX_CRTC_COUNT)
			continue;

		temp_crtc = dpu_crtc_init(drm_dev, temp_plane);
		if (IS_ERR_OR_NULL(temp_crtc)) {
			DPU_ERROR("failed to init crtc %d\n", i);
			ret = PTR_ERR(temp_crtc);
			goto error;
		}
	}

	return 0;
error:
	return ret;
}

static int dpu_kms_virtual_ctrl_init(struct dpu_kms *dpu_kms)
{
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_virt_ctrl *virt_ctrl;
	struct dpu_hw_blk *hw_blk_ctl_top;
	struct dpu_hw_blk *hw_blk_wb_top;
	int ret;
	int i;

	res_mgr_ctx = dpu_kms->res_mgr_ctx;
	virt_ctrl = &dpu_kms->virt_ctrl;

	virt_ctrl->virt_hw_pre0_cmps0 =
			kzalloc(sizeof(struct dpu_hw_outctrl_pre_cmps_special) * MAX_PIPELINE_COUNT, GFP_KERNEL);
	if (!virt_ctrl->virt_hw_pre0_cmps0) {
		DPU_ERROR("alloc memory failed\n");
		return -ENOMEM;
	}

	virt_ctrl->virt_hw_pre1_cmps1 =
			kzalloc(sizeof(struct dpu_hw_outctrl_pre_cmps_special) * MAX_PIPELINE_COUNT, GFP_KERNEL);
	if (!virt_ctrl->virt_hw_pre1_cmps1) {
		DPU_ERROR("alloc memory failed\n");
		kfree(virt_ctrl->virt_hw_pre0_cmps0);
		return -ENOMEM;
	}

	virt_ctrl->virt_hw_lpctrl =
		kzalloc(sizeof(struct dpu_hw_lpctrl) * MAX_PIPELINE_COUNT, GFP_KERNEL);
	if (!virt_ctrl->virt_hw_lpctrl) {
		DPU_ERROR("alloc memory failed\n");
		kfree(virt_ctrl->virt_hw_pre0_cmps0);
		kfree(virt_ctrl->virt_hw_pre1_cmps1);
		return -ENOMEM;
	}

	hw_blk_ctl_top = dpu_res_mgr_block_reserve(res_mgr_ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_CTL_TOP, false);
	if (IS_ERR_OR_NULL(hw_blk_ctl_top)) {
		DPU_ERROR("failed to reserve ctl top\n");
		ret = PTR_ERR(hw_blk_ctl_top);
		goto err_ctl_top;
	}
	virt_ctrl->hw_ctl_top = to_dpu_hw_ctl_top(hw_blk_ctl_top);

	hw_blk_wb_top = dpu_res_mgr_block_reserve(res_mgr_ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_WB_TOP, false);
	if (IS_ERR_OR_NULL(hw_blk_wb_top)) {
		DPU_ERROR("failed to reserve wb top\n");
		ret = -EINVAL;
		goto err_wb;
	}
	virt_ctrl->hw_wb_top = to_dpu_hw_wb_top(hw_blk_wb_top);

	if (res_mgr_ctx->platform_ops &&
			res_mgr_ctx->platform_ops->global_res_reserve) {
		ret = res_mgr_ctx->platform_ops->global_res_reserve(
				res_mgr_ctx, virt_ctrl);
		if (ret) {
			DPU_ERROR("failed to reserve platform res\n");
			goto err_global;
		}
	}

	ret = dpu_interrupt_context_init(&virt_ctrl->intr_ctx,
			dpu_kms->drm_dev);
	if (ret) {
		DPU_ERROR("failed to initialize interrupt context\n");
		ret = -EINVAL;
		goto err_interrupt;
	}

	/* Register virt_pipe IRQ handlers (no HW access) */
	for (i = 0; i < MAX_PIPELINE_COUNT; i++)
		dpu_virt_pipe_register_irqs(dpu_kms, &dpu_kms->virt_pipeline[i]);

	return 0;

err_interrupt:
	if (res_mgr_ctx->platform_ops &&
			res_mgr_ctx->platform_ops->global_res_release) {
		res_mgr_ctx->platform_ops->global_res_release(
				res_mgr_ctx, virt_ctrl);
	}

err_global:
	dpu_res_mgr_block_release(res_mgr_ctx, hw_blk_wb_top);
	virt_ctrl->hw_wb_top = NULL;

err_wb:
	dpu_res_mgr_block_release(res_mgr_ctx, hw_blk_ctl_top);
	virt_ctrl->hw_ctl_top = NULL;

err_ctl_top:
	kfree(virt_ctrl->virt_hw_pre1_cmps1);
	kfree(virt_ctrl->virt_hw_pre0_cmps0);
	kfree(virt_ctrl->virt_hw_lpctrl);
	virt_ctrl->virt_hw_pre0_cmps0 = NULL;
	virt_ctrl->virt_hw_pre1_cmps1 = NULL;
	virt_ctrl->virt_hw_lpctrl = NULL;
	return ret;
}

static void dpu_kms_virtual_ctrl_deinit(struct dpu_kms *dpu_kms)
{
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_virt_ctrl *virt_ctrl;

	res_mgr_ctx = dpu_kms->res_mgr_ctx;
	virt_ctrl = &dpu_kms->virt_ctrl;

	dpu_interrupt_context_deinit(virt_ctrl->intr_ctx);

	if (virt_ctrl->hw_ctl_top) {
		dpu_res_mgr_block_release(res_mgr_ctx,
				&virt_ctrl->hw_ctl_top->hw);
		virt_ctrl->hw_ctl_top = NULL;
	}

	if (virt_ctrl->hw_wb_top) {
		dpu_res_mgr_block_release(res_mgr_ctx,
				&virt_ctrl->hw_wb_top->hw);
		virt_ctrl->hw_wb_top = NULL;
	}

	if (res_mgr_ctx->platform_ops &&
			res_mgr_ctx->platform_ops->global_res_release)
		res_mgr_ctx->platform_ops->global_res_release(res_mgr_ctx, virt_ctrl);

	kfree(virt_ctrl->virt_hw_pre1_cmps1);
	virt_ctrl->virt_hw_pre1_cmps1 = NULL;

	kfree(virt_ctrl->virt_hw_pre0_cmps0);
	virt_ctrl->virt_hw_pre0_cmps0 = NULL;

	kfree(virt_ctrl->virt_hw_lpctrl);
	virt_ctrl->virt_hw_lpctrl = NULL;
}

static int dpu_kms_res_init(struct dpu_kms *dpu_kms)
{
	struct drm_device *drm_dev;
	int ret;

	if (!dpu_kms) {
		DPU_ERROR("invalid parameter %pK\n", dpu_kms);
		return -EINVAL;
	}

	drm_dev = dpu_kms->drm_dev;

	ret = dpu_hw_platform_info_get(dpu_kms);
	if (ret) {
		DPU_ERROR("failed to get hw platform info, ret %d\n", ret);
		return ret;
	}

	/* Attention: res mgr must be init firstly */
	ret = dpu_res_mgr_context_init(&dpu_kms->res_mgr_ctx, drm_dev);
	if (ret) {
		DPU_ERROR("failed to init res_mgr context, ret %d\n", ret);
		return ret;
	}

	dpu_kms_register_platform_ops(dpu_kms);

	ret = dpu_kms_virtual_ctrl_init(dpu_kms);
	if (ret) {
		DPU_ERROR("failed to init virtual ctrl, ret %d\n", ret);
		return ret;
	}

	ret = dksm_mem_pool_init(drm_dev->dev);
	if (ret) {
		DPU_ERROR("failed to init dpu mem pool\n");
		return ret;
	}

	ret = dpu_power_mgr_init(&dpu_kms->power_mgr, drm_dev);
	if (ret) {
		DPU_ERROR("failed to init dpu power mgr\n");
		return ret;
	}

	ret = dpu_flow_ctrl_init(&dpu_kms->flow_ctrl, drm_dev, dpu_kms);
	if (ret) {
		DPU_ERROR("failed to init dpu flow ctrl\n");
		return ret;
	}

	ret = dksm_iommu_context_init(drm_dev->dev);
	if (ret) {
		DPU_ERROR("failed to init iommu resource, ret %d\n", ret);
		return ret;
	}

	ret = dpu_color_init(&dpu_kms->color, drm_dev);
	if (ret) {
		DPU_ERROR("failed to init dpu color\n");
		return ret;
	}

	ret = dpu_tui_init(&dpu_kms->tui, drm_dev);
	if (ret) {
		DPU_ERROR("failed to init tui, ret %d\n", ret);
		return ret;
	}

	ret = dpu_kms_components_init(drm_dev);
	if (ret) {
		DPU_ERROR("failed to init kms components, ret %d\n", ret);
		return ret;
	}

	ret = dpu_core_perf_init(&dpu_kms->core_perf, dpu_kms);
	if (ret) {
		DPU_ERROR("failed to init core perf\n");
		return ret;
	}

	ret = dpu_dvfs_ok_init(dpu_kms);
	if (ret) {
		DPU_ERROR("failed to init dvfs ok mgr, ret %d\n", ret);
		return ret;
	}

	dpu_cont_display_status_get(drm_dev);

	ret = dpu_sensorhub_init();
	if (ret) {
		DPU_ERROR("failed to init dpu power sensorhub manager, ret %d\n", ret);
		return ret;
	}

	dpu_kms->auto_recovery_en = true;
	dpu_kms->dpu_in_exceptional_state = false;
	dpu_kms->reset_ctrl_display_id = -1;

	if (dpu_kms->platform_ops && dpu_kms->platform_ops->sw_init) {
		ret = dpu_kms->platform_ops->sw_init(dpu_kms);
		if (ret) {
			DPU_ERROR("failed to do chip sw init\n");
			return ret;
		}
	}

	dpu_noc_ub_init(drm_dev->dev);

	return 0;
}

static void dpu_kms_res_deinit(struct dpu_kms *dpu_kms)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_device *drm_dev;

	if (!dpu_kms) {
		DPU_ERROR("invalid parameter %pK\n", dpu_kms);
		return;
	}

	drm_dev = dpu_kms->drm_dev;
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);

	if (dpu_kms->platform_ops && dpu_kms->platform_ops->sw_deinit)
		dpu_kms->platform_ops->sw_deinit(dpu_kms);

	dpu_sensorhub_deinit();

	dpu_tui_deinit(dpu_kms->tui);

	dpu_dvfs_ok_deinit(dpu_kms);

	dpu_core_perf_deinit(dpu_kms->core_perf);

	dpu_kms_virtual_ctrl_deinit(dpu_kms);

	dpu_color_deinit(dpu_kms->color);

	dpu_res_mgr_context_cleanup(dpu_kms->res_mgr_ctx);

	dksm_iommu_context_deinit();

	dpu_flow_ctrl_deinit(dpu_kms->flow_ctrl);

	dpu_power_mgr_deinit(dpu_kms->power_mgr);

	dpu_noc_ub_unregister();

	dksm_mem_pool_deinit(drm_dev->dev);
}

static int dpu_kms_check(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state)
{
	bool ret;

	if (!dpu_kms || !state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, state);
		return -EINVAL;
	}

	if (!dpu_kms->auto_recovery_en &&
			dpu_kms->dpu_in_exceptional_state)
		return -EINVAL;

	ret = dpu_power_check(state);
	if (ret) {
		DPU_ERROR("dpu power check failed\n");
		return -EINVAL;
	}

	return dpu_res_helper_resource_reserve(dpu_kms, state, true);
}

static void dpu_kms_prepare(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state)
{
	struct drm_crtc_state *old_state, *new_state;
	struct drm_crtc *crtc;
	int i;

	if (!dpu_kms || !state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, state);
		return;
	}

	dpu_res_helper_resource_reserve(dpu_kms, state, false);

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i) {
		struct dpu_kms_module_param param = {
			.state = state,
			.new_state = new_state,
			.old_state = old_state,
			.crtc = crtc,
			.virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)],
		};

		dpu_kms_execute_modules(&param, DPU_KMS_STAGE_PREPARE);
	}
}

void dpu_kms_pipe_commit(struct list_head *cb_list,
		struct drm_atomic_state *state,
		struct drm_crtc_state *new_state)
{
	struct dpu_pipe_cb_info *cb_info;
	struct drm_connector *connector;
	struct drm_encoder *encoder;
	u32 iter_mask;

	if (!new_state->active)
		return;

	if (list_empty(cb_list))
		return;

	for_each_connector_per_crtc(connector, new_state, iter_mask) {
		list_for_each_entry(cb_info, cb_list, list) {
			encoder = connector->state->best_encoder;
			if (cb_info->data == connector || cb_info->data == encoder)
				cb_info->commit(state, cb_info->data);
		}
	}
}

static void dpu_kms_pre_commit(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state)
{
	struct drm_crtc_state *old_state;
	struct drm_crtc_state *new_state;
	struct drm_crtc *crtc;
	int i;

	if (!dpu_kms || !state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, state);
		return;
	}

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i)
		dpu_kms_pipe_commit(&dpu_kms->pre_commit_cb_list,
				state, new_state);
}

static int dpu_kms_wait_for_fences(struct drm_atomic_state *state)
{
	struct drm_plane_state *new_plane_state;
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_gem_object *gem_obj;
	struct drm_plane *plane;
	int ret;
	int i;

	DPU_ATRACE_FUNC();
	for_each_new_plane_in_state(state, plane, new_plane_state, i) {
		dpu_plane_state = to_dpu_plane_state(new_plane_state);

		if (new_plane_state->fb) {
			gem_obj = to_dpu_gem_obj(new_plane_state->fb->obj[0]);
			if (gem_obj && gem_obj->is_dumb_buf && gem_obj->sgt)
				dma_sync_sg_for_device(state->dev->dev, gem_obj->sgt->sgl,
						gem_obj->sgt->nents, DMA_TO_DEVICE);
		}

		if (!dpu_plane_state->fence)
			continue;

		WARN_ON(!new_plane_state->fb);

		ret = dpu_acquire_fence_wait(dpu_plane_state->fence,
				get_dpu_wait_acquire_fence_timeout_ms());
		if (ret < 0) {
			dpu_kms_fence_force_signal(new_plane_state->crtc, true);
		}

	}

	return 0;
}

static void dpu_kms_process_buf_lock(struct dpu_commit_ctx *commit_ctx,
		struct dpu_timeline *timeline, struct dpu_crtc_state *dpu_crtc_state)
{
	struct dpu_frame_lock_info *frame_lock_info = NULL;
	struct dpu_gem_object *dpu_gem_obj;
	const struct drm_plane_state *pstate;
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_buf_sync *node = NULL;
	struct dpu_buf_sync *_node_ = NULL;
	struct drm_plane *plane = NULL;
	struct list_head lock_list;
	int i;
	u64 sync_pt = dpu_timeline_get_pt_value(timeline) + 2;

	INIT_LIST_HEAD(&lock_list);
	for_each_new_plane_in_state(commit_ctx->state, plane, pstate, i) {
		if (!pstate || !pstate->fb)
			continue;

		node = kzalloc(sizeof(*node), GFP_KERNEL);
		if (!node) {
			DPU_WARN("no mem, alloc failed\n");
			continue;
		}
		dpu_gem_obj = to_dpu_gem_obj(pstate->fb->obj[0]);
		dpu_plane_state = to_dpu_plane_state(pstate);

		node->frame_no = dpu_crtc_state->frame_no;
		node->sharefd = dpu_plane_state->sharefd;
		node->rch_id = dpu_plane_state->rch_id;
		if (dpu_plane_state->sharefd > 0) {
			node->dmabuf = dma_buf_get(dpu_plane_state->sharefd);
			if (node->dmabuf != dpu_gem_obj->dmabuf)
				DPU_WARN("commit plane not a same buffer!!!\n");

			IOMMU_DEBUG("lock fd:%lld, dmabuf:0x%llx, frame_no:%llu, rch_id:%u\n",
					node->sharefd, (u64)(uintptr_t)node->dmabuf,
					node->frame_no, node->rch_id);
		}
		list_add_tail(&node->list_node, &lock_list);
	}

	dpu_dscw_buf_lock(dpu_crtc_state, &lock_list);
	dpu_dscr_buf_unlock_and_lock(dpu_crtc_state, &lock_list);

	frame_lock_info = dpu_buf_sync_create(timeline,
			&lock_list, sync_pt, dpu_crtc_state->frame_no);
	if (!frame_lock_info) {
		DPU_WARN("create frame lock info failed\n");
		goto error_lock_fail;
	}
	//  TODO: offline flow need refine
	frame_lock_info->cmdlist_frame_id = 0;

	drm_atomic_state_get(commit_ctx->state);
	IOMMU_DEBUG("lock state: %p ", commit_ctx->state);
	frame_lock_info->state = commit_ctx->state;

error_lock_fail:
	list_for_each_entry_safe(node, _node_, &lock_list, list_node) {
		list_del(&node->list_node);
		kfree(node);
	}
}

static int dpu_kms_process_fences(struct drm_crtc_state *crtc_state,
		struct dpu_commit_ctx *commit_ctx)
{
	struct dpu_crtc_state *dpu_crtc_state;
	int present_fence_fd = -1;
	int release_fence_fd = -1;
	int ret;

	dpu_crtc_state = to_dpu_crtc_state(crtc_state);
	if (!dpu_crtc_state)
		return -1;

	if (dpu_crtc_state->present_fence_ptr) {
		present_fence_fd = dpu_release_fence_create(&commit_ctx->present_timeline, dpu_crtc_state->frame_no);
		if (present_fence_fd < 0) {
			DPU_WARN("create present fence fd failed\n");
			ret = -EFAULT;
			goto error_fence_handle;
		}

		ret = COPY_FD_TO_USER(dpu_crtc_state->present_fence_ptr, &present_fence_fd);
		if (ret) {
			DPU_WARN("copy to user failed\n");
			goto error_fence_handle;
		}
	}

	dpu_kms_process_buf_lock(commit_ctx, &commit_ctx->present_timeline, dpu_crtc_state);

	if (dpu_crtc_state->release_fence_ptr) {
		release_fence_fd = dpu_release_fence_create(&commit_ctx->release_timeline, dpu_crtc_state->frame_no);
		if (release_fence_fd < 0) {
			DPU_WARN("create release fence fd failed\n");
			ret = -EFAULT;
			goto error_fence_handle;
		}

		ret = COPY_FD_TO_USER(dpu_crtc_state->release_fence_ptr, &release_fence_fd);
		if (ret) {
			DPU_WARN("copy to user failed\n");
			goto error_fence_handle;
		}
	}

	return 0;

error_fence_handle:
	if (present_fence_fd >= 0) {
		dpu_acquire_fence_signal(present_fence_fd);
		put_unused_fd(present_fence_fd);
	}

	if (release_fence_fd >= 0) {
		dpu_acquire_fence_signal(release_fence_fd);
		put_unused_fd(release_fence_fd);
	}

	return ret;
}

static void dpu_kms_post_commit(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state)
{
	struct drm_crtc_state *old_state;
	struct drm_crtc_state *new_state;
	struct drm_crtc *crtc;
	int i;

	if (!dpu_kms || !state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, state);
		return;
	}

	if (!is_dpu_powered_on())
		return;

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i) {
		struct dpu_kms_module_param param = {
			.state = state,
			.new_state = new_state,
			.old_state = old_state,
			.crtc = crtc,
			.virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)],
		};

		dpu_kms_execute_modules(&param, DPU_KMS_STAGE_COMMIT);
	}
}

static void dpu_kms_finish(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state)
{
	struct drm_crtc_state *old_state, *new_state;
	struct drm_crtc *crtc;
	int i;

	if (!dpu_kms || !state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, state);
		return;
	}

	for_each_oldnew_crtc_in_state(state, crtc, old_state, new_state, i) {
		struct dpu_kms_module_param param = {
			.state = state,
			.new_state = new_state,
			.old_state = old_state,
			.crtc = crtc,
			.virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)],
		};

		dpu_kms_execute_modules(&param, DPU_KMS_STAGE_FINISH);
	}

	dpu_res_helper_resource_release(dpu_kms, state, true);
}

static void dpu_kms_force_signal_internal(struct dpu_timeline *timeline,
		struct dpu_virt_pipeline *pipeline, bool need_dump)
{
	u64 time_stamp;

	if (need_dump) {
		dpu_timeline_dump(timeline);
		timeline_dump_flag_set(timeline, true);
	}

	mutex_lock(&timeline->list_lock);
	if (list_count_nodes(&timeline->listener_list) > 0) {
		DPU_DEBUG("timeline and fence force signal!\n");

		time_stamp = ktime_get_mono_fast_ns();
		dpu_timeline_resync_pt(timeline,
				timeline_get_next_value(timeline));

		timeline_force_signal_set(timeline, 1);
		dpu_isr_notify_listener(&pipeline->commit_ctx.isr,
				timeline->listening_id,
				time_stamp);
		timeline_force_signal_set(timeline, 0);

		DPU_ATRACE_INST("fence_force_signal");
	}
	mutex_unlock(&timeline->list_lock);
}

void dpu_kms_fence_force_signal(struct drm_crtc *crtc, bool need_dump)
{
	struct dpu_virt_pipeline *pipeline;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	if (!crtc) {
		DPU_ERROR("crtc is null\n");
		return;
	}
	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	pipeline = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];

	dpu_kms_force_signal_internal(&pipeline->commit_ctx.present_timeline, pipeline, need_dump);
	dpu_kms_force_signal_internal(&pipeline->commit_ctx.release_timeline, pipeline, need_dump);
}

static bool need_do_dpu_exception_recovery(struct dpu_virt_pipeline *pipeline)
{
	return atomic_read(&pipeline->hw_hang) ? true : false;
}


static bool check_hw_cfg_state(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_crtc_state,
		struct drm_crtc_state *new_crtc_state)
{
	if (atomic_read(&pipeline->cfg_done_flag) == 1)
		return true;

	if (!need_cfg_rdy_update(pipeline, old_crtc_state, new_crtc_state))
		return true;

	if (need_restore_after_idle(crtc, IDLE_RESTORE_P0) &&
			need_disable_crtc(new_crtc_state))
		return true;

	if (need_do_dpu_exception_recovery(pipeline))
		return true;

	return false;
}

void dpu_kms_exception_recovery(struct dpu_virt_pipeline *pipeline,
		struct drm_atomic_state *old_state,
		struct drm_crtc_state *new_crtc_state,
		struct drm_crtc *crtc)
{
	if (!pipeline || !old_state || !new_crtc_state || !crtc) {
		DPU_ERROR("invalid parameter %pK, %pK, %pK, %pK\n",
				pipeline, old_state, new_crtc_state, crtc);
		return;
	}

	if (!atomic_read(&pipeline->hw_hang))
		return;

	dpu_dscw_event_notify(crtc, DSCW_EVENT_TYPE_WAIT_CFG_DONE_FAIL);

	dpu_exception_recovery(pipeline, new_crtc_state);
	dpu_kms_fence_force_signal(crtc, true);

	atomic_set(&pipeline->cfg_done_flag, 1);
	atomic_set(&pipeline->hw_hang, 0);
	/* There's no need to wait after hardware clear for cmd mode */
	atomic_set(&pipeline->vstart_flag, 1);

	dpu_virt_pipe_state_clear(pipeline);
	dpu_update_cfg_timeout_count(new_crtc_state, crtc, true);

	dpu_log_write_to_file();
}

static void dpu_kms_wait_for_hw_cfg_done(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *old_state)
{
	DPU_ATRACE_FUNC();
	struct drm_crtc_state *old_crtc_state, *new_crtc_state;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_virt_pipeline *pipeline;
	struct drm_crtc *crtc;
	int i, ret;
	u32 pipe_id;
	bool is_disp_off;
	bool is_disp_on;

	if (!dpu_kms || !old_state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", dpu_kms, old_state);
		return;
	}

	for_each_oldnew_crtc_in_state(old_state, crtc, old_crtc_state, new_crtc_state, i) {
		pipe_id = drm_crtc_index(crtc);
		pipeline = &dpu_kms->virt_pipeline[pipe_id];
		dpu_crtc_state = to_dpu_crtc_state(crtc->state);
		if (pipeline->is_dsi_display) {
			pipeline->commit_work_timestamp[pipeline->commit_work_idx] = ktime_get_mono_fast_ns();
			pipeline->commit_work_frame_no[pipeline->commit_work_idx] = dpu_crtc_state->frame_no;
			pipeline->commit_work_idx = (pipeline->commit_work_idx + 1) % DPU_TIMELINE_DEBUG_COUNT;
		}
		is_disp_off = need_disable_crtc(new_crtc_state);
		is_disp_on = need_enable_crtc(new_crtc_state);

		ret = wait_event_timeout(pipeline->cfg_done_wq,
				check_hw_cfg_state(pipeline, crtc, old_crtc_state, new_crtc_state),
				msecs_to_jiffies(pipeline->frame_duration_ms));
		if ((!ret && dpu_check_hw_state_need_recovery(pipeline, new_crtc_state)) ||
				need_do_dpu_exception_recovery(pipeline)) {
			DPU_ERROR("[CRTC:%d:%s (%s)(%s)(%s)][curr_frame_no:%llu old_frame_no:%lld] wait hw cfg done timeout!\n",
					crtc->base.id,
					crtc->name,
					pipeline->is_offline ? (pipeline->is_policy_offline ? "offline-policy" : (pipeline->is_hwblur_offline ? "offline-hwblur" : "offline-virtual")) : "online",
					is_disp_off ? "disp off" : (is_disp_on ? "disp on" : "normal flip"),
					(atomic_read(&pipeline->underflow_flag) ||
							atomic_read(&pipeline->wait_tout_flag)) ?
					"underflow" : "no intr",
					dpu_crtc_state->frame_no,
					to_dpu_crtc_state(old_crtc_state)->frame_no);
			atomic_set(&pipeline->hw_hang, 1);
			dpu_kms_exception_recovery(pipeline, old_state, new_crtc_state, crtc);
		} else {
			if (!ret) {
				DPU_WARN("[CRTC:%d:%s (%s)][curr_frame_no:%llu old_frame_no:%llu] DPU working normally, interrupts disabled for too long\n",
					crtc->base.id,
					crtc->name,
					pipeline->is_offline ? (pipeline->is_policy_offline ? "offline-policy" : (pipeline->is_hwblur_offline ? "offline-hwblur" : "offline-virtual")) : "online",
					dpu_crtc_state->frame_no,
					to_dpu_crtc_state(old_crtc_state)->frame_no);
				if (!pipeline->is_offline) {
					if (pipeline->updt_en) {
						pipeline->updt_en = false;
						timeline_inc_step(&pipeline->commit_ctx.present_timeline);
						timeline_inc_step(&pipeline->commit_ctx.release_timeline);
						dpu_isr_notify_listener(&pipeline->commit_ctx.isr,
							INTS_FRM_TIMING_VSYNC, ktime_get_mono_fast_ns());
						dpu_isr_notify_listener(&pipeline->commit_ctx.isr,
							INTS_FRM_TIMING_VSTART, ktime_get_mono_fast_ns());
					}
				}
			}
			if (new_crtc_state->active)
				dpu_cmdlist_frame_dump_to_file(pipeline->cmdlist_frame_id,
						dpu_crtc_state->frame_no,
						(unsigned int)pipeline->index,
						NORMAL_DUMP);
			dpu_virt_pipe_state_swap(pipeline);

			dpu_update_obufen_status(crtc, old_crtc_state);

			if (g_debug_fence_timeline || (g_dpu_msg_level == DPU_LOG_LEVEL_DEBUG) || is_disp_off || is_disp_on)
				DPU_INFO("[CRTC:%d:%s (%s)(%s)][curr_frame_no:%llu old_frame_no:%lld] dpu start!\n",
						crtc->base.id, crtc->name,
						pipeline->is_offline ? (pipeline->is_policy_offline ? "offline-policy" : (pipeline->is_hwblur_offline ? "offline-hwblur" : "offline-virtual")) : "online",
						is_disp_off ? "disp off" : (is_disp_on ? "disp on" : "normal flip"),
						dpu_crtc_state->frame_no,
						to_dpu_crtc_state(old_crtc_state)->frame_no);
			dpu_update_cfg_timeout_count(new_crtc_state, crtc, false);
		}

		dpu_unmount_offline_scene_ctrl(new_crtc_state);

		if (is_disp_off) {
			if (!pipeline->is_offline) {
				dpu_kms_fence_force_signal(crtc, false);
				atomic_set(&pipeline->vstart_flag, 1);
				pipeline->delay_mount_connector = false;
			}

			dpu_exception_status_update(dpu_kms, crtc, true);
		}

		dpu_exception_update_state(pipeline, new_crtc_state);
		drm_crtc_handle_vblank(crtc);
	}
}

static int dpu_kms_event_enable(struct dpu_kms *dpu_kms,
		struct drm_mode_object *obj, u32 event_type, bool enable)
{
	struct drm_crtc *crtc;
	int ret = 0;

	if (!dpu_kms || !obj) {
		DPU_ERROR("failed to enable event, invalid dpu_kms %pK, obj %pK\n",
				dpu_kms, obj);
		return -EINVAL;
	}

	switch (obj->type) {
	case DRM_MODE_OBJECT_CRTC:
		crtc = obj_to_crtc(obj);
		ret = dpu_crtc_event_enable(crtc, event_type, enable);
		break;
	case DRM_MODE_OBJECT_CONNECTOR:
	default:
		break;
	}

	return ret;
}

static struct dpu_kms_funcs dpu_kms_funcs = {
	.init = dpu_kms_res_init,
	.deinit = dpu_kms_res_deinit,
	.check = dpu_kms_check,
	.prepare = dpu_kms_prepare,
	.pre_commit = dpu_kms_pre_commit,
	.post_commit = dpu_kms_post_commit,
	.finish = dpu_kms_finish,
	.wait_for_hw_cfg_done = dpu_kms_wait_for_hw_cfg_done,
	.enable_event = dpu_kms_event_enable,
	.process_fences = dpu_kms_process_fences,
};

static int dpu_kms_commit_cb_register(struct list_head *cb_list,
		void (*commit)(struct drm_atomic_state *state, void *data),
		void *data)
{
	struct dpu_pipe_cb_info *cb_info;

	cb_info = kzalloc(sizeof(*cb_info), GFP_KERNEL);
	if (!cb_info)
		return -ENOMEM;

	cb_info->data = data;
	cb_info->commit = commit;

	list_add_tail(&cb_info->list, cb_list);

	return 0;
}

int dpu_kms_pre_commit_cb_register(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *state, void *data),
		void *data)
{
	struct dpu_kms *dpu_kms;

	if (!drm_dev || !commit) {
		DPU_ERROR("invalid parameter %pK, %pK\n", drm_dev, commit);
		return -EINVAL;
	}

	dpu_kms = to_dpu_kms(drm_dev);

	return dpu_kms_commit_cb_register(&dpu_kms->pre_commit_cb_list,
			commit, data);
}

int dpu_kms_post_commit_cb_register(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *state, void *data),
		void *data)
{
	struct dpu_kms *dpu_kms;

	if (!drm_dev || !commit) {
		DPU_ERROR("invalid parameter %pK, %pK\n", drm_dev, commit);
		return -EINVAL;
	}

	dpu_kms = to_dpu_kms(drm_dev);

	return dpu_kms_commit_cb_register(&dpu_kms->post_commit_cb_list,
			commit, data);
}

static void dpu_kms_commit_cb_unregister(struct list_head *cb_list,
		void (*commit)(struct drm_atomic_state *state, void *data))
{
	struct dpu_pipe_cb_info *cb_info, *temp_info;

	list_for_each_entry_safe(cb_info, temp_info, cb_list, list) {
		if (cb_info->commit == commit) {
			list_del(&cb_info->list);
			kfree(cb_info);
			break;
		}
	}
}

void dpu_kms_pre_commit_cb_unregister(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *state, void *data))
{
	struct dpu_kms *dpu_kms;

	if (!drm_dev || !commit) {
		DPU_ERROR("invalid parameter %pK, %pK\n", drm_dev, commit);
		return;
	}

	dpu_kms = to_dpu_kms(drm_dev);

	return dpu_kms_commit_cb_unregister(&dpu_kms->pre_commit_cb_list, commit);
}

void dpu_kms_post_commit_cb_unregister(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *state, void *data))
{
	struct dpu_kms *dpu_kms;

	if (!drm_dev || !commit) {
		DPU_ERROR("invalid parameter %pK, %pK\n", drm_dev, commit);
		return;
	}

	dpu_kms = to_dpu_kms(drm_dev);

	return dpu_kms_commit_cb_unregister(&dpu_kms->post_commit_cb_list, commit);
}

static void dpu_kms_commit_work(struct kthread_work *work)
{
	DPU_ATRACE_FUNC();
	const struct drm_mode_config_helper_funcs *funcs;
	struct drm_crtc_state *old_crtc_state, *new_crtc_state;
	struct dpu_crtc_state *dpu_crtc_state;
	struct drm_atomic_state *old_state;
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_drm_device *dpu_drm_dev;
	struct drm_device *dev;
	struct dpu_kms *dpu_kms;
	struct dpu_virt_pipeline *pipe;
	struct drm_crtc *crtc;
	u32 index;
	int i;

	commit_ctx = container_of(work, struct dpu_commit_ctx, commit_work);
	old_state = commit_ctx->state;
	dev = old_state->dev;
	dpu_drm_dev = to_dpu_drm_dev(dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	for_each_oldnew_crtc_in_state(old_state, crtc, old_crtc_state, new_crtc_state, i) {
		index = drm_crtc_index(crtc);
		pipe = &dpu_kms->virt_pipeline[index];
		if (pipe->is_dsi_display) {
			dpu_crtc_state = to_dpu_crtc_state(crtc->state);
			pipe->commit_work_start_timestamp[pipe->commit_work_start_idx] = ktime_get_mono_fast_ns();
			pipe->commit_work_start_frame_no[pipe->commit_work_start_idx] = dpu_crtc_state->frame_no;
			pipe->commit_work_start_idx = (pipe->commit_work_start_idx + 1) % DPU_TIMELINE_DEBUG_COUNT;
		}
	}

	drm_atomic_helper_wait_for_dependencies(old_state);

	mutex_lock(&commit_ctx->commit_lock);

	dpu_cpu_cfg_trace_frame_start(commit_ctx);

	DPU_ATRACE_INST_VAL("commit frame", commit_ctx->ctx_frame_no);
	DPU_DEBUG("----- commit work: %llu start -----", commit_ctx->ctx_frame_no);

	dpu_kms_wait_for_fences(old_state);

	dpu_dma_buf_debug_begin(commit_ctx, old_state);

	drm_atomic_helper_prepare_planes(dev, old_state);

	funcs = dev->mode_config.helper_private;
	if (funcs && funcs->atomic_commit_tail)
		funcs->atomic_commit_tail(old_state);
	else
		drm_atomic_helper_commit_tail(old_state);

	dpu_dma_buf_debug_end(commit_ctx, old_state);

	drm_atomic_helper_commit_cleanup_done(old_state);

	DPU_DEBUG("----- commit work: %llu end -----", commit_ctx->ctx_frame_no);

	mutex_unlock(&commit_ctx->commit_lock);
}

static void dpu_release_timeline_signal_handle(void *info)
{
	struct dpu_release_fence *fence = (struct dpu_release_fence *)info;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_timeline *timeline;
	char _name[64];

	timeline = fence->timeline;
	pipeline = (struct dpu_virt_pipeline *)timeline->parent;

	if (pipeline->is_offline)
		return;

	snprintf(_name, sizeof(_name), "pipe%d notify %llu ",
			pipeline->index, timeline->notify_timestamp);
	trace_dpu_kms_wait_for_fences(_name);

	on_hwc_fence_signal(timeline->notify_timestamp, pipeline->index);
}

static int dpu_kms_commit_thread_init(struct dpu_kms *dpu_kms)
{
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_virt_pipeline *pipeline;
	struct sched_param sp;
	char tmp_name[256] = {0};
	int ret = 0;
	int i;
	int j;

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		pipeline = &dpu_kms->virt_pipeline[i];
		commit_ctx = &pipeline->commit_ctx;
		sp.sched_priority = MAX_RT_PRIO - 1;

		kthread_init_worker(&commit_ctx->commit_worker);
		kthread_init_work(&commit_ctx->commit_work,
				&dpu_kms_commit_work);

		(void)snprintf(tmp_name, sizeof(tmp_name), "disp_commit_%d", i);
		commit_ctx->commit_task = kthread_run(kthread_worker_fn,
				&commit_ctx->commit_worker, tmp_name);
		if (IS_ERR(commit_ctx->commit_task)) {
			DPU_ERROR("failed to run display_commit_%d thread\n", i);
			ret = PTR_ERR(commit_ctx->commit_task);
			goto err_task;
		}

		WARN_ON_ONCE(sched_setscheduler_nocheck(commit_ctx->commit_task,
				SCHED_FIFO, &sp) != 0);

		kthread_init_worker(&commit_ctx->pipe_worker);
		(void)snprintf(tmp_name, sizeof(tmp_name), "disp_pipe_%d", i);
		commit_ctx->pipe_task = kthread_run(kthread_worker_fn,
				&commit_ctx->pipe_worker, tmp_name);
		if (IS_ERR(commit_ctx->pipe_task)) {
			DPU_ERROR("failed to run disp_pipe_%d thread\n", i);
			ret = PTR_ERR(commit_ctx->pipe_task);
			goto err_task;
		}
		WARN_ON_ONCE(sched_setscheduler_nocheck(commit_ctx->pipe_task,
				SCHED_FIFO, &sp) != 0);

		dpu_isr_setup(&commit_ctx->isr);
		mutex_init(&commit_ctx->commit_lock);

		(void)snprintf(tmp_name, sizeof(tmp_name), "present_timeline_%d", i);
		dpu_timeline_init(&commit_ctx->present_timeline, &commit_ctx->pipe_worker,
				tmp_name, pipeline, INTS_FRM_TIMING_VSYNC, &commit_ctx->isr);

		(void)snprintf(tmp_name, sizeof(tmp_name), "release_timeline_%d", i);
		dpu_timeline_init(&commit_ctx->release_timeline, &commit_ctx->pipe_worker,
				tmp_name, pipeline, INTS_FRM_TIMING_VSTART, &commit_ctx->isr);

		dpu_timeline_register_signal_cb(&commit_ctx->release_timeline,
				dpu_release_timeline_signal_handle);
	}

	return 0;

err_task:
	for (j = i; j >= 0; j--) {
		commit_ctx = &dpu_kms->virt_pipeline[j].commit_ctx;
		if (!IS_ERR_OR_NULL(commit_ctx->pipe_task))
			kthread_stop(commit_ctx->pipe_task);
		if (!IS_ERR_OR_NULL(commit_ctx->commit_task))
			kthread_stop(commit_ctx->commit_task);
		if (j < i) {
			mutex_destroy(&commit_ctx->commit_lock);
			dpu_timeline_deinit(&commit_ctx->present_timeline, &commit_ctx->isr);
			dpu_timeline_deinit(&commit_ctx->release_timeline, &commit_ctx->isr);
		}
	}

	return ret;
}

int dpu_kms_obj_init(struct drm_device *drm_dev)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_kms *dpu_kms;
	int ret;
	int i;

	if (!drm_dev) {
		DPU_ERROR("invalid parameter %pK\n", drm_dev);
		return -EINVAL;
	}

	dpu_kms = kzalloc(sizeof(*dpu_kms), GFP_KERNEL);
	if (!dpu_kms)
		return -ENOMEM;

	dpu_kms->drm_dev = drm_dev;
	dpu_kms->funcs = &dpu_kms_funcs;
	INIT_LIST_HEAD(&dpu_kms->pre_commit_cb_list);
	INIT_LIST_HEAD(&dpu_kms->post_commit_cb_list);

	for (i = 0; i < DPU_KMS_STAGE_MAX; i++)
		INIT_LIST_HEAD(&dpu_kms->modules[i]);

	dpu_kms->virt_pipeline = kzalloc(sizeof(struct dpu_virt_pipeline) * MAX_PIPELINE_COUNT,
			GFP_KERNEL);
	if (!dpu_kms->virt_pipeline) {
		DPU_ERROR("alloc memory failed\n");
		kfree(dpu_kms);
		return -ENOMEM;
	}

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		pipeline = &dpu_kms->virt_pipeline[i];
		pipeline->dpu_kms = dpu_kms;
		pipeline->index = i;
		atomic_set(&pipeline->underflow_flag, 0);
		atomic_set(&pipeline->wait_tout_flag, 0);
		atomic_set(&pipeline->vsync_flag, 0);
		pipeline->delay_mount_connector = false;
		pipeline->hw_tmg_id = -1;
		memset(&pipeline->power_state, 0, sizeof(pipeline->power_state));

		dpu_power_ctrl_init(&pipeline->power_ctrl);
		/* There is no need to wait for first frame commit */
		atomic_set(&pipeline->vstart_flag, 1);
		init_waitqueue_head(&pipeline->vstart_wq);

		atomic_set(&pipeline->cfg_done_flag, 0);
		init_waitqueue_head(&pipeline->cfg_done_wq);
		init_completion(&pipeline->async_off_done);
	}

	ret = dpu_kms_commit_thread_init(dpu_kms);
	if (ret) {
		DPU_ERROR("failed to init commit thread\n");
		ret = -EINVAL;
		goto error;
	}

	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_drm_dev->dpu_kms = dpu_kms;

	return 0;

error:
	for (--i; i >= 0 ; i--) {
		pipeline = &dpu_kms->virt_pipeline[i];
		dpu_power_ctrl_deinit(&pipeline->power_ctrl);
	}

	kfree(dpu_kms->virt_pipeline);
	kfree(dpu_kms);
	return ret;
}

static inline void dpu_kms_cb_list_destroy(struct list_head *cb_list)
{
	struct dpu_pipe_cb_info *cb_info, *temp_info;

	list_for_each_entry_safe(cb_info, temp_info, cb_list, list) {
		list_del(&cb_info->list);
		kfree(cb_info);
	}
}

void dpu_kms_obj_deinit(struct drm_device *drm_dev)
{
	struct dpu_virt_pipeline *pipeline;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_kms *dpu_kms;
	int i;

	if (!drm_dev) {
		DPU_ERROR("invalid parameter %pK\n", drm_dev);
		return;
	}

	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		pipeline = &dpu_kms->virt_pipeline[i];

		if (dpu_kms->dbg_ctx && dpu_kms->dbg_ctx->pipe_dbg_ctx[i].input_buf[0][0]) {
			int z, b;

			for (z = 0; z <= MAX_PLANE_ZPOS; z++) {
				for (b = 0; b < 2; b++) {
					kfree(dpu_kms->dbg_ctx->pipe_dbg_ctx[i].input_buf[b][z]);
					dpu_kms->dbg_ctx->pipe_dbg_ctx[i].input_buf[b][z] = NULL;
				}
			}
		}

		dpu_power_ctrl_deinit(&pipeline->power_ctrl);
		commit_ctx = &pipeline->commit_ctx;

		if (commit_ctx->state) {
			drm_atomic_state_put(commit_ctx->state);
			commit_ctx->state = NULL;
		}

		kthread_stop(commit_ctx->pipe_task);
		kthread_stop(commit_ctx->commit_task);
		mutex_destroy(&commit_ctx->commit_lock);

		dpu_timeline_deinit(&commit_ctx->present_timeline, &commit_ctx->isr);
		dpu_timeline_deinit(&commit_ctx->release_timeline, &commit_ctx->isr);
	}
	dpu_kms_cb_list_destroy(&dpu_kms->pre_commit_cb_list);
	dpu_kms_cb_list_destroy(&dpu_kms->post_commit_cb_list);

	kfree(dpu_kms->virt_pipeline);
	kfree(dpu_kms);
	dpu_drm_dev->dpu_kms = NULL;
}
