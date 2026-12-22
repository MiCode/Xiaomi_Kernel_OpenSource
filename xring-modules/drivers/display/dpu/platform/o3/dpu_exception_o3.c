// SPDX-License-Identifier: GPL-2.0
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

#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <drm/drm_device.h>

#include <soc/xring/ddr_devfreq.h>
#include <fcm_acpu_address_map.h>

#include "dpu_log.h"
#include "dpu_osal.h"
#include "dpu_exception.h"
#include "dpu_intr_core.h"
#include "dpu_crtc.h"
#include "dpu_trace.h"
#include "dpu_cmdlist.h"
#include "dpu_idle_helper.h"

static struct dpu_hw_blk_reg_map g_xctrl_ddr = {
	.paddr = ACPU_XCTRL_DDR_CRG,
	.size = ACPU_XCTRL_DDR_CRG_SIZE,
};

u32 dpu_get_ddr_temperature_max_vote(void)
{
	unsigned int ddr_freq_limit = 0;

	ddr_get_temperature_vote_max(&ddr_freq_limit);
	return ddr_freq_limit;
}

void dpu_ddr_dvfs_ok_dump(struct dpu_ddr_dvfsok_info *ddr_dvfsok_info)
{
	DPU_INFO("dvfsok tout cnt %u, lasttime %llu us\n",
			ddr_dvfsok_info->count, ktime_to_us(ddr_dvfsok_info->timestamp));
}

static irqreturn_t dpu_ddr_dvfsok_timeout_handler(int irq, void *data)
{
	struct drm_device *drm_dev;
	struct dpu_kms *kms;

	WRITE_AFTER_READ_REG(&g_xctrl_ddr, 0x1004,
		1 << 1,
		0x00000002);

	drm_dev = (struct drm_device *)data;
	kms = to_dpu_kms(drm_dev);

	kms->ddr_dvfsok_info->count++;
	kms->ddr_dvfsok_info->timestamp = ktime_get();

	DVFSOK_DEBUG("dvfs ok tout happen\n");

	return IRQ_HANDLED;
}

int dpu_dvfs_ok_init(struct dpu_kms *dpu_kms)
{
	struct drm_device *drm_dev;
	int ret = 0;
	int irq;

	drm_dev = dpu_kms->drm_dev;
	if (!drm_dev) {
		DPU_ERROR("invalid parameters\n");
		return -1;
	}

	dpu_kms->ddr_dvfsok_info = devm_kzalloc(drm_dev->dev, sizeof(struct dpu_ddr_dvfsok_info), GFP_KERNEL);
	if (!dpu_kms->ddr_dvfsok_info)
		return -ENOMEM;

	if (!g_xctrl_ddr.vaddr)
		REG_MAP(g_xctrl_ddr.vaddr, g_xctrl_ddr.paddr, g_xctrl_ddr.size);

	irq = of_irq_get_byname(drm_dev->dev->of_node, "dvfsok_timeout");
	if (irq <= 0) {
		DPU_ERROR("failed to get dvfsok_timeout\n");
		return -1;
	}

	ret = request_irq(irq, dpu_ddr_dvfsok_timeout_handler,
				IRQF_SHARED, "dvfsok_timeout", drm_dev);
	if (ret < 0) {
		DPU_ERROR("failed request, ret=%d\n", ret);
		return ret;
	}

	dpu_kms->ddr_dvfsok_info->irq_no = irq;

	return 0;
}

int dpu_dvfs_ok_deinit(struct dpu_kms *dpu_kms)
{
	struct drm_device *drm_dev;

	drm_dev = dpu_kms->drm_dev;
	if (!drm_dev) {
		DPU_ERROR("invalid parameters\n");
		return -1;
	}

	if (g_xctrl_ddr.vaddr)
		REG_UNMAP(g_xctrl_ddr.vaddr);

	free_irq(dpu_kms->ddr_dvfsok_info->irq_no, drm_dev);

	return 0;
}

void dbg_pslv_irq_enable(struct dpu_kms *dpu_kms,
		struct drm_crtc *crtc)
{
	/* not support on O3 yet */
}

void dbg_pslv_irq_disable(struct drm_crtc *crtc, enum dpu_intr_type intr_type)
{
	/* not support on O3 yet */
}

void dbg_pslv_irq_clear(struct drm_crtc *crtc, enum dpu_intr_type intr_type)
{
	/* not support on O3 yet */
}

void dpu_dbg_irq_register(struct dpu_intr_context *intr_ctx,
	struct dpu_dbg_irq_work *irq_work)
{
	if (!intr_ctx)
		return;

	irq_work->p1_rdma_irq = dpu_interrupt_register(intr_ctx,
			"part1_rdma_dbg", dpu_dfx_irq_handler, irq_work);
	irq_work->p2_rdma_irq = dpu_interrupt_register(intr_ctx,
			"part2_rdma_dbg", dpu_dfx_irq_handler, irq_work);
	irq_work->wb_dbg_irq = dpu_interrupt_register(intr_ctx,
			"wdma_dbg", dpu_dfx_irq_handler, irq_work);
	irq_work->cmdlist_dbg_irq = dpu_interrupt_register(intr_ctx,
			"cmdlist_dbg", dpu_dfx_irq_handler, irq_work);

	/* todo: dsc_rdma_dbg & ctl_dbg_int */

	irq_work->wait_tout_irq = dpu_interrupt_register(intr_ctx,
			"wait_tout", dpu_dfx_underflow_irq_handler, irq_work);
}

void dpu_dbg_irq_enable(struct dpu_dbg_irq_work *irq_work,
	enum dpu_intr_type intr_type, bool enable)
{
	if (enable) {
		dpu_interrupt_enable(irq_work->p1_rdma_irq, intr_type);
		dpu_interrupt_enable(irq_work->p2_rdma_irq, intr_type);
		dpu_interrupt_enable(irq_work->wb_dbg_irq, intr_type);
		dpu_interrupt_enable(irq_work->cmdlist_dbg_irq, intr_type);
		dpu_interrupt_enable(irq_work->wait_tout_irq, intr_type);
	} else {
		dpu_interrupt_disable(irq_work->p1_rdma_irq);
		dpu_interrupt_disable(irq_work->p2_rdma_irq);
		dpu_interrupt_disable(irq_work->wb_dbg_irq);
		dpu_interrupt_disable(irq_work->cmdlist_dbg_irq);
		dpu_interrupt_disable(irq_work->wait_tout_irq);
	}
}

void dpu_kms_clear_screen_with_bg_color(struct dpu_virt_pipeline *virt_pipe,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_crtc_state *dpu_cstate;
	struct mixer_color_cfg bg_color;
	u32 screen_width;
	u32 screen_height;
	u32 channel_mask;
	int ret;

	if (!virt_pipe || !crtc_state || !crtc_state->crtc) {
		DPU_ERROR("invalid parameter %pK %pK\n", virt_pipe, crtc_state);
		return;
	}

	hw_scene_ctl = virt_pipe->hw_scene_ctl;
	hw_ctl_top = virt_pipe->hw_ctl_top;
	dpu_cstate = to_dpu_crtc_state(crtc_state);
	hw_mixer = to_dpu_crtc(crtc_state->crtc)->hw_mixer;

	screen_width = dpu_cstate->base.mode.hdisplay;
	screen_height = dpu_cstate->base.mode.vdisplay;

	if (hw_mixer) {
		/* disable cmdlist cmps channel first */
		channel_mask = BIT(hw_mixer->hw.blk_id + RCH_MAX);
		dpu_hw_cmdlist_enable(channel_mask, false);

		hw_mixer->ops.reset(&hw_mixer->hw, DIRECT_WRITE);
		hw_mixer->ops.output_size_config(&hw_mixer->hw,
				screen_width, screen_height, DIRECT_WRITE);

		bg_color.a = 0x0;
		bg_color.r = 0x0;
		bg_color.g = 0x0;
		bg_color.b = 0x0;
		hw_mixer->ops.bg_color_config(&hw_mixer->hw, &bg_color,
				DIRECT_WRITE);
	} else {
		DPU_ERROR("hw_mixer is null\n");
	}

	if (hw_scene_ctl) {
		atomic_set(&virt_pipe->cfg_done_flag, 0);
		hw_scene_ctl->ops.rch_mount(&hw_scene_ctl->hw, 0x0);
		hw_scene_ctl->ops.wb_mount(&hw_scene_ctl->hw, 0x0, 0x0);
		hw_scene_ctl->ops.cfg_ready_update(&hw_scene_ctl->hw,
				NEED_UPDT_EN, dpu_get_tui_state());
		hw_ctl_top->ops.top_ctl_cfg_rdy(&hw_ctl_top->hw,
			hw_scene_ctl->hw.blk_id, dpu_get_tui_state());
		hw_scene_ctl->ops.first_frame_start(&hw_scene_ctl->hw);
		virt_pipe->sw_start_frame_no = dpu_cstate->frame_no;
		virt_pipe->sw_start_time = ktime_get();

		ret = wait_event_timeout(virt_pipe->cfg_done_wq,
				atomic_read(&virt_pipe->cfg_done_flag) != 0,
				msecs_to_jiffies(virt_pipe->frame_duration_ms));
		if (!ret) {
			DPU_WARN("failed to restart display with background color\n");
		} else {
			virt_pipe->sw_clear_flag = false;
			/* need enable tmg doze after tmg startup */
			virt_pipe->sw_start_flag = true;
			DPU_INFO("success restart display with background color\n");
		}
	} else {
		DPU_ERROR("hw_scene_ctl is null\n");
	}
}

bool dpu_check_cfg_rdy_hw_status(struct dpu_virt_pipeline *virt_pipe)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_hw_ctl_top *hw_ctl_top;
	bool status = false;

	hw_ctl_top = virt_pipe->hw_ctl_top;
	hw_scene_ctl = virt_pipe->hw_scene_ctl;

	if (hw_scene_ctl && hw_ctl_top && hw_ctl_top->ops.top_ctl_cfg_rdy_status)
		status = hw_ctl_top->ops.top_ctl_cfg_rdy_status(&hw_ctl_top->hw,
				hw_scene_ctl->hw.blk_id, dpu_get_tui_state());

	return status;
}

void dpu_video_mode_cfg_timeout_recovery(struct drm_crtc *crtc,
		struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;

	DPU_INFO("[video mode] %s display error, need dpu subsys reset",
			dsi_display_type_name_get(display));
	dpu_subsys_reset_notify(crtc, display);
}

void dpu_exception_process(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc,
		struct drm_crtc_state *crtc_state,
		struct dsi_display *display)
{
	bool already_reset = false;
	int ret;

	if ((atomic_read(&pipeline->underflow_flag) != 1) &&
			(atomic_read(&pipeline->vsync_flag) != 1) &&
			(atomic_read(&pipeline->cfg_done_flag) != 1)) {
		DPU_INFO("[CRTC:%d:%s] frame_no: %llu te check beg\n",
				crtc->base.id, crtc->name, to_dpu_crtc_state(crtc_state)->frame_no);
		ret = dsi_panel_te_check_trylock(display->panel);
		if (ret || display->is_te_tout || dsi_display_tmg_status_check(crtc_state)) {
			DSI_ERROR("%s display double check te ret %d\n",
					dsi_display_type_name_get(display), ret);
			dpu_subsys_reset_notify(crtc, display);
			already_reset = true;
		}
		DPU_INFO("[CRTC:%d:%s] frame_no: %llu te check end\n",
				crtc->base.id, crtc->name, to_dpu_crtc_state(crtc_state)->frame_no);
	}
	if (!already_reset)
		dpu_update_cfg_timeout_count(crtc_state, crtc, true);
}
