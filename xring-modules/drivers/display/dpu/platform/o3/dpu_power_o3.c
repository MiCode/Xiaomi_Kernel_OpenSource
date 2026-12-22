// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#include "dpu_smmu.h"
#include "dsi_power.h"
#include "dpu_trace.h"
#include "dpu_idle_helper.h"
#include "dsi_display.h"
#include "dp_connector.h"
#include "dp_display.h"
#include "dpu_hw_dvfs_ops.h"

#define PARTITION_2_RCH_MASK 0x3C0 // RCH6 - RCH9

struct dpu_power_state_map {
	uint32_t current_power_mode;
	uint32_t new_power_mode;
	struct dpu_power_state state;
};

struct dpu_power_state_map g_dpu_power_state_map[] = {
	/* current_power_mode           new_power_mode              dpuOn  dpuOff   dsiOn  dsiOff  panelOn panelOff */
	{DPU_POWER_MODE_ON,           DPU_POWER_MODE_DOZE,          {false,  false,  false,  false,  false,  false}},
	{DPU_POWER_MODE_ON,           DPU_POWER_MODE_OFF,           {false,  true,   false,  true,   false,  true }},
	{DPU_POWER_MODE_DOZE,         DPU_POWER_MODE_ON,            {false,  false,  false,  false,  false,  false}},
	{DPU_POWER_MODE_DOZE,         DPU_POWER_MODE_DOZE_SUSPEND,  {false,  true,   false,  true,   false,  false}},
	{DPU_POWER_MODE_DOZE,         DPU_POWER_MODE_OFF,           {false,  true,   false,  true,   false,  true }},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_ON,            {true,   false,  true,   false,  false,  false}},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_DOZE,          {true,   false,  true,   false,  false,  false}},
	{DPU_POWER_MODE_DOZE_SUSPEND, DPU_POWER_MODE_OFF,           {true,   true,   true,   true,   false,  true }},
	{DPU_POWER_MODE_OFF,          DPU_POWER_MODE_ON,            {true,   false,  true,   false,  true,   false}},
	{DPU_POWER_MODE_OFF,          DPU_POWER_MODE_DOZE,          {true,   false,  true,   false,  true,   false}},
};

static struct dpu_power_state *dpu_power_state_get(
		uint32_t current_power_mode,
		uint32_t new_power_mode)
{
	uint32_t size = ARRAY_SIZE(g_dpu_power_state_map);
	int i = 0;

	for (i = 0; i < size; i++) {
		if (g_dpu_power_state_map[i].current_power_mode == current_power_mode &&
			g_dpu_power_state_map[i].new_power_mode == new_power_mode)
			return &g_dpu_power_state_map[i].state;
	}

	return NULL;
}

static inline u32 get_power_prepare_mask(struct dpu_power_state *power_state)
{
	u32 mask = 0;

	if (power_state->dpu_need_power_on)
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1) |
				BIT(DPU_PARTITION_2) | BIT(DPU_PARTITION_3));

	return mask;
}

static inline u32 get_power_finish_mask(struct dpu_power_state *power_state)
{
	u32 mask = 0;

	if (power_state->dpu_need_power_off)
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1) |
				BIT(DPU_PARTITION_2) | BIT(DPU_PARTITION_3));

	return mask;
}

static inline u32 get_power_prepare_mask_frame_ctrl(struct dpu_power_state *power_state,
		struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct drm_crtc_state *old_state = param->old_state;
	u32 new_rch_mask, old_rch_mask;
	struct dpu_crtc *dpu_crtc;
	u32 mask = 0;

	new_rch_mask = _get_rch_mask(param, pipeline->dpu_kms, true);
	old_rch_mask = to_dpu_crtc_state(old_state)->rch_mask;
	dpu_crtc = to_dpu_crtc(param->crtc);

	if (pipeline->is_offline) {
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1) |
				BIT(DPU_PARTITION_2) | BIT(DPU_PARTITION_3));
		return mask;
	}

	if (power_state->dpu_need_power_on) {
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1));

		if (dpu_crtc->hw_mixer && dpu_crtc->hw_mixer->hw.blk_id >= MIXER_HW_1)
			mask |= BIT(DPU_PARTITION_3);
	}

	if (!(old_rch_mask & PARTITION_2_RCH_MASK) &&
			(new_rch_mask & PARTITION_2_RCH_MASK))
		mask |= BIT(DPU_PARTITION_2);

	return mask;
}

static inline u32 get_power_finish_mask_frame_ctrl(struct dpu_power_state *power_state,
		struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	u32 new_rch_mask, old_rch_mask;
	struct dpu_crtc *dpu_crtc;
	u32 mask = 0;

	new_rch_mask = to_dpu_crtc_state(new_state)->rch_mask;
	old_rch_mask = to_dpu_crtc_state(old_state)->rch_mask;
	dpu_crtc = to_dpu_crtc(param->crtc);

	if (pipeline->is_offline) {
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1) |
				BIT(DPU_PARTITION_2) | BIT(DPU_PARTITION_3));
		return mask;
	}

	if (power_state->dpu_need_power_off) {
		mask |= (BIT(DPU_PARTITION_0) | BIT(DPU_PARTITION_1));

		if (dpu_crtc->hw_mixer && dpu_crtc->hw_mixer->hw.blk_id >= MIXER_HW_1)
			mask |= BIT(DPU_PARTITION_3);
	}

	if ((old_rch_mask & PARTITION_2_RCH_MASK) &&
			!(new_rch_mask & PARTITION_2_RCH_MASK))
		mask |= BIT(DPU_PARTITION_2);

	return mask;
}

static void dpu_power_pwup_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_power_mgr *power_mgr;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_power_ctrl *power_ctrl = handler->data;
	struct drm_crtc *crtc;

	crtc = intr_pipe->crtc;
	if (!crtc) {
		DPU_ISR_DEBUG("crtc is null\n");
		return;
	}

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	power_mgr = dpu_drm_dev->dpu_kms->power_mgr;

	kthread_queue_work(&power_mgr->power_worker, &power_ctrl->power_up_work);
}

static void dpu_power_pwdn_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_power_mgr *power_mgr;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_power_ctrl *power_ctrl = handler->data;
	struct drm_crtc *crtc;

	crtc = intr_pipe->crtc;
	if (!crtc) {
		DPU_ISR_DEBUG("crtc is null\n");
		return;
	}

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	power_mgr = dpu_drm_dev->dpu_kms->power_mgr;

	kthread_queue_work(&power_mgr->power_worker, &power_ctrl->power_down_work);
}

static int dpu_power_frame_ctrl_int_enable(struct dpu_intr_context *intr_ctx,
		struct dpu_power_ctrl *power_ctrl)
{
	if (!power_ctrl->pwup_irq) {
		power_ctrl->pwup_irq = dpu_interrupt_register(intr_ctx,
				"frm_timing_part_pwup_trig",
				dpu_power_pwup_irq_handler, power_ctrl);
		if (!power_ctrl->pwup_irq) {
			PERF_ERROR("failed to register power up irq\n");
			return -EINVAL;
		}
	}

	if (!power_ctrl->pwdn_irq) {
		power_ctrl->pwdn_irq = dpu_interrupt_register(intr_ctx,
				"frm_timing_part_pwdn_trig",
				dpu_power_pwdn_irq_handler, power_ctrl);
		if (!power_ctrl->pwdn_irq) {
			PERF_ERROR("failed to register power down irq\n");
			return -EINVAL;
		}
	}

	dpu_interrupt_enable(power_ctrl->pwup_irq, DPU_INTR_ONLINE0);
	dpu_interrupt_enable(power_ctrl->pwdn_irq, DPU_INTR_ONLINE0);
	return 0;
}

static void dpu_power_frame_ctrl_int_disable(struct dpu_intr_context *intr_ctx,
		struct dpu_power_ctrl *power_ctrl)
{
	dpu_interrupt_disable(power_ctrl->pwup_irq);
	dpu_interrupt_disable(power_ctrl->pwdn_irq);
}

static void dpu_power_frame_ctrl_power_off_cb(u32 part_id, void *data)
{
	struct dpu_power_ctrl *power_ctrl = data;

	if (!power_ctrl) {
		POWER_ERROR("invalid cb data\n");
		return;
	}

	atomic_set(&power_ctrl->need_restore, 1);
}

static void dpu_power_frame_ctrl_enable(struct dpu_power_ctrl *power_ctrl)
{
	struct dpu_drm_device *dpu_drm_dev = to_dpu_drm_dev(power_ctrl->crtc->dev);
	struct dpu_virt_ctrl *virt_ctrl;
	int ret;

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_POWER_FRAME, false);

	virt_ctrl = &dpu_drm_dev->dpu_kms->virt_ctrl;
	if (power_ctrl->frame_ctrl_enabled == true)
		DPU_WARN("why already enabled\n");

	mutex_lock(&power_ctrl->lock);

	atomic_set(&power_ctrl->power_up_timeout, 0);
	ret = dpu_power_register_power_off_cb(DPU_PARTITION_1, power_ctrl,
			dpu_power_frame_ctrl_power_off_cb);
	if (!ret) {
		ret = dpu_power_frame_ctrl_int_enable(virt_ctrl->intr_ctx, power_ctrl);
		if (!ret)
			power_ctrl->frame_ctrl_enabled = true;
	}
	mutex_unlock(&power_ctrl->lock);
}

static void dpu_power_frame_ctrl_disable(struct dpu_power_ctrl *power_ctrl)
{
	struct dpu_drm_device *dpu_drm_dev = to_dpu_drm_dev(power_ctrl->crtc->dev);
	struct dpu_power_client *client;
	struct dpu_virt_ctrl *virt_ctrl;
	struct dpu_power_mgr *power_mgr;
	u32 need_restore_mask;

	if (!power_ctrl->frame_ctrl_enabled)
		DPU_WARN("why frame power ctrl is already disabled\n");

	virt_ctrl = &dpu_drm_dev->dpu_kms->virt_ctrl;
	client = power_ctrl->client;
	power_mgr = dpu_drm_dev->dpu_kms->power_mgr;

	mutex_lock(&power_ctrl->lock);
	dpu_power_frame_ctrl_int_disable(virt_ctrl->intr_ctx, power_ctrl);
	need_restore_mask =
			power_ctrl->desired_power_mask & ~power_ctrl->actual_power_mask;
	if (need_restore_mask)
		client->ops->enable(client, need_restore_mask);
	POWER_DEBUG("need_restore_mask is 0x%x\n", need_restore_mask);
	power_ctrl->frame_ctrl_enabled = false;
	power_ctrl->actual_power_mask |= need_restore_mask;

	dpu_power_unregister_power_off_cb(DPU_PARTITION_1, dpu_power_frame_ctrl_power_off_cb);
	mutex_unlock(&power_ctrl->lock);

	kthread_flush_worker(&power_mgr->power_worker);

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_POWER_FRAME, true);
}

static bool need_enable_frame_power_ctrl(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dpu_crtc_state *cstate;
	u32 new_frame_rate;

	cstate = to_dpu_crtc_state(new_state);
	new_frame_rate = drm_mode_vrefresh(&new_state->mode);

	if (power_ctrl->frame_ctrl_enabled)
		return false;

	if (!new_state->active)
		return false;

	if (cstate->keep_power_on)
		return false;

	if (power_ctrl->frame_power_max_refresh_rate < new_frame_rate)
		return false;

	POWER_DEBUG("need enable: refresh_rate %d\n", new_frame_rate);
	return true;
}

static bool need_disable_frame_power_ctrl(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state)
{
	struct dpu_crtc_state *cstate;
	u32 new_frame_rate;

	cstate = to_dpu_crtc_state(new_state);
	new_frame_rate = drm_mode_vrefresh(&new_state->mode);

	if (!power_ctrl->frame_ctrl_enabled)
		return false;

	if (need_disable_crtc(new_state)) {
		POWER_DEBUG("need disable: display off\n");
		return true;
	}

	if (cstate->keep_power_on) {
		POWER_DEBUG("need disable: keep power on\n");
		return true;
	}

	if (power_ctrl->frame_power_max_refresh_rate < new_frame_rate) {
		POWER_DEBUG("need disable: refresh_rate %d\n", new_frame_rate);
		return true;
	}

	/* currently, the implementation synchronizes power control and display commit.
	 * if power control and display commit were controlled asynchronously, heavy
	 * system load could cause the sense ctrl to hang, leading to frame drops.
	 */
	return true;
}

static void dpu_power_prepare_for_frame_ctrl(struct dpu_power_ctrl *power_ctrl,
		struct dpu_kms_module_param *param,
		u32 mask)
{
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc *crtc = param->crtc;

	if (need_disable_frame_power_ctrl(power_ctrl, old_state, new_state))
		dpu_power_frame_ctrl_disable(power_ctrl);

	dpu_power_enable_for_crtc(crtc, mask, PRESENT_POWER_REQUEST);
}

static void dpu_power_finish_for_frame_ctrl(struct dpu_power_ctrl *power_ctrl,
		struct dpu_kms_module_param *param,
		u32 mask)
{
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc *crtc = param->crtc;

	if (need_enable_frame_power_ctrl(power_ctrl, old_state, new_state))
		dpu_power_frame_ctrl_enable(power_ctrl);

	dpu_power_disable_for_crtc(crtc, mask, PRESENT_POWER_REQUEST);
}

static void dpu_power_prepare_for_crtc(struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct dpu_kms_module_param *param)
{
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_kms *dpu_kms;
	u32 mask = 0;
	u32 index;

	index = drm_crtc_index(crtc);
	dpu_kms = power_mgr->dpu_kms;
	virt_pipe = &dpu_kms->virt_pipeline[index];
	power_ctrl = &virt_pipe->power_ctrl;

	if (new_state->mode_changed)
		power_ctrl->current_refresh_rate = drm_mode_vrefresh(&new_state->mode);

	if (is_dpu_lp_enabled(DPU_LP_FRAME_POWER_CTRL_ENABLE))
		mask = get_power_prepare_mask_frame_ctrl(power_state, param);
	else
		mask = get_power_prepare_mask(power_state);

	if ((power_ctrl->lowpower_ctrl & DPU_LP_FRAME_POWER_CTRL_ENABLE) &&
			(is_dpu_lp_enabled(DPU_LP_FRAME_POWER_CTRL_ENABLE)))
		dpu_power_prepare_for_frame_ctrl(power_ctrl, param, mask);
	else
		dpu_power_prepare_for_crtc_common(power_ctrl, crtc, old_state, new_state, mask);
}

static void dpu_power_finish_for_crtc(struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct dpu_kms_module_param *param)
{
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_crtc *dpu_crtc = to_dpu_crtc(crtc);
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_kms *dpu_kms;
	u32 mask = 0;
	u32 index;

	index = drm_crtc_index(crtc);
	dpu_kms = power_mgr->dpu_kms;
	virt_pipe = &dpu_kms->virt_pipeline[index];
	power_ctrl = &virt_pipe->power_ctrl;

	if (is_dpu_lp_enabled(DPU_LP_FRAME_POWER_CTRL_ENABLE))
		mask = get_power_finish_mask_frame_ctrl(power_state, param);
	else
		mask = get_power_finish_mask(power_state);

	if (mask)
		flush_workqueue(dpu_crtc->event_wq);

	if ((power_ctrl->lowpower_ctrl & DPU_LP_FRAME_POWER_CTRL_ENABLE) &&
			is_dpu_lp_enabled(DPU_LP_FRAME_POWER_CTRL_ENABLE))
		dpu_power_finish_for_frame_ctrl(power_ctrl, param, mask);
	else
		dpu_power_finish_for_crtc_common(power_ctrl, crtc, old_state, new_state, mask);
}

static void do_dpu_power_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_power_state *power_state;
	u32 index;

	index = drm_crtc_index(crtc);
	power_state = &dpu_kms->virt_pipeline[index].power_state;

	/* HW Constraint:
	 * dpu power up needs to be ealier than dsi.
	 */
	dpu_power_prepare_for_crtc(dpu_kms->power_mgr, power_state, param);
	dpu_power_prepare_for_connector(dpu_kms->power_mgr, power_state, old_state, new_state);
}

static void do_dpu_power_finish(struct dpu_kms_module_param *param)
{
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_power_state *power_state;
	u32 index;

	index = drm_crtc_index(crtc);
	power_state = &dpu_kms->virt_pipeline[index].power_state;

	dpu_power_finish_for_crtc(dpu_kms->power_mgr, power_state, param);

	dpu_power_finish_for_connector(dpu_kms->power_mgr, power_state, old_state, new_state);
}

static void _do_dpu_power_init(struct dpu_core_perf *core_perf,
		struct dpu_power_ctrl_info *ctrl_info, u32 part_id)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameters\n");
		return;
	}

	dpu_core_perf_hw_init(core_perf, ctrl_info, part_id);
	dpu_smmu_hw_init(part_id);

	if (part_id == DPU_PARTITION_0)
		check_dpu_sys_top_hw_version("smmu", true);
}

static void _do_dpu_power_early_deinit(struct dpu_core_perf *core_perf, u32 part_id)
{
	/* disable auto cg */
	core_perf->auto_cg_status &= ~BIT(part_id);
	dpu_hw_auto_cg_reset(part_id);

	dpu_smmu_hw_deinit(part_id);
}

static void _do_dpu_power_enable(struct dpu_power_mgr *mgr, u32 part_id)
{
	struct dpu_core_perf *core_perf;
	struct drm_connector *drm_conn;
	struct dsi_connector *dsi_conn;
	struct dsi_display_info *dsi_info;
	int ret;

	core_perf = mgr->dpu_kms->core_perf;
	drm_conn = dsi_primary_connector_get(mgr->drm_dev);
	dsi_conn = to_dsi_connector(drm_conn);
	dsi_info = &dsi_conn->display->display_info;

	if (part_id == DPU_PARTITION_0) {
		ret = regulator_enable(mgr->media1);
		if (ret) {
			POWER_ERROR("failed to power on media1\n");
			return;
		}

		if (mgr->power_count[part_id] == 0) {
			dsi_set_ipi_mux_backup(DSI_IPI_BACKUP_DUAL_PORT);
			dpu_hw_sel_clk_dpu2_dsi_ipi1(dsi_info->is_dual_port);
			dpu_core_perf_clk_init(core_perf);
		}
	}

	ret = regulator_enable(mgr->dpu_partitions[part_id]);
	if (ret) {
		POWER_ERROR("failed to power on dpu partition_%u: %d\n",
				part_id, ret);
		return;
	}
}

static void _do_dpu_power_disable(struct dpu_power_mgr *mgr, u32 part_id)
{
	struct dpu_core_perf *core_perf;

	core_perf = mgr->dpu_kms->core_perf;

	regulator_disable(mgr->dpu_partitions[part_id]);

	if (part_id == DPU_PARTITION_0) {
		if (mgr->power_count[part_id] == 0)
			dpu_core_perf_clk_deinit(core_perf);

		regulator_disable(mgr->media1);
	}
}

static void _do_dpu_power_late_deinit(struct dpu_power_mgr *mgr, u32 part_id)
{
	struct dpu_core_perf *core_perf;
	struct dpu_power_off_cb_node *node;

	core_perf = mgr->dpu_kms->core_perf;

	if (!mgr->power_count[part_id]) {
		dpu_core_perf_hw_deinit(core_perf, part_id);
		mutex_lock(&mgr->cb_lock);
		list_for_each_entry(node, &mgr->power_off_cb_list[part_id], list) {
			node->cb(part_id, node->data);
		}
		mutex_unlock(&mgr->cb_lock);
	}
}

static void do_dpu_power_get(struct dpu_power_mgr *mgr,
		struct dpu_power_ctrl_info *ctrl_info, u32 part_id)
{
	struct dpu_core_perf *core_perf;

	core_perf = mgr->dpu_kms->core_perf;

	POWER_DEBUG("part %d, count %d\n", part_id,
			mgr->power_count[part_id]);

	mutex_lock(&mgr->lock);
	dpu_core_perf_top_cg_disable();
	_do_dpu_power_enable(mgr, part_id);
	if (!mgr->power_count[part_id]++)
		_do_dpu_power_init(core_perf, ctrl_info, part_id);
	dpu_core_perf_top_cg_enable();
	mutex_unlock(&mgr->lock);
}

static void do_dpu_power_put(struct dpu_power_mgr *mgr, u32 part_id)
{
	struct dpu_core_perf *core_perf;

	core_perf = mgr->dpu_kms->core_perf;

	POWER_DEBUG("part %d, count %d\n", part_id,
			mgr->power_count[part_id]);

	if (WARN_ON(!mgr->power_count[part_id]))
		return;

	mutex_lock(&mgr->lock);
	dpu_core_perf_top_cg_disable();
	if (!--mgr->power_count[part_id])
		_do_dpu_power_early_deinit(core_perf, part_id);
	_do_dpu_power_disable(mgr, part_id);
	_do_dpu_power_late_deinit(mgr, part_id);
	dpu_core_perf_top_cg_enable();
	mutex_unlock(&mgr->lock);
}

static void do_dpu_power_exception_recovery(struct dpu_power_ctrl *power_ctrl)
{
	POWER_INFO("do power exception recovery\n");
}

#define CFG_DONE_MISYNC_AOD_SUSPEND_TIMEOUT_MS (1300)

static void do_dpu_power_prepare_for_aod(struct dpu_kms_module_param *param)
{
	struct dsi_connector_state *dsi_conn_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_crtc_state *old_state = param->old_state;
	struct drm_crtc_state *crtc_state;
	struct dsi_panel *panel;
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	u32 current_power_mode, new_power_mode;
	u32 mask;

	crtc_state = new_state->connector_mask ? new_state : old_state;
	for_each_connector_per_crtc(connector, crtc_state, mask) {
		if (connector->connector_type != DRM_MODE_CONNECTOR_DSI)
			continue;

		dsi_conn_state = to_dsi_connector_state(connector->state);
		if (!dsi_conn_state->pm_changed)
			return;

		dsi_connector = to_dsi_connector(connector);
		current_power_mode = dsi_connector->current_power_mode;
		new_power_mode = dsi_conn_state->power_mode;

		if (current_power_mode != DPU_POWER_MODE_DOZE &&
				new_power_mode != DPU_POWER_MODE_DOZE)
			return;

		panel = dsi_connector->display ?
			dsi_connector->display->panel : NULL;
		if (panel && panel->panel_info.current_mode &&
				panel->panel_info.current_mode->mi_sync_en) {
			DPU_DEBUG("[CRTC:%d] aod suspend with misync, extend cfg_done timeout to %dms\n",
					new_state->crtc->base.id,
					CFG_DONE_MISYNC_AOD_SUSPEND_TIMEOUT_MS);
			pipeline->frame_duration_ms =
				CFG_DONE_MISYNC_AOD_SUSPEND_TIMEOUT_MS;
		}
	}
}

static struct dpu_power_platform_ops default_power_platform_ops = {
	.prepare_for_aod = do_dpu_power_prepare_for_aod,
	.prepare = do_dpu_power_prepare,
	.finish = do_dpu_power_finish,
	.get = do_dpu_power_get,
	.put = do_dpu_power_put,
	.exception_recovery = do_dpu_power_exception_recovery,
	.power_state_get = dpu_power_state_get,
};

int dpu_power_platform_ops_init(struct dpu_power_mgr *mgr)
{
	if (!mgr) {
		POWER_ERROR("invalid parameters: %pK\n", mgr);
		return -EINVAL;
	}

	mgr->platform_ops = &default_power_platform_ops;

	return 0;
}

void dpu_power_platform_ops_deinit(struct dpu_power_mgr *mgr)
{
	if (!mgr) {
		POWER_ERROR("invalid parameters: %pK\n", mgr);
		return;
	}

	mgr->platform_ops = NULL;
}
