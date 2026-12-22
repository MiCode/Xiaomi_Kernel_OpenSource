// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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
#include "dpu_hw_intr_ops.h"
#include "dpu_hw_mixer_ops.h"

/* dpu int is same for each pipe */
#define GET_INTR_REG_OFFSET(id) \
	(intr_map[id % (INTR_ONLINE0_MAX + 1)].reg_offset + \
		(id / (INTR_ONLINE0_MAX + 1)) * 0x60)
#define GET_INTR_BIT_SHIFT(id) \
	(intr_map[id % (INTR_ONLINE0_MAX + 1)].bit_shift)

/* each intr pipe's status/enable/raw reg num */
#define INTR_PIPE_REG_NUM                   3

/* The address offset between status reg and mask reg */
#define INTR_RAW_REG_OFFSET              	0x8
#define INTR_STATUS_REG_OFFSET              0x4

#define ONL0_INTR_RAW_REG_OFFSET        	0x40
#define ONL0_INTR_ENABLE_REG_OFFSET         0x48
#define ONL0_INTR_STATUS_REG_OFFSET         0x4c

#define INTR_BIT_LENGTH            1
#define INTR_BIT_ENABLE            1

struct intr_offset_info {
	uint32_t raw_intr_off;
	uint32_t force_off;
	uint32_t enable_off;
	uint32_t status_off;
	uint32_t reg_num;
};

/* Define online0 intr_id map only */
struct dpu_intr_map intr_map[INTR_TOTAL_HW_IRQ_NUM + 1] = {
	[INTR_ONLINE0_FRM_TIMING_VSYNC] = {INTR_ONLINE0_FRM_TIMING_VSYNC,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SOF_MASK_SHIFT,
		"vsync"},
	[INTR_ONLINE0_FRM_VACTIVE_START] = {INTR_ONLINE0_FRM_VACTIVE_START,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT,
		"vact_st"},
	[INTR_ONLINE0_FRM_TIMING_EOF] = {INTR_ONLINE0_FRM_TIMING_EOF,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_EOF_MASK_SHIFT,
		"eof"},
	[INTR_ONLINE0_FRM_TIMING_UNDERFLOW] = {INTR_ONLINE0_FRM_TIMING_UNDERFLOW,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT,
		"underflow"},
	[INTR_ONLINE0_FRM_CFG_WIN_START] = {INTR_ONLINE0_FRM_CFG_WIN_START,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT,
		"cfg_win_start"},
	[INTR_ONLINE0_FRM_CFG_WIN_END] = {INTR_ONLINE0_FRM_CFG_WIN_END,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT + 1),
		"cfg_win_end"},
	[INTR_ONLINE0_FRM_TIMING_WAIT_TOUT] = {INTR_ONLINE0_FRM_TIMING_WAIT_TOUT,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT),
		"wait_tout"},
	[INTR_ONLINE0_FRM_TIMING_TE_TOUT] = {INTR_ONLINE0_FRM_TIMING_TE_TOUT,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT),
		"te_tout"},
	[INTR_ONLINE0_FRM_TIMING_TE_DET] = {INTR_ONLINE0_FRM_TIMING_TE_DET,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_DET_MASK_SHIFT),
		"te_det"},
	[INTR_ONLINE0_NML_CFG_RDY_CLR] = {INTR_ONLINE0_NML_CFG_RDY_CLR,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_NML_CFG_RDY_CLR_MASK_SHIFT,
		"cfg_rdy_clr"},
	[INTR_ONLINE0_WB0_FRM_DONE] = {INTR_ONLINE0_WB0_FRM_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_WB_FRM_DONE_MASK_SHIFT,
		"wb0_done"},
	[INTR_ONLINE0_WB1_FRM_DONE] = {INTR_ONLINE0_WB1_FRM_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_WB_FRM_DONE_MASK_SHIFT + 1),
		"wb1_done"},
	[INTR_ONLINE0_DD_FRAME_DONE] = {INTR_ONLINE0_DD_FRAME_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_FRAME_DONE_MASK_SHIFT,
		"dd_frame_done"},
	[INTR_ONLINE0_WB0_OVERFLOW] = {INTR_ONLINE0_WB0_OVERFLOW,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_OVERFLOW_MASK_SHIFT,
		"wb0_overflow"},
	[INTR_ONLINE0_WB1_OVERFLOW] = {INTR_ONLINE0_WB1_OVERFLOW,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_OVERFLOW_MASK_SHIFT + 1),
		"wb1_overflow"},
	[INTR_ONLINE0_P2_PRELTM_DONE] = {INTR_ONLINE0_P2_PRELTM_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_PRELTM_DONE_MASK_SHIFT),
		"p2_preltm_done"},
	[INTR_ONLINE0_P2_HIST_DONE] = {INTR_ONLINE0_P2_HIST_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_HIST_DONE_MASK_SHIFT),
		"p2_hist_done"},
	[INTR_ONLINE0_P1H0_HIST_DONE] = {INTR_ONLINE0_P1H0_HIST_DONE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P1H0_HIST_DONE_MASK_SHIFT),
		"p1h0_hist_done"},
	[INTR_ONLINE0_DD_OVERFLOW] = {INTR_ONLINE0_DD_OVERFLOW,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_OVERFLOW_MASK_SHIFT),
		"dd_overflow"},
	[INTR_ONLINE0_FRM_TIMING_SUSPEND_ENTER] = {INTR_ONLINE0_FRM_TIMING_SUSPEND_ENTER,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT),
		"frm_timing_suspend_enter"},
	[INTR_ONLINE0_FRM_TIMING_SUSPEND_EXIT] = {INTR_ONLINE0_FRM_TIMING_SUSPEND_EXIT,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT),
		"frm_timing_suspend_exit"},
	[INTR_ONLINE0_FRM_TIMING_PART_PWUP_TRIG] = {INTR_ONLINE0_FRM_TIMING_PART_PWUP_TRIG,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT),
		"frm_timing_part_pwup_trig"},
	[INTR_ONLINE0_FRM_TIMING_PART_PWDN_TRIG] = {INTR_ONLINE0_FRM_TIMING_PART_PWDN_TRIG,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT),
		"frm_timing_part_pwdn_trig"},
	[INTR_ONLINE0_FRM_TIMING_CLOSE] = {INTR_ONLINE0_FRM_TIMING_CLOSE,
		DPU_INT_ONL0_FUNC0_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CLOSE_MASK_SHIFT),
		"tmg_close"},
	[INTR_ONLINE0_CMDLIST_RCH0_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH0_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT,
		"cmdlist_rch0_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH1_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH1_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 1),
		"cmdlist_rch1_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH2_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH2_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 2),
		"cmdlist_rch2_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH3_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH3_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 3),
		"cmdlist_rch3_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH4_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH4_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 4),
		"cmdlist_rch4_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH5_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH5_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 5),
		"cmdlist_rch5_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH6_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH6_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 6),
		"cmdlist_rch6_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH7_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH7_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 7),
		"cmdlist_rch7_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH8_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH8_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 8),
		"cmdlist_rch8_cfg_done"},
	[INTR_ONLINE0_CMDLIST_RCH9_CFG_DONE] = {INTR_ONLINE0_CMDLIST_RCH9_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 9),
		"cmdlist_rch9_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER0_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER0_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 10),
		"cmdlist_composer0_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER1_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER1_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 11),
		"cmdlist_composer1_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER2_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER2_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 12),
		"cmdlist_composer2_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER3_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER3_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 13),
		"cmdlist_composer3_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER4_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER4_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 14),
		"cmdlist_composer4_cfg_done"},
	[INTR_ONLINE0_CMDLIST_COMPOSER5_CFG_DONE] = {INTR_ONLINE0_CMDLIST_COMPOSER5_CFG_DONE,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT + 15),
		"cmdlist_composer5_cfg_done"},
	[INTR_ONLINE0_P1H1_HIST_DONE_INT] = {INTR_ONLINE0_P1H1_HIST_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_HIST_DONE_INT_MASK_SHIFT),
		"p1h1_hist_done_int"},
	[INTR_ONLINE0_P1H1_LPUS_DONE_INT] = {INTR_ONLINE0_P1H1_LPUS_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LPUS_DONE_INT_MASK_SHIFT),
		"p1h1_lpus_done"},
	[INTR_ONLINE0_P1H1_POSTPIPE_DBG_IRQ] = {INTR_ONLINE0_P1H1_POSTPIPE_DBG_IRQ,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT),
		"p1h1_postpipe_dbg_irq"},
	[INTR_ONLINE0_P1H1_GCE_DONE_INT] = {INTR_ONLINE0_P1H1_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_GCE_DONE_INT_MASK_SHIFT),
		"p1h1_gce_done"},
	[INTR_ONLINE0_P1H1_LM_DONE_INT] = {INTR_ONLINE0_P1H1_LM_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LM_DONE_INT_MASK_SHIFT),
		"p1h1_lm_done"},
	[INTR_ONLINE0_FRM_TIMING_ULPS_ENTRY_REQ] = {INTR_ONLINE0_FRM_TIMING_ULPS_ENTRY_REQ,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT),
		"frm_timing_ulps_entry_req"},
	[INTR_ONLINE0_FRM_TIMING_ULPS_EXIT_REQ] = {INTR_ONLINE0_FRM_TIMING_ULPS_EXIT_REQ,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT),
		"frm_timing_ulps_exit_req"},
	[INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_RISE_ERR] = {INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_RISE_ERR,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT),
		"frm_timing_hibernate_st_rise_err"},
	[INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_FALL_ERR] = {INTR_ONLINE0_FRM_TIMING_HIBERNATE_ST_FALL_ERR,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT),
		"frm_timing_hibernate_st_fall_err"},
	[INTR_ONLINE0_P3_POSTPIPE1_GCE_DONE_INT] = {INTR_ONLINE0_P3_POSTPIPE1_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT),
		"p3_postpipe1_gce_done"},
	[INTR_ONLINE0_P3_POSTPIPE2_GCE_DONE_INT] = {INTR_ONLINE0_P3_POSTPIPE2_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT + 1),
		"p3_postpipe2_gce_done"},
	[INTR_ONLINE0_P3_POSTPIPE3_GCE_DONE_INT] = {INTR_ONLINE0_P3_POSTPIPE3_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT + 2),
		"p3_postpipe3_gce_done"},
	[INTR_ONLINE0_P3_POSTPIPE4_GCE_DONE_INT] = {INTR_ONLINE0_P3_POSTPIPE4_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT + 3),
		"p3_postpipe4_gce_done"},
	[INTR_ONLINE0_P3_POSTPIPE5_GCE_DONE_INT] = {INTR_ONLINE0_P3_POSTPIPE5_GCE_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT + 4),
		"p3_postpipe5_gce_done"},
	[INTR_ONLINE0_P3_LPUS_DONE_INT] = {INTR_ONLINE0_P3_LPUS_DONE_INT,
		DPU_INT_ONL0_FUNC1_IRQ_INT_MASK,
		(DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_LPUS_DONE_INT_MASK_SHIFT),
		"p3_lpus_done"},
	[INTR_ONLINE0_DVFS_IRQ] = {INTR_ONLINE0_DVFS_IRQ,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DVFS_IRQ_MASK_SHIFT),
		"dvfs_irq"},
	[INTR_ONLINE0_DFX_DBG_INT] = {INTR_ONLINE0_DFX_DBG_INT,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DFX_DBG_IRQ_MASK_SHIFT),
		"dfx_dbg_irq"},
	[INTR_ONLINE0_P1H0_RDMA_DBG_INT] = {INTR_ONLINE0_P1H0_RDMA_DBG_INT,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H0_RDMA_DBG_IRQ_MASK_SHIFT),
		"part1_rdma_dbg"},
	[INTR_ONLINE0_P2_RDMA_DBG_INT] = {INTR_ONLINE0_P2_RDMA_DBG_INT,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_RDMA_DBG_IRQ_MASK_SHIFT),
		"part2_rdma_dbg"},
	[INTR_ONLINE0_WDMA_DBG_INT] = {INTR_ONLINE0_WDMA_DBG_INT,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_WDMA_DBG_IRQ_MASK_SHIFT),
		"wdma_dbg"},
	[INTR_ONLINE0_CMDLIST_DBG_INT] = {INTR_ONLINE0_CMDLIST_DBG_INT,
		DPU_INT_ONL0_DBG_IRQ_INT_MASK,
		(DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_CMDLIST_DBG_IRQ_MASK_SHIFT),
		"cmdlist_dbg"},
};

static bool is_dbg_irq(enum dpu_intr_id intr_id)
{
	uint32_t mask_offset;

	mask_offset = GET_INTR_REG_OFFSET(intr_id);
	if ((mask_offset - 0x70) % 0x60 == 0) {
		DPU_DEBUG("mask_offset = 0x%x, is debug irq!\n", mask_offset);
		return true;
	}

	return false;
}

enum dpu_intr_id dpu_hw_intr_id_get(enum dpu_hw_intr_id intr_id, uint32_t pipe_id)
{
	enum dpu_intr_id dpu_intr_id;

	if (intr_id >= INTR_FRM_TIMING_MAX) {
		DPU_WARN("invalid intr_id %d\n", intr_id);
		return INTR_TOTAL_HW_IRQ_NUM;
	}

	switch (intr_id) {
		case INTR_FRM_TIMING_VSYNC:
			dpu_intr_id = INTR_ONLINE0_FRM_TIMING_VSYNC +
					pipe_id * (INTR_ONLINE0_MAX + 1);
			break;
		case INTR_FRM_TIMING_EOF:
			dpu_intr_id = INTR_ONLINE0_FRM_TIMING_EOF +
					pipe_id * (INTR_ONLINE0_MAX + 1);
			break;
		case INTR_FRM_TIMING_VACTIVE_START:
			dpu_intr_id = INTR_ONLINE0_FRM_VACTIVE_START +
					pipe_id * (INTR_ONLINE0_MAX + 1);
			break;
		case INTR_FRM_TIMING_CFG_RDY:
			dpu_intr_id = INTR_ONLINE0_NML_CFG_RDY_CLR +
					pipe_id * (INTR_ONLINE0_MAX + 1);
			break;
		case INTR_FRM_TIMING_UNDERFLOW:
			dpu_intr_id = INTR_ONLINE0_FRM_TIMING_UNDERFLOW +
					pipe_id * (INTR_ONLINE0_MAX + 1);
			break;
		case INTR_FRM_COMB_WB_DONE:
			dpu_intr_id = pipe_id == 0 ? INTR_COMBO1_WB0_FRM_DONE :
					INTR_COMBO1_WB1_FRM_DONE;
			break;
		case INTR_FRM_COMB3_WB_DONE:
			dpu_intr_id = pipe_id == 0 ? INTR_COMBO3_WB0_FRM_DONE :
					INTR_COMBO3_WB1_FRM_DONE;
			break;
		default:
			dpu_intr_id = INTR_TOTAL_HW_IRQ_NUM;
			break;
	}

	return dpu_intr_id;
}

enum dpu_intr_type dpu_interrupt_id_to_type(uint32_t intr_id)
{
	if (intr_id < INTR_ONLINE0_MAX)
		return DPU_INTR_ONLINE0;
	else if ((intr_id > INTR_ONLINE0_MAX) && (intr_id < INTR_COMBO1_MAX))
		return DPU_INTR_COMBO1;
	else if ((intr_id > INTR_COMBO1_MAX) && (intr_id < INTR_ONLINE2_MAX))
		return DPU_INTR_ONLINE2;
	else if ((intr_id > INTR_ONLINE2_MAX) && (intr_id < INTR_COMBO3_MAX))
		return DPU_INTR_COMBO3;
	else if ((intr_id > INTR_COMBO3_MAX) && (intr_id < INTR_ONLINE4_MAX))
		return DPU_INTR_ONLINE4;
	else if ((intr_id > INTR_ONLINE4_MAX) && (intr_id < INTR_ONLINE5_MAX))
		return DPU_INTR_ONLINE5;
	else
		return DPU_INTR_TYPE_MAX;
}

void dpu_hw_intr_enable(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_BIT_WRITE(hw, GET_INTR_REG_OFFSET(intr_id), !enable,
		GET_INTR_BIT_SHIFT(intr_id), INTR_BIT_LENGTH, DIRECT_WRITE);
}

bool dpu_hw_intr_status_get(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id)
{
	uint32_t offset;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return 0;
	}

	offset = GET_INTR_REG_OFFSET(intr_id) + INTR_STATUS_REG_OFFSET;

	DPU_ISR_DEBUG("offset = 0x%x, value = 0x%x\n", offset, DPU_REG_READ(hw, offset));
	return !!DPU_BIT_READ(hw, offset, GET_INTR_BIT_SHIFT(intr_id),
		INTR_BIT_LENGTH);
}

bool dpu_hw_intr_raw_get(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id)
{
	uint32_t offset;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return 0;
	}

	if (is_dbg_irq(intr_id)) {
		DPU_INFO("dbg irq has no raw intr\n");
		return 0;
	}

	offset = GET_INTR_REG_OFFSET(intr_id) - INTR_RAW_REG_OFFSET;


	DPU_ISR_DEBUG("offset = 0x%x, value = 0x%x\n", offset, DPU_REG_READ(hw, offset));
	return !!DPU_BIT_READ(hw, offset, GET_INTR_BIT_SHIFT(intr_id),
		INTR_BIT_LENGTH);
}

void dpu_hw_intr_status_clear(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id)
{
	uint32_t raw_offset;
	uint32_t st_offset;
	uint32_t value;
	uint32_t mask_offset;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (is_dbg_irq(intr_id)) {
		DPU_DEBUG("dbg irq status:0x%x\n", DPU_REG_READ_NO_LOG(hw,
				GET_INTR_REG_OFFSET(intr_id) + INTR_STATUS_REG_OFFSET));
		return;
	}

	mask_offset = GET_INTR_REG_OFFSET(intr_id);
	st_offset = mask_offset + INTR_STATUS_REG_OFFSET;
	DPU_ISR_DEBUG("Status reg value: 0x%x\n", DPU_REG_READ(hw, st_offset));

	raw_offset = mask_offset - INTR_RAW_REG_OFFSET;
	value = BIT(GET_INTR_BIT_SHIFT(intr_id));
	DPU_REG_WRITE_NO_LOG(hw, raw_offset, value); /* clear raw&status reg */

	DPU_ISR_DEBUG("Status reg value: 0x%x\n", DPU_REG_READ(hw, st_offset));
}

static void get_intr_pipe_offset(struct intr_offset_info *offset_info,
		enum dpu_intr_type intr_type)
{
	int type = 0;

	type = (int)intr_type;
	if (type >= DPU_INTR_TYPE_MAX) {
		DPU_ERROR("unknow intr_type %d\n", intr_type);
	}

	offset_info->status_off = ONL0_INTR_STATUS_REG_OFFSET + type * 0x60;
	offset_info->enable_off = ONL0_INTR_ENABLE_REG_OFFSET + type * 0x60;
	offset_info->raw_intr_off = ONL0_INTR_RAW_REG_OFFSET + type * 0x60;
	offset_info->reg_num = INTR_PIPE_REG_NUM;
}

void dpu_hw_intr_irq_status_get_all(struct dpu_hw_blk *hw, uint32_t intr_type,
		uint32_t *intr_reg_val, uint32_t intr_reg_num)
{
	struct intr_offset_info offset_info = {0};
	uint32_t index;
	uint32_t func_status_offset;
	uint32_t dbg_status_offset;
	int i;

	if (!hw || intr_type >= DPU_INTR_TYPE_MAX || !intr_reg_val || !intr_reg_num)
		return;

	get_intr_pipe_offset(&offset_info, intr_type);

	if (offset_info.status_off / 4 + offset_info.reg_num >= intr_reg_num)
		return;

	for (i = 0; i < offset_info.reg_num; i++) {
		func_status_offset = offset_info.status_off + i * 0x10;

		index = func_status_offset / 4;
		intr_reg_val[index] = DPU_REG_READ_NO_LOG(hw, func_status_offset);

		DPU_ISR_DEBUG("func_status_offset:0x%x, intr_reg_val[%d]:0x%x\n",
			func_status_offset, index, intr_reg_val[index]);

		/* clear the interrupt */
		DPU_REG_WRITE_NO_LOG(hw, offset_info.raw_intr_off + i * 0x10,
				intr_reg_val[index]);
	}

	dbg_status_offset = offset_info.raw_intr_off + 0x34;
	index = dbg_status_offset / 4;
	intr_reg_val[index] = DPU_REG_READ_NO_LOG(hw, dbg_status_offset);
	DPU_ISR_DEBUG("dbg_status_offset:0x%x, intr_reg_val[%d]:0x%x\n",
		dbg_status_offset, index, intr_reg_val[index]);
}

bool dpu_hw_intr_irq_status_get_from_cache(struct dpu_hw_blk *hw, uint32_t intr_id,
		uint32_t *intr_reg_val, uint32_t intr_reg_num)
{
	uint32_t index;
	uint32_t reg_offset;
	bool ret;

	if (!hw || intr_id >= INTR_ONLINE5_MAX || !intr_reg_val || !intr_reg_num)
		return false;

	reg_offset = GET_INTR_REG_OFFSET(intr_id) + INTR_STATUS_REG_OFFSET;
	index = reg_offset / 4;

	if (index >= intr_reg_num)
		return false;

	ret = !!(intr_reg_val[index] & BIT(GET_INTR_BIT_SHIFT(intr_id)));

	DPU_ISR_DEBUG("intr_id:%d, reg_offset:0x%x, intr_reg_val[%d]:0x%x\n",
		intr_id, reg_offset, index, intr_reg_val[index]);
	return ret;
}

void dpu_hw_intr_irq_status_dump(struct dpu_hw_blk *hw)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_ISR_DEBUG("raw : 0x40: %#x, 0x50: %#x, 0x60: %#x\n",
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC0_IRQ_INT_RAW),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC1_IRQ_INT_RAW),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC2_IRQ_INT_RAW));
	DPU_ISR_DEBUG("mask : 0x48: %#x, 0x58: %#x, 0x68: %#x, 0x70: %#x\n",
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC0_IRQ_INT_MASK),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC1_IRQ_INT_MASK),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC2_IRQ_INT_MASK),
			DPU_REG_READ(hw, DPU_INT_ONL0_DBG_IRQ_INT_MASK));
	DPU_ISR_DEBUG("status : 0x4c: %#x, 0x5c: %#x, 0x6c: %#x, 0x74: %#x\n",
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS),
			DPU_REG_READ(hw, DPU_INT_ONL0_FUNC2_IRQ_INT_STATUS),
			DPU_REG_READ(hw, DPU_INT_ONL0_DBG_IRQ_INT_STATUS));
}

uint32_t dpu_hw_intr_pslverr_dump(struct dpu_hw_blk *hw, uint32_t intr_type)
{
	return 0;
}

void dpu_hw_intr_pslverr_parse(uint32_t value)
{
	/* not support on O3 right now */
}

void dpu_hw_intr_pslverr_enable(struct dpu_hw_blk *hw, enum dpu_intr_type intr_type, bool enable)
{
}

void dpu_hw_intr_pslverr_clear(struct dpu_hw_blk *hw, enum dpu_intr_type intr_type)
{
}

uint32_t dpu_hw_intr_get_nsec_irq_num(void)
{
	/* total non-secure dpu intr reg num */
	return DPU_INT_ONL5_DBG_IRQ_INT_STATUS / 4 + 1;
}

int dpu_irq_type_get(uint32_t mixer_id, uint32_t *type_out)
{
	enum dpu_intr_type intr_type;

	/* refer to mixer features defined in dtsi */
	switch (mixer_id) {
		case MIXER_HW_0:
			intr_type = DPU_INTR_SCENE0;
			break;
		case MIXER_HW_1:
			intr_type = DPU_INTR_SCENE1;
			break;
		case MIXER_HW_2:
			intr_type = DPU_INTR_SCENE2;
			break;
		case MIXER_HW_3:
			intr_type = DPU_INTR_SCENE3;
			break;
		case MIXER_HW_4:
			intr_type = DPU_INTR_SCENE4;
			break;
		case MIXER_HW_5:
			intr_type = DPU_INTR_SCENE5;
			break;
		default:
			DPU_ERROR("incorrect hw_mixer blk_id %d\n", mixer_id);
			goto error_get;
	}

	*type_out = intr_type;
	return 0;

error_get:
	*type_out = DPU_INTR_SCENE_MAX;
	return -1;
}

int dpu_wb_intr_id_get(uint32_t wb_id, uint32_t type,
		enum dpu_intr_id *wb_intr_id_out)
{
	switch (type) {
	case DPU_INTR_SCENE0:
		DPU_ERROR("litexdm not support dpu interrupt type %d\n", type);
		break;
	case DPU_INTR_SCENE1:
		*wb_intr_id_out = dpu_hw_intr_id_get(INTR_FRM_COMB_WB_DONE, wb_id);
		break;
	case DPU_INTR_SCENE3:
		*wb_intr_id_out = dpu_hw_intr_id_get(INTR_FRM_COMB3_WB_DONE, wb_id);
		break;
	default:
		DPU_ERROR("incorrect dpu interrupt type %d\n", type);
		goto error_get;
	}

	return 0;

error_get:
	*wb_intr_id_out = INTR_TOTAL_HW_IRQ_NUM;
	return -1;
}
