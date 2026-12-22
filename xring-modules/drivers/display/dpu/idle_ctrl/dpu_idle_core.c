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

#include <linux/slab.h>
#include <linux/debugfs.h>
#include <linux/input.h>
#include <drm/drm_file.h>
#include <soc/xring/xr_timestamp.h>

#include "dpu_idle_helper.h"
#include "dpu_idle_cmd.h"
#include "dpu_idle_video.h"
#include "dpu_idle_utils.h"
#include "dpu_power_mgr.h"
#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"


#define ALLOW_MIN_ENTRY_TIME_MS 40

/* If wants to print all duration, set g_idle_duration_ms to zero */
uint32_t g_idle_duration_ms = 100;

struct dpu_idle_ctx g_idle_ctx;

struct dpu_idle_ctx *dpu_get_idle_ctx(void)
{
	return &g_idle_ctx;
}

bool dpu_idle_is_enable(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	if (!idle_ctx->curr_disp_info || !idle_ctx->curr_disp_info->feature_enable)
		return false;
	return true;
}

void dpu_idle_set_enable(bool enable)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	for (int i = 0; i < DSI_DISPLAY_MAX; i++)
		idle_ctx->dsi_display_infos[i].feature_enable = enable;
}

static int dpu_idle_update_display_power(struct dpu_kms_module_param *param)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	bool is_enable = param->virt_pipe->pending_state.need_enable_crtc;
	bool is_disable = param->virt_pipe->pending_state.need_disable_crtc;
	int display_type = DSI_DISPLAY_MAX;

	for (int i = 0; i < DSI_DISPLAY_MAX; i++) {
		if (is_dsi_display_for_type(param->new_state, i) ||
				is_dsi_display_for_type(param->old_state, i)) {
			display_type = i;
			if (is_enable) {
				idle_ctx->using_display_cnt++;
				idle_ctx->dsi_display_infos[i].is_power_on = true;
			} else if (is_disable) {
				idle_ctx->using_display_cnt--;
				idle_ctx->dsi_display_infos[i].is_power_on = false;
			}
			break;
		}
	}

	IDLE_DEBUG("display_type(%d), is_enable(%d), is_disable(%d), using_display_cnt(%d)\n",
			display_type, is_enable, is_disable, idle_ctx->using_display_cnt);

	return display_type;
}

static void dpu_idle_ops_register(struct dpu_idle_display_info *disp_info)
{
	if (disp_info->is_cmd_mode) {
		disp_info->ops.init = dpu_cmd_idle_init;
		disp_info->ops.check_idle_policy = dpu_cmd_idle_check_idle_policy;
		disp_info->ops.get_basic_policy = dpu_cmd_idle_get_basic_policy;
		disp_info->ops.prepare = dpu_cmd_idle_prepare;
		disp_info->ops.enter = dpu_cmd_idle_enter;
		disp_info->ops.exit = dpu_cmd_idle_exit;
		disp_info->ops.deinit = dpu_cmd_idle_deinit;
		disp_info->ops.get_avail_policy = dpu_cmd_idle_get_avail_policy;
	} else {
		disp_info->ops.init = dpu_video_idle_init;
		disp_info->ops.check_idle_policy = dpu_video_idle_check_idle_policy;
		disp_info->ops.get_basic_policy = dpu_video_idle_get_basic_policy;
		disp_info->ops.prepare = dpu_video_idle_prepare;
		disp_info->ops.enter = dpu_video_idle_enter;
		disp_info->ops.exit = dpu_video_idle_exit;
		disp_info->ops.deinit = dpu_video_idle_deinit;
		disp_info->ops.status_dump = dpu_video_idle_status_dump;
		disp_info->ops.get_avail_policy = dpu_video_idle_get_avail_policy;
	}
}

static void dpu_idle_work_handler(struct kthread_work *work);
static void dpu_idle_early_up_work(struct kthread_work *work);

static int dpu_idle_display_init(u32 display_type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	struct dsi_display_info *pinfo;
	struct drm_connector *conn;
	struct drm_crtc *crtc;
	int ret;

	disp_info = &idle_ctx->dsi_display_infos[display_type];
	if (disp_info->conn) {
		if (!disp_info->conn->state) {
			IDLE_ERROR("display_%d conn state is NULL\n", display_type);
			return -EINVAL;
		}
		disp_info->crtc = disp_info->conn->state->crtc;
		if (IS_ERR_OR_NULL(disp_info->crtc)) {
			IDLE_INFO("display_%d register dsi crtc failed, if is doing fold is ok.\n", display_type);
			return -EINVAL;
		}
		IDLE_DEBUG("display_%d crtc update (conn exist), crtc=%p\n", display_type, disp_info->crtc);
		return 0;
	}

	conn = dsi_connector_get_for_type(idle_ctx->drm_dev, display_type);
	if (IS_ERR_OR_NULL(conn)) {
		IDLE_ERROR("display_%d conn is NULL, return.\n", display_type);
		return -EINVAL;
	}
	pinfo = dsi_display_info_get(conn);
	if (IS_ERR_OR_NULL(pinfo)) {
		IDLE_ERROR("display_%d get primary panel info failed\n", display_type);
		return -EINVAL;
	}
	if (!conn->state) {
		IDLE_ERROR("display_%d conn state is NULL\n", display_type);
		return -EINVAL;
	}
	crtc = conn->state->crtc;
	if (IS_ERR_OR_NULL(crtc)) {
		IDLE_INFO("display_%d register dsi crtc failed\n", display_type);
		return -EINVAL;
	}

	disp_info->feature_enable = (pinfo->lowpower_ctrl & DPU_LP_IDLE_CTRL_ENABLE) &&
			is_dpu_lp_enabled(DPU_LP_IDLE_CTRL_ENABLE);
	disp_info->conn = conn;
	disp_info->crtc = crtc;
	disp_info->pinfo = pinfo;
	disp_info->idle_policy = pinfo->idle_policy;
	disp_info->idle_policy_normal = pinfo->idle_policy;
	disp_info->is_cmd_mode = dsi_connector_is_cmd_mode(conn);
	disp_info->cur_fps = 60;
	atomic_set(&disp_info->expire_count, 0);
	WRITE_ONCE(disp_info->restore_mode, 0UL);
	kthread_init_work(&disp_info->idle_work, dpu_idle_work_handler);
	kthread_init_work(&disp_info->early_up_work, dpu_idle_early_up_work);
	IDLE_INFO("idle display_%d init succ, feature_enable:%d, idle_policy:0x%x, is_cmd_mode:%d, crtc=%p\n",
		display_type, disp_info->feature_enable, disp_info->idle_policy, disp_info->is_cmd_mode, disp_info->crtc);

	dpu_idle_ops_register(disp_info);
	ret = disp_info->ops.init(idle_ctx, display_type);
	if (ret) {
		IDLE_ERROR("sub idle_module init failed\n");
		return ret;
	}

	return 0;
}

static void dpu_idle_task_commit(struct dpu_idle_display_info *disp_info)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc *crtc;

	crtc = disp_info->crtc;

	if (atomic_dec_if_positive(&disp_info->expire_count) == 0) {
		idle_ctx->queue_work_time = ktime_get_mono_fast_ns();
		commit_ctx = &idle_ctx->dpu_kms->virt_pipeline[drm_crtc_index(crtc)].commit_ctx;
		IDLE_DEBUG("queue_work: crtc=%p, pipe_worker=%p, work->worker=%p\n",
				crtc, &commit_ctx->pipe_worker, disp_info->idle_work.worker);
		kthread_queue_work(&commit_ctx->pipe_worker, &disp_info->idle_work);
	}
}

static void dpu_idle_vsync_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;

	DPU_ISR_DEBUG("idle vsync interrupt\n");

	disp_info = READ_ONCE(idle_ctx->curr_disp_info);
	if (!disp_info || disp_info->crtc != intr_pipe->crtc)
		return;

	dpu_idle_task_commit(disp_info);
}

static void dpu_idle_power_off_cb(u32 part_id, void *data)
{
	struct dpu_idle_ctx *idle_ctx = data;
	struct dpu_idle_display_info *disp_info;

	if (!idle_ctx)
		return;

	disp_info = READ_ONCE(idle_ctx->curr_disp_info);
	if (!disp_info || !disp_info->feature_enable)
		return;

	set_bit(part_id, &disp_info->restore_mode);

	IDLE_DEBUG("set restore_mode:0x%lx\n", READ_ONCE(disp_info->restore_mode));
}

static void dpu_idle_register_dsi_crtc(uint32_t display_type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	enum dpu_intr_type intr_type;
	int ret;
	int i;

	ret = dpu_idle_display_init(display_type);
	if (ret)
		return;

	if (!idle_ctx->dsi_display_infos[display_type].feature_enable)
		return;

	mutex_lock(&idle_ctx->idle_lock);
	idle_ctx->curr_disp_info = &idle_ctx->dsi_display_infos[display_type];
	dpu_idle_input_handler_register();
	mutex_unlock(&idle_ctx->idle_lock);

	ret = dpu_intr_type_get(idle_ctx->curr_disp_info->crtc, &intr_type);
	if (ret) {
		DPU_ERROR("failed to get intr type\n");
		return;
	}
	dpu_interrupt_enable(idle_ctx->vsync_irq, intr_type);

	for (i = DPU_PARTITION_0; i < DPU_PARTITION_MAX_NUM; i++) {
		ret = dpu_power_register_power_off_cb(i, idle_ctx, dpu_idle_power_off_cb);
		if (ret) {
			DPU_ERROR("failed to register P%d power off cb\n", i);
			return;
		}
	}
}

static void dpu_idle_unregister_dsi_crtc(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	mutex_lock(&idle_ctx->idle_lock);
	if (!dpu_idle_is_enable()) {
		mutex_unlock(&idle_ctx->idle_lock);
		return;
	}

	dpu_idle_input_handler_unregister();
	idle_ctx->curr_disp_info = NULL;
	mutex_unlock(&idle_ctx->idle_lock);

	dpu_interrupt_disable(idle_ctx->vsync_irq);

	for (int i = DPU_PARTITION_0; i < DPU_PARTITION_MAX_NUM; i++)
		dpu_power_unregister_power_off_cb(i, dpu_idle_power_off_cb);
}

static void dpu_idle_update_display_info(struct dpu_kms_module_param *param,
		int display_type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	bool is_enable = param->virt_pipe->pending_state.need_enable_crtc;
	bool is_disable = param->virt_pipe->pending_state.need_disable_crtc;
	bool found;

	IDLE_DEBUG("display_type(%d), is_enable(%d), is_disable(%d), using_display_cnt(%d)\n",
			display_type, is_enable, is_disable, idle_ctx->using_display_cnt);

	if (!param->virt_pipe->is_dsi_display)
		return;

	if (is_enable) {
		if (idle_ctx->using_display_cnt == 1)
			dpu_idle_register_dsi_crtc(display_type);
		else if (idle_ctx->using_display_cnt == 2)
			dpu_idle_unregister_dsi_crtc();
	}

	if (is_disable) {
		if (idle_ctx->using_display_cnt == 0) {
			dpu_idle_unregister_dsi_crtc();
		} else if (idle_ctx->using_display_cnt == 1) {
			found = false;
			for (int i = 0; i < DSI_DISPLAY_MAX; i++) {
				if (idle_ctx->dsi_display_infos[i].is_power_on) {
					dpu_idle_register_dsi_crtc(i);
					found = true;
					break;
				}
			}
			if (!found)
				IDLE_ERROR("dsi display get fail, not found!\n");
		}
	}
}

static void dpu_idle_update_power_vote(struct dpu_kms_module_param *param)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	bool is_dsi_display = param->virt_pipe->is_dsi_display;
	bool is_enable = param->virt_pipe->pending_state.need_enable_crtc;
	bool is_disable = param->virt_pipe->pending_state.need_disable_crtc;

	IDLE_DEBUG("is_dsi_display(%d), is_enable(%d), is_disable(%d), using_display_cnt(%d), is_policy_offline(%d), is_hwblur_offline(%d)\n",
			is_dsi_display, is_enable, is_disable, idle_ctx->using_display_cnt,
			param->virt_pipe->is_policy_offline, param->virt_pipe->is_hwblur_offline);

	if (!is_dsi_display) {
		if (param->virt_pipe->is_policy_offline || param->virt_pipe->is_hwblur_offline)
			return;
		if (is_enable)
			dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_OTHER_PIPELINE_POWERUP, false);
		else if (is_disable)
			dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_OTHER_PIPELINE_POWERUP, true);
		return;
	}

	if (is_enable && idle_ctx->using_display_cnt == 2)
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_OTHER_PIPELINE_POWERUP, false);
	else if (is_disable && idle_ctx->using_display_cnt == 1)
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_OTHER_PIPELINE_POWERUP, true);
}

static void dpu_idle_update_policy_switch(struct dpu_kms_module_param *param,
		int display_type)
{
	struct dpu_crtc_state *new_dpu_state = to_dpu_crtc_state(param->new_state);

	IDLE_DEBUG("keep_power_on:(%d)\n", new_dpu_state->keep_power_on);

	if (new_dpu_state->keep_power_on == 0)
		dpu_idle_policy_switch(display_type, NORMAL);
	else
		dpu_idle_policy_switch(display_type, BASIC);
}

/* Attention:
 * Shall register dsi crtc when dsi panel on
 * because crtc will be changed every time power on.
 */
void dpu_idle_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	int display_type;

	mutex_lock(&idle_ctx->idle_disp_lock);
	display_type = dpu_idle_update_display_power(param);
	dpu_idle_update_display_info(param, display_type);
	dpu_idle_update_power_vote(param);
	dpu_idle_update_policy_switch(param, display_type);
	mutex_unlock(&idle_ctx->idle_disp_lock);
}

void dpu_idle_finish(struct dpu_kms_module_param *param)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	bool is_dsi_display;
	int i;

	is_dsi_display = param->virt_pipe->is_dsi_display;

	IDLE_DEBUG("is_dsi_display(%d)\n", is_dsi_display);

	for (i = 0; i < DSI_DISPLAY_MAX; i++) {
		disp_info = &idle_ctx->dsi_display_infos[i];
		if (disp_info->crtc == param->new_state->crtc) {
			WRITE_ONCE(disp_info->restore_mode, 0UL);
			break;
		}
	}

	if (is_dsi_display)
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_DSI_PRESENT, true);
	else
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_OTHER_PRESENT, true);
}

bool is_dpu_power_safe_with_dpu_idle(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	bool status;

	mutex_lock(&idle_ctx->idle_lock);
	if (!dpu_idle_is_enable()) {
		mutex_unlock(&idle_ctx->idle_lock);
		return is_dpu_powered_on();
	}
	status = idle_ctx->active ? is_dpu_powered_on() : true;
	mutex_unlock(&idle_ctx->idle_lock);

	return status;
}

static void dpu_idle_wait_te_irq(struct dpu_idle_display_info *disp_info)
{
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;
	u32 wait_timeout;
	int ret;

	if (!disp_info->pinfo->is_dual_port)
		return;

	dsi_connector = to_dsi_connector(disp_info->conn);
	display = dsi_connector->display;
	if (!display) {
		DSI_ERROR("dsi_display is null\n");
		return;
	}

	display_frame_timeout_get(display, &wait_timeout);

	ret = dsi_panel_te_check_with_timeout(display->panel, wait_timeout);
	if (ret)
		DPU_WARN("wait TE timeout\n");
}

void dpu_idle_ulps_exit(u32 display_type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	struct dsi_connector *dsi_connector;

	if (display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid display_type: %u\n", display_type);
		return;
	}

	disp_info = &idle_ctx->dsi_display_infos[display_type];

	if (!disp_info->feature_enable)
		return;
	if (!(disp_info->idle_policy & IDLE_MIPI_ULPS))
		return;

	mutex_lock(&idle_ctx->idle_lock);
	if ((idle_ctx->active == false) && (disp_info->ulps_status == true)) {
		dsi_connector = to_dsi_connector(disp_info->conn);
		dsi_display_ulps_ctrl(dsi_connector->display, EXIT_ULPS, USE_CPU, 0);
		dpu_idle_wait_te_irq(disp_info);
		disp_info->ulps_status = false;
		IDLE_DEBUG("exit ulps\n");
	}
	mutex_unlock(&idle_ctx->idle_lock);
}

void dpu_idle_ulps_enter(u32 display_type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	struct dsi_connector *dsi_connector;

	if (display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid display_type: %u\n", display_type);
		return;
	}

	disp_info = &idle_ctx->dsi_display_infos[display_type];

	if (!disp_info->feature_enable)
		return;
	if (!(disp_info->idle_policy & IDLE_MIPI_ULPS))
		return;

	mutex_lock(&idle_ctx->idle_lock);
	if ((idle_ctx->active == false) && (disp_info->ulps_status == false)) {
		dsi_connector = to_dsi_connector(disp_info->conn);
		dsi_display_ulps_ctrl(dsi_connector->display, ENTER_ULPS, USE_CPU, 0);
		disp_info->ulps_status = true;
		IDLE_DEBUG("enter ulps\n");
	}
	mutex_unlock(&idle_ctx->idle_lock);
}

void dpu_idle_fps_update(u32 display_type, u32 fps)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;

	if (display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid display_type: %u\n", display_type);
		return;
	}

	disp_info = &idle_ctx->dsi_display_infos[display_type];

	mutex_lock(&idle_ctx->idle_lock);
	if ((disp_info->cur_fps == fps) || (fps == 0))
		goto exit;

	disp_info->cur_fps = fps;
	IDLE_DEBUG("display_%d current fps:%u\n", display_type, disp_info->cur_fps);

exit:
	mutex_unlock(&idle_ctx->idle_lock);
}

static u32 dpu_idle_expire_count_get(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info = idle_ctx->curr_disp_info;
	struct dsi_display_info *pinfo;
	u32 vsync_period;
	u32 expire_count;
	u32 idle_policy;

	idle_policy = disp_info->idle_policy;
	pinfo = disp_info->pinfo;

	if ((!(idle_policy & IDLE_SELF_FLUSH_WITH_GPU)) ||
			(pinfo->idle_enter_time == 0) || (disp_info->cur_fps == 0))
		return DEFAULT_IDLE_EXPIRE_FRAME_NUM;

	vsync_period = 1000 / disp_info->cur_fps;
	expire_count = pinfo->idle_enter_time / vsync_period;
	if (expire_count < DEFAULT_IDLE_EXPIRE_FRAME_NUM)
		expire_count = DEFAULT_IDLE_EXPIRE_FRAME_NUM;
	IDLE_DEBUG("expire_count:%u, fps:%u vsync:%u\n", expire_count, disp_info->cur_fps, vsync_period);
	return expire_count;
}

static void dpu_idle_do_exit(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_idle_display_info *disp_info;

	if (!dpu_idle_is_enable())
		return;

	disp_info = idle_ctx->curr_disp_info;
	atomic_set(&disp_info->expire_count, 0);

	if (idle_ctx->active)
		return;

	disp_info->ops.exit(idle_ctx);
	idle_ctx->active = true;
	disp_info->trace.exit_time = ktime_get();
	DPU_DEBUG("idle exit success\n");
}

void dpu_idle_vote_stop(enum idle_vote_type type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	ktime_t start_time;

	/* Notify idle-thread to exit immediately, cannot be contained by idle_lock */
	atomic_inc(&idle_ctx->need_active);

	INIT_START_TIMING(start_time);
	mutex_lock(&idle_ctx->idle_lock);

	idle_ctx->vote_count[type]++;
	dpu_idle_do_exit(idle_ctx);

	mutex_unlock(&idle_ctx->idle_lock);
	END_TIMING_AND_PRINT_IF_EXCEEDS("idle exit", g_idle_duration_ms, start_time);
	IDLE_DEBUG("vote type:%s vote stop succ. active:%d\n",
			idle_vote_type_str[type], idle_ctx->active);
	dpu_idle_vote_count_dump();
}

static void dpu_idle_restart(struct dpu_idle_ctx *idle_ctx, enum idle_vote_type type)
{
	struct dpu_idle_display_info *disp_info;

	if (!dpu_idle_is_enable())
		return;

	disp_info = idle_ctx->curr_disp_info;

	if (!(disp_info->is_cmd_mode || (type == IDLE_VOTE_TYPE_DSI_PRESENT)))
		return;

	atomic_set(&idle_ctx->need_active, 0);

	if (idle_ctx->active)
		atomic_set(&disp_info->expire_count,
				dpu_idle_expire_count_get());
}

static bool is_allow_enter_idle(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	for (int i = 0; i < IDLE_VOTE_TYPE_NUM; i++) {
		if (idle_ctx->vote_count[i])
			return false;
	}
	return true;
}

void dpu_idle_vote_restart(enum idle_vote_type type)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info = idle_ctx->curr_disp_info;
	ktime_t start_time;

	INIT_START_TIMING(start_time);
	mutex_lock(&idle_ctx->idle_lock);
	if (idle_ctx->vote_count[type] == 0) {
		IDLE_ERROR("vote_count[%s] is already zero.\n", idle_vote_type_str[type]);
		mutex_unlock(&idle_ctx->idle_lock);
		return;
	}

	idle_ctx->vote_count[type]--;
	if (is_allow_enter_idle())
		dpu_idle_restart(idle_ctx, type);

	if (type == IDLE_VOTE_TYPE_DSI_PRESENT && disp_info) {
		disp_info->trace.present_time = ktime_get();
		disp_info->trace.present_frame_no =
				to_dpu_crtc_state(disp_info->crtc->state)->frame_no;
	}

	mutex_unlock(&idle_ctx->idle_lock);

	END_TIMING_AND_PRINT_IF_EXCEEDS("idle restart", g_idle_duration_ms, start_time);

	dpu_idle_vote_count_dump();
}

static bool check_underflow_occur(struct dpu_idle_ctx *idle_ctx)
{
	struct drm_crtc_state *crtc_state;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_hw_intr *hw_intr;
	struct dpu_crtc *dpu_crtc;
	int tmg_underflow;

	crtc_state = idle_ctx->curr_disp_info->crtc->state;
	if (!crtc_state) {
		IDLE_ERROR("crtc_state is null\n");
		return true;
	}
	dpu_crtc = to_dpu_crtc(idle_ctx->curr_disp_info->crtc);
	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	if ((dpu_crtc->underflow_frame_no > 0) &&
			(dpu_crtc_state->frame_no - dpu_crtc->underflow_frame_no < 10)) {
		IDLE_INFO("underflow just occur, return. cur frm:%llu underflow frm:%llu\n",
				dpu_crtc_state->frame_no, dpu_crtc->underflow_frame_no);
		return true;
	}

	hw_intr = idle_ctx->intr_ctx->hw_intr;
	tmg_underflow = hw_intr->ops.raw_get(&hw_intr->hw, INTR_ONLINE0_FRM_TIMING_UNDERFLOW);
	if (tmg_underflow) {
		IDLE_INFO("underflow occur and not handler, return.\n");
		return true;
	}

	return false;
}

static bool check_invalid_entry(struct dpu_idle_ctx *idle_ctx)
{
	u32 diff_ms;

	diff_ms = ktime_to_ms(ktime_sub(ktime_get(), idle_ctx->curr_disp_info->trace.present_time));
	if (diff_ms < ALLOW_MIN_ENTRY_TIME_MS) {
		DPU_INFO("idle enter is so fast(%dms), return", diff_ms);
		return true;
	}

	if (check_underflow_occur(idle_ctx))
		return true;

	return false;
}

static void dpu_idle_work_handler(struct kthread_work *work)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	ktime_t start_time;
	int ret;

	if (!work) {
		IDLE_ERROR("work is null\n");
		return;
	}

	mutex_lock(&idle_ctx->idle_lock);
	if (!dpu_idle_is_enable())
		goto exit;
	disp_info = idle_ctx->curr_disp_info;

	if (!is_idle_policy_valid(idle_ctx)) {
		IDLE_DEBUG("idle policy is invalid\n");
		goto exit;
	}

	/* Avoid idle workqueue is scheduled after dpu power off */
	if (!is_dpu_powered_on()) {
		IDLE_INFO("DPU is power down\n");
		goto exit;
	}

	if (check_invalid_entry(idle_ctx))
		goto exit;

	if (!idle_ctx->active) {
		IDLE_INFO("idle has already enter\n");
		goto exit;
	}

	if (!is_allow_enter_idle() || (atomic_read(&idle_ctx->need_active) > 0)) {
		IDLE_DEBUG("new frame comes, need stop idle process\n");
		goto exit;
	}

	INIT_START_TIMING(start_time);

	WRITE_ONCE(disp_info->restore_mode, 0UL);

	ret = disp_info->ops.prepare(idle_ctx);
	if (ret)
		goto exit;
	IDLE_DEBUG("idle prepare success\n");

	ret = disp_info->ops.enter(idle_ctx);
	if (ret) {
		IDLE_ERROR("idle enter fail, exited\n");
		goto exit;
	}
	idle_ctx->active = false;
	disp_info->trace.enter_time = ktime_get();
	disp_info->trace.enter_cnt++;
	disp_info->trace.enter_frame_no =
			to_dpu_crtc_state(disp_info->crtc->state)->frame_no;

	END_TIMING_AND_PRINT_IF_EXCEEDS("idle enter", g_idle_duration_ms, start_time);
	IDLE_DEBUG("idle enter success. active:%d\n", idle_ctx->active);
exit:
	mutex_unlock(&idle_ctx->idle_lock);
}

void dpu_idle_set_idle_policy(u32 display_type, u32 idle_policy, bool is_set_normal)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;

	if (display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid display_type: %u\n", display_type);
		return;
	}
	disp_info = &idle_ctx->dsi_display_infos[display_type];

	if (!disp_info->ops.check_idle_policy) {
		IDLE_ERROR("invalid display_type: %u\n", display_type);
		return;
	}

	if (!disp_info->ops.check_idle_policy(idle_policy)) {
		IDLE_INFO("idle_policy:0x%x is invalid\n", idle_policy);
		return;
	}
	if (disp_info->idle_policy == idle_policy)
		return;

	/* Exit idle firstly before setting new idle_policy */
	dpu_idle_vote_stop(IDLE_VOTE_TYPE_IDLE_SET_POLICY);
	disp_info->idle_policy = idle_policy;
	if (is_set_normal)
		disp_info->idle_policy_normal = idle_policy;
	IDLE_INFO("idle_policy = 0x%x, idle_policy_normal = 0x%x\n",
			disp_info->idle_policy, disp_info->idle_policy_normal);
	dpu_idle_vote_restart(IDLE_VOTE_TYPE_IDLE_SET_POLICY);
}

static void dpu_idle_input_handler_event(struct input_handle *handle,
		unsigned int type, unsigned int code, int value)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc *crtc;

	if (idle_ctx->active)
		return;

	disp_info = READ_ONCE(idle_ctx->curr_disp_info);
	if (!disp_info)
		return;
	crtc = disp_info->crtc;

	commit_ctx = &idle_ctx->dpu_kms->virt_pipeline[drm_crtc_index(crtc)].commit_ctx;
	kthread_queue_work(&commit_ctx->pipe_worker, &disp_info->early_up_work);
}

static void dpu_idle_input_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static int dpu_idle_input_connect(struct input_handler *handler,
		struct input_dev *dev, const struct input_device_id *id)
{
	struct input_handle *handle;
	int ret = 0;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = handler->name;
	ret = input_register_handle(handle);
	if (ret) {
		DPU_ERROR("failed to register input handle\n");
		goto error;
	}
	ret = input_open_device(handle);
	if (ret) {
		DPU_ERROR("failed to open input device\n");
		goto error_unregister;
	}
	return 0;
error_unregister:
	input_unregister_handle(handle);
error:
	kfree(handle);
	return ret;
}

void dpu_idle_input_handler_register(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	int ret;

	if (idle_ctx->input_handler && !idle_ctx->input_handler->private) {
		idle_ctx->input_handler->private = idle_ctx;

		ret = input_register_handler(idle_ctx->input_handler);
		if (ret) {
			DPU_ERROR("input_handler_register failed, ret= %d\n", ret);
			kfree(idle_ctx->input_handler);
		}
	}
}

void dpu_idle_input_handler_unregister(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	if (idle_ctx->input_handler && idle_ctx->input_handler->private) {
		input_unregister_handler(idle_ctx->input_handler);
		idle_ctx->input_handler->private = NULL;
	}
}

static const struct input_device_id g_dpu_idle_input_ids[] = {
	/* multi-touch touchscreen */
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT |
			INPUT_DEVICE_ID_MATCH_ABSBIT,
		.evbit = { BIT_MASK(EV_ABS) },
		.absbit = { [BIT_WORD(ABS_MT_POSITION_X)] =
			BIT_MASK(ABS_MT_POSITION_X) |
			BIT_MASK(ABS_MT_POSITION_Y)
		},
	},
	{ },
};

static int dpu_idle_input_handler_init(struct dpu_idle_ctx *idle_ctx)
{
	struct input_handler *input_handler = NULL;

	input_handler = kzalloc(sizeof(struct input_handler), GFP_KERNEL);
	if (!input_handler) {
		DPU_ERROR("input_handler alloc failed\n");
		return -ENOMEM;
	}
	input_handler->event = dpu_idle_input_handler_event;
	input_handler->connect = dpu_idle_input_connect;
	input_handler->disconnect = dpu_idle_input_disconnect;
	input_handler->name = "dpu_idle";
	input_handler->id_table = g_dpu_idle_input_ids;

	idle_ctx->input_handler = input_handler;

	return 0;
}

static void dpu_idle_early_up_work(struct kthread_work *work)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	atomic_inc(&idle_ctx->need_active);

	mutex_lock(&idle_ctx->idle_lock);
	dpu_idle_do_exit(idle_ctx);
	mutex_unlock(&idle_ctx->idle_lock);
}

void dpu_idle_register_irqs(struct dpu_kms *dpu_kms)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_intr_context *intr_ctx;

	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;

	idle_ctx->vsync_irq = dpu_interrupt_register(intr_ctx, "vsync",
			dpu_idle_vsync_handler, idle_ctx);
}

int dpu_idle_ctx_init(struct dpu_kms *dpu_kms)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	int ret;

	mutex_init(&idle_ctx->idle_lock);
	mutex_init(&idle_ctx->idle_disp_lock);

	idle_ctx->dpu_kms = dpu_kms;
	idle_ctx->drm_dev = dpu_kms->drm_dev;
	idle_ctx->intr_ctx = dpu_kms->virt_ctrl.intr_ctx;
	idle_ctx->power_mgr = dpu_kms->power_mgr;

	ret = dpu_idle_input_handler_init(idle_ctx);
	if (ret) {
		DPU_ERROR("input handler failed\n");
		goto exit;
	}

	idle_ctx->active = true;
	memset(idle_ctx->vote_count, 0, sizeof(idle_ctx->vote_count));

	dpu_idle_register_irqs(dpu_kms);
	IDLE_INFO("idle init success.\n");
	return 0;

exit:
	kfree(idle_ctx->input_handler);
	idle_ctx->input_handler = NULL;
	return ret;
}

void dpu_idle_ctx_deinit(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();

	mutex_destroy(&idle_ctx->idle_disp_lock);
	mutex_destroy(&idle_ctx->idle_lock);
	kfree(idle_ctx->input_handler);
	idle_ctx->input_handler = NULL;

}

