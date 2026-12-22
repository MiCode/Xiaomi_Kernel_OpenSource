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

#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/export.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <soc/xring/xr-clk-provider.h>
#include "dpu_core_perf.h"
#include "dpu_hw_dvfs.h"
#include "dpu_res_mgr.h"
#include "dpu_intr_core.h"
#include "dsi_encoder.h"
#include "dpu_trace.h"

static struct dpu_hw_dvfs_mgr *g_dvfs_mgr;

/*
 * Return the single supporter crtc in crtc_slot[] when supporter_cnt == 1.
 * Caller must hold dvfs_mutex.
 */
static struct drm_crtc *_find_single_supporter_crtc(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	int i;

	for (i = 0; i < MAX_CRTC_COUNT; i++) {
		if (dvfs_mgr->crtc_slot[i])
			return dvfs_mgr->crtc_slot[i];
	}

	return NULL;
}

int dpu_hw_dvfs_vote(bool enable)
{
	struct dpu_hw_dvfs_mgr *hw_dvfs_mgr = g_dvfs_mgr;
	struct task_struct *task;

	if (!hw_dvfs_mgr) {
		PERF_ERROR("hw dvfs mgr uninitialized\n");
		return -EINVAL;
	}

	task = get_current();

	PERF_DEBUG("%s vote hw_dvfs %d\n", task->comm, enable);

	if (enable)
		dpu_hw_dvfs_enable(hw_dvfs_mgr);
	else
		dpu_hw_dvfs_disable(hw_dvfs_mgr);

	return 0;
}
EXPORT_SYMBOL_GPL(dpu_hw_dvfs_vote);

static void _do_dpu_hw_dvfs_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->enable)
		dvfs_mgr->platform_ops->enable(dvfs_mgr);
}

static void _do_dpu_hw_dvfs_disable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->disable)
		dvfs_mgr->platform_ops->disable(dvfs_mgr);
}

static void dpu_hw_dvfs_intr_register(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->intr_register)
		dvfs_mgr->platform_ops->intr_register(dvfs_mgr);
}

static void dpu_hw_dvfs_intr_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr, bool enable)
{
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->intr_enable)
		dvfs_mgr->platform_ops->intr_enable(dvfs_mgr, enable);
}

/*
 * Evaluate whether hw dvfs should be running and drive the hardware to the
 * desired state. Idempotent; only drives the hardware when the effective
 * state differs from the current status.
 *
 * HW DVFS hardware is allowed to run only when:
 * should_open <=> supporter_cnt == 1            (single-display hw constraint)
 *              && vote_counter == supporter_cnt  (no non-supporter veto)
 *              && curr_profile is valid
 *
 * Caller must hold dvfs_mutex.
 */
static void _recompute_hw_dvfs_state(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	struct dpu_core_perf *core_perf = dvfs_mgr->dpu_kms->core_perf;
	bool should_open;

	should_open = (dvfs_mgr->vote_counter == 1) &&
			(dvfs_mgr->supporter_cnt == 1) &&
			(core_perf->curr_profile != DPU_CORE_PERF_INVALID_PROFILE_ID);

	if (should_open && dvfs_mgr->status != DPU_HW_DVFS_ENABLED) {
		dvfs_mgr->owner_crtc = _find_single_supporter_crtc(dvfs_mgr);
		if (!dvfs_mgr->owner_crtc) {
			PERF_ERROR("no supporter crtc while cnt==1\n");
			return;
		}

		PERF_DEBUG("enable hw dvfs, owner crtc idx=%d\n",
				drm_crtc_index(dvfs_mgr->owner_crtc));
		DPU_ATRACE_NAME("hw dvfs enable");
		dpu_core_perf_clk_active();
		dpu_hw_dvfs_intr_enable(dvfs_mgr, true);
		_do_dpu_hw_dvfs_enable(dvfs_mgr);
		dpu_core_perf_clk_deactive();
		dvfs_mgr->status = DPU_HW_DVFS_ENABLED;
	} else if (!should_open && dvfs_mgr->status == DPU_HW_DVFS_ENABLED) {
		PERF_DEBUG("disable hw dvfs\n");
		DPU_ATRACE_NAME("hw dvfs disable");
		dpu_core_perf_clk_active();
		dpu_hw_dvfs_intr_enable(dvfs_mgr, false);
		_do_dpu_hw_dvfs_disable(dvfs_mgr);
		dpu_core_perf_clk_deactive();
		dvfs_mgr->status = DPU_HW_DVFS_DISABLED;
	}
}

void dpu_hw_dvfs_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (!dvfs_mgr) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_HW_DVFS_ENABLE))
		return;

	mutex_lock(&dvfs_mgr->dvfs_mutex);
	dvfs_mgr->vote_counter++;
	PERF_DEBUG("vote_counter %d\n", dvfs_mgr->vote_counter);
	_recompute_hw_dvfs_state(dvfs_mgr);
	mutex_unlock(&dvfs_mgr->dvfs_mutex);
}

void dpu_hw_dvfs_disable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (!dvfs_mgr) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_HW_DVFS_ENABLE))
		return;

	mutex_lock(&dvfs_mgr->dvfs_mutex);
	dvfs_mgr->vote_counter--;
	PERF_DEBUG("vote_counter %d\n", dvfs_mgr->vote_counter);
	_recompute_hw_dvfs_state(dvfs_mgr);
	mutex_unlock(&dvfs_mgr->dvfs_mutex);
}

void dpu_hw_dvfs_supporter_register(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct drm_crtc *crtc)
{
	int idx;

	if (!dvfs_mgr || !crtc)
		return;

	idx = drm_crtc_index(crtc);
	if (idx < 0 || idx >= MAX_CRTC_COUNT) {
		PERF_ERROR("invalid crtc index %d\n", idx);
		return;
	}

	mutex_lock(&dvfs_mgr->dvfs_mutex);
	if (!dvfs_mgr->crtc_slot[idx]) {
		dvfs_mgr->crtc_slot[idx] = crtc;
		dvfs_mgr->supporter_cnt++;
	}
	PERF_DEBUG("supporter register idx=%d cnt=%d\n", idx, dvfs_mgr->supporter_cnt);
	_recompute_hw_dvfs_state(dvfs_mgr);
	mutex_unlock(&dvfs_mgr->dvfs_mutex);
}

void dpu_hw_dvfs_supporter_unregister(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct drm_crtc *crtc)
{
	int idx;

	if (!dvfs_mgr || !crtc)
		return;

	idx = drm_crtc_index(crtc);
	if (idx < 0 || idx >= MAX_CRTC_COUNT) {
		PERF_ERROR("invalid crtc index %d\n", idx);
		return;
	}

	mutex_lock(&dvfs_mgr->dvfs_mutex);
	if (dvfs_mgr->crtc_slot[idx] == crtc) {
		dvfs_mgr->crtc_slot[idx] = NULL;
		dvfs_mgr->supporter_cnt--;
	}
	if (dvfs_mgr->owner_crtc == crtc)
		dvfs_mgr->owner_crtc = NULL;
	PERF_DEBUG("supporter unregister idx=%d cnt=%d\n", idx, dvfs_mgr->supporter_cnt);
	_recompute_hw_dvfs_state(dvfs_mgr);
	mutex_unlock(&dvfs_mgr->dvfs_mutex);
}

void dpu_hw_dvfs_reenable_if_needed(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (!dvfs_mgr)
		return;

	kthread_cancel_work_sync(&dvfs_mgr->hw_dvfs_work);

	if (!dvfs_mgr->reenable_on_finish)
		return;

	dvfs_mgr->reenable_on_finish = false;
	dpu_hw_dvfs_enable(dvfs_mgr);
}

int dpu_hw_dvfs_base_profile_update(struct dpu_hw_dvfs_mgr *dvfs_mgr, u32 profile_id)
{
	if (!dvfs_mgr) {
		PERF_ERROR("dvfs_mgr is NULL\n");
		return -EINVAL;
	}

	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->base_profile_update)
		return dvfs_mgr->platform_ops->base_profile_update(profile_id);

	return -EINVAL;
}

void dpu_hw_dvfs_idle_profile_update(struct dpu_hw_dvfs_mgr *dvfs_mgr, u32 profile_id)
{
	if (!dvfs_mgr) {
		PERF_ERROR("dvfs_mgr is NULL\n");
		return;
	}

	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->idle_profile_update)
		dvfs_mgr->platform_ops->idle_profile_update(profile_id);
}

void dpu_hw_dvfs_mgr_clk_init(struct dpu_hw_dvfs_mgr *dvfs_mgr, int profile)
{
	if (!dvfs_mgr) {
		PERF_ERROR("dvfs_mgr is NULL\n");
		return;
	}

	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->init)
		dvfs_mgr->platform_ops->init(profile);
}

void dpu_hw_dvfs_mgr_clk_deinit(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (!dvfs_mgr) {
		PERF_ERROR("dvfs_mgr is NULL\n");
		return;
	}

	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->deinit)
		dvfs_mgr->platform_ops->deinit();
}

int dpu_hw_dvfs_mgr_init(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct dpu_kms *dpu_kms)
{
	int ret;

	if (!dvfs_mgr) {
		PERF_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	dvfs_mgr->dpu_kms = dpu_kms;
	dvfs_mgr->status = DPU_HW_DVFS_DISABLED;
	dvfs_mgr->owner_crtc = NULL;
	dvfs_mgr->reenable_on_finish = false;
	dvfs_mgr->vote_counter = 0;
	dvfs_mgr->supporter_cnt = 0;
	memset(dvfs_mgr->crtc_slot, 0, sizeof(dvfs_mgr->crtc_slot));

	ret = dpu_hw_dvfs_platform_ops_init(dvfs_mgr);
	if (ret) {
		PERF_ERROR("failed to init dvfs platform ops\n");
		goto err;
	}

	mutex_init(&dvfs_mgr->dvfs_mutex);

	dpu_hw_dvfs_intr_register(dvfs_mgr);

	g_dvfs_mgr = dvfs_mgr;

	return 0;

err:
	mutex_destroy(&dvfs_mgr->dvfs_mutex);
	return ret;
}

void dpu_hw_dvfs_mgr_deinit(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	if (!dvfs_mgr)
		return;

	g_dvfs_mgr = NULL;

	kthread_cancel_work_sync(&dvfs_mgr->hw_dvfs_work);

	dpu_hw_dvfs_platform_ops_deinit(dvfs_mgr);

	mutex_destroy(&dvfs_mgr->dvfs_mutex);
}
