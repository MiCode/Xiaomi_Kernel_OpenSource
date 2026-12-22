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

#include <linux/align.h>
#include <linux/kernel.h>
#include <linux/mm.h>

#if IS_ENABLED(CONFIG_XRING_SLC)
#include <soc/xring/xring_slc_helper.h>
#endif
#include "dksm_iommu.h"
#include "dpu_hw_common.h"
#include "dpu_hw_format.h"
#include "dpu_idle_video.h"
#include "dpu_intr_core.h"
#include "dpu_idle_utils.h"
#include "dksm_mem_pool.h"
#include "dpu_power_helper.h"
#include "dpu_flow_ctrl.h"
#include "dsi_encoder.h"
#include "dpu_crtc.h"
#include "dpu_dscw.h"
#include "dpu_dscr.h"
#include "dpu_cmdlist.h"
#include "dpu_hw_mmu_top_ops.h"

#define BASIC_POLICY (IDLE_ISR_OFF)

static u32 g_avail_idle_policy[] = {
	/* 0x4 */
	BASIC_POLICY,
	/* 0x5 */
	BASIC_POLICY | IDLE_SELF_FLUSH_WITH_DSC,
	/* 0x6 */
	BASIC_POLICY | IDLE_SELF_FLUSH_WITH_GPU,
	/* 0x1c5 */
	BASIC_POLICY | IDLE_SELF_FLUSH_WITH_DSC | IDLE_P1_POWER_OFF | IDLE_P2_POWER_OFF | IDLE_P3_POWER_OFF,
};

void dpu_video_idle_get_avail_policy(const u32 **policy, u32 *count)
{
	*policy = g_avail_idle_policy;
	*count = ARRAY_SIZE(g_avail_idle_policy);
}

u32 dpu_video_idle_get_basic_policy(void)
{
	return BASIC_POLICY;
}

bool dpu_video_idle_check_idle_policy(u32 idle_policy)
{
	bool found = false;
	u32 i;

	for (i = 0; i < ARRAY_SIZE(g_avail_idle_policy); i++) {
		if (idle_policy == g_avail_idle_policy[i]) {
			found = true;
			break;
		}
	}
	if (!found && (idle_policy != IDLE_NONE))
		IDLE_ERROR("invalid policy:0x%x\n", idle_policy);

	return found;
}

static void dpu_dsc_wb_dd_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_video_idle_ctrl *idle_ctrl = handler->data;

	if (dpu_irq_handle_match(idle_ctrl->dd_done_irq, handler))
		DPU_ISR_DEBUG("dd done interrupt\n");
	else if (dpu_irq_handle_match(idle_ctrl->dd_overflow_irq, handler))
		DPU_ISR_DEBUG("dd overflow interrupt\n");
}

static int dpu_dsc_wb_register_irqs(struct dpu_video_idle_ctrl *idle_ctrl,
		struct dpu_intr_context *intr_ctx)
{
	struct dpu_hw_intr_info hw_intr_info;
	int ret;

	ret = dpu_get_hw_intr_info("dd_frame_done", DPU_INTR_ONLINE0, &hw_intr_info);
	if (ret) {
		IDLE_ERROR("get dd_frame_done intr info failed, ret=%d\n", ret);
		idle_ctrl->dd_done_intr_id = -1;
		return ret;
	}
	idle_ctrl->dd_done_intr_id = hw_intr_info.intr_id;
	idle_ctrl->dd_done_irq = dpu_interrupt_register(intr_ctx,
			"dd_frame_done", dpu_dsc_wb_dd_irq_handler, idle_ctrl);

	ret = dpu_get_hw_intr_info("dd_overflow", DPU_INTR_ONLINE0, &hw_intr_info);
	if (ret) {
		IDLE_ERROR("get dd_overflow intr info failed, ret=%d\n", ret);
		idle_ctrl->dd_overflow_intr_id = -1;
		return ret;
	}
	idle_ctrl->dd_overflow_intr_id = hw_intr_info.intr_id;
	idle_ctrl->dd_overflow_irq = dpu_interrupt_register(intr_ctx,
			"dd_overflow", dpu_dsc_wb_dd_irq_handler, idle_ctrl);

	return ret;
}

static void dpu_dsc_wb_enable_irqs(struct dpu_video_idle_ctrl *idle_ctrl, bool enable)
{
	if (enable) {
		dpu_interrupt_enable(idle_ctrl->dd_done_irq, DPU_INTR_ONLINE0);
		dpu_interrupt_enable(idle_ctrl->dd_overflow_irq, DPU_INTR_ONLINE0);
	} else {
		dpu_interrupt_disable(idle_ctrl->dd_done_irq);
		dpu_interrupt_disable(idle_ctrl->dd_overflow_irq);
	}
}

static int do_cfg_ready(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_hw_ctl_top *hw_ctl_top;
	int ret = 0;

	hw_scene_ctl = get_scene_ctl_hw_res(idle_ctx);
	hw_ctl_top = idle_ctx->dpu_kms->virt_ctrl.hw_ctl_top;
	if (!hw_scene_ctl || !hw_ctl_top) {
		IDLE_ERROR("hw_scene_ctl or hw_ctl_top is null\n");
		return -EINVAL;
	}
	hw_scene_ctl->ops.cfg_ready_update(&hw_scene_ctl->hw, NEED_UPDT_EN,
			dpu_get_tui_state());
	hw_ctl_top->ops.top_ctl_cfg_rdy(&hw_ctl_top->hw,
			hw_scene_ctl->hw.blk_id, dpu_get_tui_state());
	ret = dpu_wait_irq_signal(idle_ctx, ONE_FRAME_TIME_MS, INTR_ONLINE0_CFG_RDY);
	if (ret) {
		dsc_wb_top_dbg_dump(&idle_ctx->dpu_kms->virt_ctrl.hw_wb_top->hw);
		IDLE_ERROR("wait cfg rdy clr failed\n");
		return ret;
	}

	IDLE_DEBUG("cfg ready succ\n");
	return ret;
}

static int wait_wb_done(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_video_idle_ctrl *idle_ctrl;
	struct dpu_idle_display_info *disp_info;
	struct dpu_hw_intr *hw_intr;
	int tmg_underflow;
	int dd_overflow;
	int ret = 0;

	disp_info = idle_ctx->curr_disp_info;

	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;

	hw_intr = idle_ctx->intr_ctx->hw_intr;

	ret = dpu_wait_irq_signal(idle_ctx, ONE_FRAME_TIME_MS,
			idle_ctrl->dd_done_intr_id);
	if (ret) {
		dpu_idle_status_dump();
		dsc_wb_top_dbg_dump(&idle_ctx->dpu_kms->virt_ctrl.hw_wb_top->hw);
		dpu_hw_intr_irq_status_dump(&hw_intr->hw);
		dump_smmu_sid_err_regs();

		tmg_underflow = hw_intr->ops.raw_get(&hw_intr->hw, INTR_ONLINE0_FRM_TIMING_UNDERFLOW);
		dd_overflow = hw_intr->ops.raw_get(&hw_intr->hw, idle_ctrl->dd_overflow_intr_id);
		if (tmg_underflow) {
			IDLE_INFO("dscw faild, because of tmging underflow.\n");
			hw_intr->ops.status_clear(&hw_intr->hw, INTR_ONLINE0_FRM_TIMING_UNDERFLOW);
		} else {
			IDLE_ERROR("wait dscw frm done timeout. ovflow:%d.\n", dd_overflow);
			hw_intr->ops.status_clear(&hw_intr->hw, idle_ctrl->dd_overflow_intr_id);
		}

		return ret;
	}

	IDLE_DEBUG("wait dscw frm done succ\n");
	return ret;
}

static int dsc_self_refresh_prepare(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_video_idle_ctrl *idle_ctrl;
	struct dpu_idle_display_info *disp_info;
	struct dpu_dscw_cfg dscw_cfg = {0};
	int ret;
	u32 idle_policy;
	struct drm_crtc *crtc;

	disp_info = idle_ctx->curr_disp_info;
	idle_policy = disp_info->idle_policy;
	crtc = disp_info->crtc;

	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;
	if (!idle_ctrl) {
		IDLE_ERROR("idle_ctrl is null");
		return -EINVAL;
	}

	if (!idle_ctrl->dd_done_irq) {
		IDLE_ERROR("dsc wb irq not ready\n");
		return -EINVAL;
	}
	/* dd_overflow is optional for debug path */
	dpu_dsc_wb_enable_irqs(idle_ctrl, true);

	if (idle_policy & IDLE_ISR_OFF) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, false);
		IDLE_DEBUG("IDLE_ISR_OFF\n");
	}

#if IS_ENABLED(CONFIG_XRING_SLC)
	if (g_dpu_dscwr_slc_enable) {
		DPU_DEBUG("enable dscwr slc, partid %d\n", PARTID_DPU);
		slc_enable(PARTID_DPU);
	}
#endif

	dscw_cfg.sel = DPU_DSCW_TYPE_DSC;
	dscw_cfg.stride = idle_ctrl->buf_stride;
	dscw_cfg.hsize = idle_ctrl->buf_stride;
	dscw_cfg.vsize = idle_ctrl->height;
	dscw_cfg.base_addr_offset = 0;
	dscw_cfg.sbs_mode = idle_ctrl->is_dual_port;
	dscw_cfg.buf_addr_info.paddr = idle_ctrl->buf_paddr;
	dscw_cfg.buf_addr_info.iova = idle_ctrl->iova_dom.iova;
	dscw_cfg.buf_addr_info.tlb_pa = idle_ctrl->iova_dom.tlb_pa;
	dscw_cfg.use_cmdlist = false;
	dscw_cfg.slc_en = g_dpu_dscwr_slc_enable;
	dpu_dscw_commit(crtc, &dscw_cfg);
	dsc_wb_top_dbg_enable(&idle_ctx->dpu_kms->virt_ctrl.hw_wb_top->hw, true);

	ret = do_cfg_ready(idle_ctx);
	if (ret) {
		IDLE_ERROR("do cfg ready failed\n");
		goto idle_exit;
	}

	if (atomic_read(&idle_ctx->need_active) > 0)
		goto idle_exit;

	ret = wait_wb_done(idle_ctx);
	if (ret)
		goto idle_exit;

idle_exit:
	/* interrupts of dscw are done, disable handlers */
	dpu_dsc_wb_enable_irqs(idle_ctrl, false);
	dsc_wb_top_dbg_enable(&idle_ctx->dpu_kms->virt_ctrl.hw_wb_top->hw, false);
	if (atomic_read(&idle_ctx->need_active) > 0) {
		IDLE_DEBUG("new frame comes, need stop idle process\n");
		ret = -EINTR;
	}
	if (ret) {
#if IS_ENABLED(CONFIG_XRING_SLC)
		if (g_dpu_dscwr_slc_enable) {
			DPU_DEBUG("bypass dscwr slc, partid %d\n", PARTID_DPU);
			slc_bypass(PARTID_DPU);
		}
#endif
		if (idle_policy & IDLE_ISR_OFF)
			dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, true);
	}
	return ret;
}

static int gpu_self_refresh_prepare(struct dpu_idle_ctx *idle_ctx)
{
	struct drm_crtc_state *crtc_state;
	union idle_res_info *res_info;
	u32 layer_count;
	struct drm_crtc *crtc;

	crtc = idle_ctx->curr_disp_info->crtc;

	res_info = &idle_ctx->res_info;
	crtc_state = crtc->state;
	if (!crtc_state) {
		IDLE_ERROR("crtc_state is null\n");
		return -EINVAL;
	}

	layer_count = hweight32(crtc_state->plane_mask);
	if (layer_count > 1) {
		res_info->value = 0;
		res_info->bits.idle_type = VIDEO_GPU_IDLE;
		res_info->bits.need_gpu_comp = 1;
		IDLE_DEBUG("notify hwc, info:%#x\n", res_info->value);
		dpu_crtc_intr_event_queue(crtc, dpu_idle_event_notify);

		/*
		 * this is right return,
		 * wait for next enter gpu composer ok, then this func will return 0
		 */
		return -EAGAIN;
	}
	return 0;
}

int dpu_video_idle_prepare(struct dpu_idle_ctx *idle_ctx)
{
	u32 idle_policy;

	idle_policy = idle_ctx->curr_disp_info->idle_policy;

	if (idle_policy & IDLE_SELF_FLUSH_WITH_DSC)
		return dsc_self_refresh_prepare(idle_ctx);
	else if (idle_policy & IDLE_SELF_FLUSH_WITH_GPU)
		return gpu_self_refresh_prepare(idle_ctx);
	return 0;
}

static int unmount_scene_ctrl(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_crtc_state *dpu_crtc_state;
	struct dpu_virt_pipeline *pipeline;
	struct drm_crtc_state *crtc_state;
	struct dpu_crtc *dpu_crtc;
	u32 mixer_mask = 0;
	u32 rch_mask = 0;
	struct drm_crtc *crtc;

	crtc = idle_ctx->curr_disp_info->crtc;
	dpu_crtc = to_dpu_crtc(crtc);
	crtc_state = crtc->state;
	dpu_crtc_state = to_dpu_crtc_state(crtc_state);

	hw_scene_ctl = get_scene_ctl_hw_res(idle_ctx);
	pipeline = &idle_ctx->dpu_kms->virt_pipeline[drm_crtc_index(crtc)];
	if (!hw_scene_ctl || !pipeline) {
		IDLE_ERROR("hw_scene_ctl or pipeline is null\n");
		return -EINVAL;
	}
	hw_scene_ctl->ops.rch_mount(&hw_scene_ctl->hw, 0x0);
	hw_scene_ctl->ops.outctrl_mount(&hw_scene_ctl->hw, false);

	for (int i = 0; i < RCH_MAX; i++) {
		if (pipeline->working_state.rch[i])
			rch_mask |= BIT(i);
	}
	dpu_hw_cmdlist_enable(rch_mask, false);

	mixer_mask = BIT(dpu_crtc->hw_mixer->hw.blk_id + RCH_MAX);
	dpu_hw_cmdlist_enable(mixer_mask, false);

	IDLE_DEBUG("frame:%llu rch_mask:0x%x mixer_mask:0x%x\n",
			dpu_crtc_state->frame_no, rch_mask, mixer_mask);
	return 0;
}

static int dsc_self_refresh_commit(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_dscr_cfg dscr_cfgs[DPU_DSCR_HW_TYPE_MAX] = {0};
	struct dpu_idle_display_info *disp_info;
	struct dpu_video_idle_ctrl *idle_ctrl;
	struct dpu_dscr_cfg *dsc_rdma_cfg;
	union idle_res_info *res_info;
	struct drm_crtc *crtc;
	u32 idle_policy;
	u32 power_mask;
	int ret = 0;

	disp_info = idle_ctx->curr_disp_info;
	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;
	if (!idle_ctrl) {
		IDLE_ERROR("idle_ctrl is null\n");
		return -EINVAL;
	}
	idle_policy = disp_info->idle_policy;
	crtc = disp_info->crtc;

	dsc_rdma_cfg = &dscr_cfgs[DPU_DSCR_HW_TYPE_DD];
	dsc_rdma_cfg->sel = DPU_DSCR_TYPE_DSC;
	dsc_rdma_cfg->stride = idle_ctrl->buf_stride;
	dsc_rdma_cfg->width = idle_ctrl->buf_stride;
	dsc_rdma_cfg->height = idle_ctrl->height;
	dsc_rdma_cfg->base_addr_offset = 0;
	dsc_rdma_cfg->buf_addr_info.paddr = idle_ctrl->buf_paddr;
	dsc_rdma_cfg->buf_addr_info.iova = idle_ctrl->iova_dom.iova;
	dsc_rdma_cfg->buf_addr_info.tlb_pa = idle_ctrl->iova_dom.tlb_pa;
	dsc_rdma_cfg->sbs_mode = idle_ctrl->is_dual_port;
	dsc_rdma_cfg->dsi_port = idle_ctrl->dsi_port == TMG_DSI0 ? 0 : 1;
	dsc_rdma_cfg->use_cmdlist = false;
	dsc_rdma_cfg->slc_en = g_dpu_dscwr_slc_enable;
	dsc_rdma_cfg->is_dirty = true;
	dpu_dscr_commit(crtc, dscr_cfgs);
	IDLE_DEBUG("IDLE_DSCR_COMMIT\n");

	ret = unmount_scene_ctrl(idle_ctx);
	if (ret) {
		IDLE_ERROR("unmount scene ctrl failed\n");
		goto error;
	}
	IDLE_DEBUG("IDLE_UNMOUNT_SCENE_CTRL\n");

	ret = do_cfg_ready(idle_ctx);
	if (ret) {
		IDLE_ERROR("do cfg ready failed\n");
		goto error;
	}
	IDLE_DEBUG("IDLE_CFG_READY\n");

	power_mask = get_crtc_desired_power_mask(idle_ctx->dpu_kms, crtc);
	if ((idle_policy & IDLE_P1_POWER_OFF) && (power_mask & BIT(DPU_PARTITION_1)))
		dpu_clk_ctrl_on_demand(idle_ctx, DPU_PARTITION_1, false);

	if (idle_policy & IDLE_P1_POWER_OFF)
		dpu_core_perf_sram_lp_disable(idle_ctx->dpu_kms->core_perf);

	dpu_idle_power_disable(idle_ctx);
	IDLE_DEBUG("IDLE_POWER_OFF\n");

	res_info = &idle_ctx->res_info;
	res_info->value = 0;
	res_info->bits.idle_type = VIDEO_DSC_IDLE;
	res_info->bits.need_dvfs = 1;
	IDLE_DEBUG("notify hwc. info:%#x\n", res_info->value);
	dpu_crtc_intr_event_queue(crtc, dpu_idle_event_notify);
	IDLE_DEBUG("IDLE_NOTIFY_DVFS\n");
	return 0;

error:
	dpu_video_idle_exit(idle_ctx);
	return ret;
}

static int gpu_self_refresh_commit(struct dpu_idle_ctx *idle_ctx)
{
	union idle_res_info *res_info;
	u32 idle_policy;
	struct drm_crtc *crtc;

	crtc = idle_ctx->curr_disp_info->crtc;
	idle_policy = idle_ctx->curr_disp_info->idle_policy;
	if (idle_policy & IDLE_ISR_OFF) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, false);
		IDLE_DEBUG("IDLE_ISR_OFF\n");
	}

	res_info = &idle_ctx->res_info;
	res_info->value = 0;
	res_info->bits.idle_type = VIDEO_GPU_IDLE;
	res_info->bits.need_dvfs = 1;
	IDLE_DEBUG("notify hwc, info:%#x\n", res_info->value);
	dpu_crtc_intr_event_queue(crtc, dpu_idle_event_notify);
	IDLE_DEBUG("IDLE_NOTIFY_DVFS\n");
	return 0;
}

int dpu_video_idle_enter(struct dpu_idle_ctx *idle_ctx)
{
	u32 idle_policy = idle_ctx->curr_disp_info->idle_policy;

	if (idle_policy & IDLE_SELF_FLUSH_WITH_DSC)
		return dsc_self_refresh_commit(idle_ctx);
	else if (idle_policy & IDLE_SELF_FLUSH_WITH_GPU)
		return gpu_self_refresh_commit(idle_ctx);
	return 0;
}

static void dsc_self_refresh_exit(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_idle_display_info *disp_info;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_video_idle_ctrl *idle_ctrl;
	u32 power_mask;
	u32 idle_policy;
	struct drm_crtc *crtc;

	disp_info = idle_ctx->curr_disp_info;
	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;
	if (!idle_ctrl) {
		IDLE_ERROR("idle_ctrl is null\n");
		return;
	}
	idle_policy = disp_info->idle_policy;
	crtc = disp_info->crtc;

	dpu_idle_power_enable(idle_ctx);
	power_mask = get_crtc_desired_power_mask(idle_ctx->dpu_kms, crtc);
	if ((idle_policy & IDLE_P1_POWER_OFF) && (power_mask & BIT(DPU_PARTITION_1)))
		dpu_clk_ctrl_on_demand(idle_ctx, DPU_PARTITION_1, true);
	IDLE_DEBUG("IDLE_POWER_ON\n");

	hw_scene_ctl = get_scene_ctl_hw_res(idle_ctx);
	if (hw_scene_ctl) {
		hw_scene_ctl->ops.dsc_rdma_mount(&hw_scene_ctl->hw, 0x0);
		IDLE_DEBUG("IDLE_UNMOUNT_DSCR\n");
		hw_scene_ctl->ops.outctrl_mount(&hw_scene_ctl->hw, true);
		IDLE_DEBUG("IDLE_MOUNT_SCENE_CTRL\n");
	}

#if IS_ENABLED(CONFIG_XRING_SLC)
	if (g_dpu_dscwr_slc_enable) {
		DPU_DEBUG("bypass dscwr slc, partid %d\n", PARTID_DPU);
		slc_bypass(PARTID_DPU);
	}
#endif

	if (idle_policy & IDLE_ISR_OFF) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, true);
		IDLE_DEBUG("IDLE_ISR_ON\n");
	}

	if (idle_policy & IDLE_P1_POWER_OFF)
		dpu_core_perf_sram_lp_enable(idle_ctx->dpu_kms->core_perf);
}

static void gpu_self_refresh_exit(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_idle_display_info *disp_info;
	struct dpu_video_idle_ctrl *idle_ctrl;
	u32 idle_policy;
	struct drm_crtc *crtc;

	disp_info = idle_ctx->curr_disp_info;
	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;
	if (!idle_ctrl) {
		IDLE_ERROR("idle_ctrl is null\n");
		return;
	}
	idle_policy = disp_info->idle_policy;
	crtc = disp_info->crtc;

	if ((idle_policy & IDLE_ISR_OFF)) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, true);
		IDLE_DEBUG("IDLE_ISR_ON\n");
	}
}

void dpu_video_idle_exit(struct dpu_idle_ctx *idle_ctx)
{
	u32 idle_policy = idle_ctx->curr_disp_info->idle_policy;

	if (idle_policy & IDLE_SELF_FLUSH_WITH_DSC)
		dsc_self_refresh_exit(idle_ctx);
	if (idle_policy & IDLE_SELF_FLUSH_WITH_GPU)
		gpu_self_refresh_exit(idle_ctx);
}

void dpu_video_idle_status_dump(struct dpu_idle_ctx *idle_ctx)
{

}

static u32 get_dsi_port(struct dsi_display_info *pinfo)
{
	return pinfo->is_dual_port ? TMG_DSI0 | TMG_DSI1 : BIT(pinfo->dsi_id);
}

static int dpu_mmu_buffer_map(struct dpu_video_idle_ctrl *idle_ctrl)
{
	return dksm_iommu_cma_buffer_map(&idle_ctrl->iova_dom, idle_ctrl->buf_paddr, idle_ctrl->buf_size);
}

static void dpu_mmu_buffer_unmap(struct dpu_video_idle_ctrl *idle_ctrl)
{
	dksm_iommu_cma_buffer_unmap(&idle_ctrl->iova_dom);
}

int dpu_video_idle_init(struct dpu_idle_ctx *idle_ctx, u32 display_type)
{
	struct dpu_video_idle_ctrl *idle_ctrl;
	struct dpu_idle_display_info *disp_info;
	struct dsi_display_info *pinfo;
	u32 buf_size;
	int ret;

	if (!idle_ctx || display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid param idle_ctx:%p, display_type:%d\n", idle_ctx, display_type);
		return -EINVAL;
	}

	disp_info = &idle_ctx->dsi_display_infos[display_type];

	idle_ctrl = kzalloc(sizeof(struct dpu_video_idle_ctrl), GFP_KERNEL);
	if (!idle_ctrl) {
		IDLE_ERROR("alloc idle ctrl failed\n");
		return -ENOMEM;
	}
	idle_ctrl->dd_done_intr_id = -1;
	idle_ctrl->dd_overflow_intr_id = -1;

	pinfo = disp_info->pinfo;
	idle_ctrl->is_dual_port = pinfo->is_dual_port;
	idle_ctrl->dsi_port = get_dsi_port(pinfo);
	idle_ctrl->width = pinfo->hdisplay;
	idle_ctrl->height = pinfo->vdisplay;
	idle_ctrl->format = pinfo->dsc_en ?
			POSTPIPE_PACK_FMT_DSC_BYTE : POSTPIPE_PACK_FMT_RGB888;

	idle_ctrl->buf_stride = DSC_WB_HSIZE(idle_ctrl->width, idle_ctrl->format);
	if (idle_ctrl->is_dual_port)
		idle_ctrl->buf_stride *= 2;

	buf_size = idle_ctrl->buf_stride * idle_ctrl->height;
	idle_ctrl->buf_size = ALIGN(buf_size, DSC_BUFFER_ALIGN);

	idle_ctrl->buf_vaddr = dksm_mem_pool_alloc(idle_ctrl->buf_size, &idle_ctrl->buf_paddr, DKSMBILL_CALLER_IOMMU);
	if (!idle_ctrl->buf_vaddr) {
		IDLE_ERROR("alloc buffer failed, size:%u\n", idle_ctrl->buf_size);
		ret = -ENOMEM;
		goto error;
	}

	ret = dpu_mmu_buffer_map(idle_ctrl);
	if (ret) {
		IDLE_ERROR("mmu map failed\n");
		goto error;
	}

	disp_info->priv = idle_ctrl;
	idle_ctrl->idle_ctx = idle_ctx;

	dpu_dsc_wb_register_irqs(idle_ctrl, idle_ctx->intr_ctx);

	IDLE_DEBUG("is_dual_port:%d, dsi_port:0x%x width:%u, height:%u, format:%u\n",
		idle_ctrl->is_dual_port, idle_ctrl->dsi_port,
		idle_ctrl->width, idle_ctrl->height, idle_ctrl->format);
	IDLE_DEBUG("[buffer message]: stride:%u, size:%u, vaddr:0x%p, paddr:0x%llx\n",
		idle_ctrl->buf_stride, idle_ctrl->buf_size,
		idle_ctrl->buf_vaddr, idle_ctrl->buf_paddr);
	return 0;

error:
	if (idle_ctrl->buf_vaddr)
		dksm_mem_pool_free(idle_ctrl->buf_vaddr, idle_ctrl->buf_paddr, idle_ctrl->buf_size, DKSMBILL_CALLER_IOMMU);
	kfree(idle_ctrl);
	return ret;
}

void dpu_video_idle_deinit(struct dpu_idle_ctx *idle_ctx, u32 display_type)
{
	struct dpu_video_idle_ctrl *idle_ctrl;
	struct dpu_idle_display_info *disp_info;

	if (!idle_ctx || display_type >= DSI_DISPLAY_MAX) {
		IDLE_ERROR("invalid param idle_ctx:%p, display_type:%d\n", idle_ctx, display_type);
		return;
	}

	disp_info = &idle_ctx->dsi_display_infos[display_type];
	idle_ctrl = (struct dpu_video_idle_ctrl *)disp_info->priv;
	if (!idle_ctrl) {
		IDLE_ERROR("idle_ctrl is null\n");
		return;
	}

	dpu_mmu_buffer_unmap(idle_ctrl);
	dksm_mem_pool_free(idle_ctrl->buf_vaddr,
			idle_ctrl->buf_paddr, idle_ctrl->buf_size, DKSMBILL_CALLER_IOMMU);
	kfree(disp_info->priv);
	disp_info->priv = NULL;
}
