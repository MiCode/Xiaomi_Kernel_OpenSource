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

#include <linux/kernel.h>

#include "dpu_idle_helper.h"
#include "dpu_power_helper.h"
#include "dpu_intr_core.h"
#include "dpu_idle_utils.h"
#include "dsi_encoder.h"
#include "dpu_exception.h"
#include "dpu_hw_power_ops.h"
#include "dpu_hw_dvfs.h"
#include "dpu_core_perf.h"
#include "dpu_hw_ctl_ops.h"
#include "dpu_cmdlist.h"
#include "dpu_crtc.h"
#include "dpu_trace.h"
#include "dsi_power.h"
#include "dsi_display.h"
#include "dsi_deeplp11.h"
#include "dpu_idle_cmd.h"
#define BASIC_POLICY IDLE_ISR_OFF

static u32 g_avail_idle_policy[] = {
	/* 0x4 */
	BASIC_POLICY,
	/* 0xEC */
	BASIC_POLICY | IDLE_MIPI_ULPS | IDLE_P1_POWER_OFF | IDLE_P2_POWER_OFF | IDLE_P0_POWER_OFF,
	/* 0x1EC */
	BASIC_POLICY | IDLE_MIPI_ULPS | IDLE_P1_POWER_OFF | IDLE_P2_POWER_OFF | IDLE_P0_POWER_OFF | IDLE_P3_POWER_OFF,
	/* 0x1F4 */
	BASIC_POLICY | IDLE_DSI_POWER_OFF | IDLE_P1_POWER_OFF | IDLE_P2_POWER_OFF | IDLE_P3_POWER_OFF | IDLE_P0_POWER_OFF,
};

void dpu_cmd_idle_get_avail_policy(const u32 **policy, u32 *count)
{
	*policy = g_avail_idle_policy;
	*count = ARRAY_SIZE(g_avail_idle_policy);
}

bool dpu_cmd_idle_check_idle_policy(u32 idle_policy)
{
	u32 i;
	bool found = false;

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

u32 dpu_cmd_idle_get_basic_policy(void)
{
	return BASIC_POLICY;
}

int dpu_cmd_idle_init(struct dpu_idle_ctx *idle_ctx, u32 display_type)
{
	return 0;
}

int dpu_cmd_idle_prepare(struct dpu_idle_ctx *idle_ctx)
{
	struct dpu_idle_display_info *disp_info = idle_ctx->curr_disp_info;
	struct drm_crtc_state *crtc_state;
	struct dpu_crtc *dpu_crtc;
	ktime_t start_time;

	crtc_state = disp_info->crtc->state;
	if (!crtc_state) {
		IDLE_ERROR("crtc_state is null\n");
		return -EINVAL;
	}
	dpu_crtc = to_dpu_crtc(crtc_state->crtc);

	INIT_START_TIMING(start_time);
	flush_workqueue(dpu_crtc->event_wq);
	END_TIMING_AND_PRINT_IF_EXCEEDS("flush_pipe_worker", g_idle_duration_ms, start_time);

	dpu_kms_fence_force_signal(disp_info->crtc, false);

	return 0;
}

int dpu_cmd_idle_enter(struct dpu_idle_ctx *idle_ctx)
{
	DPU_ATRACE_FUNC();
	struct dpu_idle_display_info *disp_info = idle_ctx->curr_disp_info;
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_connector;
	struct dsi_encoder *dsi_encoder;
	union idle_res_info *res_info;
	struct drm_crtc *crtc;
	ktime_t start_time;
	u32 idle_policy;

	idle_policy = disp_info->idle_policy;
	drm_connector = disp_info->conn;
	dsi_connector = to_dsi_connector(drm_connector);
	crtc = disp_info->crtc;
	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);

	if (idle_policy & IDLE_ISR_OFF) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, false);
		IDLE_DEBUG("IDLE_ISR_OFF\n");
	}

	if (idle_policy & IDLE_P0_POWER_OFF) {
		dpu_core_perf_clk_active();
		IDLE_DEBUG("IDLE_CORE_PERF_CLK_ACTIVE\n");

		dpu_hw_dvfs_disable(&idle_ctx->dpu_kms->core_perf->hw_dvfs_mgr);
		IDLE_DEBUG("IDLE_HW_DVFS_DISABLE\n");

		dpu_core_perf_sram_lp_disable(idle_ctx->dpu_kms->core_perf);
		IDLE_DEBUG("IDLE_CORE_PERF_SRAM_LP_DISABLE\n");

		dsi_deeplp11_disable(dsi_encoder, DEEPLP11_TRIGGER_IDLE);
		IDLE_DEBUG("IDLE_DEEPLP11_DISABLE\n");
	}

	if ((idle_policy & IDLE_MIPI_ULPS) && (disp_info->ulps_status == false)) {
		INIT_START_TIMING(start_time);
		dsi_display_ulps_ctrl(dsi_connector->display, ENTER_ULPS, USE_CPU, 0);
		disp_info->ulps_status = true;
		END_TIMING_AND_PRINT_IF_EXCEEDS("ulps enter", 1, start_time);
		IDLE_DEBUG("IDLE_MIPI_ULPS_ENTER\n");
	}

	idle_ctx->dsi_power_off = false;
	dpu_idle_power_disable(idle_ctx);

	if (idle_ctx->dsi_power_off && (idle_policy & IDLE_DSI_POWER_OFF)) {
		dsi_display_lock(dsi_connector->display);
		dsi_power_put(drm_connector);
		dsi_display_unlock(dsi_connector->display);
		IDLE_DEBUG("IDLE_DSI_POWER_OFF\n");
	}

	DPU_ATRACE_INST_VAL("idle policy", idle_policy);
	res_info = &idle_ctx->res_info;
	res_info->value = 0;
	res_info->bits.idle_type = CMD_IDLE;
	res_info->bits.need_dvfs = 1;
	dpu_crtc_intr_event_queue(crtc, dpu_idle_event_notify);
	IDLE_DEBUG("IDLE_NOTIFY_DVFS. notify hwc. info:%#x\n", res_info->value);

	return 0;
}

void dpu_cmd_idle_exit(struct dpu_idle_ctx *idle_ctx)
{
	DPU_ATRACE_FUNC();
	struct dpu_idle_display_info *disp_info = idle_ctx->curr_disp_info;
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_connector;
	struct dsi_encoder *dsi_encoder;
	struct drm_crtc *crtc;
	ktime_t start_time;
	u32 idle_policy;

	idle_policy = disp_info->idle_policy;
	drm_connector = disp_info->conn;
	dsi_connector = to_dsi_connector(drm_connector);
	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);
	crtc = disp_info->crtc;

	dpu_idle_power_enable(idle_ctx);
	IDLE_DEBUG("IDLE_POWER_ON\n");

	if (idle_ctx->dsi_power_off && (idle_policy & IDLE_DSI_POWER_OFF)) {
		dsi_power_get(drm_connector);
		IDLE_DEBUG("IDLE_DSI_POWER_ON");
	}

	if (idle_policy & IDLE_P0_POWER_OFF) {
		dsi_display_tmg_init(dsi_encoder->display);
		IDLE_DEBUG("IDLE_TMG_INIT\n");

		dsi_encoder_tmg_enable(dsi_encoder);
		IDLE_DEBUG("IDLE_TMG_ENABLE\n");

		dsi_deeplp11_enable(dsi_encoder, DEEPLP11_TRIGGER_IDLE);
		IDLE_DEBUG("IDLE_DEEPLP11_ENABLE\n");

		dpu_core_perf_clk_deactive();
		IDLE_DEBUG("IDLE_CORE_PERF_CLK_DEACTIVE\n");

		dpu_hw_dvfs_enable(&idle_ctx->dpu_kms->core_perf->hw_dvfs_mgr);
		IDLE_DEBUG("IDLE_HW_DVFS_ENABLE\n");

		dpu_core_perf_sram_lp_enable(idle_ctx->dpu_kms->core_perf);
		IDLE_DEBUG("IDLE_CORE_PERF_SRAM_LP_ENABLE\n");
	}

	if ((idle_policy & IDLE_MIPI_ULPS) && (disp_info->ulps_status == true)) {
		INIT_START_TIMING(start_time);
		dsi_display_ulps_ctrl(dsi_connector->display, EXIT_ULPS, USE_CPU, 0);
		disp_info->ulps_status = false;
		END_TIMING_AND_PRINT_IF_EXCEEDS("ulps exit", 1, start_time);
		IDLE_DEBUG("IDLE_MIPI_ULPS_EXIT\n");
	}

	if (idle_policy & IDLE_ISR_OFF) {
		dpu_interrupt_irq_enable_except(idle_ctx->intr_ctx, crtc, true);
		IDLE_DEBUG("IDLE_ISR_ON");
	}

	DPU_ATRACE_INST_VAL("idle policy", idle_policy);
}

void dpu_cmd_idle_deinit(struct dpu_idle_ctx *idle_ctx, u32 display_type)
{
}
