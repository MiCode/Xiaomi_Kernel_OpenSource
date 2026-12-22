/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_lpctrl
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2025-03-09 17:35:56
 * author/date  : 2024.8.30/wangqun
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_LPCTRL_REGIF_H__
#define __DPU_LPCTRL_REGIF_H__

#define DPU_LPCTRL_REG_DEFAULT_NS                     0x0000
#define DPU_LPCTRL_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                     0 /* reg_default_ns, W1P, 1 bit */
#define DPU_LPCTRL_REG_DEFAULT_SE                     0x0004
#define DPU_LPCTRL_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                     0 /* reg_default_se, W1P, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_NS                       0x000c
#define DPU_LPCTRL_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                      0
#define DPU_LPCTRL_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                       0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                      1
#define DPU_LPCTRL_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                       0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                       2
#define DPU_LPCTRL_RELOAD_EN_NS_SHADOW_READ_EN_MASK                        0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_SE                       0x0010
#define DPU_LPCTRL_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                   0
#define DPU_LPCTRL_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                    0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                   1
#define DPU_LPCTRL_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                    0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_LPCTRL_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                    2
#define DPU_LPCTRL_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                     0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_LPCTRL_FORCE_PULSE                        0x0014
#define DPU_LPCTRL_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                    0 /* force_update_pulse, W1P, 1 bit */
#define DPU_LPCTRL_FORCE_PULSE_SE                     0x0018
#define DPU_LPCTRL_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT              0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_LPCTRL_SECU_EN                            0x001c
#define DPU_LPCTRL_SECU_EN_SECU_EN_SHIFT                                   0
#define DPU_LPCTRL_SECU_EN_SECU_EN_MASK                                    0x00000001 /* secu_en, RW, 1 bit */
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_RAW               0x0020
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT             0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_FORCE             0x0024
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT           0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_MASK              0x0028
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT           0
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK            0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_STATUS            0x002c
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT       0
#define DPU_LPCTRL_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK        0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_LPCTRL_LBUS_ERR_INT_ADDR                  0x0030
#define DPU_LPCTRL_DPU_DVFS_CTRL                      0x0040
#define DPU_LPCTRL_DPU_DVFS_CTRL_DPU_DVFS_EN_SHIFT                         0
#define DPU_LPCTRL_DPU_DVFS_CTRL_DPU_DVFS_EN_MASK                          0x00000001 /* dpu_dvfs_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE0_DVFS_EN_SHIFT                 1
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE0_DVFS_EN_MASK                  0x00000002 /* frame_idle0_dvfs_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE1_DVFS_EN_SHIFT                 2
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE1_DVFS_EN_MASK                  0x00000004 /* frame_idle1_dvfs_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE0_DVFS_EN_SHIFT               4
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE0_DVFS_EN_MASK                0x00000010 /* frame_active0_dvfs_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE1_DVFS_EN_SHIFT               5
#define DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE1_DVFS_EN_MASK                0x00000020 /* frame_active1_dvfs_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_TIMER                     0x0044
#define DPU_LPCTRL_DPU_DVFS_TIMER_VOTE_WAIT_TIME_SHIFT                     0
#define DPU_LPCTRL_DPU_DVFS_TIMER_VOTE_WAIT_TIME_MASK                      0x0000000f /* vote_wait_time, RW, 4 bit */
#define DPU_LPCTRL_DPU_DVFS_TIMER_VOTE_CHECK_TIME_SHIFT                    4
#define DPU_LPCTRL_DPU_DVFS_TIMER_VOTE_CHECK_TIME_MASK                     0x000000f0 /* vote_check_time, RW, 4 bit */
#define DPU_LPCTRL_DPU_DVFS_TIMER_MAX_VOTE_RTBASE_TIME_SHIFT               8
#define DPU_LPCTRL_DPU_DVFS_TIMER_MAX_VOTE_RTBASE_TIME_MASK                0x00000f00 /* max_vote_rtbase_time, RW, 4 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS                    0x0048
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_ERR_SHIFT                      0
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_ERR_MASK                       0x00000001 /* dpu_dvfs_err, HSRW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_UNDERFLOW_FLAG_SHIFT           1
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_UNDERFLOW_FLAG_MASK            0x00000002 /* dpu_dvfs_underflow_flag, HSRW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_OVERFLOW_FLAG_SHIFT            2
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_OVERFLOW_FLAG_MASK             0x00000004 /* dpu_dvfs_overflow_flag, HSRW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_DVS_TIMEOUT_FLAG_SHIFT         3
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_DVS_TIMEOUT_FLAG_MASK          0x00000008 /* dpu_dvfs_dvs_timeout_flag, HSRW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_DFS_TIMEOUT_FLAG_SHIFT         4
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_DFS_TIMEOUT_FLAG_MASK          0x00000010 /* dpu_dvfs_dfs_timeout_flag, HSRW, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_STATE_SHIFT                         5
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_STATE_MASK                          0x00000060 /* dpu_state, RO, 2 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_STATE_SHIFT                    7
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_STATE_MASK                     0x00000380 /* dpu_dvfs_state, RO, 3 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_STATE_IDLE_SHIFT                    10
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_STATE_IDLE_MASK                     0x00000400 /* dpu_state_idle, RO, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_STATE_IDLE_SHIFT               11
#define DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_STATE_IDLE_MASK                0x00000800 /* dpu_dvfs_state_idle, RO, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CLR                       0x004c
#define DPU_LPCTRL_DPU_DVFS_CLR_DVFS_CLEAR_SHIFT                           0 /* dvfs_clear, W1P, 1 bit */
#define DPU_LPCTRL_DPU_DVFS_CLR_DVFS_CLEAR_MASK                            0x00000001
#define DPU_LPCTRL_DPU_GPC_CTRL                       0x0050
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG0_GPC_HW_EN_SHIFT                       0
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG0_GPC_HW_EN_MASK                        0x00000001 /* tmg0_gpc_hw_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG1_GPC_HW_EN_SHIFT                       1
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG1_GPC_HW_EN_MASK                        0x00000002 /* tmg1_gpc_hw_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG0_PWRUP_RDY_SEL_SHIFT                   2
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG0_PWRUP_RDY_SEL_MASK                    0x00000004 /* tmg0_pwrup_rdy_sel, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG1_PWRUP_RDY_SEL_SHIFT                   3
#define DPU_LPCTRL_DPU_GPC_CTRL_TMG1_PWRUP_RDY_SEL_MASK                    0x00000008 /* tmg1_pwrup_rdy_sel, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_GPC_DPU_P1_PWRON_DONE_SEL_SHIFT            4
#define DPU_LPCTRL_DPU_GPC_CTRL_GPC_DPU_P1_PWRON_DONE_SEL_MASK             0x00000010 /* gpc_dpu_p1_pwron_done_sel, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_MEM_LP_RDY_SEL_SHIFT                       5
#define DPU_LPCTRL_DPU_GPC_CTRL_MEM_LP_RDY_SEL_MASK                        0x00000020 /* mem_lp_rdy_sel, RW, 1 bit */
#define DPU_LPCTRL_DPU_GPC_CTRL_PWRUP_SD_NUM_SHIFT                         16
#define DPU_LPCTRL_DPU_GPC_CTRL_PWRUP_SD_NUM_MASK                          0x00ff0000 /* pwrup_sd_num, RW, 8 bit */
#define DPU_LPCTRL_DDR_DVFS_EN                        0x0060
#define DPU_LPCTRL_DDR_DVFS_EN_DPU_DVFS_OK_EN_SHIFT                        0
#define DPU_LPCTRL_DDR_DVFS_EN_DPU_DVFS_OK_EN_MASK                         0x00000001 /* dpu_dvfs_ok_en, RW, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_EN_WB0_DVFS_OK_VOTE_EN_SHIFT                   1
#define DPU_LPCTRL_DDR_DVFS_EN_WB0_DVFS_OK_VOTE_EN_MASK                    0x00000002 /* wb0_dvfs_ok_vote_en, RW, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_EN_WB1_DVFS_OK_VOTE_EN_SHIFT                   3
#define DPU_LPCTRL_DDR_DVFS_EN_WB1_DVFS_OK_VOTE_EN_MASK                    0x00000008 /* wb1_dvfs_ok_vote_en, RW, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_EN_DSCW0_DVFS_OK_VOTE_EN_SHIFT                 4
#define DPU_LPCTRL_DDR_DVFS_EN_DSCW0_DVFS_OK_VOTE_EN_MASK                  0x00000010 /* dscw0_dvfs_ok_vote_en, RW, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_EN_HDC_DVFS_OK_VOTE_EN_SHIFT                   5
#define DPU_LPCTRL_DDR_DVFS_EN_HDC_DVFS_OK_VOTE_EN_MASK                    0x00000020 /* hdc_dvfs_ok_vote_en, RW, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_WBTH                      0x0064
#define DPU_LPCTRL_DDR_DVFS_WBTH_WB0_DVFS_OK_VOTE_TH_SHIFT                 0
#define DPU_LPCTRL_DDR_DVFS_WBTH_WB0_DVFS_OK_VOTE_TH_MASK                  0x0000ffff /* wb0_dvfs_ok_vote_th, RW, 16 bit */
#define DPU_LPCTRL_DDR_DVFS_WBTH_WB1_DVFS_OK_VOTE_TH_SHIFT                 16
#define DPU_LPCTRL_DDR_DVFS_WBTH_WB1_DVFS_OK_VOTE_TH_MASK                  0xffff0000 /* wb1_dvfs_ok_vote_th, RW, 16 bit */
#define DPU_LPCTRL_DDR_DVFS_DSCWTH                    0x0068
#define DPU_LPCTRL_DDR_DVFS_DSCWTH_DSCW0_DVFS_OK_VOTE_TH_SHIFT             0
#define DPU_LPCTRL_DDR_DVFS_DSCWTH_DSCW0_DVFS_OK_VOTE_TH_MASK              0x0000ffff /* dscw0_dvfs_ok_vote_th, RW, 16 bit */
#define DPU_LPCTRL_DDR_DVFS_STATUS                    0x006c
#define DPU_LPCTRL_DDR_DVFS_STATUS_DSCW_DVFS_OK_SHIFT                      0
#define DPU_LPCTRL_DDR_DVFS_STATUS_DSCW_DVFS_OK_MASK                       0x00000001 /* dscw_dvfs_ok, RO, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_STATUS_WB_DVFS_OK_SHIFT                        1
#define DPU_LPCTRL_DDR_DVFS_STATUS_WB_DVFS_OK_MASK                         0x00000006 /* wb_dvfs_ok, RO, 2 bit */
#define DPU_LPCTRL_DDR_DVFS_STATUS_DPU_DFC_VALID_SHIFT                     3
#define DPU_LPCTRL_DDR_DVFS_STATUS_DPU_DFC_VALID_MASK                      0x000001f8 /* dpu_dfc_valid, RO, 6 bit */
#define DPU_LPCTRL_DDR_DVFS_STATUS_HDC_DVFS_OK_SHIFT                       9
#define DPU_LPCTRL_DDR_DVFS_STATUS_HDC_DVFS_OK_MASK                        0x00000200 /* hdc_dvfs_ok, RO, 1 bit */
#define DPU_LPCTRL_DDR_DVFS_STATUS_MEM_LP_RDY2GPC_CTRL_SHIFT               10
#define DPU_LPCTRL_DDR_DVFS_STATUS_MEM_LP_RDY2GPC_CTRL_MASK                0x0ffffc00 /* mem_lp_rdy2gpc_ctrl, RO, 18 bit */
#define DPU_LPCTRL_DPU_DOZE_EN                        0x0070
#define DPU_LPCTRL_DPU_DOZE_EN_DISP_PLL_DOZE_EN_SHIFT                      0
#define DPU_LPCTRL_DPU_DOZE_EN_DISP_PLL_DOZE_EN_MASK                       0x00000001 /* disp_pll_doze_en, RW, 1 bit */
#define DPU_LPCTRL_DPU_DOZE_EN_DISP_SYSCTRL_DOZE_EN_SHIFT                  1
#define DPU_LPCTRL_DPU_DOZE_EN_DISP_SYSCTRL_DOZE_EN_MASK                   0x00000002 /* disp_sysctrl_doze_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_EN                     0x0080
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P0_HW_LP_EN_SHIFT                    0
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P0_HW_LP_EN_MASK                     0x0000000f /* dpu_p0_hw_lp_en, RW, 4 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H0_HW_LP_EN_SHIFT                  4
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H0_HW_LP_EN_MASK                   0x000003f0 /* dpu_p1h0_hw_lp_en, RW, 6 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H1_HW_LP_EN_SHIFT                  10
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H1_HW_LP_EN_MASK                   0x0000fc00 /* dpu_p1h1_hw_lp_en, RW, 6 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P2_HW_LP_EN_SHIFT                    16
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P2_HW_LP_EN_MASK                     0x00010000 /* dpu_p2_hw_lp_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P3_HW_LP_EN_SHIFT                    17
#define DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P3_HW_LP_EN_MASK                     0x00020000 /* dpu_p3_hw_lp_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN                  0x0084
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P0_IP_EN_SHIFT                    0
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P0_IP_EN_MASK                     0x00000007 /* dpu_p0_ip_en, RW, 3 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H0_IP_EN_SHIFT                  3
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H0_IP_EN_MASK                   0x00000078 /* dpu_p1h0_ip_en, RW, 4 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H1_IP_EN_SHIFT                  7
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H1_IP_EN_MASK                   0x00000780 /* dpu_p1h1_ip_en, RW, 4 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P0_LPACK_MUX_EN_SHIFT             11
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P0_LPACK_MUX_EN_MASK              0x00000800 /* dpu_p0_lpack_mux_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H0_LPACK_MUX_EN_SHIFT           12
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H0_LPACK_MUX_EN_MASK            0x00003000 /* dpu_p1h0_lpack_mux_en, RW, 2 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H1_LPACK_MUX_EN_SHIFT           14
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P1H1_LPACK_MUX_EN_MASK            0x0000c000 /* dpu_p1h1_lpack_mux_en, RW, 2 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P2_LPACK_MUX_EN_SHIFT             16
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P2_LPACK_MUX_EN_MASK              0x00010000 /* dpu_p2_lpack_mux_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P3_LPACK_MUX_EN_SHIFT             17
#define DPU_LPCTRL_SRAM_LPCTRL_IP_EN_DPU_P3_LPACK_MUX_EN_MASK              0x00020000 /* dpu_p3_lpack_mux_en, RW, 1 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG           0x00a0
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_IN_TIME_SHIFT 0
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_IN_TIME_MASK  0x0000001f /* mem_ack_debounce_in_time, RW, 5 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_OUT_TIME_SHIFT 7
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_OUT_TIME_MASK  0x00000f80 /* mem_ack_debounce_out_time, RW, 5 bit */
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_BYPASS_SHIFT  12
#define DPU_LPCTRL_SRAM_LPCTRL_DEBOUNCE_CFG_MEM_ACK_DEBOUNCE_BYPASS_MASK   0x00001000 /* mem_ack_debounce_bypass, RW, 1 bit */
#define DPU_LPCTRL_ONL0_DBG_INT_INT_RAW               0x0100
#define DPU_LPCTRL_ONL0_DBG_INT_INT_RAW_DVFS_INT_RAW_SHIFT                 0 /* dvfs_int_raw, W1C, 1 bit */
#define DPU_LPCTRL_ONL0_DBG_INT_INT_RAW_DVFS_INT_RAW_MASK                  0x00000001
#define DPU_LPCTRL_ONL0_DBG_INT_INT_FORCE             0x0104
#define DPU_LPCTRL_ONL0_DBG_INT_INT_FORCE_DVFS_INT_RAW_SHIFT               0 /* dvfs_int_raw, W1S, 1 bit */
#define DPU_LPCTRL_ONL0_DBG_INT_INT_MASK              0x0108
#define DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_SHIFT               0
#define DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_MASK                0x00000001 /* dvfs_int_mask, RW, 1 bit */
#define DPU_LPCTRL_ONL0_DBG_INT_INT_STATUS            0x010c
#define DPU_LPCTRL_ONL0_DBG_INT_INT_STATUS_DVFS_INT_STATUS_SHIFT           0
#define DPU_LPCTRL_ONL0_DBG_INT_INT_STATUS_DVFS_INT_STATUS_MASK            0x00000001 /* dvfs_int_status, RO, 1 bit */



/**
  * @union       dpu_lpctrl_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_reg_default_ns_t;
/**
  * @union       dpu_lpctrl_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_reg_default_se_t;
/**
  * @union       dpu_lpctrl_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_lpctrl_reload_en_ns_t;
/**
  * @union       dpu_lpctrl_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, 1：电平，立即更新安全寄存器，debug使用 */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, 1:每一帧reload一次安全寄存器 */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, 0：读安全的preload寄存器；\n1：读安全的shadow寄存器 */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_lpctrl_reload_en_se_t;
/**
  * @union       dpu_lpctrl_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_force_pulse_t;
/**
  * @union       dpu_lpctrl_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_force_pulse_se_t;
/**
  * @union       dpu_lpctrl_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_secu_en_t;
/**
  * @union       dpu_lpctrl_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_lpctrl_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_lbus_err_irq_int_force_t;
/**
  * @union       dpu_lpctrl_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_lpctrl_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_lbus_err_irq_int_status_t;
/**
  * @union       dpu_lpctrl_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, reserved */
    } reg;
} dpu_lpctrl_lbus_err_int_addr_t;
/**
  * @union       dpu_lpctrl_dpu_dvfs_ctrl_t
  * @address     0x0040
  * @brief       dvfs ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dvfs_en           :  1; /* RW, reset: 0x0, 1： dvfs_enable\n0: dvfs disable */
        unsigned int frame_idle0_dvfs_en   :  1; /* RW, reset: 0x0, 1：TMG0 idle dvfs enable\n0: TMG0 idle dvfs disable */
        unsigned int frame_idle1_dvfs_en   :  1; /* RW, reset: 0x0, 1：TMG1 idle dvfs enable\n0: TMG1 idle dvfs disable */
        unsigned int reserved_0            :  1; /* NA, Reserved */
        unsigned int frame_active0_dvfs_en :  1; /* RW, reset: 0x0, 1: OBUF0 active dvfs enable\n0: OBUF0 active dvfs disable */
        unsigned int frame_active1_dvfs_en :  1; /* RW, reset: 0x0, 1: OBUF1 active dvfs enable\n0: OBUF1 active dvfs disable */
        unsigned int reserved_1            : 26; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_dvfs_ctrl_t;
/**
  * @union       dpu_lpctrl_dpu_dvfs_timer_t
  * @address     0x0044
  * @brief       dvfs_ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int vote_wait_time       :  4; /* RW, reset: 0x3, 投票等待时间，用于控制hw_vote和hw_vld之间的cycle数，匹配mm1.dvfs的时序。\n单位cycle\ndefault:3 */
        unsigned int vote_check_time      :  4; /* RW, reset: 0x0, max vote check time,用于控制dpu dvfs FSM状态机从ACK_CHECK到IDLE还是到WAIT_POLLING状态的信号。如果值为0，代表直接跳到WAIT_POLLING等待下一次的DVFS触发过程；如果为1，代表ACK_CHECK->IDLE->WAIT_POLLING，中间会有1个处于IDLE等待的过程。\n单位:cycle\ndefault: 0 */
        unsigned int max_vote_rtbase_time :  4; /* RW, reset: 0x0, max vote return base time,单位:cycle\ndefault: 0 */
        unsigned int reserved_0           : 20; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_dvfs_timer_t;
/**
  * @union       dpu_lpctrl_dpu_dvfs_status_t
  * @address     0x0048
  * @brief       dvfs ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dvfs_err              :  1; /* HSRW, reset: 0x0, dvfs err from m1 dpu dvfs */
        unsigned int dpu_dvfs_underflow_flag   :  1; /* HSRW, reset: 0x0, dvfs underflow flag from m1 dpu dvfs */
        unsigned int dpu_dvfs_overflow_flag    :  1; /* HSRW, reset: 0x0, dvfs overflow flag from m1 dpu dvfs */
        unsigned int dpu_dvfs_dvs_timeout_flag :  1; /* HSRW, reset: 0x0, dvs timeout flag from m1 dpu dvfs */
        unsigned int dpu_dvfs_dfs_timeout_flag :  1; /* HSRW, reset: 0x0, dfs timeout flag from m1 dpu dvfs */
        unsigned int dpu_state                 :  2; /* RO, reset: 0x0, dpu state machine */
        unsigned int dpu_dvfs_state            :  3; /* RO, reset: 0x0, dpu dvfs state machine */
        unsigned int dpu_state_idle            :  1; /* RO, reset: 0x0, dpu state machine is at idle */
        unsigned int dpu_dvfs_state_idle       :  1; /* RO, reset: 0x0, dpu dvfs state machine is at idle */
        unsigned int reserved_0                : 20; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_dvfs_status_t;
/**
  * @union       dpu_lpctrl_dpu_dvfs_clr_t
  * @address     0x004c
  * @brief       dvfs ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_clear :  1; /* W1P, reset: 0x0, dvfs software clear */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_dvfs_clr_t;
/**
  * @union       dpu_lpctrl_dpu_gpc_ctrl_t
  * @address     0x0050
  * @brief       gpc_ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg0_gpc_hw_en            :  1; /* RW, reset: 0x0, TMG0 GPC CTRL硬件自动上下电开关信号 */
        unsigned int tmg1_gpc_hw_en            :  1; /* RW, reset: 0x0, TMG1 GPC CTRL硬件自动上下电开关信号 */
        unsigned int tmg0_pwrup_rdy_sel        :  1; /* RW, reset: 0x0, TMG0 pwrup_rdy选通信号 */
        unsigned int tmg1_pwrup_rdy_sel        :  1; /* RW, reset: 0x0, TMG1 pwrup_rdy选通信号 */
        unsigned int gpc_dpu_p1_pwron_done_sel :  1; /* RW, reset: 0x0, gpc_p1_pwron_done选通信号 */
        unsigned int mem_lp_rdy_sel            :  1; /* RW, reset: 0x0, mem_lp_rdy选通信号 */
        unsigned int reserved_0                : 10; /* NA, Reserved */
        unsigned int pwrup_sd_num              :  8; /* RW, reset: 0x00, sd delay 0-255 cycle可配 */
        unsigned int reserved_1                :  8; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_gpc_ctrl_t;
/**
  * @union       dpu_lpctrl_ddr_dvfs_en_t
  * @address     0x0060
  * @brief       ddr_dvfs_en
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dvfs_ok_en        :  1; /* RW, reset: 0x0, ddr dvfs ok 投票开关 */
        unsigned int wb0_dvfs_ok_vote_en   :  1; /* RW, reset: 0x0, WB0 dvfs ok 投票开关 */
        unsigned int reserved_0            :  1; /* NA, Reserved */
        unsigned int wb1_dvfs_ok_vote_en   :  1; /* RW, reset: 0x0, WB1 dvfs ok 投票开关 */
        unsigned int dscw0_dvfs_ok_vote_en :  1; /* RW, reset: 0x0, DSCW0 dvfs ok 投票开关 */
        unsigned int hdc_dvfs_ok_vote_en   :  1; /* RW, reset: 0x0, DPU DVFS发生异常时，是否禁止DPU DDR DVFS的行为。\n1：不禁止；\n0：禁止；\n默认禁止使用该功能； */
        unsigned int reserved_1            : 26; /* NA, reserved */
    } reg;
} dpu_lpctrl_ddr_dvfs_en_t;
/**
  * @union       dpu_lpctrl_ddr_dvfs_wbth_t
  * @address     0x0064
  * @brief       ddr_dvfs_wb thresh
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_dvfs_ok_vote_th : 16; /* RW, reset: 0x0000, wb0 dvfs ok 投票水线阈值 */
        unsigned int wb1_dvfs_ok_vote_th : 16; /* RW, reset: 0x0000, wb1 dvfs ok 投票水线阈值 */
    } reg;
} dpu_lpctrl_ddr_dvfs_wbth_t;
/**
  * @union       dpu_lpctrl_ddr_dvfs_dscwth_t
  * @address     0x0068
  * @brief       ddr_dvfs dscw thresh
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dscw0_dvfs_ok_vote_th : 16; /* RW, reset: 0x0000, dscw0 dvfs ok 投票水线阈值 */
        unsigned int reserved_0            : 16; /* NA, reserved */
    } reg;
} dpu_lpctrl_ddr_dvfs_dscwth_t;
/**
  * @union       dpu_lpctrl_ddr_dvfs_status_t
  * @address     0x006c
  * @brief       ddr_dvfs wb/dscw ok
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dscw_dvfs_ok        :  1; /* RO, reset: 0x0, dscw_dvfs_ok状态回读 */
        unsigned int wb_dvfs_ok          :  2; /* RO, reset: 0x0, wb0/1_dvfs_ok状态回读 */
        unsigned int dpu_dfc_valid       :  6; /* RO, reset: 0x00, OBUF DVFSOK状态回读 */
        unsigned int hdc_dvfs_ok         :  1; /* RO, reset: 0x0, DPU DVFS是否有Error状态信号 */
        unsigned int mem_lp_rdy2gpc_ctrl : 18; /* RO, reset: 0x00000, Memory SD/DS ACK状态信号 */
        unsigned int reserved_0          :  4; /* NA, reserved */
    } reg;
} dpu_lpctrl_ddr_dvfs_status_t;
/**
  * @union       dpu_lpctrl_dpu_doze_en_t
  * @address     0x0070
  * @brief       xctrl doze
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int disp_pll_doze_en     :  1; /* RW, reset: 0x1, doze to peri_crg功能开关 */
        unsigned int disp_sysctrl_doze_en :  1; /* RW, reset: 0x1, doze功能开关 */
        unsigned int reserved_0           : 30; /* NA, reserved */
    } reg;
} dpu_lpctrl_dpu_doze_en_t;
/**
  * @union       dpu_lpctrl_sram_lpctrl_en_t
  * @address     0x0080
  * @brief       sram_lp_ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_p0_hw_lp_en   :  4; /* RW, reset: 0x0, partition0 sram hw lp开关(group0/group2/group3/group4) */
        unsigned int dpu_p1h0_hw_lp_en :  6; /* RW, reset: 0x00, partition1h0 sram hw lp开关 */
        unsigned int dpu_p1h1_hw_lp_en :  6; /* RW, reset: 0x00, partition1h1 sram hw lp开关 */
        unsigned int dpu_p2_hw_lp_en   :  1; /* RW, reset: 0x0, partition2 sram hw lp开关 */
        unsigned int dpu_p3_hw_lp_en   :  1; /* RW, reset: 0x0, partition3 sram hw lp开关 */
        unsigned int reserved_0        : 14; /* NA, reserved */
    } reg;
} dpu_lpctrl_sram_lpctrl_en_t;
/**
  * @union       dpu_lpctrl_sram_lpctrl_ip_en_t
  * @address     0x0084
  * @brief       sram_lp_ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_p0_ip_en          :  3; /* RW, reset: 0x0, partition0 串链group2/group3/group4 ip en开关 */
        unsigned int dpu_p1h0_ip_en        :  4; /* RW, reset: 0x0, partition1h0 串链group2/group3/group4/group5 ip en开关 */
        unsigned int dpu_p1h1_ip_en        :  4; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 ip en开关 */
        unsigned int dpu_p0_lpack_mux_en   :  1; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 mux en开关 */
        unsigned int dpu_p1h0_lpack_mux_en :  2; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 mux en开关 */
        unsigned int dpu_p1h1_lpack_mux_en :  2; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 mux en开关 */
        unsigned int dpu_p2_lpack_mux_en   :  1; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 mux en开关 */
        unsigned int dpu_p3_lpack_mux_en   :  1; /* RW, reset: 0x0, partition1h1 串链group2/group3/group4/group5 mux en开关 */
        unsigned int reserved_0            : 14; /* NA, reserved */
    } reg;
} dpu_lpctrl_sram_lpctrl_ip_en_t;
/**
  * @union       dpu_lpctrl_sram_lpctrl_debounce_cfg_t
  * @address     0x00a0
  * @brief       sram_lpctrl_DEBUNCE_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mem_ack_debounce_in_time  :  5; /* RW, reset: 0x0f, sram sd/ds ack deounce输入控制cycle数 */
        unsigned int reserved_0                :  2; /* NA, Reserved */
        unsigned int mem_ack_debounce_out_time :  5; /* RW, reset: 0x0f, sram sd/ds ack deounce输出控制cycle数 */
        unsigned int mem_ack_debounce_bypass   :  1; /* RW, reset: 0x0, sram sd/ds ack deounce bypass信号 */
        unsigned int reserved_1                : 19; /* NA, reserved */
    } reg;
} dpu_lpctrl_sram_lpctrl_debounce_cfg_t;
/**
  * @union       dpu_lpctrl_onl0_dbg_int_int_raw_t
  * @address     0x0100
  * @brief       二级中断SINTR,会自动生成int_mask、int_status寄存器 0x300:onl0_dbg_int_mask,RW，复位值为1 0x304:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_int_raw :  1; /* W1C, reset: 0x0,  raw, default 0 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_onl0_dbg_int_int_raw_t;
/**
  * @union       dpu_lpctrl_onl0_dbg_int_int_force_t
  * @address     0x0104
  * @brief       二级中断SINTR,会自动生成int_mask、int_status寄存器 0x300:onl0_dbg_int_mask,RW，复位值为1 0x304:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_int_raw :  1; /* W1S, reset: 0x0,  force, write 1 set, debug use */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_onl0_dbg_int_int_force_t;
/**
  * @union       dpu_lpctrl_onl0_dbg_int_int_mask_t
  * @address     0x0108
  * @brief       二级中断SINTR,会自动生成int_mask、int_status寄存器 0x300:onl0_dbg_int_mask,RW，复位值为1 0x304:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_int_mask :  1; /* RW, reset: 0x1,  mask, default 1, int off */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_onl0_dbg_int_int_mask_t;
/**
  * @union       dpu_lpctrl_onl0_dbg_int_int_status_t
  * @address     0x010c
  * @brief       二级中断SINTR,会自动生成int_mask、int_status寄存器 0x300:onl0_dbg_int_mask,RW，复位值为1 0x304:onl0_dbg_int_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_int_status :  1; /* RO, reset: 0x0,  stauts default 0 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_lpctrl_onl0_dbg_int_int_status_t;


#endif /* __DPU_LPCTRL_REGIF_H__ */
