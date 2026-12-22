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

#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/export.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <soc/xring/xr-clk-provider.h>
#include <soc/xring/doze.h>
#include <soc/xring/ddr_devfreq.h>
#include <drm/drm_atomic_helper.h>
#include "dpu_core_perf.h"
#include "dpu_res_mgr.h"
#include "dpu_intr_core.h"
#include "dsi_encoder.h"
#include "dpu_trace.h"
#include "dpu_flow_ctrl.h"
#include "dpu_plane.h"
#include "dpu_crtc.h"
#include "dpu_hw_lpctrl.h"
#include "dpu_hw_dvfs_ops.h"
#include "dpu_cmdlist_node.h"
#include "dpu_cmdlist.h"

#if defined(CONFIG_DEBUG_FS)
void dpu_core_perf_show(struct seq_file *seq, struct dpu_core_perf *core_perf)
{
	int i;

	seq_printf(seq, "curr_profile: %d\n", core_perf->curr_profile);
	seq_puts(seq, "core_perf vote status:\n");
	for (i = 0; i < DPU_CORE_PERF_CHANNEL_MAX_NUM; i++)
		seq_printf(seq, "     channel %d: status %s, profile id %u\n",
				i,
				core_perf->vote_status[i] ?  " on" : "off",
				core_perf->vote_level[i]);

	seq_puts(seq, "\ncore_perf write guide:\n");
	seq_puts(seq, "echo [channel] [vote_on] [profile_id] > core_perf\n");
	seq_puts(seq, "@channel: 0 debug channel, 1 hwc channel\n");
	seq_puts(seq, "@vote_on: 1 means vote on, 0 means vote off\n");
	seq_puts(seq, "@profile_id: 0, 1, 2, 3, 4, 6 maps to 055, 060, 065, 075, 080, lowtemp\n");
}
#endif

void dpu_clk_debugfs_register(struct dpu_kms *kms,
		struct dentry *debug_root)
{
	/* Not used for F3 */
}

static void do_dpu_core_perf_lpctrl_init(struct dpu_core_perf *core_perf)
{
	struct dpu_core_perf_ctrl *perf_ctrl = &core_perf->perf_ctrl;

	perf_ctrl->lp_ctrl = DPU_LP_IDLE_CTRL_ENABLE |
			DPU_LP_AUTO_CG_ENABLE |
			DPU_LP_DOZE_ENABLE |
			DPU_LP_HW_DVFS_ENABLE |
			DPU_LP_DEEPLP11_CTRL_ENABLE |
			DPU_LP_SRAM_LP_ENABLE |
			DPU_LP_FRAME_POWER_CTRL_ENABLE;

	PERF_INFO("lp_ctrl is 0x%x\n", perf_ctrl->lp_ctrl);
}

static bool do_dpu_core_perf_lpctrl_enabled(
		struct dpu_core_perf *core_perf, u32 feature)
{
	struct dpu_core_perf_ctrl *perf_ctrl = &core_perf->perf_ctrl;

	return !!(perf_ctrl->lp_ctrl & feature);
}

static int get_dvfs_profile_table_idx(int profile_id)
{
	switch (profile_id) {
	case DPU_PROFILE_0:
		return DVFS_PROFILE_055;
	case DPU_PROFILE_1:
		return DVFS_PROFILE_060;
	case DPU_PROFILE_2:
		return DVFS_PROFILE_065;
	case DPU_PROFILE_3:
		return DVFS_PROFILE_075;
	case DPU_PROFILE_4:
		return DVFS_PROFILE_080;
	case DPU_PROFILE_LOWTEMP:
		return DVFS_PROFILE_080_LOW_TEMP;
	default:
		break;
	}

	return -EINVAL;
}

static void do_dpu_core_perf_clk_init(struct dpu_core_perf *core_perf)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dsi_display_info *info;
	int profile_table_idx;
	u32 init_profile;

	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	get_dsi_dsc_info(core_perf->dpu_kms->drm_dev, &core_perf->dsi_info);
	info = core_perf->dsi_info;
	if (!info) {
		PERF_INFO("invalid dsi display info\n");
		return;
	}

	init_profile = info->boot_up_profile;
	if ((core_perf->curr_profile > DPU_CORE_PERF_INVALID_PROFILE_ID &&
			core_perf->curr_profile < DPU_PROFILE_MAX_NUM) ||
			core_perf->curr_profile == DPU_PROFILE_LOWTEMP) {
		init_profile = core_perf->curr_profile;
		PERF_DEBUG("restore profile:%d\n", init_profile);
	}

	profile_table_idx = get_dvfs_profile_table_idx(init_profile);
	if (profile_table_idx < 0) {
		PERF_ERROR("invalid profile id %d\n", init_profile);
		return;
	}

	dpu_hw_dvfs_mgr_clk_init(dvfs_mgr, profile_table_idx);
}

static void do_dpu_core_perf_clk_deinit(struct dpu_core_perf *core_perf)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;

	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	dpu_hw_dvfs_mgr_clk_deinit(dvfs_mgr);
}

static int do_dpu_core_perf_base_profile_update(struct dpu_core_perf *core_perf,
		u32 profile_id)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	int profile_table_idx;

	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	/* profile_id should be mapped to dvfs profile table index */
	profile_table_idx = get_dvfs_profile_table_idx(profile_id);

	if (profile_table_idx < 0) {
		DPU_ERROR("dvfs profile %d is invalid\n", profile_id);
		return -EINVAL;
	}

	return dpu_hw_dvfs_base_profile_update(dvfs_mgr, profile_table_idx);
}

static void do_dpu_core_perf_idle_profile_update(struct dpu_core_perf *core_perf,
		u32 frame_rate)
{
	struct dpu_hw_dvfs_mgr *hw_dvfs_mgr;
	static u32 current_frame_rate;
	int idle_profile;

	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_HW_DVFS_ENABLE))
		return;

	if (current_frame_rate == frame_rate)
		return;

	hw_dvfs_mgr = &core_perf->hw_dvfs_mgr;

	mutex_lock(&core_perf->perf_mutex);

	dpu_hw_dvfs_disable(hw_dvfs_mgr);

	if (frame_rate >= 72) /* 72fps(144/2) or higher is not skip TE */
		idle_profile = DVFS_PROFILE_060;
	else if (frame_rate >= 60) /* 60fps to 72fps use 0.55v middle profile */
		idle_profile = DVFS_PROFILE_055_MID;
	else /* lower than 60fps use 0.55v low profile */
		idle_profile = DVFS_PROFILE_055_LOW;

	dpu_hw_dvfs_idle_profile_update(hw_dvfs_mgr, idle_profile);

	dpu_hw_dvfs_enable(hw_dvfs_mgr);

	mutex_unlock(&core_perf->perf_mutex);

	current_frame_rate = frame_rate;
}

void dpu_core_perf_hw_init(struct dpu_core_perf *core_perf,
		struct dpu_power_ctrl_info *ctrl_info, u32 part_id)
{
	struct dpu_hw_init_cfg hw_init_cfg = {0};

	if (part_id >= DPU_PARTITION_MAX_NUM) {
		PERF_ERROR("invalid parameter %u\n", part_id);
		return;
	}

	if (!core_perf) {
		PERF_ERROR("invalid parameters\n");
		return;
	}

	dpu_flow_static_module_cfg(core_perf->dpu_kms->flow_ctrl, part_id);

	if (is_dpu_lp_enabled(DPU_LP_AUTO_CG_ENABLE)) {
		core_perf->auto_cg_status |= BIT(part_id);
		hw_init_cfg.auto_cg_cfg = ENABLE_AUTO_CG;
	} else {
		core_perf->auto_cg_status &= ~BIT(part_id);
		hw_init_cfg.auto_cg_cfg = DISABLE_AUTO_CG;
	}

	PERF_DEBUG("part_id %d: auto_cg %d\n",
			part_id,
			hw_init_cfg.auto_cg_cfg);

	dpu_core_perf_top_cg_disable();

	dpu_hw_do_hw_init(part_id, &hw_init_cfg);

	dpu_core_perf_top_cg_enable();
}

void dpu_core_perf_hw_deinit(struct dpu_core_perf *core_perf,
		u32 part_id)
{
}

static void do_dpu_core_perf_dump(struct dpu_kms *dpu_kms)
{
	unsigned long real_bandwidth = 0;
	struct dpu_core_perf *core_perf;
	struct dpu_hw_dvfs_mgr *hw_dvfs_mgr;
	uint32_t volt_val = 0, reg_val = 0;
	int dvfs_profile;

	if (!dpu_kms || !dpu_kms->core_perf)
		return;

	core_perf = dpu_kms->core_perf;
	hw_dvfs_mgr = &core_perf->hw_dvfs_mgr;

	mutex_lock(&core_perf->perf_mutex);
	dvfs_profile = get_dvfs_profile_table_idx(core_perf->curr_profile);
	if (dvfs_profile >= 0 &&
			hw_dvfs_mgr->platform_ops && hw_dvfs_mgr->platform_ops->get_volt_info)
		hw_dvfs_mgr->platform_ops->get_volt_info(dvfs_profile,
				&volt_val, &reg_val);

	DFX_INFO("is_low_temp %d\n", media_dvs_is_low_temperature());
	DFX_INFO("last vote: ddr %u MB/s, clk profile %u",
			core_perf->curr_bandwidth, core_perf->curr_profile);
	DFX_INFO("cur volt val = 0x%x, reg val = 0x%x\n", volt_val, reg_val);
	mutex_unlock(&core_perf->perf_mutex);


	if (ddr_get_cur_bandwidth(&real_bandwidth) != 0)
		DFX_INFO("get real ddr fail");

	DFX_INFO("real time: ddr %lu MB/s, ddr high temp limit %uM", real_bandwidth,
		core_perf->ddr_freq_temp_limit);
}

static void do_dpu_core_perf_clk_active(void)
{
}

static void do_dpu_core_perf_clk_deactive(void)
{
}

static void do_dpu_core_perf_doze_ctrl_cfg(
		struct dpu_core_perf *core_perf, bool enable)
{
	struct dpu_hw_lpctrl *hw_lpctrl;

	if (!core_perf) {
		PERF_ERROR("invalid parameters: %pK\n", core_perf);
		return;
	}

	if (enable)
		sys_state_doz2nor_unvote(VOTER_DOZAP_DPU);
	else
		sys_state_doz2nor_vote(VOTER_DOZAP_DPU);

	hw_lpctrl = core_perf->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.doze_cfg)
		hw_lpctrl->ops.doze_cfg(&hw_lpctrl->hw, enable);
}

static void do_dpu_core_perf_low_temp_profile_get(u32 *profile_vote)
{
	/* O3 low temp policy:
	 * force set to 0.8v profile (0.8v voltage + 0.75v freq) & disable HW DVFS
	 */
	*profile_vote = DPU_PROFILE_LOWTEMP;
}

static void dpu_top_cg_intr_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_top_cg_mgr *top_cg_mgr = handler->data;
	unsigned long flags;

	DPU_ISR_DEBUG("top cg eof interrupt\n");

	spin_lock_irqsave(&top_cg_mgr->lock, flags);
	if ((top_cg_mgr->need_enable) &&
			(top_cg_mgr->status != DPU_AUTO_CG_ENABLED)) {
		dpu_hw_top_clk_auto_cg_cfg(ENABLE_AUTO_CG);
		PERF_DEBUG("enable top cg\n");
		top_cg_mgr->status = DPU_AUTO_CG_ENABLED;
		top_cg_mgr->need_enable = false;
	}
	spin_unlock_irqrestore(&top_cg_mgr->lock, flags);
}

static void dpu_top_cg_intr_register(struct dpu_core_perf *core_perf)
{
	struct dpu_intr_context *intr_ctx;
	struct dpu_top_cg_mgr *top_cg_mgr;
	int i;

	top_cg_mgr = &core_perf->top_cg_mgr;
	intr_ctx = core_perf->dpu_kms->virt_ctrl.intr_ctx;

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++)
		top_cg_mgr->top_cg_irq[i] = dpu_interrupt_register(intr_ctx,
				"eof", dpu_top_cg_intr_handler, top_cg_mgr);
}

static void dpu_top_cg_intr_enable(struct dpu_core_perf *core_perf,
		enum dpu_intr_type intr_type, bool enable)
{
	struct dpu_top_cg_mgr *top_cg_mgr;

	if (!is_dpu_lp_enabled(DPU_LP_TOP_AUTO_CG_ENABLE))
		return;

	top_cg_mgr = &core_perf->top_cg_mgr;
	if (enable)
		dpu_interrupt_enable(top_cg_mgr->top_cg_irq[intr_type], intr_type);
	else
		dpu_interrupt_disable(top_cg_mgr->top_cg_irq[intr_type]);
}

static int do_dpu_top_cg_ctrl_init(struct dpu_core_perf *core_perf)
{
	struct dpu_top_cg_mgr *top_cg_mgr;

	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return -EINVAL;
	}

	top_cg_mgr = &core_perf->top_cg_mgr;
	spin_lock_init(&top_cg_mgr->lock);

	top_cg_mgr->vote_counter = 0;
	top_cg_mgr->status = DPU_AUTO_CG_UNKNOWN;

	return 0;
}

static void do_dpu_top_cg_ctrl_deinit(struct dpu_core_perf *core_perf)
{
}

static void do_dpu_top_cg_enable(struct dpu_core_perf *core_perf)
{
	struct dpu_top_cg_mgr *top_cg_mgr;
	unsigned long flags;

	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	top_cg_mgr = &core_perf->top_cg_mgr;

	spin_lock_irqsave(&top_cg_mgr->lock, flags);
	top_cg_mgr->vote_counter++;
	if ((top_cg_mgr->vote_counter == 0) &&
			(top_cg_mgr->status != DPU_AUTO_CG_ENABLED)) {
		PERF_DEBUG("set top_cg_mgr need_enable to true\n");
		top_cg_mgr->need_enable = true;
	}
	spin_unlock_irqrestore(&top_cg_mgr->lock, flags);
}

static void do_dpu_top_cg_disable(struct dpu_core_perf *core_perf)
{
	struct dpu_top_cg_mgr *top_cg_mgr;
	unsigned long flags;

	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	top_cg_mgr = &core_perf->top_cg_mgr;

	spin_lock_irqsave(&top_cg_mgr->lock, flags);
	top_cg_mgr->vote_counter--;
	top_cg_mgr->need_enable = false;
	if (top_cg_mgr->status != DPU_AUTO_CG_DISABLED) {
		if (is_dpu_powered_on()) {
			dpu_hw_top_clk_auto_cg_cfg(DISABLE_AUTO_CG);
			PERF_DEBUG("disable top cg\n");
			top_cg_mgr->status = DPU_AUTO_CG_DISABLED;
		} else {
			PERF_DEBUG("dpu is power down\n");
		}
	}
	spin_unlock_irqrestore(&top_cg_mgr->lock, flags);
}

static void dpu_sram_lp_intr_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_core_perf *core_perf = handler->data;
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	struct dpu_hw_lpctrl *hw_lpctrl;
	unsigned long flags;

	DPU_ISR_DEBUG("sram lp eof interrupt\n");

	sram_lp_mgr = &core_perf->sram_lp_mgr;
	hw_lpctrl = core_perf->dpu_kms->virt_ctrl.hw_lpctrl;

	spin_lock_irqsave(&sram_lp_mgr->lock, flags);
	if ((sram_lp_mgr->need_enable) &&
			(sram_lp_mgr->status != DPU_SRAM_LP_ENABLED)) {
		if (hw_lpctrl && hw_lpctrl->ops.sram_lp_config)
			hw_lpctrl->ops.sram_lp_config(&hw_lpctrl->hw, ENABLE_SRAM_LP);
		PERF_DEBUG("enable sram lp\n");
		sram_lp_mgr->status = DPU_SRAM_LP_ENABLED;
		sram_lp_mgr->need_enable = false;
	}
	spin_unlock_irqrestore(&sram_lp_mgr->lock, flags);
}

static void dpu_sram_lp_intr_register(struct dpu_core_perf *core_perf)
{
	struct dpu_intr_context *intr_ctx;
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	int i;

	sram_lp_mgr = &core_perf->sram_lp_mgr;
	intr_ctx = core_perf->dpu_kms->virt_ctrl.intr_ctx;

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++)
		sram_lp_mgr->sram_lp_irq[i] = dpu_interrupt_register(intr_ctx,
				"eof", dpu_sram_lp_intr_handler, core_perf);
}

static void dpu_sram_lp_intr_enable(struct dpu_core_perf *core_perf,
		enum dpu_intr_type intr_type, bool enable)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	sram_lp_mgr = &core_perf->sram_lp_mgr;
	if (enable)
		dpu_interrupt_enable(sram_lp_mgr->sram_lp_irq[intr_type], intr_type);
	else
		dpu_interrupt_disable(sram_lp_mgr->sram_lp_irq[intr_type]);
}

static void do_dpu_core_perf_sram_lp_cfg(
		struct dpu_kms_module_param *param)
{
	struct dpu_core_perf *perf = param->virt_pipe->dpu_kms->core_perf;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *new_state = param->new_state;
	struct drm_plane *plane = NULL;
	struct dpu_plane_state *dpu_plane_state = NULL;
	struct plane_color_state *color_state = NULL;
	struct dpu_crtc *dpu_crtc = to_dpu_crtc(crtc);

	dpu_sram_lp_ip_en sram_lp_ip_en = {0};
	struct dpu_hw_lpctrl *hw_lpctrl;
	struct drm_connector *connector;
	struct drm_encoder *encoder;
	u32 tmg_mask;
	u32 mask;

	for_each_connector_per_crtc(connector, new_state, mask) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			encoder = connector->state->best_encoder;
			dsi_encoder_tmg_mask_get(encoder, &tmg_mask);
			if (tmg_mask & BIT(TMG1_DSI)) {
				sram_lp_ip_en.reg.p0_g1_ip_en = 1;
				sram_lp_ip_en.reg.p0_g2_ip_en = 1;
			}
		}
	}

	/* CMDLIST & DSC_RDMA can not enable sram lp */
	sram_lp_ip_en.reg.p0_g3_ip_en = 1;

	drm_atomic_crtc_for_each_plane(plane, crtc) {
		dpu_plane_state = to_dpu_plane_state(plane->state);
		color_state = &(dpu_plane_state->color_state);

		if (dpu_plane_state->rch_id == RCH_V_0)
			sram_lp_ip_en.reg.p1h0_g2_ip_en = 1;

		if (dpu_plane_state->rch_id == RCH_V_1)
			sram_lp_ip_en.reg.p1h0_g3_ip_en = 1;
	}

	sram_lp_ip_en.reg.p1h0_g4_ip_en = 1;
	sram_lp_ip_en.reg.p1h0_g5_ip_en = 1;

	if ((dpu_crtc->postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_DE_EN)) ||
			(dpu_crtc->postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_SCALER_EN)))
		sram_lp_ip_en.reg.p1h1_g2_ip_en = 1;

	if (dpu_crtc->postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_DEMURA_EN))
		sram_lp_ip_en.reg.p1h1_g3_ip_en = 1;

	sram_lp_ip_en.reg.p1h1_g4_ip_en = 1;
	sram_lp_ip_en.reg.p1h1_g5_ip_en = 1;

	sram_lp_ip_en.reg.p0_lpack_mux_en = 1;
	sram_lp_ip_en.reg.p1h0_lpack_mux_en = 3;
	sram_lp_ip_en.reg.p1h1_lpack_mux_en = 3;
	sram_lp_ip_en.reg.p2_lpack_mux_en = 1;
	sram_lp_ip_en.reg.p3_lpack_mux_en = 1;

	PERF_DEBUG("sram_lp_ip_en 0x%x\n", sram_lp_ip_en.val);

	hw_lpctrl = perf->dpu_kms->virt_ctrl.hw_lpctrl;

	if (hw_lpctrl && hw_lpctrl->ops.sram_lp_ip_en)
		hw_lpctrl->ops.sram_lp_ip_en(&hw_lpctrl->hw, sram_lp_ip_en.val);
}

/*
 * Recompute SRAM LP hardware state based on the dual-gate model:
 *   should_open = (vote_counter == 1) && (supporter_cnt == 1)
 * Hardware enable is deferred to EOF (need_enable flag); disable is immediate.
 * Caller must hold sram_lp_mgr->lock.
 */
static void _recompute_sram_lp_state(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr = &core_perf->sram_lp_mgr;
	struct dpu_hw_lpctrl *hw_lpctrl = core_perf->dpu_kms->virt_ctrl.hw_lpctrl;
	bool should_open = (sram_lp_mgr->vote_counter == 1) &&
			(sram_lp_mgr->supporter_cnt == 1);

	if (should_open && sram_lp_mgr->status != DPU_SRAM_LP_ENABLED) {
		sram_lp_mgr->need_enable = true;
	} else if (!should_open) {
		sram_lp_mgr->need_enable = false;
		if (sram_lp_mgr->status != DPU_SRAM_LP_DISABLED) {
			if (hw_lpctrl && hw_lpctrl->ops.sram_lp_config)
				hw_lpctrl->ops.sram_lp_config(&hw_lpctrl->hw,
						DISABLE_SRAM_LP);
			sram_lp_mgr->status = DPU_SRAM_LP_DISABLED;
		}
	}
}

static void do_dpu_core_perf_sram_lp_enable(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	unsigned long flags;

	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	sram_lp_mgr = &core_perf->sram_lp_mgr;

	spin_lock_irqsave(&sram_lp_mgr->lock, flags);
	sram_lp_mgr->vote_counter++;
	_recompute_sram_lp_state(core_perf);
	spin_unlock_irqrestore(&sram_lp_mgr->lock, flags);
}

static void do_dpu_core_perf_sram_lp_disable(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	unsigned long flags;

	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	sram_lp_mgr = &core_perf->sram_lp_mgr;

	spin_lock_irqsave(&sram_lp_mgr->lock, flags);
	sram_lp_mgr->vote_counter--;
	_recompute_sram_lp_state(core_perf);
	spin_unlock_irqrestore(&sram_lp_mgr->lock, flags);
}

static void do_dpu_core_perf_sram_lp_supporter_enter(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	unsigned long flags;

	if (!core_perf)
		return;

	sram_lp_mgr = &core_perf->sram_lp_mgr;

	spin_lock_irqsave(&sram_lp_mgr->lock, flags);
	sram_lp_mgr->supporter_cnt++;
	_recompute_sram_lp_state(core_perf);
	spin_unlock_irqrestore(&sram_lp_mgr->lock, flags);
}

static void do_dpu_core_perf_sram_lp_supporter_exit(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	unsigned long flags;

	if (!core_perf)
		return;

	sram_lp_mgr = &core_perf->sram_lp_mgr;

	spin_lock_irqsave(&sram_lp_mgr->lock, flags);
	sram_lp_mgr->supporter_cnt--;
	_recompute_sram_lp_state(core_perf);
	spin_unlock_irqrestore(&sram_lp_mgr->lock, flags);
}

static void do_dpu_core_perf_register_irqs(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	dpu_top_cg_intr_register(core_perf);
	dpu_sram_lp_intr_register(core_perf);
}

static void do_dpu_core_perf_enable_irqs(struct dpu_core_perf *core_perf,
		enum dpu_intr_type intr_type, bool enable)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter %pK\n", core_perf);
		return;
	}

	dpu_top_cg_intr_enable(core_perf, intr_type, enable);
	dpu_sram_lp_intr_enable(core_perf, intr_type, enable);
}

u32 dpu_cmdlist_node_wait_event_for_lp(void)
{
	u32 wait_event = CMPS_RELOAD;

	wait_event |= TMG_VACT_START | PRI_NO_BUSY;
	DPU_CMDLIST_DEBUG("add TMG_VACT_START | PRI_NO_BUSY\n");

	return wait_event;
}

static struct dpu_core_perf_platform_ops default_core_perf_platform_ops = {
	.lpctrl_init = do_dpu_core_perf_lpctrl_init,
	.lpctrl_enabled = do_dpu_core_perf_lpctrl_enabled,
	.base_profile_update = do_dpu_core_perf_base_profile_update,
	.idle_profile_update = do_dpu_core_perf_idle_profile_update,
	.dump = do_dpu_core_perf_dump,
	.clk_init = do_dpu_core_perf_clk_init,
	.clk_deinit = do_dpu_core_perf_clk_deinit,
	.clk_active = do_dpu_core_perf_clk_active,
	.clk_deactive = do_dpu_core_perf_clk_deactive,
	.doze_ctrl_cfg = do_dpu_core_perf_doze_ctrl_cfg,
	.sram_lp_cfg = do_dpu_core_perf_sram_lp_cfg,
	.sram_lp_enable = do_dpu_core_perf_sram_lp_enable,
	.sram_lp_disable = do_dpu_core_perf_sram_lp_disable,
	.sram_lp_supporter_enter = do_dpu_core_perf_sram_lp_supporter_enter,
	.sram_lp_supporter_exit = do_dpu_core_perf_sram_lp_supporter_exit,
	.low_temp_profile_get = do_dpu_core_perf_low_temp_profile_get,
	.top_cg_ctrl_init = do_dpu_top_cg_ctrl_init,
	.top_cg_ctrl_deinit = do_dpu_top_cg_ctrl_deinit,
	.top_cg_enable = do_dpu_top_cg_enable,
	.top_cg_disable = do_dpu_top_cg_disable,
	.register_irqs = do_dpu_core_perf_register_irqs,
	.enable_irqs = do_dpu_core_perf_enable_irqs,
};

int dpu_core_perf_platform_ops_init(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameters: %pK\n", core_perf);
		return -EINVAL;
	}

	core_perf->platform_ops = &default_core_perf_platform_ops;
	core_perf->profile_num = DPU_PROFILE_MAX_NUM;

	return 0;
}

int dpu_core_perf_platform_ops_deinit(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameters: %pK\n", core_perf);
		return -EINVAL;
	}

	core_perf->platform_ops = NULL;

	return 0;
}
