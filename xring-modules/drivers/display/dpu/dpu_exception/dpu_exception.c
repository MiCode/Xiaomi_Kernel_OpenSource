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
#include <linux/export.h>
#include <linux/mm.h>
#include <drm/drm_writeback.h>
#include <drm/drm_vblank.h>
#include <soc/xring/ddr_devfreq.h>
#include <soc/xring/xr-clk-provider.h>

#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_crtc.h"
#include "dsi_encoder.h"
#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_wb.h"
#include "dpu_cmdlist.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_exception.h"
#include "dpu_exception_dump.h"
#include "dpu_dmabuf_dfx.h"
#include "dpu_dfx_tc.h"
#include "dpu_cpu_cfg_dump.h"
#include "dpu_power_mgr.h"
#include "dksm_iommu.h"
#include "dp_connector.h"
#include "dpu_power_helper.h"
#include "dpu_plane.h"
#include "dpu_trace.h"
#include "dpu_hw_ulps.h"
#include "dpu_gem.h"
#include "dpu_format.h"
#include "dpu_intr_core.h"
#include "dpu_hw_rch.h"
#include "dpu_idle_helper.h"
#include "dpu_timeline.h"
#include "dsi_common.h"

#define MAX_SW_CLR_FAIL_THRESHOLD 6
#define SUCC_PRESENT_THRESHOLD    6
#define COUNT_DOWN_VALUE          100
#define DPU_UNDERFLOW_COUNT_WINDOW_MS     1000
#define DPU_UNDERFLOW_REPORT_THRESHOLD    3

static u8 g_dpu_dump_rch_cnt = DUMP_RCH_CNT;
static u8 g_dpu_has_dump_rch_cnt;

static struct dpu_dbg_ctx *g_dbg_ctx;

struct dpu_dbg_ctx *get_dpu_dbg_ctx(void)
{
	return g_dbg_ctx;
}

void dump_timeline_dfx_info(void *data)
{
	struct dpu_virt_pipeline *pipeline = (struct dpu_virt_pipeline *)data;
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	int i;

	if (!pipeline->is_dsi_display)
		return;

	DPU_INFO("current system time is %llu", ktime_get_mono_fast_ns());
	for (i = 0; i < DPU_TIMELINE_DEBUG_COUNT; i++) {
		DPU_INFO("pipeline[%d] receive commit request at %llu for frame %llu",
				pipeline->index, pipeline->commit_timestamp[i], pipeline->commit_frame_no[i]);
		DPU_INFO("pipeline[%d] cfg rdy clr trigger at %llu for frame %llu",
				pipeline->index, pipeline->cfg_rdy_clr_timestamp[i], pipeline->cfg_rdy_clr_frame_no[i]);
		DPU_INFO("pipeline[%d] commit work start at %llu for frame %llu",
				pipeline->index, pipeline->commit_work_start_timestamp[i], pipeline->commit_work_start_frame_no[i]);
		DPU_INFO("pipeline[%d] commit work execute at %llu for frame %llu",
				pipeline->index, pipeline->commit_work_timestamp[i], pipeline->commit_work_frame_no[i]);
		DPU_INFO("present timeline[%d] signal present fence at %llu for frame %llu pt %llu",
				pipeline->index, pipeline->commit_ctx.present_timeline.handle_signal_timestamp[i],
				pipeline->commit_ctx.present_timeline.handle_signal_frame_no[i],
				pipeline->commit_ctx.present_timeline.handle_signal_pt_value[i]);
		DPU_INFO("pipeline[%d] last time create present fence at %llu for frame %llu",
				pipeline->index, pipeline->commit_ctx.present_timeline.create_fence_timestamp[i],
				pipeline->commit_ctx.present_timeline.create_fence_frame_no[i]);
	}

	if (idle_ctx) {
		DPU_INFO("last idle work queuework at %llu", idle_ctx->queue_work_time);
		DPU_INFO("last idle work execute at %llu",
				idle_ctx->dsi_display_infos[pipeline->index].trace.enter_time);
		DPU_INFO("last idle work execute at frame%u",
				idle_ctx->dsi_display_infos[pipeline->index].trace.enter_frame_no);
		DPU_INFO("last idle work exit at %llu",
				idle_ctx->dsi_display_infos[pipeline->index].trace.exit_time);
	}
	DPU_INFO("present timeline[%d] last time isr notify at %llu",
			pipeline->index, pipeline->commit_ctx.present_timeline.notify_timestamp);
}

void dpu_subsys_reset_notify(struct drm_crtc *crtc, struct dsi_display *display)
{
	struct drm_device *dev = crtc->dev;
	char event[32];
	char *envp[2];
	bool need_dump = true;
	int ret;
	struct dsi_panel *panel;

	if (unlikely(!display)) {
		DPU_ERROR("invalid parameter");
		return;
	}

	panel = display->panel;
	if (atomic_read(&panel->panel_dead)) {
		DPU_INFO("already in recovery process, skip");
		return;
	}

#ifdef MI_DISPLAY_MODIFY
	if (panel->mi_panel.mi_cfg.disable_report_panel_dead) {
		DPU_INFO("%s display disable report panel dead\n",
				dsi_display_type_name_get(display));
		return;
	}
	panel->mi_panel.mi_cfg.panel_dead_flag = true;
#endif

	atomic_set(&panel->panel_dead, 1);

	/* notify HWC for subsys reset event*/
	snprintf(event, sizeof(event), "NEED_SUBSYS_RESET=%d", need_dump);

	envp[0] = event;
	envp[1] = NULL;

	ret = kobject_uevent_env(&dev->primary->kdev->kobj, KOBJ_CHANGE, envp);
	if (ret)
		DPU_INFO("send event fail");

	DPU_INFO("send uevent: NEED_SUBSYS_RESET\n");
}

static void dpu_online_underflow_clear(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc, struct drm_connector *connector,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;
	struct dsi_display *display;
	bool need_flush_bg = false;
	int ret;

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);

	dpu_exception_process(pipeline, crtc, crtc_state, display);

	if (atomic_read(&pipeline->wait_tout_flag) == 1) {
		atomic_set(&pipeline->wait_tout_flag, 0);
		DPU_ERROR("frm timing wait out!\n");
	}

	DPU_INFO("current power mode: %s\n", get_dpu_power_mode_name(dsi_connector->current_power_mode));

	dsi_encoder_tmg_disable(dsi_encoder);

	dpu_crtc_dsc_ack_trigger(crtc);

	hw_scene_ctl = pipeline->hw_scene_ctl;
	if (hw_scene_ctl) {
		ret = hw_scene_ctl->ops.sw_clear(&hw_scene_ctl->hw, dpu_sw_clr_timeout_us_get());
		if (ret) {
			DPU_ERROR("sw clear fail, need hardware reset!\n");
			dpu_kms_hw_regs_dump_to_file(pipeline, dpu_crtc_state, CURR_FRAME, UNDERFLOW_DUMP);

			need_flush_bg = false;
			parse_cmdlist_dbg_irq_status(dpu_cmdlist_dbg_save());

			// todo: dpu subsys reset
		} else {
			need_flush_bg = true;
		}
		pipeline->sw_clear_flag = true;
	}

	dsi_display_esd_te_no_detect(display);

	dsi_encoder_tmg_enable(dsi_encoder);

	if (need_flush_bg && pipeline->dpu_kms->flush_bg_at_recovery)
		dpu_kms_clear_screen_with_bg_color(pipeline, crtc_state);
}

void dpu_writeback_timeout_clear(struct dpu_virt_pipeline *pipeline,
		struct drm_connector *connector)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	int ret;

	if (pipeline->is_clone_mode)
		return;

	hw_scene_ctl = pipeline->hw_scene_ctl;
	if (hw_scene_ctl) {
		ret = hw_scene_ctl->ops.sw_clear(&hw_scene_ctl->hw, dpu_sw_clr_timeout_us_get());
		if (ret)
			DPU_ERROR("wait ctl clear timeout!\n");
		else
			DPU_INFO("wb sw clr succ\n");

		pipeline->sw_clear_flag = true;
	}
}

void dpu_freeze_current_frame(struct dpu_kms *dpu_kms)
{
	if (!dpu_kms) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	dpu_kms->dpu_in_exceptional_state = true;
	while (!dpu_kms->auto_recovery_en)
		DPU_MSLEEP(200);

	dpu_kms->dpu_in_exceptional_state = false;
}

static void dpu_kms_underflow_clear(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct drm_connector *connector;
	u32 mask;

	for_each_connector_per_crtc(connector, crtc_state, mask) {
		switch (connector->connector_type) {
		case DRM_MODE_CONNECTOR_DSI:
			dpu_power_exception_recovery(pipeline);
			dpu_hw_ulps_exception_recovery(crtc_state, connector);
			/* TODO: add dual-mipi dual-panel scenario support in here */
			if (dsi_connector_is_cmd_mode(connector)) {
				dpu_online_underflow_clear(pipeline, crtc_state->crtc, connector,
						crtc_state);
			} else {
				dpu_video_mode_cfg_timeout_recovery(crtc_state->crtc, connector);
			}
			break;
		case DRM_MODE_CONNECTOR_DisplayPort:
			/* TODO: adapt for DP */
			break;
		case DRM_MODE_CONNECTOR_WRITEBACK:
			dpu_writeback_timeout_clear(pipeline, connector);
			break;
		default:
			DPU_ERROR("unsupported connector type %u\n",
					connector->connector_type);
			break;
		}
	}
}

static void dpu_hw_status_clear(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc = to_dpu_crtc(crtc);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_dbg_ctx *ctx;
	struct dpu_hw_rch *hw_rch;
	int i;

	hw_ctl_top = pipeline->dpu_kms->virt_ctrl.hw_ctl_top;
	if (hw_ctl_top)
		hw_ctl_top->ops.status_clear(&hw_ctl_top->hw);

	hw_wb_top = pipeline->dpu_kms->virt_ctrl.hw_wb_top;
	if (hw_wb_top)
		hw_wb_top->ops.status_clear(&hw_wb_top->hw);

	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (hw_post_pipe_top)
		hw_post_pipe_top->ops.status_clear(&hw_post_pipe_top->hw);

	ctx = pipeline->dpu_kms->dbg_ctx;
	if (!ctx) {
		DPU_ERROR("dbg_ctx is nullptr\n");
		return;
	}

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = to_dpu_hw_rch(ctx->rch_hw_blk[i]);
		if (!hw_rch)
			continue;

		hw_rch->ops.status_clear(&hw_rch->hw);
	}

	dpu_cmdlist_dbg_clear();
}

bool dpu_check_hw_state_need_recovery(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_intr_info hw_intr_info = {0};
	struct dpu_hw_intr *hw_intr;
	enum dpu_intr_type intr_type;
	bool hw_status = false;
	char irq_name[30];
	int ret;

	ret = dpu_intr_type_get(crtc_state->crtc, &intr_type);
	if (ret) {
		DPU_ERROR("failed to get intry type %d\n", ret);
		return false;
	}

	if (pipeline->is_offline) {
		snprintf(irq_name, sizeof(irq_name), "wb%d_done", pipeline->wb_id);
		ret = dpu_get_hw_intr_info(irq_name, intr_type, &hw_intr_info);
		if (ret) {
			DPU_ERROR("failed to get hw intr_info: %s\n", irq_name);
			return false;
		}
		hw_intr = pipeline->dpu_kms->virt_ctrl.intr_ctx->hw_intr;

		if (hw_intr)
			hw_status = hw_intr->ops.status_get(&hw_intr->hw, hw_intr_info.intr_id);

		DPU_INFO("intr_type: %d - cfg_rdy done, intr id: %d, hw_status: %d",
				intr_type, hw_intr_info.intr_id, hw_status);
		if (hw_status) {
			DPU_WARN("[frame_no:%llu] dpu hardware working normally\n",
					to_dpu_crtc_state(crtc_state)->frame_no);
			return false;
		}
		return true;
	}

	return dpu_check_cfg_rdy_hw_status(pipeline);
}

static void dpu_hw_cfg_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state,
		enum dpu_hw_cfg_dump_type type)
{
	struct dpu_crtc_state *dpu_crtc_state;

	if (!pipeline || !crtc_state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", pipeline, crtc_state);
		return;
	}
	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	dpu_frame_info_dump(pipeline, crtc_state);
	dpu_core_perf_dump(pipeline->dpu_kms);
	dpu_hw_status_dump(pipeline, crtc_state);

	dpu_ddr_dvfs_ok_dump(pipeline->dpu_kms->ddr_dvfsok_info);

	if (g_dpu_has_dump_rch_cnt < g_dpu_dump_rch_cnt) {
		dpu_kms_hw_rch_dump_to_file(pipeline, dpu_crtc_state,
				PREV_AND_CURR, type);
		g_dpu_has_dump_rch_cnt++;
	}

	dpu_cmdlist_frame_dump_to_file(pipeline->cmdlist_frame_id,
			dpu_crtc_state->frame_no,
			(unsigned int)pipeline->index,
			type);
	/* last frame configure dump */
	dpu_cmdlist_frame_dump_to_file(pipeline->actived_cmdlist_frame_id,
			dpu_crtc_state->frame_no - 1,
			(unsigned int)pipeline->index,
			type);

	/* CPU direct-write cfg dump for the faulting pipeline */
	dpu_cpu_cfg_dump_to_file(pipeline, dpu_crtc_state, type);

	dpu_kms_hw_regs_dump_to_file(pipeline, dpu_crtc_state,
			CURR_FRAME, type);

	dpu_freeze_current_frame(pipeline->dpu_kms);

	dpu_hw_status_clear(pipeline, crtc_state->crtc);
}

static bool should_dump_hw_cfg(struct drm_crtc_state *crtc_state)
{
	struct drm_connector *drm_conn;
	struct dsi_connector *dsi_connector;

	drm_conn = dsi_connector_get_from_crtc_state(crtc_state);
	if (!drm_conn)
		return false;
	dsi_connector = to_dsi_connector(drm_conn);
	if (!dsi_connector)
		return false;

	return dsi_connector->sw_clr_fail_cnt == 0;
}

void dpu_exception_recovery(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	if (!pipeline || !crtc_state) {
		DPU_ERROR("invalid parameter %pK, %pK\n", pipeline, crtc_state);
		return;
	}

	/* do dpu power and top auto cg protect */
	dpu_power_get_helper(DPU_ALL_PARTITIONS);

	DPU_INFO("curr ts is %12lld(us)\n", ktime_to_us(ktime_get()));
	if (should_dump_hw_cfg(crtc_state))
		dpu_hw_cfg_dump(pipeline, crtc_state, RECOVERY_DUMP);
	dpu_core_perf_exception_prepare(pipeline->dpu_kms->core_perf, crtc_state);
	dpu_kms_underflow_clear(pipeline, crtc_state);

	dpu_power_put_helper(DPU_ALL_PARTITIONS);
}

void dpu_exception_update_state(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_intr *hw_intr;

	if (!crtc_state->active)
		return;

	if (pipeline->is_offline || pipeline->underflow_hw_intr_id == 0)
		return;

	hw_intr = pipeline->dpu_kms->virt_ctrl.intr_ctx->hw_intr;
	hw_intr->ops.enable(&(hw_intr->hw), pipeline->underflow_hw_intr_id, true);
	atomic_set(&pipeline->underflow_flag, 0);
}

void dpu_exception_trigger_recovery(struct dpu_kms *kms, u32 pipe_id)
{
	struct dpu_virt_pipeline *pipeline;
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc_state *crtc_state;
	struct drm_crtc *crtc;

	if (!kms || pipe_id >= MAX_PIPELINE_COUNT) {
		DPU_ERROR("invalid parameter %pK, %u\n", kms, pipe_id);
		return;
	}

	pipeline = &kms->virt_pipeline[pipe_id];
	crtc = pipeline->crtc;
	if (!crtc) {
		DPU_ERROR("pipe %u has no crtc\n", pipe_id);
		return;
	}

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_EXCEPTION_DUMP, false);

	commit_ctx = &pipeline->commit_ctx;

	mutex_lock(&commit_ctx->commit_lock);
	crtc_state = crtc->state;
	DPU_ERROR("[CRTC:%d:%s][curr_frame_no:%llu] do exception recovery!\n",
			crtc->base.id,
			crtc->name,
			to_dpu_crtc_state(crtc_state)->frame_no);
	atomic_set(&pipeline->hw_hang, 1);
	dpu_kms_exception_recovery(pipeline, commit_ctx->state, crtc_state, crtc);
	mutex_unlock(&commit_ctx->commit_lock);

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_EXCEPTION_DUMP, true);
}

void dpu_exception_set_rch_dump_cnt(u8 cnt)
{
	g_dpu_dump_rch_cnt = cnt;
	g_dpu_has_dump_rch_cnt = 0;
}

static void dbg_dma_buf_need_dump(
		struct dpu_dbg_ctx *ctx, u32 rdma_dbg_status,
		struct dpu_hw_rch *hw_rch, u32 pipe_id)
{
	/* left, right layer afbc dec err */
	if (hw_rch->ops.need_dump_buff_data(rdma_dbg_status)) {
		ctx->need_dump_buf[pipe_id] = true;
		ctx->need_dump_rch_id[pipe_id][hw_rch->hw.blk_id] = true;
	}
}

static void dbg_rch_irq_dump(struct dpu_dbg_ctx *ctx, u32 intr_type, int i, u32 pipe_id)
{
	struct dpu_hw_rch *hw_rch;
	u32 value;

	hw_rch = to_dpu_hw_rch(ctx->rch_hw_blk[i]);
	if (!hw_rch)
		return;

	value = hw_rch->ops.dbg_irq_dump(&hw_rch->hw);
	ctx->work_data[intr_type].rch_dbg_irq_status[i] = value;

	hw_rch->ops.dbg_irq_clear(&hw_rch->hw);

	dbg_dma_buf_need_dump(ctx, value, hw_rch, pipe_id);
}

static void dbg_irq_save(struct drm_crtc *crtc, enum dpu_intr_type intr_type)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_intr *hw_intr;
	struct dpu_dbg_ctx *ctx;
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_kms *dpu_kms;
	unsigned long flags;
	u32 pipe_id;
	u32 value;
	int i;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	hw_wb_top = dpu_kms->virt_ctrl.hw_wb_top;
	pipeline = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];
	hw_scene_ctl = pipeline->hw_scene_ctl;
	ctx = dpu_kms->dbg_ctx;
	pipe_id = drm_crtc_index(crtc);

	ctx->work_data[intr_type].crtc = crtc;
	hw_intr = dpu_kms->virt_ctrl.intr_ctx->hw_intr;

	value = hw_wb_top->ops.dbg_irq_dump(&hw_wb_top->hw);
	ctx->work_data[intr_type].wdma_dbg_irq_status = value;
	hw_wb_top->ops.dbg_irq_clear(&hw_wb_top->hw);

	if (ctx->work_data[intr_type].is_p1_rdma_irq) {
		for (i = 0; i < 6; i++)
			dbg_rch_irq_dump(ctx, intr_type, i, pipe_id);
	}

	if (ctx->work_data[intr_type].is_p2_rdma_irq) {
		for (i = 6; i < RCH_MAX; i++)
			dbg_rch_irq_dump(ctx, intr_type, i, pipe_id);
	}

	if (hw_intr) {
		ctx->work_data[intr_type].pslverr_status =
			hw_intr->ops.pslverr_dump(&hw_intr->hw, intr_type);

		if (ctx->work_data[intr_type].pslverr_status)
			hw_intr->ops.pslverr_clear(&hw_intr->hw, intr_type);
	}

	ctx->work_data[intr_type].cmdlist_ch_clr_timeout_status =
		dpu_cmdlist_dbg_save();
	dpu_cmdlist_dbg_clear();

	if (dpu_power_in_progress_trylock(&flags)) {
		dpu_mmu_tbu_read_tlb_pa(ctx->work_data[intr_type].tlb_pa_array);
		dpu_power_in_progress_unlock(flags);
	} else {
		memset(ctx->work_data[intr_type].tlb_pa_array, 0,
		       sizeof(ctx->work_data[intr_type].tlb_pa_array));
	}

	/* capture status registers snapshot in upper half */
	dpu_hw_snapshot_capture(&ctx->work_data[intr_type], dpu_kms->virt_ctrl.hw_dfx);

	commit_ctx = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)].commit_ctx;
	kthread_queue_work(&commit_ctx->pipe_worker, &ctx->work_data[intr_type].work);
}

static void dbg_irq_disable(struct drm_crtc *crtc, enum dpu_intr_type intr_type)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_rch *hw_rch;
	struct dpu_dbg_ctx *ctx;
	struct dpu_kms *dpu_kms;
	int i;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	hw_wb_top = dpu_kms->virt_ctrl.hw_wb_top;
	ctx = dpu_kms->dbg_ctx;

	if (hw_wb_top)
		hw_wb_top->ops.dbg_irq_enable(&hw_wb_top->hw, false);

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = to_dpu_hw_rch(ctx->rch_hw_blk[i]);
		if (!hw_rch)
			continue;

		hw_rch->ops.dbg_irq_enable(&hw_rch->hw, false);
	}

	dpu_cmdlist_dbg_enable(false);

	dbg_pslv_irq_disable(crtc, intr_type);
}

static void dbg_irq_clear(struct drm_crtc *crtc, enum dpu_intr_type intr_type)
{
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_intr *hw_intr;
	struct dpu_hw_rch *hw_rch;
	struct dpu_dbg_ctx *ctx;
	struct dpu_kms *dpu_kms;
	int i;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	hw_wb_top = dpu_kms->virt_ctrl.hw_wb_top;
	hw_intr = dpu_kms->virt_ctrl.intr_ctx->hw_intr;
	ctx = dpu_kms->dbg_ctx;

	if (hw_wb_top)
		hw_wb_top->ops.dbg_irq_clear(&hw_wb_top->hw);

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = to_dpu_hw_rch(ctx->rch_hw_blk[i]);
		if (!hw_rch)
			continue;

		hw_rch->ops.dbg_irq_clear(&hw_rch->hw);
	}

	dpu_cmdlist_dbg_clear();

	dbg_pslv_irq_clear(crtc, intr_type);
}

void dpu_update_cfg_timeout_count(struct drm_crtc_state *new_crtc_state,
		struct drm_crtc *crtc, bool is_timeout)
{
	struct dpu_crtc_state *dpu_crtc_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	struct dsi_display *display;
	static bool primary_restart_done;
	static bool secondary_restart_done;
	bool is_primary;

	if (!is_dsi_display(new_crtc_state))
		return;

	connector = dsi_connector_get_from_crtc_state(new_crtc_state);
	if (!connector)
		return;
	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;
	if (!display || !display->panel)
		return;
	is_primary = (display->display_type == DSI_DISPLAY_PRIMARY);

	if (is_timeout) {
#ifdef MI_DISPLAY_MODIFY
		if (display->panel->mi_panel.mi_cfg.disable_report_panel_dead) {
			DPU_INFO("display%d panel dead report disabled, skip sw clear fail count\n",
				is_primary ? 0 : 1);
			dsi_connector->sw_clr_fail_cnt = 0;
			dsi_connector->continous_succ_cnt = 0;
			return;
		}
#endif
		dpu_send_exception_dump_event(crtc);
		dsi_connector->sw_clr_fail_cnt++;
		dsi_connector->continous_succ_cnt = 0;
		if (dsi_connector->sw_clr_fail_cnt >= MAX_SW_CLR_FAIL_THRESHOLD) {
			dpu_crtc_state = to_dpu_crtc_state(crtc->state);
			DPU_ERROR("display%d with %d continous frame abnormal, current frame_no:%llu",
				is_primary ? 0 : 1, MAX_SW_CLR_FAIL_THRESHOLD, dpu_crtc_state->frame_no);
			dpu_subsys_reset_notify(crtc, display);
			if (is_primary)
				primary_restart_done = true;
			else
				secondary_restart_done = true;
			dsi_connector->sw_clr_fail_cnt = 0;
		}
	} else {
		dsi_connector->continous_succ_cnt++;
		if (dsi_connector->continous_succ_cnt > SUCC_PRESENT_THRESHOLD) {
			dsi_connector->sw_clr_fail_cnt = 0;
			if (is_primary)
				primary_restart_done = false;
			else
				secondary_restart_done = false;
		}
	}
}

void dpu_exception_set_hw_hang(struct dpu_virt_pipeline *pipeline)
{
	/* cmd mode underflow wait timeout, need do dpu execption recovery */
	atomic_set(&pipeline->hw_hang, 1);
	wake_up(&pipeline->cfg_done_wq);
}

bool is_dpu_exception_hw_hang(struct dpu_virt_pipeline *pipeline)
{
	return atomic_read(&pipeline->hw_hang) ? true : false;
}

/*
 * Debounce: skip isolated calls, allow one execution per 5s during continuous faults.
 * continuity_gap: interval between this call and the previous call
 * debounce_gap: interval between this call and the last effective execution
 */
static bool should_skip_tlb_repair(void)
{
	static ktime_t prev_call_ts;
	static ktime_t prev_effective_ts;
	ktime_t now = ktime_get();
	ktime_t continuity_gap = ktime_sub(now, prev_call_ts);
	ktime_t debounce_gap = ktime_sub(now, prev_effective_ts);
	ktime_t threshold = ktime_set(5, 0);

	prev_call_ts = now;

	/* isolated call: gap >= 5s */
	if (ktime_compare(continuity_gap, threshold) >= 0)
		return true;

	/* continuous fault with cooldown expired */
	if (ktime_compare(debounce_gap, threshold) >= 0) {
		prev_effective_ts = now;
		return false;
	}

	/* continuous fault but in cooldown */
	return true;
}

static void dpu_exception_dbg_irq_dump(struct kthread_work *arg)
{
	struct dpu_dbg_irq_work *work_data;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_hw_wb_top *hw_wb_top;
	struct drm_atomic_state *old_state;
	struct dpu_kms *dpu_kms;
	struct drm_crtc *crtc;
	struct dpu_hw_intr *hw_intr;
	u64 frame_no;
	u32 pipe_id;
	u32 value;
	int i;

	work_data = container_of(arg, struct dpu_dbg_irq_work, work);
	dpu_kms = work_data->dpu_kms;
	crtc = work_data->crtc;
	if (!crtc) {
		DPU_INFO("crtc is null\n");
		return;
	}

	pipe_id = drm_crtc_index(crtc);
	pipeline = &dpu_kms->virt_pipeline[pipe_id];
	hw_wb_top = dpu_kms->virt_ctrl.hw_wb_top;
	hw_intr = dpu_kms->virt_ctrl.intr_ctx->hw_intr;
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);
	frame_no = dpu_crtc_state->frame_no;

	dpu_power_get_helper(DPU_ALL_PARTITIONS);
	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_EXCEPTION_DUMP, false);

	/* protect commit_ctx.state */
	mutex_lock(&pipeline->commit_ctx.commit_lock);
	old_state = pipeline->commit_ctx.state;

	DPU_ATRACE_INST_VAL("dpu_exception_frame_no", frame_no);

	DPU_WARN("[CRTC:%d:%s (%s)][frame_no:%llu] dbg irq trigger\n",
			crtc->base.id,
			crtc->name,
			pipeline->is_offline ? "offline" : "online",
			frame_no);

	DPU_INFO("old_rch_mask: 0x%x, new_rch_mask: 0x%x\n",
			work_data->old_rch_mask, work_data->new_rch_mask);

#if !IS_ENABLED(CONFIG_XRING_DRM_O3)
	if (work_data->pslverr_status && !work_data->complete_pslv_print) {
		hw_intr->ops.pslverr_parse(work_data->pslverr_status);
		work_data->pslverr_status = 0;
		work_data->complete_pslv_print = true;
		return;
	}
#endif

	if (hw_wb_top) {
		value = work_data->wdma_dbg_irq_status;
		if (value != 0) {
			hw_wb_top->ops.dbg_irq_parse(hw_wb_top->hw.blk_id, value);
			work_data->wdma_dbg_irq_status = 0;
		}
	}

	for (i = 0; i < RCH_MAX; i++) {
		value = work_data->rch_dbg_irq_status[i];
		if (value != 0 && pipeline->working_state.rch[i]) {
			pipeline->working_state.rch[i]->ops.dbg_irq_parse(i, value);
			work_data->rch_dbg_irq_status[i] = 0;
		}
	}

	dpu_idle_status_dump();
	dpu_virt_pipe_sw_start_dump(pipeline);

	if (work_data->cmdlist_ch_clr_timeout_status) {
		value = work_data->cmdlist_ch_clr_timeout_status;
		parse_cmdlist_dbg_irq_status(value);
		work_data->cmdlist_ch_clr_timeout_status = 0;
	}

	if (dpu_kms->dbg_ctx->need_dump_buf[pipe_id]) {
		if (old_state)
			dpu_dmabuf_dump_and_check(dpu_kms->dbg_ctx, old_state, frame_no, pipe_id);
		else
			DPU_WARN("[CRTC:%d:%s][frame_no:%llu] need_dump_buf set but old_state is NULL\n",
					crtc->base.id, crtc->name, frame_no);
		dpu_kms->dbg_ctx->need_dump_buf[pipe_id] = false;
		memset(dpu_kms->dbg_ctx->need_dump_rch_id[pipe_id], 0,
				sizeof(dpu_kms->dbg_ctx->need_dump_rch_id[pipe_id]));
	}

	if (work_data->wb0_overflow) {
		DPU_ERROR("wb0 overflow\n");
		work_data->wb0_overflow = false;
	}

	if (work_data->wb1_overflow) {
		DPU_ERROR("wb1 overflow\n");
		work_data->wb1_overflow = false;
	}

	if (work_data->is_p1_rdma_irq)
		work_data->is_p1_rdma_irq = false;

	if (work_data->is_p2_rdma_irq)
		work_data->is_p2_rdma_irq = false;

	if (!should_skip_tlb_repair())
		for (i = 0; i < DPU_MMU_NOC_DUMP_MASTER_NUM; i++)
			dksm_iommu_tlb_buffer_check_and_repair((dma_addr_t)work_data->tlb_pa_array[i]);

	dpu_cpu_cfg_dump_to_file(pipeline, dpu_crtc_state, DBG_IRQ_DUMP);

	dpu_cmdlist_frame_dump_to_file(pipeline->cmdlist_frame_id,
			dpu_crtc_state->frame_no,
			(unsigned int)pipeline->index,
			DBG_IRQ_DUMP);
		/* last frame configure dump */
	dpu_cmdlist_frame_dump_to_file(pipeline->actived_cmdlist_frame_id,
			dpu_crtc_state->frame_no - 1,
			(unsigned int)pipeline->index,
			DBG_IRQ_DUMP);

	dpu_kms_hw_regs_dump_to_file(pipeline, dpu_crtc_state, CURR_FRAME, DBG_IRQ_DUMP);

	dpu_kms_hw_snapshot_dump_to_file(work_data, pipeline, dpu_crtc_state, SNAPSHOT_DUMP);

	work_data->complete_print = true;
	mutex_unlock(&pipeline->commit_ctx.commit_lock);

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_EXCEPTION_DUMP, true);
	dpu_power_put_helper(DPU_ALL_PARTITIONS);
}

static void dpu_exception_dbg_irq_clear(struct dpu_virt_pipeline *pipeline,
	struct drm_crtc *crtc)
{
	dpu_hw_status_clear(pipeline, crtc);
}

static void dpu_underflow_event_report(void)
{
	static int underflow_err_count;
	static ktime_t last_underflow_first_ts;
	ktime_t now = ktime_get_boottime();

	/* reset window if more than 1s since first event */
	if (last_underflow_first_ts &&
		ktime_to_ms(ktime_sub(now, last_underflow_first_ts)) >= DPU_UNDERFLOW_COUNT_WINDOW_MS) {
		underflow_err_count = 0;
		last_underflow_first_ts = 0;
	}

	/* record first event timestamp */
	if (underflow_err_count == 0)
		last_underflow_first_ts = now;

	underflow_err_count++;

	/* only report underflow event on every Nth occurrence in 1s window */
	if (underflow_err_count == DPU_UNDERFLOW_REPORT_THRESHOLD) {
		underflow_err_count = 0;
		last_underflow_first_ts = 0;
	}
}

static void dpu_underflow_work(struct kthread_work *work)
{
	struct dpu_dbg_irq_work *work_data;
	struct drm_connector *connector;
	struct dpu_kms *dpu_kms;
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_virt_pipeline *virt_pipe;
	struct drm_crtc *crtc;
	int vrefresh_rate;

	work_data = container_of(work, struct dpu_dbg_irq_work, underflow_work);

	crtc = work_data->crtc;
	if (!crtc) {
		DPU_DEBUG("crtc is null\n");
		return;
	}

	dpu_kms = work_data->dpu_kms;
	virt_pipe = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];
	commit_ctx = &virt_pipe->commit_ctx;

	dpu_underflow_event_report();

	connector = virt_pipe->dp_connector ? virt_pipe->dp_connector : virt_pipe->dsi_connector;
	if (!connector) {
		DPU_WARN("no valid connector\n");
		return;
	}

	mutex_lock(&commit_ctx->commit_lock);
	if (is_dpu_exception_hw_hang(virt_pipe)) {
		DPU_ERROR("pipe %d, %s(frame_no %lld): underflow\n", drm_crtc_index(crtc),
				connector->name,
				work_data->underflow_frame_no);
		dpu_kms_exception_recovery(virt_pipe, commit_ctx->state, crtc->state, crtc);
	} else {
		if (!(virt_pipe->dsi_connector &&
				dsi_connector_is_cmd_mode(virt_pipe->dsi_connector))) {
			vrefresh_rate = crtc->state ? drm_mode_vrefresh(&crtc->state->mode) : 0;
			DPU_WARN("pipe %d, %s(frame_no %lld): underflow, vrefresh_rate %d(hz), cur %lluus, underflow %lluus\n",
					drm_crtc_index(crtc),
					connector->name,
					work_data->underflow_frame_no,
					vrefresh_rate,
					ktime_to_us(ktime_get()),
					ktime_to_us(virt_pipe->underflow_ts));
			dpu_exception_dump(virt_pipe, crtc->state);
		}
	}
	mutex_unlock(&commit_ctx->commit_lock);
}

static void dpu_exception_dbg_irq_create_work(struct dpu_kms *dpu_kms)
{
	struct dpu_dbg_ctx *ctx;
	int i = 0;

	ctx = dpu_kms->dbg_ctx;

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		ctx->work_data[i].complete_print = true;
		ctx->work_data[i].complete_pslv_print = true;
		ctx->work_data[i].dpu_kms = dpu_kms;
		kthread_init_work(&ctx->work_data[i].work, dpu_exception_dbg_irq_dump);
		kthread_init_work(&ctx->work_data[i].underflow_work, dpu_underflow_work);
	}
}

static void dpu_exception_dbg_irq_destroy_work(struct dpu_kms *dpu_kms)
{
	/* no-op: exception works are queued on each virt_pipe unified worker */
}

static void dpu_wb_overflow_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_dbg_irq_work *irq_work = handler->data;
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc *crtc;

	if (!g_dbg_ctx)
		return;
	DPU_DEBUG("wb overflow %d\n", handler->intr_id);

	/* if irq status print not complete, don't handle new irq */
	if (irq_work->complete_print == false)
		return;

	if (dpu_irq_handle_match(irq_work->wb0_overflow_irq, handler))
		irq_work->wb0_overflow = true;
	else if (dpu_irq_handle_match(irq_work->wb1_overflow_irq, handler))
		irq_work->wb1_overflow = true;

	crtc = intr_pipe->crtc;
	if (!crtc) {
		DPU_ISR_DEBUG("crtc is null\n");
		return;
	}

	virt_pipe = to_dpu_virt_pipe(crtc);
	commit_ctx = &virt_pipe->commit_ctx;

	kthread_queue_work(&commit_ctx->pipe_worker, &irq_work->work);
}

void dpu_dfx_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_dbg_irq_work *irq_work = handler->data;
	struct drm_crtc *crtc;

	crtc = intr_pipe->crtc;
	if (!crtc) {
		DPU_ISR_DEBUG("crtc is null\n");
		return;
	}

	/* if irq status print not complete, don't handle new irq */
	if (irq_work->complete_print == false) {
		DPU_ISR_DEBUG("debug IRQ dropped: complete_print=false, clearing status\n");
		dbg_irq_clear(crtc, intr_pipe->intr_type);
		return;
	}

	if (dpu_irq_handle_match(irq_work->p1_rdma_irq, handler))
		irq_work->is_p1_rdma_irq = true;
	else if (dpu_irq_handle_match(irq_work->p2_rdma_irq, handler))
		irq_work->is_p2_rdma_irq = true;

	dbg_irq_disable(crtc, intr_pipe->intr_type);
	irq_work->complete_print = false;
	dbg_irq_save(crtc, intr_pipe->intr_type);
}

static void dpu_dfx_eof_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_virt_pipeline *virt_pipe;
	struct drm_crtc *crtc = intr_pipe->crtc;
	struct dpu_kms *dpu_kms;
	u32 pipe_id;

	if (!crtc)
		return;

	pipe_id = drm_crtc_index(crtc);
	dpu_kms = to_dpu_kms(crtc->dev);
	virt_pipe = &dpu_kms->virt_pipeline[pipe_id];

	if (!atomic_read(&virt_pipe->underflow_flag) &&
			!atomic_read(&virt_pipe->wait_tout_flag))
		dpu_exception_dbg_irq_clear(virt_pipe, crtc);
}

void dpu_dfx_underflow_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_dbg_irq_work *irq_work = handler->data;
	struct dpu_virt_pipeline *virt_pipe;
	struct drm_crtc *crtc = intr_pipe->crtc;
	struct dpu_intr_context *intr_ctx;
	struct dpu_commit_ctx *commit_ctx;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	u32 pipe_id;

	if (!crtc)
		return;

	pipe_id = drm_crtc_index(crtc);
	dpu_kms = to_dpu_kms(crtc->dev);
	dpu_crtc = to_dpu_crtc(crtc);
	virt_pipe = &dpu_kms->virt_pipeline[pipe_id];
	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;

	trace_dsi_irq_handler("underflow", handler->intr_id);

	if (dpu_irq_handle_match(irq_work->underflow_irq, handler)) {
		DPU_ISR_DEBUG("underflow\n");

		atomic_set(&virt_pipe->underflow_flag, 1);
		intr_ctx->hw_intr->ops.enable(&intr_ctx->hw_intr->hw, handler->intr_id, false);

		if (virt_pipe->dsi_connector &&
				dsi_connector_is_cmd_mode(virt_pipe->dsi_connector))
			dpu_exception_set_hw_hang(virt_pipe);

	} else if (dpu_irq_handle_match(irq_work->wait_tout_irq, handler)) {
		DPU_ISR_DEBUG("timing_wait_tout interrupt\n");

		atomic_set(&virt_pipe->wait_tout_flag, 1);
		dpu_exception_set_hw_hang(virt_pipe);
	}

	virt_pipe->underflow_ts = ktime_get();
	dpu_kms->core_perf->ddr_freq_temp_limit = dpu_get_ddr_temperature_max_vote();
	irq_work->crtc = crtc;
	irq_work->underflow_frame_no = virt_pipe->working_state.new_frame_num;
	dpu_crtc->underflow_frame_no = virt_pipe->working_state.new_frame_num;

	virt_pipe = to_dpu_virt_pipe(crtc);
	commit_ctx = &virt_pipe->commit_ctx;
	kthread_queue_work(&commit_ctx->pipe_worker, &irq_work->underflow_work);
}


void dpu_exception_register_irqs(struct dpu_kms *dpu_kms)
{
	struct dpu_intr_context *intr_ctx;
	struct dpu_dbg_irq_work *irq_work;
	int i;

	if (!g_dbg_ctx || !dpu_kms) {
		DPU_ERROR("invalid params %pK, %pK\n", g_dbg_ctx, dpu_kms);
		return;
	}

	intr_ctx = dpu_kms->virt_ctrl.intr_ctx;
	if (!intr_ctx) {
		DPU_ERROR("intr_ctx is NULL\n");
		return;
	}

	/* per-intr_type IRQs to avoid multi-pipeline conflicts */
	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		irq_work = &g_dbg_ctx->work_data[i];

		/* platform-specific debug IRQs */
		dpu_dbg_irq_register(intr_ctx, irq_work);

		/* common online IRQs */
		irq_work->underflow_irq = dpu_interrupt_register(intr_ctx,
				"underflow", dpu_dfx_underflow_irq_handler, irq_work);
		irq_work->eof_irq = dpu_interrupt_register(intr_ctx,
				"eof", dpu_dfx_eof_irq_handler, irq_work);
		irq_work->wb0_overflow_irq = dpu_interrupt_register(intr_ctx,
				"wb0_overflow", dpu_wb_overflow_handler, irq_work);
		irq_work->wb1_overflow_irq = dpu_interrupt_register(intr_ctx,
				"wb1_overflow", dpu_wb_overflow_handler, irq_work);
	}

	DPU_INFO("exception IRQ registration done\n");
}

void dpu_exception_enable_irqs(enum dpu_intr_type intr_type, bool enable)
{
	struct dpu_dbg_irq_work *irq_work;

	if (!g_dbg_ctx) {
		DPU_ERROR("g_dbg_ctx is NULL\n");
		return;
	}

	irq_work = &g_dbg_ctx->work_data[intr_type];

	/* platform-specific debug IRQ handlers */
	dpu_dbg_irq_enable(irq_work, intr_type, enable);

	/* dfx tc IRQ enable at GIC level */
	dpu_dfx_tc_irq_enable(intr_type, enable);

	/* common IRQ handlers */
	if (enable) {
		dpu_interrupt_enable(irq_work->underflow_irq, intr_type);
		dpu_interrupt_enable(irq_work->eof_irq, intr_type);
		dpu_interrupt_enable(irq_work->wb0_overflow_irq, intr_type);
		dpu_interrupt_enable(irq_work->wb1_overflow_irq, intr_type);
	} else {
		dpu_interrupt_disable(irq_work->underflow_irq);
		dpu_interrupt_disable(irq_work->eof_irq);
		dpu_interrupt_disable(irq_work->wb0_overflow_irq);
		dpu_interrupt_disable(irq_work->wb1_overflow_irq);
	}
}

void dpu_exception_dbg_irq_enable(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms = param->virt_pipe->dpu_kms;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_virt_pipeline *pipeline;
	struct dpu_hw_rch *hw_rch;
	struct dpu_dbg_ctx *ctx;
	u32 pipe_id;
	int i;

	DPU_DEBUG("+\n");
	if (!dpu_kms)
		return;

	ctx = dpu_kms->dbg_ctx;
	pipe_id = drm_crtc_index(crtc);
	pipeline = &dpu_kms->virt_pipeline[pipe_id];

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = pipeline->pending_state.rch[i];

		if (!hw_rch || !hw_rch->hw.cmd_node)
			continue;

		hw_rch->ops.dbg_irq_enable(&hw_rch->hw, true);
	}

	dpu_cmdlist_dbg_enable(true);
	dbg_pslv_irq_enable(dpu_kms, crtc);

	dpu_dfx_tc_enable(dpu_kms, crtc);

	DPU_DEBUG("-\n");
}

int dpu_exception_dbg_ctx_init(struct dpu_kms *dpu_kms)
{
	struct dpu_dbg_ctx *ctx;
	int ret = 0;
	int i;

	if (!dpu_kms) {
		DPU_ERROR("invalid parameter %pK\n", dpu_kms);
		return -EINVAL;
	}

	ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	dpu_kms->dbg_ctx = ctx;

	for (i = 0; i < RCH_MAX; i++)
		dpu_kms->dbg_ctx->rch_hw_blk[i] = dpu_kms->res_mgr_ctx->rch_hw_blk[i];

	dpu_exception_dbg_irq_create_work(dpu_kms);
	dpu_dfx_tc_init(dpu_kms);

	ctx->dma_buf_debug_type = DPU_DMA_BUF_DUMP_TO_FILE_WITH_AFBC_DEC_ERR;

	ret = dpu_cpu_cfg_trace_init(&ctx->cpu_cfg_trace, MAX_PIPELINE_COUNT);
	if (ret) {
		DPU_ERROR("failed to init cpu cfg trace, ret %d\n", ret);
		kfree(ctx);
		return ret;
	}

	g_dbg_ctx = ctx;

	/* Register exception IRQ handlers (no HW access) */
	dpu_exception_register_irqs(dpu_kms);

	return ret;
}

void dpu_exception_dbg_ctx_deinit(struct dpu_kms *dpu_kms)
{
	struct dpu_dbg_ctx *ctx;
	int j;

	if (!dpu_kms) {
		PERF_ERROR("invalid parameter %pK\n", dpu_kms);
		return;
	}

	g_dbg_ctx = NULL;

	dpu_exception_dbg_irq_destroy_work(dpu_kms);

	ctx = dpu_kms->dbg_ctx;

	for (j = 0; j < MAX_PIPELINE_COUNT; j++) {
		if (ctx->pipe_dbg_ctx[j].input_buf[0][0]) {
			int z, b;

			for (z = 0; z <= MAX_PLANE_ZPOS; z++) {
				for (b = 0; b < 2; b++) {
					kfree(ctx->pipe_dbg_ctx[j].input_buf[b][z]);
					ctx->pipe_dbg_ctx[j].input_buf[b][z] = NULL;
				}
			}
		}
	}

	dpu_cpu_cfg_trace_deinit(&ctx->cpu_cfg_trace);

	dpu_dfx_tc_deinit(dpu_kms);

	kfree(ctx);
}

void dpu_exception_status_update(struct dpu_kms *kms,
		struct drm_crtc *crtc, bool is_disp_off)
{
	struct dpu_dbg_ctx *ctx = g_dbg_ctx;
	u32 pipe_id;

	if (!crtc || !g_dbg_ctx) {
		DPU_WARN("invalid parameter, %pK, %pK\n", crtc, g_dbg_ctx);
		return;
	}

	pipe_id = drm_crtc_index(crtc);
	if (is_disp_off) {
		ctx->frame_no[pipe_id] = 0;
		dpu_dfx_tc_status_update(kms, crtc, is_disp_off);
	} else {
		ctx->frame_no[pipe_id]++;
	}

	DPU_DEBUG("frame_no[%d] = %llu\n",
			pipe_id, ctx->frame_no[pipe_id]);
}
