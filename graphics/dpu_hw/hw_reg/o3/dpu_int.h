/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_int
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:44
 * author/date  : 2024.8.9/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_INT_REGIF_H__
#define __DPU_INT_REGIF_H__

#define DPU_INT_REG_DEFAULT_NS                           0x0000
#define DPU_INT_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                                                 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_INT_REG_DEFAULT_SE                           0x0004
#define DPU_INT_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                                                 0 /* reg_default_se, W1P, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW                   0x0040
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* onl0_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* onl0_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* onl0_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* onl0_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* onl0_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* onl0_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* onl0_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* onl0_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* onl0_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* onl0_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* onl0_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* onl0_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* onl0_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* onl0_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* onl0_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* onl0_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* onl0_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* onl0_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* onl0_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_WB_FRAME_DONE_RAW_SHIFT                                 21 /* onl0_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_DD_FRAME_DONE_RAW_SHIFT                                 23 /* onl0_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_WB_OVERFLOW_RAW_SHIFT                                   24 /* onl0_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_DD_OVERFLOW_RAW_SHIFT                                   26 /* onl0_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_P1H0_HIST_DONE_RAW_SHIFT                                27 /* onl0_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_P2_HIST_DONE_RAW_SHIFT                                  28 /* onl0_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_RAW_ONL0_P2_PRELTM_DONE_RAW_SHIFT                                29 /* onl0_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE                 0x0044
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* onl0_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* onl0_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* onl0_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* onl0_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* onl0_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* onl0_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* onl0_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* onl0_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* onl0_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* onl0_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* onl0_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* onl0_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* onl0_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* onl0_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* onl0_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* onl0_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* onl0_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* onl0_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* onl0_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_WB_FRAME_DONE_RAW_SHIFT                               21 /* onl0_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_DD_FRAME_DONE_RAW_SHIFT                               23 /* onl0_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_WB_OVERFLOW_RAW_SHIFT                                 24 /* onl0_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_DD_OVERFLOW_RAW_SHIFT                                 26 /* onl0_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_P1H0_HIST_DONE_RAW_SHIFT                              27 /* onl0_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_P2_HIST_DONE_RAW_SHIFT                                28 /* onl0_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_FORCE_ONL0_P2_PRELTM_DONE_RAW_SHIFT                              29 /* onl0_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK                  0x0048
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* onl0_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* onl0_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* onl0_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* onl0_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* onl0_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* onl0_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* onl0_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* onl0_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* onl0_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* onl0_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* onl0_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* onl0_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* onl0_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* onl0_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* onl0_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* onl0_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* onl0_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* onl0_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* onl0_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* onl0_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* onl0_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* onl0_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* onl0_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* onl0_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* onl0_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_ONL0_FUNC0_IRQ_INT_MASK_ONL0_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* onl0_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS                0x004c
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* onl0_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* onl0_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* onl0_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* onl0_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* onl0_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* onl0_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* onl0_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* onl0_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* onl0_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* onl0_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* onl0_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* onl0_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* onl0_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* onl0_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* onl0_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* onl0_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* onl0_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* onl0_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* onl0_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* onl0_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* onl0_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* onl0_wb_overflow_status, RO, 2 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* onl0_dd_overflow_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* onl0_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* onl0_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_ONL0_FUNC0_IRQ_INT_STATUS_ONL0_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* onl0_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW                   0x0050
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* onl0_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* onl0_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* onl0_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* onl0_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* onl0_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* onl0_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* onl0_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* onl0_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* onl0_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P3_GCE_DONE_RAW_SHIFT                                   24 /* onl0_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_RAW_ONL0_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* onl0_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE                 0x0054
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* onl0_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* onl0_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* onl0_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* onl0_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* onl0_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* onl0_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* onl0_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* onl0_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* onl0_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P3_GCE_DONE_RAW_SHIFT                                 24 /* onl0_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_FORCE_ONL0_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* onl0_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK                  0x0058
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* onl0_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* onl0_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* onl0_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* onl0_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* onl0_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* onl0_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* onl0_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* onl0_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* onl0_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* onl0_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_ONL0_FUNC1_IRQ_INT_MASK_ONL0_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* onl0_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS                0x005c
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* onl0_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* onl0_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* onl0_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* onl0_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* onl0_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* onl0_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* onl0_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* onl0_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* onl0_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* onl0_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_ONL0_FUNC1_IRQ_INT_STATUS_ONL0_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* onl0_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_FUNC2_IRQ_INT_RAW                   0x0060
#define DPU_INT_ONL0_FUNC2_IRQ_INT_RAW_ONL0_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* onl0_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_ONL0_FUNC2_IRQ_INT_FORCE                 0x0064
#define DPU_INT_ONL0_FUNC2_IRQ_INT_FORCE_ONL0_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* onl0_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_ONL0_FUNC2_IRQ_INT_MASK                  0x0068
#define DPU_INT_ONL0_FUNC2_IRQ_INT_MASK_ONL0_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_ONL0_FUNC2_IRQ_INT_MASK_ONL0_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* onl0_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_ONL0_FUNC2_IRQ_INT_STATUS                0x006c
#define DPU_INT_ONL0_FUNC2_IRQ_INT_STATUS_ONL0_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_ONL0_FUNC2_IRQ_INT_STATUS_ONL0_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* onl0_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK                    0x0070
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* onl0_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* onl0_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* onl0_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* onl0_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* onl0_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* onl0_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* onl0_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* onl0_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* onl0_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* onl0_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* onl0_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* onl0_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* onl0_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* onl0_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* onl0_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* onl0_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* onl0_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* onl0_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DVFS_IRQ_MASK_MASK                                       0x04000000 /* onl0_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* onl0_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* onl0_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* onl0_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* onl0_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_ONL0_DBG_IRQ_INT_MASK_ONL0_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* onl0_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS                  0x0074
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* onl0_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* onl0_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* onl0_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* onl0_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* onl0_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* onl0_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* onl0_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* onl0_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* onl0_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* onl0_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* onl0_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* onl0_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* onl0_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* onl0_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* onl0_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* onl0_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* onl0_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* onl0_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* onl0_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* onl0_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* onl0_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* onl0_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* onl0_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_ONL0_DBG_IRQ_INT_STATUS_ONL0_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* onl0_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW                   0x00a0
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* cmb1_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* cmb1_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* cmb1_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* cmb1_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* cmb1_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* cmb1_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* cmb1_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* cmb1_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* cmb1_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* cmb1_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* cmb1_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* cmb1_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* cmb1_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* cmb1_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* cmb1_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* cmb1_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* cmb1_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* cmb1_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* cmb1_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_WB_FRAME_DONE_RAW_SHIFT                                 21 /* cmb1_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_DD_FRAME_DONE_RAW_SHIFT                                 23 /* cmb1_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_WB_OVERFLOW_RAW_SHIFT                                   24 /* cmb1_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_DD_OVERFLOW_RAW_SHIFT                                   26 /* cmb1_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_P1H0_HIST_DONE_RAW_SHIFT                                27 /* cmb1_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_P2_HIST_DONE_RAW_SHIFT                                  28 /* cmb1_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_RAW_CMB1_P2_PRELTM_DONE_RAW_SHIFT                                29 /* cmb1_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE                 0x00a4
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* cmb1_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* cmb1_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* cmb1_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* cmb1_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* cmb1_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* cmb1_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* cmb1_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* cmb1_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* cmb1_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* cmb1_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* cmb1_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* cmb1_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* cmb1_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* cmb1_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* cmb1_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* cmb1_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* cmb1_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* cmb1_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* cmb1_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_WB_FRAME_DONE_RAW_SHIFT                               21 /* cmb1_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_DD_FRAME_DONE_RAW_SHIFT                               23 /* cmb1_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_WB_OVERFLOW_RAW_SHIFT                                 24 /* cmb1_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_DD_OVERFLOW_RAW_SHIFT                                 26 /* cmb1_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_P1H0_HIST_DONE_RAW_SHIFT                              27 /* cmb1_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_P2_HIST_DONE_RAW_SHIFT                                28 /* cmb1_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_FORCE_CMB1_P2_PRELTM_DONE_RAW_SHIFT                              29 /* cmb1_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK                  0x00a8
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* cmb1_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* cmb1_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* cmb1_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* cmb1_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* cmb1_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* cmb1_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* cmb1_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* cmb1_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* cmb1_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* cmb1_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* cmb1_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* cmb1_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* cmb1_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* cmb1_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* cmb1_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* cmb1_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* cmb1_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* cmb1_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* cmb1_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* cmb1_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* cmb1_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* cmb1_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* cmb1_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* cmb1_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* cmb1_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_CMB1_FUNC0_IRQ_INT_MASK_CMB1_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* cmb1_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS                0x00ac
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* cmb1_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* cmb1_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* cmb1_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* cmb1_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* cmb1_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* cmb1_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* cmb1_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* cmb1_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* cmb1_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* cmb1_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* cmb1_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* cmb1_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* cmb1_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* cmb1_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* cmb1_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* cmb1_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* cmb1_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* cmb1_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* cmb1_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* cmb1_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* cmb1_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* cmb1_wb_overflow_status, RO, 2 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* cmb1_dd_overflow_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* cmb1_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* cmb1_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_CMB1_FUNC0_IRQ_INT_STATUS_CMB1_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* cmb1_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW                   0x00b0
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* cmb1_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* cmb1_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* cmb1_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* cmb1_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* cmb1_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* cmb1_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* cmb1_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* cmb1_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* cmb1_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P3_GCE_DONE_RAW_SHIFT                                   24 /* cmb1_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_RAW_CMB1_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* cmb1_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE                 0x00b4
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* cmb1_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* cmb1_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* cmb1_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* cmb1_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* cmb1_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* cmb1_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* cmb1_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* cmb1_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* cmb1_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P3_GCE_DONE_RAW_SHIFT                                 24 /* cmb1_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_FORCE_CMB1_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* cmb1_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK                  0x00b8
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* cmb1_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* cmb1_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* cmb1_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* cmb1_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* cmb1_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* cmb1_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* cmb1_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* cmb1_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* cmb1_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* cmb1_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_CMB1_FUNC1_IRQ_INT_MASK_CMB1_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* cmb1_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS                0x00bc
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* cmb1_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* cmb1_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* cmb1_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* cmb1_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* cmb1_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* cmb1_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* cmb1_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* cmb1_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* cmb1_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* cmb1_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_CMB1_FUNC1_IRQ_INT_STATUS_CMB1_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* cmb1_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_CMB1_FUNC2_IRQ_INT_RAW                   0x00c0
#define DPU_INT_CMB1_FUNC2_IRQ_INT_RAW_CMB1_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* cmb1_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_CMB1_FUNC2_IRQ_INT_FORCE                 0x00c4
#define DPU_INT_CMB1_FUNC2_IRQ_INT_FORCE_CMB1_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* cmb1_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_CMB1_FUNC2_IRQ_INT_MASK                  0x00c8
#define DPU_INT_CMB1_FUNC2_IRQ_INT_MASK_CMB1_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_CMB1_FUNC2_IRQ_INT_MASK_CMB1_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* cmb1_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_CMB1_FUNC2_IRQ_INT_STATUS                0x00cc
#define DPU_INT_CMB1_FUNC2_IRQ_INT_STATUS_CMB1_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_CMB1_FUNC2_IRQ_INT_STATUS_CMB1_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* cmb1_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK                    0x00d0
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* cmb1_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* cmb1_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* cmb1_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* cmb1_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* cmb1_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* cmb1_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* cmb1_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* cmb1_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* cmb1_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* cmb1_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* cmb1_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* cmb1_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* cmb1_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* cmb1_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* cmb1_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* cmb1_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* cmb1_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* cmb1_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DVFS_IRQ_MASK_MASK                                       0x04000000 /* cmb1_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* cmb1_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* cmb1_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* cmb1_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* cmb1_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_CMB1_DBG_IRQ_INT_MASK_CMB1_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* cmb1_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS                  0x00d4
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* cmb1_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* cmb1_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* cmb1_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* cmb1_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* cmb1_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* cmb1_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* cmb1_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* cmb1_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* cmb1_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* cmb1_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* cmb1_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* cmb1_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* cmb1_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* cmb1_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* cmb1_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* cmb1_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* cmb1_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* cmb1_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* cmb1_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* cmb1_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* cmb1_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* cmb1_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* cmb1_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_CMB1_DBG_IRQ_INT_STATUS_CMB1_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* cmb1_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW                   0x0100
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* onl2_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* onl2_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* onl2_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* onl2_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* onl2_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* onl2_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* onl2_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* onl2_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* onl2_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* onl2_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* onl2_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* onl2_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* onl2_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* onl2_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* onl2_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* onl2_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* onl2_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* onl2_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* onl2_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_WB_FRAME_DONE_RAW_SHIFT                                 21 /* onl2_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_DD_FRAME_DONE_RAW_SHIFT                                 23 /* onl2_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_WB_OVERFLOW_RAW_SHIFT                                   24 /* onl2_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_DD_OVERFLOW_RAW_SHIFT                                   26 /* onl2_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_P1H0_HIST_DONE_RAW_SHIFT                                27 /* onl2_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_P2_HIST_DONE_RAW_SHIFT                                  28 /* onl2_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_RAW_ONL2_P2_PRELTM_DONE_RAW_SHIFT                                29 /* onl2_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE                 0x0104
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* onl2_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* onl2_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* onl2_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* onl2_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* onl2_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* onl2_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* onl2_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* onl2_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* onl2_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* onl2_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* onl2_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* onl2_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* onl2_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* onl2_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* onl2_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* onl2_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* onl2_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* onl2_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* onl2_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_WB_FRAME_DONE_RAW_SHIFT                               21 /* onl2_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_DD_FRAME_DONE_RAW_SHIFT                               23 /* onl2_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_WB_OVERFLOW_RAW_SHIFT                                 24 /* onl2_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_DD_OVERFLOW_RAW_SHIFT                                 26 /* onl2_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_P1H0_HIST_DONE_RAW_SHIFT                              27 /* onl2_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_P2_HIST_DONE_RAW_SHIFT                                28 /* onl2_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_FORCE_ONL2_P2_PRELTM_DONE_RAW_SHIFT                              29 /* onl2_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK                  0x0108
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* onl2_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* onl2_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* onl2_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* onl2_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* onl2_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* onl2_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* onl2_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* onl2_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* onl2_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* onl2_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* onl2_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* onl2_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* onl2_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* onl2_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* onl2_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* onl2_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* onl2_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* onl2_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* onl2_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* onl2_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* onl2_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* onl2_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* onl2_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* onl2_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* onl2_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_ONL2_FUNC0_IRQ_INT_MASK_ONL2_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* onl2_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS                0x010c
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* onl2_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* onl2_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* onl2_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* onl2_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* onl2_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* onl2_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* onl2_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* onl2_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* onl2_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* onl2_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* onl2_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* onl2_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* onl2_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* onl2_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* onl2_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* onl2_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* onl2_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* onl2_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* onl2_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* onl2_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* onl2_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* onl2_wb_overflow_status, RO, 2 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* onl2_dd_overflow_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* onl2_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* onl2_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_ONL2_FUNC0_IRQ_INT_STATUS_ONL2_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* onl2_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW                   0x0110
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* onl2_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* onl2_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* onl2_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* onl2_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* onl2_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* onl2_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* onl2_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* onl2_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* onl2_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P3_GCE_DONE_RAW_SHIFT                                   24 /* onl2_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_RAW_ONL2_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* onl2_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE                 0x0114
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* onl2_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* onl2_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* onl2_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* onl2_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* onl2_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* onl2_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* onl2_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* onl2_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* onl2_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P3_GCE_DONE_RAW_SHIFT                                 24 /* onl2_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_FORCE_ONL2_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* onl2_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK                  0x0118
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* onl2_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* onl2_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* onl2_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* onl2_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* onl2_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* onl2_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* onl2_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* onl2_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* onl2_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* onl2_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_ONL2_FUNC1_IRQ_INT_MASK_ONL2_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* onl2_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS                0x011c
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* onl2_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* onl2_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* onl2_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* onl2_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* onl2_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* onl2_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* onl2_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* onl2_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* onl2_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* onl2_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_ONL2_FUNC1_IRQ_INT_STATUS_ONL2_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* onl2_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL2_FUNC2_IRQ_INT_RAW                   0x0120
#define DPU_INT_ONL2_FUNC2_IRQ_INT_RAW_ONL2_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* onl2_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_ONL2_FUNC2_IRQ_INT_FORCE                 0x0124
#define DPU_INT_ONL2_FUNC2_IRQ_INT_FORCE_ONL2_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* onl2_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_ONL2_FUNC2_IRQ_INT_MASK                  0x0128
#define DPU_INT_ONL2_FUNC2_IRQ_INT_MASK_ONL2_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_ONL2_FUNC2_IRQ_INT_MASK_ONL2_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* onl2_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_ONL2_FUNC2_IRQ_INT_STATUS                0x012c
#define DPU_INT_ONL2_FUNC2_IRQ_INT_STATUS_ONL2_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_ONL2_FUNC2_IRQ_INT_STATUS_ONL2_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* onl2_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK                    0x0130
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* onl2_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* onl2_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* onl2_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* onl2_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* onl2_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* onl2_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* onl2_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* onl2_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* onl2_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* onl2_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* onl2_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* onl2_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* onl2_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* onl2_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* onl2_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* onl2_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* onl2_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* onl2_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DVFS_IRQ_MASK_MASK                                       0x04000000 /* onl2_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* onl2_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* onl2_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* onl2_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* onl2_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_ONL2_DBG_IRQ_INT_MASK_ONL2_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* onl2_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS                  0x0134
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* onl2_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* onl2_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* onl2_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* onl2_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* onl2_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* onl2_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* onl2_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* onl2_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* onl2_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* onl2_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* onl2_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* onl2_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* onl2_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* onl2_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* onl2_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* onl2_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* onl2_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* onl2_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* onl2_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* onl2_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* onl2_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* onl2_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* onl2_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_ONL2_DBG_IRQ_INT_STATUS_ONL2_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* onl2_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW                   0x0160
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* cmb3_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* cmb3_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* cmb3_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* cmb3_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* cmb3_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* cmb3_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* cmb3_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* cmb3_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* cmb3_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* cmb3_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* cmb3_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* cmb3_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* cmb3_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* cmb3_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* cmb3_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* cmb3_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* cmb3_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* cmb3_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* cmb3_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_WB_FRAME_DONE_RAW_SHIFT                                 21 /* cmb3_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_DD_FRAME_DONE_RAW_SHIFT                                 23 /* cmb3_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_WB_OVERFLOW_RAW_SHIFT                                   24 /* cmb3_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_DD_OVERFLOW_RAW_SHIFT                                   26 /* cmb3_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_P1H0_HIST_DONE_RAW_SHIFT                                27 /* cmb3_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_P2_HIST_DONE_RAW_SHIFT                                  28 /* cmb3_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_RAW_CMB3_P2_PRELTM_DONE_RAW_SHIFT                                29 /* cmb3_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE                 0x0164
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* cmb3_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* cmb3_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* cmb3_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* cmb3_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* cmb3_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* cmb3_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* cmb3_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* cmb3_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* cmb3_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* cmb3_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* cmb3_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* cmb3_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* cmb3_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* cmb3_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* cmb3_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* cmb3_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* cmb3_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* cmb3_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* cmb3_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_WB_FRAME_DONE_RAW_SHIFT                               21 /* cmb3_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_DD_FRAME_DONE_RAW_SHIFT                               23 /* cmb3_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_WB_OVERFLOW_RAW_SHIFT                                 24 /* cmb3_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_DD_OVERFLOW_RAW_SHIFT                                 26 /* cmb3_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_P1H0_HIST_DONE_RAW_SHIFT                              27 /* cmb3_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_P2_HIST_DONE_RAW_SHIFT                                28 /* cmb3_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_FORCE_CMB3_P2_PRELTM_DONE_RAW_SHIFT                              29 /* cmb3_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK                  0x0168
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* cmb3_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* cmb3_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* cmb3_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* cmb3_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* cmb3_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* cmb3_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* cmb3_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* cmb3_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* cmb3_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* cmb3_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* cmb3_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* cmb3_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* cmb3_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* cmb3_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* cmb3_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* cmb3_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* cmb3_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* cmb3_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* cmb3_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* cmb3_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* cmb3_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* cmb3_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* cmb3_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* cmb3_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* cmb3_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_CMB3_FUNC0_IRQ_INT_MASK_CMB3_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* cmb3_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS                0x016c
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* cmb3_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* cmb3_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* cmb3_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* cmb3_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* cmb3_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* cmb3_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* cmb3_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* cmb3_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* cmb3_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* cmb3_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* cmb3_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* cmb3_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* cmb3_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* cmb3_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* cmb3_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* cmb3_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* cmb3_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* cmb3_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* cmb3_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* cmb3_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* cmb3_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* cmb3_wb_overflow_status, RO, 2 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* cmb3_dd_overflow_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* cmb3_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* cmb3_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_CMB3_FUNC0_IRQ_INT_STATUS_CMB3_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* cmb3_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW                   0x0170
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* cmb3_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* cmb3_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* cmb3_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* cmb3_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* cmb3_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* cmb3_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* cmb3_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* cmb3_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* cmb3_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P3_GCE_DONE_RAW_SHIFT                                   24 /* cmb3_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_RAW_CMB3_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* cmb3_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE                 0x0174
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* cmb3_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* cmb3_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* cmb3_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* cmb3_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* cmb3_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* cmb3_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* cmb3_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* cmb3_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* cmb3_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P3_GCE_DONE_RAW_SHIFT                                 24 /* cmb3_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_FORCE_CMB3_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* cmb3_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK                  0x0178
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* cmb3_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* cmb3_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* cmb3_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* cmb3_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* cmb3_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* cmb3_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* cmb3_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* cmb3_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* cmb3_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* cmb3_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_CMB3_FUNC1_IRQ_INT_MASK_CMB3_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* cmb3_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS                0x017c
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* cmb3_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* cmb3_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* cmb3_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* cmb3_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* cmb3_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* cmb3_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* cmb3_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* cmb3_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* cmb3_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* cmb3_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_CMB3_FUNC1_IRQ_INT_STATUS_CMB3_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* cmb3_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_CMB3_FUNC2_IRQ_INT_RAW                   0x0180
#define DPU_INT_CMB3_FUNC2_IRQ_INT_RAW_CMB3_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* cmb3_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_CMB3_FUNC2_IRQ_INT_FORCE                 0x0184
#define DPU_INT_CMB3_FUNC2_IRQ_INT_FORCE_CMB3_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* cmb3_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_CMB3_FUNC2_IRQ_INT_MASK                  0x0188
#define DPU_INT_CMB3_FUNC2_IRQ_INT_MASK_CMB3_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_CMB3_FUNC2_IRQ_INT_MASK_CMB3_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* cmb3_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_CMB3_FUNC2_IRQ_INT_STATUS                0x018c
#define DPU_INT_CMB3_FUNC2_IRQ_INT_STATUS_CMB3_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_CMB3_FUNC2_IRQ_INT_STATUS_CMB3_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* cmb3_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK                    0x0190
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* cmb3_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* cmb3_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* cmb3_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* cmb3_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* cmb3_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* cmb3_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* cmb3_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* cmb3_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* cmb3_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* cmb3_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* cmb3_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* cmb3_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* cmb3_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* cmb3_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* cmb3_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* cmb3_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* cmb3_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* cmb3_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DVFS_IRQ_MASK_MASK                                       0x04000000 /* cmb3_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* cmb3_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* cmb3_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* cmb3_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* cmb3_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_CMB3_DBG_IRQ_INT_MASK_CMB3_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* cmb3_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS                  0x0194
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* cmb3_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* cmb3_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* cmb3_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* cmb3_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* cmb3_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* cmb3_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* cmb3_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* cmb3_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* cmb3_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* cmb3_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* cmb3_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* cmb3_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* cmb3_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* cmb3_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* cmb3_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* cmb3_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* cmb3_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* cmb3_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* cmb3_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* cmb3_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* cmb3_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* cmb3_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* cmb3_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_CMB3_DBG_IRQ_INT_STATUS_CMB3_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* cmb3_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW                   0x01c0
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* onl4_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* onl4_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* onl4_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* onl4_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* onl4_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* onl4_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* onl4_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* onl4_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* onl4_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* onl4_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* onl4_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* onl4_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* onl4_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* onl4_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* onl4_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* onl4_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* onl4_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* onl4_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* onl4_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_WB_FRAME_DONE_RAW_SHIFT                                 21 /* onl4_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_DD_FRAME_DONE_RAW_SHIFT                                 23 /* onl4_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_WB_OVERFLOW_RAW_SHIFT                                   24 /* onl4_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_DD_OVERFLOW_RAW_SHIFT                                   26 /* onl4_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_P1H0_HIST_DONE_RAW_SHIFT                                27 /* onl4_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_P2_HIST_DONE_RAW_SHIFT                                  28 /* onl4_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_RAW_ONL4_P2_PRELTM_DONE_RAW_SHIFT                                29 /* onl4_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE                 0x01c4
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* onl4_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* onl4_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* onl4_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* onl4_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* onl4_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* onl4_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* onl4_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* onl4_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* onl4_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* onl4_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* onl4_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* onl4_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* onl4_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* onl4_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* onl4_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* onl4_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* onl4_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* onl4_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* onl4_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_WB_FRAME_DONE_RAW_SHIFT                               21 /* onl4_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_DD_FRAME_DONE_RAW_SHIFT                               23 /* onl4_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_WB_OVERFLOW_RAW_SHIFT                                 24 /* onl4_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_DD_OVERFLOW_RAW_SHIFT                                 26 /* onl4_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_P1H0_HIST_DONE_RAW_SHIFT                              27 /* onl4_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_P2_HIST_DONE_RAW_SHIFT                                28 /* onl4_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_FORCE_ONL4_P2_PRELTM_DONE_RAW_SHIFT                              29 /* onl4_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK                  0x01c8
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* onl4_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* onl4_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* onl4_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* onl4_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* onl4_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* onl4_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* onl4_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* onl4_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* onl4_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* onl4_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* onl4_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* onl4_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* onl4_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* onl4_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* onl4_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* onl4_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* onl4_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* onl4_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* onl4_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* onl4_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* onl4_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* onl4_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* onl4_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* onl4_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* onl4_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_ONL4_FUNC0_IRQ_INT_MASK_ONL4_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* onl4_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS                0x01cc
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* onl4_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* onl4_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* onl4_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* onl4_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* onl4_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* onl4_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* onl4_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* onl4_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* onl4_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* onl4_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* onl4_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* onl4_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* onl4_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* onl4_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* onl4_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* onl4_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* onl4_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* onl4_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* onl4_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* onl4_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* onl4_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* onl4_wb_overflow_status, RO, 2 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* onl4_dd_overflow_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* onl4_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* onl4_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_ONL4_FUNC0_IRQ_INT_STATUS_ONL4_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* onl4_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW                   0x01d0
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* onl4_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* onl4_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* onl4_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* onl4_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* onl4_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* onl4_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* onl4_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* onl4_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* onl4_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P3_GCE_DONE_RAW_SHIFT                                   24 /* onl4_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_RAW_ONL4_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* onl4_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE                 0x01d4
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* onl4_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* onl4_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* onl4_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* onl4_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* onl4_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* onl4_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* onl4_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* onl4_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* onl4_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P3_GCE_DONE_RAW_SHIFT                                 24 /* onl4_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_FORCE_ONL4_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* onl4_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK                  0x01d8
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* onl4_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* onl4_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* onl4_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* onl4_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* onl4_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* onl4_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* onl4_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* onl4_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* onl4_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* onl4_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_ONL4_FUNC1_IRQ_INT_MASK_ONL4_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* onl4_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS                0x01dc
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* onl4_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* onl4_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* onl4_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* onl4_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* onl4_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* onl4_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* onl4_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* onl4_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* onl4_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* onl4_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_ONL4_FUNC1_IRQ_INT_STATUS_ONL4_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* onl4_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL4_FUNC2_IRQ_INT_RAW                   0x01e0
#define DPU_INT_ONL4_FUNC2_IRQ_INT_RAW_ONL4_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* onl4_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_ONL4_FUNC2_IRQ_INT_FORCE                 0x01e4
#define DPU_INT_ONL4_FUNC2_IRQ_INT_FORCE_ONL4_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* onl4_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_ONL4_FUNC2_IRQ_INT_MASK                  0x01e8
#define DPU_INT_ONL4_FUNC2_IRQ_INT_MASK_ONL4_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_ONL4_FUNC2_IRQ_INT_MASK_ONL4_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* onl4_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_ONL4_FUNC2_IRQ_INT_STATUS                0x01ec
#define DPU_INT_ONL4_FUNC2_IRQ_INT_STATUS_ONL4_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_ONL4_FUNC2_IRQ_INT_STATUS_ONL4_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* onl4_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK                    0x01f0
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* onl4_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* onl4_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* onl4_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* onl4_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* onl4_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* onl4_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* onl4_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* onl4_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* onl4_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* onl4_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* onl4_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* onl4_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* onl4_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* onl4_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* onl4_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* onl4_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* onl4_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* onl4_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DVFS_IRQ_MASK_MASK                                       0x04000000 /* onl4_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* onl4_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* onl4_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* onl4_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* onl4_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_ONL4_DBG_IRQ_INT_MASK_ONL4_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* onl4_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS                  0x01f4
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* onl4_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* onl4_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* onl4_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* onl4_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* onl4_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* onl4_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* onl4_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* onl4_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* onl4_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* onl4_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* onl4_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* onl4_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* onl4_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* onl4_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* onl4_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* onl4_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* onl4_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* onl4_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* onl4_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* onl4_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* onl4_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* onl4_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* onl4_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_ONL4_DBG_IRQ_INT_STATUS_ONL4_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* onl4_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW                   0x0220
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_SOF_RAW_SHIFT                            0 /* onl5_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                        1 /* onl5_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_EOF_RAW_SHIFT                            2 /* onl5_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                         3 /* onl5_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                        4 /* onl5_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                          6 /* onl5_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                      7 /* onl5_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                        8 /* onl5_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                         9 /* onl5_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                  10 /* onl5_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                   11 /* onl5_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT                 12 /* onl5_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT                 13 /* onl5_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_HOF_RAW_SHIFT                            14 /* onl5_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                  15 /* onl5_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT               16 /* onl5_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_WB_FRM_DONE_RAW_SHIFT                               17 /* onl5_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_SW_CLR_DONE_RAW_SHIFT                               19 /* onl5_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                           20 /* onl5_ctl_nml_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_WB_FRAME_DONE_RAW_SHIFT                                 21 /* onl5_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_DD_FRAME_DONE_RAW_SHIFT                                 23 /* onl5_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_WB_OVERFLOW_RAW_SHIFT                                   24 /* onl5_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_DD_OVERFLOW_RAW_SHIFT                                   26 /* onl5_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_P1H0_HIST_DONE_RAW_SHIFT                                27 /* onl5_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_P2_HIST_DONE_RAW_SHIFT                                  28 /* onl5_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_RAW_ONL5_P2_PRELTM_DONE_RAW_SHIFT                                29 /* onl5_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE                 0x0224
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_SOF_RAW_SHIFT                          0 /* onl5_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                      1 /* onl5_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_EOF_RAW_SHIFT                          2 /* onl5_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                       3 /* onl5_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                      4 /* onl5_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                        6 /* onl5_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                    7 /* onl5_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                      8 /* onl5_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                       9 /* onl5_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT                10 /* onl5_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT                 11 /* onl5_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT               12 /* onl5_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT               13 /* onl5_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_HOF_RAW_SHIFT                          14 /* onl5_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT                15 /* onl5_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT             16 /* onl5_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_WB_FRM_DONE_RAW_SHIFT                             17 /* onl5_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_SW_CLR_DONE_RAW_SHIFT                             19 /* onl5_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_CTL_NML_CFG_RDY_CLR_RAW_SHIFT                         20 /* onl5_ctl_nml_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_WB_FRAME_DONE_RAW_SHIFT                               21 /* onl5_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_DD_FRAME_DONE_RAW_SHIFT                               23 /* onl5_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_WB_OVERFLOW_RAW_SHIFT                                 24 /* onl5_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_DD_OVERFLOW_RAW_SHIFT                                 26 /* onl5_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_P1H0_HIST_DONE_RAW_SHIFT                              27 /* onl5_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_P2_HIST_DONE_RAW_SHIFT                                28 /* onl5_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_FORCE_ONL5_P2_PRELTM_DONE_RAW_SHIFT                              29 /* onl5_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK                  0x0228
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SOF_MASK_SHIFT                          0
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SOF_MASK_MASK                           0x00000001 /* onl5_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                      1
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_VACT_ST_MASK_MASK                       0x00000002 /* onl5_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_EOF_MASK_SHIFT                          2
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_EOF_MASK_MASK                           0x00000004 /* onl5_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                       3
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_UNFLOW_MASK_MASK                        0x00000008 /* onl5_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                      4
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                       0x00000030 /* onl5_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                        6
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_CLOSE_MASK_MASK                         0x00000040 /* onl5_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                    7
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                     0x00000080 /* onl5_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                      8
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                       0x00000100 /* onl5_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                       9
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_TE_DET_MASK_MASK                        0x00000200 /* onl5_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT                10
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK                 0x00000400 /* onl5_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT                 11
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK                  0x00000800 /* onl5_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT               12
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK                0x00001000 /* onl5_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT               13
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK                0x00002000 /* onl5_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HOF_MASK_SHIFT                          14
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HOF_MASK_MASK                           0x00004000 /* onl5_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT                15
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK                 0x00008000 /* onl5_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT             16
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK              0x00010000 /* onl5_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_WB_FRM_DONE_MASK_SHIFT                             17
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_WB_FRM_DONE_MASK_MASK                              0x00060000 /* onl5_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_SW_CLR_DONE_MASK_SHIFT                             19
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_SW_CLR_DONE_MASK_MASK                              0x00080000 /* onl5_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_NML_CFG_RDY_CLR_MASK_SHIFT                         20
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_CTL_NML_CFG_RDY_CLR_MASK_MASK                          0x00100000 /* onl5_ctl_nml_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_WB_FRAME_DONE_MASK_SHIFT                               21
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_WB_FRAME_DONE_MASK_MASK                                0x00600000 /* onl5_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_DD_FRAME_DONE_MASK_SHIFT                               23
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_DD_FRAME_DONE_MASK_MASK                                0x00800000 /* onl5_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_WB_OVERFLOW_MASK_SHIFT                                 24
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_WB_OVERFLOW_MASK_MASK                                  0x03000000 /* onl5_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_DD_OVERFLOW_MASK_SHIFT                                 26
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_DD_OVERFLOW_MASK_MASK                                  0x04000000 /* onl5_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P1H0_HIST_DONE_MASK_SHIFT                              27
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P1H0_HIST_DONE_MASK_MASK                               0x08000000 /* onl5_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P2_HIST_DONE_MASK_SHIFT                                28
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P2_HIST_DONE_MASK_MASK                                 0x10000000 /* onl5_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P2_PRELTM_DONE_MASK_SHIFT                              29
#define DPU_INT_ONL5_FUNC0_IRQ_INT_MASK_ONL5_P2_PRELTM_DONE_MASK_MASK                               0x20000000 /* onl5_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS                0x022c
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SOF_STATUS_SHIFT                      0
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SOF_STATUS_MASK                       0x00000001 /* onl5_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT                  1
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_VACT_ST_STATUS_MASK                   0x00000002 /* onl5_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_EOF_STATUS_SHIFT                      2
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_EOF_STATUS_MASK                       0x00000004 /* onl5_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT                   3
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                    0x00000008 /* onl5_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT                  4
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK                   0x00000030 /* onl5_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                    6
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_CLOSE_STATUS_MASK                     0x00000040 /* onl5_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT                7
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK                 0x00000080 /* onl5_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT                  8
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK                   0x00000100 /* onl5_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT                   9
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_TE_DET_STATUS_MASK                    0x00000200 /* onl5_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT            10
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK             0x00000400 /* onl5_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT             11
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK              0x00000800 /* onl5_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT           12
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK            0x00001000 /* onl5_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT           13
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK            0x00002000 /* onl5_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HOF_STATUS_SHIFT                      14
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HOF_STATUS_MASK                       0x00004000 /* onl5_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT            15
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK             0x00008000 /* onl5_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT         16
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK          0x00010000 /* onl5_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_WB_FRM_DONE_STATUS_SHIFT                         17
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_WB_FRM_DONE_STATUS_MASK                          0x00060000 /* onl5_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_SW_CLR_DONE_STATUS_SHIFT                         19
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_SW_CLR_DONE_STATUS_MASK                          0x00080000 /* onl5_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_NML_CFG_RDY_CLR_STATUS_SHIFT                     20
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_CTL_NML_CFG_RDY_CLR_STATUS_MASK                      0x00100000 /* onl5_ctl_nml_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_WB_FRAME_DONE_STATUS_SHIFT                           21
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_WB_FRAME_DONE_STATUS_MASK                            0x00600000 /* onl5_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_DD_FRAME_DONE_STATUS_SHIFT                           23
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_DD_FRAME_DONE_STATUS_MASK                            0x00800000 /* onl5_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_WB_OVERFLOW_STATUS_SHIFT                             24
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_WB_OVERFLOW_STATUS_MASK                              0x03000000 /* onl5_wb_overflow_status, RO, 2 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_DD_OVERFLOW_STATUS_SHIFT                             26
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_DD_OVERFLOW_STATUS_MASK                              0x04000000 /* onl5_dd_overflow_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P1H0_HIST_DONE_STATUS_SHIFT                          27
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P1H0_HIST_DONE_STATUS_MASK                           0x08000000 /* onl5_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P2_HIST_DONE_STATUS_SHIFT                            28
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P2_HIST_DONE_STATUS_MASK                             0x10000000 /* onl5_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P2_PRELTM_DONE_STATUS_SHIFT                          29
#define DPU_INT_ONL5_FUNC0_IRQ_INT_STATUS_ONL5_P2_PRELTM_DONE_STATUS_MASK                           0x20000000 /* onl5_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW                   0x0230
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                       0 /* onl5_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT          16 /* onl5_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT          17 /* onl5_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                  18 /* onl5_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT                 19 /* onl5_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P1H1_GCE_DONE_INT_RAW_SHIFT                             20 /* onl5_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P1H1_LM_DONE_INT_RAW_SHIFT                              21 /* onl5_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P1H1_HIST_DONE_INT_RAW_SHIFT                            22 /* onl5_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P1H1_LPUS_DONE_INT_RAW_SHIFT                            23 /* onl5_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P3_GCE_DONE_RAW_SHIFT                                   24 /* onl5_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_RAW_ONL5_P3_LPUS_DONE_INT_RAW_SHIFT                              29 /* onl5_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE                 0x0234
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                     0 /* onl5_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT        16 /* onl5_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT        17 /* onl5_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT                18 /* onl5_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT               19 /* onl5_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P1H1_GCE_DONE_INT_RAW_SHIFT                           20 /* onl5_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P1H1_LM_DONE_INT_RAW_SHIFT                            21 /* onl5_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P1H1_HIST_DONE_INT_RAW_SHIFT                          22 /* onl5_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P1H1_LPUS_DONE_INT_RAW_SHIFT                          23 /* onl5_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P3_GCE_DONE_RAW_SHIFT                                 24 /* onl5_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_FORCE_ONL5_P3_LPUS_DONE_INT_RAW_SHIFT                            29 /* onl5_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK                  0x0238
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                     0
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                      0x0000ffff /* onl5_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT        16
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK         0x00010000 /* onl5_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT        17
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK         0x00020000 /* onl5_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT                18
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK                 0x00040000 /* onl5_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT               19
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK                0x00080000 /* onl5_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_GCE_DONE_INT_MASK_SHIFT                           20
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_GCE_DONE_INT_MASK_MASK                            0x00100000 /* onl5_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_LM_DONE_INT_MASK_SHIFT                            21
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_LM_DONE_INT_MASK_MASK                             0x00200000 /* onl5_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_HIST_DONE_INT_MASK_SHIFT                          22
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_HIST_DONE_INT_MASK_MASK                           0x00400000 /* onl5_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_LPUS_DONE_INT_MASK_SHIFT                          23
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P1H1_LPUS_DONE_INT_MASK_MASK                           0x00800000 /* onl5_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P3_GCE_DONE_MASK_SHIFT                                 24
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P3_GCE_DONE_MASK_MASK                                  0x1f000000 /* onl5_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P3_LPUS_DONE_INT_MASK_SHIFT                            29
#define DPU_INT_ONL5_FUNC1_IRQ_INT_MASK_ONL5_P3_LPUS_DONE_INT_MASK_MASK                             0x20000000 /* onl5_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS                0x023c
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT                 0
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK                  0x0000ffff /* onl5_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT    16
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK     0x00010000 /* onl5_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT    17
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK     0x00020000 /* onl5_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT            18
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK             0x00040000 /* onl5_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT           19
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK            0x00080000 /* onl5_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_GCE_DONE_INT_STATUS_SHIFT                       20
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_GCE_DONE_INT_STATUS_MASK                        0x00100000 /* onl5_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_LM_DONE_INT_STATUS_SHIFT                        21
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_LM_DONE_INT_STATUS_MASK                         0x00200000 /* onl5_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_HIST_DONE_INT_STATUS_SHIFT                      22
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_HIST_DONE_INT_STATUS_MASK                       0x00400000 /* onl5_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_LPUS_DONE_INT_STATUS_SHIFT                      23
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P1H1_LPUS_DONE_INT_STATUS_MASK                       0x00800000 /* onl5_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P3_GCE_DONE_STATUS_SHIFT                             24
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P3_GCE_DONE_STATUS_MASK                              0x1f000000 /* onl5_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P3_LPUS_DONE_INT_STATUS_SHIFT                        29
#define DPU_INT_ONL5_FUNC1_IRQ_INT_STATUS_ONL5_P3_LPUS_DONE_INT_STATUS_MASK                         0x20000000 /* onl5_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL5_FUNC2_IRQ_INT_RAW                   0x0240
#define DPU_INT_ONL5_FUNC2_IRQ_INT_RAW_ONL5_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                     0 /* onl5_cmdlist_ch_enter_pend_nml_raw, W1C, 1 bit */
#define DPU_INT_ONL5_FUNC2_IRQ_INT_FORCE                 0x0244
#define DPU_INT_ONL5_FUNC2_IRQ_INT_FORCE_ONL5_CMDLIST_CH_ENTER_PEND_NML_RAW_SHIFT                   0 /* onl5_cmdlist_ch_enter_pend_nml_raw, W1S, 1 bit */
#define DPU_INT_ONL5_FUNC2_IRQ_INT_MASK                  0x0248
#define DPU_INT_ONL5_FUNC2_IRQ_INT_MASK_ONL5_CMDLIST_CH_ENTER_PEND_NML_MASK_SHIFT                   0
#define DPU_INT_ONL5_FUNC2_IRQ_INT_MASK_ONL5_CMDLIST_CH_ENTER_PEND_NML_MASK_MASK                    0x0000ffff /* onl5_cmdlist_ch_enter_pend_nml_mask, RW, 16 bit */
#define DPU_INT_ONL5_FUNC2_IRQ_INT_STATUS                0x024c
#define DPU_INT_ONL5_FUNC2_IRQ_INT_STATUS_ONL5_CMDLIST_CH_ENTER_PEND_NML_STATUS_SHIFT               0
#define DPU_INT_ONL5_FUNC2_IRQ_INT_STATUS_ONL5_CMDLIST_CH_ENTER_PEND_NML_STATUS_MASK                0x0000ffff /* onl5_cmdlist_ch_enter_pend_nml_status, RO, 16 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK                    0x0250
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                             0
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H0_RDMA_DBG_IRQ_MASK_MASK                              0x00000001 /* onl5_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_RDMA_DBG_IRQ_MASK_SHIFT                               1
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_RDMA_DBG_IRQ_MASK_MASK                                0x00000002 /* onl5_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DSC_RDMA_DBG_IRQ_MASK_SHIFT                              2
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DSC_RDMA_DBG_IRQ_MASK_MASK                               0x00000004 /* onl5_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_WDMA_DBG_IRQ_MASK_SHIFT                                  3
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_WDMA_DBG_IRQ_MASK_MASK                                   0x00000008 /* onl5_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_CTL_DBG_IRQ_MASK_SHIFT                                   4
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_CTL_DBG_IRQ_MASK_MASK                                    0x00000010 /* onl5_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_CMDLIST_DBG_IRQ_MASK_SHIFT                               5
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_CMDLIST_DBG_IRQ_MASK_MASK                                0x00000020 /* onl5_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                          6
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                           0x00000040 /* onl5_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                            7
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_OUTCTRL_DBG_IRQ_MASK_MASK                             0x00000080 /* onl5_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                         8
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                          0x00000100 /* onl5_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                           9
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_POSTPIPE_DBG_IRQ_MASK_MASK                            0x00000200 /* onl5_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                       10
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                        0x00000400 /* onl5_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                         11
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                          0x00000800 /* onl5_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                         12
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                          0x00001000 /* onl5_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_CMP_SEC_IRQ_MASK_SHIFT                              14
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_CMP_SEC_IRQ_MASK_MASK                               0x0000c000 /* onl5_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_CMP_SEC_IRQ_MASK_SHIFT                                16
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_CMP_SEC_IRQ_MASK_MASK                                 0x000f0000 /* onl5_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_OBUF_DBG_IRQ_MASK_SHIFT                                  20
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_OBUF_DBG_IRQ_MASK_MASK                                   0x00300000 /* onl5_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_DSC_ERR_IRQ_MASK_SHIFT                              22
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P1H1_DSC_ERR_IRQ_MASK_MASK                               0x00c00000 /* onl5_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_DSC_ERR_IRQ_MASK_SHIFT                                24
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_P3_DSC_ERR_IRQ_MASK_MASK                                 0x03000000 /* onl5_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DVFS_IRQ_MASK_SHIFT                                      26
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DVFS_IRQ_MASK_MASK                                       0x04000000 /* onl5_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_LBUS_ERR_IRQ_MASK_SHIFT                                  27
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_LBUS_ERR_IRQ_MASK_MASK                                   0x08000000 /* onl5_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_LBUS_TIMEOUT_IRQ_MASK_SHIFT                              28
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_LBUS_TIMEOUT_IRQ_MASK_MASK                               0x10000000 /* onl5_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_APB_LBUS_ERR_IRQ_MASK_SHIFT                              29
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_APB_LBUS_ERR_IRQ_MASK_MASK                               0x20000000 /* onl5_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DEC_LBUS_ERR_IRQ_MASK_SHIFT                              30
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DEC_LBUS_ERR_IRQ_MASK_MASK                               0x40000000 /* onl5_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DFX_DBG_IRQ_MASK_SHIFT                                   31
#define DPU_INT_ONL5_DBG_IRQ_INT_MASK_ONL5_DFX_DBG_IRQ_MASK_MASK                                    0x80000000 /* onl5_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS                  0x0254
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                         0
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H0_RDMA_DBG_IRQ_STATUS_MASK                          0x00000001 /* onl5_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_RDMA_DBG_IRQ_STATUS_SHIFT                           1
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_RDMA_DBG_IRQ_STATUS_MASK                            0x00000002 /* onl5_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                          2
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DSC_RDMA_DBG_IRQ_STATUS_MASK                           0x00000004 /* onl5_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_WDMA_DBG_IRQ_STATUS_SHIFT                              3
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_WDMA_DBG_IRQ_STATUS_MASK                               0x00000008 /* onl5_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_CTL_DBG_IRQ_STATUS_SHIFT                               4
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_CTL_DBG_IRQ_STATUS_MASK                                0x00000010 /* onl5_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_CMDLIST_DBG_IRQ_STATUS_SHIFT                           5
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_CMDLIST_DBG_IRQ_STATUS_MASK                            0x00000020 /* onl5_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                      6
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                       0x00000040 /* onl5_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                        7
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                         0x00000080 /* onl5_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                     8
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                      0x00000100 /* onl5_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                       9
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                        0x00000200 /* onl5_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT                   10
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                    0x00000400 /* onl5_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                     11
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00000800 /* onl5_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                     12
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                      0x00001000 /* onl5_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                          14
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_CMP_SEC_IRQ_STATUS_MASK                           0x0000c000 /* onl5_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_CMP_SEC_IRQ_STATUS_SHIFT                            16
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_CMP_SEC_IRQ_STATUS_MASK                             0x000f0000 /* onl5_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_OBUF_DBG_IRQ_STATUS_SHIFT                              20
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_OBUF_DBG_IRQ_STATUS_MASK                               0x00300000 /* onl5_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                          22
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P1H1_DSC_ERR_IRQ_STATUS_MASK                           0x00c00000 /* onl5_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_DSC_ERR_IRQ_STATUS_SHIFT                            24
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_P3_DSC_ERR_IRQ_STATUS_MASK                             0x03000000 /* onl5_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DVFS_IRQ_STATUS_SHIFT                                  26
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DVFS_IRQ_STATUS_MASK                                   0x04000000 /* onl5_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_LBUS_ERR_IRQ_STATUS_SHIFT                              27
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_LBUS_ERR_IRQ_STATUS_MASK                               0x08000000 /* onl5_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                          28
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_LBUS_TIMEOUT_IRQ_STATUS_MASK                           0x10000000 /* onl5_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_APB_LBUS_ERR_IRQ_STATUS_SHIFT                          29
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_APB_LBUS_ERR_IRQ_STATUS_MASK                           0x20000000 /* onl5_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                          30
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DEC_LBUS_ERR_IRQ_STATUS_MASK                           0x40000000 /* onl5_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DFX_DBG_IRQ_STATUS_SHIFT                               31
#define DPU_INT_ONL5_DBG_IRQ_INT_STATUS_ONL5_DFX_DBG_IRQ_STATUS_MASK                                0x80000000 /* onl5_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW                 0x0280
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_SOF_RAW_SHIFT                        0 /* onl0_s_ctl_frm_timing_sof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                    1 /* onl0_s_ctl_frm_timing_vact_st_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_EOF_RAW_SHIFT                        2 /* onl0_s_ctl_frm_timing_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                     3 /* onl0_s_ctl_frm_timing_unflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                    4 /* onl0_s_ctl_frm_timing_cfg_eof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                      6 /* onl0_s_ctl_frm_timing_close_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                  7 /* onl0_s_ctl_frm_timing_wait_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                    8 /* onl0_s_ctl_frm_timing_te_tout_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                     9 /* onl0_s_ctl_frm_timing_te_det_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT              10 /* onl0_s_ctl_frm_timing_suspend_enter_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT               11 /* onl0_s_ctl_frm_timing_suspend_exit_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT             12 /* onl0_s_ctl_frm_timing_part_pwdn_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT             13 /* onl0_s_ctl_frm_timing_part_pwup_trig_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_HOF_RAW_SHIFT                        14 /* onl0_s_ctl_frm_timing_hof_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT              15 /* onl0_s_ctl_frm_timing_vact_cfg_line_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT           16 /* onl0_s_ctl_frm_timing_wait_data_mis_te_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_WB_FRM_DONE_RAW_SHIFT                           17 /* onl0_s_ctl_wb_frm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_SW_CLR_DONE_RAW_SHIFT                           19 /* onl0_s_ctl_sw_clr_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_CTL_SEC_CFG_RDY_CLR_RAW_SHIFT                       20 /* onl0_s_ctl_sec_cfg_rdy_clr_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_WB_FRAME_DONE_RAW_SHIFT                             21 /* onl0_s_wb_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_DD_FRAME_DONE_RAW_SHIFT                             23 /* onl0_s_dd_frame_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_WB_OVERFLOW_RAW_SHIFT                               24 /* onl0_s_wb_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_DD_OVERFLOW_RAW_SHIFT                               26 /* onl0_s_dd_overflow_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_P1H0_HIST_DONE_RAW_SHIFT                            27 /* onl0_s_p1h0_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_P2_HIST_DONE_RAW_SHIFT                              28 /* onl0_s_p2_hist_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_RAW_ONL0_S_P2_PRELTM_DONE_RAW_SHIFT                            29 /* onl0_s_p2_preltm_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE               0x0284
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_SOF_RAW_SHIFT                      0 /* onl0_s_ctl_frm_timing_sof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_VACT_ST_RAW_SHIFT                  1 /* onl0_s_ctl_frm_timing_vact_st_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_EOF_RAW_SHIFT                      2 /* onl0_s_ctl_frm_timing_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_UNFLOW_RAW_SHIFT                   3 /* onl0_s_ctl_frm_timing_unflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_CFG_EOF_RAW_SHIFT                  4 /* onl0_s_ctl_frm_timing_cfg_eof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_CLOSE_RAW_SHIFT                    6 /* onl0_s_ctl_frm_timing_close_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_RAW_SHIFT                7 /* onl0_s_ctl_frm_timing_wait_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_TE_TOUT_RAW_SHIFT                  8 /* onl0_s_ctl_frm_timing_te_tout_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_TE_DET_RAW_SHIFT                   9 /* onl0_s_ctl_frm_timing_te_det_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_RAW_SHIFT            10 /* onl0_s_ctl_frm_timing_suspend_enter_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_RAW_SHIFT             11 /* onl0_s_ctl_frm_timing_suspend_exit_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_RAW_SHIFT           12 /* onl0_s_ctl_frm_timing_part_pwdn_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_RAW_SHIFT           13 /* onl0_s_ctl_frm_timing_part_pwup_trig_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_HOF_RAW_SHIFT                      14 /* onl0_s_ctl_frm_timing_hof_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_RAW_SHIFT            15 /* onl0_s_ctl_frm_timing_vact_cfg_line_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_RAW_SHIFT         16 /* onl0_s_ctl_frm_timing_wait_data_mis_te_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_WB_FRM_DONE_RAW_SHIFT                         17 /* onl0_s_ctl_wb_frm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_SW_CLR_DONE_RAW_SHIFT                         19 /* onl0_s_ctl_sw_clr_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_CTL_SEC_CFG_RDY_CLR_RAW_SHIFT                     20 /* onl0_s_ctl_sec_cfg_rdy_clr_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_WB_FRAME_DONE_RAW_SHIFT                           21 /* onl0_s_wb_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_DD_FRAME_DONE_RAW_SHIFT                           23 /* onl0_s_dd_frame_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_WB_OVERFLOW_RAW_SHIFT                             24 /* onl0_s_wb_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_DD_OVERFLOW_RAW_SHIFT                             26 /* onl0_s_dd_overflow_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_P1H0_HIST_DONE_RAW_SHIFT                          27 /* onl0_s_p1h0_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_P2_HIST_DONE_RAW_SHIFT                            28 /* onl0_s_p2_hist_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_FORCE_ONL0_S_P2_PRELTM_DONE_RAW_SHIFT                          29 /* onl0_s_p2_preltm_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK                0x0288
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SOF_MASK_SHIFT                      0
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SOF_MASK_MASK                       0x00000001 /* onl0_s_ctl_frm_timing_sof_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_VACT_ST_MASK_SHIFT                  1
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_VACT_ST_MASK_MASK                   0x00000002 /* onl0_s_ctl_frm_timing_vact_st_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_EOF_MASK_SHIFT                      2
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_EOF_MASK_MASK                       0x00000004 /* onl0_s_ctl_frm_timing_eof_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_UNFLOW_MASK_SHIFT                   3
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_UNFLOW_MASK_MASK                    0x00000008 /* onl0_s_ctl_frm_timing_unflow_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_CFG_EOF_MASK_SHIFT                  4
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_CFG_EOF_MASK_MASK                   0x00000030 /* onl0_s_ctl_frm_timing_cfg_eof_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_CLOSE_MASK_SHIFT                    6
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_CLOSE_MASK_MASK                     0x00000040 /* onl0_s_ctl_frm_timing_close_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_MASK_SHIFT                7
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_MASK_MASK                 0x00000080 /* onl0_s_ctl_frm_timing_wait_tout_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_TE_TOUT_MASK_SHIFT                  8
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_TE_TOUT_MASK_MASK                   0x00000100 /* onl0_s_ctl_frm_timing_te_tout_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_TE_DET_MASK_SHIFT                   9
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_TE_DET_MASK_MASK                    0x00000200 /* onl0_s_ctl_frm_timing_te_det_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_SHIFT            10
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_MASK_MASK             0x00000400 /* onl0_s_ctl_frm_timing_suspend_enter_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_SHIFT             11
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_MASK_MASK              0x00000800 /* onl0_s_ctl_frm_timing_suspend_exit_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_SHIFT           12
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_MASK_MASK            0x00001000 /* onl0_s_ctl_frm_timing_part_pwdn_trig_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_SHIFT           13
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_MASK_MASK            0x00002000 /* onl0_s_ctl_frm_timing_part_pwup_trig_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HOF_MASK_SHIFT                      14
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HOF_MASK_MASK                       0x00004000 /* onl0_s_ctl_frm_timing_hof_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_SHIFT            15
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_MASK_MASK             0x00008000 /* onl0_s_ctl_frm_timing_vact_cfg_line_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_SHIFT         16
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_MASK_MASK          0x00010000 /* onl0_s_ctl_frm_timing_wait_data_mis_te_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_WB_FRM_DONE_MASK_SHIFT                         17
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_WB_FRM_DONE_MASK_MASK                          0x00060000 /* onl0_s_ctl_wb_frm_done_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_SW_CLR_DONE_MASK_SHIFT                         19
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_SW_CLR_DONE_MASK_MASK                          0x00080000 /* onl0_s_ctl_sw_clr_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_SEC_CFG_RDY_CLR_MASK_SHIFT                     20
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_CTL_SEC_CFG_RDY_CLR_MASK_MASK                      0x00100000 /* onl0_s_ctl_sec_cfg_rdy_clr_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_WB_FRAME_DONE_MASK_SHIFT                           21
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_WB_FRAME_DONE_MASK_MASK                            0x00600000 /* onl0_s_wb_frame_done_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_DD_FRAME_DONE_MASK_SHIFT                           23
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_DD_FRAME_DONE_MASK_MASK                            0x00800000 /* onl0_s_dd_frame_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_WB_OVERFLOW_MASK_SHIFT                             24
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_WB_OVERFLOW_MASK_MASK                              0x03000000 /* onl0_s_wb_overflow_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_DD_OVERFLOW_MASK_SHIFT                             26
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_DD_OVERFLOW_MASK_MASK                              0x04000000 /* onl0_s_dd_overflow_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P1H0_HIST_DONE_MASK_SHIFT                          27
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P1H0_HIST_DONE_MASK_MASK                           0x08000000 /* onl0_s_p1h0_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P2_HIST_DONE_MASK_SHIFT                            28
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P2_HIST_DONE_MASK_MASK                             0x10000000 /* onl0_s_p2_hist_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P2_PRELTM_DONE_MASK_SHIFT                          29
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_MASK_ONL0_S_P2_PRELTM_DONE_MASK_MASK                           0x20000000 /* onl0_s_p2_preltm_done_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS              0x028c
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SOF_STATUS_SHIFT                  0
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SOF_STATUS_MASK                   0x00000001 /* onl0_s_ctl_frm_timing_sof_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_VACT_ST_STATUS_SHIFT              1
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_VACT_ST_STATUS_MASK               0x00000002 /* onl0_s_ctl_frm_timing_vact_st_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_EOF_STATUS_SHIFT                  2
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_EOF_STATUS_MASK                   0x00000004 /* onl0_s_ctl_frm_timing_eof_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_UNFLOW_STATUS_SHIFT               3
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_UNFLOW_STATUS_MASK                0x00000008 /* onl0_s_ctl_frm_timing_unflow_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_CFG_EOF_STATUS_SHIFT              4
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_CFG_EOF_STATUS_MASK               0x00000030 /* onl0_s_ctl_frm_timing_cfg_eof_status, RO, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_CLOSE_STATUS_SHIFT                6
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_CLOSE_STATUS_MASK                 0x00000040 /* onl0_s_ctl_frm_timing_close_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_STATUS_SHIFT            7
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_WAIT_TOUT_STATUS_MASK             0x00000080 /* onl0_s_ctl_frm_timing_wait_tout_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_TE_TOUT_STATUS_SHIFT              8
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_TE_TOUT_STATUS_MASK               0x00000100 /* onl0_s_ctl_frm_timing_te_tout_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_TE_DET_STATUS_SHIFT               9
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_TE_DET_STATUS_MASK                0x00000200 /* onl0_s_ctl_frm_timing_te_det_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_SHIFT        10
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SUSPEND_ENTER_STATUS_MASK         0x00000400 /* onl0_s_ctl_frm_timing_suspend_enter_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_SHIFT         11
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_SUSPEND_EXIT_STATUS_MASK          0x00000800 /* onl0_s_ctl_frm_timing_suspend_exit_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_SHIFT       12
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_PART_PWDN_TRIG_STATUS_MASK        0x00001000 /* onl0_s_ctl_frm_timing_part_pwdn_trig_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_SHIFT       13
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_PART_PWUP_TRIG_STATUS_MASK        0x00002000 /* onl0_s_ctl_frm_timing_part_pwup_trig_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HOF_STATUS_SHIFT                  14
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HOF_STATUS_MASK                   0x00004000 /* onl0_s_ctl_frm_timing_hof_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_SHIFT        15
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_VACT_CFG_LINE_STATUS_MASK         0x00008000 /* onl0_s_ctl_frm_timing_vact_cfg_line_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_SHIFT     16
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_WAIT_DATA_MIS_TE_STATUS_MASK      0x00010000 /* onl0_s_ctl_frm_timing_wait_data_mis_te_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_WB_FRM_DONE_STATUS_SHIFT                     17
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_WB_FRM_DONE_STATUS_MASK                      0x00060000 /* onl0_s_ctl_wb_frm_done_status, RO, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_SW_CLR_DONE_STATUS_SHIFT                     19
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_SW_CLR_DONE_STATUS_MASK                      0x00080000 /* onl0_s_ctl_sw_clr_done_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_SEC_CFG_RDY_CLR_STATUS_SHIFT                 20
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_CTL_SEC_CFG_RDY_CLR_STATUS_MASK                  0x00100000 /* onl0_s_ctl_sec_cfg_rdy_clr_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_WB_FRAME_DONE_STATUS_SHIFT                       21
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_WB_FRAME_DONE_STATUS_MASK                        0x00600000 /* onl0_s_wb_frame_done_status, RO, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_DD_FRAME_DONE_STATUS_SHIFT                       23
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_DD_FRAME_DONE_STATUS_MASK                        0x00800000 /* onl0_s_dd_frame_done_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_WB_OVERFLOW_STATUS_SHIFT                         24
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_WB_OVERFLOW_STATUS_MASK                          0x03000000 /* onl0_s_wb_overflow_status, RO, 2 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_DD_OVERFLOW_STATUS_SHIFT                         26
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_DD_OVERFLOW_STATUS_MASK                          0x04000000 /* onl0_s_dd_overflow_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P1H0_HIST_DONE_STATUS_SHIFT                      27
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P1H0_HIST_DONE_STATUS_MASK                       0x08000000 /* onl0_s_p1h0_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P2_HIST_DONE_STATUS_SHIFT                        28
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P2_HIST_DONE_STATUS_MASK                         0x10000000 /* onl0_s_p2_hist_done_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P2_PRELTM_DONE_STATUS_SHIFT                      29
#define DPU_INT_ONL0_S_FUNC0_IRQ_INT_STATUS_ONL0_S_P2_PRELTM_DONE_STATUS_MASK                       0x20000000 /* onl0_s_p2_preltm_done_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW                 0x0290
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                   0 /* onl0_s_cmdlist_ch_frm_cfg_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT      16 /* onl0_s_ctl_frm_timing_hibernate_st_fall_err_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT      17 /* onl0_s_ctl_frm_timing_hibernate_st_rise_err_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT              18 /* onl0_s_ctl_frm_timing_ulps_exit_req_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT             19 /* onl0_s_ctl_frm_timing_ulps_entry_req_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P1H1_GCE_DONE_INT_RAW_SHIFT                         20 /* onl0_s_p1h1_gce_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P1H1_LM_DONE_INT_RAW_SHIFT                          21 /* onl0_s_p1h1_lm_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P1H1_HIST_DONE_INT_RAW_SHIFT                        22 /* onl0_s_p1h1_hist_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P1H1_LPUS_DONE_INT_RAW_SHIFT                        23 /* onl0_s_p1h1_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P3_GCE_DONE_RAW_SHIFT                               24 /* onl0_s_p3_gce_done_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_RAW_ONL0_S_P3_LPUS_DONE_INT_RAW_SHIFT                          29 /* onl0_s_p3_lpus_done_int_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE               0x0294
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_RAW_SHIFT                 0 /* onl0_s_cmdlist_ch_frm_cfg_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_RAW_SHIFT    16 /* onl0_s_ctl_frm_timing_hibernate_st_fall_err_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_RAW_SHIFT    17 /* onl0_s_ctl_frm_timing_hibernate_st_rise_err_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_RAW_SHIFT            18 /* onl0_s_ctl_frm_timing_ulps_exit_req_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_RAW_SHIFT           19 /* onl0_s_ctl_frm_timing_ulps_entry_req_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P1H1_GCE_DONE_INT_RAW_SHIFT                       20 /* onl0_s_p1h1_gce_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P1H1_LM_DONE_INT_RAW_SHIFT                        21 /* onl0_s_p1h1_lm_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P1H1_HIST_DONE_INT_RAW_SHIFT                      22 /* onl0_s_p1h1_hist_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P1H1_LPUS_DONE_INT_RAW_SHIFT                      23 /* onl0_s_p1h1_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P3_GCE_DONE_RAW_SHIFT                             24 /* onl0_s_p3_gce_done_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_FORCE_ONL0_S_P3_LPUS_DONE_INT_RAW_SHIFT                        29 /* onl0_s_p3_lpus_done_int_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK                0x0298
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_MASK_SHIFT                 0
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_MASK_MASK                  0x0000ffff /* onl0_s_cmdlist_ch_frm_cfg_done_mask, RW, 16 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_SHIFT    16
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_MASK_MASK     0x00010000 /* onl0_s_ctl_frm_timing_hibernate_st_fall_err_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_SHIFT    17
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_MASK_MASK     0x00020000 /* onl0_s_ctl_frm_timing_hibernate_st_rise_err_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_SHIFT            18
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_MASK_MASK             0x00040000 /* onl0_s_ctl_frm_timing_ulps_exit_req_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_SHIFT           19
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_MASK_MASK            0x00080000 /* onl0_s_ctl_frm_timing_ulps_entry_req_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_GCE_DONE_INT_MASK_SHIFT                       20
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_GCE_DONE_INT_MASK_MASK                        0x00100000 /* onl0_s_p1h1_gce_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_LM_DONE_INT_MASK_SHIFT                        21
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_LM_DONE_INT_MASK_MASK                         0x00200000 /* onl0_s_p1h1_lm_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_HIST_DONE_INT_MASK_SHIFT                      22
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_HIST_DONE_INT_MASK_MASK                       0x00400000 /* onl0_s_p1h1_hist_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_LPUS_DONE_INT_MASK_SHIFT                      23
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P1H1_LPUS_DONE_INT_MASK_MASK                       0x00800000 /* onl0_s_p1h1_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P3_GCE_DONE_MASK_SHIFT                             24
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P3_GCE_DONE_MASK_MASK                              0x1f000000 /* onl0_s_p3_gce_done_mask, RW, 5 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P3_LPUS_DONE_INT_MASK_SHIFT                        29
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_MASK_ONL0_S_P3_LPUS_DONE_INT_MASK_MASK                         0x20000000 /* onl0_s_p3_lpus_done_int_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS              0x029c
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_STATUS_SHIFT             0
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CMDLIST_CH_FRM_CFG_DONE_STATUS_MASK              0x0000ffff /* onl0_s_cmdlist_ch_frm_cfg_done_status, RO, 16 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_SHIFT 16
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_FALL_ERR_STATUS_MASK  0x00010000 /* onl0_s_ctl_frm_timing_hibernate_st_fall_err_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_SHIFT 17
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_HIBERNATE_ST_RISE_ERR_STATUS_MASK  0x00020000 /* onl0_s_ctl_frm_timing_hibernate_st_rise_err_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_SHIFT        18
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_ULPS_EXIT_REQ_STATUS_MASK         0x00040000 /* onl0_s_ctl_frm_timing_ulps_exit_req_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_SHIFT       19
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_CTL_FRM_TIMING_ULPS_ENTRY_REQ_STATUS_MASK        0x00080000 /* onl0_s_ctl_frm_timing_ulps_entry_req_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_GCE_DONE_INT_STATUS_SHIFT                   20
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_GCE_DONE_INT_STATUS_MASK                    0x00100000 /* onl0_s_p1h1_gce_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_LM_DONE_INT_STATUS_SHIFT                    21
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_LM_DONE_INT_STATUS_MASK                     0x00200000 /* onl0_s_p1h1_lm_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_HIST_DONE_INT_STATUS_SHIFT                  22
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_HIST_DONE_INT_STATUS_MASK                   0x00400000 /* onl0_s_p1h1_hist_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_LPUS_DONE_INT_STATUS_SHIFT                  23
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P1H1_LPUS_DONE_INT_STATUS_MASK                   0x00800000 /* onl0_s_p1h1_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P3_GCE_DONE_STATUS_SHIFT                         24
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P3_GCE_DONE_STATUS_MASK                          0x1f000000 /* onl0_s_p3_gce_done_status, RO, 5 bit */
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P3_LPUS_DONE_INT_STATUS_SHIFT                    29
#define DPU_INT_ONL0_S_FUNC1_IRQ_INT_STATUS_ONL0_S_P3_LPUS_DONE_INT_STATUS_MASK                     0x20000000 /* onl0_s_p3_lpus_done_int_status, RO, 1 bit */
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_RAW                 0x02a0
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_RAW_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_RAW_SHIFT                 0 /* onl0_s_cmdlist_ch_enter_pend_sec_raw, W1C, 1 bit */
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_FORCE               0x02a4
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_FORCE_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_RAW_SHIFT               0 /* onl0_s_cmdlist_ch_enter_pend_sec_raw, W1S, 1 bit */
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_MASK                0x02a8
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_MASK_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_MASK_SHIFT               0
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_MASK_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_MASK_MASK                0x0000ffff /* onl0_s_cmdlist_ch_enter_pend_sec_mask, RW, 16 bit */
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_STATUS              0x02ac
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_STATUS_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_STATUS_SHIFT           0
#define DPU_INT_ONL0_S_FUNC2_IRQ_INT_STATUS_ONL0_S_CMDLIST_CH_ENTER_PEND_SEC_STATUS_MASK            0x0000ffff /* onl0_s_cmdlist_ch_enter_pend_sec_status, RO, 16 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK                  0x02b0
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H0_RDMA_DBG_IRQ_MASK_SHIFT                         0
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H0_RDMA_DBG_IRQ_MASK_MASK                          0x00000001 /* onl0_s_p1h0_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_RDMA_DBG_IRQ_MASK_SHIFT                           1
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_RDMA_DBG_IRQ_MASK_MASK                            0x00000002 /* onl0_s_p2_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DSC_RDMA_DBG_IRQ_MASK_SHIFT                          2
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DSC_RDMA_DBG_IRQ_MASK_MASK                           0x00000004 /* onl0_s_dsc_rdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_WDMA_DBG_IRQ_MASK_SHIFT                              3
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_WDMA_DBG_IRQ_MASK_MASK                               0x00000008 /* onl0_s_wdma_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_CTL_DBG_IRQ_MASK_SHIFT                               4
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_CTL_DBG_IRQ_MASK_MASK                                0x00000010 /* onl0_s_ctl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_CMDLIST_DBG_IRQ_MASK_SHIFT                           5
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_CMDLIST_DBG_IRQ_MASK_MASK                            0x00000020 /* onl0_s_cmdlist_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_OUTCTRL_DBG_IRQ_MASK_SHIFT                      6
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_OUTCTRL_DBG_IRQ_MASK_MASK                       0x00000040 /* onl0_s_p1h1_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_OUTCTRL_DBG_IRQ_MASK_SHIFT                        7
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_OUTCTRL_DBG_IRQ_MASK_MASK                         0x00000080 /* onl0_s_p3_outctrl_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_POSTPIPE_DBG_IRQ_MASK_SHIFT                     8
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_POSTPIPE_DBG_IRQ_MASK_MASK                      0x00000100 /* onl0_s_p1h1_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_POSTPIPE_DBG_IRQ_MASK_SHIFT                       9
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_POSTPIPE_DBG_IRQ_MASK_MASK                        0x00000200 /* onl0_s_p3_postpipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H0_V0_PREPIPE_DBG_IRQ_MASK_SHIFT                   10
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H0_V0_PREPIPE_DBG_IRQ_MASK_MASK                    0x00000400 /* onl0_s_p1h0_v0_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_V2_PREPIPE_DBG_IRQ_MASK_SHIFT                     11
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_V2_PREPIPE_DBG_IRQ_MASK_MASK                      0x00000800 /* onl0_s_p2_v2_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_V3_PREPIPE_DBG_IRQ_MASK_SHIFT                     12
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P2_V3_PREPIPE_DBG_IRQ_MASK_MASK                      0x00001000 /* onl0_s_p2_v3_prepipe_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_CMP_SEC_IRQ_MASK_SHIFT                          14
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_CMP_SEC_IRQ_MASK_MASK                           0x0000c000 /* onl0_s_p1h1_cmp_sec_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_CMP_SEC_IRQ_MASK_SHIFT                            16
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_CMP_SEC_IRQ_MASK_MASK                             0x000f0000 /* onl0_s_p3_cmp_sec_irq_mask, RW, 4 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_OBUF_DBG_IRQ_MASK_SHIFT                              20
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_OBUF_DBG_IRQ_MASK_MASK                               0x00300000 /* onl0_s_obuf_dbg_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_DSC_ERR_IRQ_MASK_SHIFT                          22
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P1H1_DSC_ERR_IRQ_MASK_MASK                           0x00c00000 /* onl0_s_p1h1_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_DSC_ERR_IRQ_MASK_SHIFT                            24
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_P3_DSC_ERR_IRQ_MASK_MASK                             0x03000000 /* onl0_s_p3_dsc_err_irq_mask, RW, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DVFS_IRQ_MASK_SHIFT                                  26
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DVFS_IRQ_MASK_MASK                                   0x04000000 /* onl0_s_dvfs_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_LBUS_ERR_IRQ_MASK_SHIFT                              27
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_LBUS_ERR_IRQ_MASK_MASK                               0x08000000 /* onl0_s_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_LBUS_TIMEOUT_IRQ_MASK_SHIFT                          28
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_LBUS_TIMEOUT_IRQ_MASK_MASK                           0x10000000 /* onl0_s_lbus_timeout_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_APB_LBUS_ERR_IRQ_MASK_SHIFT                          29
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_APB_LBUS_ERR_IRQ_MASK_MASK                           0x20000000 /* onl0_s_apb_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DEC_LBUS_ERR_IRQ_MASK_SHIFT                          30
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DEC_LBUS_ERR_IRQ_MASK_MASK                           0x40000000 /* onl0_s_dec_lbus_err_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DFX_DBG_IRQ_MASK_SHIFT                               31
#define DPU_INT_ONL0_S_DBG_IRQ_INT_MASK_ONL0_S_DFX_DBG_IRQ_MASK_MASK                                0x80000000 /* onl0_s_dfx_dbg_irq_mask, RW, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS                0x02b4
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H0_RDMA_DBG_IRQ_STATUS_SHIFT                     0
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H0_RDMA_DBG_IRQ_STATUS_MASK                      0x00000001 /* onl0_s_p1h0_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_RDMA_DBG_IRQ_STATUS_SHIFT                       1
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_RDMA_DBG_IRQ_STATUS_MASK                        0x00000002 /* onl0_s_p2_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DSC_RDMA_DBG_IRQ_STATUS_SHIFT                      2
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DSC_RDMA_DBG_IRQ_STATUS_MASK                       0x00000004 /* onl0_s_dsc_rdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_WDMA_DBG_IRQ_STATUS_SHIFT                          3
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_WDMA_DBG_IRQ_STATUS_MASK                           0x00000008 /* onl0_s_wdma_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_CTL_DBG_IRQ_STATUS_SHIFT                           4
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_CTL_DBG_IRQ_STATUS_MASK                            0x00000010 /* onl0_s_ctl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_CMDLIST_DBG_IRQ_STATUS_SHIFT                       5
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_CMDLIST_DBG_IRQ_STATUS_MASK                        0x00000020 /* onl0_s_cmdlist_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_OUTCTRL_DBG_IRQ_STATUS_SHIFT                  6
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_OUTCTRL_DBG_IRQ_STATUS_MASK                   0x00000040 /* onl0_s_p1h1_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_OUTCTRL_DBG_IRQ_STATUS_SHIFT                    7
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_OUTCTRL_DBG_IRQ_STATUS_MASK                     0x00000080 /* onl0_s_p3_outctrl_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_POSTPIPE_DBG_IRQ_STATUS_SHIFT                 8
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_POSTPIPE_DBG_IRQ_STATUS_MASK                  0x00000100 /* onl0_s_p1h1_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_POSTPIPE_DBG_IRQ_STATUS_SHIFT                   9
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_POSTPIPE_DBG_IRQ_STATUS_MASK                    0x00000200 /* onl0_s_p3_postpipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_SHIFT               10
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H0_V0_PREPIPE_DBG_IRQ_STATUS_MASK                0x00000400 /* onl0_s_p1h0_v0_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_V2_PREPIPE_DBG_IRQ_STATUS_SHIFT                 11
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_V2_PREPIPE_DBG_IRQ_STATUS_MASK                  0x00000800 /* onl0_s_p2_v2_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_V3_PREPIPE_DBG_IRQ_STATUS_SHIFT                 12
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P2_V3_PREPIPE_DBG_IRQ_STATUS_MASK                  0x00001000 /* onl0_s_p2_v3_prepipe_dbg_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_CMP_SEC_IRQ_STATUS_SHIFT                      14
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_CMP_SEC_IRQ_STATUS_MASK                       0x0000c000 /* onl0_s_p1h1_cmp_sec_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_CMP_SEC_IRQ_STATUS_SHIFT                        16
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_CMP_SEC_IRQ_STATUS_MASK                         0x000f0000 /* onl0_s_p3_cmp_sec_irq_status, RO, 4 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_OBUF_DBG_IRQ_STATUS_SHIFT                          20
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_OBUF_DBG_IRQ_STATUS_MASK                           0x00300000 /* onl0_s_obuf_dbg_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_DSC_ERR_IRQ_STATUS_SHIFT                      22
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P1H1_DSC_ERR_IRQ_STATUS_MASK                       0x00c00000 /* onl0_s_p1h1_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_DSC_ERR_IRQ_STATUS_SHIFT                        24
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_P3_DSC_ERR_IRQ_STATUS_MASK                         0x03000000 /* onl0_s_p3_dsc_err_irq_status, RO, 2 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DVFS_IRQ_STATUS_SHIFT                              26
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DVFS_IRQ_STATUS_MASK                               0x04000000 /* onl0_s_dvfs_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_LBUS_ERR_IRQ_STATUS_SHIFT                          27
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_LBUS_ERR_IRQ_STATUS_MASK                           0x08000000 /* onl0_s_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_LBUS_TIMEOUT_IRQ_STATUS_SHIFT                      28
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_LBUS_TIMEOUT_IRQ_STATUS_MASK                       0x10000000 /* onl0_s_lbus_timeout_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_APB_LBUS_ERR_IRQ_STATUS_SHIFT                      29
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_APB_LBUS_ERR_IRQ_STATUS_MASK                       0x20000000 /* onl0_s_apb_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DEC_LBUS_ERR_IRQ_STATUS_SHIFT                      30
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DEC_LBUS_ERR_IRQ_STATUS_MASK                       0x40000000 /* onl0_s_dec_lbus_err_irq_status, RO, 1 bit */
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DFX_DBG_IRQ_STATUS_SHIFT                           31
#define DPU_INT_ONL0_S_DBG_IRQ_INT_STATUS_ONL0_S_DFX_DBG_IRQ_STATUS_MASK                            0x80000000 /* onl0_s_dfx_dbg_irq_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW                 0x0300
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P1H0_SMMU_TBU0_RAS_INT_RAW_SHIFT                           0 /* p1h0_smmu_tbu0_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P1H0_SMMU_TBU1_RAS_INT_RAW_SHIFT                           1 /* p1h0_smmu_tbu1_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P2_SMMU_TBU0_RAS_INT_RAW_SHIFT                             2 /* p2_smmu_tbu0_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P2_SMMU_TBU1_RAS_INT_RAW_SHIFT                             3 /* p2_smmu_tbu1_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P1H1_SMMU_TBU0_RAS_INT_RAW_SHIFT                           4 /* p1h1_smmu_tbu0_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P1H1_SMMU_TBU1_RAS_INT_RAW_SHIFT                           5 /* p1h1_smmu_tbu1_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_RAW_P0_SMMU_TBU0_RAS_INT_RAW_SHIFT                             6 /* p0_smmu_tbu0_ras_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE               0x0304
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P1H0_SMMU_TBU0_RAS_INT_RAW_SHIFT                         0 /* p1h0_smmu_tbu0_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P1H0_SMMU_TBU1_RAS_INT_RAW_SHIFT                         1 /* p1h0_smmu_tbu1_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P2_SMMU_TBU0_RAS_INT_RAW_SHIFT                           2 /* p2_smmu_tbu0_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P2_SMMU_TBU1_RAS_INT_RAW_SHIFT                           3 /* p2_smmu_tbu1_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P1H1_SMMU_TBU0_RAS_INT_RAW_SHIFT                         4 /* p1h1_smmu_tbu0_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P1H1_SMMU_TBU1_RAS_INT_RAW_SHIFT                         5 /* p1h1_smmu_tbu1_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_FORCE_P0_SMMU_TBU0_RAS_INT_RAW_SHIFT                           6 /* p0_smmu_tbu0_ras_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK                0x0308
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H0_SMMU_TBU0_RAS_INT_MASK_SHIFT                         0
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H0_SMMU_TBU0_RAS_INT_MASK_MASK                          0x00000001 /* p1h0_smmu_tbu0_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H0_SMMU_TBU1_RAS_INT_MASK_SHIFT                         1
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H0_SMMU_TBU1_RAS_INT_MASK_MASK                          0x00000002 /* p1h0_smmu_tbu1_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P2_SMMU_TBU0_RAS_INT_MASK_SHIFT                           2
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P2_SMMU_TBU0_RAS_INT_MASK_MASK                            0x00000004 /* p2_smmu_tbu0_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P2_SMMU_TBU1_RAS_INT_MASK_SHIFT                           3
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P2_SMMU_TBU1_RAS_INT_MASK_MASK                            0x00000008 /* p2_smmu_tbu1_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H1_SMMU_TBU0_RAS_INT_MASK_SHIFT                         4
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H1_SMMU_TBU0_RAS_INT_MASK_MASK                          0x00000010 /* p1h1_smmu_tbu0_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H1_SMMU_TBU1_RAS_INT_MASK_SHIFT                         5
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P1H1_SMMU_TBU1_RAS_INT_MASK_MASK                          0x00000020 /* p1h1_smmu_tbu1_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P0_SMMU_TBU0_RAS_INT_MASK_SHIFT                           6
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_MASK_P0_SMMU_TBU0_RAS_INT_MASK_MASK                            0x00000040 /* p0_smmu_tbu0_ras_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS              0x030c
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H0_SMMU_TBU0_RAS_INT_STATUS_SHIFT                     0
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H0_SMMU_TBU0_RAS_INT_STATUS_MASK                      0x00000001 /* p1h0_smmu_tbu0_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H0_SMMU_TBU1_RAS_INT_STATUS_SHIFT                     1
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H0_SMMU_TBU1_RAS_INT_STATUS_MASK                      0x00000002 /* p1h0_smmu_tbu1_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P2_SMMU_TBU0_RAS_INT_STATUS_SHIFT                       2
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P2_SMMU_TBU0_RAS_INT_STATUS_MASK                        0x00000004 /* p2_smmu_tbu0_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P2_SMMU_TBU1_RAS_INT_STATUS_SHIFT                       3
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P2_SMMU_TBU1_RAS_INT_STATUS_MASK                        0x00000008 /* p2_smmu_tbu1_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H1_SMMU_TBU0_RAS_INT_STATUS_SHIFT                     4
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H1_SMMU_TBU0_RAS_INT_STATUS_MASK                      0x00000010 /* p1h1_smmu_tbu0_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H1_SMMU_TBU1_RAS_INT_STATUS_SHIFT                     5
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P1H1_SMMU_TBU1_RAS_INT_STATUS_MASK                      0x00000020 /* p1h1_smmu_tbu1_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P0_SMMU_TBU0_RAS_INT_STATUS_SHIFT                       6
#define DPU_INT_SMMU_TBU_RAS_IRQ_INT_STATUS_P0_SMMU_TBU0_RAS_INT_STATUS_MASK                        0x00000040 /* p0_smmu_tbu0_ras_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW                 0x0310
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P1H0_SMMU_TBU0_PMU_INT_RAW_SHIFT                           0 /* p1h0_smmu_tbu0_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P1H0_SMMU_TBU1_PMU_INT_RAW_SHIFT                           1 /* p1h0_smmu_tbu1_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P2_SMMU_TBU0_PMU_INT_RAW_SHIFT                             2 /* p2_smmu_tbu0_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P2_SMMU_TBU1_PMU_INT_RAW_SHIFT                             3 /* p2_smmu_tbu1_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P1H1_SMMU_TBU0_PMU_INT_RAW_SHIFT                           4 /* p1h1_smmu_tbu0_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P1H1_SMMU_TBU1_PMU_INT_RAW_SHIFT                           5 /* p1h1_smmu_tbu1_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_RAW_P0_SMMU_TBU0_PMU_INT_RAW_SHIFT                             6 /* p0_smmu_tbu0_pmu_int_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE               0x0314
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P1H0_SMMU_TBU0_PMU_INT_RAW_SHIFT                         0 /* p1h0_smmu_tbu0_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P1H0_SMMU_TBU1_PMU_INT_RAW_SHIFT                         1 /* p1h0_smmu_tbu1_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P2_SMMU_TBU0_PMU_INT_RAW_SHIFT                           2 /* p2_smmu_tbu0_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P2_SMMU_TBU1_PMU_INT_RAW_SHIFT                           3 /* p2_smmu_tbu1_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P1H1_SMMU_TBU0_PMU_INT_RAW_SHIFT                         4 /* p1h1_smmu_tbu0_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P1H1_SMMU_TBU1_PMU_INT_RAW_SHIFT                         5 /* p1h1_smmu_tbu1_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_FORCE_P0_SMMU_TBU0_PMU_INT_RAW_SHIFT                           6 /* p0_smmu_tbu0_pmu_int_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK                0x0318
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H0_SMMU_TBU0_PMU_INT_MASK_SHIFT                         0
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H0_SMMU_TBU0_PMU_INT_MASK_MASK                          0x00000001 /* p1h0_smmu_tbu0_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H0_SMMU_TBU1_PMU_INT_MASK_SHIFT                         1
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H0_SMMU_TBU1_PMU_INT_MASK_MASK                          0x00000002 /* p1h0_smmu_tbu1_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P2_SMMU_TBU0_PMU_INT_MASK_SHIFT                           2
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P2_SMMU_TBU0_PMU_INT_MASK_MASK                            0x00000004 /* p2_smmu_tbu0_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P2_SMMU_TBU1_PMU_INT_MASK_SHIFT                           3
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P2_SMMU_TBU1_PMU_INT_MASK_MASK                            0x00000008 /* p2_smmu_tbu1_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H1_SMMU_TBU0_PMU_INT_MASK_SHIFT                         4
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H1_SMMU_TBU0_PMU_INT_MASK_MASK                          0x00000010 /* p1h1_smmu_tbu0_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H1_SMMU_TBU1_PMU_INT_MASK_SHIFT                         5
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P1H1_SMMU_TBU1_PMU_INT_MASK_MASK                          0x00000020 /* p1h1_smmu_tbu1_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P0_SMMU_TBU0_PMU_INT_MASK_SHIFT                           6
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_MASK_P0_SMMU_TBU0_PMU_INT_MASK_MASK                            0x00000040 /* p0_smmu_tbu0_pmu_int_mask, RW, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS              0x031c
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H0_SMMU_TBU0_PMU_INT_STATUS_SHIFT                     0
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H0_SMMU_TBU0_PMU_INT_STATUS_MASK                      0x00000001 /* p1h0_smmu_tbu0_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H0_SMMU_TBU1_PMU_INT_STATUS_SHIFT                     1
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H0_SMMU_TBU1_PMU_INT_STATUS_MASK                      0x00000002 /* p1h0_smmu_tbu1_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P2_SMMU_TBU0_PMU_INT_STATUS_SHIFT                       2
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P2_SMMU_TBU0_PMU_INT_STATUS_MASK                        0x00000004 /* p2_smmu_tbu0_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P2_SMMU_TBU1_PMU_INT_STATUS_SHIFT                       3
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P2_SMMU_TBU1_PMU_INT_STATUS_MASK                        0x00000008 /* p2_smmu_tbu1_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H1_SMMU_TBU0_PMU_INT_STATUS_SHIFT                     4
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H1_SMMU_TBU0_PMU_INT_STATUS_MASK                      0x00000010 /* p1h1_smmu_tbu0_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H1_SMMU_TBU1_PMU_INT_STATUS_SHIFT                     5
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P1H1_SMMU_TBU1_PMU_INT_STATUS_MASK                      0x00000020 /* p1h1_smmu_tbu1_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P0_SMMU_TBU0_PMU_INT_STATUS_SHIFT                       6
#define DPU_INT_SMMU_TBU_PMU_IRQ_INT_STATUS_P0_SMMU_TBU0_PMU_INT_STATUS_MASK                        0x00000040 /* p0_smmu_tbu0_pmu_int_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_RAW                 0x0320
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_RAW_SMMU_TCU_RAS_IRPT_PULSE_RAW_SHIFT                          0 /* smmu_tcu_ras_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_FORCE               0x0324
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_FORCE_SMMU_TCU_RAS_IRPT_PULSE_RAW_SHIFT                        0 /* smmu_tcu_ras_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_MASK                0x0328
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_MASK_SMMU_TCU_RAS_IRPT_PULSE_MASK_SHIFT                        0
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_MASK_SMMU_TCU_RAS_IRPT_PULSE_MASK_MASK                         0x00000001 /* smmu_tcu_ras_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_STATUS              0x032c
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_STATUS_SMMU_TCU_RAS_IRPT_PULSE_STATUS_SHIFT                    0
#define DPU_INT_SMMU_TCU_RAS_IRQ_INT_STATUS_SMMU_TCU_RAS_IRPT_PULSE_STATUS_MASK                     0x00000001 /* smmu_tcu_ras_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_RAW                 0x0330
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_RAW_SMMU_TCU_PMU_IRPT_PULSE_RAW_SHIFT                          0 /* smmu_tcu_pmu_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_FORCE               0x0334
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_FORCE_SMMU_TCU_PMU_IRPT_PULSE_RAW_SHIFT                        0 /* smmu_tcu_pmu_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_MASK                0x0338
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_MASK_SMMU_TCU_PMU_IRPT_PULSE_MASK_SHIFT                        0
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_MASK_SMMU_TCU_PMU_IRPT_PULSE_MASK_MASK                         0x00000001 /* smmu_tcu_pmu_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_STATUS              0x033c
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_STATUS_SMMU_TCU_PMU_IRPT_PULSE_STATUS_SHIFT                    0
#define DPU_INT_SMMU_TCU_PMU_IRQ_INT_STATUS_SMMU_TCU_PMU_IRPT_PULSE_STATUS_MASK                     0x00000001 /* smmu_tcu_pmu_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_RAW           0x0340
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_RAW_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_RAW_SHIFT              0 /* smmu_tcu_ns_global_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_FORCE         0x0344
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_FORCE_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_RAW_SHIFT            0 /* smmu_tcu_ns_global_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_MASK          0x0348
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_MASK_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_MASK_SHIFT            0
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_MASK_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_MASK_MASK             0x00000001 /* smmu_tcu_ns_global_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_STATUS        0x034c
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_STATUS_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_STATUS_SHIFT        0
#define DPU_INT_SMMU_TCU_NS_GLOBAL_IRQ_INT_STATUS_SMMU_TCU_NS_GLOBAL_IRPT_PULSE_STATUS_MASK         0x00000001 /* smmu_tcu_ns_global_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_RAW              0x0350
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_RAW_SMMU_TCU_NS_CMD_IRPT_PULSE_RAW_SHIFT                    0 /* smmu_tcu_ns_cmd_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_FORCE            0x0354
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_FORCE_SMMU_TCU_NS_CMD_IRPT_PULSE_RAW_SHIFT                  0 /* smmu_tcu_ns_cmd_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_MASK             0x0358
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_MASK_SMMU_TCU_NS_CMD_IRPT_PULSE_MASK_SHIFT                  0
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_MASK_SMMU_TCU_NS_CMD_IRPT_PULSE_MASK_MASK                   0x00000001 /* smmu_tcu_ns_cmd_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_STATUS           0x035c
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_STATUS_SMMU_TCU_NS_CMD_IRPT_PULSE_STATUS_SHIFT              0
#define DPU_INT_SMMU_TCU_NS_CMD_IRQ_INT_STATUS_SMMU_TCU_NS_CMD_IRPT_PULSE_STATUS_MASK               0x00000001 /* smmu_tcu_ns_cmd_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_RAW            0x0360
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_RAW_SMMU_TCU_NS_EVENT_IRPT_PULSE_RAW_SHIFT                0 /* smmu_tcu_ns_event_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_FORCE          0x0364
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_FORCE_SMMU_TCU_NS_EVENT_IRPT_PULSE_RAW_SHIFT              0 /* smmu_tcu_ns_event_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_MASK           0x0368
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_MASK_SMMU_TCU_NS_EVENT_IRPT_PULSE_MASK_SHIFT              0
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_MASK_SMMU_TCU_NS_EVENT_IRPT_PULSE_MASK_MASK               0x00000001 /* smmu_tcu_ns_event_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_STATUS         0x036c
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_STATUS_SMMU_TCU_NS_EVENT_IRPT_PULSE_STATUS_SHIFT          0
#define DPU_INT_SMMU_TCU_NS_EVENT_IRQ_INT_STATUS_SMMU_TCU_NS_EVENT_IRPT_PULSE_STATUS_MASK           0x00000001 /* smmu_tcu_ns_event_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_RAW            0x0370
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_RAW_SMMU_TCU_S_GLOBAL_IRPT_PULSE_RAW_SHIFT                0 /* smmu_tcu_s_global_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_FORCE          0x0374
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_FORCE_SMMU_TCU_S_GLOBAL_IRPT_PULSE_RAW_SHIFT              0 /* smmu_tcu_s_global_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_MASK           0x0378
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_MASK_SMMU_TCU_S_GLOBAL_IRPT_PULSE_MASK_SHIFT              0
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_MASK_SMMU_TCU_S_GLOBAL_IRPT_PULSE_MASK_MASK               0x00000001 /* smmu_tcu_s_global_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_STATUS         0x037c
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_STATUS_SMMU_TCU_S_GLOBAL_IRPT_PULSE_STATUS_SHIFT          0
#define DPU_INT_SMMU_TCU_S_GLOBAL_IRQ_INT_STATUS_SMMU_TCU_S_GLOBAL_IRPT_PULSE_STATUS_MASK           0x00000001 /* smmu_tcu_s_global_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_RAW               0x0380
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_RAW_SMMU_TCU_S_CMD_IRPT_PULSE_RAW_SHIFT                      0 /* smmu_tcu_s_cmd_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_FORCE             0x0384
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_FORCE_SMMU_TCU_S_CMD_IRPT_PULSE_RAW_SHIFT                    0 /* smmu_tcu_s_cmd_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_MASK              0x0388
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_MASK_SMMU_TCU_S_CMD_IRPT_PULSE_MASK_SHIFT                    0
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_MASK_SMMU_TCU_S_CMD_IRPT_PULSE_MASK_MASK                     0x00000001 /* smmu_tcu_s_cmd_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_STATUS            0x038c
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_STATUS_SMMU_TCU_S_CMD_IRPT_PULSE_STATUS_SHIFT                0
#define DPU_INT_SMMU_TCU_S_CMD_IRQ_INT_STATUS_SMMU_TCU_S_CMD_IRPT_PULSE_STATUS_MASK                 0x00000001 /* smmu_tcu_s_cmd_irpt_pulse_status, RO, 1 bit */
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_RAW             0x0390
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_RAW_SMMU_TCU_S_EVENT_IRPT_PULSE_RAW_SHIFT                  0 /* smmu_tcu_s_event_irpt_pulse_raw, W1C, 1 bit */
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_FORCE           0x0394
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_FORCE_SMMU_TCU_S_EVENT_IRPT_PULSE_RAW_SHIFT                0 /* smmu_tcu_s_event_irpt_pulse_raw, W1S, 1 bit */
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_MASK            0x0398
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_MASK_SMMU_TCU_S_EVENT_IRPT_PULSE_MASK_SHIFT                0
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_MASK_SMMU_TCU_S_EVENT_IRPT_PULSE_MASK_MASK                 0x00000001 /* smmu_tcu_s_event_irpt_pulse_mask, RW, 1 bit */
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_STATUS          0x039c
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_STATUS_SMMU_TCU_S_EVENT_IRPT_PULSE_STATUS_SHIFT            0
#define DPU_INT_SMMU_TCU_S_EVENT_IRQ_INT_STATUS_SMMU_TCU_S_EVENT_IRPT_PULSE_STATUS_MASK             0x00000001 /* smmu_tcu_s_event_irpt_pulse_status, RO, 1 bit */



/**
  * @union       dpu_int_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_int_reg_default_ns_t;
/**
  * @union       dpu_int_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_int_reg_default_se_t;
/**
  * @union       dpu_int_onl0_func0_irq_int_raw_t
  * @address     0x0040
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0040:onl0_func0_int_raw,W1C，复位值为0 0x0044:onl0_func0_int_force,W1P，复位值为0 0x0048:onl0_func0_int_mask,RW，复位值为1 0x004c:onl0_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int onl0_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int onl0_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl0_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int onl0_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int onl0_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int onl0_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int onl0_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int onl0_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int onl0_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int onl0_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl0_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl0_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func0_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_func0_irq_int_force_t
  * @address     0x0044
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0040:onl0_func0_int_raw,W1C，复位值为0 0x0044:onl0_func0_int_force,W1P，复位值为0 0x0048:onl0_func0_int_mask,RW，复位值为1 0x004c:onl0_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int onl0_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int onl0_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int onl0_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int onl0_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int onl0_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int onl0_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int onl0_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl0_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl0_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func0_irq_int_force_t;
/**
  * @union       dpu_int_onl0_func0_irq_int_mask_t
  * @address     0x0048
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0040:onl0_func0_int_raw,W1C，复位值为0 0x0044:onl0_func0_int_force,W1P，复位值为0 0x0048:onl0_func0_int_mask,RW，复位值为1 0x004c:onl0_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl0_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int onl0_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int onl0_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int onl0_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int onl0_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int onl0_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int onl0_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int onl0_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl0_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl0_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func0_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_func0_irq_int_status_t
  * @address     0x004c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0040:onl0_func0_int_raw,W1C，复位值为0 0x0044:onl0_func0_int_force,W1P，复位值为0 0x0048:onl0_func0_int_mask,RW，复位值为1 0x004c:onl0_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int onl0_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int onl0_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl0_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int onl0_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int onl0_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int onl0_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int onl0_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int onl0_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int onl0_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int onl0_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl0_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl0_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func0_irq_int_status_t;
/**
  * @union       dpu_int_onl0_func1_irq_int_raw_t
  * @address     0x0050
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0050:onl0_func1_int_raw,W1C，复位值为0 0x0054:onl0_func1_int_force,W1P，复位值为0 0x0058:onl0_func1_int_mask,RW，复位值为1 0x005c:onl0_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int onl0_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int onl0_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl0_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl0_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int onl0_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int onl0_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int onl0_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func1_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_func1_irq_int_force_t
  * @address     0x0054
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0050:onl0_func1_int_raw,W1C，复位值为0 0x0054:onl0_func1_int_force,W1P，复位值为0 0x0058:onl0_func1_int_mask,RW，复位值为1 0x005c:onl0_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int onl0_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int onl0_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int onl0_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int onl0_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func1_irq_int_force_t;
/**
  * @union       dpu_int_onl0_func1_irq_int_mask_t
  * @address     0x0058
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0050:onl0_func1_int_raw,W1C，复位值为0 0x0054:onl0_func1_int_force,W1P，复位值为0 0x0058:onl0_func1_int_mask,RW，复位值为1 0x005c:onl0_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int onl0_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int onl0_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl0_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl0_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int onl0_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int onl0_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int onl0_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func1_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_func1_irq_int_status_t
  * @address     0x005c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0050:onl0_func1_int_raw,W1C，复位值为0 0x0054:onl0_func1_int_force,W1P，复位值为0 0x0058:onl0_func1_int_mask,RW，复位值为1 0x005c:onl0_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int onl0_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int onl0_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl0_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl0_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int onl0_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int onl0_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int onl0_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_func1_irq_int_status_t;
/**
  * @union       dpu_int_onl0_func2_irq_int_raw_t
  * @address     0x0060
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0060:onl0_func2_int_raw,W1C，复位值为0 0x0064:onl0_func2_int_force,W1P，复位值为0 0x0068:onl0_func2_int_mask,RW，复位值为1 0x006c:onl0_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_func2_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_func2_irq_int_force_t
  * @address     0x0064
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0060:onl0_func2_int_raw,W1C，复位值为0 0x0064:onl0_func2_int_force,W1P，复位值为0 0x0068:onl0_func2_int_mask,RW，复位值为1 0x006c:onl0_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_func2_irq_int_force_t;
/**
  * @union       dpu_int_onl0_func2_irq_int_mask_t
  * @address     0x0068
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0060:onl0_func2_int_raw,W1C，复位值为0 0x0064:onl0_func2_int_force,W1P，复位值为0 0x0068:onl0_func2_int_mask,RW，复位值为1 0x006c:onl0_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_func2_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_func2_irq_int_status_t
  * @address     0x006c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0060:onl0_func2_int_raw,W1C，复位值为0 0x0064:onl0_func2_int_force,W1P，复位值为0 0x0068:onl0_func2_int_mask,RW，复位值为1 0x006c:onl0_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_func2_irq_int_status_t;
/**
  * @union       dpu_int_onl0_dbg_irq_int_mask_t
  * @address     0x0070
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0070:onl0_dbg_int_mask,RW，复位值为1 0x0074:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int onl0_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl0_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl0_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl0_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl0_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int onl0_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int onl0_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1,  mask, default 1, int off */
    } reg;
} dpu_int_onl0_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_dbg_irq_int_status_t
  * @address     0x0074
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0070:onl0_dbg_int_mask,RW，复位值为1 0x0074:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int onl0_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int onl0_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int onl0_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int onl0_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int onl0_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int onl0_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int onl0_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int onl0_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl0_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl0_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int onl0_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int onl0_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0,  stauts default 0 */
    } reg;
} dpu_int_onl0_dbg_irq_int_status_t;
/**
  * @union       dpu_int_cmb1_func0_irq_int_raw_t
  * @address     0x00a0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00a0:cmb1_func0_int_raw,W1C，复位值为0 0x00a4:cmb1_func0_int_force,W1P，复位值为0 0x00a8:cmb1_func0_int_mask,RW，复位值为1 0x00ac:cmb1_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int cmb1_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int cmb1_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int cmb1_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int cmb1_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int cmb1_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int cmb1_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int cmb1_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int cmb1_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int cmb1_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int cmb1_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func0_irq_int_raw_t;
/**
  * @union       dpu_int_cmb1_func0_irq_int_force_t
  * @address     0x00a4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00a0:cmb1_func0_int_raw,W1C，复位值为0 0x00a4:cmb1_func0_int_force,W1P，复位值为0 0x00a8:cmb1_func0_int_mask,RW，复位值为1 0x00ac:cmb1_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int cmb1_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int cmb1_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int cmb1_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int cmb1_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int cmb1_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int cmb1_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int cmb1_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int cmb1_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int cmb1_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func0_irq_int_force_t;
/**
  * @union       dpu_int_cmb1_func0_irq_int_mask_t
  * @address     0x00a8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00a0:cmb1_func0_int_raw,W1C，复位值为0 0x00a4:cmb1_func0_int_force,W1P，复位值为0 0x00a8:cmb1_func0_int_mask,RW，复位值为1 0x00ac:cmb1_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int cmb1_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int cmb1_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int cmb1_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int cmb1_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int cmb1_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int cmb1_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int cmb1_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int cmb1_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int cmb1_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int cmb1_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func0_irq_int_mask_t;
/**
  * @union       dpu_int_cmb1_func0_irq_int_status_t
  * @address     0x00ac
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00a0:cmb1_func0_int_raw,W1C，复位值为0 0x00a4:cmb1_func0_int_force,W1P，复位值为0 0x00a8:cmb1_func0_int_mask,RW，复位值为1 0x00ac:cmb1_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int cmb1_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int cmb1_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int cmb1_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int cmb1_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int cmb1_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int cmb1_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int cmb1_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int cmb1_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int cmb1_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int cmb1_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func0_irq_int_status_t;
/**
  * @union       dpu_int_cmb1_func1_irq_int_raw_t
  * @address     0x00b0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00b0:cmb1_func1_int_raw,W1C，复位值为0 0x00b4:cmb1_func1_int_force,W1P，复位值为0 0x00b8:cmb1_func1_int_mask,RW，复位值为1 0x00bc:cmb1_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int cmb1_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int cmb1_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int cmb1_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int cmb1_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int cmb1_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int cmb1_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int cmb1_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func1_irq_int_raw_t;
/**
  * @union       dpu_int_cmb1_func1_irq_int_force_t
  * @address     0x00b4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00b0:cmb1_func1_int_raw,W1C，复位值为0 0x00b4:cmb1_func1_int_force,W1P，复位值为0 0x00b8:cmb1_func1_int_mask,RW，复位值为1 0x00bc:cmb1_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int cmb1_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int cmb1_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb1_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb1_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int cmb1_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int cmb1_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb1_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func1_irq_int_force_t;
/**
  * @union       dpu_int_cmb1_func1_irq_int_mask_t
  * @address     0x00b8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00b0:cmb1_func1_int_raw,W1C，复位值为0 0x00b4:cmb1_func1_int_force,W1P，复位值为0 0x00b8:cmb1_func1_int_mask,RW，复位值为1 0x00bc:cmb1_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int cmb1_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int cmb1_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int cmb1_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int cmb1_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func1_irq_int_mask_t;
/**
  * @union       dpu_int_cmb1_func1_irq_int_status_t
  * @address     0x00bc
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00b0:cmb1_func1_int_raw,W1C，复位值为0 0x00b4:cmb1_func1_int_force,W1P，复位值为0 0x00b8:cmb1_func1_int_mask,RW，复位值为1 0x00bc:cmb1_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int cmb1_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int cmb1_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int cmb1_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int cmb1_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int cmb1_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int cmb1_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int cmb1_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func1_irq_int_status_t;
/**
  * @union       dpu_int_cmb1_func2_irq_int_raw_t
  * @address     0x00c0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00c0:cmb1_func2_int_raw,W1C，复位值为0 0x00c4:cmb1_func2_int_force,W1P，复位值为0 0x00c8:cmb1_func2_int_mask,RW，复位值为1 0x00cc:cmb1_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func2_irq_int_raw_t;
/**
  * @union       dpu_int_cmb1_func2_irq_int_force_t
  * @address     0x00c4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00c0:cmb1_func2_int_raw,W1C，复位值为0 0x00c4:cmb1_func2_int_force,W1P，复位值为0 0x00c8:cmb1_func2_int_mask,RW，复位值为1 0x00cc:cmb1_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func2_irq_int_force_t;
/**
  * @union       dpu_int_cmb1_func2_irq_int_mask_t
  * @address     0x00c8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00c0:cmb1_func2_int_raw,W1C，复位值为0 0x00c4:cmb1_func2_int_force,W1P，复位值为0 0x00c8:cmb1_func2_int_mask,RW，复位值为1 0x00cc:cmb1_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func2_irq_int_mask_t;
/**
  * @union       dpu_int_cmb1_func2_irq_int_status_t
  * @address     0x00cc
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x00c0:cmb1_func2_int_raw,W1C，复位值为0 0x00c4:cmb1_func2_int_force,W1P，复位值为0 0x00c8:cmb1_func2_int_mask,RW，复位值为1 0x00cc:cmb1_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb1_func2_irq_int_status_t;
/**
  * @union       dpu_int_cmb1_dbg_irq_int_mask_t
  * @address     0x00d0
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x00d0:cmb1_dbg_int_mask,RW，复位值为1 0x00d4:cmb1_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int cmb1_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb1_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int cmb1_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int cmb1_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int cmb1_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb1_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb1_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb1_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_cmb1_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_cmb1_dbg_irq_int_status_t
  * @address     0x00d4
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x00d0:cmb1_dbg_int_mask,RW，复位值为1 0x00d4:cmb1_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb1_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int cmb1_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int cmb1_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int cmb1_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int cmb1_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int cmb1_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int cmb1_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int cmb1_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int cmb1_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int cmb1_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int cmb1_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int cmb1_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int cmb1_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb1_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb1_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb1_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_cmb1_dbg_irq_int_status_t;
/**
  * @union       dpu_int_onl2_func0_irq_int_raw_t
  * @address     0x0100
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0100:onl2_func0_int_raw,W1C，复位值为0 0x0104:onl2_func0_int_force,W1P，复位值为0 0x0108:onl2_func0_int_mask,RW，复位值为1 0x010c:onl2_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int onl2_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int onl2_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl2_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int onl2_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int onl2_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int onl2_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int onl2_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int onl2_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int onl2_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int onl2_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl2_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl2_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func0_irq_int_raw_t;
/**
  * @union       dpu_int_onl2_func0_irq_int_force_t
  * @address     0x0104
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0100:onl2_func0_int_raw,W1C，复位值为0 0x0104:onl2_func0_int_force,W1P，复位值为0 0x0108:onl2_func0_int_mask,RW，复位值为1 0x010c:onl2_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int onl2_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int onl2_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int onl2_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int onl2_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int onl2_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int onl2_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int onl2_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl2_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl2_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func0_irq_int_force_t;
/**
  * @union       dpu_int_onl2_func0_irq_int_mask_t
  * @address     0x0108
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0100:onl2_func0_int_raw,W1C，复位值为0 0x0104:onl2_func0_int_force,W1P，复位值为0 0x0108:onl2_func0_int_mask,RW，复位值为1 0x010c:onl2_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl2_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int onl2_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int onl2_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int onl2_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int onl2_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int onl2_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int onl2_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int onl2_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl2_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl2_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func0_irq_int_mask_t;
/**
  * @union       dpu_int_onl2_func0_irq_int_status_t
  * @address     0x010c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0100:onl2_func0_int_raw,W1C，复位值为0 0x0104:onl2_func0_int_force,W1P，复位值为0 0x0108:onl2_func0_int_mask,RW，复位值为1 0x010c:onl2_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int onl2_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int onl2_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl2_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int onl2_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int onl2_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int onl2_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int onl2_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int onl2_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int onl2_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int onl2_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl2_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl2_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func0_irq_int_status_t;
/**
  * @union       dpu_int_onl2_func1_irq_int_raw_t
  * @address     0x0110
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0110:onl2_func1_int_raw,W1C，复位值为0 0x0114:onl2_func1_int_force,W1P，复位值为0 0x0118:onl2_func1_int_mask,RW，复位值为1 0x011C:onl2_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int onl2_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int onl2_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl2_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl2_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int onl2_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int onl2_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int onl2_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func1_irq_int_raw_t;
/**
  * @union       dpu_int_onl2_func1_irq_int_force_t
  * @address     0x0114
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0110:onl2_func1_int_raw,W1C，复位值为0 0x0114:onl2_func1_int_force,W1P，复位值为0 0x0118:onl2_func1_int_mask,RW，复位值为1 0x011C:onl2_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int onl2_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int onl2_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl2_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl2_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int onl2_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int onl2_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int onl2_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func1_irq_int_force_t;
/**
  * @union       dpu_int_onl2_func1_irq_int_mask_t
  * @address     0x0118
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0110:onl2_func1_int_raw,W1C，复位值为0 0x0114:onl2_func1_int_force,W1P，复位值为0 0x0118:onl2_func1_int_mask,RW，复位值为1 0x011C:onl2_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int onl2_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int onl2_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl2_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl2_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int onl2_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int onl2_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int onl2_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func1_irq_int_mask_t;
/**
  * @union       dpu_int_onl2_func1_irq_int_status_t
  * @address     0x011c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0110:onl2_func1_int_raw,W1C，复位值为0 0x0114:onl2_func1_int_force,W1P，复位值为0 0x0118:onl2_func1_int_mask,RW，复位值为1 0x011C:onl2_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int onl2_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int onl2_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl2_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl2_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int onl2_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int onl2_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int onl2_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_onl2_func1_irq_int_status_t;
/**
  * @union       dpu_int_onl2_func2_irq_int_raw_t
  * @address     0x0120
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0120:onl2_func2_int_raw,W1C，复位值为0 0x0124:onl2_func2_int_force,W1P，复位值为0 0x0128:onl2_func2_int_mask,RW，复位值为1 0x012C:onl2_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl2_func2_irq_int_raw_t;
/**
  * @union       dpu_int_onl2_func2_irq_int_force_t
  * @address     0x0124
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0120:onl2_func2_int_raw,W1C，复位值为0 0x0124:onl2_func2_int_force,W1P，复位值为0 0x0128:onl2_func2_int_mask,RW，复位值为1 0x012C:onl2_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl2_func2_irq_int_force_t;
/**
  * @union       dpu_int_onl2_func2_irq_int_mask_t
  * @address     0x0128
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0120:onl2_func2_int_raw,W1C，复位值为0 0x0124:onl2_func2_int_force,W1P，复位值为0 0x0128:onl2_func2_int_mask,RW，复位值为1 0x012C:onl2_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_onl2_func2_irq_int_mask_t;
/**
  * @union       dpu_int_onl2_func2_irq_int_status_t
  * @address     0x012c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0120:onl2_func2_int_raw,W1C，复位值为0 0x0124:onl2_func2_int_force,W1P，复位值为0 0x0128:onl2_func2_int_mask,RW，复位值为1 0x012C:onl2_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_onl2_func2_irq_int_status_t;
/**
  * @union       dpu_int_onl2_dbg_irq_int_mask_t
  * @address     0x0130
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0130:onl2_dbg_int_mask,RW，复位值为1 0x0134:onl2_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int onl2_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl2_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int onl2_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl2_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int onl2_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl2_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl2_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int onl2_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl2_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl2_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int onl2_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int onl2_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl2_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl2_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl2_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_onl2_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_onl2_dbg_irq_int_status_t
  * @address     0x0134
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0130:onl2_dbg_int_mask,RW，复位值为1 0x0134:onl2_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl2_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl2_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl2_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int onl2_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int onl2_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int onl2_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int onl2_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int onl2_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int onl2_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int onl2_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int onl2_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl2_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl2_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int onl2_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int onl2_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl2_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl2_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl2_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_onl2_dbg_irq_int_status_t;
/**
  * @union       dpu_int_cmb3_func0_irq_int_raw_t
  * @address     0x0160
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0160:cmb3_func0_int_raw,W1C，复位值为0 0x0164:cmb3_func0_int_force,W1P，复位值为0 0x0168:cmb3_func0_int_mask,RW，复位值为1 0x016c:cmb3_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int cmb3_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int cmb3_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int cmb3_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int cmb3_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int cmb3_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int cmb3_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int cmb3_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int cmb3_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int cmb3_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int cmb3_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func0_irq_int_raw_t;
/**
  * @union       dpu_int_cmb3_func0_irq_int_force_t
  * @address     0x0164
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0160:cmb3_func0_int_raw,W1C，复位值为0 0x0164:cmb3_func0_int_force,W1P，复位值为0 0x0168:cmb3_func0_int_mask,RW，复位值为1 0x016c:cmb3_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int cmb3_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int cmb3_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int cmb3_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int cmb3_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int cmb3_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int cmb3_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int cmb3_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int cmb3_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int cmb3_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func0_irq_int_force_t;
/**
  * @union       dpu_int_cmb3_func0_irq_int_mask_t
  * @address     0x0168
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0160:cmb3_func0_int_raw,W1C，复位值为0 0x0164:cmb3_func0_int_force,W1P，复位值为0 0x0168:cmb3_func0_int_mask,RW，复位值为1 0x016c:cmb3_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int cmb3_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int cmb3_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int cmb3_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int cmb3_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int cmb3_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int cmb3_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int cmb3_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int cmb3_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int cmb3_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int cmb3_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func0_irq_int_mask_t;
/**
  * @union       dpu_int_cmb3_func0_irq_int_status_t
  * @address     0x016c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0160:cmb3_func0_int_raw,W1C，复位值为0 0x0164:cmb3_func0_int_force,W1P，复位值为0 0x0168:cmb3_func0_int_mask,RW，复位值为1 0x016c:cmb3_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int cmb3_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int cmb3_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int cmb3_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int cmb3_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int cmb3_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int cmb3_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int cmb3_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int cmb3_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int cmb3_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int cmb3_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func0_irq_int_status_t;
/**
  * @union       dpu_int_cmb3_func1_irq_int_raw_t
  * @address     0x0170
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0170:cmb3_func1_int_raw,W1C，复位值为0 0x0174:cmb3_func1_int_force,W1P，复位值为0 0x0178:cmb3_func1_int_mask,RW，复位值为1 0x017C:cmb3_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int cmb3_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int cmb3_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int cmb3_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int cmb3_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int cmb3_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int cmb3_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int cmb3_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func1_irq_int_raw_t;
/**
  * @union       dpu_int_cmb3_func1_irq_int_force_t
  * @address     0x0174
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0170:cmb3_func1_int_raw,W1C，复位值为0 0x0174:cmb3_func1_int_force,W1P，复位值为0 0x0178:cmb3_func1_int_mask,RW，复位值为1 0x017C:cmb3_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int cmb3_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int cmb3_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb3_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb3_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int cmb3_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int cmb3_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int cmb3_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func1_irq_int_force_t;
/**
  * @union       dpu_int_cmb3_func1_irq_int_mask_t
  * @address     0x0178
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0170:cmb3_func1_int_raw,W1C，复位值为0 0x0174:cmb3_func1_int_force,W1P，复位值为0 0x0178:cmb3_func1_int_mask,RW，复位值为1 0x017C:cmb3_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int cmb3_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int cmb3_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int cmb3_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int cmb3_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func1_irq_int_mask_t;
/**
  * @union       dpu_int_cmb3_func1_irq_int_status_t
  * @address     0x017c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0170:cmb3_func1_int_raw,W1C，复位值为0 0x0174:cmb3_func1_int_force,W1P，复位值为0 0x0178:cmb3_func1_int_mask,RW，复位值为1 0x017C:cmb3_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int cmb3_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int cmb3_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int cmb3_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int cmb3_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int cmb3_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int cmb3_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int cmb3_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func1_irq_int_status_t;
/**
  * @union       dpu_int_cmb3_func2_irq_int_raw_t
  * @address     0x0180
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0180:cmb3_func2_int_raw,W1C，复位值为0 0x0184:cmb3_func2_int_force,W1P，复位值为0 0x0188:cmb3_func2_int_mask,RW，复位值为1 0x018C:cmb3_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func2_irq_int_raw_t;
/**
  * @union       dpu_int_cmb3_func2_irq_int_force_t
  * @address     0x0184
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0180:cmb3_func2_int_raw,W1C，复位值为0 0x0184:cmb3_func2_int_force,W1P，复位值为0 0x0188:cmb3_func2_int_mask,RW，复位值为1 0x018C:cmb3_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func2_irq_int_force_t;
/**
  * @union       dpu_int_cmb3_func2_irq_int_mask_t
  * @address     0x0188
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0180:cmb3_func2_int_raw,W1C，复位值为0 0x0184:cmb3_func2_int_force,W1P，复位值为0 0x0188:cmb3_func2_int_mask,RW，复位值为1 0x018C:cmb3_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func2_irq_int_mask_t;
/**
  * @union       dpu_int_cmb3_func2_irq_int_status_t
  * @address     0x018c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0180:cmb3_func2_int_raw,W1C，复位值为0 0x0184:cmb3_func2_int_force,W1P，复位值为0 0x0188:cmb3_func2_int_mask,RW，复位值为1 0x018C:cmb3_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_cmb3_func2_irq_int_status_t;
/**
  * @union       dpu_int_cmb3_dbg_irq_int_mask_t
  * @address     0x0190
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0190:cmb3_dbg_int_mask,RW，复位值为1 0x0194:cmb3_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int cmb3_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int cmb3_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int cmb3_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int cmb3_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int cmb3_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb3_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb3_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int cmb3_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_cmb3_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_cmb3_dbg_irq_int_status_t
  * @address     0x0194
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0190:cmb3_dbg_int_mask,RW，复位值为1 0x0194:cmb3_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmb3_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int cmb3_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int cmb3_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int cmb3_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int cmb3_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int cmb3_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int cmb3_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int cmb3_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int cmb3_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int cmb3_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int cmb3_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int cmb3_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int cmb3_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb3_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb3_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int cmb3_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_cmb3_dbg_irq_int_status_t;
/**
  * @union       dpu_int_onl4_func0_irq_int_raw_t
  * @address     0x01c0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01c0:onl4_func0_int_raw,W1C，复位值为0 0x01c4:onl4_func0_int_force,W1P，复位值为0 0x01c8:onl4_func0_int_mask,RW，复位值为1 0x01cc:onl4_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int onl4_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int onl4_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl4_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int onl4_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int onl4_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int onl4_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int onl4_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int onl4_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int onl4_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int onl4_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl4_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl4_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func0_irq_int_raw_t;
/**
  * @union       dpu_int_onl4_func0_irq_int_force_t
  * @address     0x01c4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01c0:onl4_func0_int_raw,W1C，复位值为0 0x01c4:onl4_func0_int_force,W1P，复位值为0 0x01c8:onl4_func0_int_mask,RW，复位值为1 0x01cc:onl4_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int onl4_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int onl4_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int onl4_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int onl4_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int onl4_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int onl4_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int onl4_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl4_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl4_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func0_irq_int_force_t;
/**
  * @union       dpu_int_onl4_func0_irq_int_mask_t
  * @address     0x01c8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01c0:onl4_func0_int_raw,W1C，复位值为0 0x01c4:onl4_func0_int_force,W1P，复位值为0 0x01c8:onl4_func0_int_mask,RW，复位值为1 0x01cc:onl4_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl4_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int onl4_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int onl4_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int onl4_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int onl4_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int onl4_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int onl4_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int onl4_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl4_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl4_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func0_irq_int_mask_t;
/**
  * @union       dpu_int_onl4_func0_irq_int_status_t
  * @address     0x01cc
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01c0:onl4_func0_int_raw,W1C，复位值为0 0x01c4:onl4_func0_int_force,W1P，复位值为0 0x01c8:onl4_func0_int_mask,RW，复位值为1 0x01cc:onl4_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int onl4_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int onl4_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl4_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int onl4_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int onl4_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int onl4_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int onl4_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int onl4_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int onl4_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int onl4_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl4_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl4_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func0_irq_int_status_t;
/**
  * @union       dpu_int_onl4_func1_irq_int_raw_t
  * @address     0x01d0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01d0:onl4_func1_int_raw,W1C，复位值为0 0x01d4:onl4_func1_int_force,W1P，复位值为0 0x01d8:onl4_func1_int_mask,RW，复位值为1 0x01dC:onl4_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int onl4_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int onl4_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl4_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl4_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int onl4_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int onl4_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int onl4_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func1_irq_int_raw_t;
/**
  * @union       dpu_int_onl4_func1_irq_int_force_t
  * @address     0x01d4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01d0:onl4_func1_int_raw,W1C，复位值为0 0x01d4:onl4_func1_int_force,W1P，复位值为0 0x01d8:onl4_func1_int_mask,RW，复位值为1 0x01dC:onl4_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int onl4_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int onl4_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl4_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl4_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int onl4_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int onl4_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int onl4_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func1_irq_int_force_t;
/**
  * @union       dpu_int_onl4_func1_irq_int_mask_t
  * @address     0x01d8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01d0:onl4_func1_int_raw,W1C，复位值为0 0x01d4:onl4_func1_int_force,W1P，复位值为0 0x01d8:onl4_func1_int_mask,RW，复位值为1 0x01dC:onl4_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int onl4_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int onl4_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl4_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl4_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int onl4_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int onl4_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int onl4_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func1_irq_int_mask_t;
/**
  * @union       dpu_int_onl4_func1_irq_int_status_t
  * @address     0x01dc
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01d0:onl4_func1_int_raw,W1C，复位值为0 0x01d4:onl4_func1_int_force,W1P，复位值为0 0x01d8:onl4_func1_int_mask,RW，复位值为1 0x01dC:onl4_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int onl4_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int onl4_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl4_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl4_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int onl4_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int onl4_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int onl4_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_onl4_func1_irq_int_status_t;
/**
  * @union       dpu_int_onl4_func2_irq_int_raw_t
  * @address     0x01e0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01e0:onl4_func2_int_raw,W1C，复位值为0 0x01e4:onl4_func2_int_force,W1P，复位值为0 0x01e8:onl4_func2_int_mask,RW，复位值为1 0x01eC:onl4_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl4_func2_irq_int_raw_t;
/**
  * @union       dpu_int_onl4_func2_irq_int_force_t
  * @address     0x01e4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01e0:onl4_func2_int_raw,W1C，复位值为0 0x01e4:onl4_func2_int_force,W1P，复位值为0 0x01e8:onl4_func2_int_mask,RW，复位值为1 0x01eC:onl4_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl4_func2_irq_int_force_t;
/**
  * @union       dpu_int_onl4_func2_irq_int_mask_t
  * @address     0x01e8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01e0:onl4_func2_int_raw,W1C，复位值为0 0x01e4:onl4_func2_int_force,W1P，复位值为0 0x01e8:onl4_func2_int_mask,RW，复位值为1 0x01eC:onl4_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_onl4_func2_irq_int_mask_t;
/**
  * @union       dpu_int_onl4_func2_irq_int_status_t
  * @address     0x01ec
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x01e0:onl4_func2_int_raw,W1C，复位值为0 0x01e4:onl4_func2_int_force,W1P，复位值为0 0x01e8:onl4_func2_int_mask,RW，复位值为1 0x01eC:onl4_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_onl4_func2_irq_int_status_t;
/**
  * @union       dpu_int_onl4_dbg_irq_int_mask_t
  * @address     0x01f0
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x01f0:onl4_dbg_int_mask,RW，复位值为1 0x01f4:onl4_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int onl4_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl4_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int onl4_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl4_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int onl4_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl4_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl4_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int onl4_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl4_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl4_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int onl4_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, dfx irq，二级中断 mask, default 1, int off */
        unsigned int onl4_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl4_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl4_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl4_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_onl4_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_onl4_dbg_irq_int_status_t
  * @address     0x01f4
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x01f0:onl4_dbg_int_mask,RW，复位值为1 0x01f4:onl4_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl4_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl4_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl4_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int onl4_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int onl4_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int onl4_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int onl4_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int onl4_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int onl4_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int onl4_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int onl4_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl4_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl4_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int onl4_lbus_err_irq_status            :  1; /* RO, reset: 0x0, dfx irq，二级中断 stauts default 0 */
        unsigned int onl4_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl4_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl4_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl4_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_onl4_dbg_irq_int_status_t;
/**
  * @union       dpu_int_onl5_func0_irq_int_raw_t
  * @address     0x0220
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0220:onl5_func0_int_raw,W1C，复位值为0 0x0224:onl5_func0_int_force,W1P，复位值为0 0x0228:onl5_func0_int_mask,RW，复位值为1 0x022c:onl5_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int onl5_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int onl5_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl5_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int onl5_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int onl5_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int onl5_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int onl5_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int onl5_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int onl5_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int onl5_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl5_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl5_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func0_irq_int_raw_t;
/**
  * @union       dpu_int_onl5_func0_irq_int_force_t
  * @address     0x0224
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0220:onl5_func0_int_raw,W1C，复位值为0 0x0224:onl5_func0_int_force,W1P，复位值为0 0x0228:onl5_func0_int_mask,RW，复位值为1 0x022c:onl5_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int onl5_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int onl5_ctl_nml_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int onl5_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int onl5_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int onl5_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int onl5_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int onl5_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl5_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl5_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                               :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func0_irq_int_force_t;
/**
  * @union       dpu_int_onl5_func0_irq_int_mask_t
  * @address     0x0228
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0220:onl5_func0_int_raw,W1C，复位值为0 0x0224:onl5_func0_int_force,W1P，复位值为0 0x0228:onl5_func0_int_mask,RW，复位值为1 0x022c:onl5_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl5_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int onl5_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int onl5_ctl_nml_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int onl5_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int onl5_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int onl5_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int onl5_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int onl5_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl5_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl5_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func0_irq_int_mask_t;
/**
  * @union       dpu_int_onl5_func0_irq_int_status_t
  * @address     0x022c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0220:onl5_func0_int_raw,W1C，复位值为0 0x0224:onl5_func0_int_force,W1P，复位值为0 0x0228:onl5_func0_int_mask,RW，复位值为1 0x022c:onl5_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int onl5_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int onl5_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl5_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int onl5_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int onl5_ctl_nml_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int onl5_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int onl5_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int onl5_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int onl5_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int onl5_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl5_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl5_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func0_irq_int_status_t;
/**
  * @union       dpu_int_onl5_func1_irq_int_raw_t
  * @address     0x0230
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0230:onl5_func1_int_raw,W1C，复位值为0 0x0234:onl5_func1_int_force,W1P，复位值为0 0x0238:onl5_func1_int_mask,RW，复位值为1 0x023c:onl5_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int onl5_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int onl5_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl5_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl5_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int onl5_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int onl5_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int onl5_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func1_irq_int_raw_t;
/**
  * @union       dpu_int_onl5_func1_irq_int_force_t
  * @address     0x0234
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0230:onl5_func1_int_raw,W1C，复位值为0 0x0234:onl5_func1_int_force,W1P，复位值为0 0x0238:onl5_func1_int_mask,RW，复位值为1 0x023c:onl5_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int onl5_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int onl5_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl5_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl5_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int onl5_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int onl5_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int onl5_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func1_irq_int_force_t;
/**
  * @union       dpu_int_onl5_func1_irq_int_mask_t
  * @address     0x0238
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0230:onl5_func1_int_raw,W1C，复位值为0 0x0234:onl5_func1_int_force,W1P，复位值为0 0x0238:onl5_func1_int_mask,RW，复位值为1 0x023c:onl5_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int onl5_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int onl5_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl5_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl5_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int onl5_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int onl5_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int onl5_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                     :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func1_irq_int_mask_t;
/**
  * @union       dpu_int_onl5_func1_irq_int_status_t
  * @address     0x023c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0230:onl5_func1_int_raw,W1C，复位值为0 0x0234:onl5_func1_int_force,W1P，复位值为0 0x0238:onl5_func1_int_mask,RW，复位值为1 0x023c:onl5_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int onl5_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int onl5_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl5_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl5_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int onl5_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int onl5_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int onl5_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_onl5_func1_irq_int_status_t;
/**
  * @union       dpu_int_onl5_func2_irq_int_raw_t
  * @address     0x0240
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0240:onl5_func2_int_raw,W1C，复位值为0 0x0244:onl5_func2_int_force,W1P，复位值为0 0x0248:onl5_func2_int_mask,RW，复位值为1 0x024c:onl5_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_enter_pend_nml_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl5_func2_irq_int_raw_t;
/**
  * @union       dpu_int_onl5_func2_irq_int_force_t
  * @address     0x0244
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0240:onl5_func2_int_raw,W1C，复位值为0 0x0244:onl5_func2_int_force,W1P，复位值为0 0x0248:onl5_func2_int_mask,RW，复位值为1 0x024c:onl5_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_enter_pend_nml_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                         : 16; /* NA, reserved */
    } reg;
} dpu_int_onl5_func2_irq_int_force_t;
/**
  * @union       dpu_int_onl5_func2_irq_int_mask_t
  * @address     0x0248
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0240:onl5_func2_int_raw,W1C，复位值为0 0x0244:onl5_func2_int_force,W1P，复位值为0 0x0248:onl5_func2_int_mask,RW，复位值为1 0x024c:onl5_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_enter_pend_nml_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                          : 16; /* NA, reserved */
    } reg;
} dpu_int_onl5_func2_irq_int_mask_t;
/**
  * @union       dpu_int_onl5_func2_irq_int_status_t
  * @address     0x024c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0240:onl5_func2_int_raw,W1C，复位值为0 0x0244:onl5_func2_int_force,W1P，复位值为0 0x0248:onl5_func2_int_mask,RW，复位值为1 0x024c:onl5_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_cmdlist_ch_enter_pend_nml_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_onl5_func2_irq_int_status_t;
/**
  * @union       dpu_int_onl5_dbg_irq_int_mask_t
  * @address     0x0250
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0250:onl5_dbg_int_mask,RW，复位值为1 0x0254:onl5_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int onl5_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl5_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int onl5_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl5_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                        :  1; /* NA, Reserved */
        unsigned int onl5_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl5_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl5_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int onl5_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl5_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl5_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int onl5_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int onl5_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl5_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl5_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl5_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_onl5_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_onl5_dbg_irq_int_status_t
  * @address     0x0254
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x0250:onl5_dbg_int_mask,RW，复位值为1 0x0254:onl5_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl5_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl5_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl5_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int onl5_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int onl5_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int onl5_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int onl5_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int onl5_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int onl5_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int onl5_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int onl5_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl5_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl5_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int onl5_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int onl5_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl5_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl5_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl5_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_onl5_dbg_irq_int_status_t;
/**
  * @union       dpu_int_onl0_s_func0_irq_int_raw_t
  * @address     0x0280
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0280:onl0_s_func0_int_raw,W1C，复位值为0 0x0284:onl0_s_func0_int_force,W1P，复位值为0 0x0288:onl0_s_func0_int_mask,RW，复位值为1 0x028c:onl0_s_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_ctl_frm_timing_sof_raw              :  1; /* W1C, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_vact_st_raw          :  1; /* W1C, reset: 0x0, 送显帧的Vact start中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_eof_raw              :  1; /* W1C, reset: 0x0, 送显帧的vact end中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_unflow_raw           :  1; /* W1C, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_cfg_eof_raw          :  2; /* W1C, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_close_raw            :  1; /* W1C, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_wait_tout_raw        :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_te_tout_raw          :  1; /* W1C, reset: 0x0, Command Mode防花屏超时中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_te_det_raw           :  1; /* W1C, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_suspend_enter_raw    :  1; /* W1C, reset: 0x0, TMG开始进入暂停状态 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_suspend_exit_raw     :  1; /* W1C, reset: 0x0, TMG开始退出暂停状态 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part下电中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_hof_raw              :  1; /* W1C, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1C, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1C, reset: 0x0, 除Part0之外的part上电中断 raw, default 0 */
        unsigned int onl0_s_ctl_wb_frm_done_raw                 :  2; /* W1C, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done raw, default 0 */
        unsigned int onl0_s_ctl_sw_clr_done_raw                 :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int onl0_s_ctl_sec_cfg_rdy_clr_raw             :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int onl0_s_wb_frame_done_raw                   :  2; /* W1C, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done raw, default 0 */
        unsigned int onl0_s_dd_frame_done_raw                   :  1; /* W1C, reset: 0x0, dscw frame done raw, default 0 */
        unsigned int onl0_s_wb_overflow_raw                     :  2; /* W1C, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow raw, default 0 */
        unsigned int onl0_s_dd_overflow_raw                     :  1; /* W1C, reset: 0x0, dscw overflow raw, default 0 */
        unsigned int onl0_s_p1h0_hist_done_raw                  :  1; /* W1C, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl0_s_p2_hist_done_raw                    :  1; /* W1C, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 raw, default 0 */
        unsigned int onl0_s_p2_preltm_done_raw                  :  1; /* W1C, reset: 0x0, ltm histogram done 中断 raw, default 0 */
        unsigned int reserved_0                                 :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func0_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_s_func0_irq_int_force_t
  * @address     0x0284
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0280:onl0_s_func0_int_raw,W1C，复位值为0 0x0284:onl0_s_func0_int_force,W1P，复位值为0 0x0288:onl0_s_func0_int_mask,RW，复位值为1 0x028c:onl0_s_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_ctl_frm_timing_sof_raw              :  1; /* W1S, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_vact_st_raw          :  1; /* W1S, reset: 0x0, 送显帧的Vact start中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_eof_raw              :  1; /* W1S, reset: 0x0, 送显帧的vact end中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_unflow_raw           :  1; /* W1S, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_cfg_eof_raw          :  2; /* W1S, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_close_raw            :  1; /* W1S, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_wait_tout_raw        :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_te_tout_raw          :  1; /* W1S, reset: 0x0, Command Mode防花屏超时中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_te_det_raw           :  1; /* W1S, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_suspend_enter_raw    :  1; /* W1S, reset: 0x0, TMG开始进入暂停状态 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_suspend_exit_raw     :  1; /* W1S, reset: 0x0, TMG开始退出暂停状态 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_part_pwdn_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part下电中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_part_pwup_trig_raw   :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_hof_raw              :  1; /* W1S, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_vact_cfg_line_raw    :  1; /* W1S, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_wait_data_mis_te_raw :  1; /* W1S, reset: 0x0, 除Part0之外的part上电中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_wb_frm_done_raw                 :  2; /* W1S, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done force, write 1 set, debug use */
        unsigned int onl0_s_ctl_sw_clr_done_raw                 :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_sec_cfg_rdy_clr_raw             :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int onl0_s_wb_frame_done_raw                   :  2; /* W1S, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done force, write 1 set, debug use */
        unsigned int onl0_s_dd_frame_done_raw                   :  1; /* W1S, reset: 0x0, dscw frame done force, write 1 set, debug use */
        unsigned int onl0_s_wb_overflow_raw                     :  2; /* W1S, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow force, write 1 set, debug use */
        unsigned int onl0_s_dd_overflow_raw                     :  1; /* W1S, reset: 0x0, dscw overflow force, write 1 set, debug use */
        unsigned int onl0_s_p1h0_hist_done_raw                  :  1; /* W1S, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl0_s_p2_hist_done_raw                    :  1; /* W1S, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 force, write 1 set, debug use */
        unsigned int onl0_s_p2_preltm_done_raw                  :  1; /* W1S, reset: 0x0, ltm histogram done 中断 force, write 1 set, debug use */
        unsigned int reserved_0                                 :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func0_irq_int_force_t;
/**
  * @union       dpu_int_onl0_s_func0_irq_int_mask_t
  * @address     0x0288
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0280:onl0_s_func0_int_raw,W1C，复位值为0 0x0284:onl0_s_func0_int_force,W1P，复位值为0 0x0288:onl0_s_func0_int_mask,RW，复位值为1 0x028c:onl0_s_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_ctl_frm_timing_sof_mask              :  1; /* RW, reset: 0x1, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_vact_st_mask          :  1; /* RW, reset: 0x1, 送显帧的Vact start中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_eof_mask              :  1; /* RW, reset: 0x1, 送显帧的vact end中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_unflow_mask           :  1; /* RW, reset: 0x1, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_cfg_eof_mask          :  2; /* RW, reset: 0x3, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_close_mask            :  1; /* RW, reset: 0x1, DSI/DP_TMG关闭，进入IDLE状态中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_wait_tout_mask        :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_te_tout_mask          :  1; /* RW, reset: 0x1, Command Mode防花屏超时中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_te_det_mask           :  1; /* RW, reset: 0x1, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_suspend_enter_mask    :  1; /* RW, reset: 0x1, TMG开始进入暂停状态 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_suspend_exit_mask     :  1; /* RW, reset: 0x1, TMG开始退出暂停状态 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_part_pwdn_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part下电中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_part_pwup_trig_mask   :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_hof_mask              :  1; /* RW, reset: 0x1, 指定送显帧vact区间1/2、1/4、3/4输出中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_vact_cfg_line_mask    :  1; /* RW, reset: 0x1, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_wait_data_mis_te_mask :  1; /* RW, reset: 0x1, 除Part0之外的part上电中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_wb_frm_done_mask                 :  2; /* RW, reset: 0x3, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done mask, default 1, int off */
        unsigned int onl0_s_ctl_sw_clr_done_mask                 :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_sec_cfg_rdy_clr_mask             :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int onl0_s_wb_frame_done_mask                   :  2; /* RW, reset: 0x3, [22]:wb0 frame done\n[21]:wb1 frame done mask, default 1, int off */
        unsigned int onl0_s_dd_frame_done_mask                   :  1; /* RW, reset: 0x1, dscw frame done mask, default 1, int off */
        unsigned int onl0_s_wb_overflow_mask                     :  2; /* RW, reset: 0x3, [24]:wb0 overflow\n[25]:wb1 overflow mask, default 1, int off */
        unsigned int onl0_s_dd_overflow_mask                     :  1; /* RW, reset: 0x1, dscw overflow mask, default 1, int off */
        unsigned int onl0_s_p1h0_hist_done_mask                  :  1; /* RW, reset: 0x1, P1H0的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl0_s_p2_hist_done_mask                    :  1; /* RW, reset: 0x1, P2的Histogram统计完成后上报hist_done完成标志信号 mask, default 1, int off */
        unsigned int onl0_s_p2_preltm_done_mask                  :  1; /* RW, reset: 0x1, ltm histogram done 中断 mask, default 1, int off */
        unsigned int reserved_0                                  :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func0_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_s_func0_irq_int_status_t
  * @address     0x028c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0280:onl0_s_func0_int_raw,W1C，复位值为0 0x0284:onl0_s_func0_int_force,W1P，复位值为0 0x0288:onl0_s_func0_int_mask,RW，复位值为1 0x028c:onl0_s_func0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_ctl_frm_timing_sof_status              :  1; /* RO, reset: 0x0, 软件业务帧率中断，其中Command Mode按需不刷的时候也输出此中断。业务帧率：Base帧率/（Skip次数+1） stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_vact_st_status          :  1; /* RO, reset: 0x0, 送显帧的Vact start中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_eof_status              :  1; /* RO, reset: 0x0, 送显帧的vact end中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_unflow_status           :  1; /* RO, reset: 0x0, 当Vact & hact区间，TMG AFIFO为empty状态发出underflow中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_cfg_eof_status          :  2; /* RO, reset: 0x0, [0]:真实配置窗口开始点,tmg_eof_1st_int\n[1]:真实配置窗口结束点,tmg_eof_2nd_int stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_close_status            :  1; /* RO, reset: 0x0, DSI/DP_TMG关闭，进入IDLE状态中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_wait_tout_status        :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_te_tout_status          :  1; /* RO, reset: 0x0, Command Mode防花屏超时中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_te_det_status           :  1; /* RO, reset: 0x0, Command Mode对TE信号进行检测，检测到TE上升沿发出中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_suspend_enter_status    :  1; /* RO, reset: 0x0, TMG开始进入暂停状态 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_suspend_exit_status     :  1; /* RO, reset: 0x0, TMG开始退出暂停状态 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_part_pwdn_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part下电中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_part_pwup_trig_status   :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_hof_status              :  1; /* RO, reset: 0x0, 指定送显帧vact区间1/2、1/4、3/4输出中断 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_vact_cfg_line_status    :  1; /* RO, reset: 0x0, 指定送显帧vact区间某一行输出中断，由寄存器配置指定行 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_wait_data_mis_te_status :  1; /* RO, reset: 0x0, 除Part0之外的part上电中断 stauts default 0 */
        unsigned int onl0_s_ctl_wb_frm_done_status                 :  2; /* RO, reset: 0x0, ctl_wb_frm_done_int,wb一帧完成中断;\n18；ctl_wb1_frm_done;\n17:ctl_wb0_frm_done stauts default 0 */
        unsigned int onl0_s_ctl_sw_clr_done_status                 :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int onl0_s_ctl_sec_cfg_rdy_clr_status             :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int onl0_s_wb_frame_done_status                   :  2; /* RO, reset: 0x0, [22]:wb0 frame done\n[21]:wb1 frame done stauts default 0 */
        unsigned int onl0_s_dd_frame_done_status                   :  1; /* RO, reset: 0x0, dscw frame done stauts default 0 */
        unsigned int onl0_s_wb_overflow_status                     :  2; /* RO, reset: 0x0, [24]:wb0 overflow\n[25]:wb1 overflow stauts default 0 */
        unsigned int onl0_s_dd_overflow_status                     :  1; /* RO, reset: 0x0, dscw overflow stauts default 0 */
        unsigned int onl0_s_p1h0_hist_done_status                  :  1; /* RO, reset: 0x0, P1H0的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl0_s_p2_hist_done_status                    :  1; /* RO, reset: 0x0, P2的Histogram统计完成后上报hist_done完成标志信号 stauts default 0 */
        unsigned int onl0_s_p2_preltm_done_status                  :  1; /* RO, reset: 0x0, ltm histogram done 中断 stauts default 0 */
        unsigned int reserved_0                                    :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func0_irq_int_status_t;
/**
  * @union       dpu_int_onl0_s_func1_irq_int_raw_t
  * @address     0x0290
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0290:onl0_s_func1_int_raw,W1C，复位值为0 0x0294:onl0_s_func1_int_force,W1P，复位值为0 0x0298:onl0_s_func1_int_mask,RW，复位值为1 0x029c:onl0_s_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1C, reset: 0x0000, 配置完成中断来自16个通道 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1C, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 raw, default 0 */
        unsigned int onl0_s_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1C, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 raw, default 0 */
        unsigned int onl0_s_p1h1_gce_done_int_raw                    :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl0_s_p1h1_lm_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe0 gce完成中断 raw, default 0 */
        unsigned int onl0_s_p1h1_hist_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 hist完成中断 raw, default 0 */
        unsigned int onl0_s_p1h1_lpus_done_int_raw                   :  1; /* W1C, reset: 0x0, postpipe0 lpus完成中断 raw, default 0 */
        unsigned int onl0_s_p3_gce_done_raw                          :  5; /* W1C, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 raw, default 0 */
        unsigned int onl0_s_p3_lpus_done_int_raw                     :  1; /* W1C, reset: 0x0, postpipe1 lpus完成中断 raw, default 0 */
        unsigned int reserved_0                                      :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func1_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_s_func1_irq_int_force_t
  * @address     0x0294
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0290:onl0_s_func1_int_raw,W1C，复位值为0 0x0294:onl0_s_func1_int_force,W1P，复位值为0 0x0298:onl0_s_func1_int_mask,RW，复位值为1 0x029c:onl0_s_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_frm_cfg_done_raw              : 16; /* W1S, reset: 0x0000, 配置完成中断来自16个通道 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_fall_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_rise_err_raw :  1; /* W1S, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_ulps_exit_req_raw         :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 force, write 1 set, debug use */
        unsigned int onl0_s_ctl_frm_timing_ulps_entry_req_raw        :  1; /* W1S, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 force, write 1 set, debug use */
        unsigned int onl0_s_p1h1_gce_done_int_raw                    :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_s_p1h1_lm_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe0 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_s_p1h1_hist_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 hist完成中断 force, write 1 set, debug use */
        unsigned int onl0_s_p1h1_lpus_done_int_raw                   :  1; /* W1S, reset: 0x0, postpipe0 lpus完成中断 force, write 1 set, debug use */
        unsigned int onl0_s_p3_gce_done_raw                          :  5; /* W1S, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 force, write 1 set, debug use */
        unsigned int onl0_s_p3_lpus_done_int_raw                     :  1; /* W1S, reset: 0x0, postpipe1 lpus完成中断 force, write 1 set, debug use */
        unsigned int reserved_0                                      :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func1_irq_int_force_t;
/**
  * @union       dpu_int_onl0_s_func1_irq_int_mask_t
  * @address     0x0298
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0290:onl0_s_func1_int_raw,W1C，复位值为0 0x0294:onl0_s_func1_int_force,W1P，复位值为0 0x0298:onl0_s_func1_int_mask,RW，复位值为1 0x029c:onl0_s_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_frm_cfg_done_mask              : 16; /* RW, reset: 0xffff, 配置完成中断来自16个通道 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_fall_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_rise_err_mask :  1; /* RW, reset: 0x1, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_ulps_exit_req_mask         :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI退出Ulps操作 mask, default 1, int off */
        unsigned int onl0_s_ctl_frm_timing_ulps_entry_req_mask        :  1; /* RW, reset: 0x1, Command Mode，软件根据中断配置MIPI进入Ulps操作 mask, default 1, int off */
        unsigned int onl0_s_p1h1_gce_done_int_mask                    :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_lm_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe0 gce完成中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_hist_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 hist完成中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_lpus_done_int_mask                   :  1; /* RW, reset: 0x1, postpipe0 lpus完成中断 mask, default 1, int off */
        unsigned int onl0_s_p3_gce_done_mask                          :  5; /* RW, reset: 0x1f, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 mask, default 1, int off */
        unsigned int onl0_s_p3_lpus_done_int_mask                     :  1; /* RW, reset: 0x1, postpipe1 lpus完成中断 mask, default 1, int off */
        unsigned int reserved_0                                       :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func1_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_s_func1_irq_int_status_t
  * @address     0x029c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0290:onl0_s_func1_int_raw,W1C，复位值为0 0x0294:onl0_s_func1_int_force,W1P，复位值为0 0x0298:onl0_s_func1_int_mask,RW，复位值为1 0x029c:onl0_s_func1_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_frm_cfg_done_status              : 16; /* RO, reset: 0x0000, 配置完成中断来自16个通道 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_fall_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉低后的下一帧dsi_ipi_hibernate_st信号未正常拉低 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_hibernate_st_rise_err_status :  1; /* RO, reset: 0x0, 检测dsi_ipi_hibernate_req拉高后的下一帧dsi_ipi_hibernate_st信号未正常拉高 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_ulps_exit_req_status         :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI退出Ulps操作 stauts default 0 */
        unsigned int onl0_s_ctl_frm_timing_ulps_entry_req_status        :  1; /* RO, reset: 0x0, Command Mode，软件根据中断配置MIPI进入Ulps操作 stauts default 0 */
        unsigned int onl0_s_p1h1_gce_done_int_status                    :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl0_s_p1h1_lm_done_int_status                     :  1; /* RO, reset: 0x0, postpipe0 gce完成中断 stauts default 0 */
        unsigned int onl0_s_p1h1_hist_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 hist完成中断 stauts default 0 */
        unsigned int onl0_s_p1h1_lpus_done_int_status                   :  1; /* RO, reset: 0x0, postpipe0 lpus完成中断 stauts default 0 */
        unsigned int onl0_s_p3_gce_done_status                          :  5; /* RO, reset: 0x00, [24]:popstpipe1 gce完成中断\n[25]:popstpipe2 gce完成中断\n[26]:popstpipe3 gce完成中断\n[27]:popstpipe4 gce完成中断\n[28]:popstpipe5 gce完成中断 stauts default 0 */
        unsigned int onl0_s_p3_lpus_done_int_status                     :  1; /* RO, reset: 0x0, postpipe1 lpus完成中断 stauts default 0 */
        unsigned int reserved_0                                         :  2; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func1_irq_int_status_t;
/**
  * @union       dpu_int_onl0_s_func2_irq_int_raw_t
  * @address     0x02a0
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x02a0:onl0_s_func2_int_raw,W1C，复位值为0 0x02a4:onl0_s_func2_int_force,W1P，复位值为0 0x02a8:onl0_s_func2_int_mask,RW，复位值为1 0x02ac:onl0_s_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_enter_pend_sec_raw : 16; /* W1C, reset: 0x0000, 进入nml pending节点的中断 raw, default 0 */
        unsigned int reserved_0                           : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func2_irq_int_raw_t;
/**
  * @union       dpu_int_onl0_s_func2_irq_int_force_t
  * @address     0x02a4
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x02a0:onl0_s_func2_int_raw,W1C，复位值为0 0x02a4:onl0_s_func2_int_force,W1P，复位值为0 0x02a8:onl0_s_func2_int_mask,RW，复位值为1 0x02ac:onl0_s_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_enter_pend_sec_raw : 16; /* W1S, reset: 0x0000, 进入nml pending节点的中断 force, write 1 set, debug use */
        unsigned int reserved_0                           : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func2_irq_int_force_t;
/**
  * @union       dpu_int_onl0_s_func2_irq_int_mask_t
  * @address     0x02a8
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x02a0:onl0_s_func2_int_raw,W1C，复位值为0 0x02a4:onl0_s_func2_int_force,W1P，复位值为0 0x02a8:onl0_s_func2_int_mask,RW，复位值为1 0x02ac:onl0_s_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_enter_pend_sec_mask : 16; /* RW, reset: 0xffff, 进入nml pending节点的中断 mask, default 1, int off */
        unsigned int reserved_0                            : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func2_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_s_func2_irq_int_status_t
  * @address     0x02ac
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x02a0:onl0_s_func2_int_raw,W1C，复位值为0 0x02a4:onl0_s_func2_int_force,W1P，复位值为0 0x02a8:onl0_s_func2_int_mask,RW，复位值为1 0x02ac:onl0_s_func2_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_cmdlist_ch_enter_pend_sec_status : 16; /* RO, reset: 0x0000, 进入nml pending节点的中断 stauts default 0 */
        unsigned int reserved_0                              : 16; /* NA, reserved */
    } reg;
} dpu_int_onl0_s_func2_irq_int_status_t;
/**
  * @union       dpu_int_onl0_s_dbg_irq_int_mask_t
  * @address     0x02b0
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x02b0:onl0_s_dbg_int_mask,RW，复位值为1 0x02b4:onl0_s_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_p1h0_rdma_dbg_irq_mask       :  1; /* RW, reset: 0x1, p1h0 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p2_rdma_dbg_irq_mask         :  1; /* RW, reset: 0x1, p2 rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_dsc_rdma_dbg_irq_mask        :  1; /* RW, reset: 0x1, dsc rdma debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_wdma_dbg_irq_mask            :  1; /* RW, reset: 0x1, wdma debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_ctl_dbg_irq_mask             :  1; /* RW, reset: 0x1, dpu_ctl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_cmdlist_dbg_irq_mask         :  1; /* RW, reset: 0x1, cmdlist debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_outctrl_dbg_irq_mask    :  1; /* RW, reset: 0x1, p1h1 outctrl debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p3_outctrl_dbg_irq_mask      :  1; /* RW, reset: 0x1, p3 outctrl debug irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_postpipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p1h0 postpiep debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p3_postpipe_dbg_irq_mask     :  1; /* RW, reset: 0x1, p3 postpipe debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p1h0_v0_prepipe_dbg_irq_mask :  1; /* RW, reset: 0x1, p1h0 v0 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p2_v2_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v2 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p2_v3_prepipe_dbg_irq_mask   :  1; /* RW, reset: 0x1, p2 v3 prepipr debug irq,二级中断 mask, default 1, int off */
        unsigned int reserved_0                          :  1; /* NA, Reserved */
        unsigned int onl0_s_p1h1_cmp_sec_irq_mask        :  2; /* RW, reset: 0x3, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_p3_cmp_sec_irq_mask          :  4; /* RW, reset: 0xf, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_obuf_dbg_irq_mask            :  2; /* RW, reset: 0x3, obuf debug irq,二级中断 mask, default 1, int off */
        unsigned int onl0_s_p1h1_dsc_err_irq_mask        :  2; /* RW, reset: 0x3, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl0_s_p3_dsc_err_irq_mask          :  2; /* RW, reset: 0x3, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 mask, default 1, int off */
        unsigned int onl0_s_dvfs_irq_mask                :  1; /* RW, reset: 0x1, dvfs irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_lbus_err_irq_mask            :  1; /* RW, reset: 0x1, lbus err irq，二级中断 mask, default 1, int off */
        unsigned int onl0_s_lbus_timeout_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_s_apb_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_s_dec_lbus_err_irq_mask        :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int onl0_s_dfx_dbg_irq_mask             :  1; /* RW, reset: 0x1, reserved mask, default 1, int off */
    } reg;
} dpu_int_onl0_s_dbg_irq_int_mask_t;
/**
  * @union       dpu_int_onl0_s_dbg_irq_int_status_t
  * @address     0x02b4
  * @brief       二级中断MS2,会自动生成int_mask、int_status寄存器 0x02b0:onl0_s_dbg_int_mask,RW，复位值为1 0x02b4:onl0_s_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int onl0_s_p1h0_rdma_dbg_irq_status       :  1; /* RO, reset: 0x0, p1h0 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p2_rdma_dbg_irq_status         :  1; /* RO, reset: 0x0, p2 rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_dsc_rdma_dbg_irq_status        :  1; /* RO, reset: 0x0, dsc rdma debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_wdma_dbg_irq_status            :  1; /* RO, reset: 0x0, wdma debug irq，二级中断 stauts default 0 */
        unsigned int onl0_s_ctl_dbg_irq_status             :  1; /* RO, reset: 0x0, dpu_ctl debug irq，二级中断 stauts default 0 */
        unsigned int onl0_s_cmdlist_dbg_irq_status         :  1; /* RO, reset: 0x0, cmdlist debug irq，二级中断 stauts default 0 */
        unsigned int onl0_s_p1h1_outctrl_dbg_irq_status    :  1; /* RO, reset: 0x0, p1h1 outctrl debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p3_outctrl_dbg_irq_status      :  1; /* RO, reset: 0x0, p3 outctrl debug irq，二级中断 stauts default 0 */
        unsigned int onl0_s_p1h1_postpipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p1h0 postpiep debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p3_postpipe_dbg_irq_status     :  1; /* RO, reset: 0x0, p3 postpipe debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p1h0_v0_prepipe_dbg_irq_status :  1; /* RO, reset: 0x0, p1h0 v0 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p2_v2_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v2 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p2_v3_prepipe_dbg_irq_status   :  1; /* RO, reset: 0x0, p2 v3 prepipr debug irq,二级中断 stauts default 0 */
        unsigned int reserved_0                            :  1; /* NA, Reserved */
        unsigned int onl0_s_p1h1_cmp_sec_irq_status        :  2; /* RO, reset: 0x0, [14]:p1h0 composer0 sec irq，二级中断\n[15]:p1h0 composer1 sec irq，二级中断 stauts default 0 */
        unsigned int onl0_s_p3_cmp_sec_irq_status          :  4; /* RO, reset: 0x0, [16]：p3 composer0 sec irq，二级中断\n[17]：p3 composer1 sec irq，二级中断\n[18]：p3 composer2 sec irq，二级中断\n[19]：p3 composer3 sec irq，二级中断 stauts default 0 */
        unsigned int onl0_s_obuf_dbg_irq_status            :  2; /* RO, reset: 0x0, obuf debug irq,二级中断 stauts default 0 */
        unsigned int onl0_s_p1h1_dsc_err_irq_status        :  2; /* RO, reset: 0x0, [22]:p1h1 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[23]:p1h1 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl0_s_p3_dsc_err_irq_status          :  2; /* RO, reset: 0x0, [24]:p3 dsc0内部debug中断（配置/underflow/overflow等），二级中断\n[25]:p3 dsc1内部debug中断（配置/underflow/overflow等），二级中断 stauts default 0 */
        unsigned int onl0_s_dvfs_irq_status                :  1; /* RO, reset: 0x0, dvfs irq，二级中断 stauts default 0 */
        unsigned int onl0_s_lbus_err_irq_status            :  1; /* RO, reset: 0x0, lbus err irq，二级中断 stauts default 0 */
        unsigned int onl0_s_lbus_timeout_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_s_apb_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_s_dec_lbus_err_irq_status        :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int onl0_s_dfx_dbg_irq_status             :  1; /* RO, reset: 0x0, reserved stauts default 0 */
    } reg;
} dpu_int_onl0_s_dbg_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tbu_ras_irq_int_raw_t
  * @address     0x0300
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0300:smmu_tbu_ras_int_raw,W1C，复位值为0 0x0304:smmu_tbu_ras_int_force,W1P，复位值为0 0x0308:smmu_tbu_ras_int_mask,RW，复位值为1 0x030c:smmu_tbu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_ras_int_raw :  1; /* W1C, reset: 0x0, p1h0 smmu tbu0 ras irq raw, default 0 */
        unsigned int p1h0_smmu_tbu1_ras_int_raw :  1; /* W1C, reset: 0x0, p1h0 smmu tbu1 ras irq raw, default 0 */
        unsigned int p2_smmu_tbu0_ras_int_raw   :  1; /* W1C, reset: 0x0, p2 smmu tbu0 ras irq raw, default 0 */
        unsigned int p2_smmu_tbu1_ras_int_raw   :  1; /* W1C, reset: 0x0, p2 smmu tbu1 ras irq raw, default 0 */
        unsigned int p1h1_smmu_tbu0_ras_int_raw :  1; /* W1C, reset: 0x0, p1h1 smmu tbu0 ras irq raw, default 0 */
        unsigned int p1h1_smmu_tbu1_ras_int_raw :  1; /* W1C, reset: 0x0, p1h1 smmu tbu1 ras irq raw, default 0 */
        unsigned int p0_smmu_tbu0_ras_int_raw   :  1; /* W1C, reset: 0x0, part0 smmu tbu0 ras irq raw, default 0 */
        unsigned int reserved_0                 : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_ras_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tbu_ras_irq_int_force_t
  * @address     0x0304
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0300:smmu_tbu_ras_int_raw,W1C，复位值为0 0x0304:smmu_tbu_ras_int_force,W1P，复位值为0 0x0308:smmu_tbu_ras_int_mask,RW，复位值为1 0x030c:smmu_tbu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_ras_int_raw :  1; /* W1S, reset: 0x0, p1h0 smmu tbu0 ras irq force, write 1 set, debug use */
        unsigned int p1h0_smmu_tbu1_ras_int_raw :  1; /* W1S, reset: 0x0, p1h0 smmu tbu1 ras irq force, write 1 set, debug use */
        unsigned int p2_smmu_tbu0_ras_int_raw   :  1; /* W1S, reset: 0x0, p2 smmu tbu0 ras irq force, write 1 set, debug use */
        unsigned int p2_smmu_tbu1_ras_int_raw   :  1; /* W1S, reset: 0x0, p2 smmu tbu1 ras irq force, write 1 set, debug use */
        unsigned int p1h1_smmu_tbu0_ras_int_raw :  1; /* W1S, reset: 0x0, p1h1 smmu tbu0 ras irq force, write 1 set, debug use */
        unsigned int p1h1_smmu_tbu1_ras_int_raw :  1; /* W1S, reset: 0x0, p1h1 smmu tbu1 ras irq force, write 1 set, debug use */
        unsigned int p0_smmu_tbu0_ras_int_raw   :  1; /* W1S, reset: 0x0, part0 smmu tbu0 ras irq force, write 1 set, debug use */
        unsigned int reserved_0                 : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_ras_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tbu_ras_irq_int_mask_t
  * @address     0x0308
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0300:smmu_tbu_ras_int_raw,W1C，复位值为0 0x0304:smmu_tbu_ras_int_force,W1P，复位值为0 0x0308:smmu_tbu_ras_int_mask,RW，复位值为1 0x030c:smmu_tbu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_ras_int_mask :  1; /* RW, reset: 0x1, p1h0 smmu tbu0 ras irq mask, default 1, int off */
        unsigned int p1h0_smmu_tbu1_ras_int_mask :  1; /* RW, reset: 0x1, p1h0 smmu tbu1 ras irq mask, default 1, int off */
        unsigned int p2_smmu_tbu0_ras_int_mask   :  1; /* RW, reset: 0x1, p2 smmu tbu0 ras irq mask, default 1, int off */
        unsigned int p2_smmu_tbu1_ras_int_mask   :  1; /* RW, reset: 0x1, p2 smmu tbu1 ras irq mask, default 1, int off */
        unsigned int p1h1_smmu_tbu0_ras_int_mask :  1; /* RW, reset: 0x1, p1h1 smmu tbu0 ras irq mask, default 1, int off */
        unsigned int p1h1_smmu_tbu1_ras_int_mask :  1; /* RW, reset: 0x1, p1h1 smmu tbu1 ras irq mask, default 1, int off */
        unsigned int p0_smmu_tbu0_ras_int_mask   :  1; /* RW, reset: 0x1, part0 smmu tbu0 ras irq mask, default 1, int off */
        unsigned int reserved_0                  : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_ras_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tbu_ras_irq_int_status_t
  * @address     0x030c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0300:smmu_tbu_ras_int_raw,W1C，复位值为0 0x0304:smmu_tbu_ras_int_force,W1P，复位值为0 0x0308:smmu_tbu_ras_int_mask,RW，复位值为1 0x030c:smmu_tbu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_ras_int_status :  1; /* RO, reset: 0x0, p1h0 smmu tbu0 ras irq stauts default 0 */
        unsigned int p1h0_smmu_tbu1_ras_int_status :  1; /* RO, reset: 0x0, p1h0 smmu tbu1 ras irq stauts default 0 */
        unsigned int p2_smmu_tbu0_ras_int_status   :  1; /* RO, reset: 0x0, p2 smmu tbu0 ras irq stauts default 0 */
        unsigned int p2_smmu_tbu1_ras_int_status   :  1; /* RO, reset: 0x0, p2 smmu tbu1 ras irq stauts default 0 */
        unsigned int p1h1_smmu_tbu0_ras_int_status :  1; /* RO, reset: 0x0, p1h1 smmu tbu0 ras irq stauts default 0 */
        unsigned int p1h1_smmu_tbu1_ras_int_status :  1; /* RO, reset: 0x0, p1h1 smmu tbu1 ras irq stauts default 0 */
        unsigned int p0_smmu_tbu0_ras_int_status   :  1; /* RO, reset: 0x0, part0 smmu tbu0 ras irq stauts default 0 */
        unsigned int reserved_0                    : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_ras_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tbu_pmu_irq_int_raw_t
  * @address     0x0310
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0310:smmu_tbu_pmu_int_raw,W1C，复位值为0 0x0314:smmu_tbu_pmu_int_force,W1P，复位值为0 0x0318:smmu_tbu_pmu_int_mask,RW，复位值为1 0x031c:smmu_tbu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_pmu_int_raw :  1; /* W1C, reset: 0x0, p1h0 smmu tbu0 pmu irq raw, default 0 */
        unsigned int p1h0_smmu_tbu1_pmu_int_raw :  1; /* W1C, reset: 0x0, p1h0 smmu tbu1 pmu irq raw, default 0 */
        unsigned int p2_smmu_tbu0_pmu_int_raw   :  1; /* W1C, reset: 0x0, p2 smmu tbu0 pmu irq raw, default 0 */
        unsigned int p2_smmu_tbu1_pmu_int_raw   :  1; /* W1C, reset: 0x0, p2 smmu tbu1 pmu irq raw, default 0 */
        unsigned int p1h1_smmu_tbu0_pmu_int_raw :  1; /* W1C, reset: 0x0, p1h1 smmu tbu0 pmu irq raw, default 0 */
        unsigned int p1h1_smmu_tbu1_pmu_int_raw :  1; /* W1C, reset: 0x0, p1h1 smmu tbu1 pmu irq raw, default 0 */
        unsigned int p0_smmu_tbu0_pmu_int_raw   :  1; /* W1C, reset: 0x0, part0 smmu tbu0 pmu irq raw, default 0 */
        unsigned int reserved_0                 : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_pmu_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tbu_pmu_irq_int_force_t
  * @address     0x0314
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0310:smmu_tbu_pmu_int_raw,W1C，复位值为0 0x0314:smmu_tbu_pmu_int_force,W1P，复位值为0 0x0318:smmu_tbu_pmu_int_mask,RW，复位值为1 0x031c:smmu_tbu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_pmu_int_raw :  1; /* W1S, reset: 0x0, p1h0 smmu tbu0 pmu irq force, write 1 set, debug use */
        unsigned int p1h0_smmu_tbu1_pmu_int_raw :  1; /* W1S, reset: 0x0, p1h0 smmu tbu1 pmu irq force, write 1 set, debug use */
        unsigned int p2_smmu_tbu0_pmu_int_raw   :  1; /* W1S, reset: 0x0, p2 smmu tbu0 pmu irq force, write 1 set, debug use */
        unsigned int p2_smmu_tbu1_pmu_int_raw   :  1; /* W1S, reset: 0x0, p2 smmu tbu1 pmu irq force, write 1 set, debug use */
        unsigned int p1h1_smmu_tbu0_pmu_int_raw :  1; /* W1S, reset: 0x0, p1h1 smmu tbu0 pmu irq force, write 1 set, debug use */
        unsigned int p1h1_smmu_tbu1_pmu_int_raw :  1; /* W1S, reset: 0x0, p1h1 smmu tbu1 pmu irq force, write 1 set, debug use */
        unsigned int p0_smmu_tbu0_pmu_int_raw   :  1; /* W1S, reset: 0x0, part0 smmu tbu0 pmu irq force, write 1 set, debug use */
        unsigned int reserved_0                 : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_pmu_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tbu_pmu_irq_int_mask_t
  * @address     0x0318
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0310:smmu_tbu_pmu_int_raw,W1C，复位值为0 0x0314:smmu_tbu_pmu_int_force,W1P，复位值为0 0x0318:smmu_tbu_pmu_int_mask,RW，复位值为1 0x031c:smmu_tbu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_pmu_int_mask :  1; /* RW, reset: 0x1, p1h0 smmu tbu0 pmu irq mask, default 1, int off */
        unsigned int p1h0_smmu_tbu1_pmu_int_mask :  1; /* RW, reset: 0x1, p1h0 smmu tbu1 pmu irq mask, default 1, int off */
        unsigned int p2_smmu_tbu0_pmu_int_mask   :  1; /* RW, reset: 0x1, p2 smmu tbu0 pmu irq mask, default 1, int off */
        unsigned int p2_smmu_tbu1_pmu_int_mask   :  1; /* RW, reset: 0x1, p2 smmu tbu1 pmu irq mask, default 1, int off */
        unsigned int p1h1_smmu_tbu0_pmu_int_mask :  1; /* RW, reset: 0x1, p1h1 smmu tbu0 pmu irq mask, default 1, int off */
        unsigned int p1h1_smmu_tbu1_pmu_int_mask :  1; /* RW, reset: 0x1, p1h1 smmu tbu1 pmu irq mask, default 1, int off */
        unsigned int p0_smmu_tbu0_pmu_int_mask   :  1; /* RW, reset: 0x1, part0 smmu tbu0 pmu irq mask, default 1, int off */
        unsigned int reserved_0                  : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_pmu_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tbu_pmu_irq_int_status_t
  * @address     0x031c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0310:smmu_tbu_pmu_int_raw,W1C，复位值为0 0x0314:smmu_tbu_pmu_int_force,W1P，复位值为0 0x0318:smmu_tbu_pmu_int_mask,RW，复位值为1 0x031c:smmu_tbu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_smmu_tbu0_pmu_int_status :  1; /* RO, reset: 0x0, p1h0 smmu tbu0 pmu irq stauts default 0 */
        unsigned int p1h0_smmu_tbu1_pmu_int_status :  1; /* RO, reset: 0x0, p1h0 smmu tbu1 pmu irq stauts default 0 */
        unsigned int p2_smmu_tbu0_pmu_int_status   :  1; /* RO, reset: 0x0, p2 smmu tbu0 pmu irq stauts default 0 */
        unsigned int p2_smmu_tbu1_pmu_int_status   :  1; /* RO, reset: 0x0, p2 smmu tbu1 pmu irq stauts default 0 */
        unsigned int p1h1_smmu_tbu0_pmu_int_status :  1; /* RO, reset: 0x0, p1h1 smmu tbu0 pmu irq stauts default 0 */
        unsigned int p1h1_smmu_tbu1_pmu_int_status :  1; /* RO, reset: 0x0, p1h1 smmu tbu1 pmu irq stauts default 0 */
        unsigned int p0_smmu_tbu0_pmu_int_status   :  1; /* RO, reset: 0x0, part0 smmu tbu0 pmu irq stauts default 0 */
        unsigned int reserved_0                    : 25; /* NA, reserved */
    } reg;
} dpu_int_smmu_tbu_pmu_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_ras_irq_int_raw_t
  * @address     0x0320
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0320:smmu_tcu_ras_int_raw,W1C，复位值为0 0x0324:smmu_tcu_ras_int_force,W1P，复位值为0 0x0328:smmu_tcu_ras_int_mask,RW，复位值为1 0x032c:smmu_tcu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ras irq raw, default 0 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ras_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_ras_irq_int_force_t
  * @address     0x0324
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0320:smmu_tcu_ras_int_raw,W1C，复位值为0 0x0324:smmu_tcu_ras_int_force,W1P，复位值为0 0x0328:smmu_tcu_ras_int_mask,RW，复位值为1 0x032c:smmu_tcu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ras irq force, write 1 set, debug use */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ras_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_ras_irq_int_mask_t
  * @address     0x0328
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0320:smmu_tcu_ras_int_raw,W1C，复位值为0 0x0324:smmu_tcu_ras_int_force,W1P，复位值为0 0x0328:smmu_tcu_ras_int_mask,RW，复位值为1 0x032c:smmu_tcu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ras irq mask, default 1, int off */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ras_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_ras_irq_int_status_t
  * @address     0x032c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0320:smmu_tcu_ras_int_raw,W1C，复位值为0 0x0324:smmu_tcu_ras_int_force,W1P，复位值为0 0x0328:smmu_tcu_ras_int_mask,RW，复位值为1 0x032c:smmu_tcu_ras_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ras_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ras irq stauts default 0 */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ras_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_pmu_irq_int_raw_t
  * @address     0x0330
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0330:smmu_tcu_pmu_int_raw,W1C，复位值为0 0x0334:smmu_tcu_pmu_int_force,W1P，复位值为0 0x0338:smmu_tcu_pmu_int_mask,RW，复位值为1 0x033c:smmu_tcu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu pmu irq raw, default 0 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_pmu_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_pmu_irq_int_force_t
  * @address     0x0334
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0330:smmu_tcu_pmu_int_raw,W1C，复位值为0 0x0334:smmu_tcu_pmu_int_force,W1P，复位值为0 0x0338:smmu_tcu_pmu_int_mask,RW，复位值为1 0x033c:smmu_tcu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu pmu irq force, write 1 set, debug use */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_pmu_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_pmu_irq_int_mask_t
  * @address     0x0338
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0330:smmu_tcu_pmu_int_raw,W1C，复位值为0 0x0334:smmu_tcu_pmu_int_force,W1P，复位值为0 0x0338:smmu_tcu_pmu_int_mask,RW，复位值为1 0x033c:smmu_tcu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu pmu irq mask, default 1, int off */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_pmu_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_pmu_irq_int_status_t
  * @address     0x033c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0330:smmu_tcu_pmu_int_raw,W1C，复位值为0 0x0334:smmu_tcu_pmu_int_force,W1P，复位值为0 0x0338:smmu_tcu_pmu_int_mask,RW，复位值为1 0x033c:smmu_tcu_pmu_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_pmu_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu pmu irq stauts default 0 */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_pmu_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_ns_global_irq_int_raw_t
  * @address     0x0340
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0340:smmu_tcu_ns_global_int_raw,W1C，复位值为0 0x0344:smmu_tcu_ns_global_int_force,W1P，复位值为0 0x0348:smmu_tcu_ns_global_int_mask,RW，复位值为1 0x034c:smmu_tcu_ns_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns global irq raw, default 0 */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_global_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_ns_global_irq_int_force_t
  * @address     0x0344
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0340:smmu_tcu_ns_global_int_raw,W1C，复位值为0 0x0344:smmu_tcu_ns_global_int_force,W1P，复位值为0 0x0348:smmu_tcu_ns_global_int_mask,RW，复位值为1 0x034c:smmu_tcu_ns_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns global irq force, write 1 set, debug use */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_global_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_ns_global_irq_int_mask_t
  * @address     0x0348
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0340:smmu_tcu_ns_global_int_raw,W1C，复位值为0 0x0344:smmu_tcu_ns_global_int_force,W1P，复位值为0 0x0348:smmu_tcu_ns_global_int_mask,RW，复位值为1 0x034c:smmu_tcu_ns_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns global irq mask, default 1, int off */
        unsigned int reserved_0                         : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_global_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_ns_global_irq_int_status_t
  * @address     0x034c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0340:smmu_tcu_ns_global_int_raw,W1C，复位值为0 0x0344:smmu_tcu_ns_global_int_force,W1P，复位值为0 0x0348:smmu_tcu_ns_global_int_mask,RW，复位值为1 0x034c:smmu_tcu_ns_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_global_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns global irq stauts default 0 */
        unsigned int reserved_0                           : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_global_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_ns_cmd_irq_int_raw_t
  * @address     0x0350
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0350:smmu_tcu_ns_cmd_int_raw,W1C，复位值为0 0x0354:smmu_tcu_ns_cmd_int_force,W1P，复位值为0 0x0358:smmu_tcu_ns_cmd_int_mask,RW，复位值为1 0x035c:smmu_tcu_ns_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns cmd irq raw, default 0 */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_cmd_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_ns_cmd_irq_int_force_t
  * @address     0x0354
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0350:smmu_tcu_ns_cmd_int_raw,W1C，复位值为0 0x0354:smmu_tcu_ns_cmd_int_force,W1P，复位值为0 0x0358:smmu_tcu_ns_cmd_int_mask,RW，复位值为1 0x035c:smmu_tcu_ns_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns cmd irq force, write 1 set, debug use */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_cmd_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_ns_cmd_irq_int_mask_t
  * @address     0x0358
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0350:smmu_tcu_ns_cmd_int_raw,W1C，复位值为0 0x0354:smmu_tcu_ns_cmd_int_force,W1P，复位值为0 0x0358:smmu_tcu_ns_cmd_int_mask,RW，复位值为1 0x035c:smmu_tcu_ns_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns cmd irq mask, default 1, int off */
        unsigned int reserved_0                      : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_cmd_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_ns_cmd_irq_int_status_t
  * @address     0x035c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0350:smmu_tcu_ns_cmd_int_raw,W1C，复位值为0 0x0354:smmu_tcu_ns_cmd_int_force,W1P，复位值为0 0x0358:smmu_tcu_ns_cmd_int_mask,RW，复位值为1 0x035c:smmu_tcu_ns_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_cmd_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns cmd irq stauts default 0 */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_cmd_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_ns_event_irq_int_raw_t
  * @address     0x0360
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0360:smmu_tcu_ns_event_int_raw,W1C，复位值为0 0x0364:smmu_tcu_ns_event_int_force,W1P，复位值为0 0x0368:smmu_tcu_ns_event_int_mask,RW，复位值为1 0x036c:smmu_tcu_ns_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns event irq raw, default 0 */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_event_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_ns_event_irq_int_force_t
  * @address     0x0364
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0360:smmu_tcu_ns_event_int_raw,W1C，复位值为0 0x0364:smmu_tcu_ns_event_int_force,W1P，复位值为0 0x0368:smmu_tcu_ns_event_int_mask,RW，复位值为1 0x036c:smmu_tcu_ns_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns event irq force, write 1 set, debug use */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_event_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_ns_event_irq_int_mask_t
  * @address     0x0368
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0360:smmu_tcu_ns_event_int_raw,W1C，复位值为0 0x0364:smmu_tcu_ns_event_int_force,W1P，复位值为0 0x0368:smmu_tcu_ns_event_int_mask,RW，复位值为1 0x036c:smmu_tcu_ns_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns event irq mask, default 1, int off */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_event_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_ns_event_irq_int_status_t
  * @address     0x036c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0360:smmu_tcu_ns_event_int_raw,W1C，复位值为0 0x0364:smmu_tcu_ns_event_int_force,W1P，复位值为0 0x0368:smmu_tcu_ns_event_int_mask,RW，复位值为1 0x036c:smmu_tcu_ns_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_ns_event_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns event irq stauts default 0 */
        unsigned int reserved_0                          : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_ns_event_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_s_global_irq_int_raw_t
  * @address     0x0370
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0370:smmu_tcu_s_global_int_raw,W1C，复位值为0 0x0374:smmu_tcu_s_global_int_force,W1P，复位值为0 0x0378:smmu_tcu_s_global_int_mask,RW，复位值为1 0x037c:smmu_tcu_s_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns global irq raw, default 0 */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_global_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_s_global_irq_int_force_t
  * @address     0x0374
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0370:smmu_tcu_s_global_int_raw,W1C，复位值为0 0x0374:smmu_tcu_s_global_int_force,W1P，复位值为0 0x0378:smmu_tcu_s_global_int_mask,RW，复位值为1 0x037c:smmu_tcu_s_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns global irq force, write 1 set, debug use */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_global_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_s_global_irq_int_mask_t
  * @address     0x0378
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0370:smmu_tcu_s_global_int_raw,W1C，复位值为0 0x0374:smmu_tcu_s_global_int_force,W1P，复位值为0 0x0378:smmu_tcu_s_global_int_mask,RW，复位值为1 0x037c:smmu_tcu_s_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns global irq mask, default 1, int off */
        unsigned int reserved_0                        : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_global_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_s_global_irq_int_status_t
  * @address     0x037c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0370:smmu_tcu_s_global_int_raw,W1C，复位值为0 0x0374:smmu_tcu_s_global_int_force,W1P，复位值为0 0x0378:smmu_tcu_s_global_int_mask,RW，复位值为1 0x037c:smmu_tcu_s_global_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_global_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns global irq stauts default 0 */
        unsigned int reserved_0                          : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_global_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_s_cmd_irq_int_raw_t
  * @address     0x0380
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0380:smmu_tcu_s_cmd_int_raw,W1C，复位值为0 0x0384:smmu_tcu_s_cmd_int_force,W1P，复位值为0 0x0388:smmu_tcu_s_cmd_int_mask,RW，复位值为1 0x038c:smmu_tcu_s_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns cmd irq raw, default 0 */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_cmd_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_s_cmd_irq_int_force_t
  * @address     0x0384
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0380:smmu_tcu_s_cmd_int_raw,W1C，复位值为0 0x0384:smmu_tcu_s_cmd_int_force,W1P，复位值为0 0x0388:smmu_tcu_s_cmd_int_mask,RW，复位值为1 0x038c:smmu_tcu_s_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns cmd irq force, write 1 set, debug use */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_cmd_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_s_cmd_irq_int_mask_t
  * @address     0x0388
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0380:smmu_tcu_s_cmd_int_raw,W1C，复位值为0 0x0384:smmu_tcu_s_cmd_int_force,W1P，复位值为0 0x0388:smmu_tcu_s_cmd_int_mask,RW，复位值为1 0x038c:smmu_tcu_s_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns cmd irq mask, default 1, int off */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_cmd_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_s_cmd_irq_int_status_t
  * @address     0x038c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0380:smmu_tcu_s_cmd_int_raw,W1C，复位值为0 0x0384:smmu_tcu_s_cmd_int_force,W1P，复位值为0 0x0388:smmu_tcu_s_cmd_int_mask,RW，复位值为1 0x038c:smmu_tcu_s_cmd_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_cmd_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns cmd irq stauts default 0 */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_cmd_irq_int_status_t;
/**
  * @union       dpu_int_smmu_tcu_s_event_irq_int_raw_t
  * @address     0x0390
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0390:smmu_tcu_s_event_int_raw,W1C，复位值为0 0x0394:smmu_tcu_s_event_int_force,W1P，复位值为0 0x0398:smmu_tcu_s_event_int_mask,RW，复位值为1 0x039c:smmu_tcu_s_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_raw :  1; /* W1C, reset: 0x0, smmu tcu ns event irq raw, default 0 */
        unsigned int reserved_0                      : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_event_irq_int_raw_t;
/**
  * @union       dpu_int_smmu_tcu_s_event_irq_int_force_t
  * @address     0x0394
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0390:smmu_tcu_s_event_int_raw,W1C，复位值为0 0x0394:smmu_tcu_s_event_int_force,W1P，复位值为0 0x0398:smmu_tcu_s_event_int_mask,RW，复位值为1 0x039c:smmu_tcu_s_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_raw :  1; /* W1S, reset: 0x0, smmu tcu ns event irq force, write 1 set, debug use */
        unsigned int reserved_0                      : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_event_irq_int_force_t;
/**
  * @union       dpu_int_smmu_tcu_s_event_irq_int_mask_t
  * @address     0x0398
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0390:smmu_tcu_s_event_int_raw,W1C，复位值为0 0x0394:smmu_tcu_s_event_int_force,W1P，复位值为0 0x0398:smmu_tcu_s_event_int_mask,RW，复位值为1 0x039c:smmu_tcu_s_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_mask :  1; /* RW, reset: 0x1, smmu tcu ns event irq mask, default 1, int off */
        unsigned int reserved_0                       : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_event_irq_int_mask_t;
/**
  * @union       dpu_int_smmu_tcu_s_event_irq_int_status_t
  * @address     0x039c
  * @brief        一级中断FRMS4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0390:smmu_tcu_s_event_int_raw,W1C，复位值为0 0x0394:smmu_tcu_s_event_int_force,W1P，复位值为0 0x0398:smmu_tcu_s_event_int_mask,RW，复位值为1 0x039c:smmu_tcu_s_event_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tcu_s_event_irpt_pulse_status :  1; /* RO, reset: 0x0, smmu tcu ns event irq stauts default 0 */
        unsigned int reserved_0                         : 31; /* NA, reserved */
    } reg;
} dpu_int_smmu_tcu_s_event_irq_int_status_t;


#endif /* __DPU_INT_REGIF_H__ */
