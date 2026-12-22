/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for veu_sys_top
 *
 */

#ifndef __VEU_SYS_TOP_REGIF_H__
#define __VEU_SYS_TOP_REGIF_H__

#define VEU_SYS_TOP_REG_DEFAULT_NS                         0x0000
#define VEU_SYS_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                            0
#define VEU_SYS_TOP_REG_DEFAULT_SE                         0x0004
#define VEU_SYS_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                            0
#define VEU_SYS_TOP_RELOAD_EN_NS                           0x000c
#define VEU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                             0
#define VEU_SYS_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                              0x00000001
#define VEU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                             1
#define VEU_SYS_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                              0x00000002
#define VEU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                              2
#define VEU_SYS_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                               0x00000004
#define VEU_SYS_TOP_RELOAD_EN_SE                           0x0010
#define VEU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                          0
#define VEU_SYS_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                           0x00000001
#define VEU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                          1
#define VEU_SYS_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                           0x00000002
#define VEU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                           2
#define VEU_SYS_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                            0x00000004
#define VEU_SYS_TOP_FORCE_PULSE                            0x0014
#define VEU_SYS_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                           0
#define VEU_SYS_TOP_FORCE_PULSE_SE                         0x0018
#define VEU_SYS_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                     0
#define VEU_SYS_TOP_SECU_EN                                0x001c
#define VEU_SYS_TOP_SECU_EN_SECU_EN_SHIFT                                          0
#define VEU_SYS_TOP_SECU_EN_SECU_EN_MASK                                           0x00000001
#define VEU_SYS_TOP_VERSION_ID                             0x0040
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW               0x0080
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_RAW_TOP_LBUS_ERR_INT_RAW_SHIFT            0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE             0x0084
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_FORCE_TOP_LBUS_ERR_INT_RAW_SHIFT          0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK              0x0088
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_SHIFT          0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_MASK_TOP_LBUS_ERR_INT_MASK_MASK           0x00000001
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS            0x008c
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_SHIFT      0
#define VEU_SYS_TOP_TOP_LBUS_ERR_IRQ_INT_STATUS_TOP_LBUS_ERR_INT_STATUS_MASK       0x00000001
#define VEU_SYS_TOP_TOP_LBUS_ERR_INT_ADDR                  0x0090
#define VEU_SYS_TOP_STRB_LBUS_ERR_ADDR                     0x00a0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL                      0x00e0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_SHIFT                     0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_CYCLE_MASK                      0x000000ff
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_SHIFT                        8
#define VEU_SYS_TOP_LBUS_TIMEOUT_CTRL_LBUS_TIMEOUT_EN_MASK                         0x00000100
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR                       0x00e4
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_TRANS_TIMEOUT_CLR_SHIFT                  0
#define VEU_SYS_TOP_LBUS_TIMEOUT_CLR_LBUS_RD_TIMEOUT_CLR_SHIFT                     1
#define VEU_SYS_TOP_LBUS_TRANS_TIMEOUT_ADDR                0x00e8
#define VEU_SYS_TOP_LBUS_RD_TIMEOUT_ADDR                   0x00ec
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK              0x00f0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_SHIFT    0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_TRANS_TIMEOUT_IRQ_MASK_MASK     0x00000001
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_SHIFT       1
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_MASK_LBUS_RD_TIMEOUT_IRQ_MASK_MASK        0x00000002
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS            0x00f4
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_SHIFT 0
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_TRANS_TIMEOUT_IRQ_STATUS_MASK  0x00000001
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_SHIFT   1
#define VEU_SYS_TOP_LBUS_TIMEOUT_IRQ_INT_STATUS_LBUS_RD_TIMEOUT_IRQ_STATUS_MASK    0x00000002
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN                       0x0100
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_SHIFT                        0
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_CTL_PCLK_AUTO_EN_MASK                         0x00000001
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_SHIFT                        1
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_INT_PCLK_AUTO_EN_MASK                         0x00000002
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_VEUPIPE_PCLK_AUTO_EN_SHIFT                    2
#define VEU_SYS_TOP_PCLK_CFG_AUTO_EN_VEUPIPE_PCLK_AUTO_EN_MASK                     0x00000004
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN                       0x0104
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_SHIFT                0
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CTL_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000001
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_SHIFT                1
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_CMD_CDCSYNC_MCLK_AUTO_EN_MASK                 0x00000002
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_SHIFT               2
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_MASK                0x00000004
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_WB_CDCSYNC_MCLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_MCLK_CDC_AUTO_EN_WB_CDCSYNC_MCLK_AUTO_EN_MASK                  0x00000008
#define VEU_SYS_TOP_MCLK_AUTO_EN                           0x0108
#define VEU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_MCLK_AUTO_EN_CTL_MCLK_AUTO_EN_MASK                             0x00000001
#define VEU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_SHIFT                            1
#define VEU_SYS_TOP_MCLK_AUTO_EN_CMD_MCLK_AUTO_EN_MASK                             0x00000002
#define VEU_SYS_TOP_MCLK_AUTO_EN_VEUPIPE_MCLK_AUTO_EN_SHIFT                        2
#define VEU_SYS_TOP_MCLK_AUTO_EN_VEUPIPE_MCLK_AUTO_EN_MASK                         0x00000004
#define VEU_SYS_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_SHIFT                         3
#define VEU_SYS_TOP_MCLK_AUTO_EN_WB_TOP_MCLK_AUTO_EN_MASK                          0x00000008
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN                       0x0110
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_SHIFT                    0
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_CMD_ACLK_CFG_AUTO_EN_MASK                     0x00000001
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_RDMA_ACLK_CFG_AUTO_EN_SHIFT                   1
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_RDMA_ACLK_CFG_AUTO_EN_MASK                    0x00000002
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_WB_ACLK_CFG_AUTO_EN_SHIFT                     2
#define VEU_SYS_TOP_ACLK_CFG_AUTO_EN_WB_ACLK_CFG_AUTO_EN_MASK                      0x00000004
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN                       0x0114
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_SHIFT                0
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CTL_CDCSYNC_ACLK_AUTO_EN_MASK                 0x00000001
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_SHIFT                1
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_CMD_CDCSYNC_ACLK_AUTO_EN_MASK                 0x00000002
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_SHIFT               2
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_MASK                0x00000004
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_WB_CDCSYNC_ACLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_ACLK_CDC_AUTO_EN_WB_CDCSYNC_ACLK_AUTO_EN_MASK                  0x00000008
#define VEU_SYS_TOP_ACLK_AUTO_EN                           0x0118
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMD_ACLK_AUTO_EN_MASK                             0x00000001
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMDLIST_RORDER_ACLK_AUTO_EN_SHIFT                 1
#define VEU_SYS_TOP_ACLK_AUTO_EN_CMDLIST_RORDER_ACLK_AUTO_EN_MASK                  0x00000002
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_ACLK_AUTO_EN_SHIFT                           2
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_ACLK_AUTO_EN_MASK                            0x00000004
#define VEU_SYS_TOP_ACLK_AUTO_EN_ARB_ACLK_AUTO_EN_SHIFT                            3
#define VEU_SYS_TOP_ACLK_AUTO_EN_ARB_ACLK_AUTO_EN_MASK                             0x00000008
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_SHIFT                      4
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_MASK                       0x00000010
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_ACLK_AUTO_EN_SHIFT                             5
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_ACLK_AUTO_EN_MASK                              0x00000020
#define VEU_SYS_TOP_ACLK_AUTO_EN_MMU_TOP_ACLK_AUTO_EN_SHIFT                        6
#define VEU_SYS_TOP_ACLK_AUTO_EN_MMU_TOP_ACLK_AUTO_EN_MASK                         0x00000040
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU_ACLK_AUTO_EN_SHIFT                   7
#define VEU_SYS_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU_ACLK_AUTO_EN_MASK                    0x00000080
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_MMU_TBU_ACLK_AUTO_EN_SHIFT                     8
#define VEU_SYS_TOP_ACLK_AUTO_EN_WB_MMU_TBU_ACLK_AUTO_EN_MASK                      0x00000100
#define VEU_SYS_TOP_ACLK_AUTO_EN_SMMU_TBU_ACLK_AUTO_EN_SHIFT                       9
#define VEU_SYS_TOP_ACLK_AUTO_EN_SMMU_TBU_ACLK_AUTO_EN_MASK                        0x00000200
#define VEU_SYS_TOP_IP_CLK_EN                              0x0130
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_SHIFT                            0
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_PCTL_AUTO_EN_MASK                             0x0000007f
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_SHIFT                            7
#define VEU_SYS_TOP_IP_CLK_EN_IP_CLK_MCTL_AUTO_EN_MASK                             0x00000080
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_SHIFT                        8
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_PCLK_CTL_AUTO_EN_MASK                         0x00000100
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_SHIFT                        9
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CFG_AUTO_EN_MASK                         0x00000200
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_SHIFT                        10
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CTL_AUTO_EN_MASK                         0x00000400
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_SHIFT                         11
#define VEU_SYS_TOP_IP_CLK_EN_IP_CMD_ACLK_CH_AUTO_EN_MASK                          0x00000800
#define VEU_SYS_TOP_DMA_CLK_EN                             0x0134
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_SHIFT                          0
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_MASK                           0x0000ffff
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_DBG_CG_EN_SHIFT                        16
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_ACLK_DBG_CG_EN_MASK                         0x00010000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_SHIFT                 17
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_MASK                  0x00020000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_SHIFT                 18
#define VEU_SYS_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_MASK                  0x00040000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_MCLK_AUTO_EN_SHIFT                            19
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_MCLK_AUTO_EN_MASK                             0x00080000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_ACLK_AUTO_EN_SHIFT                            20
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_ACLK_AUTO_EN_MASK                             0x00100000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_MCLK_AUTO_EN_SHIFT                    21
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_MCLK_AUTO_EN_MASK                     0x00200000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_ACLK_AUTO_EN_SHIFT                    22
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CDCSYNC_ACLK_AUTO_EN_MASK                     0x00400000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CORE_ACLK_CFG_AUTO_EN_SHIFT                   23
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_CORE_ACLK_CFG_AUTO_EN_MASK                    0x00800000
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_TPC_ACLK_CFG_AUTO_EN_SHIFT                    24
#define VEU_SYS_TOP_DMA_CLK_EN_IP_WB_TPC_ACLK_CFG_AUTO_EN_MASK                     0x01000000
#define VEU_SYS_TOP_LBUS_AUTO_EN                           0x0144
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_SHIFT             0
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_PCLK_AUTO_EN_MASK              0x00000001
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_SHIFT             1
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_CMDLIST_ACLK_AUTO_EN_MASK              0x00000002
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_PCLK_AUTO_EN_SHIFT                 2
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_PCLK_AUTO_EN_MASK                  0x00000004
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_ACLK_AUTO_EN_SHIFT                 3
#define VEU_SYS_TOP_LBUS_AUTO_EN_LBUS_ASYNC_DMA_ACLK_AUTO_EN_MASK                  0x00000008
#define VEU_SYS_TOP_CLK_GT_EN                              0x0150
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_MCLK_GT_EN_SHIFT                     0
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_MCLK_GT_EN_MASK                      0x00000001
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_ACLK_GT_EN_SHIFT                     1
#define VEU_SYS_TOP_CLK_GT_EN_DPU_VEU_CDCSYNC_ACLK_GT_EN_MASK                      0x00000002
#define VEU_SYS_TOP_CLK_GT_BYPASS                          0x0158
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_MCLK_GT_BYPASS_SHIFT             0
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_MCLK_GT_BYPASS_MASK              0x00000001
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_ACLK_GT_BYPASS_SHIFT             1
#define VEU_SYS_TOP_CLK_GT_BYPASS_DPU_VEU_CDCSYNC_ACLK_GT_BYPASS_MASK              0x00000002
#define VEU_SYS_TOP_CLK_CG_EN                              0x0160
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_SHIFT                         0
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_MCLK_CG_EN_MASK                          0x00000001
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_SHIFT                         1
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_MCLK_CG_EN_MASK                          0x00000002
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_MCLK_CG_EN_SHIFT                        2
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_MCLK_CG_EN_MASK                         0x00000004
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_MCLK_CG_EN_SHIFT                          3
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_MCLK_CG_EN_MASK                           0x00000008
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_SHIFT                         4
#define VEU_SYS_TOP_CLK_CG_EN_CTL_CDCSYNC_ACLK_CG_EN_MASK                          0x00000010
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_SHIFT                         5
#define VEU_SYS_TOP_CLK_CG_EN_CMD_CDCSYNC_ACLK_CG_EN_MASK                          0x00000020
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_ACLK_CG_EN_SHIFT                        6
#define VEU_SYS_TOP_CLK_CG_EN_RDMA_CDCSYNC_ACLK_CG_EN_MASK                         0x00000040
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_ACLK_CG_EN_SHIFT                          7
#define VEU_SYS_TOP_CLK_CG_EN_WB_CDCSYNC_ACLK_CG_EN_MASK                           0x00000080
#define VEU_SYS_TOP_ACT_EXT_TIME0                          0x0180
#define VEU_SYS_TOP_ACT_EXT_TIME0_ACT_EXT_TIME_MCLK_SHIFT                          10
#define VEU_SYS_TOP_ACT_EXT_TIME0_ACT_EXT_TIME_MCLK_MASK                           0x000ffc00
#define VEU_SYS_TOP_ACT_EXT_TIME1                          0x0184
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_CFG_SHIFT                      0
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_CFG_MASK                       0x000003ff
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_SHIFT                          10
#define VEU_SYS_TOP_ACT_EXT_TIME1_ACT_EXT_TIME_ACLK_MASK                           0x000ffc00
#define VEU_SYS_TOP_PIPE_PCLK_EN                           0x01c0
#define VEU_SYS_TOP_PIPE_PCLK_EN_IP_VEU_PQ_PCLK_AUTO_EN_SHIFT                      0
#define VEU_SYS_TOP_PIPE_PCLK_EN_IP_VEU_PQ_PCLK_AUTO_EN_MASK                       0x0000000f
#define VEU_SYS_TOP_PIPE_MCLK_EN                           0x01c4
#define VEU_SYS_TOP_PIPE_MCLK_EN_IP_VEU_PQ_MCLK_AUTO_EN_SHIFT                      0
#define VEU_SYS_TOP_PIPE_MCLK_EN_IP_VEU_PQ_MCLK_AUTO_EN_MASK                       0x00000fff
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG                      0x0230
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_SHIFT                       0
#define VEU_SYS_TOP_DMMU_REG_SECU_CFG_TOP_DMMU_SECU_EN_MASK                        0x00000001
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM                        0x0270
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_SHIFT                              0
#define VEU_SYS_TOP_MEM_LP_EXIT_NUM_SD_EXIT_NUM_MASK                               0x000000ff
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE                     0x0280
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE_IDLE_FLAG_VEU_CORE_SHIFT                    0
#define VEU_SYS_TOP_IDLE_FLAG_VEU_CORE_IDLE_FLAG_VEU_CORE_MASK                     0x00000001
#define VEU_SYS_TOP_PART_TP_SEL_VEU                        0x0300
#define VEU_SYS_TOP_PART_TP_SEL_VEU_PART_TP_SEL_SHIFT                              0
#define VEU_SYS_TOP_PART_TP_SEL_VEU_PART_TP_SEL_MASK                               0x000000ff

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

#define VEU_SYS_TOP_DUMMY_4(base)             base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1;
        unsigned int reserved_0     : 31;
    } reg;
} veu_sys_top_reg_default_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1;
        unsigned int reserved_0     : 31;
    } reg;
} veu_sys_top_reg_default_se_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1;
        unsigned int vsync_update_en :  1;
        unsigned int shadow_read_en  :  1;
        unsigned int reserved_0      : 29;
    } reg;
} veu_sys_top_reload_en_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1;
        unsigned int vsync_update_en_se :  1;
        unsigned int shadow_read_en_se  :  1;
        unsigned int reserved_0         : 29;
    } reg;
} veu_sys_top_reload_en_se_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1;
        unsigned int reserved_0         : 31;
    } reg;
} veu_sys_top_force_pulse_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1;
        unsigned int reserved_0            : 31;
    } reg;
} veu_sys_top_force_pulse_se_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} veu_sys_top_secu_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      :  8;
        unsigned int rov_1      :  8;
        unsigned int rov_2      :  8;
        unsigned int rov_3      :  8;
    } reg;
} veu_sys_top_version_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1;
        unsigned int reserved_0           : 31;
    } reg;
} veu_sys_top_top_lbus_err_irq_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_raw :  1;
        unsigned int reserved_0           : 31;
    } reg;
} veu_sys_top_top_lbus_err_irq_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_mask :  1;
        unsigned int reserved_0            : 31;
    } reg;
} veu_sys_top_top_lbus_err_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_status :  1;
        unsigned int reserved_0              : 31;
    } reg;
} veu_sys_top_top_lbus_err_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_lbus_err_int_addr : 32;
    } reg;
} veu_sys_top_top_lbus_err_int_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int strb_lbus_err_addr : 32;
    } reg;
} veu_sys_top_strb_lbus_err_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_timeout_cycle :  8;
        unsigned int lbus_timeout_en    :  1;
        unsigned int reserved_0         : 23;
    } reg;
} veu_sys_top_lbus_timeout_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_clr :  1;
        unsigned int lbus_rd_timeout_clr    :  1;
        unsigned int reserved_0             : 30;
    } reg;
} veu_sys_top_lbus_timeout_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_addr : 32;
    } reg;
} veu_sys_top_lbus_trans_timeout_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_rd_timeout_addr : 32;
    } reg;
} veu_sys_top_lbus_rd_timeout_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_irq_mask :  1;
        unsigned int lbus_rd_timeout_irq_mask    :  1;
        unsigned int reserved_0                  : 30;
    } reg;
} veu_sys_top_lbus_timeout_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_trans_timeout_irq_status :  1;
        unsigned int lbus_rd_timeout_irq_status    :  1;
        unsigned int reserved_0                    : 30;
    } reg;
} veu_sys_top_lbus_timeout_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_pclk_auto_en     :  1;
        unsigned int int_pclk_auto_en     :  1;
        unsigned int veupipe_pclk_auto_en :  1;
        unsigned int reserved_0           : 29;
    } reg;
} veu_sys_top_pclk_cfg_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_auto_en  :  1;
        unsigned int cmd_cdcsync_mclk_auto_en  :  1;
        unsigned int rdma_cdcsync_mclk_auto_en :  1;
        unsigned int wb_cdcsync_mclk_auto_en   :  1;
        unsigned int reserved_0                : 28;
    } reg;
} veu_sys_top_mclk_cdc_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_mclk_auto_en     :  1;
        unsigned int cmd_mclk_auto_en     :  1;
        unsigned int veupipe_mclk_auto_en :  1;
        unsigned int wb_top_mclk_auto_en  :  1;
        unsigned int reserved_0           : 28;
    } reg;
} veu_sys_top_mclk_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_cfg_auto_en  :  1;
        unsigned int rdma_aclk_cfg_auto_en :  1;
        unsigned int wb_aclk_cfg_auto_en   :  1;
        unsigned int reserved_0            : 29;
    } reg;
} veu_sys_top_aclk_cfg_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_aclk_auto_en  :  1;
        unsigned int cmd_cdcsync_aclk_auto_en  :  1;
        unsigned int rdma_cdcsync_aclk_auto_en :  1;
        unsigned int wb_cdcsync_aclk_auto_en   :  1;
        unsigned int reserved_0                : 28;
    } reg;
} veu_sys_top_aclk_cdc_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_aclk_auto_en            :  1;
        unsigned int cmdlist_rorder_aclk_auto_en :  1;
        unsigned int rdma_aclk_auto_en           :  1;
        unsigned int arb_aclk_auto_en            :  1;
        unsigned int rdma_lbuf_aclk_auto_en      :  1;
        unsigned int wb_aclk_auto_en             :  1;
        unsigned int mmu_top_aclk_auto_en        :  1;
        unsigned int rdma_mmu_tbu_aclk_auto_en   :  1;
        unsigned int wb_mmu_tbu_aclk_auto_en     :  1;
        unsigned int smmu_tbu_aclk_auto_en       :  1;
        unsigned int reserved_0                  : 22;
    } reg;
} veu_sys_top_aclk_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_clk_pctl_auto_en     :  7;
        unsigned int ip_clk_mctl_auto_en     :  1;
        unsigned int ip_cmd_pclk_ctl_auto_en :  1;
        unsigned int ip_cmd_aclk_cfg_auto_en :  1;
        unsigned int ip_cmd_aclk_ctl_auto_en :  1;
        unsigned int ip_cmd_aclk_ch_auto_en  :  1;
        unsigned int reserved_0              : 20;
    } reg;
} veu_sys_top_ip_clk_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rdma_aclk_auto_en          : 16;
        unsigned int ip_rdma_aclk_dbg_cg_en        :  1;
        unsigned int ip_rdma_cdc_sync_mclk_auto_en :  1;
        unsigned int ip_rdma_cdc_sync_aclk_auto_en :  1;
        unsigned int ip_wb_mclk_auto_en            :  1;
        unsigned int ip_wb_aclk_auto_en            :  1;
        unsigned int ip_wb_cdcsync_mclk_auto_en    :  1;
        unsigned int ip_wb_cdcsync_aclk_auto_en    :  1;
        unsigned int ip_wb_core_aclk_cfg_auto_en   :  1;
        unsigned int ip_wb_tpc_aclk_cfg_auto_en    :  1;
        unsigned int reserved_0                    :  7;
    } reg;
} veu_sys_top_dma_clk_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_async_cmdlist_pclk_auto_en :  1;
        unsigned int lbus_async_cmdlist_aclk_auto_en :  1;
        unsigned int lbus_async_dma_pclk_auto_en     :  1;
        unsigned int lbus_async_dma_aclk_auto_en     :  1;
        unsigned int reserved_0                      : 28;
    } reg;
} veu_sys_top_lbus_auto_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_veu_cdcsync_mclk_gt_en :  1;
        unsigned int dpu_veu_cdcsync_aclk_gt_en :  1;
        unsigned int reserved_0                 : 30;
    } reg;
} veu_sys_top_clk_gt_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_veu_cdcsync_mclk_gt_bypass :  1;
        unsigned int dpu_veu_cdcsync_aclk_gt_bypass :  1;
        unsigned int reserved_0                     : 30;
    } reg;
} veu_sys_top_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_cdcsync_mclk_cg_en  :  1;
        unsigned int cmd_cdcsync_mclk_cg_en  :  1;
        unsigned int rdma_cdcsync_mclk_cg_en :  1;
        unsigned int wb_cdcsync_mclk_cg_en   :  1;
        unsigned int ctl_cdcsync_aclk_cg_en  :  1;
        unsigned int cmd_cdcsync_aclk_cg_en  :  1;
        unsigned int rdma_cdcsync_aclk_cg_en :  1;
        unsigned int wb_cdcsync_aclk_cg_en   :  1;
        unsigned int reserved_0              : 24;
    } reg;
} veu_sys_top_clk_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0        : 10;
        unsigned int act_ext_time_mclk : 10;
        unsigned int reserved_1        : 12;
    } reg;
} veu_sys_top_act_ext_time0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int act_ext_time_aclk_cfg : 10;
        unsigned int act_ext_time_aclk     : 10;
        unsigned int reserved_0            : 12;
    } reg;
} veu_sys_top_act_ext_time1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_veu_pq_pclk_auto_en :  4;
        unsigned int reserved_0             : 28;
    } reg;
} veu_sys_top_pipe_pclk_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_veu_pq_mclk_auto_en : 12;
        unsigned int reserved_0             : 20;
    } reg;
} veu_sys_top_pipe_mclk_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int top_dmmu_secu_en :  1;
        unsigned int reserved_0       : 31;
    } reg;
} veu_sys_top_dmmu_reg_secu_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sd_exit_num :  8;
        unsigned int reserved_0  : 24;
    } reg;
} veu_sys_top_mem_lp_exit_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_veu_core :  1;
        unsigned int reserved_0         : 31;
    } reg;
} veu_sys_top_idle_flag_veu_core_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int part_tp_sel :  8;
        unsigned int reserved_0  : 24;
    } reg;
} veu_sys_top_part_tp_sel_veu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dummy_0    : 32;
    } reg;
} veu_sys_top_dummy_0_t;

#endif
