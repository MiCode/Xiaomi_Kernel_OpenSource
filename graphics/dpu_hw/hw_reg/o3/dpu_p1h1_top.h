/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_p1h1_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 16KiB
 * GenerateDate : 2025-02-18 19:19:39
 * author/date  : 2024.11.11/zhangyihang1
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_P1H1_TOP_REGIF_H__
#define __DPU_P1H1_TOP_REGIF_H__

#define DPU_P1H1_TOP_REG_DEFAULT_NS                            0x0000
#define DPU_P1H1_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_P1H1_TOP_REG_DEFAULT_SE                            0x0004
#define DPU_P1H1_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                          0 /* reg_default_se, W1P, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_NS                              0x000c
#define DPU_P1H1_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                           0
#define DPU_P1H1_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                           1
#define DPU_P1H1_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                            2
#define DPU_P1H1_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_SE                              0x0010
#define DPU_P1H1_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                        0
#define DPU_P1H1_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                         0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                        1
#define DPU_P1H1_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                         0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_P1H1_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                         2
#define DPU_P1H1_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                          0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_P1H1_TOP_FORCE_PULSE                               0x0014
#define DPU_P1H1_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_P1H1_TOP_FORCE_PULSE_SE                            0x0018
#define DPU_P1H1_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                   0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_P1H1_TOP_SECU_EN                                   0x001c
#define DPU_P1H1_TOP_SECU_EN_SECU_EN_SHIFT                                        0
#define DPU_P1H1_TOP_SECU_EN_SECU_EN_MASK                                         0x00000001 /* secu_en, RW, 1 bit */
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_RAW                      0x0020
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                  0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_FORCE                    0x0024
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_MASK                     0x0028
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                0
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                 0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_STATUS                   0x002c
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT            0
#define DPU_P1H1_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK             0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_P1H1_TOP_LBUS_ERR_INT_ADDR                         0x0030
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_RAW                0x0080
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_RAW_CMPS0_LBUS_ERR_INT_RAW_SHIFT      0 /* cmps0_lbus_err_int_raw, W1C, 1 bit */
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_FORCE              0x0084
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_FORCE_CMPS0_LBUS_ERR_INT_RAW_SHIFT    0 /* cmps0_lbus_err_int_raw, W1S, 1 bit */
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_MASK               0x0088
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_MASK_CMPS0_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_MASK_CMPS0_LBUS_ERR_INT_MASK_MASK     0x00000001 /* cmps0_lbus_err_int_mask, RW, 1 bit */
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_STATUS             0x008c
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_STATUS_CMPS0_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_IRQ_INT_STATUS_CMPS0_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* cmps0_lbus_err_int_status, RO, 1 bit */
#define DPU_P1H1_TOP_CMPS0_LBUS_ERR_INT_ADDR                   0x0090
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_RAW                0x00a0
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_RAW_CMPS1_LBUS_ERR_INT_RAW_SHIFT      0 /* cmps1_lbus_err_int_raw, W1C, 1 bit */
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_FORCE              0x00a4
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_FORCE_CMPS1_LBUS_ERR_INT_RAW_SHIFT    0 /* cmps1_lbus_err_int_raw, W1S, 1 bit */
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_MASK               0x00a8
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_MASK_CMPS1_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_MASK_CMPS1_LBUS_ERR_INT_MASK_MASK     0x00000001 /* cmps1_lbus_err_int_mask, RW, 1 bit */
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_STATUS             0x00ac
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_STATUS_CMPS1_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_IRQ_INT_STATUS_CMPS1_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* cmps1_lbus_err_int_status, RO, 1 bit */
#define DPU_P1H1_TOP_CMPS1_LBUS_ERR_INT_ADDR                   0x00b0
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN                          0x0100
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_CMPS0_PCLK_AUTO_EN_SHIFT                    0
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_CMPS0_PCLK_AUTO_EN_MASK                     0x00000001 /* cmps0_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_CMPS1_PCLK_AUTO_EN_SHIFT                    1
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_CMPS1_PCLK_AUTO_EN_MASK                     0x00000002 /* cmps1_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_TPG0_PCLK_AUTO_EN_SHIFT                     2
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_TPG0_PCLK_AUTO_EN_MASK                      0x00000004 /* tpg0_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_TPG1_PCLK_AUTO_EN_SHIFT                     3
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_TPG1_PCLK_AUTO_EN_MASK                      0x00000008 /* tpg1_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_POSTPIPE0_PCLK_AUTO_EN_SHIFT                4
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_POSTPIPE0_PCLK_AUTO_EN_MASK                 0x00000010 /* postpipe0_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_OUTCTRL_PRE0_PCLK_AUTO_EN_SHIFT             5
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_OUTCTRL_PRE0_PCLK_AUTO_EN_MASK              0x00000020 /* outctrl_pre0_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_WDMA_PCLK_AUTO_EN_SHIFT                     6
#define DPU_P1H1_TOP_PCLK_CFG_AUTO_EN_WDMA_PCLK_AUTO_EN_MASK                      0x00000040 /* wdma_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_CDC_AUTO_EN                          0x0104
#define DPU_P1H1_TOP_MCLK_CDC_AUTO_EN_WDMA_CDCSYNC_MCLK_AUTO_EN_SHIFT             0
#define DPU_P1H1_TOP_MCLK_CDC_AUTO_EN_WDMA_CDCSYNC_MCLK_AUTO_EN_MASK              0x00000001 /* wdma_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN                              0x0108
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY0_MCLK_AUTO_EN_SHIFT                     0
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY0_MCLK_AUTO_EN_MASK                      0x00000001 /* cmps_ly0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY1_MCLK_AUTO_EN_SHIFT                     1
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY1_MCLK_AUTO_EN_MASK                      0x00000002 /* cmps_ly1_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY2_MCLK_AUTO_EN_SHIFT                     2
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY2_MCLK_AUTO_EN_MASK                      0x00000004 /* cmps_ly2_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY3_MCLK_AUTO_EN_SHIFT                     3
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY3_MCLK_AUTO_EN_MASK                      0x00000008 /* cmps_ly3_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY4_MCLK_AUTO_EN_SHIFT                     4
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY4_MCLK_AUTO_EN_MASK                      0x00000010 /* cmps_ly4_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY5_MCLK_AUTO_EN_SHIFT                     5
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY5_MCLK_AUTO_EN_MASK                      0x00000020 /* cmps_ly5_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY6_MCLK_AUTO_EN_SHIFT                     6
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY6_MCLK_AUTO_EN_MASK                      0x00000040 /* cmps_ly6_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY7_MCLK_AUTO_EN_SHIFT                     7
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY7_MCLK_AUTO_EN_MASK                      0x00000080 /* cmps_ly7_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY8_MCLK_AUTO_EN_SHIFT                     8
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY8_MCLK_AUTO_EN_MASK                      0x00000100 /* cmps_ly8_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY9_MCLK_AUTO_EN_SHIFT                     9
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS_LY9_MCLK_AUTO_EN_MASK                      0x00000200 /* cmps_ly9_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS0_MCLK_AUTO_EN_SHIFT                        10
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS0_MCLK_AUTO_EN_MASK                         0x00000400 /* cmps0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS1_MCLK_AUTO_EN_SHIFT                        11
#define DPU_P1H1_TOP_MCLK_AUTO_EN_CMPS1_MCLK_AUTO_EN_MASK                         0x00000800 /* cmps1_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_POSTPIPE0_MCLK_AUTO_EN_SHIFT                    12
#define DPU_P1H1_TOP_MCLK_AUTO_EN_POSTPIPE0_MCLK_AUTO_EN_MASK                     0x00001000 /* postpipe0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_OUTCTRL_PRE0_MCLK_AUTO_EN_SHIFT                 13
#define DPU_P1H1_TOP_MCLK_AUTO_EN_OUTCTRL_PRE0_MCLK_AUTO_EN_MASK                  0x00002000 /* outctrl_pre0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_OBUF_CROSS_BAR_MCLK_AUTO_EN_SHIFT               14
#define DPU_P1H1_TOP_MCLK_AUTO_EN_OBUF_CROSS_BAR_MCLK_AUTO_EN_MASK                0x00004000 /* obuf_cross_bar_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_SHIFT                       15
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_MASK                        0x00008000 /* wb_top_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_PIPE0_MCLK_AUTO_EN_SHIFT                     16
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_PIPE0_MCLK_AUTO_EN_MASK                      0x00010000 /* wb_pipe0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_PIPE1_MCLK_AUTO_EN_SHIFT                     17
#define DPU_P1H1_TOP_MCLK_AUTO_EN_WB_PIPE1_MCLK_AUTO_EN_MASK                      0x00020000 /* wb_pipe1_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_MCLK_AUTO_EN_DD_MCLK_AUTO_EN_SHIFT                           18
#define DPU_P1H1_TOP_MCLK_AUTO_EN_DD_MCLK_AUTO_EN_MASK                            0x00040000 /* dd_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_CDC_AUTO_EN                          0x0114
#define DPU_P1H1_TOP_ACLK_CDC_AUTO_EN_WDMA_CDCSYNC_ACLK_AUTO_EN_SHIFT             0
#define DPU_P1H1_TOP_ACLK_CDC_AUTO_EN_WDMA_CDCSYNC_ACLK_AUTO_EN_MASK              0x00000001 /* wdma_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN                              0x0118
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_TOP_ACLK_AUTO_EN_SHIFT                       0
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_TOP_ACLK_AUTO_EN_MASK                        0x00000001 /* wb_top_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_PATH0_ACLK_AUTO_EN_SHIFT                     1
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_PATH0_ACLK_AUTO_EN_MASK                      0x00000002 /* wb_path0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_PATH1_ACLK_AUTO_EN_SHIFT                     2
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WB_PATH1_ACLK_AUTO_EN_MASK                      0x00000004 /* wb_path1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_DD_ACLK_AUTO_EN_SHIFT                           3
#define DPU_P1H1_TOP_ACLK_AUTO_EN_DD_ACLK_AUTO_EN_MASK                            0x00000008 /* dd_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_ARB0_ACLK_AUTO_EN_SHIFT                         4
#define DPU_P1H1_TOP_ACLK_AUTO_EN_ARB0_ACLK_AUTO_EN_MASK                          0x00000010 /* arb0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_ARB1_ACLK_AUTO_EN_SHIFT                         5
#define DPU_P1H1_TOP_ACLK_AUTO_EN_ARB1_ACLK_AUTO_EN_MASK                          0x00000020 /* arb1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TOP_ACLK_AUTO_EN_SHIFT                 6
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TOP_ACLK_AUTO_EN_MASK                  0x00000040 /* wdma_mmu_top_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU0_ACLK_AUTO_EN_SHIFT                7
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU0_ACLK_AUTO_EN_MASK                 0x00000080 /* wdma_mmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU1_ACLK_AUTO_EN_SHIFT                8
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU1_ACLK_AUTO_EN_MASK                 0x00000100 /* wdma_mmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU2_ACLK_AUTO_EN_SHIFT                9
#define DPU_P1H1_TOP_ACLK_AUTO_EN_WDMA_MMU_TBU2_ACLK_AUTO_EN_MASK                 0x00000200 /* wdma_mmu_tbu2_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_SMMU_TBU0_ACLK_AUTO_EN_SHIFT                    10
#define DPU_P1H1_TOP_ACLK_AUTO_EN_SMMU_TBU0_ACLK_AUTO_EN_MASK                     0x00000400 /* smmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_SMMU_TBU1_ACLK_AUTO_EN_SHIFT                    11
#define DPU_P1H1_TOP_ACLK_AUTO_EN_SMMU_TBU1_ACLK_AUTO_EN_MASK                     0x00000800 /* smmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_ACLK_AUTO_EN_AXI2TO1_ACLK_AUTO_EN_SHIFT                      12
#define DPU_P1H1_TOP_ACLK_AUTO_EN_AXI2TO1_ACLK_AUTO_EN_MASK                       0x00001000 /* axi2to1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_IP_CLK_EN                                 0x0130
#define DPU_P1H1_TOP_IP_CLK_EN_IP_CMPS_CLK_AUTO_EN_SHIFT                          0
#define DPU_P1H1_TOP_IP_CLK_EN_IP_CMPS_CLK_AUTO_EN_MASK                           0x00000003 /* ip_cmps_clk_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_IP_CLK_EN_IP_TPG_MCLK_CG_AUTO_EN_SHIFT                       2
#define DPU_P1H1_TOP_IP_CLK_EN_IP_TPG_MCLK_CG_AUTO_EN_MASK                        0x0000000c /* ip_tpg_mclk_cg_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_IP_CLK_EN_IP_OBUF_CROSS_BAR_MCLK_AUTO_EN_SHIFT               8
#define DPU_P1H1_TOP_IP_CLK_EN_IP_OBUF_CROSS_BAR_MCLK_AUTO_EN_MASK                0x00000100 /* ip_obuf_cross_bar_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN                                0x0134
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_LBUSASYNC_PCLK_AUTO_EN_SHIFT              0
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_LBUSASYNC_PCLK_AUTO_EN_MASK               0x00000001 /* ip_wdma_lbusasync_pclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_LBUSASYNC_ACLK_CFG_AUTO_EN_SHIFT          1
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_LBUSASYNC_ACLK_CFG_AUTO_EN_MASK           0x00000002 /* ip_wdma_lbusasync_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_TOP_ACLK_CFG_AUTO_EN_SHIFT                2
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WDMA_TOP_ACLK_CFG_AUTO_EN_MASK                 0x00000004 /* ip_wdma_top_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WB_PATH_ACLK_CFG_AUTO_EN_SHIFT                 3
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WB_PATH_ACLK_CFG_AUTO_EN_MASK                  0x00000018 /* ip_wb_path_aclk_cfg_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_ACLK_CFG_AUTO_EN_SHIFT                      5
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_ACLK_CFG_AUTO_EN_MASK                       0x00000020 /* ip_dd_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TBU_ACLK_CFG_AUTO_EN_SHIFT                 6
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TBU_ACLK_CFG_AUTO_EN_MASK                  0x000001c0 /* ip_mmu_tbu_aclk_cfg_auto_en, RW, 3 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_ACLK_CFG_AUTO_EN_SHIFT                 9
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_ACLK_CFG_AUTO_EN_MASK                  0x00000200 /* ip_mmu_top_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_TPC_ACLK_CFG_AUTO_EN_SHIFT                     10
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_TPC_ACLK_CFG_AUTO_EN_MASK                      0x00000400 /* ip_tpc_aclk_cfg_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WB_PATH_ACLK_AUTO_EN_SHIFT                     11
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_WB_PATH_ACLK_AUTO_EN_MASK                      0x00001800 /* ip_wb_path_aclk_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_MCLK_AUTO_EN_SHIFT                          13
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_MCLK_AUTO_EN_MASK                           0x00002000 /* ip_dd_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_ACLK_AUTO_EN_SHIFT                          14
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_DD_ACLK_AUTO_EN_MASK                           0x00004000 /* ip_dd_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_ACLK_AUTO_EN_SHIFT                     15
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_ACLK_AUTO_EN_MASK                      0x00008000 /* ip_mmu_top_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_DBG_ACLK_CG_EN_SHIFT                   16
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_MMU_TOP_DBG_ACLK_CG_EN_MASK                    0x00010000 /* ip_mmu_top_dbg_aclk_cg_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB0_ACLK_AUTO_EN_SHIFT                        17
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB0_ACLK_AUTO_EN_MASK                         0x00020000 /* ip_arb0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB1_ACLK_AUTO_EN_SHIFT                        18
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB1_ACLK_AUTO_EN_MASK                         0x00040000 /* ip_arb1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB0_DBG_ACLK_CG_EN_SHIFT                      19
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB0_DBG_ACLK_CG_EN_MASK                       0x00080000 /* ip_arb0_dbg_aclk_cg_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB1_DBG_ACLK_CG_EN_SHIFT                      20
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_ARB1_DBG_ACLK_CG_EN_MASK                       0x00100000 /* ip_arb1_dbg_aclk_cg_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_CDCSYNC_ACLK_AUTO_EN_SHIFT                     21
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_CDCSYNC_ACLK_AUTO_EN_MASK                      0x00200000 /* ip_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_CDCSYNC_MCLK_AUTO_EN_SHIFT                     22
#define DPU_P1H1_TOP_DMA_CLK_EN_IP_CDCSYNC_MCLK_AUTO_EN_MASK                      0x00400000 /* ip_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_OUTCTRL_PCLK_EN                           0x0138
#define DPU_P1H1_TOP_OUTCTRL_PCLK_EN_IP_OUTCTRL_PCLK_AUTO_EN_SHIFT                0
#define DPU_P1H1_TOP_OUTCTRL_PCLK_EN_IP_OUTCTRL_PCLK_AUTO_EN_MASK                 0x0000001f /* ip_outctrl_pclk_auto_en, RW, 5 bit */
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN                           0x013c
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_OUTCTRL_MCLK_AUTO_EN_SHIFT                0
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_OUTCTRL_MCLK_AUTO_EN_MASK                 0x0000003f /* ip_outctrl_mclk_auto_en, RW, 6 bit */
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_TXP_SLICE_MCLK_AUTO_EN_SHIFT         16
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_TXP_SLICE_MCLK_AUTO_EN_MASK          0x000f0000 /* ip_dsc0_txp_slice_mclk_auto_en, RW, 4 bit */
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_PXL_SLICE_DSCCLK_AUTO_EN_SHIFT       20
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_PXL_SLICE_DSCCLK_AUTO_EN_MASK        0x00f00000 /* ip_dsc0_pxl_slice_dscclk_auto_en, RW, 4 bit */
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_DSC_SLICE_MCLK_AUTO_EN_SHIFT         24
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_DSC_SLICE_MCLK_AUTO_EN_MASK          0x0f000000 /* ip_dsc0_dsc_slice_mclk_auto_en, RW, 4 bit */
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_CLK_AUTO_EN_SHIFT                    30
#define DPU_P1H1_TOP_OUTCTRL_MCLK_EN_IP_DSC0_CLK_AUTO_EN_MASK                     0x40000000 /* ip_dsc0_clk_auto_en, RW, 1 bit */
#define DPU_P1H1_TOP_PIPE0_PCLK_EN                             0x01c0
#define DPU_P1H1_TOP_PIPE0_PCLK_EN_IP_POSTPIPE0_PCLK_AUTO_EN_SHIFT                0
#define DPU_P1H1_TOP_PIPE0_PCLK_EN_IP_POSTPIPE0_PCLK_AUTO_EN_MASK                 0x0001ffff /* ip_postpipe0_pclk_auto_en, RW, 17 bit */
#define DPU_P1H1_TOP_PIPE0_MCLK_EN                             0x01c4
#define DPU_P1H1_TOP_PIPE0_MCLK_EN_IP_POSTPIPE0_MCLK_AUTO_EN_SHIFT                0
#define DPU_P1H1_TOP_PIPE0_MCLK_EN_IP_POSTPIPE0_MCLK_AUTO_EN_MASK                 0x007fffff /* ip_postpipe0_mclk_auto_en, RW, 23 bit */
#define DPU_P1H1_TOP_PIPE0_MCLK_EN_IP_POSTPIPE0_MIXCLK_AUTO_EN_SHIFT              23
#define DPU_P1H1_TOP_PIPE0_MCLK_EN_IP_POSTPIPE0_MIXCLK_AUTO_EN_MASK               0x0f800000 /* ip_postpipe0_mixclk_auto_en, RW, 5 bit */
#define DPU_P1H1_TOP_WB_PIPE_PCLK_EN                           0x01c8
#define DPU_P1H1_TOP_WB_PIPE_PCLK_EN_IP_WB_PIPE_PCLK_AUTO_EN_SHIFT                0
#define DPU_P1H1_TOP_WB_PIPE_PCLK_EN_IP_WB_PIPE_PCLK_AUTO_EN_MASK                 0x00000003 /* ip_wb_pipe_pclk_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_WB_PIPE_PCLK_EN_IP_WB_PIPE_IP_PCLK_AUTO_EN_SHIFT             2
#define DPU_P1H1_TOP_WB_PIPE_PCLK_EN_IP_WB_PIPE_IP_PCLK_AUTO_EN_MASK              0x0000000c /* ip_wb_pipe_ip_pclk_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_WB_PIPE_MCLK_EN                           0x01cc
#define DPU_P1H1_TOP_WB_PIPE_MCLK_EN_IP_WB_PIPE_IP_MCLK_AUTO_EN_SHIFT             0
#define DPU_P1H1_TOP_WB_PIPE_MCLK_EN_IP_WB_PIPE_IP_MCLK_AUTO_EN_MASK              0x00003fff /* ip_wb_pipe_ip_mclk_auto_en, RW, 14 bit */
#define DPU_P1H1_TOP_WB_PIPE_MCLK_EN_IP_WB_PIPE_MCLK_AUTO_EN_SHIFT                14
#define DPU_P1H1_TOP_WB_PIPE_MCLK_EN_IP_WB_PIPE_MCLK_AUTO_EN_MASK                 0x0000c000 /* ip_wb_pipe_mclk_auto_en, RW, 2 bit */
#define DPU_P1H1_TOP_PART_TP_SEL_P1H1                          0x0300
#define DPU_P1H1_TOP_PART_TP_SEL_P1H1_PART_TP_SEL_SHIFT                           0
#define DPU_P1H1_TOP_PART_TP_SEL_P1H1_PART_TP_SEL_MASK                            0x000000ff /* part_tp_sel, RW, 8 bit */
#define DPU_P1H1_TOP_PART_TC_SEL0_P1H1                         0x0304
#define DPU_P1H1_TOP_PART_TC_SEL1_P1H1                         0x0308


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
#define DPU_P1H1_TOP_DUMMY_4(base)              base + 0x00
/* <--- part 'DUMMY' declare */


/**
  * @union       dpu_p1h1_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_reg_default_ns_t;
/**
  * @union       dpu_p1h1_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_reg_default_se_t;
/**
  * @union       dpu_p1h1_top_reload_en_ns_t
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
} dpu_p1h1_top_reload_en_ns_t;
/**
  * @union       dpu_p1h1_top_reload_en_se_t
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
} dpu_p1h1_top_reload_en_se_t;
/**
  * @union       dpu_p1h1_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_force_pulse_t;
/**
  * @union       dpu_p1h1_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_force_pulse_se_t;
/**
  * @union       dpu_p1h1_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_secu_en_t;
/**
  * @union       dpu_p1h1_top_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_p1h1_top_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_p1h1_top_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_p1h1_top_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_p1h1_top_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_p1h1_top_lbus_err_int_addr_t;
/**
  * @union       dpu_p1h1_top_cmps0_lbus_err_irq_int_raw_t
  * @address     0x0080
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问MIXER0/MIXER0_TPG安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps0_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_p1h1_top_cmps0_lbus_err_irq_int_force_t
  * @address     0x0084
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问MIXER0/MIXER0_TPG安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps0_lbus_err_irq_int_force_t;
/**
  * @union       dpu_p1h1_top_cmps0_lbus_err_irq_int_mask_t
  * @address     0x0088
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问MIXER0/MIXER0_TPG安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps0_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_p1h1_top_cmps0_lbus_err_irq_int_status_t
  * @address     0x008c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问MIXER0/MIXER0_TPG安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps0_lbus_err_irq_int_status_t;
/**
  * @union       dpu_p1h1_top_cmps0_lbus_err_int_addr_t
  * @address     0x0090
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_p1h1_top_cmps0_lbus_err_int_addr_t;
/**
  * @union       dpu_p1h1_top_cmps1_lbus_err_irq_int_raw_t
  * @address     0x00a0
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xa0:lbus_err_irq_raw,W1C，复位值为0 0xa4:lbus_err_irq_force,W1S，复位值为0 0xa8:lbus_err_irq_mask,RW，复位值为1 0xac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps1_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问MIXER1/MIXER1_TPG安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps1_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_p1h1_top_cmps1_lbus_err_irq_int_force_t
  * @address     0x00a4
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xa0:lbus_err_irq_raw,W1C，复位值为0 0xa4:lbus_err_irq_force,W1S，复位值为0 0xa8:lbus_err_irq_mask,RW，复位值为1 0xac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps1_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问MIXER1/MIXER1_TPG安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps1_lbus_err_irq_int_force_t;
/**
  * @union       dpu_p1h1_top_cmps1_lbus_err_irq_int_mask_t
  * @address     0x00a8
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xa0:lbus_err_irq_raw,W1C，复位值为0 0xa4:lbus_err_irq_force,W1S，复位值为0 0xa8:lbus_err_irq_mask,RW，复位值为1 0xac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps1_lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问MIXER1/MIXER1_TPG安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps1_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_p1h1_top_cmps1_lbus_err_irq_int_status_t
  * @address     0x00ac
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xa0:lbus_err_irq_raw,W1C，复位值为0 0xa4:lbus_err_irq_force,W1S，复位值为0 0xa8:lbus_err_irq_mask,RW，复位值为1 0xac:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps1_lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问MIXER1/MIXER1_TPG安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_cmps1_lbus_err_irq_int_status_t;
/**
  * @union       dpu_p1h1_top_cmps1_lbus_err_int_addr_t
  * @address     0x00b0
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps1_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_p1h1_top_cmps1_lbus_err_int_addr_t;
/**
  * @union       dpu_p1h1_top_pclk_cfg_auto_en_t
  * @address     0x0100
  * @brief       PCLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps0_pclk_auto_en        :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps1_pclk_auto_en        :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tpg0_pclk_auto_en         :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int tpg1_pclk_auto_en         :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int postpipe0_pclk_auto_en    :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int outctrl_pre0_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wdma_pclk_auto_en         :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 25; /* NA, reserved */
    } reg;
} dpu_p1h1_top_pclk_cfg_auto_en_t;
/**
  * @union       dpu_p1h1_top_mclk_cdc_auto_en_t
  * @address     0x0104
  * @brief       MCLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_mclk_cdc_auto_en_t;
/**
  * @union       dpu_p1h1_top_mclk_auto_en_t
  * @address     0x0108
  * @brief       MCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmps_ly0_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly1_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly2_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly3_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly4_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly5_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly6_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly7_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly8_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps_ly9_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps0_mclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmps1_mclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int postpipe0_mclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int outctrl_pre0_mclk_auto_en   :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int obuf_cross_bar_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_top_mclk_auto_en         :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_pipe0_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_pipe1_mclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_mclk_auto_en             :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  : 13; /* NA, reserved */
    } reg;
} dpu_p1h1_top_mclk_auto_en_t;
/**
  * @union       dpu_p1h1_top_aclk_cdc_auto_en_t
  * @address     0x0114
  * @brief       ACLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wdma_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h1_top_aclk_cdc_auto_en_t;
/**
  * @union       dpu_p1h1_top_aclk_auto_en_t
  * @address     0x0118
  * @brief       ACLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_top_aclk_auto_en        :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_path0_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_path1_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int dd_aclk_auto_en            :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb0_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb1_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wdma_mmu_top_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wdma_mmu_tbu0_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wdma_mmu_tbu1_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wdma_mmu_tbu2_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int smmu_tbu0_aclk_auto_en     :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int smmu_tbu1_aclk_auto_en     :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int axi2to1_aclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                 : 19; /* NA, reserved */
    } reg;
} dpu_p1h1_top_aclk_auto_en_t;
/**
  * @union       dpu_p1h1_top_ip_clk_en_t
  * @address     0x0130
  * @brief       IP_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_cmps_clk_auto_en            :  2; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit1：cmps1\nbit0：cmps0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_tpg_mclk_cg_auto_en         :  2; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能bit1：tpg1\nbit0：tpg0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                     :  4; /* NA, Reserved */
        unsigned int ip_obuf_cross_bar_mclk_auto_en :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_1                     : 23; /* NA, reserved */
    } reg;
} dpu_p1h1_top_ip_clk_en_t;
/**
  * @union       dpu_p1h1_top_dma_clk_en_t
  * @address     0x0134
  * @brief       DMA_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_wdma_lbusasync_pclk_auto_en     :  1; /* RW, reset: 0x0, IP内部lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wdma_lbusasync_aclk_cfg_auto_en :  1; /* RW, reset: 0x0, IP内部lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wdma_top_aclk_cfg_auto_en       :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_path_aclk_cfg_auto_en        :  2; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit1:wb_path1\nbit0:wb_path0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dd_aclk_cfg_auto_en             :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_mmu_tbu_aclk_cfg_auto_en        :  3; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit2:wdma_tbu2\nbit1:wdma_tbu1\nbit0:wdma_tbu0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_mmu_top_aclk_cfg_auto_en        :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_tpc_aclk_cfg_auto_en            :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_path_aclk_auto_en            :  2; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit1:wb_path1\nbit0:wb_path0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dd_mclk_auto_en                 :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dd_aclk_auto_en                 :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_mmu_top_aclk_auto_en            :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_mmu_top_dbg_aclk_cg_en          :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_arb0_aclk_auto_en               :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_arb1_aclk_auto_en               :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_arb0_dbg_aclk_cg_en             :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_arb1_dbg_aclk_cg_en             :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_cdcsync_aclk_auto_en            :  1; /* RW, reset: 0x0, WDMA内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cdcsync_mclk_auto_en            :  1; /* RW, reset: 0x0, WDMA内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                         :  9; /* NA, reserved */
    } reg;
} dpu_p1h1_top_dma_clk_en_t;
/**
  * @union       dpu_p1h1_top_outctrl_pclk_en_t
  * @address     0x0138
  * @brief       OUTCTRL_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_outctrl_pclk_auto_en :  5; /* RW, reset: 0x00, IP内部配置时钟硬件自动门控使能\nbit4~1:no used\nbit0:lbus2apb\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0              : 27; /* NA, reserved */
    } reg;
} dpu_p1h1_top_outctrl_pclk_en_t;
/**
  * @union       dpu_p1h1_top_outctrl_mclk_en_t
  * @address     0x013c
  * @brief       OUTCTRL_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_outctrl_mclk_auto_en          :  6; /* RW, reset: 0x00, IP内部配置时钟硬件自动门控使能\nbit5:outctrl_packing\nbit4:dsc0_enc_wrap及顶层组合逻辑\nbit3:no used\nbit2:crop\nbit1:split\nbit0:inspect\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                       : 10; /* NA, Reserved */
        unsigned int ip_dsc0_txp_slice_mclk_auto_en   :  4; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit19:slice3\nbit18:slice2\nbit17:slice1\nbit16:slice0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dsc0_pxl_slice_dscclk_auto_en :  4; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit23:slice3\nbit22:slice2\nbit21:slice1\nbit20:slice0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_dsc0_dsc_slice_mclk_auto_en   :  4; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit27:slice3\nbit26:slice2\nbit25:slice1\nbit24:slice0\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_1                       :  2; /* NA, Reserved */
        unsigned int ip_dsc0_clk_auto_en              :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_2                       :  1; /* NA, reserved */
    } reg;
} dpu_p1h1_top_outctrl_mclk_en_t;
/**
  * @union       dpu_p1h1_top_pipe0_pclk_en_t
  * @address     0x01c0
  * @brief       PIPE0_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_postpipe0_pclk_auto_en : 17; /* RW, reset: 0x00000, IP内部配置时钟硬件自动门控使能\nbit16：hist\nbit15：TPG\nbit14：demura dcmp\nbit13：demura\nbit12：deburin dcmp\nbit11：deburin\nbit10：SPR\nbit9：LPUS\nbit8：colormatrix/usr_gamma\nbit7：RC\nbit6:lut_3d\nbit5:DE\nbit4:scale_2d\nbit3:CM\nbit2:LM\nbit1:GCE\nbit0:postpipe0 top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 15; /* NA, reserved */
    } reg;
} dpu_p1h1_top_pipe0_pclk_en_t;
/**
  * @union       dpu_p1h1_top_pipe0_mclk_en_t
  * @address     0x01c4
  * @brief       PIPE0_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_postpipe0_mclk_auto_en   : 23; /* RW, reset: 0x000000, IP内部工作时钟硬件自动门控使能\nbit22：crc_manager\nbit21：FR_CRC\nbit20：LPUS\nbit19：dither_lite\nbit18：hist\nbit17：TPG\nbit16：dither\nbit15：demura dcmp\nbit14：demura\nbit13：deburin dcmp\nbit12：deburin\nbit11:SPR\nbit10：RC\nbit9:colormatrix/usr_gamma\nbit8:lut_3d\nbit7:Y2R\nbit6:DE\nbit5:scale_2d\nbit4:R2Y\nbit3:CM\nbit2:Mulmatrix\nbit1:LM\nbit0:GCE\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_postpipe0_mixclk_auto_en :  5; /* RW, reset: 0x00, IP内部配置工作时钟硬件自动门控使能\nbit4:LPUS\nbit3:hist\nbit2:RC\nbit1:usr_gamma\nbit0:LUT_3D\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  :  4; /* NA, reserved */
    } reg;
} dpu_p1h1_top_pipe0_mclk_en_t;
/**
  * @union       dpu_p1h1_top_wb_pipe_pclk_en_t
  * @address     0x01c8
  * @brief       WB_PIPE_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_wb_pipe_pclk_auto_en    :  2; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit1:wb_pipe1 top\nbit0:wb_pipe0 top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_pipe_ip_pclk_auto_en :  2; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit1:wb_pipe1 wb_scl\nbit0:wb_pipe0 wb_scl\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                 : 28; /* NA, reserved */
    } reg;
} dpu_p1h1_top_wb_pipe_pclk_en_t;
/**
  * @union       dpu_p1h1_top_wb_pipe_mclk_en_t
  * @address     0x01cc
  * @brief       WB_PIPE_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_wb_pipe_ip_mclk_auto_en : 14; /* RW, reset: 0x0000, IP内部工作时钟硬件自动门控使能\nbit13:wb_pipe1 crc_manager\nbit12:wb_pipe1 mem\nbit11:wb_pipe1 dat_cvt\nbit10:wb_pipe1 dither\nbit9:wb_pipe1 scl_dnblur1\nbit8:wb_pipe1 scl_dnblur0\nbit7:wb_pipe1 wb_scl\nbit6:wb_pipe0 crc_manager\nbit5:wb_pipe0 mem\nbit4:wb_pipe0 dat_cvt\nbit3:wb_pipe0 dither\nbit2:wb_pipe0 scl_dnblur1\nbit1:wb_pipe0 scl_dnblur0\nbit0:wb_pipe0 wb_scl\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_pipe_mclk_auto_en    :  2; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\nbit1:wb_pipe1 top\nbit0:wb_pipe0 top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                 : 16; /* NA, reserved */
    } reg;
} dpu_p1h1_top_wb_pipe_mclk_en_t;
/**
  * @union       dpu_p1h1_top_part_tp_sel_p1h1_t
  * @address     0x0300
  * @brief       PART_TP_SEL_P1H1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tp_sel :  8; /* RW, reset: 0x00, part_tp_sel_p1h1 */
        unsigned int reserved_0  : 24; /* NA, reserved */
    } reg;
} dpu_p1h1_top_part_tp_sel_p1h1_t;
/**
  * @union       dpu_p1h1_top_part_tc_sel0_p1h1_t
  * @address     0x0304
  * @brief       PART_TC_SEL0_P1H1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_0 : 32; /* RW, reset: 0x00000000, part_tc_sel_0_p1h1 */
    } reg;
} dpu_p1h1_top_part_tc_sel0_p1h1_t;
/**
  * @union       dpu_p1h1_top_part_tc_sel1_p1h1_t
  * @address     0x0308
  * @brief       PART_TC_SEL1_P1H1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_1 : 32; /* RW, reset: 0x00000000, part_tc_sel_1_p1h1 */
    } reg;
} dpu_p1h1_top_part_tc_sel1_p1h1_t;

/*part 'DUMMY' start --> */
/**
  * @union       dpu_p1h1_top_dummy_0_t
  * @address     0x2000
  * @brief       DUMMY
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dummy_0    : 32; /* RW, reset: 0x00000000, dummy */
    } reg;
} dpu_p1h1_top_dummy_0_t;
/*<-- part 'DUMMY' end*/

#endif /* __DPU_P1H1_TOP_REGIF_H__ */
