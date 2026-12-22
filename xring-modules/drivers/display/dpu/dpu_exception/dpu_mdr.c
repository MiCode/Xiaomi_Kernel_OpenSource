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

#include <linux/device.h>
#include <linux/jiffies.h>
#include <drm/drm_device.h>

#include "dpu_log.h"
#include "dpu_mdr.h"
#include "dpu_exception_dump.h"
#include "dpu_cpu_cfg_dump.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_power_mgr.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_noc_ub_dump.h"
#include "dpu_drv.h"

#include <soc/xring/xr_noc.h>
#include <soc/xring/xr_huf.h>

#define NOC_EXC_THRESHOLD 10
#define NOC_EXC_WINDOW_NS 1000000000ULL /* 1s */

struct noc_exception_tracker {
	u64 timestamps[NOC_EXC_THRESHOLD];
	u64 last_frame_no;
	u32 next_idx;
	u32 count;
};

struct noc_dump_ctx {
	struct device *dev;
	u64 frame_no[MAX_PIPELINE_COUNT];
	u64 ts_top;
	u64 tlb_pa[DPU_MMU_NOC_DUMP_MASTER_NUM];
	struct kthread_work work[MAX_PIPELINE_COUNT];

	struct noc_exception_tracker exc_tracker[MAX_PIPELINE_COUNT];
};

static struct noc_dump_ctx g_noc_dump_ctx;

#if IS_ENABLED(CONFIG_XRING_NOC_CB) || IS_ENABLED(CONFIG_XRING_UB)

static void dpu_noc_dump_per_pipe(int pipe_idx)
{
	struct drm_device *drm_dev;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc *crtc;
	struct dpu_crtc_state *dpu_crtc_state;

	drm_dev = dev_get_drvdata(g_noc_dump_ctx.dev);
	if (!drm_dev) {
		DPU_ERROR("drm_dev is null\n");
		return;
	}
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	if (!dpu_kms || !dpu_kms->virt_pipeline) {
		DPU_ERROR("dpu_kms or virt_pipeline is null\n");
		return;
	}

	pipeline = &dpu_kms->virt_pipeline[pipe_idx];
	crtc = pipeline->crtc;
	if (!crtc || !crtc->state) {
		DPU_INFO("pipe %d: crtc or crtc->state is null, skip\n", pipe_idx);
		return;
	}

	commit_ctx = &pipeline->commit_ctx;
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);

	mutex_lock(&commit_ctx->commit_lock);

	dpu_cpu_cfg_dump_to_file(pipeline, dpu_crtc_state, NOC_DUMP);
	dpu_cmdlist_frame_dump_to_file(pipeline->cmdlist_frame_id,
			dpu_crtc_state->frame_no,
			(unsigned int)pipeline->index, NOC_DUMP);
	dpu_cmdlist_frame_dump_to_file(pipeline->actived_cmdlist_frame_id,
			dpu_crtc_state->frame_no - 1,
			(unsigned int)pipeline->index, NOC_DUMP);

	mutex_unlock(&commit_ctx->commit_lock);

	DPU_INFO("pipe %d: noc dump done, frame_no=%llu\n", pipe_idx, g_noc_dump_ctx.frame_no[pipe_idx]);
}

static void dpu_noc_dump_global(void)
{
	int i;

	/* global dumps first: iova_domain and bill */
	for (i = 0; i < DPU_MMU_NOC_DUMP_MASTER_NUM; i++)
		dksm_iommu_tlb_buffer_check_and_repair((dma_addr_t)g_noc_dump_ctx.tlb_pa[i]);

	dpu_mem_bill_dump_to_file(g_noc_dump_ctx.frame_no[0],
				  g_noc_dump_ctx.ts_top);

	dpu_log_write_to_file();
}

static void dpu_noc_dump_work_handler(struct kthread_work *work)
{
	int pipe_idx = work - g_noc_dump_ctx.work;

	if (pipe_idx == 0)
		dpu_noc_dump_global();

	dpu_noc_dump_per_pipe(pipe_idx);
}

/*
 * Check whether the exception frequency of the given pipe reaches
 * the trigger condition.
 * Rule: NOC_EXC_THRESHOLD (10) exceptions within NOC_EXC_WINDOW_NS (1s).
 * Return true if BUG should be triggered.
 */
static bool dpu_noc_check_exception_frequency(int pipe_idx)
{
	struct noc_exception_tracker *tracker;
	u64 now, oldest, cur_frame;

	if (pipe_idx < 0 || pipe_idx >= MAX_PIPELINE_COUNT)
		return false;

	tracker = &g_noc_dump_ctx.exc_tracker[pipe_idx];
	cur_frame = g_noc_dump_ctx.frame_no[pipe_idx];
	now = ktime_get_ns();

	/* De-duplicate: skip counting if the same frame is entered again */
	if (tracker->last_frame_no == cur_frame)
		return false;
	tracker->last_frame_no = cur_frame;

	/*
	 * Write into the ring buffer:
	 *   Before write, next_idx points to the oldest slot (to be overwritten).
	 *   After write and advance, next_idx points to the new oldest slot.
	 */
	tracker->timestamps[tracker->next_idx] = now;
	tracker->next_idx = (tracker->next_idx + 1) % NOC_EXC_THRESHOLD;

	if (tracker->count < NOC_EXC_THRESHOLD) {
		tracker->count++;
		return false;  /* Not enough samples yet */
	}

	/* Buffer full: next_idx now points to the oldest timestamp */
	oldest = tracker->timestamps[tracker->next_idx];

	if ((now - oldest) <= NOC_EXC_WINDOW_NS) {
		DPU_ERROR("pipe %d: %u exceptions in %llu ns (<=%llu ns), "
			  "frame_no=%llu, trigger BUG!\n",
			  pipe_idx, NOC_EXC_THRESHOLD,
			  (now - oldest), NOC_EXC_WINDOW_NS, cur_frame);
		return true;
	}

	return false;
}

static void dpu_noc_dump_schedule_work(void)
{
	struct drm_device *drm_dev;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;
	struct dpu_virt_pipeline *pipeline;
	int i;

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		if (dpu_noc_check_exception_frequency(i))
			BUG();
	}

	if (!g_noc_dump_ctx.dev) {
		DPU_ERROR("noc dev is null\n");
		return;
	}
	drm_dev = dev_get_drvdata(g_noc_dump_ctx.dev);
	if (!drm_dev) {
		DPU_ERROR("drm_dev is null\n");
		return;
	}
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	if (!dpu_kms || !dpu_kms->virt_pipeline) {
		DPU_ERROR("dpu_kms or virt_pipeline is null\n");
		return;
	}

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		pipeline = &dpu_kms->virt_pipeline[i];
		kthread_queue_work(&pipeline->commit_ctx.pipe_worker,
				   &g_noc_dump_ctx.work[i]);
	}
}

static void dpu_noc_dump_capture_frames(struct dpu_kms *dpu_kms)
{
	struct dpu_virt_pipeline *pipeline;
	int i;

	g_noc_dump_ctx.ts_top = ktime_get_real_ns();
	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		pipeline = &dpu_kms->virt_pipeline[i];
		g_noc_dump_ctx.frame_no[i] =
			READ_ONCE(pipeline->working_state.new_frame_num);
	}
}

static struct dpu_kms *dpu_noc_dump_get_kms(void)
{
	struct drm_device *drm_dev;
	struct dpu_drm_device *dpu_drm_dev;

	if (!g_noc_dump_ctx.dev)
		return NULL;
	drm_dev = dev_get_drvdata(g_noc_dump_ctx.dev);
	if (!drm_dev)
		return NULL;
	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	if (!dpu_drm_dev->dpu_kms || !dpu_drm_dev->dpu_kms->virt_pipeline)
		return NULL;
	return dpu_drm_dev->dpu_kms;
}

#if IS_ENABLED(CONFIG_XRING_NOC_CB)

static enum noc_bus_ops_ret dpu_noc_error_dump(void)
{
	struct dpu_kms *dpu_kms;
	unsigned long flags;

	DPU_INFO("noc error dump entry\n");

	dpu_kms = dpu_noc_dump_get_kms();
	if (!dpu_kms)
		goto done;

	if (!dpu_power_in_progress_trylock(&flags))
		goto done;

	if (!is_dpu_powered_on()) {
		dpu_power_in_progress_unlock(flags);
		DPU_INFO("dpu powered off, skip register dump\n");
		goto done;
	}

	dpu_hw_noc_errlog_dump();
	dpu_noc_dump_capture_frames(dpu_kms);
	dpu_mmu_tbu_read_tlb_pa(g_noc_dump_ctx.tlb_pa);

	dpu_power_in_progress_unlock(flags);

	dpu_noc_dump_schedule_work();

done:
	return NOC_CB_BYPASS;
}

static enum noc_bus_ops_ret dpu_noc_bus_cb(void *data)
{
	return dpu_noc_error_dump();
}

static struct noc_bus_ops dpu_noc_ops = {
	.cb = dpu_noc_bus_cb,
	.data = NULL,
};
#endif

#if IS_ENABLED(CONFIG_XRING_UB)

static enum huf_bus_ops_ret dpu_ub_error_dump(void)
{
	struct dpu_kms *dpu_kms;
	unsigned long flags;

	DPU_INFO("ub error dump entry\n");

	dpu_kms = dpu_noc_dump_get_kms();
	if (!dpu_kms)
		goto done;

	if (!dpu_power_in_progress_trylock(&flags))
		goto done;

	if (!is_dpu_powered_on()) {
		dpu_power_in_progress_unlock(flags);
		DPU_INFO("dpu powered off, skip register dump\n");
		goto done;
	}

	dpu_hw_ub_errlog_dump();
	dpu_noc_dump_capture_frames(dpu_kms);
	dpu_mmu_tbu_read_tlb_pa(g_noc_dump_ctx.tlb_pa);

	dpu_power_in_progress_unlock(flags);

	dpu_noc_dump_schedule_work();

done:
	return HUF_CB_BYPASS;
}

static enum huf_bus_ops_ret dpu_huf_bus_cb(void *data)
{
	return dpu_ub_error_dump();
}

static struct huf_bus_ops dpu_huf_ops = {
	.cb = dpu_huf_bus_cb,
	.data = NULL,
};
#endif

#endif /* IS_ENABLED(CONFIG_XRING_NOC_CB) || IS_ENABLED(CONFIG_XRING_UB) */

int dpu_noc_ub_init(struct device *dev)
{
	int ret = 0;

	g_noc_dump_ctx.dev = dev;

#if IS_ENABLED(CONFIG_XRING_NOC_CB) || IS_ENABLED(CONFIG_XRING_UB)
	for (int i = 0; i < MAX_PIPELINE_COUNT; i++)
		kthread_init_work(&g_noc_dump_ctx.work[i], dpu_noc_dump_work_handler);
#endif

#if IS_ENABLED(CONFIG_XRING_NOC_CB)
	dpu_noc_ops.data = (void *)g_noc_dump_ctx.dev;
	ret = noc_bus_register_ops(NOC_DPU, &dpu_noc_ops);
	if (ret < 0)
		DPU_ERROR("register noc bus NOC_DPU failed, ret=%d\n", ret);
#endif

#if IS_ENABLED(CONFIG_XRING_UB)
	ret = huf_bus_register_ops(HUF_DISP, &dpu_huf_ops);
	if (ret < 0)
		DPU_ERROR("register huf bus HUF_DISP failed, ret=%d\n", ret);
#endif

	return ret;
}

void dpu_noc_ub_unregister(void)
{
#if IS_ENABLED(CONFIG_XRING_NOC_CB)
	noc_bus_unregister_ops(NOC_DPU);
#endif

#if IS_ENABLED(CONFIG_XRING_UB)
	huf_bus_unregister_ops(HUF_DISP);
#endif
}
