/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for veu_sys_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 16KiB
 * GenerateDate : 2025-02-18 19:19:40
 * author/date  : 2024.11.11/zhangyihang1
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __VEU_SYS_TOP_REGIF_H__
#define __VEU_SYS_TOP_REGIF_H__

#define VEU_SYS_TOP_REG_DEFAULT_NS                         0x0000
#define VEU_SYS_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                            0 /* reg_default_ns, W1P, 1 bit */
#define VEU_SYS_TOP_REG_DEFAULT_SE                         0x0004
#define VEU_SYS_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                            0 /* reg_default_se, W1P, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_NS                           0x000c
#define VEU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                             0
#define VEU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                              0x00000001 /* force_update_en, RW, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                             1
#define VEU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                              0x00000002 /* vsync_update_en, RW, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                              2
#define VEU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                               0x00000004 /* shadow_read_en, RW, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_SE                           0x0010
#define VEU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                          0
#define VEU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                           0x00000001 /* force_update_en_se, RW, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                          1
#define VEU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                           0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define VEU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                           2
#define VEU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                            0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define VEU_SYS_TOP_FORCE_PULSE                            0x0014
#define VEU_SYS_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                           0 /* force_update_pulse, W1P, 1 bit */
#define VEU_SYS_TOP_FORCE_PULSE_SE                         0x0018
#define VEU_SYS_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                     0 /* force_update_pulse_se, W1P, 1 bit */
#define VEU_SYS_TOP_SECU_EN                                0x001c
#define VEU_SYS_TOP_SECU_EN_SECU_EN_SHIFT                                          0
#define VEU_SYS_TOP_SECU_EN_SECU_EN_MASK                                           0x00000001 /* secu_en, RW, 1 bit */
#define VEU_SYS_TOP_VERSION_ID                             0x0040
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW               0x0080
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW_TOP_LBUS_ERR_INT_RAW_SHIFT            0 /* top_lbus_err_int_raw, W1C, 1 bit */
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE             0x0084
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE_TOP_LBUS_ERR_INT_RAW_SHIFT          0 /* top_lbus_err_int_raw, W1S, 1 bit */
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK              0x0088
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_SHIFT          0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_MASK           0x00000001 /* top_lbus_err_int_mask, RW, 1 bit */
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS            0x008c
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_SHIFT      0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_MASK       0x00000001 /* top_lbus_err_int_status, RO, 1 bit */
#define VEU_SYS_TOP_TOP_LBUS_ERR_INT_ADDR                  0x0090
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL                      0x00e0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_SHIFT                     0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_MASK                      0x000000ff /* lbus_timeout_cycle, RW, 8 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_SHIFT                        8
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_MASK                         0x00000100 /* lbus_timeout_en, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR                       0x00e4
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_TRANS_TIMEOUT_CLR_SHIFT                  0 /* lbus_trans_timeout_clr, W1P, 1 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_RD_TIMEOUT_CLR_SHIFT                     1 /* lbus_rd_timeout_clr, W1P, 1 bit */
#define VEU_SYS_TOP_LBUS_TRANS_TIMEOUT_ADDR                0x00e8
#define VEU_SYS_TOP_LBUS_RD_TIMEOUT_ADDR                   0x00ec
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK              0x00f0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_SHIFT    0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_MASK     0x00000001 /* lbus_trans_timeout_irq_mask, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_SHIFT       1
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_MASK        0x00000002 /* lbus_rd_timeout_irq_mask, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS            0x00f4
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_SHIFT 0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_MASK  0x00000001 /* lbus_trans_timeout_irq_status, RO, 1 bit */
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_SHIFT   1
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_MASK    0x00000002 /* lbus_rd_timeout_irq_status, RO, 1 bit */
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN                       0x0100
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_SHIFT                        0
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_MASK                         0x00000001 /* ctl_pclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_SHIFT                        1
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_MASK                         0x00000002 /* int_pclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_VEUPIPE_PCLK_AUTO_EN_SHIFT                    2
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_VEUPIPE_PCLK_AUTO_EN_MASK                     0x00000004 /* veupipe_pclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN                       0x0104
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_SHIFT                0
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000001 /* ctl_cdcsync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_SHIFT                1
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000002 /* cmd_cdcsync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_SHIFT               2
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_MASK                0x00000004 /* rdma_cdcsync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_WB_CDCSYNC_MCLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_WB_CDCSYNC_MCLK_AUTO_EN_MASK                  0x00000008 /* wb_cdcsync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_AUTO_EN                           0x0108
#define VEU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_MASK                             0x00000001 /* ctl_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_SHIFT                            1
#define VEU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_MASK                             0x00000002 /* cmd_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_AUTO_EN_VEUPIPE_MCLK_AUTO_EN_SHIFT                        2
#define VEU_SYS_TOP_MCLK_AUTO_EN_VEUPIPE_MCLK_AUTO_EN_MASK                         0x00000004 /* veupipe_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_SHIFT                         3
#define VEU_SYS_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_MASK                          0x00000008 /* wb_top_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN                       0x0110
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_SHIFT                    0
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_MASK                     0x00000001 /* cmd_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_RDMA_ACLK_CFG_AUTO_EN_SHIFT                   1
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_RDMA_ACLK_CFG_AUTO_EN_MASK                    0x00000002 /* rdma_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_WB_ACLK_CFG_AUTO_EN_SHIFT                     2
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_WB_ACLK_CFG_AUTO_EN_MASK                      0x00000004 /* wb_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN                       0x0114
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_SHIFT                0
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_MASK                 0x00000001 /* ctl_cdcsync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_SHIFT                1
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_MASK                 0x00000002 /* cmd_cdcsync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_SHIFT               2
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_MASK                0x00000004 /* rdma_cdcsync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_WB_CDCSYNC_ACLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_WB_CDCSYNC_ACLK_AUTO_EN_MASK                  0x00000008 /* wb_cdcsync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN                           0x0118
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_MASK                             0x00000001 /* cmd_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMDLIST_RORDER_ACLK_AUTO_EN_SHIFT                 1
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMDLIST_RORDER_ACLK_AUTO_EN_MASK                  0x00000002 /* cmdlist_rorder_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_ACLK_AUTO_EN_SHIFT                           2
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_ACLK_AUTO_EN_MASK                            0x00000004 /* rdma_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_ARB_ACLK_AUTO_EN_SHIFT                            3
#define VEU_SYS_TOP_ACLK_AUTO_EN_ARB_ACLK_AUTO_EN_MASK                             0x00000008 /* arb_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_SHIFT                      4
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_MASK                       0x00000010 /* rdma_lbuf_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_ACLK_AUTO_EN_SHIFT                             5
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_ACLK_AUTO_EN_MASK                              0x00000020 /* wb_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_MMU_TOP_ACLK_AUTO_EN_SHIFT                        6
#define VEU_SYS_TOP_ACLK_AUTO_EN_MMU_TOP_ACLK_AUTO_EN_MASK                         0x00000040 /* mmu_top_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU_ACLK_AUTO_EN_SHIFT                   7
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU_ACLK_AUTO_EN_MASK                    0x00000080 /* rdma_mmu_tbu_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_MMU_TBU_ACLK_AUTO_EN_SHIFT                     8
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_MMU_TBU_ACLK_AUTO_EN_MASK                      0x00000100 /* wb_mmu_tbu_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_ACLK_AUTO_EN_SMMU_TBU_ACLK_AUTO_EN_SHIFT                       9
#define VEU_SYS_TOP_ACLK_AUTO_EN_SMMU_TBU_ACLK_AUTO_EN_MASK                        0x00000200 /* smmu_tbu_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_IP_CLK_EN                              0x0130
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_MASK                             0x0000007f /* ip_clk_pctl_auto_en, RW, 7 bit */
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_SHIFT                            7
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_MASK                             0x00000080 /* ip_clk_mctl_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_SHIFT                        8
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_MASK                         0x00000100 /* ip_cmd_pclk_ctl_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_SHIFT                        9
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_MASK                         0x00000200 /* ip_cmd_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_SHIFT                        10
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_MASK                         0x00000400 /* ip_cmd_aclk_ctl_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_SHIFT                         11
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_MASK                          0x00000800 /* ip_cmd_aclk_ch_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN                             0x0134
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_SHIFT                          0
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_MASK                           0x0000ffff /* ip_rdma_aclk_auto_en, RW, 16 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_DBG_CG_EN_SHIFT                        16
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_DBG_CG_EN_MASK                         0x00010000 /* ip_rdma_aclk_dbg_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_SHIFT                 17
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_MASK                  0x00020000 /* ip_rdma_cdc_sync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_SHIFT                 18
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_MASK                  0x00040000 /* ip_rdma_cdc_sync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_MCLK_AUTO_EN_SHIFT                            19
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_MCLK_AUTO_EN_MASK                             0x00080000 /* ip_wb_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_ACLK_AUTO_EN_SHIFT                            20
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_ACLK_AUTO_EN_MASK                             0x00100000 /* ip_wb_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_MCLK_AUTO_EN_SHIFT                    21
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_MCLK_AUTO_EN_MASK                     0x00200000 /* ip_wb_cdcsync_mclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_ACLK_AUTO_EN_SHIFT                    22
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_ACLK_AUTO_EN_MASK                     0x00400000 /* ip_wb_cdcsync_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CORE_ACLK_CFG_AUTO_EN_SHIFT                   23
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CORE_ACLK_CFG_AUTO_EN_MASK                    0x00800000 /* ip_wb_core_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_TPC_ACLK_CFG_AUTO_EN_SHIFT                    24
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_TPC_ACLK_CFG_AUTO_EN_MASK                     0x01000000 /* ip_wb_tpc_aclk_cfg_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_AUTO_EN                           0x0144
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_SHIFT             0
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_MASK              0x00000001 /* lbus_async_cmdlist_pclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_SHIFT             1
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_MASK              0x00000002 /* lbus_async_cmdlist_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_PCLK_AUTO_EN_SHIFT                 2
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_PCLK_AUTO_EN_MASK                  0x00000004 /* lbus_async_dma_pclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_ACLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_ACLK_AUTO_EN_MASK                  0x00000008 /* lbus_async_dma_aclk_auto_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_GT_EN                              0x0150
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_MCLK_GT_EN_SHIFT                     0
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_MCLK_GT_EN_MASK                      0x00000001 /* dpu_veu_cdcsync_mclk_gt_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_ACLK_GT_EN_SHIFT                     1
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_ACLK_GT_EN_MASK                      0x00000002 /* dpu_veu_cdcsync_aclk_gt_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_GT_BYPASS                          0x0158
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_MCLK_GT_BYPASS_SHIFT             0
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_MCLK_GT_BYPASS_MASK              0x00000001 /* dpu_veu_cdcsync_mclk_gt_bypass, RW, 1 bit */
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_ACLK_GT_BYPASS_SHIFT             1
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_ACLK_GT_BYPASS_MASK              0x00000002 /* dpu_veu_cdcsync_aclk_gt_bypass, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN                              0x0160
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_SHIFT                         0
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_MASK                          0x00000001 /* ctl_cdcsync_mclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_SHIFT                         1
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_MASK                          0x00000002 /* cmd_cdcsync_mclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_MCLK_CG_EN_SHIFT                        2
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_MCLK_CG_EN_MASK                         0x00000004 /* rdma_cdcsync_mclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_MCLK_CG_EN_SHIFT                          3
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_MCLK_CG_EN_MASK                           0x00000008 /* wb_cdcsync_mclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_SHIFT                         4
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_MASK                          0x00000010 /* ctl_cdcsync_aclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_SHIFT                         5
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_MASK                          0x00000020 /* cmd_cdcsync_aclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_ACLK_CG_EN_SHIFT                        6
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_ACLK_CG_EN_MASK                         0x00000040 /* rdma_cdcsync_aclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_ACLK_CG_EN_SHIFT                          7
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_ACLK_CG_EN_MASK                           0x00000080 /* wb_cdcsync_aclk_cg_en, RW, 1 bit */
#define VEU_SYS_TOP_ACT_EXT_TIME0                          0x0180
#define VEU_SYS_TOP_ACT_EXT_TIME0_ACT_EXT_TIME_MCLK_SHIFT                          10
#define VEU_SYS_TOP_ACT_EXT_TIME0_ACT_EXT_TIME_MCLK_MASK                           0x000ffc00 /* act_ext_time_mclk, RW, 10 bit */
#define VEU_SYS_TOP_ACT_EXT_TIME1                          0x0184
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_CFG_SHIFT                      0
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_CFG_MASK                       0x000003ff /* act_ext_time_aclk_cfg, RW, 10 bit */
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_SHIFT                          10
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_MASK                           0x000ffc00 /* act_ext_time_aclk, RW, 10 bit */
#define VEU_SYS_TOP_PIPE_PCLK_EN                           0x01c0
#define VEU_SYS_TOP_PIPE_PCLK_EN_IP_VEU_PQ_PCLK_AUTO_EN_SHIFT                      0
#define VEU_SYS_TOP_PIPE_PCLK_EN_IP_VEU_PQ_PCLK_AUTO_EN_MASK                       0x0000000f /* ip_veu_pq_pclk_auto_en, RW, 4 bit */
#define VEU_SYS_TOP_PIPE_MCLK_EN                           0x01c4
#define VEU_SYS_TOP_PIPE_MCLK_EN_IP_VEU_PQ_MCLK_AUTO_EN_SHIFT                      0
#define VEU_SYS_TOP_PIPE_MCLK_EN_IP_VEU_PQ_MCLK_AUTO_EN_MASK                       0x00000fff /* ip_veu_pq_mclk_auto_en, RW, 12 bit */
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG                      0x0230
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_SHIFT                       0
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_MASK                        0x00000001 /* top_dmmu_secu_en, RW, 1 bit */
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM                        0x0270
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_SHIFT                              0
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_MASK                               0x000000ff /* sd_exit_num, RW, 8 bit */
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE                     0x0280
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE_IDLE_FLAG_VEU_CORE_SHIFT                    0
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE_IDLE_FLAG_VEU_CORE_MASK                     0x00000001 /* idle_flag_veu_core, RW, 1 bit */
#define VEU_SYS_TOP_PART_TP_SEL_VEU                        0x0300
#define VEU_SYS_TOP_PART_TP_SEL_VEU_PART_TP_SEL_SHIFT                              0
#define VEU_SYS_TOP_PART_TP_SEL_VEU_PART_TP_SEL_MASK                               0x000000ff /* part_tp_sel, RW, 8 bit */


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
#define VEU_SYS_TOP_DUMMY_4(base)             base + 0x00
/* <--- part 'DUMMY' declare */


/**
  * @union       veu_sys_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} veu_sys_top_reg_default_ns_t;
/**
  * @union       veu_sys_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} veu_sys_top_reg_default_se_t;
/**
  * @union       veu_sys_top_reload_en_ns_t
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
} veu_sys_top_reload_en_ns_t;
/**
  * @union       veu_sys_top_reload_en_se_t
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
} veu_sys_top_reload_en_se_t;
/**
  * @union       veu_sys_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} veu_sys_top_force_pulse_t;
/**
  * @union       veu_sys_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} veu_sys_top_force_pulse_se_t;
/**
  * @union       veu_sys_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} veu_sys_top_secu_en_t;
/**
  * @union       veu_sys_top_version_id_t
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
} veu_sys_top_version_id_t;
/**
  * @union       veu_sys_top_top_lbus_err_irq_int_raw_t
  * @address     0x0080
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问SYS_TOP/INT安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} veu_sys_top_top_lbus_err_irq_int_raw_t;
/**
  * @union       veu_sys_top_top_lbus_err_irq_int_force_t
  * @address     0x0084
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问SYS_TOP/INT安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} veu_sys_top_top_lbus_err_irq_int_force_t;
/**
  * @union       veu_sys_top_top_lbus_err_irq_int_mask_t
  * @address     0x0088
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问SYS_TOP/INT安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} veu_sys_top_top_lbus_err_irq_int_mask_t;
/**
  * @union       veu_sys_top_top_lbus_err_irq_int_status_t
  * @address     0x008c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:lbus_err_irq_raw,W1C，复位值为0 0x84:lbus_err_irq_force,W1S，复位值为0 0x88:lbus_err_irq_mask,RW，复位值为1 0x8c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问SYS_TOP/INT安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} veu_sys_top_top_lbus_err_irq_int_status_t;
/**
  * @union       veu_sys_top_top_lbus_err_int_addr_t
  * @address     0x0090
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} veu_sys_top_top_lbus_err_int_addr_t;
/**
  * @union       veu_sys_top_lbus_timeout_ctrl_t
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
} veu_sys_top_lbus_timeout_ctrl_t;
/**
  * @union       veu_sys_top_lbus_timeout_clr_t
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
} veu_sys_top_lbus_timeout_clr_t;
/**
  * @union       veu_sys_top_lbus_trans_timeout_addr_t
  * @address     0x00e8
  * @brief       LBUS_TRANS_TIMEOUT_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_addr : 32; /* RO, reset: 0xd1000000, Timeout address recorded before transfer timeout interrupt, and this value will maintain until the interrupt is cleared. */
    } reg;
} veu_sys_top_lbus_trans_timeout_addr_t;
/**
  * @union       veu_sys_top_lbus_rd_timeout_addr_t
  * @address     0x00ec
  * @brief       LBUS_RD_TIMEOUT_ADDR
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_rd_timeout_addr : 32; /* RO, reset: 0xd1000000, Timeout address recorded before read timeout interrupt, and this value will maintain until the interrupt is cleared. */
    } reg;
} veu_sys_top_lbus_rd_timeout_addr_t;
/**
  * @union       veu_sys_top_lbus_timeout_irq_int_mask_t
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
} veu_sys_top_lbus_timeout_irq_int_mask_t;
/**
  * @union       veu_sys_top_lbus_timeout_irq_int_status_t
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
} veu_sys_top_lbus_timeout_irq_int_status_t;
/**
  * @union       veu_sys_top_pclk_cfg_auto_en_t
  * @address     0x0100
  * @brief       PCLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_pclk_auto_en     :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int int_pclk_auto_en     :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int veupipe_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0           : 29; /* NA, reserved */
    } reg;
} veu_sys_top_pclk_cfg_auto_en_t;
/**
  * @union       veu_sys_top_mclk_cdc_auto_en_t
  * @address     0x0104
  * @brief       MCLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_cdcsync_mclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_cdcsync_mclk_auto_en   :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 28; /* NA, reserved */
    } reg;
} veu_sys_top_mclk_cdc_auto_en_t;
/**
  * @union       veu_sys_top_mclk_auto_en_t
  * @address     0x0108
  * @brief       MCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_mclk_auto_en     :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_mclk_auto_en     :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int veupipe_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_top_mclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0           : 28; /* NA, reserved */
    } reg;
} veu_sys_top_mclk_auto_en_t;
/**
  * @union       veu_sys_top_aclk_cfg_auto_en_t
  * @address     0x0110
  * @brief       ACLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_cfg_auto_en  :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_aclk_cfg_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_aclk_cfg_auto_en   :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0            : 29; /* NA, reserved */
    } reg;
} veu_sys_top_aclk_cfg_auto_en_t;
/**
  * @union       veu_sys_top_aclk_cdc_auto_en_t
  * @address     0x0114
  * @brief       ACLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_aclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmd_cdcsync_aclk_auto_en  :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_cdcsync_aclk_auto_en   :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 28; /* NA, reserved */
    } reg;
} veu_sys_top_aclk_cdc_auto_en_t;
/**
  * @union       veu_sys_top_aclk_auto_en_t
  * @address     0x0118
  * @brief       ACLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_auto_en            :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int cmdlist_rorder_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_aclk_auto_en           :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb_aclk_auto_en            :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_lbuf_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_aclk_auto_en             :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int mmu_top_aclk_auto_en        :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu_aclk_auto_en   :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int wb_mmu_tbu_aclk_auto_en     :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int smmu_tbu_aclk_auto_en       :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  : 22; /* NA, reserved */
    } reg;
} veu_sys_top_aclk_auto_en_t;
/**
  * @union       veu_sys_top_ip_clk_en_t
  * @address     0x0130
  * @brief       IP_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_clk_pctl_auto_en     :  7; /* RW, reset: 0x00, 每个scene_ctrl的硬件自动门控使能\nbit0对应scene_ctrl top \nbit1~6对应scene_ctrl0~5\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_clk_mctl_auto_en     :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_pclk_ctl_auto_en :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_cfg_auto_en :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_ctl_auto_en :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_cmd_aclk_ch_auto_en  :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0              : 20; /* NA, reserved */
    } reg;
} veu_sys_top_ip_clk_en_t;
/**
  * @union       veu_sys_top_dma_clk_en_t
  * @address     0x0134
  * @brief       DMA_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rdma_aclk_auto_en          : 16; /* RW, reset: 0x0000, IP内部配置时钟硬件自动门控使能\nbit15~14 not use\nbit13：reorder_mem\nbit12：dmmu\nbit11：arb\nbit10：rdma_share_mem\nbit9：reorder\nbit8：output_ctl\nbit7：data_convert\nbit6: y_arb_gen\nbit5:rotate_regmem0/1\nbit4:fdc_mem\nbit3:fbc_share\nbit2:tile_rot\nbit1:tile_cmd\nbit0:fbc_dec/rawrd_top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_aclk_dbg_cg_en        :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_rdma_cdc_sync_mclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_cdc_sync_aclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_mclk_auto_en            :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_aclk_auto_en            :  1; /* RW, reset: 0x0, IP内部工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_cdcsync_mclk_auto_en    :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_cdcsync_aclk_auto_en    :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_core_aclk_cfg_auto_en   :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_wb_tpc_aclk_cfg_auto_en    :  1; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                    :  7; /* NA, reserved */
    } reg;
} veu_sys_top_dma_clk_en_t;
/**
  * @union       veu_sys_top_lbus_auto_en_t
  * @address     0x0144
  * @brief       LBUS_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_async_cmdlist_pclk_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_cmdlist_aclk_auto_en :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_dma_pclk_auto_en     :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int lbus_async_dma_aclk_auto_en     :  1; /* RW, reset: 0x0, lbus配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                      : 28; /* NA, reserved */
    } reg;
} veu_sys_top_lbus_auto_en_t;
/**
  * @union       veu_sys_top_clk_gt_en_t
  * @address     0x0150
  * @brief       CLK_GT_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_veu_cdcsync_mclk_gt_en :  1; /* RW, reset: 0x1, vue跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int dpu_veu_cdcsync_aclk_gt_en :  1; /* RW, reset: 0x1, vue跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_0                 : 30; /* NA, reserved */
    } reg;
} veu_sys_top_clk_gt_en_t;
/**
  * @union       veu_sys_top_clk_gt_bypass_t
  * @address     0x0158
  * @brief       CLK_GT_BYPASS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_veu_cdcsync_mclk_gt_bypass :  1; /* RW, reset: 0x1, veu跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int dpu_veu_cdcsync_aclk_gt_bypass :  1; /* RW, reset: 0x1, veu跨域时钟硬件自动门控bypass\n1'b0：不byapss硬件自动门控\n1'b1:bypass硬件自动门控 */
        unsigned int reserved_0                     : 30; /* NA, reserved */
    } reg;
} veu_sys_top_clk_gt_bypass_t;
/**
  * @union       veu_sys_top_clk_cg_en_t
  * @address     0x0160
  * @brief       CLK_CG_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int cmd_cdcsync_mclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int rdma_cdcsync_mclk_cg_en :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int wb_cdcsync_mclk_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ctl_cdcsync_aclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int cmd_cdcsync_aclk_cg_en  :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int rdma_cdcsync_aclk_cg_en :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int wb_cdcsync_aclk_cg_en   :  1; /* RW, reset: 0x1, 跨域时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int reserved_0              : 24; /* NA, reserved */
    } reg;
} veu_sys_top_clk_cg_en_t;
/**
  * @union       veu_sys_top_act_ext_time0_t
  * @address     0x0180
  * @brief       ACT_EXT_TIME0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        : 10; /* NA, Reserved */
        unsigned int act_ext_time_mclk : 10; /* RW, reset: 0x001, veu硬件act信号拓展参数 */
        unsigned int reserved_1        : 12; /* NA, reserved */
    } reg;
} veu_sys_top_act_ext_time0_t;
/**
  * @union       veu_sys_top_act_ext_time1_t
  * @address     0x0184
  * @brief       ACT_EXT_TIME1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int act_ext_time_aclk_cfg : 10; /* RW, reset: 0x00f, veu硬件act信号拓展参数 */
        unsigned int act_ext_time_aclk     : 10; /* RW, reset: 0x001, veu硬件act信号拓展参数 */
        unsigned int reserved_0            : 12; /* NA, reserved */
    } reg;
} veu_sys_top_act_ext_time1_t;
/**
  * @union       veu_sys_top_pipe_pclk_en_t
  * @address     0x01c0
  * @brief       PIPE_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_veu_pq_pclk_auto_en :  4; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit3:DE\nbit2:scl_2d\nbit1:scl_1d_8x8\nbit0:pipe top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0             : 28; /* NA, reserved */
    } reg;
} veu_sys_top_pipe_pclk_en_t;
/**
  * @union       veu_sys_top_pipe_mclk_en_t
  * @address     0x01c4
  * @brief       PIPE_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_veu_pq_mclk_auto_en : 12; /* RW, reset: 0x000, IP内部工作时钟硬件自动门控使能\nbit11:crc_manager\nbit10：dat_cvt\nbit9:crop2\nbit8:crop1\nbit7:dither\nbit6:Y2R\nbit5:DE\nbit4:1dscl\nbit3:R2Y\nbit2:2dscl\nbit1:nonprealpha\nbit0:prealpha\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0             : 20; /* NA, reserved */
    } reg;
} veu_sys_top_pipe_mclk_en_t;
/**
  * @union       veu_sys_top_dmmu_reg_secu_cfg_t
  * @address     0x0230
  * @brief       DMMU_REG_SECU_CFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int top_dmmu_secu_en :  1; /* RW, reset: 0x0, 用于DMMU SID/HW_Bypass/tbu_en等寄存器安全属性配置 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} veu_sys_top_dmmu_reg_secu_cfg_t;
/**
  * @union       veu_sys_top_mem_lp_exit_num_t
  * @address     0x0270
  * @brief       MEM_LP_EXIT_NUM
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sd_exit_num :  8; /* RW, reset: 0x02, Cycle number of SRAM shutdown exit */
        unsigned int reserved_0  : 24; /* NA, reserved */
    } reg;
} veu_sys_top_mem_lp_exit_num_t;
/**
  * @union       veu_sys_top_idle_flag_veu_core_t
  * @address     0x0280
  * @brief       IDLE_FLAG_VEU_CORE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_veu_core :  1; /* RW, reset: 0x0, VEU core idle flag for M1_BUS AUTOFS\n1'b0: Indicates VEU is busy\n1'b1: Indicates VEU is idle */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} veu_sys_top_idle_flag_veu_core_t;
/**
  * @union       veu_sys_top_part_tp_sel_veu_t
  * @address     0x0300
  * @brief       PART_TP_SEL_VEU
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tp_sel :  8; /* RW, reset: 0x00, part_tp_sel_veu */
        unsigned int reserved_0  : 24; /* NA, reserved */
    } reg;
} veu_sys_top_part_tp_sel_veu_t;

/*part 'DUMMY' start --> */
/**
  * @union       veu_sys_top_dummy_0_t
  * @address     0x2000
  * @brief       DUMMY
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dummy_0    : 32; /* RW, reset: 0x00000000, dummy */
    } reg;
} veu_sys_top_dummy_0_t;
/*<-- part 'DUMMY' end*/

struct dpu_hw_veu_sys_top_config {
  // veu_sys_top_veu_top_reg_0_t reg0;
  // veu_sys_top_veu_top_reg_1_t reg1;
  // veu_sys_top_veu_top_reg_2_t reg2;
  // veu_sys_top_veu_top_reg_3_t reg3;
  // veu_sys_top_veu_top_reg_4_t reg4;
  // veu_sys_top_veu_top_reg_5_t reg5;
  // veu_sys_top_veu_top_reg_6_t reg6;
  // veu_sys_top_veu_top_reg_7_t reg7;
  // veu_sys_top_veu_top_reg_8_t reg8;
  // veu_sys_top_veu_top_reg_9_t reg9;
  // veu_sys_top_veu_top_reg_10_t reg10;

  struct dpu_hw_blk *hw;
};
#endif /* __VEU_SYS_TOP_REGIF_H__ */
