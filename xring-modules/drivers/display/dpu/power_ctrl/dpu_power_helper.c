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

#include <drm/drm_atomic.h>
#include <drm/drm_plane.h>
#include <drm/drm_crtc.h>
#include <linux/ktime.h>
#include <linux/pm_wakeup.h>

#include "dpu_power_helper.h"
#include "dpu_cont_display.h"
#include "dpu_plane.h"
#include "dpu_log.h"
#include "dpu_crtc.h"
#include "dsi_power.h"
#include "dpu_trace.h"
#include "dpu_idle_helper.h"
#include "dpu_hw_ulps.h"
#include "dsi_display.h"
#include "dp_connector.h"
#include "dp_display.h"

/**
 * if power up completion time exceeds power up intr time by this value
 * the frame may be meet hw cfg done timeout and failed to be displayed
 */
#define DPU_POWER_WORK_SAFE_DELAY_TIME (5)

struct dpu_power_intr_handler_state {
	u32 desired_power_mask;
	u32 actual_power_mask;
	u32 handle_mask;
	ktime_t enter_work_time;
	ktime_t get_lock_time;
	ktime_t handle_done_time;
};

static inline bool is_dsi_diplay_power_changed(struct drm_crtc_state *new_state,
		struct drm_connector *connector)
{
	struct dsi_connector_state *dsi_conn_state =
			to_dsi_connector_state(connector->state);

	/* no active and power mode change */
	if (!new_state->active_changed && !dsi_conn_state->pm_changed)
		return false;

	return true;
}

static void dpu_power_state_dump(struct dpu_power_state *state)
{
	if (!state)
		return;

	POWER_DEBUG("dpu_on    = %d\n", state->dpu_need_power_on);
	POWER_DEBUG("dsi_on    = %d\n", state->dsi_need_power_on);
	POWER_DEBUG("panel_on  = %d\n", state->dsi_panel_need_power_on);
	POWER_DEBUG("dpu_off   = %d\n", state->dpu_need_power_off);
	POWER_DEBUG("dsi_off   = %d\n", state->dsi_need_power_off);
	POWER_DEBUG("panel_off = %d\n", state->dsi_panel_need_power_off);
}

void dpu_power_prepare_for_connector(struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	u32 mask;

	if (!power_state->dsi_need_power_on && !power_state->dsi_panel_need_power_on)
		return;

	for_each_connector_per_old_new_crtc(connector, old_state, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			if (power_state->dsi_panel_need_power_on)
				dsi_panel_power_get(connector);

			if (power_state->dsi_need_power_on)
				dsi_power_get(connector);
		}
	}
}

static void dpu_power_up_work_print_state(struct dpu_power_ctrl *power_ctrl,
		struct dpu_power_intr_handler_state *state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_intr_context *ctx;
	ktime_t hw_power_up_time;
	ktime_t delta;

	if (!power_ctrl->crtc)
		return;

	ctx = to_dpu_drm_dev(power_ctrl->crtc->dev)->dpu_kms->virt_ctrl.intr_ctx;
	hw_power_up_time = ctx->intr_status.curr_timestamp[INTR_ONLINE0_TMG_OTHER_PART_POWER_ON];
	dpu_crtc_state = to_dpu_crtc_state(power_ctrl->crtc->state);

	delta = ktime_sub(state->handle_done_time, hw_power_up_time);
	if (ktime_to_ms(delta) > DPU_POWER_WORK_SAFE_DELAY_TIME) {
		POWER_DEBUG("farme_no %llu: hw_time %lld handle_done %lld, %4lld(ms)\n",
			dpu_crtc_state->frame_no,
			ktime_to_us(hw_power_up_time),
			ktime_to_us(state->handle_done_time),
			ktime_to_ms(delta));

		atomic_set(&power_ctrl->power_up_timeout, 1);
	}

	POWER_DEBUG("frame no %llu: desired 0x%x, actual 0x%x, restore 0x%x\n",
			dpu_crtc_state->frame_no,
			state->desired_power_mask,
			state->actual_power_mask,
			state->handle_mask);
	POWER_DEBUG("delta to hw: enter %lld(us), get_lock %lld(us), handle_done %lld(us)\n",
			ktime_to_us(ktime_sub(state->enter_work_time, hw_power_up_time)),
			ktime_to_us(ktime_sub(state->get_lock_time, hw_power_up_time)),
			ktime_to_us(ktime_sub(state->handle_done_time, hw_power_up_time)));
}

static void dpu_power_up_work_handler(struct kthread_work *work)
{
	struct dpu_power_intr_handler_state state = {0};
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_power_client *client;
	u32 need_restore_mask = 0;

	power_ctrl = container_of(work, struct dpu_power_ctrl, power_up_work);
	if (!power_ctrl) {
		POWER_ERROR("power ctrl is null\n");
		return;
	}

	client = power_ctrl->client;

	state.enter_work_time = ktime_get();
	mutex_lock(&power_ctrl->lock);
	state.get_lock_time = ktime_get();
	if (power_ctrl->frame_ctrl_enabled) {
		need_restore_mask =
				power_ctrl->desired_power_mask & ~power_ctrl->actual_power_mask;
		if (need_restore_mask)
			client->ops->enable(client, need_restore_mask);
		state.desired_power_mask = power_ctrl->desired_power_mask;
		state.actual_power_mask = power_ctrl->actual_power_mask;
		state.handle_mask = need_restore_mask;

		power_ctrl->actual_power_mask |= need_restore_mask;
	}
	state.handle_done_time = ktime_get();
	mutex_unlock(&power_ctrl->lock);

	dpu_power_up_work_print_state(power_ctrl, &state);
}

static void dpu_power_down_work_print_state(struct dpu_power_ctrl *power_ctrl,
		struct dpu_power_intr_handler_state *state)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_intr_context *ctx;
	ktime_t hw_power_down_time;

	if (!power_ctrl->crtc)
		return;

	ctx = to_dpu_drm_dev(power_ctrl->crtc->dev)->dpu_kms->virt_ctrl.intr_ctx;
	hw_power_down_time = ctx->intr_status.curr_timestamp[INTR_ONLINE0_TMG_ACTIVE_POWER_DOWN];
	dpu_crtc_state = to_dpu_crtc_state(power_ctrl->crtc->state);

	POWER_DEBUG("farme_no %llu: desired 0x%x, actual 0x%x, power_down 0x%x\n",
			dpu_crtc_state->frame_no,
			state->desired_power_mask,
			state->actual_power_mask,
			state->handle_mask);
	POWER_DEBUG("delta to hw: enter %lld(us), get_lock %lld(us), handle_done %lld(us)\n",
			ktime_to_us(ktime_sub(state->enter_work_time, hw_power_down_time)),
			ktime_to_us(ktime_sub(state->get_lock_time, hw_power_down_time)),
			ktime_to_us(ktime_sub(state->handle_done_time, hw_power_down_time)));
}

static bool _check_can_do_power_down(struct dpu_power_ctrl *power_ctrl)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_drm_device *dpu_dev;
	struct dpu_intr_context *ctx;
	struct dpu_kms *kms;
	ktime_t hw_power_down_time;
	ktime_t delta, current_time;
	u32 hw_status;
	bool is_idle;
	u32 index;

	index = drm_crtc_index(power_ctrl->crtc);
	dpu_dev = to_dpu_drm_dev(power_ctrl->crtc->dev);
	kms = dpu_dev->dpu_kms;
	virt_pipe = &kms->virt_pipeline[index];
	hw_scene_ctl = virt_pipe->hw_scene_ctl;
	dpu_crtc_state = to_dpu_crtc_state(power_ctrl->crtc->state);

	/* sense ctrl busy */
	if (hw_scene_ctl) {
		dpu_core_perf_clk_active();
		is_idle  = hw_scene_ctl->ops.is_idle(&hw_scene_ctl->hw, &hw_status);
		dpu_core_perf_clk_deactive();
		if (!is_idle) {
			POWER_DEBUG("sense ctrl busy(hw status: 0x%x), skip power down(frame no: %llu)\n",
				hw_status,
				dpu_crtc_state->frame_no);
			return false;
		}
	}

	/* last power up late */
	if (atomic_read(&power_ctrl->power_up_timeout)) {
		POWER_DEBUG("last power up late, skip power down(frame no: %llu)\n",
				dpu_crtc_state->frame_no);

		atomic_set(&power_ctrl->power_up_timeout, 0);
		return false;
	}

	ctx = kms->virt_ctrl.intr_ctx;
	hw_power_down_time = ctx->intr_status.curr_timestamp[INTR_ONLINE0_TMG_ACTIVE_POWER_DOWN];
	current_time = ktime_get();
	delta = ktime_sub(current_time, hw_power_down_time);

	/* power down work schedule late */
	if (ktime_to_ms(delta) > DPU_POWER_WORK_SAFE_DELAY_TIME) {
		POWER_DEBUG("schedule late, skip power down(frame no: %llu), delta %llu(us)\n",
			dpu_crtc_state->frame_no,
			ktime_to_us(delta));
		return false;
	}

	return true;
}

static void dpu_power_down_work_handler(struct kthread_work *work)
{
	struct dpu_power_intr_handler_state state = {0};
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_power_client *client;
	u32 power_down_mask = 0;
	bool check_pass = false;

	power_ctrl = container_of(work, struct dpu_power_ctrl, power_down_work);
	if (!power_ctrl) {
		POWER_ERROR("power ctrl is null\n");
		return;
	}

	check_pass = _check_can_do_power_down(power_ctrl);
	if (!check_pass)
		return;

	client = power_ctrl->client;
	state.enter_work_time = ktime_get();

	mutex_lock(&power_ctrl->lock);
	state.get_lock_time = ktime_get();

	if (power_ctrl->frame_ctrl_enabled) {
		power_down_mask = power_ctrl->desired_power_mask &
				power_ctrl->actual_power_mask & power_ctrl->frame_power_mask;
		client->ops->disable(client, power_down_mask);
		state.desired_power_mask = power_ctrl->desired_power_mask;
		state.actual_power_mask = power_ctrl->actual_power_mask;
		state.handle_mask = power_down_mask;

		power_ctrl->actual_power_mask &= ~power_down_mask;
	}
	state.handle_done_time = ktime_get();
	mutex_unlock(&power_ctrl->lock);

	dpu_power_down_work_print_state(power_ctrl, &state);
}

int dpu_power_check(struct drm_atomic_state *state)
{
	struct drm_plane_state *old_plane_state, *new_plane_state;
	struct drm_plane *plane;
	struct drm_crtc_state *new_crtc_state;
	int i;

	if (!state) {
		DPU_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	if (dpu_power_is_in_suspending()) {
		DPU_INFO("dpu is in suspending state\n");
		return -EINVAL;
	}

	for_each_oldnew_plane_in_state(state, plane, old_plane_state, new_plane_state, i) {
		if (new_plane_state->crtc) {
			new_crtc_state = drm_atomic_get_new_crtc_state(state, new_plane_state->crtc);
			if (!new_crtc_state->active) {
				DPU_ERROR("commit valid plane to off crtc\n");
				goto error;
			}
		}
	}

	return 0;
error:
	return -EINVAL;
}

void dpu_power_enable_for_crtc(struct drm_crtc *crtc, u32 mask,
		enum dpu_power_request_type type)
{
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_drm_device *dpu_dev;
	struct dpu_power_client *client;
	u32 direct_power_on_mask;
	struct dpu_kms *kms;
	u32 index;

	if (!crtc) {
		POWER_ERROR("invalid parameters\n");
		return;
	}

	if (!mask)
		return;

	index = drm_crtc_index(crtc);
	dpu_dev = to_dpu_drm_dev(crtc->dev);
	kms = dpu_dev->dpu_kms;
	virt_pipe = &kms->virt_pipeline[index];
	power_ctrl = &virt_pipe->power_ctrl;
	client = power_ctrl->client;

	POWER_DEBUG("crtc %d, mask 0x%x\n", index, mask);

	mutex_lock(&power_ctrl->lock);
	if (power_ctrl->frame_ctrl_enabled)
		direct_power_on_mask = mask & ~power_ctrl->frame_power_mask;
	else
		direct_power_on_mask = mask;

	if (type == PRESENT_POWER_REQUEST)
		power_ctrl->desired_power_mask |= mask;
	client->ops->enable(client, direct_power_on_mask);
	power_ctrl->actual_power_mask |= direct_power_on_mask;
	mutex_unlock(&power_ctrl->lock);

	POWER_DEBUG("crtc %d, mask 0x%x desired_mask:%#x actual_mask:%#x\n",
			index, mask, power_ctrl->desired_power_mask, power_ctrl->actual_power_mask);
}

void dpu_power_disable_for_crtc(struct drm_crtc *crtc, u32 mask,
		enum dpu_power_request_type type)
{
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_drm_device *dpu_dev;
	struct dpu_power_client *client;
	u32 direct_power_off_mask;
	struct dpu_kms *kms;
	u32 index;

	if (!crtc) {
		POWER_ERROR("invalid parameters\n");
		return;
	}

	index = drm_crtc_index(crtc);
	dpu_dev = to_dpu_drm_dev(crtc->dev);
	kms = dpu_dev->dpu_kms;
	virt_pipe = &kms->virt_pipeline[index];
	power_ctrl = &virt_pipe->power_ctrl;
	client = power_ctrl->client;

	POWER_DEBUG("crtc %d, mask 0x%x\n", index, mask);

	mutex_lock(&power_ctrl->lock);
	direct_power_off_mask = mask & power_ctrl->actual_power_mask;
	if (type == PRESENT_POWER_REQUEST)
		power_ctrl->desired_power_mask &= ~mask;
	if (direct_power_off_mask)
		client->ops->disable(client, direct_power_off_mask);
	power_ctrl->actual_power_mask &= ~direct_power_off_mask;
	mutex_unlock(&power_ctrl->lock);

	POWER_DEBUG("crtc %d, mask 0x%x desired_mask:%#x actual_mask:%#x\n",
			index, mask, power_ctrl->desired_power_mask, power_ctrl->actual_power_mask);
}

void dpu_power_prepare_for_crtc_common(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state,
		u32 mask)
{
	struct dpu_power_client *client;
	u32 crtc_index;

	if (!mask)
		return;

	crtc_index = drm_crtc_index(crtc);
	client = power_ctrl->client;
	if (!client) {
		DPU_ERROR("crtc %d: invalid client, old active %d, new active %d, mask 0x%x\n",
				crtc_index,
				old_state->active,
				new_state->active,
				mask);
		return;
	}

	POWER_DEBUG("crtc %d, mask 0x%x\n", crtc_index, mask);
	mutex_lock(&power_ctrl->lock);
	client->ops->enable(client, mask);
	power_ctrl->desired_power_mask |= mask;
	power_ctrl->actual_power_mask |= mask;
	mutex_unlock(&power_ctrl->lock);
}

void dpu_power_finish_for_crtc_common(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state,
		u32 mask)
{
	struct dpu_power_client *client;
	u32 power_off_mask;
	u32 crtc_index;

	if (!mask)
		return;

	crtc_index = drm_crtc_index(crtc);
	client = power_ctrl->client;
	if (!client) {
		DPU_ERROR("crtc %d: invalid client, old active %d, new active %d, mask 0x%x\n",
				crtc_index,
				old_state->active,
				new_state->active,
				mask);
		return;
	}

	POWER_DEBUG("crtc %d, mask 0x%x\n", crtc_index, mask);
	mutex_lock(&power_ctrl->lock);
	power_off_mask = power_ctrl->desired_power_mask & mask;
	if (power_off_mask) {
		power_ctrl->desired_power_mask &= ~power_off_mask;
		power_ctrl->actual_power_mask &= ~power_off_mask;
		client->ops->disable(client, power_off_mask);
	} else {
		DPU_WARN("crtc %d, mask 0x%x already powered off\n",
				crtc_index, mask);
	}
	mutex_unlock(&power_ctrl->lock);
}

struct dpu_power_ctrl *get_power_ctrl_inst(struct drm_crtc *crtc)
{
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	if (!crtc) {
		DPU_ERROR("crtc is null\n");
		WARN_ON(true);
		return NULL;
	}

	dpu_drm_dev = container_of(crtc->dev, struct dpu_drm_device, drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];

	return &virt_pipe->power_ctrl;
}

static void dpu_power_prepare_for_dsi_display(struct dpu_kms_module_param *param)
{
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	u32 mask;

	if (!param->virt_pipe->is_dsi_display)
		return;

	for_each_connector_per_old_new_crtc(connector, old_state, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			if (is_dsi_diplay_power_changed(new_state, connector)) {
				dsi_connector = to_dsi_connector(connector);
				dsi_display_power_mode_process(dsi_connector->display,
						dsi_connector->new_power_mode);
			}
		}
	}
}

static void dsi_power_state_begin_update(struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *dpu_power_state,
		struct drm_connector *connector,
		struct drm_crtc_state *new_state)
{
	struct dsi_connector_state *dsi_connector_state;
	struct dpu_power_state *dpu_find;
	struct dsi_connector *dsi_connector;
	u32 new_power_mode;

	if (!is_dsi_diplay_power_changed(new_state, connector))
		return;

	if (!power_mgr->platform_ops || !power_mgr->platform_ops->power_state_get) {
		DPU_ERROR("invalid power_state_get pointer: %pK\n", power_mgr->platform_ops);
		return;
	}

	dsi_connector_state = to_dsi_connector_state(connector->state);
	if (new_state->active_changed && !dsi_connector_state->pm_changed)  /* recovery */
		new_power_mode = new_state->active ? DPU_POWER_MODE_ON : DPU_POWER_MODE_OFF;
	else /* active and power-mode-property change */
		new_power_mode = dsi_connector_state->power_mode;

	dsi_connector = to_dsi_connector(connector);
	if (dsi_connector->current_power_mode == new_power_mode) {
		DPU_INFO("dsi power already in: %s, skip\n",
				get_dpu_power_mode_name(dsi_connector->current_power_mode));
		return;
	}

	dpu_find = power_mgr->platform_ops->power_state_get(
			dsi_connector->current_power_mode, new_power_mode);
	if (!dpu_find) {
		DPU_ERROR("failed to find dpu power state: [%s] -> [%s]\n",
				get_dpu_power_mode_name(dsi_connector->current_power_mode),
				get_dpu_power_mode_name(new_power_mode));
		return;
	}
	memcpy(dpu_power_state, dpu_find, sizeof(struct dpu_power_state));
	dpu_power_state_dump(dpu_power_state);

	dsi_connector->new_power_mode = new_power_mode;
}

static void dpu_power_state_begin_update(struct dpu_kms_module_param *param)
{
	struct dpu_power_mgr *power_mgr = param->virt_pipe->dpu_kms->power_mgr;
	struct dpu_power_state *power_state = &param->virt_pipe->power_state;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_connector *connector;
	u32 mask;

	if (param->virt_pipe->is_policy_offline || param->virt_pipe->is_hwblur_offline) {
		POWER_DEBUG("policy offline: dpu need power onoff perFrame\n");
		power_state->dpu_need_power_on = true;
		power_state->dpu_need_power_off = true;
		return;
	}

	if (param->virt_pipe->is_dsi_display) {
		for_each_connector_per_old_new_crtc(connector, old_state, new_state, mask) {
			if (connector->connector_type == DRM_MODE_CONNECTOR_DSI)
				dsi_power_state_begin_update(power_mgr, power_state, connector, new_state);
		}
		return;
	}

	if (new_state->active_changed) {
		power_state->dpu_need_power_off = need_disable_crtc(new_state);
		power_state->dpu_need_power_on = need_enable_crtc(new_state);
	}
}

static void dpu_power_state_end_update(struct dpu_kms_module_param *param)
{
	struct dpu_power_state *power_state = &param->virt_pipe->power_state;

	power_state->dpu_need_power_on = false;
	power_state->dsi_need_power_on = false;
	power_state->dsi_panel_need_power_on = false;
	power_state->dpu_need_power_off = false;
	power_state->dsi_need_power_off = false;
	power_state->dsi_panel_need_power_off = false;
}

static void handle_idle_with_power_mode(struct drm_connector_state *conn_state,
		u32 old_power_mode, u32 new_power_mode)
{
	if (((old_power_mode == DPU_POWER_MODE_DOZE) ||
			(old_power_mode == DPU_POWER_MODE_DOZE_SUSPEND)) &&
			((new_power_mode == DPU_POWER_MODE_ON) ||
			(new_power_mode == DPU_POWER_MODE_OFF))) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_AOD, true);
		dpu_hw_ulps_ctrl_dyn(conn_state->connector, true);
		DPU_INFO("exit aod mode. old:%s new:%s\n",
				get_dpu_power_mode_name(old_power_mode), get_dpu_power_mode_name(new_power_mode));
	}

	if (((old_power_mode == DPU_POWER_MODE_ON) ||
			(old_power_mode == DPU_POWER_MODE_OFF)) &&
			((new_power_mode == DPU_POWER_MODE_DOZE) ||
			(new_power_mode == DPU_POWER_MODE_DOZE_SUSPEND))) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_AOD, false);
		dpu_hw_ulps_ctrl_dyn(conn_state->connector, false);
		DPU_INFO("enter aod mode. old:%s new:%s\n",
				get_dpu_power_mode_name(old_power_mode), get_dpu_power_mode_name(new_power_mode));
	}
}

static void dpu_power_prepare_for_aod(struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dsi_connector_state *dsi_conn_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	struct drm_device *drm_dev;
	struct drm_crtc_state *crtc_state;
	u32 current_power_mode, new_power_mode;
	u32 mask;

	crtc_state = new_state->connector_mask ? new_state : old_state;
	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_conn_state = to_dsi_connector_state(connector->state);
			if (!dsi_conn_state->pm_changed)
				return;

			dsi_connector = to_dsi_connector(connector);
			current_power_mode = dsi_connector->current_power_mode;
			new_power_mode = dsi_conn_state->power_mode;

			drm_dev = connector->dev;
			if (!drm_dev) {
				DPU_ERROR("why dev is null %pK\n", drm_dev);
				return;
			}

			if ((new_power_mode == DPU_POWER_MODE_DOZE) &&
					(current_power_mode != DPU_POWER_MODE_DOZE)) {
				pm_stay_awake(drm_dev->dev);
				DPU_INFO("pm stay awake\n");
			}

			if ((new_power_mode != DPU_POWER_MODE_DOZE) &&
					(current_power_mode == DPU_POWER_MODE_DOZE)) {
				pm_relax(drm_dev->dev);
				DPU_INFO("pm relax\n");
			}

			/*Moved from atomic_set_property to here to fix vote_count[aod]*/
			handle_idle_with_power_mode(connector->state,
				current_power_mode, new_power_mode);
		}
	}
}

void dpu_power_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct dpu_power_state *power_state;
	struct dpu_power_mgr *power_mgr;

	power_state = &param->virt_pipe->power_state;
	power_mgr = dpu_kms->power_mgr;

	dpu_power_prepare_for_aod(param->old_state, param->new_state);

	if (power_mgr->platform_ops && power_mgr->platform_ops->prepare_for_aod)
		power_mgr->platform_ops->prepare_for_aod(param);

	dpu_power_state_begin_update(param);

	if (power_state->dpu_need_power_off)
		dpu_tui_power_off_notice(param->crtc);

	if (power_mgr->platform_ops && power_mgr->platform_ops->prepare)
		power_mgr->platform_ops->prepare(param);

	dpu_power_prepare_for_dsi_display(param);
}

static void dpu_power_finish_prepare_for_connector(
		struct dpu_power_state *power_state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	u32 mask;

	if (!power_state->dsi_panel_need_power_off)
		return;

	for_each_connector_per_old_new_crtc(connector, old_state, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			if (power_state->dsi_panel_need_power_off)
				dsi_power_prepare_put(connector);
		}
	}
}

void dpu_power_finish_for_connector(
		struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dsi_connector *dsi_conn;
	struct drm_connector *connector;
	struct dsi_display *dsi_display;
	struct dsi_backlight *backlight;
	struct dp_connector *dp_conn;
	struct dp_display *dp_display;
	struct dp_hw_hss1 *hw_hss1;
	u32 mask;

	for_each_connector_per_old_new_crtc(connector, old_state, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_conn = to_dsi_connector(connector);
			dsi_display = dsi_conn->display;
			backlight = &dsi_display->backlight;

			if (is_cont_display_enabled())
				backlight->is_panel_power_up = false;
			else if (power_state->dsi_panel_need_power_on)
				backlight->is_panel_power_up = true;
			else if (backlight->is_panel_power_up) {
				/* trigger backlight power on after power on frame */
				if (need_delay_power_on_backlight(backlight))
					dsi_backlight_power_on(backlight, true);
				backlight->is_panel_power_up = false;
			}

			if (power_state->dsi_need_power_off) {
				/* dsi should be reinitialize after next power up */
				dsi_display_lock(dsi_display);
				dsi_power_put(connector);
				dsi_display_unlock(dsi_display);
			}

			if (power_state->dsi_panel_need_power_off)
				dsi_panel_power_put(connector);

		} else if (connector->connector_type == DRM_MODE_CONNECTOR_DisplayPort) {
			if (power_state->dpu_need_power_off) {
				dp_conn = to_dp_connector(connector);
				dp_display = dp_conn->display;

				if (dp_conn->stream->status.last_off) {
					hw_hss1 = dp_display->hw_modules.hw_hss1;
					/* add dpu_power_get_helper to prevent midea1
					 * is out of power in dp power finish flow
					 * when DPU powered off and DP pluged out
					 */
					dpu_power_get_helper(BIT(DPU_PARTITION_0));
					hw_hss1->ops->ipi_clock_gate_off(hw_hss1->hw);
					dpu_power_put_helper(BIT(DPU_PARTITION_0));
					dp_conn->stream->status.last_off = false;
					DPU_INFO("last_off = false\n");
				}
			}
		}
	}
}

void dpu_power_finish(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct dpu_power_state *power_state;
	struct dpu_power_mgr *power_mgr;

	power_state = &param->virt_pipe->power_state;
	power_mgr = dpu_kms->power_mgr;

	dpu_power_finish_prepare_for_connector(power_state, param->old_state, param->new_state);

	if (power_mgr->platform_ops && power_mgr->platform_ops->finish)
		dpu_kms->power_mgr->platform_ops->finish(param);

	dpu_power_state_end_update(param);
}

void dpu_power_exception_recovery(struct dpu_virt_pipeline *pipeline)
{
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_kms *dpu_kms;
	struct dpu_power_mgr *power_mgr;

	if (!pipeline) {
		POWER_ERROR("invalid parameters: %pK\n", pipeline);
		return;
	}

	power_ctrl = &pipeline->power_ctrl;
	dpu_kms = pipeline->dpu_kms;
	power_mgr = dpu_kms->power_mgr;

	if (power_mgr->platform_ops && power_mgr->platform_ops->exception_recovery)
		power_mgr->platform_ops->exception_recovery(power_ctrl);
}

bool is_crtc_powered_on(struct dpu_kms *dpu_kms, struct drm_crtc *crtc)
{
	struct dpu_virt_pipeline *pipe_line;
	struct dpu_power_client *client;
	u32 index;

	if (!dpu_kms || !crtc) {
		POWER_ERROR("invalid parameters: %pK, %pK\n", dpu_kms, crtc);
		return false;
	}

	index = drm_crtc_index(crtc);
	pipe_line = &dpu_kms->virt_pipeline[index];
	client = pipe_line->power_ctrl.client;

	if (!client)
		return false;
	else
		return client->ops->is_powered_on(client);
}

u32 get_crtc_desired_power_mask(struct dpu_kms *dpu_kms, struct drm_crtc *crtc)
{
	struct dpu_virt_pipeline *pipe_line;
	struct dpu_power_ctrl *power_ctrl;
	u32 index;

	if (!dpu_kms || !crtc) {
		POWER_ERROR("invalid parameters: %pK, %pK\n", dpu_kms, crtc);
		return false;
	}

	index = drm_crtc_index(crtc);
	pipe_line = &dpu_kms->virt_pipeline[index];
	power_ctrl = &pipe_line->power_ctrl;

	return power_ctrl->desired_power_mask;
}

bool dpu_power_frame_ctrl_need_hw_restore(struct dpu_power_ctrl *power_ctrl)
{
	if (!power_ctrl) {
		POWER_ERROR("invalid parameters\n");
		return false;
	}

	if (atomic_read(&power_ctrl->need_restore)) {
		POWER_DEBUG("need disable, restore\n");
		atomic_set(&power_ctrl->need_restore, 0);
		return true;
	}

	return false;
}

void dpu_power_ctrl_init(struct dpu_power_ctrl *power_ctrl)
{
	if (!power_ctrl) {
		POWER_ERROR("invalid parameters\n");
		return;
	}

	mutex_init(&power_ctrl->lock);

	kthread_init_work(&power_ctrl->power_up_work,
			dpu_power_up_work_handler);
	kthread_init_work(&power_ctrl->power_down_work,
			dpu_power_down_work_handler);
}

void dpu_power_ctrl_deinit(struct dpu_power_ctrl *power_ctrl)
{
	if (!power_ctrl) {
		POWER_ERROR("invalid parameters\n");
		return;
	}

	mutex_destroy(&power_ctrl->lock);
}
