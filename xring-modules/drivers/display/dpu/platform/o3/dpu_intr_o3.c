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

#include "dpu_intr_core.h"
#include "dpu_crtc.h"

#define DPU_INTR_NAME_LEN	128

struct dpu_irq_map_info {
	const char irq_name[DPU_INTR_NAME_LEN];
	u32 intr_id;
	u32 priority;
};

/* o3 irq priority for handler */
enum {
	DPU_IRQ_PRIORITY_UNDERFLOW = 0,
	DPU_IRQ_PRIORITY_WAIT_TOUT,
	DPU_IRQ_PRIORITY_EOF,
	DPU_IRQ_PRIORITY_CFG_WIN_START,
	DPU_IRQ_PRIORITY_CFG_RDY_CLR,
	DPU_IRQ_PRIORITY_CFG_WIN_END,
	DPU_IRQ_PRIORITY_VSYNC,
	DPU_IRQ_PRIORITY_VSTART,
	DPU_IRQ_PRIORITY_NORMAL = 0xfff,
};

const char *g_irq_type_names[DPU_INTR_TYPE_MAX] = {
	"online0_irq",
	"comb1_irq",
	"online2_irq",
	"comb3_irq",
	"online4_irq",
	"online5_irq",
};

static struct dpu_irq_map_info irq_map_info[] = {
	{"vsync", INTR_ONLINE0_FRM_TIMING_VSYNC, DPU_IRQ_PRIORITY_VSYNC},
	{"vact_st", INTR_ONLINE0_FRM_VACTIVE_START, DPU_IRQ_PRIORITY_VSTART},
	{"eof", INTR_ONLINE0_FRM_TIMING_EOF, DPU_IRQ_PRIORITY_EOF},
	{"underflow", INTR_ONLINE0_FRM_TIMING_UNDERFLOW, DPU_IRQ_PRIORITY_UNDERFLOW},
	{"cfg_win_start", INTR_ONLINE0_FRM_CFG_WIN_START, DPU_IRQ_PRIORITY_CFG_WIN_START},
	{"cfg_win_end", INTR_ONLINE0_FRM_CFG_WIN_END, DPU_IRQ_PRIORITY_CFG_WIN_END},
	{"tmg_close", INTR_ONLINE0_FRM_TIMING_CLOSE, DPU_IRQ_PRIORITY_NORMAL},
	{"wait_tout", INTR_ONLINE0_FRM_TIMING_WAIT_TOUT, DPU_IRQ_PRIORITY_WAIT_TOUT},
	{"te_tout", INTR_ONLINE0_FRM_TIMING_TE_TOUT, DPU_IRQ_PRIORITY_NORMAL},
	{"te_det", INTR_ONLINE0_FRM_TIMING_TE_DET, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_suspend_enter", INTR_ONLINE0_FRM_TIMING_SUSPEND_ENTER, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_suspend_exit", INTR_ONLINE0_FRM_TIMING_SUSPEND_EXIT, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_part_pwdn_trig", INTR_ONLINE0_FRM_TIMING_PART_PWDN_TRIG, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_part_pwup_trig", INTR_ONLINE0_FRM_TIMING_PART_PWUP_TRIG, DPU_IRQ_PRIORITY_NORMAL},
	{"hof", INTR_ONLINE0_FRM_TIMING_HOF, DPU_IRQ_PRIORITY_NORMAL},
	{"vact_cfg_line", INTR_ONLINE0_FRM_TIMING_VACT_CFG_LINE, DPU_IRQ_PRIORITY_NORMAL},
	{"wait_data_miss_te", INTR_ONLINE0_FRM_TIMING_WAIT_DATA_MISS_TE, DPU_IRQ_PRIORITY_NORMAL},
	{"wb0_done", INTR_ONLINE0_WB0_FRM_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"wb1_done", INTR_ONLINE0_WB1_FRM_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"sw_clr_done", INTR_ONLINE0_SW_CLR_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cfg_rdy_clr", INTR_ONLINE0_NML_CFG_RDY_CLR, DPU_IRQ_PRIORITY_CFG_RDY_CLR},
	{"wb0_slice_done", INTR_ONLINE0_WB0_FRAME_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"wb1_slice_done", INTR_ONLINE0_WB1_FRAME_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"dd_frame_done", INTR_ONLINE0_DD_FRAME_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"wb0_overflow", INTR_ONLINE0_WB0_OVERFLOW, DPU_IRQ_PRIORITY_NORMAL},
	{"wb1_overflow", INTR_ONLINE0_WB1_OVERFLOW, DPU_IRQ_PRIORITY_NORMAL},
	{"dd_overflow", INTR_ONLINE0_DD_OVERFLOW, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h0_hist_done", INTR_ONLINE0_P1H0_HIST_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"p2_hist_done", INTR_ONLINE0_P2_HIST_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"p2_preltm_done", INTR_ONLINE0_P2_PRELTM_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch0_cfg_done", INTR_ONLINE0_CMDLIST_RCH0_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch1_cfg_done", INTR_ONLINE0_CMDLIST_RCH1_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch2_cfg_done", INTR_ONLINE0_CMDLIST_RCH2_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch3_cfg_done", INTR_ONLINE0_CMDLIST_RCH3_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch4_cfg_done", INTR_ONLINE0_CMDLIST_RCH4_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch5_cfg_done", INTR_ONLINE0_CMDLIST_RCH5_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch6_cfg_done", INTR_ONLINE0_CMDLIST_RCH6_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch7_cfg_done", INTR_ONLINE0_CMDLIST_RCH7_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch8_cfg_done", INTR_ONLINE0_CMDLIST_RCH8_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch9_cfg_done", INTR_ONLINE0_CMDLIST_RCH9_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer0_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER0_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer1_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER1_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer2_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER2_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer3_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER3_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer4_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER4_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer5_cfg_done", INTR_ONLINE0_CMDLIST_COMPOSER5_CFG_DONE, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_hibernate_st_fall_err", INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_FALL_ERR, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_hibernate_st_rise_err", INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_RISE_ERR, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_ulps_exit_req", INTR_ONLINE0_FRM_TIMING_ULPS_EXIT_REQ, DPU_IRQ_PRIORITY_NORMAL},
	{"frm_timing_ulps_entry_req", INTR_ONLINE0_FRM_TIMING_ULPS_ENTRY_REQ, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h1_gce_done_int", INTR_ONLINE0_P1H1_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h1_lm_done_int", INTR_ONLINE0_P1H1_LM_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h1_hist_done_int", INTR_ONLINE0_P1H1_HIST_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h1_lpus_done_int", INTR_ONLINE0_P1H1_LPUS_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p1h1_postpipe_dbg_irq", INTR_ONLINE0_P1H1_POSTPIPE_DBG_IRQ, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_postpipe1_gce_done_int", INTR_ONLINE0_P3_POSTPIPE1_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_postpipe2_gce_done_int", INTR_ONLINE0_P3_POSTPIPE2_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_postpipe3_gce_done_int", INTR_ONLINE0_P3_POSTPIPE3_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_postpipe4_gce_done_int", INTR_ONLINE0_P3_POSTPIPE4_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_postpipe5_gce_done_int", INTR_ONLINE0_P3_POSTPIPE5_GCE_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"p3_lpus_done_int", INTR_ONLINE0_P3_LPUS_DONE_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch0_enter_pending", INTR_ONLINE0_CMDLIST_RCH0_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch1_enter_pending", INTR_ONLINE0_CMDLIST_RCH1_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch2_enter_pending", INTR_ONLINE0_CMDLIST_RCH2_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch3_enter_pending", INTR_ONLINE0_CMDLIST_RCH3_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch4_enter_pending", INTR_ONLINE0_CMDLIST_RCH4_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch5_enter_pending", INTR_ONLINE0_CMDLIST_RCH5_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch6_enter_pending", INTR_ONLINE0_CMDLIST_RCH6_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch7_enter_pending", INTR_ONLINE0_CMDLIST_RCH7_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch8_enter_pending", INTR_ONLINE0_CMDLIST_RCH8_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_rch9_enter_pending", INTR_ONLINE0_CMDLIST_RCH9_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer0_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER0_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer1_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER1_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer2_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER2_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer3_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER3_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer4_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER4_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_composer5_enter_pending", INTR_ONLINE0_CMDLIST_COMPOSER5_ENTER_PENDING, DPU_IRQ_PRIORITY_NORMAL},
	{"dvfs_irq", INTR_ONLINE0_DVFS_IRQ, DPU_IRQ_PRIORITY_NORMAL},
	{"part1_rdma_dbg", INTR_ONLINE0_P1H0_RDMA_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"part2_rdma_dbg", INTR_ONLINE0_P2_RDMA_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"dsc_rdma_dbg_int", INTR_ONLINE0_DSC_RDMA_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"wdma_dbg", INTR_ONLINE0_WDMA_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"ctl_dbg_int", INTR_ONLINE0_CTL_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"cmdlist_dbg", INTR_ONLINE0_CMDLIST_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"dfx_dbg", INTR_ONLINE0_DFX_DBG_INT, DPU_IRQ_PRIORITY_NORMAL},
	{"online_max", INTR_ONLINE0_MAX, DPU_IRQ_PRIORITY_NORMAL},

};

int dpu_get_hw_intr_info(const char *irq_name, enum dpu_intr_type intr_type,
		struct dpu_hw_intr_info *hw_intr_info)
{
	bool found = false;
	int i;

	if (!irq_name || !hw_intr_info) {
		DPU_ERROR("invalid params %s %pK\n", irq_name, hw_intr_info);
		return -EINVAL;
	}

	if (intr_type >= DPU_INTR_TYPE_MAX) {
		DPU_ERROR("invalid intr_type %d\n", intr_type);
		return -EINVAL;
	}

	for (i = 0; i < ARRAY_SIZE(irq_map_info); i++) {
		if (!strcmp(irq_map_info[i].irq_name, irq_name)) {
			hw_intr_info->intr_id = irq_map_info[i].intr_id +
					(INTR_ONLINE0_MAX + 1) * intr_type;
			hw_intr_info->priority = irq_map_info[i].priority;
			found = true;
			break;
		}
	}

	return found ? 0 : -EINVAL;
}

int dpu_intr_type_get(struct drm_crtc *drm_crtc, u32 *type_out)
{
	struct dpu_crtc *dpu_crtc;
	unsigned long mixer_feature;
	u32 intr_type = DPU_INTR_TYPE_MAX;

	if (!drm_crtc) {
		DPU_ERROR("invalid parameter, %pK\n", drm_crtc);
		goto error_get;
	}

	dpu_crtc = to_dpu_crtc(drm_crtc);
	if (!dpu_crtc->hw_mixer) {
		DPU_DEBUG("hw_mixer is null\n");
		goto error_get;
	}

	mixer_feature = dpu_crtc->hw_mixer->hw.features;
	if (test_bit(MIXER_PRIMARY, &mixer_feature))
		intr_type = DPU_INTR_SCENE0;
	else if (test_bit(MIXER_SECONDARY, &mixer_feature))
		intr_type = DPU_INTR_SCENE1;
	else if (test_bit(MIXER_THIRD, &mixer_feature))
		intr_type = DPU_INTR_SCENE2;
	else if (test_bit(MIXER_FOURTH, &mixer_feature))
		intr_type = DPU_INTR_SCENE3;
	else if (test_bit(MIXER_FIFTH, &mixer_feature))
		intr_type = DPU_INTR_SCENE4;
	else if (test_bit(MIXER_SIXTH, &mixer_feature))
		intr_type = DPU_INTR_SCENE5;

	if (intr_type == DPU_INTR_TYPE_MAX) {
		DPU_ERROR("failed to get interrupt type\n");
		goto error_get;
	}

	*type_out = intr_type;
	return 0;

error_get:
	*type_out = DPU_INTR_TYPE_MAX;
	return -EINVAL;
}

const char *get_intr_name(enum dpu_intr_type intr_type, int id)
{
	int irq_map_index;

	irq_map_index = id % (INTR_ONLINE0_MAX + 1);

	return intr_map[irq_map_index].irq_name;
}
