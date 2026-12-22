/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_sys_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 16KiB
 * GenerateDate : 2025-02-18 19:19:38
 * author/date  : 2024.11.11/zhangyihang1
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_SYS_TOP_REGIF_H__
#define __DPU_SYS_TOP_REGIF_H__

#define DPU_SYS_TOP_REG_DEFAULT_NS                              0x0000
#define DPU_SYS_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                                0 /* reg_default_ns, W1P, 1 bit */
#define DPU_SYS_TOP_REG_DEFAULT_SE                              0x0004
#define DPU_SYS_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                                0 /* reg_default_se, W1P, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_NS                                0x000c
#define DPU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                                 0
#define DPU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                                  0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                                 1
#define DPU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                                  0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                                  2
#define DPU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                   0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_SE                                0x0010
#define DPU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                              0
#define DPU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                               0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                              1
#define DPU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                               0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                               2
#define DPU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                                0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_SYS_TOP_FORCE_PULSE                                 0x0014
#define DPU_SYS_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                               0 /* force_update_pulse, W1P, 1 bit */
#define DPU_SYS_TOP_FORCE_PULSE_SE                              0x0018
#define DPU_SYS_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                         0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_SYS_TOP_SECU_EN                                     0x001c
#define DPU_SYS_TOP_SECU_EN_SECU_EN_SHIFT                                              0
#define DPU_SYS_TOP_SECU_EN_SECU_EN_MASK                                               0x00000001 /* secu_en, RW, 1 bit */
#define DPU_SYS_TOP_VERSION_ID                                  0x0040
#define DPU_SYS_TOP_NSFW_BIST_ERR                               0x0060
#define DPU_SYS_TOP_NSFW_BIST_ERR_NSFW_BIST_ERROR_MID_SHIFT                            0
#define DPU_SYS_TOP_NSFW_BIST_ERR_NSFW_BIST_ERROR_MID_MASK                             0x000000ff /* nsfw_bist_error_mid, RO, 8 bit */
#define DPU_SYS_TOP_NSFW_BIST_ERR_NSFW_BIST_ERROR_SHIFT                                8
#define DPU_SYS_TOP_NSFW_BIST_ERR_NSFW_BIST_ERROR_MASK                                 0x00000100 /* nsfw_bist_error, RO, 1 bit */
#define DPU_SYS_TOP_NSFW_BIST_ADDR                              0x0064
#define DPU_SYS_TOP_NSFW_BIST_CLEAR                             0x0068
#define DPU_SYS_TOP_NSFW_BIST_CLEAR_NSFW_BIST_CLEAR_SHIFT                              0 /* nsfw_bist_clear, W1T, 1 bit */
#define DPU_SYS_TOP_NSFW_UB_ERR                                 0x0070
#define DPU_SYS_TOP_NSFW_UB_ERR_NSFW_UB_ERROR_MID_SHIFT                                0
#define DPU_SYS_TOP_NSFW_UB_ERR_NSFW_UB_ERROR_MID_MASK                                 0x000000ff /* nsfw_ub_error_mid, RO, 8 bit */
#define DPU_SYS_TOP_NSFW_UB_ERR_NSFW_UB_ERROR_SHIFT                                    8
#define DPU_SYS_TOP_NSFW_UB_ERR_NSFW_UB_ERROR_MASK                                     0x00000100 /* nsfw_ub_error, RO, 1 bit */
#define DPU_SYS_TOP_NSFW_UB_ADDR                                0x0074
#define DPU_SYS_TOP_NSFW_UB_CLEAR                               0x0078
#define DPU_SYS_TOP_NSFW_UB_CLEAR_NSFW_UB_CLEAR_SHIFT                                  0 /* nsfw_ub_clear, W1T, 1 bit */
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW                    0x0080
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW_TOP_LBUS_ERR_INT_RAW_SHIFT                0 /* top_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE                  0x0084
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE_TOP_LBUS_ERR_INT_RAW_SHIFT              0 /* top_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK                   0x0088
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_SHIFT              0
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_MASK               0x00000001 /* top_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS                 0x008c
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_SHIFT          0
#define DPU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_MASK           0x00000001 /* top_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_TOP_LBUS_ERR_INT_ADDR                       0x0090
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_RAW                    0x00c0
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_RAW_DEC_LBUS_ERR_INT_RAW_SHIFT                0 /* dec_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_FORCE                  0x00c4
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_FORCE_DEC_LBUS_ERR_INT_RAW_SHIFT              0 /* dec_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_MASK                   0x00c8
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_MASK_DEC_LBUS_ERR_INT_MASK_SHIFT              0
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_MASK_DEC_LBUS_ERR_INT_MASK_MASK               0x00000001 /* dec_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_STATUS                 0x00cc
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_STATUS_DEC_LBUS_ERR_INT_STATUS_SHIFT          0
#define DPU_SYS_TOP_DEC_LBUS_ERR_IRQ_INT_STATUS_DEC_LBUS_ERR_INT_STATUS_MASK           0x00000001 /* dec_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_DEC_LBUS_ERR_INT_ADDR                       0x00d0
#define DPU_SYS_TOP_LBUS_TIMEOUT_CTRL                           0x00e0
#define DPU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_SHIFT                         0
#define DPU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_MASK                          0x000000ff /* lbus_timeout_cycle, RW, 8 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_SHIFT                            8
#define DPU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_MASK                             0x00000100 /* lbus_timeout_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_CLR                            0x00e4
#define DPU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_TRANS_TIMEOUT_CLR_SHIFT                      0 /* lbus_trans_timeout_clr, W1P, 1 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_RD_TIMEOUT_CLR_SHIFT                         1 /* lbus_rd_timeout_clr, W1P, 1 bit */
#define DPU_SYS_TOP_LBUS_TRANS_TIMEOUT_ADDR                     0x00e8
#define DPU_SYS_TOP_LBUS_RD_TIMEOUT_ADDR                        0x00ec
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK                   0x00f0
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_SHIFT        0
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_MASK         0x00000001 /* lbus_trans_timeout_irq_mask, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_SHIFT           1
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_MASK            0x00000002 /* lbus_rd_timeout_irq_mask, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS                 0x00f4
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_SHIFT    0
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_MASK     0x00000001 /* lbus_trans_timeout_irq_status, RO, 1 bit */
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_SHIFT       1
#define DPU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_MASK        0x00000002 /* lbus_rd_timeout_irq_status, RO, 1 bit */
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN                            0x0100
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_SHIFT                            0
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_MASK                             0x00000001 /* ctl_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_SHIFT                            1
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_MASK                             0x00000002 /* int_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_LPCTRL_PCLK_AUTO_EN_SHIFT                         2
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_LPCTRL_PCLK_AUTO_EN_MASK                          0x00000004 /* lpctrl_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_OBUF_PCLK_AUTO_EN_SHIFT                           3
#define DPU_SYS_TOP_PCLK_CFG_AUTO_EN_OBUF_PCLK_AUTO_EN_MASK                            0x00000008 /* obuf_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN                            0x0104
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_SHIFT                    0
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_MASK                     0x00000001 /* ctl_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_SHIFT                    1
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_MASK                     0x00000002 /* cmd_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TC_CDCSYNC_MCLK_AUTO_EN_SHIFT                     2
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TC_CDCSYNC_MCLK_AUTO_EN_MASK                      0x00000004 /* tc_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_DD_CDCSYNC_MCLK_AUTO_EN_SHIFT                     3
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_DD_CDCSYNC_MCLK_AUTO_EN_MASK                      0x00000008 /* dd_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DSI0_CDCSYNC_MCLK_AUTO_EN_SHIFT               4
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DSI0_CDCSYNC_MCLK_AUTO_EN_MASK                0x00000010 /* tmg_dsi0_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DSI1_CDCSYNC_MCLK_AUTO_EN_SHIFT               5
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DSI1_CDCSYNC_MCLK_AUTO_EN_MASK                0x00000020 /* tmg_dsi1_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP0_CDCSYNC_MCLK_AUTO_EN_SHIFT                6
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP0_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000040 /* tmg_dp0_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP1_CDCSYNC_MCLK_AUTO_EN_SHIFT                7
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP1_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000080 /* tmg_dp1_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP2_CDCSYNC_MCLK_AUTO_EN_SHIFT                8
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP2_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000100 /* tmg_dp2_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP3_CDCSYNC_MCLK_AUTO_EN_SHIFT                9
#define DPU_SYS_TOP_MCLK_CDC_AUTO_EN_TMG_DP3_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000200 /* tmg_dp3_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN                                0x0108
#define DPU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_SHIFT                                0
#define DPU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_MASK                                 0x00000001 /* ctl_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_SHIFT                                1
#define DPU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_MASK                                 0x00000002 /* cmd_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_DD0_MCLK_AUTO_EN_SHIFT                                2
#define DPU_SYS_TOP_MCLK_AUTO_EN_DD0_MCLK_AUTO_EN_MASK                                 0x00000004 /* dd0_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_DD1_MCLK_AUTO_EN_SHIFT                                3
#define DPU_SYS_TOP_MCLK_AUTO_EN_DD1_MCLK_AUTO_EN_MASK                                 0x00000008 /* dd1_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DSI0_MCLK_AUTO_EN_SHIFT                           4
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DSI0_MCLK_AUTO_EN_MASK                            0x00000010 /* tmg_dsi0_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DSI1_MCLK_AUTO_EN_SHIFT                           5
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DSI1_MCLK_AUTO_EN_MASK                            0x00000020 /* tmg_dsi1_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP0_MCLK_AUTO_EN_SHIFT                            6
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP0_MCLK_AUTO_EN_MASK                             0x00000040 /* tmg_dp0_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP1_MCLK_AUTO_EN_SHIFT                            7
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP1_MCLK_AUTO_EN_MASK                             0x00000080 /* tmg_dp1_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP2_MCLK_AUTO_EN_SHIFT                            8
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP2_MCLK_AUTO_EN_MASK                             0x00000100 /* tmg_dp2_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP3_MCLK_AUTO_EN_SHIFT                            9
#define DPU_SYS_TOP_MCLK_AUTO_EN_TMG_DP3_MCLK_AUTO_EN_MASK                             0x00000200 /* tmg_dp3_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN                            0x0110
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_SHIFT                        0
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_MASK                         0x00000001 /* cmd_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_DD_ACLK_CFG_AUTO_EN_SHIFT                         1
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_DD_ACLK_CFG_AUTO_EN_MASK                          0x00000002 /* dd_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_TPC_ACLK_CFG_AUTO_EN_SHIFT                        2
#define DPU_SYS_TOP_ACLK_CFG_AUTO_EN_TPC_ACLK_CFG_AUTO_EN_MASK                         0x00000004 /* tpc_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN                            0x0114
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_SHIFT                    0
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_MASK                     0x00000001 /* ctl_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_SHIFT                    1
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_MASK                     0x00000002 /* cmd_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_TC_CDCSYNC_ACLK_AUTO_EN_SHIFT                     2
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_TC_CDCSYNC_ACLK_AUTO_EN_MASK                      0x00000004 /* tc_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_DD_CDCSYNC_ACLK_AUTO_EN_SHIFT                     3
#define DPU_SYS_TOP_ACLK_CDC_AUTO_EN_DD_CDCSYNC_ACLK_AUTO_EN_MASK                      0x00000008 /* dd_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN                                0x0118
#define DPU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_SHIFT                                0
#define DPU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_MASK                                 0x00000001 /* cmd_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_TC_ACLK_AUTO_EN_SHIFT                                 1
#define DPU_SYS_TOP_ACLK_AUTO_EN_TC_ACLK_AUTO_EN_MASK                                  0x00000002 /* tc_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD0_ACLK_AUTO_EN_SHIFT                                2
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD0_ACLK_AUTO_EN_MASK                                 0x00000004 /* dd0_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD1_ACLK_AUTO_EN_SHIFT                                3
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD1_ACLK_AUTO_EN_MASK                                 0x00000008 /* dd1_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_CMD_ACLK_AUTO_EN_SHIFT                             4
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_CMD_ACLK_AUTO_EN_MASK                              0x00000010 /* dd_cmd_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TOP_ACLK_AUTO_EN_SHIFT                         5
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TOP_ACLK_AUTO_EN_MASK                          0x00000020 /* dd_mmu_top_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TBU0_ACLK_AUTO_EN_SHIFT                        6
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TBU0_ACLK_AUTO_EN_MASK                         0x00000040 /* dd_mmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TBU1_ACLK_AUTO_EN_SHIFT                        7
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_MMU_TBU1_ACLK_AUTO_EN_MASK                         0x00000080 /* dd_mmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_SMMU_TBU0_ACLK_AUTO_EN_SHIFT                       8
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_SMMU_TBU0_ACLK_AUTO_EN_MASK                        0x00000100 /* dd_smmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_SMMU_TBU1_ACLK_AUTO_EN_SHIFT                       9
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_SMMU_TBU1_ACLK_AUTO_EN_MASK                        0x00000200 /* dd_smmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_AXI2TO1_ACLK_AUTO_EN_SHIFT                         10
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_AXI2TO1_ACLK_AUTO_EN_MASK                          0x00000400 /* dd_axi2to1_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_ARB_ACLK_AUTO_EN_SHIFT                             11
#define DPU_SYS_TOP_ACLK_AUTO_EN_DD_ARB_ACLK_AUTO_EN_MASK                              0x00000800 /* dd_arb_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_ACLK_AUTO_EN_TCU_ACLK_AUTO_EN_SHIFT                                12
#define DPU_SYS_TOP_ACLK_AUTO_EN_TCU_ACLK_AUTO_EN_MASK                                 0x00001000 /* tcu_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN                          0x0124
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK0_AUTO_EN_SHIFT                0
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK0_AUTO_EN_MASK                 0x00000001 /* tc_cdcsync_pixclk0_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK0_AUTO_EN_SHIFT               1
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK0_AUTO_EN_MASK                0x00000002 /* tmg_cdcsync_pixclk0_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK1_AUTO_EN_SHIFT                2
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK1_AUTO_EN_MASK                 0x00000004 /* tc_cdcsync_pixclk1_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK1_AUTO_EN_SHIFT               3
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK1_AUTO_EN_MASK                0x00000008 /* tmg_cdcsync_pixclk1_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK2_AUTO_EN_SHIFT                4
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK2_AUTO_EN_MASK                 0x00000010 /* tc_cdcsync_pixclk2_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK2_AUTO_EN_SHIFT               5
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK2_AUTO_EN_MASK                0x00000020 /* tmg_cdcsync_pixclk2_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK3_AUTO_EN_SHIFT                6
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK3_AUTO_EN_MASK                 0x00000040 /* tc_cdcsync_pixclk3_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK3_AUTO_EN_SHIFT               7
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK3_AUTO_EN_MASK                0x00000080 /* tmg_cdcsync_pixclk3_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK4_AUTO_EN_SHIFT                8
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK4_AUTO_EN_MASK                 0x00000100 /* tc_cdcsync_pixclk4_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK4_AUTO_EN_SHIFT               9
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK4_AUTO_EN_MASK                0x00000200 /* tmg_cdcsync_pixclk4_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK5_AUTO_EN_SHIFT                10
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TC_CDCSYNC_PIXCLK5_AUTO_EN_MASK                 0x00000400 /* tc_cdcsync_pixclk5_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK5_AUTO_EN_SHIFT               11
#define DPU_SYS_TOP_PIXCLK_CDC_AUTO_EN_TMG_CDCSYNC_PIXCLK5_AUTO_EN_MASK                0x00000800 /* tmg_cdcsync_pixclk5_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN                              0x0128
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK0_AUTO_EN_SHIFT                           0
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK0_AUTO_EN_MASK                            0x00000001 /* tmg_pixclk0_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK1_AUTO_EN_SHIFT                           1
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK1_AUTO_EN_MASK                            0x00000002 /* tmg_pixclk1_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK2_AUTO_EN_SHIFT                           2
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK2_AUTO_EN_MASK                            0x00000004 /* tmg_pixclk2_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK3_AUTO_EN_SHIFT                           3
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK3_AUTO_EN_MASK                            0x00000008 /* tmg_pixclk3_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK4_AUTO_EN_SHIFT                           4
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK4_AUTO_EN_MASK                            0x00000010 /* tmg_pixclk4_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK5_AUTO_EN_SHIFT                           5
#define DPU_SYS_TOP_PIXCLK_AUTO_EN_TMG_PIXCLK5_AUTO_EN_MASK                            0x00000020 /* tmg_pixclk5_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_DVFS_CDC_AUTO_EN                        0x012c
#define DPU_SYS_TOP_CLK_DVFS_CDC_AUTO_EN_TC_CDCSYNC_CLK_DVFS_AUTO_EN_SHIFT             0
#define DPU_SYS_TOP_CLK_DVFS_CDC_AUTO_EN_TC_CDCSYNC_CLK_DVFS_AUTO_EN_MASK              0x00000001 /* tc_cdcsync_clk_dvfs_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN                                   0x0130
#define DPU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_SHIFT                                0
#define DPU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_MASK                                 0x0000007f /* ip_clk_pctl_auto_en, RW, 7 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_SHIFT                                7
#define DPU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_MASK                                 0x00000080 /* ip_clk_mctl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_SHIFT                            8
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_MASK                             0x00000100 /* ip_cmd_pclk_ctl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_SHIFT                            9
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_MASK                             0x00000200 /* ip_cmd_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_SHIFT                            10
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_MASK                             0x00000400 /* ip_cmd_aclk_ctl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_SHIFT                             11
#define DPU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_MASK                              0x00000800 /* ip_cmd_aclk_ch_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_AUTO_CG_EN_SHIFT                                 12
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_AUTO_CG_EN_MASK                                  0x0003f000 /* ip_dscr_auto_cg_en, RW, 6 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_MMU_DBG_CG_EN_SHIFT                              18
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_MMU_DBG_CG_EN_MASK                               0x00040000 /* ip_dscr_mmu_dbg_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_ARB_DBG_CG_EN_SHIFT                              19
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_ARB_DBG_CG_EN_MASK                               0x00080000 /* ip_dscr_arb_dbg_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_PCLK_GT_EN_SHIFT                                 20
#define DPU_SYS_TOP_IP_CLK_EN_IP_DSCR_PCLK_GT_EN_MASK                                  0x00100000 /* ip_dscr_pclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DD_CDCSYNC_MCLK_AUTO_EN_SHIFT                         21
#define DPU_SYS_TOP_IP_CLK_EN_IP_DD_CDCSYNC_MCLK_AUTO_EN_MASK                          0x00200000 /* ip_dd_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_DD_CDCSYNC_ACLK_AUTO_EN_SHIFT                         22
#define DPU_SYS_TOP_IP_CLK_EN_IP_DD_CDCSYNC_ACLK_AUTO_EN_MASK                          0x00400000 /* ip_dd_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_IP_CLK_EN_IP_TMG_PIXCLK_CFG_AUTO_EN_SHIFT                          23
#define DPU_SYS_TOP_IP_CLK_EN_IP_TMG_PIXCLK_CFG_AUTO_EN_MASK                           0x1f800000 /* ip_tmg_pixclk_cfg_auto_en, RW, 6 bit */
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN                       0x0140
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P1H0_HARDEN_REGFILE_PCLK_AUTO_EN_SHIFT       0
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P1H0_HARDEN_REGFILE_PCLK_AUTO_EN_MASK        0x00000001 /* p1h0_harden_regfile_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P1H1_HARDEN_REGFILE_PCLK_AUTO_EN_SHIFT       1
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P1H1_HARDEN_REGFILE_PCLK_AUTO_EN_MASK        0x00000002 /* p1h1_harden_regfile_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P2_HARDEN_REGFILE_PCLK_AUTO_EN_SHIFT         2
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P2_HARDEN_REGFILE_PCLK_AUTO_EN_MASK          0x00000004 /* p2_harden_regfile_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P3_HARDEN_REGFILE_PCLK_AUTO_EN_SHIFT         3
#define DPU_SYS_TOP_PCLK_PART_CFG_AUTO_EN_P3_HARDEN_REGFILE_PCLK_AUTO_EN_MASK          0x00000008 /* p3_harden_regfile_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN                                0x0144
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_SHIFT                 0
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_MASK                  0x00000001 /* lbus_async_cmdlist_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_SHIFT                 1
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_MASK                  0x00000002 /* lbus_async_cmdlist_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TPC_PCLK_AUTO_EN_SHIFT                     2
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TPC_PCLK_AUTO_EN_MASK                      0x00000004 /* lbus_async_tpc_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TPC_ACLK_AUTO_EN_SHIFT                     3
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TPC_ACLK_AUTO_EN_MASK                      0x00000008 /* lbus_async_tpc_aclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG0_PCLK_AUTO_EN_SHIFT                    4
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG0_PCLK_AUTO_EN_MASK                     0x00000010 /* lbus_async_tmg0_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG0_CLK_PXL_AUTO_EN_SHIFT                 5
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG0_CLK_PXL_AUTO_EN_MASK                  0x00000020 /* lbus_async_tmg0_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG1_PCLK_AUTO_EN_SHIFT                    6
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG1_PCLK_AUTO_EN_MASK                     0x00000040 /* lbus_async_tmg1_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG1_CLK_PXL_AUTO_EN_SHIFT                 7
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG1_CLK_PXL_AUTO_EN_MASK                  0x00000080 /* lbus_async_tmg1_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG2_PCLK_AUTO_EN_SHIFT                    8
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG2_PCLK_AUTO_EN_MASK                     0x00000100 /* lbus_async_tmg2_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG2_CLK_PXL_AUTO_EN_SHIFT                 9
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG2_CLK_PXL_AUTO_EN_MASK                  0x00000200 /* lbus_async_tmg2_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG3_PCLK_AUTO_EN_SHIFT                    10
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG3_PCLK_AUTO_EN_MASK                     0x00000400 /* lbus_async_tmg3_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG3_CLK_PXL_AUTO_EN_SHIFT                 11
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG3_CLK_PXL_AUTO_EN_MASK                  0x00000800 /* lbus_async_tmg3_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG4_PCLK_AUTO_EN_SHIFT                    12
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG4_PCLK_AUTO_EN_MASK                     0x00001000 /* lbus_async_tmg4_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG4_CLK_PXL_AUTO_EN_SHIFT                 13
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG4_CLK_PXL_AUTO_EN_MASK                  0x00002000 /* lbus_async_tmg4_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG5_PCLK_AUTO_EN_SHIFT                    14
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG5_PCLK_AUTO_EN_MASK                     0x00004000 /* lbus_async_tmg5_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG5_CLK_PXL_AUTO_EN_SHIFT                 15
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_TMG5_CLK_PXL_AUTO_EN_MASK                  0x00008000 /* lbus_async_tmg5_clk_pxl_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_BIST_PCLK_AUTO_EN_SHIFT                      16
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_BIST_PCLK_AUTO_EN_MASK                       0x00010000 /* lbus2apb_bist_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_NOC_PCLK_AUTO_EN_SHIFT                       17
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_NOC_PCLK_AUTO_EN_MASK                        0x00020000 /* lbus2apb_noc_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_UB_PCLK_AUTO_EN_SHIFT                        18
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_UB_PCLK_AUTO_EN_MASK                         0x00040000 /* lbus2apb_ub_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_DSI0_PCLK_AUTO_EN_SHIFT                      19
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_DSI0_PCLK_AUTO_EN_MASK                       0x00080000 /* lbus2apb_dsi0_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_DSI1_PCLK_AUTO_EN_SHIFT                      20
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_DSI1_PCLK_AUTO_EN_MASK                       0x00100000 /* lbus2apb_dsi1_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_SMMU_PCLK_AUTO_EN_SHIFT                      21
#define DPU_SYS_TOP_LBUS_AUTO_EN_LBUS2APB_SMMU_PCLK_AUTO_EN_MASK                       0x00200000 /* lbus2apb_smmu_pclk_auto_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN                                   0x0150
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_MCLK_GT_EN_SHIFT                          0
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_MCLK_GT_EN_MASK                           0x00000001 /* dpu_p0_cdcsync_mclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_ACLK_GT_EN_SHIFT                          1
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_ACLK_GT_EN_MASK                           0x00000002 /* dpu_p0_cdcsync_aclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK0_GT_EN_SHIFT                       2
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK0_GT_EN_MASK                        0x00000004 /* dpu_p0_cdcsync_pixclk0_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK1_GT_EN_SHIFT                       3
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK1_GT_EN_MASK                        0x00000008 /* dpu_p0_cdcsync_pixclk1_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK2_GT_EN_SHIFT                       4
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK2_GT_EN_MASK                        0x00000010 /* dpu_p0_cdcsync_pixclk2_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK3_GT_EN_SHIFT                       5
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK3_GT_EN_MASK                        0x00000020 /* dpu_p0_cdcsync_pixclk3_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK4_GT_EN_SHIFT                       6
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK4_GT_EN_MASK                        0x00000040 /* dpu_p0_cdcsync_pixclk4_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK5_GT_EN_SHIFT                       7
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_CDCSYNC_PIXCLK5_GT_EN_MASK                        0x00000080 /* dpu_p0_cdcsync_pixclk5_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK0_CFG_GT_EN_SHIFT                           8
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK0_CFG_GT_EN_MASK                            0x00000100 /* dpu_p0_pixclk0_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK1_CFG_GT_EN_SHIFT                           9
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK1_CFG_GT_EN_MASK                            0x00000200 /* dpu_p0_pixclk1_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK2_CFG_GT_EN_SHIFT                           10
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK2_CFG_GT_EN_MASK                            0x00000400 /* dpu_p0_pixclk2_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK3_CFG_GT_EN_SHIFT                           11
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK3_CFG_GT_EN_MASK                            0x00000800 /* dpu_p0_pixclk3_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK4_CFG_GT_EN_SHIFT                           12
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK4_CFG_GT_EN_MASK                            0x00001000 /* dpu_p0_pixclk4_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK5_CFG_GT_EN_SHIFT                           13
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P0_PIXCLK5_CFG_GT_EN_MASK                            0x00002000 /* dpu_p0_pixclk5_cfg_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_CDCSYNC_MCLK_GT_EN_SHIFT                        16
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_CDCSYNC_MCLK_GT_EN_MASK                         0x00010000 /* dpu_p1h0_cdcsync_mclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_CDCSYNC_ACLK_GT_EN_SHIFT                        17
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_CDCSYNC_ACLK_GT_EN_MASK                         0x00020000 /* dpu_p1h0_cdcsync_aclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_MIXCLK_GT_EN_SHIFT                              18
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H0_MIXCLK_GT_EN_MASK                               0x00040000 /* dpu_p1h0_mixclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_CDCSYNC_MCLK_GT_EN_SHIFT                        20
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_CDCSYNC_MCLK_GT_EN_MASK                         0x00100000 /* dpu_p1h1_cdcsync_mclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_CDCSYNC_ACLK_GT_EN_SHIFT                        21
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_CDCSYNC_ACLK_GT_EN_MASK                         0x00200000 /* dpu_p1h1_cdcsync_aclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_MIXCLK_GT_EN_SHIFT                              22
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P1H1_MIXCLK_GT_EN_MASK                               0x00400000 /* dpu_p1h1_mixclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_CDCSYNC_MCLK_GT_EN_SHIFT                          24
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_CDCSYNC_MCLK_GT_EN_MASK                           0x01000000 /* dpu_p2_cdcsync_mclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_CDCSYNC_ACLK_GT_EN_SHIFT                          25
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_CDCSYNC_ACLK_GT_EN_MASK                           0x02000000 /* dpu_p2_cdcsync_aclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_MIXCLK_GT_EN_SHIFT                                26
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P2_MIXCLK_GT_EN_MASK                                 0x04000000 /* dpu_p2_mixclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P3_CDCSYNC_MCLK_GT_EN_SHIFT                          28
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P3_CDCSYNC_MCLK_GT_EN_MASK                           0x10000000 /* dpu_p3_cdcsync_mclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P3_MIXCLK_GT_EN_SHIFT                                30
#define DPU_SYS_TOP_CLK_GT_EN_DPU_P3_MIXCLK_GT_EN_MASK                                 0x40000000 /* dpu_p3_mixclk_gt_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS                               0x0158
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_MCLK_GT_BYPASS_SHIFT                  0
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_MCLK_GT_BYPASS_MASK                   0x00000001 /* dpu_p0_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_ACLK_GT_BYPASS_SHIFT                  1
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_ACLK_GT_BYPASS_MASK                   0x00000002 /* dpu_p0_cdcsync_aclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK0_GT_BYPASS_SHIFT               2
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK0_GT_BYPASS_MASK                0x00000004 /* dpu_p0_cdcsync_pixclk0_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK1_GT_BYPASS_SHIFT               3
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK1_GT_BYPASS_MASK                0x00000008 /* dpu_p0_cdcsync_pixclk1_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK2_GT_BYPASS_SHIFT               4
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK2_GT_BYPASS_MASK                0x00000010 /* dpu_p0_cdcsync_pixclk2_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK3_GT_BYPASS_SHIFT               5
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK3_GT_BYPASS_MASK                0x00000020 /* dpu_p0_cdcsync_pixclk3_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK4_GT_BYPASS_SHIFT               6
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK4_GT_BYPASS_MASK                0x00000040 /* dpu_p0_cdcsync_pixclk4_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK5_GT_BYPASS_SHIFT               7
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_CDCSYNC_PIXCLK5_GT_BYPASS_MASK                0x00000080 /* dpu_p0_cdcsync_pixclk5_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK0_CFG_GT_BYPASS_SHIFT                   8
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK0_CFG_GT_BYPASS_MASK                    0x00000100 /* dpu_p0_pixclk0_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK1_CFG_GT_BYPASS_SHIFT                   9
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK1_CFG_GT_BYPASS_MASK                    0x00000200 /* dpu_p0_pixclk1_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK2_CFG_GT_BYPASS_SHIFT                   10
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK2_CFG_GT_BYPASS_MASK                    0x00000400 /* dpu_p0_pixclk2_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK3_CFG_GT_BYPASS_SHIFT                   11
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK3_CFG_GT_BYPASS_MASK                    0x00000800 /* dpu_p0_pixclk3_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK4_CFG_GT_BYPASS_SHIFT                   12
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK4_CFG_GT_BYPASS_MASK                    0x00001000 /* dpu_p0_pixclk4_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK5_CFG_GT_BYPASS_SHIFT                   13
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P0_PIXCLK5_CFG_GT_BYPASS_MASK                    0x00002000 /* dpu_p0_pixclk5_cfg_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_CDCSYNC_MCLK_GT_BYPASS_SHIFT                16
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_CDCSYNC_MCLK_GT_BYPASS_MASK                 0x00010000 /* dpu_p1h0_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_CDCSYNC_ACLK_GT_BYPASS_SHIFT                17
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_CDCSYNC_ACLK_GT_BYPASS_MASK                 0x00020000 /* dpu_p1h0_cdcsync_aclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_MIXCLK_GT_BYPASS_SHIFT                      18
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H0_MIXCLK_GT_BYPASS_MASK                       0x00040000 /* dpu_p1h0_mixclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_CDCSYNC_MCLK_GT_BYPASS_SHIFT                20
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_CDCSYNC_MCLK_GT_BYPASS_MASK                 0x00100000 /* dpu_p1h1_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_CDCSYNC_ACLK_GT_BYPASS_SHIFT                21
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_CDCSYNC_ACLK_GT_BYPASS_MASK                 0x00200000 /* dpu_p1h1_cdcsync_aclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_MIXCLK_GT_BYPASS_SHIFT                      22
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P1H1_MIXCLK_GT_BYPASS_MASK                       0x00400000 /* dpu_p1h1_mixclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_CDCSYNC_MCLK_GT_BYPASS_SHIFT                  24
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_CDCSYNC_MCLK_GT_BYPASS_MASK                   0x01000000 /* dpu_p2_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_CDCSYNC_ACLK_GT_BYPASS_SHIFT                  25
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_CDCSYNC_ACLK_GT_BYPASS_MASK                   0x02000000 /* dpu_p2_cdcsync_aclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_MIXCLK_GT_BYPASS_SHIFT                        26
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P2_MIXCLK_GT_BYPASS_MASK                         0x04000000 /* dpu_p2_mixclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P3_CDCSYNC_MCLK_GT_BYPASS_SHIFT                  28
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P3_CDCSYNC_MCLK_GT_BYPASS_MASK                   0x10000000 /* dpu_p3_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P3_MIXCLK_GT_BYPASS_SHIFT                        30
#define DPU_SYS_TOP_CLK_GT_BYPASS_DPU_P3_MIXCLK_GT_BYPASS_MASK                         0x40000000 /* dpu_p3_mixclk_gt_bypass, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN                                0x0160
#define DPU_SYS_TOP_P0_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_SHIFT                          0
#define DPU_SYS_TOP_P0_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_MASK                           0x00000001 /* ctl_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_SHIFT                          1
#define DPU_SYS_TOP_P0_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_MASK                           0x00000002 /* cmd_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_MCLK_CG_EN_SHIFT                           2
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_MCLK_CG_EN_MASK                            0x00000004 /* tc_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_DD_CDCSYNC_MCLK_CG_EN_SHIFT                           3
#define DPU_SYS_TOP_P0_CLK_CG_EN_DD_CDCSYNC_MCLK_CG_EN_MASK                            0x00000008 /* dd_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DSI0_CDCSYNC_MCLK_CG_EN_SHIFT                     4
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DSI0_CDCSYNC_MCLK_CG_EN_MASK                      0x00000010 /* tmg_dsi0_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DSI1_CDCSYNC_MCLK_CG_EN_SHIFT                     5
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DSI1_CDCSYNC_MCLK_CG_EN_MASK                      0x00000020 /* tmg_dsi1_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP0_CDCSYNC_MCLK_CG_EN_SHIFT                      6
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP0_CDCSYNC_MCLK_CG_EN_MASK                       0x00000040 /* tmg_dp0_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP1_CDCSYNC_MCLK_CG_EN_SHIFT                      7
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP1_CDCSYNC_MCLK_CG_EN_MASK                       0x00000080 /* tmg_dp1_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP2_CDCSYNC_MCLK_CG_EN_SHIFT                      8
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP2_CDCSYNC_MCLK_CG_EN_MASK                       0x00000100 /* tmg_dp2_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP3_CDCSYNC_MCLK_CG_EN_SHIFT                      9
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_DP3_CDCSYNC_MCLK_CG_EN_MASK                       0x00000200 /* tmg_dp3_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_MCLK_CG_EN_SHIFT                                   10
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_MCLK_CG_EN_MASK                                    0x00000400 /* tc_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_SHIFT                          11
#define DPU_SYS_TOP_P0_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_MASK                           0x00000800 /* ctl_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_SHIFT                          12
#define DPU_SYS_TOP_P0_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_MASK                           0x00001000 /* cmd_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_ACLK_CG_EN_SHIFT                           13
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_ACLK_CG_EN_MASK                            0x00002000 /* tc_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_DD_CDCSYNC_ACLK_CG_EN_SHIFT                           14
#define DPU_SYS_TOP_P0_CLK_CG_EN_DD_CDCSYNC_ACLK_CG_EN_MASK                            0x00004000 /* dd_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_ACLK_CG_EN_SHIFT                                   15
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_ACLK_CG_EN_MASK                                    0x00008000 /* tc_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK0_CG_EN_SHIFT                        16
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK0_CG_EN_MASK                         0x00010000 /* tc_cdcsync_pixclk0_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK0_CG_EN_SHIFT                       17
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK0_CG_EN_MASK                        0x00020000 /* tmg_cdcsync_pixclk0_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK1_CG_EN_SHIFT                        18
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK1_CG_EN_MASK                         0x00040000 /* tc_cdcsync_pixclk1_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK1_CG_EN_SHIFT                       19
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK1_CG_EN_MASK                        0x00080000 /* tmg_cdcsync_pixclk1_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK2_CG_EN_SHIFT                        20
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK2_CG_EN_MASK                         0x00100000 /* tc_cdcsync_pixclk2_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK2_CG_EN_SHIFT                       21
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK2_CG_EN_MASK                        0x00200000 /* tmg_cdcsync_pixclk2_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK3_CG_EN_SHIFT                        22
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK3_CG_EN_MASK                         0x00400000 /* tc_cdcsync_pixclk3_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK3_CG_EN_SHIFT                       23
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK3_CG_EN_MASK                        0x00800000 /* tmg_cdcsync_pixclk3_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK4_CG_EN_SHIFT                        24
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK4_CG_EN_MASK                         0x01000000 /* tc_cdcsync_pixclk4_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK4_CG_EN_SHIFT                       25
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK4_CG_EN_MASK                        0x02000000 /* tmg_cdcsync_pixclk4_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK5_CG_EN_SHIFT                        26
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_PIXCLK5_CG_EN_MASK                         0x04000000 /* tc_cdcsync_pixclk5_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK5_CG_EN_SHIFT                       27
#define DPU_SYS_TOP_P0_CLK_CG_EN_TMG_CDCSYNC_PIXCLK5_CG_EN_MASK                        0x08000000 /* tmg_cdcsync_pixclk5_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_CLK_DVFS_CG_EN_SHIFT                       28
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_CDCSYNC_CLK_DVFS_CG_EN_MASK                        0x10000000 /* tc_cdcsync_clk_dvfs_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_PCLK_CG_EN_SHIFT                                   29
#define DPU_SYS_TOP_P0_CLK_CG_EN_TC_PCLK_CG_EN_MASK                                    0x20000000 /* tc_pclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_P0_CLK_CG_EN_BIST_ACLK_CG_EN_SHIFT                                 30
#define DPU_SYS_TOP_P0_CLK_CG_EN_BIST_ACLK_CG_EN_MASK                                  0x40000000 /* bist_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN                              0x0164
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_RDMA_CDCSYNC_MCLK_CG_EN_SHIFT                  0
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_RDMA_CDCSYNC_MCLK_CG_EN_MASK                   0x00000001 /* p1h0_rdma_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_RDMA_CDCSYNC_ACLK_CG_EN_SHIFT                  1
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_RDMA_CDCSYNC_ACLK_CG_EN_MASK                   0x00000002 /* p1h0_rdma_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_TC_MCLK_CG_EN_SHIFT                            2
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_TC_MCLK_CG_EN_MASK                             0x00000004 /* p1h0_tc_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_TC_ACLK_CG_EN_SHIFT                            3
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H0_TC_ACLK_CG_EN_MASK                             0x00000008 /* p1h0_tc_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_WDMA_CDCSYNC_MCLK_CG_EN_SHIFT                  8
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_WDMA_CDCSYNC_MCLK_CG_EN_MASK                   0x00000100 /* p1h1_wdma_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_WDMA_CDCSYNC_ACLK_CG_EN_SHIFT                  9
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_WDMA_CDCSYNC_ACLK_CG_EN_MASK                   0x00000200 /* p1h1_wdma_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_TC_MCLK_CG_EN_SHIFT                            10
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_TC_MCLK_CG_EN_MASK                             0x00000400 /* p1h1_tc_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_TC_ACLK_CG_EN_SHIFT                            11
#define DPU_SYS_TOP_PART_CLK_CG_EN_P1H1_TC_ACLK_CG_EN_MASK                             0x00000800 /* p1h1_tc_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_DSC0_PCLK_CG_EN_SHIFT                               12
#define DPU_SYS_TOP_PART_CLK_CG_EN_DSC0_PCLK_CG_EN_MASK                                0x00001000 /* dsc0_pclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_RDMA_CDCSYNC_MCLK_CG_EN_SHIFT                    16
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_RDMA_CDCSYNC_MCLK_CG_EN_MASK                     0x00010000 /* p2_rdma_cdcsync_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_RDMA_CDCSYNC_ACLK_CG_EN_SHIFT                    17
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_RDMA_CDCSYNC_ACLK_CG_EN_MASK                     0x00020000 /* p2_rdma_cdcsync_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_TC_MCLK_CG_EN_SHIFT                              18
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_TC_MCLK_CG_EN_MASK                               0x00040000 /* p2_tc_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_TC_ACLK_CG_EN_SHIFT                              19
#define DPU_SYS_TOP_PART_CLK_CG_EN_P2_TC_ACLK_CG_EN_MASK                               0x00080000 /* p2_tc_aclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_P3_TC_MCLK_CG_EN_SHIFT                              26
#define DPU_SYS_TOP_PART_CLK_CG_EN_P3_TC_MCLK_CG_EN_MASK                               0x04000000 /* p3_tc_mclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_PART_CLK_CG_EN_DSC1_PCLK_CG_EN_SHIFT                               28
#define DPU_SYS_TOP_PART_CLK_CG_EN_DSC1_PCLK_CG_EN_MASK                                0x10000000 /* dsc1_pclk_cg_en, RW, 1 bit */
#define DPU_SYS_TOP_CLK_CG_ST                                   0x0170
#define DPU_SYS_TOP_CLK_CG_ST_BIST_CLK_CG_ST_SHIFT                                     0
#define DPU_SYS_TOP_CLK_CG_ST_BIST_CLK_CG_ST_MASK                                      0x00000001 /* bist_clk_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_CLK_CG_ST_TC_CLK_CG_ST_SHIFT                                       1
#define DPU_SYS_TOP_CLK_CG_ST_TC_CLK_CG_ST_MASK                                        0x00000002 /* tc_clk_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_CLK_CG_ST_DPU_BIST_SPIDEN_ST_SHIFT                                 4
#define DPU_SYS_TOP_CLK_CG_ST_DPU_BIST_SPIDEN_ST_MASK                                  0x00000010 /* dpu_bist_spiden_st, RO, 1 bit */
#define DPU_SYS_TOP_CLK_CG_ST_DPU_TC_SPNIDEN_ST_SHIFT                                  5
#define DPU_SYS_TOP_CLK_CG_ST_DPU_TC_SPNIDEN_ST_MASK                                   0x00000020 /* dpu_tc_spniden_st, RO, 1 bit */
#define DPU_SYS_TOP_CLK_CG_ST_DPU_TPG_SPIDEN_ST_SHIFT                                  6
#define DPU_SYS_TOP_CLK_CG_ST_DPU_TPG_SPIDEN_ST_MASK                                   0x00000040 /* dpu_tpg_spiden_st, RO, 1 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME0                            0x0180
#define DPU_SYS_TOP_P0_ACT_EXT_TIME0_P0_ACT_EXT_TIME_MCLK_SHIFT                        10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME0_P0_ACT_EXT_TIME_MCLK_MASK                         0x000ffc00 /* p0_act_ext_time_mclk, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME1                            0x0184
#define DPU_SYS_TOP_P0_ACT_EXT_TIME1_P0_ACT_EXT_TIME_ACLK_CFG_SHIFT                    0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME1_P0_ACT_EXT_TIME_ACLK_CFG_MASK                     0x000003ff /* p0_act_ext_time_aclk_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME1_P0_ACT_EXT_TIME_ACLK_SHIFT                        10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME1_P0_ACT_EXT_TIME_ACLK_MASK                         0x000ffc00 /* p0_act_ext_time_aclk, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME2                            0x0188
#define DPU_SYS_TOP_P0_ACT_EXT_TIME2_P0_ACT_EXT_TIME_PIXCLK0_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME2_P0_ACT_EXT_TIME_PIXCLK0_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk0_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME2_P0_ACT_EXT_TIME_PIXCLK0_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME2_P0_ACT_EXT_TIME_PIXCLK0_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk0, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME3                            0x018c
#define DPU_SYS_TOP_P0_ACT_EXT_TIME3_P0_ACT_EXT_TIME_PIXCLK1_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME3_P0_ACT_EXT_TIME_PIXCLK1_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk1_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME3_P0_ACT_EXT_TIME_PIXCLK1_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME3_P0_ACT_EXT_TIME_PIXCLK1_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk1, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME4                            0x0190
#define DPU_SYS_TOP_P0_ACT_EXT_TIME4_P0_ACT_EXT_TIME_PIXCLK2_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME4_P0_ACT_EXT_TIME_PIXCLK2_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk2_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME4_P0_ACT_EXT_TIME_PIXCLK2_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME4_P0_ACT_EXT_TIME_PIXCLK2_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk2, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME5                            0x0194
#define DPU_SYS_TOP_P0_ACT_EXT_TIME5_P0_ACT_EXT_TIME_PIXCLK3_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME5_P0_ACT_EXT_TIME_PIXCLK3_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk3_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME5_P0_ACT_EXT_TIME_PIXCLK3_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME5_P0_ACT_EXT_TIME_PIXCLK3_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk3, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME6                            0x0198
#define DPU_SYS_TOP_P0_ACT_EXT_TIME6_P0_ACT_EXT_TIME_PIXCLK4_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME6_P0_ACT_EXT_TIME_PIXCLK4_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk4_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME6_P0_ACT_EXT_TIME_PIXCLK4_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME6_P0_ACT_EXT_TIME_PIXCLK4_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk4, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME7                            0x019c
#define DPU_SYS_TOP_P0_ACT_EXT_TIME7_P0_ACT_EXT_TIME_PIXCLK5_CFG_SHIFT                 0
#define DPU_SYS_TOP_P0_ACT_EXT_TIME7_P0_ACT_EXT_TIME_PIXCLK5_CFG_MASK                  0x000003ff /* p0_act_ext_time_pixclk5_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P0_ACT_EXT_TIME7_P0_ACT_EXT_TIME_PIXCLK5_SHIFT                     10
#define DPU_SYS_TOP_P0_ACT_EXT_TIME7_P0_ACT_EXT_TIME_PIXCLK5_MASK                      0x000ffc00 /* p0_act_ext_time_pixclk5, RW, 10 bit */
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0                          0x01a0
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_PCLK_SHIFT                    0
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_PCLK_MASK                     0x000003ff /* p1h0_act_ext_time_pclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_MCLK_SHIFT                    10
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_MCLK_MASK                     0x000ffc00 /* p1h0_act_ext_time_mclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_MIXCLK_SHIFT                  20
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME0_P1H0_ACT_EXT_TIME_MIXCLK_MASK                   0x3ff00000 /* p1h0_act_ext_time_mixclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME1                          0x01a4
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME1_P1H0_ACT_EXT_TIME_ACLK_CFG_SHIFT                0
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME1_P1H0_ACT_EXT_TIME_ACLK_CFG_MASK                 0x000003ff /* p1h0_act_ext_time_aclk_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME1_P1H0_ACT_EXT_TIME_ACLK_SHIFT                    10
#define DPU_SYS_TOP_P1H0_ACT_EXT_TIME1_P1H0_ACT_EXT_TIME_ACLK_MASK                     0x000ffc00 /* p1h0_act_ext_time_aclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME0                          0x01a8
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME0_P1H1_ACT_EXT_TIME_PCLK_SHIFT                    0
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME0_P1H1_ACT_EXT_TIME_PCLK_MASK                     0x000003ff /* p1h1_act_ext_time_pclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME0_P1H1_ACT_EXT_TIME_MCLK_SHIFT                    10
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME0_P1H1_ACT_EXT_TIME_MCLK_MASK                     0x000ffc00 /* p1h1_act_ext_time_mclk, RW, 10 bit */
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME1                          0x01ac
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME1_P1H1_ACT_EXT_TIME_ACLK_CFG_SHIFT                0
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME1_P1H1_ACT_EXT_TIME_ACLK_CFG_MASK                 0x000003ff /* p1h1_act_ext_time_aclk_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME1_P1H1_ACT_EXT_TIME_ACLK_SHIFT                    10
#define DPU_SYS_TOP_P1H1_ACT_EXT_TIME1_P1H1_ACT_EXT_TIME_ACLK_MASK                     0x000ffc00 /* p1h1_act_ext_time_aclk, RW, 10 bit */
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0                            0x01b0
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_PCLK_SHIFT                        0
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_PCLK_MASK                         0x000003ff /* p2_act_ext_time_pclk, RW, 10 bit */
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_MCLK_SHIFT                        10
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_MCLK_MASK                         0x000ffc00 /* p2_act_ext_time_mclk, RW, 10 bit */
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_MIXCLK_SHIFT                      20
#define DPU_SYS_TOP_P2_ACT_EXT_TIME0_P2_ACT_EXT_TIME_MIXCLK_MASK                       0x3ff00000 /* p2_act_ext_time_mixclk, RW, 10 bit */
#define DPU_SYS_TOP_P2_ACT_EXT_TIME1                            0x01b4
#define DPU_SYS_TOP_P2_ACT_EXT_TIME1_P2_ACT_EXT_TIME_ACLK_CFG_SHIFT                    0
#define DPU_SYS_TOP_P2_ACT_EXT_TIME1_P2_ACT_EXT_TIME_ACLK_CFG_MASK                     0x000003ff /* p2_act_ext_time_aclk_cfg, RW, 10 bit */
#define DPU_SYS_TOP_P2_ACT_EXT_TIME1_P2_ACT_EXT_TIME_ACLK_SHIFT                        10
#define DPU_SYS_TOP_P2_ACT_EXT_TIME1_P2_ACT_EXT_TIME_ACLK_MASK                         0x000ffc00 /* p2_act_ext_time_aclk, RW, 10 bit */
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0                            0x01b8
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_PCLK_SHIFT                        0
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_PCLK_MASK                         0x000003ff /* p3_act_ext_time_pclk, RW, 10 bit */
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_MCLK_SHIFT                        10
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_MCLK_MASK                         0x000ffc00 /* p3_act_ext_time_mclk, RW, 10 bit */
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_MIXCLK_SHIFT                      20
#define DPU_SYS_TOP_P3_ACT_EXT_TIME0_P3_ACT_EXT_TIME_MIXCLK_MASK                       0x3ff00000 /* p3_act_ext_time_mixclk, RW, 10 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL                        0x0200
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QACTIVE_CG_THRESH_SHIFT           0
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QACTIVE_CG_THRESH_MASK            0x0000ffff /* sc_smmu_tcu_qactive_cg_thresh, RW, 16 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QREQN_CG_SET_SHIFT                16
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QREQN_CG_SET_MASK                 0x00010000 /* sc_smmu_tcu_qreqn_cg_set, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QCH_CG_CTRL_EN_SHIFT              17
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_CTRL_SC_SMMU_TCU_QCH_CG_CTRL_EN_MASK               0x00020000 /* sc_smmu_tcu_qch_cg_ctrl_en, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE                       0x0204
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_NXT_SHIFT           0
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_NXT_MASK            0x00000003 /* sc_smmu_tcu_qch_cg_state_nxt, RO, 2 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_SHIFT               2
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCH_CG_STATE_MASK                0x0000000c /* sc_smmu_tcu_qch_cg_state, RO, 2 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCTRL_CLKEN_ST_SHIFT             4
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QCTRL_CLKEN_ST_MASK              0x00000010 /* sc_smmu_tcu_qctrl_clken_st, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACTIVE_CG_ST_SHIFT              5
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACTIVE_CG_ST_MASK               0x00000020 /* sc_smmu_tcu_qactive_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QDENY_CG_ST_SHIFT                6
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QDENY_CG_ST_MASK                 0x00000040 /* sc_smmu_tcu_qdeny_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACCEPTN_CG_ST_SHIFT             7
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QACCEPTN_CG_ST_MASK              0x00000080 /* sc_smmu_tcu_qacceptn_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QREQN_CG_ST_SHIFT                8
#define DPU_SYS_TOP_SMMU_TCU_QCH_CG_STATE_SC_SMMU_TCU_QREQN_CG_ST_MASK                 0x00000100 /* sc_smmu_tcu_qreqn_cg_st, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_CTRL                        0x0208
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_CTRL_SC_SMMU_TCU_QREQN_PD_SHIFT                    0
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_CTRL_SC_SMMU_TCU_QREQN_PD_MASK                     0x00000001 /* sc_smmu_tcu_qreqn_pd, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE                       0x020c
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACTIVE_PD_SHIFT                 0
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACTIVE_PD_MASK                  0x00000001 /* sc_smmu_tcu_qactive_pd, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QDENY_PD_SHIFT                   1
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QDENY_PD_MASK                    0x00000002 /* sc_smmu_tcu_qdeny_pd, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACCEPTN_PD_SHIFT                2
#define DPU_SYS_TOP_SMMU_TCU_QCH_PD_STATE_SC_SMMU_TCU_QACCEPTN_PD_MASK                 0x00000004 /* sc_smmu_tcu_qacceptn_pd, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_REQ                       0x0210
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_REQ_SC_SMMU_TCU_PMUSNAPSHOT_REQ_SHIFT            0
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_REQ_SC_SMMU_TCU_PMUSNAPSHOT_REQ_MASK             0x00000001 /* sc_smmu_tcu_pmusnapshot_req, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_ACK                       0x0214
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_ACK_SC_SMMU_TCU_PMUSNAPSHOT_ACK_SHIFT            0
#define DPU_SYS_TOP_SMMU_TCU_PMU_SNAP_ACK_SC_SMMU_TCU_PMUSNAPSHOT_ACK_MASK             0x00000001 /* sc_smmu_tcu_pmusnapshot_ack, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_PARTID                             0x0218
#define DPU_SYS_TOP_SMMU_TCU_PARTID_SC_SMMU_TCU_PARTID_SHIFT                           0
#define DPU_SYS_TOP_SMMU_TCU_PARTID_SC_SMMU_TCU_PARTID_MASK                            0x0000000f /* sc_smmu_tcu_partid, RW, 4 bit */
#define DPU_SYS_TOP_SMMU_TCU_S_TIEOFF_CFG                       0x021c
#define DPU_SYS_TOP_SMMU_TCU_S_TIEOFF_CFG_SC_SMMU_TCU_SEC_OVERRIDE_SHIFT               0
#define DPU_SYS_TOP_SMMU_TCU_S_TIEOFF_CFG_SC_SMMU_TCU_SEC_OVERRIDE_MASK                0x00000001 /* sc_smmu_tcu_sec_override, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_TCU_IDLE_FLAG                          0x0220
#define DPU_SYS_TOP_SMMU_TCU_IDLE_FLAG_IDLE_FLAG_SMMU_TCU_SHIFT                        0
#define DPU_SYS_TOP_SMMU_TCU_IDLE_FLAG_IDLE_FLAG_SMMU_TCU_MASK                         0x00000001 /* idle_flag_smmu_tcu, RO, 1 bit */
#define DPU_SYS_TOP_DMMU_REG_SECU_CFG                           0x0230
#define DPU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_SHIFT                           0
#define DPU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_MASK                            0x00000001 /* top_dmmu_secu_en, RW, 1 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW                         0x0240
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_0_SHIFT                        0
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_0_MASK                         0x0000000f /* qos_remap_table_0, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_1_SHIFT                        4
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_1_MASK                         0x000000f0 /* qos_remap_table_1, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_2_SHIFT                        8
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_2_MASK                         0x00000f00 /* qos_remap_table_2, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_3_SHIFT                        12
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_3_MASK                         0x0000f000 /* qos_remap_table_3, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_4_SHIFT                        16
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_4_MASK                         0x000f0000 /* qos_remap_table_4, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_5_SHIFT                        20
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_5_MASK                         0x00f00000 /* qos_remap_table_5, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_6_SHIFT                        24
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_6_MASK                         0x0f000000 /* qos_remap_table_6, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_7_SHIFT                        28
#define DPU_SYS_TOP_QOS_REMAP_TABLE_LOW_QOS_REMAP_TABLE_7_MASK                         0xf0000000 /* qos_remap_table_7, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH                        0x0244
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_8_SHIFT                       0
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_8_MASK                        0x0000000f /* qos_remap_table_8, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_9_SHIFT                       4
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_9_MASK                        0x000000f0 /* qos_remap_table_9, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_10_SHIFT                      8
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_10_MASK                       0x00000f00 /* qos_remap_table_10, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_11_SHIFT                      12
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_11_MASK                       0x0000f000 /* qos_remap_table_11, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_12_SHIFT                      16
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_12_MASK                       0x000f0000 /* qos_remap_table_12, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_13_SHIFT                      20
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_13_MASK                       0x00f00000 /* qos_remap_table_13, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_14_SHIFT                      24
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_14_MASK                       0x0f000000 /* qos_remap_table_14, RW, 4 bit */
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_15_SHIFT                      28
#define DPU_SYS_TOP_QOS_REMAP_TABLE_HIGH_QOS_REMAP_TABLE_15_MASK                       0xf0000000 /* qos_remap_table_15, RW, 4 bit */
#define DPU_SYS_TOP_TCU_BIST_SEL                                0x0250
#define DPU_SYS_TOP_TCU_BIST_SEL_TCUBIST_AXI_STATIC_2TO1_SEL_SHIFT                     0
#define DPU_SYS_TOP_TCU_BIST_SEL_TCUBIST_AXI_STATIC_2TO1_SEL_MASK                      0x00000001 /* tcubist_axi_static_2to1_sel, RW, 1 bit */
#define DPU_SYS_TOP_UB_CHECKBIT                                 0x0260
#define DPU_SYS_TOP_UB_CHECKBIT_UB_CHECKBIT_SHIFT                                      0
#define DPU_SYS_TOP_UB_CHECKBIT_UB_CHECKBIT_MASK                                       0x0000ffff /* ub_checkbit, RW, 16 bit */
#define DPU_SYS_TOP_MEM_LP_EXIT_NUM                             0x0270
#define DPU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_SHIFT                                  0
#define DPU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_MASK                                   0x000000ff /* sd_exit_num, RW, 8 bit */
#define DPU_SYS_TOP_MEM_LP_EXIT_NUM_DS_EXIT_NUM_SHIFT                                  8
#define DPU_SYS_TOP_MEM_LP_EXIT_NUM_DS_EXIT_NUM_MASK                                   0x0000ff00 /* ds_exit_num, RW, 8 bit */
#define DPU_SYS_TOP_PART_TP_SEL_P0                              0x0300
#define DPU_SYS_TOP_PART_TP_SEL_P0_PART_TP_SEL_SHIFT                                   0
#define DPU_SYS_TOP_PART_TP_SEL_P0_PART_TP_SEL_MASK                                    0x000000ff /* part_tp_sel, RW, 8 bit */
#define DPU_SYS_TOP_PART_TC_SEL01_P0                            0x0304
#define DPU_SYS_TOP_PART_TC_SEL01_P0_PART_TC_SEL_0_SHIFT                               0
#define DPU_SYS_TOP_PART_TC_SEL01_P0_PART_TC_SEL_0_MASK                                0x0000ffff /* part_tc_sel_0, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL01_P0_PART_TC_SEL_1_SHIFT                               16
#define DPU_SYS_TOP_PART_TC_SEL01_P0_PART_TC_SEL_1_MASK                                0xffff0000 /* part_tc_sel_1, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL23_P0                            0x0308
#define DPU_SYS_TOP_PART_TC_SEL23_P0_PART_TC_SEL_2_SHIFT                               0
#define DPU_SYS_TOP_PART_TC_SEL23_P0_PART_TC_SEL_2_MASK                                0x0000ffff /* part_tc_sel_2, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL23_P0_PART_TC_SEL_3_SHIFT                               16
#define DPU_SYS_TOP_PART_TC_SEL23_P0_PART_TC_SEL_3_MASK                                0xffff0000 /* part_tc_sel_3, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL45_P0                            0x030c
#define DPU_SYS_TOP_PART_TC_SEL45_P0_PART_TC_SEL_4_SHIFT                               0
#define DPU_SYS_TOP_PART_TC_SEL45_P0_PART_TC_SEL_4_MASK                                0x0000ffff /* part_tc_sel_4, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL45_P0_PART_TC_SEL_5_SHIFT                               16
#define DPU_SYS_TOP_PART_TC_SEL45_P0_PART_TC_SEL_5_MASK                                0xffff0000 /* part_tc_sel_5, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL6_P0                             0x0310
#define DPU_SYS_TOP_PART_TC_SEL6_P0_PART_TC_SEL_6_SHIFT                                0
#define DPU_SYS_TOP_PART_TC_SEL6_P0_PART_TC_SEL_6_MASK                                 0x0000ffff /* part_tc_sel_6, RW, 16 bit */
#define DPU_SYS_TOP_PART_TC_SEL7_P0                             0x0314
#define DPU_SYS_TOP_PART_TC_SEL8_P0                             0x0318
#define DPU_SYS_TOP_TP_SEL                                      0x0320
#define DPU_SYS_TOP_TP_SEL_TP_SEL_SHIFT                                                0
#define DPU_SYS_TOP_TP_SEL_TP_SEL_MASK                                                 0x00000007 /* tp_sel, RW, 3 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_0                                0x0324
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT31_0_SHIFT                            0
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT31_0_MASK                             0x0000001f /* tc_2nd_sel_0_bit31_0, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT63_32_SHIFT                           8
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT63_32_MASK                            0x00001f00 /* tc_2nd_sel_0_bit63_32, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT95_64_SHIFT                           16
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT95_64_MASK                            0x001f0000 /* tc_2nd_sel_0_bit95_64, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT127_96_SHIFT                          24
#define DPU_SYS_TOP_TC_2ND_SEL_0_TC_2ND_SEL_0_BIT127_96_MASK                           0x1f000000 /* tc_2nd_sel_0_bit127_96, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_1                                0x0328
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT31_0_SHIFT                            0
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT31_0_MASK                             0x0000001f /* tc_2nd_sel_1_bit31_0, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT63_32_SHIFT                           8
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT63_32_MASK                            0x00001f00 /* tc_2nd_sel_1_bit63_32, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT95_64_SHIFT                           16
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT95_64_MASK                            0x001f0000 /* tc_2nd_sel_1_bit95_64, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT127_96_SHIFT                          24
#define DPU_SYS_TOP_TC_2ND_SEL_1_TC_2ND_SEL_1_BIT127_96_MASK                           0x1f000000 /* tc_2nd_sel_1_bit127_96, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_2                                0x032c
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT31_0_SHIFT                            0
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT31_0_MASK                             0x0000001f /* tc_2nd_sel_2_bit31_0, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT63_32_SHIFT                           8
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT63_32_MASK                            0x00001f00 /* tc_2nd_sel_2_bit63_32, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT95_64_SHIFT                           16
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT95_64_MASK                            0x001f0000 /* tc_2nd_sel_2_bit95_64, RW, 5 bit */
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT127_96_SHIFT                          24
#define DPU_SYS_TOP_TC_2ND_SEL_2_TC_2ND_SEL_2_BIT127_96_MASK                           0x1f000000 /* tc_2nd_sel_2_bit127_96, RW, 5 bit */
#define DPU_SYS_TOP_TC_3RD_SEL                                  0x0330
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT31_0_SHIFT                                0
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT31_0_MASK                                 0x0000001f /* tc_3rd_sel_bit31_0, RW, 5 bit */
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT63_32_SHIFT                               8
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT63_32_MASK                                0x00001f00 /* tc_3rd_sel_bit63_32, RW, 5 bit */
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT95_64_SHIFT                               16
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT95_64_MASK                                0x001f0000 /* tc_3rd_sel_bit95_64, RW, 5 bit */
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT127_96_SHIFT                              24
#define DPU_SYS_TOP_TC_3RD_SEL_TC_3RD_SEL_BIT127_96_MASK                               0x1f000000 /* tc_3rd_sel_bit127_96, RW, 5 bit */
#define DPU_SYS_TOP_TC_CFG                                      0x0334
#define DPU_SYS_TOP_TC_CFG_TC_CLEAR_SEL_SHIFT                                          0
#define DPU_SYS_TOP_TC_CFG_TC_CLEAR_SEL_MASK                                           0x00000001 /* tc_clear_sel, RW, 1 bit */
#define DPU_SYS_TOP_TC_CFG_TC_DATA_CHANGE_MASK_SHIFT                                   1
#define DPU_SYS_TOP_TC_CFG_TC_DATA_CHANGE_MASK_MASK                                    0x00000002 /* tc_data_change_mask, RW, 1 bit */
#define DPU_SYS_TOP_TC_CFG_TC_CLEAR_SIGNAL_SEL_SHIFT                                   4
#define DPU_SYS_TOP_TC_CFG_TC_CLEAR_SIGNAL_SEL_MASK                                    0x00000070 /* tc_clear_signal_sel, RW, 3 bit */
#define DPU_SYS_TOP_TC_CFG_TC_FORCE_CLK_EN_SHIFT                                       12
#define DPU_SYS_TOP_TC_CFG_TC_FORCE_CLK_EN_MASK                                        0x00001000 /* tc_force_clk_en, RW, 1 bit */
#define DPU_SYS_TOP_TC_CLEAR_CFG                                0x0338
#define DPU_SYS_TOP_TC_CLEAR_CFG_TC_CLEAR_CFG_SHIFT                                    0 /* tc_clear_cfg, W1P, 1 bit */
#define DPU_SYS_TOP_TC_CLEAR_TIMEOUT                            0x033c
#define DPU_SYS_TOP_TC_CLEAR_TIMEOUT_TC_CLEAR_TIMEOUT_SHIFT                            0
#define DPU_SYS_TOP_TC_CLEAR_TIMEOUT_TC_CLEAR_TIMEOUT_MASK                             0x7fffffff /* tc_clear_timeout, RW, 31 bit */
#define DPU_SYS_TOP_TC_3RD_SEL_MASK_0                           0x0340
#define DPU_SYS_TOP_TC_3RD_SEL_MASK_1                           0x0344
#define DPU_SYS_TOP_TC_3RD_SEL_MASK_2                           0x0348
#define DPU_SYS_TOP_TC_3RD_SEL_MASK_3                           0x034c
#define DPU_SYS_TOP_TC_4TH_SEL_0                                0x0350
#define DPU_SYS_TOP_TC_4TH_SEL_1                                0x0354
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_RAW                0x0400
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_RAW_DFX_APB_LBUS_ERR_INT_RAW_SHIFT        0 /* dfx_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_FORCE              0x0404
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_FORCE_DFX_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* dfx_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_MASK               0x0408
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_MASK_DFX_APB_LBUS_ERR_INT_MASK_SHIFT      0
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_MASK_DFX_APB_LBUS_ERR_INT_MASK_MASK       0x00000001 /* dfx_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_STATUS             0x040c
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_STATUS_DFX_APB_LBUS_ERR_INT_STATUS_SHIFT  0
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_IRQ_INT_STATUS_DFX_APB_LBUS_ERR_INT_STATUS_MASK   0x00000001 /* dfx_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_DFX_APB_LBUS_ERR_INT_ADDR                   0x0410
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_RAW               0x0420
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_RAW_BIST_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* bist_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_FORCE             0x0424
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_FORCE_BIST_APB_LBUS_ERR_INT_RAW_SHIFT    0 /* bist_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_MASK              0x0428
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_MASK_BIST_APB_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_MASK_BIST_APB_LBUS_ERR_INT_MASK_MASK     0x00000001 /* bist_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_STATUS            0x042c
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_STATUS_BIST_APB_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_IRQ_INT_STATUS_BIST_APB_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* bist_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_BIST_APB_LBUS_ERR_INT_ADDR                  0x0430
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_RAW                0x0440
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_RAW_NOC_APB_LBUS_ERR_INT_RAW_SHIFT        0 /* noc_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_FORCE              0x0444
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_FORCE_NOC_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* noc_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_MASK               0x0448
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_MASK_NOC_APB_LBUS_ERR_INT_MASK_SHIFT      0
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_MASK_NOC_APB_LBUS_ERR_INT_MASK_MASK       0x00000001 /* noc_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_STATUS             0x044c
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_STATUS_NOC_APB_LBUS_ERR_INT_STATUS_SHIFT  0
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_IRQ_INT_STATUS_NOC_APB_LBUS_ERR_INT_STATUS_MASK   0x00000001 /* noc_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_NOC_APB_LBUS_ERR_INT_ADDR                   0x0450
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_RAW                 0x0460
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_RAW_UB_APB_LBUS_ERR_INT_RAW_SHIFT          0 /* ub_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_FORCE               0x0464
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_FORCE_UB_APB_LBUS_ERR_INT_RAW_SHIFT        0 /* ub_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_MASK                0x0468
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_MASK_UB_APB_LBUS_ERR_INT_MASK_SHIFT        0
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_MASK_UB_APB_LBUS_ERR_INT_MASK_MASK         0x00000001 /* ub_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_STATUS              0x046c
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_STATUS_UB_APB_LBUS_ERR_INT_STATUS_SHIFT    0
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_IRQ_INT_STATUS_UB_APB_LBUS_ERR_INT_STATUS_MASK     0x00000001 /* ub_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_UB_APB_LBUS_ERR_INT_ADDR                    0x0470
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_RAW               0x0480
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_RAW_DSI0_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* dsi0_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_FORCE             0x0484
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_FORCE_DSI0_APB_LBUS_ERR_INT_RAW_SHIFT    0 /* dsi0_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_MASK              0x0488
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_MASK_DSI0_APB_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_MASK_DSI0_APB_LBUS_ERR_INT_MASK_MASK     0x00000001 /* dsi0_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_STATUS            0x048c
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_STATUS_DSI0_APB_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_IRQ_INT_STATUS_DSI0_APB_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* dsi0_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_DSI0_APB_LBUS_ERR_INT_ADDR                  0x0490
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_RAW               0x04a0
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_RAW_DSI1_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* dsi1_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_FORCE             0x04a4
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_FORCE_DSI1_APB_LBUS_ERR_INT_RAW_SHIFT    0 /* dsi1_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_MASK              0x04a8
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_MASK_DSI1_APB_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_MASK_DSI1_APB_LBUS_ERR_INT_MASK_MASK     0x00000001 /* dsi1_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_STATUS            0x04ac
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_STATUS_DSI1_APB_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_IRQ_INT_STATUS_DSI1_APB_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* dsi1_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_DSI1_APB_LBUS_ERR_INT_ADDR                  0x04b0
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_RAW               0x04c0
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_RAW_SMMU_APB_LBUS_ERR_INT_RAW_SHIFT      0 /* smmu_apb_lbus_err_int_raw, W1C, 1 bit */
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_FORCE             0x04c4
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_FORCE_SMMU_APB_LBUS_ERR_INT_RAW_SHIFT    0 /* smmu_apb_lbus_err_int_raw, W1S, 1 bit */
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_MASK              0x04c8
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_MASK_SMMU_APB_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_MASK_SMMU_APB_LBUS_ERR_INT_MASK_MASK     0x00000001 /* smmu_apb_lbus_err_int_mask, RW, 1 bit */
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_STATUS            0x04cc
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_STATUS_SMMU_APB_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_IRQ_INT_STATUS_SMMU_APB_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* smmu_apb_lbus_err_int_status, RO, 1 bit */
#define DPU_SYS_TOP_SMMU_APB_LBUS_ERR_INT_ADDR                  0x04d0


/* part 'DUMMY' declare --> */
#define DUMMY_BASE_0   0x2000
#define DUMMY_BASE_1   0x2004
#define DUMMY_BASE_2   0x2008
#define DUMMY_BASE_3   0x200c
#define DUMMY_BASE_4   0x2010
#define DUMMY_BASE_5   0x2014
#define DUMMY_BASE_6   0x2018
#define DUMMY_BASE_7   0x201c
#define DUMMY_BASE_8   0x2020
#define DUMMY_BASE_9   0x2024
#define DUMMY_BASE_10  0x2028
#define DUMMY_BASE_11  0x202c
#define DUMMY_BASE_12  0x2030
#define DUMMY_BASE_13  0x2034
#define DUMMY_BASE_14  0x2038
#define DUMMY_BASE_15  0x203c
#define DUMMY_BASE_16  0x2040
#define DUMMY_BASE_17  0x2044
#define DUMMY_BASE_18  0x2048
#define DUMMY_BASE_19  0x204c
#define DUMMY_BASE_20  0x2050
#define DUMMY_BASE_21  0x2054
#define DUMMY_BASE_22  0x2058
#define DUMMY_BASE_23  0x205c
#define DUMMY_BASE_24  0x2060
#define DUMMY_BASE_25  0x2064
#define DUMMY_BASE_26  0x2068
#define DUMMY_BASE_27  0x206c
#define DUMMY_BASE_28  0x2070
#define DUMMY_BASE_29  0x2074
#define DUMMY_BASE_30  0x2078
#define DUMMY_BASE_31  0x207c
#define DUMMY_BASE_32  0x2080
#define DUMMY_BASE_33  0x2084
#define DUMMY_BASE_34  0x2088
#define DUMMY_BASE_35  0x208c
#define DUMMY_BASE_36  0x2090
#define DUMMY_BASE_37  0x2094
#define DUMMY_BASE_38  0x2098
#define DUMMY_BASE_39  0x209c
#define DUMMY_BASE_40  0x20a0
#define DUMMY_BASE_41  0x20a4
#define DUMMY_BASE_42  0x20a8
#define DUMMY_BASE_43  0x20ac
#define DUMMY_BASE_44  0x20b0
#define DUMMY_BASE_45  0x20b4
#define DUMMY_BASE_46  0x20b8
#define DUMMY_BASE_47  0x20bc
#define DUMMY_BASE_48  0x20c0
#define DUMMY_BASE_49  0x20c4
#define DUMMY_BASE_50  0x20c8
#define DUMMY_BASE_51  0x20cc
#define DUMMY_BASE_52  0x20d0
#define DUMMY_BASE_53  0x20d4
#define DUMMY_BASE_54  0x20d8
#define DUMMY_BASE_55  0x20dc
#define DUMMY_BASE_56  0x20e0
#define DUMMY_BASE_57  0x20e4
#define DUMMY_BASE_58  0x20e8
#define DUMMY_BASE_59  0x20ec
#define DUMMY_BASE_60  0x20f0
#define DUMMY_BASE_61  0x20f4
#define DUMMY_BASE_62  0x20f8
#define DUMMY_BASE_63  0x20fc
/* part 'DUMMY' defines */
#define DPU_SYS_TOP_DUMMY_4(base)             base + 0x00
/* <--- part 'DUMMY' declare */


/**
  * @union       dpu_sys_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_reg_default_ns_t;
/**
  * @union       dpu_sys_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_reg_default_se_t;
/**
  * @union       dpu_sys_top_reload_en_ns_t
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
} dpu_sys_top_reload_en_ns_t;
/**
  * @union       dpu_sys_top_reload_en_se_t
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
} dpu_sys_top_reload_en_se_t;
/**
  * @union       dpu_sys_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_force_pulse_t;
/**
  * @union       dpu_sys_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_force_pulse_se_t;
/**
  * @union       dpu_sys_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_secu_en_t;
/**
  * @union       dpu_sys_top_version_id_t
  * @address     0x0040
  * @brief       VERSION_ID
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      :  8; /* ROV, reset: 0x15, Two-digit day */
        unsigned int rov_1      :  8; /* ROV, reset: 0x01, Two-digit month */
        unsigned int rov_2      :  8; /* ROV, reset: 0x25, Two-digit year */
        unsigned int rov_3      :  8; /* ROV, reset: 0xf3, Project ID: O3 */
    } reg;
} dpu_sys_top_version_id_t;
/**
  * @union       dpu_sys_top_nsfw_bist_err_t
  * @address     0x0060
  * @brief       NSFW_BIST_ERR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_bist_error_mid :  8; /* RO, reset: 0x00, Authentication failure MID of nsfw_apb_dpu_bist */
        unsigned int nsfw_bist_error     :  1; /* RO, reset: 0x0, Authentication failure flag of nsfw_apb_dpu_bist */
        unsigned int reserved_0          : 23; /* NA, reserved */
    } reg;
} dpu_sys_top_nsfw_bist_err_t;
/**
  * @union       dpu_sys_top_nsfw_bist_addr_t
  * @address     0x0064
  * @brief       NSFW_BIST_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_bist_error_addr : 32; /* RO, reset: 0x00000000, Authentication failure address of nsfw_apb_dpu_bist */
    } reg;
} dpu_sys_top_nsfw_bist_addr_t;
/**
  * @union       dpu_sys_top_nsfw_bist_clear_t
  * @address     0x0068
  * @brief       NSFW_BIST_CLEAR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_bist_clear :  1; /* W1T, reset: 0x0, Clear authentication failure of nsfw_apb_dpu_bist */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_nsfw_bist_clear_t;
/**
  * @union       dpu_sys_top_nsfw_ub_err_t
  * @address     0x0070
  * @brief       NSFW_UB_ERR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_ub_error_mid :  8; /* RO, reset: 0x00, Authentication failure MID of nsfw_apb_disp_cub_wrap */
        unsigned int nsfw_ub_error     :  1; /* RO, reset: 0x0, Authentication failure flag of nsfw_apb_disp_cub_wrap */
        unsigned int reserved_0        : 23; /* NA, reserved */
    } reg;
} dpu_sys_top_nsfw_ub_err_t;
/**
  * @union       dpu_sys_top_nsfw_ub_addr_t
  * @address     0x0074
  * @brief       NSFW_UB_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_ub_error_addr : 32; /* RO, reset: 0x00000000, Authentication failure address of nsfw_apb_disp_cub_wrap */
    } reg;
} dpu_sys_top_nsfw_ub_addr_t;
/**
  * @union       dpu_sys_top_nsfw_ub_clear_t
  * @address     0x0078
  * @brief       NSFW_UB_CLEAR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_ub_clear :  1; /* W1T, reset: 0x0, Clear authentication failure of nsfw_apb_disp_cub_wrap */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_nsfw_ub_clear_t;
/**
  * @union       dpu_sys_top_top_lbus_err_irq_int_raw_t
  * @address     0x0080
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问SYS_TOP/INT/LPCTRL安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_top_lbus_err_irq_int_force_t
  * @address     0x0084
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问SYS_TOP/INT/LPCTRL安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_top_lbus_err_irq_int_mask_t
  * @address     0x0088
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问SYS_TOP/INT/LPCTRL安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_top_lbus_err_irq_int_status_t
  * @address     0x008c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问SYS_TOP/INT/LPCTRL安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_top_lbus_err_int_addr_t
  * @address     0x0090
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_top_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_dec_lbus_err_irq_int_raw_t
  * @address     0x00c0
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xc0:lbus_err_irq_raw,W1C，复位值为0 0xc4:lbus_err_irq_force,W1S，复位值为0 0xc8:lbus_err_irq_mask,RW，复位值为1 0xcc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dec_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问DPU掉电区寄存器时，根据iso_en信号返回的总线错误中断 raw, default 0 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dec_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_dec_lbus_err_irq_int_force_t
  * @address     0x00c4
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xc0:lbus_err_irq_raw,W1C，复位值为0 0xc4:lbus_err_irq_force,W1S，复位值为0 0xc8:lbus_err_irq_mask,RW，复位值为1 0xcc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dec_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问DPU掉电区寄存器时，根据iso_en信号返回的总线错误中断 force, write 1 set, debug use */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dec_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_dec_lbus_err_irq_int_mask_t
  * @address     0x00c8
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xc0:lbus_err_irq_raw,W1C，复位值为0 0xc4:lbus_err_irq_force,W1S，复位值为0 0xc8:lbus_err_irq_mask,RW，复位值为1 0xcc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dec_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问DPU掉电区寄存器时，根据iso_en信号返回的总线错误中断 mask, default 1, int off */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dec_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_dec_lbus_err_irq_int_status_t
  * @address     0x00cc
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xc0:lbus_err_irq_raw,W1C，复位值为0 0xc4:lbus_err_irq_force,W1S，复位值为0 0xc8:lbus_err_irq_mask,RW，复位值为1 0xcc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dec_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问DPU掉电区寄存器时，根据iso_en信号返回的总线错误中断 stauts default 0 */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dec_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_dec_lbus_err_int_addr_t
  * @address     0x00d0
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dec_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址\n注意：上报地址按64-bit对齐，故寄存器低3-bit必定为0；对于不跨64-bit边界的相邻两笔ACPU 32-bit访问，无法通过此寄存器的bit2进行区分 */
    } reg;
} dpu_sys_top_dec_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_lbus_timeout_ctrl_t
  * @address     0x00e0
  * @brief       LBUS_TIMEOUT_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_timeout_cycle :  8; /* RW, reset: 0x08, Timeout cycle number. The default frequency is 8192Hz, so the default timeout interval is about 1ms. */
        unsigned int lbus_timeout_en    :  1; /* RW, reset: 0x1, 0: Disabled\n1: Enabled */
        unsigned int reserved_0         : 23; /* NA, reserved */
    } reg;
} dpu_sys_top_lbus_timeout_ctrl_t;
/**
  * @union       dpu_sys_top_lbus_timeout_clr_t
  * @address     0x00e4
  * @brief       LBUS_TIMEOUT_CLR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_clr :  1; /* W1P, reset: 0x0, Write 1 to clear lbus transfer timeout level interrupt. */
        unsigned int lbus_rd_timeout_clr    :  1; /* W1P, reset: 0x0, Write 1 to clear lbus read timeout level interrupt. */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_sys_top_lbus_timeout_clr_t;
/**
  * @union       dpu_sys_top_lbus_trans_timeout_addr_t
  * @address     0x00e8
  * @brief       LBUS_TRANS_TIMEOUT_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_addr : 32; /* RO, reset: 0xd0000000, Timeout address recorded before transfer timeout interrupt, and this value will maintain until the interrupt is cleared. */
    } reg;
} dpu_sys_top_lbus_trans_timeout_addr_t;
/**
  * @union       dpu_sys_top_lbus_rd_timeout_addr_t
  * @address     0x00ec
  * @brief       LBUS_RD_TIMEOUT_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_rd_timeout_addr : 32; /* RO, reset: 0xd0000000, Timeout address recorded before read timeout interrupt, and this value will maintain until the interrupt is cleared. */
    } reg;
} dpu_sys_top_lbus_rd_timeout_addr_t;
/**
  * @union       dpu_sys_top_lbus_timeout_irq_int_mask_t
  * @address     0x00f0
  * @brief       MS2类型中断汇聚,会自动生成int_mask、int_status寄存器 0x00f0:lbus_timeout_irq_mask,RW，复位值为1 0x00f4:lbus_timeout_irq_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_irq_mask :  1; /* RW, reset: 0x1, lbus transfer timeout level interrupt mask, default 1, int off */
        unsigned int lbus_rd_timeout_irq_mask    :  1; /* RW, reset: 0x1, lbus read timeout level interrupt mask, default 1, int off */
        unsigned int reserved_0                  : 30; /* NA, reserved */
    } reg;
} dpu_sys_top_lbus_timeout_irq_int_mask_t;
/**
  * @union       dpu_sys_top_lbus_timeout_irq_int_status_t
  * @address     0x00f4
  * @brief       MS2类型中断汇聚,会自动生成int_mask、int_status寄存器 0x00f0:lbus_timeout_irq_mask,RW，复位值为1 0x00f4:lbus_timeout_irq_status,RO(原始中断经过mask之后的状态)，复位值为0 输入信号为电平 MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_irq_status :  1; /* RO, reset: 0x0, lbus transfer timeout level interrupt stauts default 0 */
        unsigned int lbus_rd_timeout_irq_status    :  1; /* RO, reset: 0x0, lbus read timeout level interrupt stauts default 0 */
        unsigned int reserved_0                    : 30; /* NA, reserved */
    } reg;
} dpu_sys_top_lbus_timeout_irq_int_status_t;
/**
  * @union       dpu_sys_top_pclk_cfg_auto_en_t
  * @address     0x0100
  * @brief       PCLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_pclk_auto_en    :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int int_pclk_auto_en    :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lpctrl_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int obuf_pclk_auto_en   :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0          : 28; /* NA, reserved */
    } reg;
} dpu_sys_top_pclk_cfg_auto_en_t;
/**
  * @union       dpu_sys_top_mclk_cdc_auto_en_t
  * @address     0x0104
  * @brief       MCLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_auto_en      :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_cdcsync_mclk_auto_en      :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_mclk_auto_en       :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_cdcsync_mclk_auto_en       :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dsi0_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dsi1_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp0_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp1_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp2_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp3_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                    : 22; /* NA, reserved */
    } reg;
} dpu_sys_top_mclk_cdc_auto_en_t;
/**
  * @union       dpu_sys_top_mclk_auto_en_t
  * @address     0x0108
  * @brief       MCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_mclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_mclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd0_mclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd1_mclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dsi0_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dsi1_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp0_mclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp1_mclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp2_mclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_dp3_mclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dpu_sys_top_mclk_auto_en_t;
/**
  * @union       dpu_sys_top_aclk_cfg_auto_en_t
  * @address     0x0110
  * @brief       ACLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_cfg_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_aclk_cfg_auto_en  :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tpc_aclk_cfg_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0           : 29; /* NA, reserved */
    } reg;
} dpu_sys_top_aclk_cfg_auto_en_t;
/**
  * @union       dpu_sys_top_aclk_cdc_auto_en_t
  * @address     0x0114
  * @brief       ACLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_aclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_cdcsync_aclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0               : 28; /* NA, reserved */
    } reg;
} dpu_sys_top_aclk_cdc_auto_en_t;
/**
  * @union       dpu_sys_top_aclk_auto_en_t
  * @address     0x0118
  * @brief       ACLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_aclk_auto_en           :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd0_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd1_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_cmd_aclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_mmu_top_aclk_auto_en   :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_mmu_tbu0_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_mmu_tbu1_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_smmu_tbu0_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_smmu_tbu1_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_axi2to1_aclk_auto_en   :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_arb_aclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tcu_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 19; /* NA, reserved */
    } reg;
} dpu_sys_top_aclk_auto_en_t;
/**
  * @union       dpu_sys_top_pixclk_cdc_auto_en_t
  * @address     0x0124
  * @brief       PIXCLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_cdcsync_pixclk0_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk0_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_pixclk1_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk1_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_pixclk2_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk2_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_pixclk3_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk3_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_pixclk4_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk4_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tc_cdcsync_pixclk5_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_cdcsync_pixclk5_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  : 20; /* NA, reserved */
    } reg;
} dpu_sys_top_pixclk_cdc_auto_en_t;
/**
  * @union       dpu_sys_top_pixclk_auto_en_t
  * @address     0x0128
  * @brief       PIXCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tmg_pixclk0_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_pixclk1_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_pixclk2_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_pixclk3_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_pixclk4_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tmg_pixclk5_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0          : 26; /* NA, reserved */
    } reg;
} dpu_sys_top_pixclk_auto_en_t;
/**
  * @union       dpu_sys_top_clk_dvfs_cdc_auto_en_t
  * @address     0x012c
  * @brief       CLK_DVFS_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_cdcsync_clk_dvfs_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_clk_dvfs_cdc_auto_en_t;
/**
  * @union       dpu_sys_top_ip_clk_en_t
  * @address     0x0130
  * @brief       IP_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_clk_pctl_auto_en        :  7; /* RW, reset: 0x00, 每个scene_ctrl的硬件自动门控使能\nbit0对应scene_ctrl top \nbit1~6对应scene_ctrl0~5\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_clk_mctl_auto_en        :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_pclk_ctl_auto_en    :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_cfg_auto_en    :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_ctl_auto_en    :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_ch_auto_en     :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dscr_auto_cg_en         :  6; /* RW, reset: 0x00, bit0：cmdlist通路的rdma_reorder自动硬件门控使能\nbit1：dsc/dbr rdma的rdma_reorder自动硬件门控使能\nbit2：dmr rdma的rdma_reorder自动硬件门控使能\nbit3：arbiter的bridge和dmac自动硬件门控使能\nbit4：mmu ram和va2pa自动硬件门控使能\nbit5：lbus_async的slv端自动硬件门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dscr_mmu_dbg_cg_en      :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_dscr_arb_dbg_cg_en      :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_dscr_pclk_gt_en         :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dd_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dd_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_tmg_pixclk_cfg_auto_en  :  6; /* RW, reset: 0x00, IP内部配置时钟硬件自动门控使能\nbit0~5表示tmg0~5\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                 :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_ip_clk_en_t;
/**
  * @union       dpu_sys_top_pclk_part_cfg_auto_en_t
  * @address     0x0140
  * @brief       PCLK_PART_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_harden_regfile_pclk_auto_en :  1; /* RW, reset: 0x0, harden寄存器配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int p1h1_harden_regfile_pclk_auto_en :  1; /* RW, reset: 0x0, harden寄存器配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int p2_harden_regfile_pclk_auto_en   :  1; /* RW, reset: 0x0, harden寄存器配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int p3_harden_regfile_pclk_auto_en   :  1; /* RW, reset: 0x0, harden寄存器配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                       : 28; /* NA, reserved */
    } reg;
} dpu_sys_top_pclk_part_cfg_auto_en_t;
/**
  * @union       dpu_sys_top_lbus_auto_en_t
  * @address     0x0144
  * @brief       LBUS_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_async_cmdlist_pclk_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_cmdlist_aclk_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tpc_pclk_auto_en     :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tpc_aclk_auto_en     :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg0_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg0_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg1_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg1_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg2_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg2_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg3_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg3_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg4_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg4_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg5_pclk_auto_en    :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_tmg5_clk_pxl_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_bist_pclk_auto_en      :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_noc_pclk_auto_en       :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_ub_pclk_auto_en        :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_dsi0_pclk_auto_en      :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_dsi1_pclk_auto_en      :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus2apb_smmu_pclk_auto_en      :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                      : 10; /* NA, reserved */
    } reg;
} dpu_sys_top_lbus_auto_en_t;
/**
  * @union       dpu_sys_top_clk_gt_en_t
  * @address     0x0150
  * @brief       CLK_GT_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_p0_cdcsync_mclk_gt_en    :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_aclk_gt_en    :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk0_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk1_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk2_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk3_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk4_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_cdcsync_pixclk5_gt_en :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk0_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk1_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk2_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk3_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk4_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p0_pixclk5_cfg_gt_en     :  1; /* RW, reset: 0x1, harden配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_0                   :  2; /* NA, Reserved */
        unsigned int dpu_p1h0_cdcsync_mclk_gt_en  :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p1h0_cdcsync_aclk_gt_en  :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p1h0_mixclk_gt_en        :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_1                   :  1; /* NA, Reserved */
        unsigned int dpu_p1h1_cdcsync_mclk_gt_en  :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p1h1_cdcsync_aclk_gt_en  :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p1h1_mixclk_gt_en        :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_2                   :  1; /* NA, Reserved */
        unsigned int dpu_p2_cdcsync_mclk_gt_en    :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p2_cdcsync_aclk_gt_en    :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_p2_mixclk_gt_en          :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_3                   :  1; /* NA, Reserved */
        unsigned int dpu_p3_cdcsync_mclk_gt_en    :  1; /* RW, reset: 0x1, harden跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_4                   :  1; /* NA, Reserved */
        unsigned int dpu_p3_mixclk_gt_en          :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_5                   :  1; /* NA, reserved */
    } reg;
} dpu_sys_top_clk_gt_en_t;
/**
  * @union       dpu_sys_top_clk_gt_bypass_t
  * @address     0x0158
  * @brief       CLK_GT_BYPASS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_p0_cdcsync_mclk_gt_bypass    :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_aclk_gt_bypass    :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk0_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk1_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk2_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk3_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk4_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_cdcsync_pixclk5_gt_bypass :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk0_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk1_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk2_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk3_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk4_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p0_pixclk5_cfg_gt_bypass     :  1; /* RW, reset: 0x1, harden配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_0                       :  2; /* NA, Reserved */
        unsigned int dpu_p1h0_cdcsync_mclk_gt_bypass  :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p1h0_cdcsync_aclk_gt_bypass  :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p1h0_mixclk_gt_bypass        :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_1                       :  1; /* NA, Reserved */
        unsigned int dpu_p1h1_cdcsync_mclk_gt_bypass  :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p1h1_cdcsync_aclk_gt_bypass  :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p1h1_mixclk_gt_bypass        :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_2                       :  1; /* NA, Reserved */
        unsigned int dpu_p2_cdcsync_mclk_gt_bypass    :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p2_cdcsync_aclk_gt_bypass    :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_p2_mixclk_gt_bypass          :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_3                       :  1; /* NA, Reserved */
        unsigned int dpu_p3_cdcsync_mclk_gt_bypass    :  1; /* RW, reset: 0x1, harden跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_4                       :  1; /* NA, Reserved */
        unsigned int dpu_p3_mixclk_gt_bypass          :  1; /* RW, reset: 0x1, harden算法IP工作和配置时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_5                       :  1; /* NA, reserved */
    } reg;
} dpu_sys_top_clk_gt_bypass_t;
/**
  * @union       dpu_sys_top_p0_clk_cg_en_t
  * @address     0x0160
  * @brief       P0_CLK_CG_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_cg_en      :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int cmd_cdcsync_mclk_cg_en      :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_mclk_cg_en       :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dd_cdcsync_mclk_cg_en       :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dsi0_cdcsync_mclk_cg_en :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dsi1_cdcsync_mclk_cg_en :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dp0_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dp1_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dp2_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_dp3_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_mclk_cg_en               :  1; /* RW, reset: 0x1, 工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ctl_cdcsync_aclk_cg_en      :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int cmd_cdcsync_aclk_cg_en      :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_aclk_cg_en       :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dd_cdcsync_aclk_cg_en       :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_aclk_cg_en               :  1; /* RW, reset: 0x1, 工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk0_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk0_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk1_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk1_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk2_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk2_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk3_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk3_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk4_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk4_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_pixclk5_cg_en    :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tmg_cdcsync_pixclk5_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_cdcsync_clk_dvfs_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int tc_pclk_cg_en               :  1; /* RW, reset: 0x1, 配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int bist_aclk_cg_en             :  1; /* RW, reset: 0x1, 工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_0                  :  1; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_clk_cg_en_t;
/**
  * @union       dpu_sys_top_part_clk_cg_en_t
  * @address     0x0164
  * @brief       PART_CLK_CG_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_rdma_cdcsync_mclk_cg_en :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h0_rdma_cdcsync_aclk_cg_en :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h0_tc_mclk_cg_en           :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h0_tc_aclk_cg_en           :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_0                   :  4; /* NA, Reserved */
        unsigned int p1h1_wdma_cdcsync_mclk_cg_en :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h1_wdma_cdcsync_aclk_cg_en :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h1_tc_mclk_cg_en           :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p1h1_tc_aclk_cg_en           :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dsc0_pclk_cg_en              :  1; /* RW, reset: 0x1, harden 配置时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_1                   :  3; /* NA, Reserved */
        unsigned int p2_rdma_cdcsync_mclk_cg_en   :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p2_rdma_cdcsync_aclk_cg_en   :  1; /* RW, reset: 0x1, harden 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p2_tc_mclk_cg_en             :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int p2_tc_aclk_cg_en             :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_2                   :  6; /* NA, Reserved */
        unsigned int p3_tc_mclk_cg_en             :  1; /* RW, reset: 0x1, harden tc工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_3                   :  1; /* NA, Reserved */
        unsigned int dsc1_pclk_cg_en              :  1; /* RW, reset: 0x1, harden 工作时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_4                   :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_part_clk_cg_en_t;
/**
  * @union       dpu_sys_top_clk_cg_st_t
  * @address     0x0170
  * @brief       CLK_CG_ST
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_clk_cg_st     :  1; /* RO, reset: 0x1, 门控状态信号\n1'b0:时钟关闭\n1'b1:时钟打开 */
        unsigned int tc_clk_cg_st       :  1; /* RO, reset: 0x1, 门控状态信号\n1'b0:时钟关闭\n1'b1:时钟打开 */
        unsigned int reserved_0         :  2; /* NA, Reserved */
        unsigned int dpu_bist_spiden_st :  1; /* RO, reset: 0x0, 门控安全卡控信号\n1'b0:时钟关闭\n1'b1:时钟打开 */
        unsigned int dpu_tc_spniden_st  :  1; /* RO, reset: 0x0, 门控安全卡控信号\n1'b0:时钟关闭\n1'b1:时钟打开 */
        unsigned int dpu_tpg_spiden_st  :  1; /* RO, reset: 0x0, 门控安全卡控信号\n1'b0:时钟关闭\n1'b1:时钟打开 */
        unsigned int reserved_1         : 25; /* NA, reserved */
    } reg;
} dpu_sys_top_clk_cg_st_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time0_t
  * @address     0x0180
  * @brief       P0_ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           : 10; /* NA, Reserved */
        unsigned int p0_act_ext_time_mclk : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_1           : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time0_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time1_t
  * @address     0x0184
  * @brief       P0_ACT_EXT_TIME1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_aclk_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_aclk     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0               : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time1_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time2_t
  * @address     0x0188
  * @brief       P0_ACT_EXT_TIME2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk0_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk0     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time2_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time3_t
  * @address     0x018c
  * @brief       P0_ACT_EXT_TIME3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk1_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk1     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time3_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time4_t
  * @address     0x0190
  * @brief       P0_ACT_EXT_TIME4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk2_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk2     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time4_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time5_t
  * @address     0x0194
  * @brief       P0_ACT_EXT_TIME5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk3_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk3     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time5_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time6_t
  * @address     0x0198
  * @brief       P0_ACT_EXT_TIME6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk4_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk4     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time6_t;
/**
  * @union       dpu_sys_top_p0_act_ext_time7_t
  * @address     0x019c
  * @brief       P0_ACT_EXT_TIME7
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_act_ext_time_pixclk5_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p0_act_ext_time_pixclk5     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                  : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p0_act_ext_time7_t;
/**
  * @union       dpu_sys_top_p1h0_act_ext_time0_t
  * @address     0x01a0
  * @brief       P1H0_ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_act_ext_time_pclk   : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p1h0_act_ext_time_mclk   : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int p1h0_act_ext_time_mixclk : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0               :  2; /* NA, reserved */
    } reg;
} dpu_sys_top_p1h0_act_ext_time0_t;
/**
  * @union       dpu_sys_top_p1h0_act_ext_time1_t
  * @address     0x01a4
  * @brief       P1H0_ACT_EXT_TIME1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h0_act_ext_time_aclk_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p1h0_act_ext_time_aclk     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                 : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p1h0_act_ext_time1_t;
/**
  * @union       dpu_sys_top_p1h1_act_ext_time0_t
  * @address     0x01a8
  * @brief       P1H1_ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h1_act_ext_time_pclk : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p1h1_act_ext_time_mclk : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0             : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p1h1_act_ext_time0_t;
/**
  * @union       dpu_sys_top_p1h1_act_ext_time1_t
  * @address     0x01ac
  * @brief       P1H1_ACT_EXT_TIME1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1h1_act_ext_time_aclk_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p1h1_act_ext_time_aclk     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0                 : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p1h1_act_ext_time1_t;
/**
  * @union       dpu_sys_top_p2_act_ext_time0_t
  * @address     0x01b0
  * @brief       P2_ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p2_act_ext_time_pclk   : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p2_act_ext_time_mclk   : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int p2_act_ext_time_mixclk : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0             :  2; /* NA, reserved */
    } reg;
} dpu_sys_top_p2_act_ext_time0_t;
/**
  * @union       dpu_sys_top_p2_act_ext_time1_t
  * @address     0x01b4
  * @brief       P2_ACT_EXT_TIME1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p2_act_ext_time_aclk_cfg : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p2_act_ext_time_aclk     : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0               : 12; /* NA, reserved */
    } reg;
} dpu_sys_top_p2_act_ext_time1_t;
/**
  * @union       dpu_sys_top_p3_act_ext_time0_t
  * @address     0x01b8
  * @brief       P3_ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p3_act_ext_time_pclk   : 10; /* RW, reset: 0x00f, harden 硬件act信号拓展参数 */
        unsigned int p3_act_ext_time_mclk   : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int p3_act_ext_time_mixclk : 10; /* RW, reset: 0x001, harden 硬件act信号拓展参数 */
        unsigned int reserved_0             :  2; /* NA, reserved */
    } reg;
} dpu_sys_top_p3_act_ext_time0_t;
/**
  * @union       dpu_sys_top_smmu_tcu_qch_cg_ctrl_t
  * @address     0x0200
  * @brief       SMMU_TCU_QCH_CG_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qactive_cg_thresh : 16; /* RW, reset: 0x0000, qactive_cg计数阈值，使能clock-gate q-channel硬件控制后，qactive_cg接口持续为0达到阈值时才触发低功耗 */
        unsigned int sc_smmu_tcu_qreqn_cg_set      :  1; /* RW, reset: 0x0, qreqn_cg接口电平驱动值，只在不使能clock-gate q-channel硬件控制时生效 */
        unsigned int sc_smmu_tcu_qch_cg_ctrl_en    :  1; /* RW, reset: 0x0, clock-gate q-channel硬件控制使能，1 enable，0 disable */
        unsigned int reserved_0                    : 14; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_qch_cg_ctrl_t;
/**
  * @union       dpu_sys_top_smmu_tcu_qch_cg_state_t
  * @address     0x0204
  * @brief       SMMU_TCU_QCH_CG_STATE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qch_cg_state_nxt :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机next状态 */
        unsigned int sc_smmu_tcu_qch_cg_state     :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机当前状态 */
        unsigned int sc_smmu_tcu_qctrl_clken_st   :  1; /* RO, reset: 0x0, clock-gate q-channel硬件控制逻辑clock gate cell的enable状态 */
        unsigned int sc_smmu_tcu_qactive_cg_st    :  1; /* RO, reset: 0x0, qactive_cg接口电平状态 */
        unsigned int sc_smmu_tcu_qdeny_cg_st      :  1; /* RO, reset: 0x0, qdeny_cg接口电平状态 */
        unsigned int sc_smmu_tcu_qacceptn_cg_st   :  1; /* RO, reset: 0x0, qacceptn_cg接口电平状态 */
        unsigned int sc_smmu_tcu_qreqn_cg_st      :  1; /* RO, reset: 0x0, qreqn_cg接口电平状态 */
        unsigned int reserved_0                   : 23; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_qch_cg_state_t;
/**
  * @union       dpu_sys_top_smmu_tcu_qch_pd_ctrl_t
  * @address     0x0208
  * @brief       SMMU_TCU_QCH_PD_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qreqn_pd :  1; /* RW, reset: 0x0, qreqn_pd接口电平驱动值 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_qch_pd_ctrl_t;
/**
  * @union       dpu_sys_top_smmu_tcu_qch_pd_state_t
  * @address     0x020c
  * @brief       SMMU_TCU_QCH_PD_STATE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_qactive_pd  :  1; /* RO, reset: 0x0, qactive_pd接口电平状态 */
        unsigned int sc_smmu_tcu_qdeny_pd    :  1; /* RO, reset: 0x0, qdeny_pd接口电平状态 */
        unsigned int sc_smmu_tcu_qacceptn_pd :  1; /* RO, reset: 0x0, qacceptn_pd接口电平状态 */
        unsigned int reserved_0              : 29; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_qch_pd_state_t;
/**
  * @union       dpu_sys_top_smmu_tcu_pmu_snap_req_t
  * @address     0x0210
  * @brief       SMMU_TCU_PMU_SNAP_REQ
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_pmusnapshot_req :  1; /* RW, reset: 0x0, pmusnapshot_req接口电平驱动值 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_pmu_snap_req_t;
/**
  * @union       dpu_sys_top_smmu_tcu_pmu_snap_ack_t
  * @address     0x0214
  * @brief       SMMU_TCU_PMU_SNAP_ACK
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_pmusnapshot_ack :  1; /* RO, reset: 0x0, pmusnapshot_ack接口电平状态 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_pmu_snap_ack_t;
/**
  * @union       dpu_sys_top_smmu_tcu_partid_t
  * @address     0x0218
  * @brief       SMMU_TCU_PARTID
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_partid :  4; /* RW, reset: 0x0, TCU partid */
        unsigned int reserved_0         : 28; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_partid_t;
/**
  * @union       dpu_sys_top_smmu_tcu_s_tieoff_cfg_t
  * @address     0x021c
  * @brief       SMMU_TCU_S_TIEOFF_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tcu_sec_override :  1; /* RW, reset: 0x0, TCU tie-off配置接口：sec_override接口，含义见mmu600手册 */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_s_tieoff_cfg_t;
/**
  * @union       dpu_sys_top_smmu_tcu_idle_flag_t
  * @address     0x0220
  * @brief       SMMU_TCU_IDLE_FLAG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tcu :  1; /* RO, reset: 0x0, TCU处于IDLE状态标志信号 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_tcu_idle_flag_t;
/**
  * @union       dpu_sys_top_dmmu_reg_secu_cfg_t
  * @address     0x0230
  * @brief       DMMU_REG_SECU_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_dmmu_secu_en :  1; /* RW, reset: 0x0, 用于DMMU SID/HW_Bypass/tbu_en等寄存器安全属性配置 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dmmu_reg_secu_cfg_t;
/**
  * @union       dpu_sys_top_qos_remap_table_low_t
  * @address     0x0240
  * @brief       QOS_REMAP_TABLE_LOW
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int qos_remap_table_0 :  4; /* RW, reset: 0x0, qos_remap_table */
        unsigned int qos_remap_table_1 :  4; /* RW, reset: 0x0, qos_remap_table */
        unsigned int qos_remap_table_2 :  4; /* RW, reset: 0x0, qos_remap_table */
        unsigned int qos_remap_table_3 :  4; /* RW, reset: 0x0, qos_remap_table */
        unsigned int qos_remap_table_4 :  4; /* RW, reset: 0x4, qos_remap_table */
        unsigned int qos_remap_table_5 :  4; /* RW, reset: 0x4, qos_remap_table */
        unsigned int qos_remap_table_6 :  4; /* RW, reset: 0x4, qos_remap_table */
        unsigned int qos_remap_table_7 :  4; /* RW, reset: 0x4, qos_remap_table */
    } reg;
} dpu_sys_top_qos_remap_table_low_t;
/**
  * @union       dpu_sys_top_qos_remap_table_high_t
  * @address     0x0244
  * @brief       QOS_REMAP_TABLE_HIGH
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int qos_remap_table_8  :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_9  :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_10 :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_11 :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_12 :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_13 :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_14 :  4; /* RW, reset: 0x5, qos_remap_table */
        unsigned int qos_remap_table_15 :  4; /* RW, reset: 0x5, qos_remap_table */
    } reg;
} dpu_sys_top_qos_remap_table_high_t;
/**
  * @union       dpu_sys_top_tcu_bist_sel_t
  * @address     0x0250
  * @brief       TCU_BIST_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tcubist_axi_static_2to1_sel :  1; /* RW, reset: 0x0, 1'b0: SMMU_TCU AXI master is selected (default)\n1'b1: DRAM_BIST AXI master is selected */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_tcu_bist_sel_t;
/**
  * @union       dpu_sys_top_ub_checkbit_t
  * @address     0x0260
  * @brief       UB_CHECKBIT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_checkbit : 16; /* RW, reset: 0x0000, ub_checkbit */
        unsigned int reserved_0  : 16; /* NA, reserved */
    } reg;
} dpu_sys_top_ub_checkbit_t;
/**
  * @union       dpu_sys_top_mem_lp_exit_num_t
  * @address     0x0270
  * @brief       MEM_LP_EXIT_NUM
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sd_exit_num :  8; /* RW, reset: 0x02, Cycle number of SRAM shutdown exit */
        unsigned int ds_exit_num :  8; /* RW, reset: 0x02, Cycle number of SRAM deepsleep exit */
        unsigned int reserved_0  : 16; /* NA, reserved */
    } reg;
} dpu_sys_top_mem_lp_exit_num_t;
/**
  * @union       dpu_sys_top_part_tp_sel_p0_t
  * @address     0x0300
  * @brief       PART_TP_SEL_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tp_sel :  8; /* RW, reset: 0x00, P0 TP的选择 */
        unsigned int reserved_0  : 24; /* NA, reserved */
    } reg;
} dpu_sys_top_part_tp_sel_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel01_p0_t
  * @address     0x0304
  * @brief       PART_TC_SEL01_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_0 : 16; /* RW, reset: 0x0000, P0 ipi_clk0的TC信号选择 */
        unsigned int part_tc_sel_1 : 16; /* RW, reset: 0x0000, P0 ipi_clk1的TC信号选择 */
    } reg;
} dpu_sys_top_part_tc_sel01_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel23_p0_t
  * @address     0x0308
  * @brief       PART_TC_SEL23_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_2 : 16; /* RW, reset: 0x0000, P0 ipi_clk2的TC信号选择 */
        unsigned int part_tc_sel_3 : 16; /* RW, reset: 0x0000, P0 ipi_clk3的TC信号选择 */
    } reg;
} dpu_sys_top_part_tc_sel23_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel45_p0_t
  * @address     0x030c
  * @brief       PART_TC_SEL45_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_4 : 16; /* RW, reset: 0x0000, P0 ipi_clk4的TC信号选择 */
        unsigned int part_tc_sel_5 : 16; /* RW, reset: 0x0000, P0 ipi_clk5的TC信号选择 */
    } reg;
} dpu_sys_top_part_tc_sel45_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel6_p0_t
  * @address     0x0310
  * @brief       PART_TC_SEL6_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_6 : 16; /* RW, reset: 0x0000, P0 dvfs_clk的TC信号选择 */
        unsigned int reserved_0    : 16; /* NA, reserved */
    } reg;
} dpu_sys_top_part_tc_sel6_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel7_p0_t
  * @address     0x0314
  * @brief       PART_TC_SEL7_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_7 : 32; /* RW, reset: 0x00000000, P0 mclk的TC信号选择 */
    } reg;
} dpu_sys_top_part_tc_sel7_p0_t;
/**
  * @union       dpu_sys_top_part_tc_sel8_p0_t
  * @address     0x0318
  * @brief       PART_TC_SEL8_P0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_8 : 32; /* RW, reset: 0x00000000, P0 aclk的TC信号选择 */
    } reg;
} dpu_sys_top_part_tc_sel8_p0_t;
/**
  * @union       dpu_sys_top_tp_sel_t
  * @address     0x0320
  * @brief       TP_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tp_sel     :  3; /* RW, reset: 0x0, 五个partition选一个partition的32bit */
        unsigned int reserved_0 : 29; /* NA, reserved */
    } reg;
} dpu_sys_top_tp_sel_t;
/**
  * @union       dpu_sys_top_tc_2nd_sel_0_t
  * @address     0x0324
  * @brief       TC_2ND_SEL_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_2nd_sel_0_bit31_0   :  5; /* RW, reset: 0x00, 二级选择中的第一个mux的[31:0]的TC选择信号 */
        unsigned int reserved_0             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_0_bit63_32  :  5; /* RW, reset: 0x00, 二级选择中的第一个mux的[63:32]的TC选择信号 */
        unsigned int reserved_1             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_0_bit95_64  :  5; /* RW, reset: 0x00, 二级选择中的第一个mux的[95:64]的TC选择信号 */
        unsigned int reserved_2             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_0_bit127_96 :  5; /* RW, reset: 0x00, 二级选择中的第一个mux的[127:96]的TC选择信号 */
        unsigned int reserved_3             :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_2nd_sel_0_t;
/**
  * @union       dpu_sys_top_tc_2nd_sel_1_t
  * @address     0x0328
  * @brief       TC_2ND_SEL_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_2nd_sel_1_bit31_0   :  5; /* RW, reset: 0x00, 二级选择中的第二个mux的[31:0]的TC选择信号 */
        unsigned int reserved_0             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_1_bit63_32  :  5; /* RW, reset: 0x00, 二级选择中的第二个mux的[63:32]的TC选择信号 */
        unsigned int reserved_1             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_1_bit95_64  :  5; /* RW, reset: 0x00, 二级选择中的第二个mux的[95:64]的TC选择信号 */
        unsigned int reserved_2             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_1_bit127_96 :  5; /* RW, reset: 0x00, 二级选择中的第二个mux的[127:96]的TC选择信号 */
        unsigned int reserved_3             :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_2nd_sel_1_t;
/**
  * @union       dpu_sys_top_tc_2nd_sel_2_t
  * @address     0x032c
  * @brief       TC_2ND_SEL_2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_2nd_sel_2_bit31_0   :  5; /* RW, reset: 0x00, 二级选择中的第三个mux的[31:0]的TC选择信号 */
        unsigned int reserved_0             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_2_bit63_32  :  5; /* RW, reset: 0x00, 二级选择中的第三个mux的[63:32]的TC选择信号 */
        unsigned int reserved_1             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_2_bit95_64  :  5; /* RW, reset: 0x00, 二级选择中的第三个mux的[95:64]的TC选择信号 */
        unsigned int reserved_2             :  3; /* NA, Reserved */
        unsigned int tc_2nd_sel_2_bit127_96 :  5; /* RW, reset: 0x00, 二级选择中的第三个mux的[127:96]的TC选择信号 */
        unsigned int reserved_3             :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_2nd_sel_2_t;
/**
  * @union       dpu_sys_top_tc_3rd_sel_t
  * @address     0x0330
  * @brief       TC_3RD_SEL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_3rd_sel_bit31_0   :  5; /* RW, reset: 0x00, 三级mux的[31:0]的TC选择信号 */
        unsigned int reserved_0           :  3; /* NA, Reserved */
        unsigned int tc_3rd_sel_bit63_32  :  5; /* RW, reset: 0x00, 三级mux的[63:32]的TC选择信号 */
        unsigned int reserved_1           :  3; /* NA, Reserved */
        unsigned int tc_3rd_sel_bit95_64  :  5; /* RW, reset: 0x00, 三级mux的[95:64]的TC选择信号 */
        unsigned int reserved_2           :  3; /* NA, Reserved */
        unsigned int tc_3rd_sel_bit127_96 :  5; /* RW, reset: 0x00, 三级mux的[127:96]的TC选择信号 */
        unsigned int reserved_3           :  3; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_3rd_sel_t;
/**
  * @union       dpu_sys_top_tc_cfg_t
  * @address     0x0334
  * @brief       TC_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_clear_sel        :  1; /* RW, reset: 0x0, 0：来自寄存器控制，1：硬件控制 */
        unsigned int tc_data_change_mask :  1; /* RW, reset: 0x0, 0：不mask，给mm_tc送原始数据；\n1：mask，占用bit127送tc_data_change_flag */
        unsigned int reserved_0          :  2; /* NA, Reserved */
        unsigned int tc_clear_signal_sel :  3; /* RW, reset: 0x0, 从8bit信号里选出一个作为硬件clear */
        unsigned int reserved_1          :  5; /* NA, Reserved */
        unsigned int tc_force_clk_en     :  1; /* RW, reset: 0x0, mm_tc强制开钟并工作的开关 */
        unsigned int reserved_2          : 19; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_cfg_t;
/**
  * @union       dpu_sys_top_tc_clear_cfg_t
  * @address     0x0338
  * @brief       TC_CLEAR_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_clear_cfg :  1; /* W1P, reset: 0x0, 寄存器控制的tc_clear，mm_tc使用时同步到aclk时钟域 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_clear_cfg_t;
/**
  * @union       dpu_sys_top_tc_clear_timeout_t
  * @address     0x033c
  * @brief       TC_CLEAR_TIMEOUT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_clear_timeout : 31; /* RW, reset: 0x7fffffff, 硬件tc_clear的计数阈值 */
        unsigned int reserved_0       :  1; /* NA, reserved */
    } reg;
} dpu_sys_top_tc_clear_timeout_t;
/**
  * @union       dpu_sys_top_tc_3rd_sel_mask_0_t
  * @address     0x0340
  * @brief       TC_3RD_SEL_MASK_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_3rd_sel_mask_0 : 32; /* RW, reset: 0x00000000, 128bit的[31:0] mask开关，1：mask，0：不mask */
    } reg;
} dpu_sys_top_tc_3rd_sel_mask_0_t;
/**
  * @union       dpu_sys_top_tc_3rd_sel_mask_1_t
  * @address     0x0344
  * @brief       TC_3RD_SEL_MASK_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_3rd_sel_mask_1 : 32; /* RW, reset: 0x00000000, 128bit的[63:32] mask开关，1：mask，0：不mask */
    } reg;
} dpu_sys_top_tc_3rd_sel_mask_1_t;
/**
  * @union       dpu_sys_top_tc_3rd_sel_mask_2_t
  * @address     0x0348
  * @brief       TC_3RD_SEL_MASK_2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_3rd_sel_mask_2 : 32; /* RW, reset: 0x00000000, 128bit的[95:64] mask开关，1：mask，0：不mask */
    } reg;
} dpu_sys_top_tc_3rd_sel_mask_2_t;
/**
  * @union       dpu_sys_top_tc_3rd_sel_mask_3_t
  * @address     0x034c
  * @brief       TC_3RD_SEL_MASK_3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_3rd_sel_mask_3 : 32; /* RW, reset: 0x00000000, 128bit的[127:96] mask开关，1：mask，0：不mask */
    } reg;
} dpu_sys_top_tc_3rd_sel_mask_3_t;
/**
  * @union       dpu_sys_top_tc_4th_sel_0_t
  * @address     0x0350
  * @brief       TC_4TH_SEL_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_4th_sel_0 : 32; /* RW, reset: 0x00000000, 128bit按8bit分组的选择信号，[3:0]：选择128bit里[7:0]的分组信号\n[7:4]：选择128bit里[15:8]的分组信号\n[11:8]：选择128bit里[23:16]的分组信号\n…… */
    } reg;
} dpu_sys_top_tc_4th_sel_0_t;
/**
  * @union       dpu_sys_top_tc_4th_sel_1_t
  * @address     0x0354
  * @brief       TC_4TH_SEL_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_4th_sel_1 : 32; /* RW, reset: 0x00000000, 128bit按8bit分组的选择信号，[3:0]：选择128bit里[71:64]的分组信号\n[7:4]：选择128bit里[79:72]的分组信号\n[11:8]：选择128bit里[87:80]的分组信号\n…… */
    } reg;
} dpu_sys_top_tc_4th_sel_1_t;
/**
  * @union       dpu_sys_top_dfx_apb_lbus_err_irq_int_raw_t
  * @address     0x0400
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x400:lbus_err_irq_raw,W1C，复位值为0 0x404:lbus_err_irq_force,W1S，复位值为0 0x408:lbus_err_irq_mask,RW，复位值为1 0x40c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问DFX的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. FIFO读空\n2. 地址非32-bit对齐（实际不会发生） raw, default 0 */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dfx_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_dfx_apb_lbus_err_irq_int_force_t
  * @address     0x0404
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x400:lbus_err_irq_raw,W1C，复位值为0 0x404:lbus_err_irq_force,W1S，复位值为0 0x408:lbus_err_irq_mask,RW，复位值为1 0x40c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问DFX的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. FIFO读空\n2. 地址非32-bit对齐（实际不会发生） force, write 1 set, debug use */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dfx_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_dfx_apb_lbus_err_irq_int_mask_t
  * @address     0x0408
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x400:lbus_err_irq_raw,W1C，复位值为0 0x404:lbus_err_irq_force,W1S，复位值为0 0x408:lbus_err_irq_mask,RW，复位值为1 0x40c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问DFX的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. FIFO读空\n2. 地址非32-bit对齐（实际不会发生） mask, default 1, int off */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dfx_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_dfx_apb_lbus_err_irq_int_status_t
  * @address     0x040c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x400:lbus_err_irq_raw,W1C，复位值为0 0x404:lbus_err_irq_force,W1S，复位值为0 0x408:lbus_err_irq_mask,RW，复位值为1 0x40c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问DFX的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. FIFO读空\n2. 地址非32-bit对齐（实际不会发生） stauts default 0 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dfx_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_dfx_apb_lbus_err_int_addr_t
  * @address     0x0410
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_dfx_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_bist_apb_lbus_err_irq_int_raw_t
  * @address     0x0420
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x420:lbus_err_irq_raw,W1C，复位值为0 0x424:lbus_err_irq_force,W1S，复位值为0 0x428:lbus_err_irq_mask,RW，复位值为1 0x42c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问BIST的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 模块入口处于复位状态（实际不会发生）\n3. 地址非32-bit对齐（实际不会发生） raw, default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_bist_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_bist_apb_lbus_err_irq_int_force_t
  * @address     0x0424
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x420:lbus_err_irq_raw,W1C，复位值为0 0x424:lbus_err_irq_force,W1S，复位值为0 0x428:lbus_err_irq_mask,RW，复位值为1 0x42c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问BIST的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 模块入口处于复位状态（实际不会发生）\n3. 地址非32-bit对齐（实际不会发生） force, write 1 set, debug use */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_bist_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_bist_apb_lbus_err_irq_int_mask_t
  * @address     0x0428
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x420:lbus_err_irq_raw,W1C，复位值为0 0x424:lbus_err_irq_force,W1S，复位值为0 0x428:lbus_err_irq_mask,RW，复位值为1 0x42c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问BIST的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 模块入口处于复位状态（实际不会发生）\n3. 地址非32-bit对齐（实际不会发生） mask, default 1, int off */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_bist_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_bist_apb_lbus_err_irq_int_status_t
  * @address     0x042c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x420:lbus_err_irq_raw,W1C，复位值为0 0x424:lbus_err_irq_force,W1S，复位值为0 0x428:lbus_err_irq_mask,RW，复位值为1 0x42c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问BIST的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 模块入口处于复位状态（实际不会发生）\n3. 地址非32-bit对齐（实际不会发生） stauts default 0 */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_bist_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_bist_apb_lbus_err_int_addr_t
  * @address     0x0430
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bist_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_bist_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_noc_apb_lbus_err_irq_int_raw_t
  * @address     0x0440
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x440:lbus_err_irq_raw,W1C，复位值为0 0x444:lbus_err_irq_force,W1S，复位值为0 0x448:lbus_err_irq_mask,RW，复位值为1 0x44c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noc_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问NOC的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 对RO只读寄存器进行写操作 raw, default 0 */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_noc_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_noc_apb_lbus_err_irq_int_force_t
  * @address     0x0444
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x440:lbus_err_irq_raw,W1C，复位值为0 0x444:lbus_err_irq_force,W1S，复位值为0 0x448:lbus_err_irq_mask,RW，复位值为1 0x44c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noc_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问NOC的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 对RO只读寄存器进行写操作 force, write 1 set, debug use */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_noc_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_noc_apb_lbus_err_irq_int_mask_t
  * @address     0x0448
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x440:lbus_err_irq_raw,W1C，复位值为0 0x444:lbus_err_irq_force,W1S，复位值为0 0x448:lbus_err_irq_mask,RW，复位值为1 0x44c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noc_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问NOC的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 对RO只读寄存器进行写操作 mask, default 1, int off */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_noc_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_noc_apb_lbus_err_irq_int_status_t
  * @address     0x044c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x440:lbus_err_irq_raw,W1C，复位值为0 0x444:lbus_err_irq_force,W1S，复位值为0 0x448:lbus_err_irq_mask,RW，复位值为1 0x44c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noc_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问NOC的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 对RO只读寄存器进行写操作 stauts default 0 */
        unsigned int reserved_0                  : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_noc_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_noc_apb_lbus_err_int_addr_t
  * @address     0x0450
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int noc_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_noc_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_ub_apb_lbus_err_irq_int_raw_t
  * @address     0x0460
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x460:lbus_err_irq_raw,W1C，复位值为0 0x464:lbus_err_irq_force,W1S，复位值为0 0x468:lbus_err_irq_mask,RW，复位值为1 0x46c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问UB的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 地址非32-bit对齐（实际不会发生） raw, default 0 */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_ub_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_ub_apb_lbus_err_irq_int_force_t
  * @address     0x0464
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x460:lbus_err_irq_raw,W1C，复位值为0 0x464:lbus_err_irq_force,W1S，复位值为0 0x468:lbus_err_irq_mask,RW，复位值为1 0x46c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问UB的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 地址非32-bit对齐（实际不会发生） force, write 1 set, debug use */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_ub_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_ub_apb_lbus_err_irq_int_mask_t
  * @address     0x0468
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x460:lbus_err_irq_raw,W1C，复位值为0 0x464:lbus_err_irq_force,W1S，复位值为0 0x468:lbus_err_irq_mask,RW，复位值为1 0x46c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问UB的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 地址非32-bit对齐（实际不会发生） mask, default 1, int off */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_ub_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_ub_apb_lbus_err_irq_int_status_t
  * @address     0x046c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x460:lbus_err_irq_raw,W1C，复位值为0 0x464:lbus_err_irq_force,W1S，复位值为0 0x468:lbus_err_irq_mask,RW，复位值为1 0x46c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问UB的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 地址非32-bit对齐（实际不会发生） stauts default 0 */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_ub_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_ub_apb_lbus_err_int_addr_t
  * @address     0x0470
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ub_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_ub_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_dsi0_apb_lbus_err_irq_int_raw_t
  * @address     0x0480
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x480:lbus_err_irq_raw,W1C，复位值为0 0x484:lbus_err_irq_force,W1S，复位值为0 0x488:lbus_err_irq_mask,RW，复位值为1 0x48c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问DSI0的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 raw, default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi0_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_dsi0_apb_lbus_err_irq_int_force_t
  * @address     0x0484
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x480:lbus_err_irq_raw,W1C，复位值为0 0x484:lbus_err_irq_force,W1S，复位值为0 0x488:lbus_err_irq_mask,RW，复位值为1 0x48c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问DSI0的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 force, write 1 set, debug use */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi0_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_dsi0_apb_lbus_err_irq_int_mask_t
  * @address     0x0488
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x480:lbus_err_irq_raw,W1C，复位值为0 0x484:lbus_err_irq_force,W1S，复位值为0 0x488:lbus_err_irq_mask,RW，复位值为1 0x48c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问DSI0的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 mask, default 1, int off */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi0_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_dsi0_apb_lbus_err_irq_int_status_t
  * @address     0x048c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x480:lbus_err_irq_raw,W1C，复位值为0 0x484:lbus_err_irq_force,W1S，复位值为0 0x488:lbus_err_irq_mask,RW，复位值为1 0x48c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问DSI0的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 stauts default 0 */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi0_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_dsi0_apb_lbus_err_int_addr_t
  * @address     0x0490
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_dsi0_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_dsi1_apb_lbus_err_irq_int_raw_t
  * @address     0x04a0
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4a0:lbus_err_irq_raw,W1C，复位值为0 0x4a4:lbus_err_irq_force,W1S，复位值为0 0x4a8:lbus_err_irq_mask,RW，复位值为1 0x4ac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi1_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问DSI1的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 raw, default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi1_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_dsi1_apb_lbus_err_irq_int_force_t
  * @address     0x04a4
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4a0:lbus_err_irq_raw,W1C，复位值为0 0x4a4:lbus_err_irq_force,W1S，复位值为0 0x4a8:lbus_err_irq_mask,RW，复位值为1 0x4ac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi1_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问DSI1的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 force, write 1 set, debug use */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi1_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_dsi1_apb_lbus_err_irq_int_mask_t
  * @address     0x04a8
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4a0:lbus_err_irq_raw,W1C，复位值为0 0x4a4:lbus_err_irq_force,W1S，复位值为0 0x4a8:lbus_err_irq_mask,RW，复位值为1 0x4ac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi1_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问DSI1的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 mask, default 1, int off */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi1_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_dsi1_apb_lbus_err_irq_int_status_t
  * @address     0x04ac
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4a0:lbus_err_irq_raw,W1C，复位值为0 0x4a4:lbus_err_irq_force,W1S，复位值为0 0x4a8:lbus_err_irq_mask,RW，复位值为1 0x4ac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi1_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问DSI1的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 非安全访问安全区域，NSFW鉴权失败\n2. 访问内部定义的rsvd地址段\n3. 读/写不存在的寄存器\n4. 读WO/W1C类型寄存器\n5. 写RO/RC类型寄存器 stauts default 0 */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_dsi1_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_dsi1_apb_lbus_err_int_addr_t
  * @address     0x04b0
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi1_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_dsi1_apb_lbus_err_int_addr_t;
/**
  * @union       dpu_sys_top_smmu_apb_lbus_err_irq_int_raw_t
  * @address     0x04c0
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4c0:lbus_err_irq_raw,W1C，复位值为0 0x4c4:lbus_err_irq_force,W1S，复位值为0 0x4c8:lbus_err_irq_mask,RW，复位值为1 0x4cc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_apb_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 访问SMMU的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 模块入口处于复位状态（实际不会发生） raw, default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_apb_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_sys_top_smmu_apb_lbus_err_irq_int_force_t
  * @address     0x04c4
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4c0:lbus_err_irq_raw,W1C，复位值为0 0x4c4:lbus_err_irq_force,W1S，复位值为0 0x4c8:lbus_err_irq_mask,RW，复位值为1 0x4cc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_apb_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 访问SMMU的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 模块入口处于复位状态（实际不会发生） force, write 1 set, debug use */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_apb_lbus_err_irq_int_force_t;
/**
  * @union       dpu_sys_top_smmu_apb_lbus_err_irq_int_mask_t
  * @address     0x04c8
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4c0:lbus_err_irq_raw,W1C，复位值为0 0x4c4:lbus_err_irq_force,W1S，复位值为0 0x4c8:lbus_err_irq_mask,RW，复位值为1 0x4cc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_apb_lbus_err_int_mask :  1; /* RW, reset: 0x1, 访问SMMU的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 模块入口处于复位状态（实际不会发生） mask, default 1, int off */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_apb_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_sys_top_smmu_apb_lbus_err_irq_int_status_t
  * @address     0x04cc
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x4c0:lbus_err_irq_raw,W1C，复位值为0 0x4c4:lbus_err_irq_force,W1S，复位值为0 0x4c8:lbus_err_irq_mask,RW，复位值为1 0x4cc:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_apb_lbus_err_int_status :  1; /* RO, reset: 0x0, 访问SMMU的APB接口寄存器时，根据pslverr信号返回的总线错误中断。以下场景会触发：\n1. 模块入口处于复位状态（实际不会发生） stauts default 0 */
        unsigned int reserved_0                   : 31; /* NA, reserved */
    } reg;
} dpu_sys_top_smmu_apb_lbus_err_irq_int_status_t;
/**
  * @union       dpu_sys_top_smmu_apb_lbus_err_int_addr_t
  * @address     0x04d0
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_apb_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_sys_top_smmu_apb_lbus_err_int_addr_t;

/*part 'DUMMY' start --> */
/**
  * @union       dpu_sys_top_dummy_0_t
  * @address     0x2000
  * @brief       DUMMY
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dummy_0    : 32; /* RW, reset: 0x00000000, dummy */
    } reg;
} dpu_sys_top_dummy_0_t;
/*<-- part 'DUMMY' end*/

#endif /* __DPU_SYS_TOP_REGIF_H__ */
