/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_p1h0_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 16KiB
 * GenerateDate : 2025-02-18 19:19:39
 * author/date  : 2024.11.11/zhangyihang1
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_P1H0_TOP_REGIF_H__
#define __DPU_P1H0_TOP_REGIF_H__

#define DPU_P1H0_TOP_REG_DEFAULT_NS                      0x0000
#define DPU_P1H0_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT              0 /* reg_default_ns, W1P, 1 bit */
#define DPU_P1H0_TOP_REG_DEFAULT_SE                      0x0004
#define DPU_P1H0_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT              0 /* reg_default_se, W1P, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_NS                        0x000c
#define DPU_P1H0_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT               0
#define DPU_P1H0_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT               1
#define DPU_P1H0_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                2
#define DPU_P1H0_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                 0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_SE                        0x0010
#define DPU_P1H0_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT            0
#define DPU_P1H0_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK             0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT            1
#define DPU_P1H0_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK             0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_P1H0_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT             2
#define DPU_P1H0_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK              0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_P1H0_TOP_FORCE_PULSE                         0x0014
#define DPU_P1H0_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT             0 /* force_update_pulse, W1P, 1 bit */
#define DPU_P1H0_TOP_FORCE_PULSE_SE                      0x0018
#define DPU_P1H0_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT       0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_P1H0_TOP_SECU_EN                             0x001c
#define DPU_P1H0_TOP_SECU_EN_SECU_EN_SHIFT                            0
#define DPU_P1H0_TOP_SECU_EN_SECU_EN_MASK                             0x00000001 /* secu_en, RW, 1 bit */
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_RAW                0x0020
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT      0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_FORCE              0x0024
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT    0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_MASK               0x0028
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT    0
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK     0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_STATUS             0x002c
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT 0
#define DPU_P1H0_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK  0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_P1H0_TOP_LBUS_ERR_INT_ADDR                   0x0030
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN                    0x0100
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE0_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE0_PCLK_AUTO_EN_MASK      0x00000001 /* prepipe0_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE1_PCLK_AUTO_EN_SHIFT     1
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE1_PCLK_AUTO_EN_MASK      0x00000002 /* prepipe1_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE2_PCLK_AUTO_EN_SHIFT     2
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE2_PCLK_AUTO_EN_MASK      0x00000004 /* prepipe2_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE3_PCLK_AUTO_EN_SHIFT     3
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE3_PCLK_AUTO_EN_MASK      0x00000008 /* prepipe3_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE4_PCLK_AUTO_EN_SHIFT     4
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE4_PCLK_AUTO_EN_MASK      0x00000010 /* prepipe4_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE5_PCLK_AUTO_EN_SHIFT     5
#define DPU_P1H0_TOP_PCLK_CFG_AUTO_EN_PREPIPE5_PCLK_AUTO_EN_MASK      0x00000020 /* prepipe5_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_CDC_AUTO_EN                    0x0104
#define DPU_P1H0_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_SHIFT 0
#define DPU_P1H0_TOP_MCLK_CDC_AUTO_EN_RDMA_CDCSYNC_MCLK_AUTO_EN_MASK  0x00000001 /* rdma_cdcsync_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN                        0x0108
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE0_MCLK_AUTO_EN_SHIFT         0
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE0_MCLK_AUTO_EN_MASK          0x00000001 /* prepipe0_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE1_MCLK_AUTO_EN_SHIFT         1
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE1_MCLK_AUTO_EN_MASK          0x00000002 /* prepipe1_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE2_MCLK_AUTO_EN_SHIFT         2
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE2_MCLK_AUTO_EN_MASK          0x00000004 /* prepipe2_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE3_MCLK_AUTO_EN_SHIFT         3
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE3_MCLK_AUTO_EN_MASK          0x00000008 /* prepipe3_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE4_MCLK_AUTO_EN_SHIFT         4
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE4_MCLK_AUTO_EN_MASK          0x00000010 /* prepipe4_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE5_MCLK_AUTO_EN_SHIFT         5
#define DPU_P1H0_TOP_MCLK_AUTO_EN_PREPIPE5_MCLK_AUTO_EN_MASK          0x00000020 /* prepipe5_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN                      0x010c
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE0_MIXCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE0_MIXCLK_AUTO_EN_MASK      0x00000001 /* prepipe0_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE1_MIXCLK_AUTO_EN_SHIFT     1
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE1_MIXCLK_AUTO_EN_MASK      0x00000002 /* prepipe1_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE2_MIXCLK_AUTO_EN_SHIFT     2
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE2_MIXCLK_AUTO_EN_MASK      0x00000004 /* prepipe2_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE3_MIXCLK_AUTO_EN_SHIFT     3
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE3_MIXCLK_AUTO_EN_MASK      0x00000008 /* prepipe3_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE4_MIXCLK_AUTO_EN_SHIFT     4
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE4_MIXCLK_AUTO_EN_MASK      0x00000010 /* prepipe4_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE5_MIXCLK_AUTO_EN_SHIFT     5
#define DPU_P1H0_TOP_MIXCLK_AUTO_EN_PREPIPE5_MIXCLK_AUTO_EN_MASK      0x00000020 /* prepipe5_mixclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_CDC_AUTO_EN                    0x0114
#define DPU_P1H0_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_SHIFT 0
#define DPU_P1H0_TOP_ACLK_CDC_AUTO_EN_RDMA_CDCSYNC_ACLK_AUTO_EN_MASK  0x00000001 /* rdma_cdcsync_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN                        0x0118
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA0_ACLK_AUTO_EN_SHIFT            0
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA0_ACLK_AUTO_EN_MASK             0x00000001 /* rdma0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA1_ACLK_AUTO_EN_SHIFT            1
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA1_ACLK_AUTO_EN_MASK             0x00000002 /* rdma1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA2_ACLK_AUTO_EN_SHIFT            2
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA2_ACLK_AUTO_EN_MASK             0x00000004 /* rdma2_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA3_ACLK_AUTO_EN_SHIFT            3
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA3_ACLK_AUTO_EN_MASK             0x00000008 /* rdma3_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA4_ACLK_AUTO_EN_SHIFT            4
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA4_ACLK_AUTO_EN_MASK             0x00000010 /* rdma4_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA5_ACLK_AUTO_EN_SHIFT            5
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA5_ACLK_AUTO_EN_MASK             0x00000020 /* rdma5_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB0_ACLK_AUTO_EN_SHIFT             6
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB0_ACLK_AUTO_EN_MASK              0x00000040 /* arb0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB1_ACLK_AUTO_EN_SHIFT             7
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB1_ACLK_AUTO_EN_MASK              0x00000080 /* arb1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB2_ACLK_AUTO_EN_SHIFT             8
#define DPU_P1H0_TOP_ACLK_AUTO_EN_ARB2_ACLK_AUTO_EN_MASK              0x00000100 /* arb2_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_SHIFT        9
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_LBUF_ACLK_AUTO_EN_MASK         0x00000200 /* rdma_lbuf_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TOP_ACLK_AUTO_EN_SHIFT     10
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TOP_ACLK_AUTO_EN_MASK      0x00000400 /* rdma_mmu_top_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU0_ACLK_AUTO_EN_SHIFT    11
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU0_ACLK_AUTO_EN_MASK     0x00000800 /* rdma_mmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU1_ACLK_AUTO_EN_SHIFT    12
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU1_ACLK_AUTO_EN_MASK     0x00001000 /* rdma_mmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU2_ACLK_AUTO_EN_SHIFT    13
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU2_ACLK_AUTO_EN_MASK     0x00002000 /* rdma_mmu_tbu2_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU3_ACLK_AUTO_EN_SHIFT    14
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU3_ACLK_AUTO_EN_MASK     0x00004000 /* rdma_mmu_tbu3_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU4_ACLK_AUTO_EN_SHIFT    15
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU4_ACLK_AUTO_EN_MASK     0x00008000 /* rdma_mmu_tbu4_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU5_ACLK_AUTO_EN_SHIFT    16
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU5_ACLK_AUTO_EN_MASK     0x00010000 /* rdma_mmu_tbu5_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU6_ACLK_AUTO_EN_SHIFT    17
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU6_ACLK_AUTO_EN_MASK     0x00020000 /* rdma_mmu_tbu6_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU7_ACLK_AUTO_EN_SHIFT    18
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU7_ACLK_AUTO_EN_MASK     0x00040000 /* rdma_mmu_tbu7_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU8_ACLK_AUTO_EN_SHIFT    19
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU8_ACLK_AUTO_EN_MASK     0x00080000 /* rdma_mmu_tbu8_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU9_ACLK_AUTO_EN_SHIFT    20
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU9_ACLK_AUTO_EN_MASK     0x00100000 /* rdma_mmu_tbu9_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU10_ACLK_AUTO_EN_SHIFT   21
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU10_ACLK_AUTO_EN_MASK    0x00200000 /* rdma_mmu_tbu10_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU11_ACLK_AUTO_EN_SHIFT   22
#define DPU_P1H0_TOP_ACLK_AUTO_EN_RDMA_MMU_TBU11_ACLK_AUTO_EN_MASK    0x00400000 /* rdma_mmu_tbu11_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_SMMU_TBU0_ACLK_AUTO_EN_SHIFT        23
#define DPU_P1H0_TOP_ACLK_AUTO_EN_SMMU_TBU0_ACLK_AUTO_EN_MASK         0x00800000 /* smmu_tbu0_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_ACLK_AUTO_EN_SMMU_TBU1_ACLK_AUTO_EN_SHIFT        24
#define DPU_P1H0_TOP_ACLK_AUTO_EN_SMMU_TBU1_ACLK_AUTO_EN_MASK         0x01000000 /* smmu_tbu1_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN                          0x0134
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_SHIFT            0
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_ACLK_AUTO_EN_MASK             0x0000ffff /* ip_rdma_aclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_PATH_CFG_ACLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_PATH_CFG_ACLK_AUTO_EN_MASK    0x003f0000 /* ip_rdma_path_cfg_aclk_auto_en, RW, 6 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_PATH_CFG_PCLK_AUTO_EN_SHIFT   22
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_PATH_CFG_PCLK_AUTO_EN_MASK    0x00400000 /* ip_rdma_path_cfg_pclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CFG_SYNC_ACLK_AUTO_EN_SHIFT   23
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CFG_SYNC_ACLK_AUTO_EN_MASK    0x00800000 /* ip_rdma_cfg_sync_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_DBG_ACLK_CG_EN_SHIFT          24
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_DBG_ACLK_CG_EN_MASK           0x01000000 /* ip_rdma_dbg_aclk_cg_en, RW, 1 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_SHIFT   25
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_MCLK_AUTO_EN_MASK    0x02000000 /* ip_rdma_cdc_sync_mclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_SHIFT   26
#define DPU_P1H0_TOP_DMA_CLK_EN_IP_RDMA_CDC_SYNC_ACLK_AUTO_EN_MASK    0x04000000 /* ip_rdma_cdc_sync_aclk_auto_en, RW, 1 bit */
#define DPU_P1H0_TOP_PIPE0_PCLK_EN                       0x01c0
#define DPU_P1H0_TOP_PIPE0_PCLK_EN_IP_PREPIPE0_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE0_PCLK_EN_IP_PREPIPE0_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe0_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE0_MCLK_EN                       0x01c4
#define DPU_P1H0_TOP_PIPE0_MCLK_EN_IP_PREPIPE0_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE0_MCLK_EN_IP_PREPIPE0_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe0_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE0_MCLK_EN_IP_PREPIPE0_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE0_MCLK_EN_IP_PREPIPE0_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe0_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PIPE1_PCLK_EN                       0x01c8
#define DPU_P1H0_TOP_PIPE1_PCLK_EN_IP_PREPIPE1_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE1_PCLK_EN_IP_PREPIPE1_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe1_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE1_MCLK_EN                       0x01cc
#define DPU_P1H0_TOP_PIPE1_MCLK_EN_IP_PREPIPE1_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE1_MCLK_EN_IP_PREPIPE1_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe1_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE1_MCLK_EN_IP_PREPIPE1_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE1_MCLK_EN_IP_PREPIPE1_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe1_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PIPE2_PCLK_EN                       0x01d0
#define DPU_P1H0_TOP_PIPE2_PCLK_EN_IP_PREPIPE2_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE2_PCLK_EN_IP_PREPIPE2_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe2_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE2_MCLK_EN                       0x01d4
#define DPU_P1H0_TOP_PIPE2_MCLK_EN_IP_PREPIPE2_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE2_MCLK_EN_IP_PREPIPE2_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe2_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE2_MCLK_EN_IP_PREPIPE2_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE2_MCLK_EN_IP_PREPIPE2_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe2_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PIPE3_PCLK_EN                       0x01d8
#define DPU_P1H0_TOP_PIPE3_PCLK_EN_IP_PREPIPE3_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE3_PCLK_EN_IP_PREPIPE3_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe3_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE3_MCLK_EN                       0x01dc
#define DPU_P1H0_TOP_PIPE3_MCLK_EN_IP_PREPIPE3_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE3_MCLK_EN_IP_PREPIPE3_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe3_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE3_MCLK_EN_IP_PREPIPE3_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE3_MCLK_EN_IP_PREPIPE3_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe3_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PIPE4_PCLK_EN                       0x01e0
#define DPU_P1H0_TOP_PIPE4_PCLK_EN_IP_PREPIPE4_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE4_PCLK_EN_IP_PREPIPE4_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe4_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE4_MCLK_EN                       0x01e4
#define DPU_P1H0_TOP_PIPE4_MCLK_EN_IP_PREPIPE4_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE4_MCLK_EN_IP_PREPIPE4_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe4_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE4_MCLK_EN_IP_PREPIPE4_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE4_MCLK_EN_IP_PREPIPE4_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe4_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PIPE5_PCLK_EN                       0x01e8
#define DPU_P1H0_TOP_PIPE5_PCLK_EN_IP_PREPIPE5_PCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE5_PCLK_EN_IP_PREPIPE5_PCLK_AUTO_EN_MASK      0x00000fff /* ip_prepipe5_pclk_auto_en, RW, 12 bit */
#define DPU_P1H0_TOP_PIPE5_MCLK_EN                       0x01ec
#define DPU_P1H0_TOP_PIPE5_MCLK_EN_IP_PREPIPE5_MCLK_AUTO_EN_SHIFT     0
#define DPU_P1H0_TOP_PIPE5_MCLK_EN_IP_PREPIPE5_MCLK_AUTO_EN_MASK      0x0000ffff /* ip_prepipe5_mclk_auto_en, RW, 16 bit */
#define DPU_P1H0_TOP_PIPE5_MCLK_EN_IP_PREPIPE5_MIXCLK_AUTO_EN_SHIFT   16
#define DPU_P1H0_TOP_PIPE5_MCLK_EN_IP_PREPIPE5_MIXCLK_AUTO_EN_MASK    0x00070000 /* ip_prepipe5_mixclk_auto_en, RW, 3 bit */
#define DPU_P1H0_TOP_PART_TP_SEL_P1H0                    0x0300
#define DPU_P1H0_TOP_PART_TP_SEL_P1H0_PART_TP_SEL_SHIFT               0
#define DPU_P1H0_TOP_PART_TP_SEL_P1H0_PART_TP_SEL_MASK                0x000000ff /* part_tp_sel, RW, 8 bit */
#define DPU_P1H0_TOP_PART_TC_SEL0_P1H0                   0x0304
#define DPU_P1H0_TOP_PART_TC_SEL1_P1H0                   0x0308  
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
#define DPU_P1H0_TOP_DUMMY_4(base)              base + 0x00
/* <--- part 'DUMMY' declare */


/**
  * @union       dpu_p1h0_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_reg_default_ns_t;
/**
  * @union       dpu_p1h0_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_reg_default_se_t;
/**
  * @union       dpu_p1h0_top_reload_en_ns_t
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
} dpu_p1h0_top_reload_en_ns_t;
/**
  * @union       dpu_p1h0_top_reload_en_se_t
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
} dpu_p1h0_top_reload_en_se_t;
/**
  * @union       dpu_p1h0_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_force_pulse_t;
/**
  * @union       dpu_p1h0_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_force_pulse_se_t;
/**
  * @union       dpu_p1h0_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_secu_en_t;
/**
  * @union       dpu_p1h0_top_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_p1h0_top_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_p1h0_top_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全操作访问安全寄存器的lbus_err中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_p1h0_top_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       FRMS4类型中断，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1S，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全操作访问安全寄存器的lbus_err中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_p1h0_top_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_p1h0_top_lbus_err_int_addr_t;
/**
  * @union       dpu_p1h0_top_pclk_cfg_auto_en_t
  * @address     0x0100
  * @brief       PCLK_CFG_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe0_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe1_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe2_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe3_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe4_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe5_pclk_auto_en :  1; /* RW, reset: 0x0, 配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0            : 26; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pclk_cfg_auto_en_t;
/**
  * @union       dpu_p1h0_top_mclk_cdc_auto_en_t
  * @address     0x0104
  * @brief       MCLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_cdcsync_mclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_mclk_cdc_auto_en_t;
/**
  * @union       dpu_p1h0_top_mclk_auto_en_t
  * @address     0x0108
  * @brief       MCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe0_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe1_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe2_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe3_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe4_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe5_mclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0            : 26; /* NA, reserved */
    } reg;
} dpu_p1h0_top_mclk_auto_en_t;
/**
  * @union       dpu_p1h0_top_mixclk_auto_en_t
  * @address     0x010c
  * @brief       MIXCLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int prepipe0_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe1_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe2_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe3_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe4_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int prepipe5_mixclk_auto_en :  1; /* RW, reset: 0x0, 算法IP工作和配置时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0              : 26; /* NA, reserved */
    } reg;
} dpu_p1h0_top_mixclk_auto_en_t;
/**
  * @union       dpu_p1h0_top_aclk_cdc_auto_en_t
  * @address     0x0114
  * @brief       ACLK_CDC_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_cdcsync_aclk_auto_en :  1; /* RW, reset: 0x0, 跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_p1h0_top_aclk_cdc_auto_en_t;
/**
  * @union       dpu_p1h0_top_aclk_auto_en_t
  * @address     0x0118
  * @brief       ACLK_AUTO_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma0_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma1_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma2_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma3_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma4_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma5_aclk_auto_en          :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb0_aclk_auto_en           :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb1_aclk_auto_en           :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int arb2_aclk_auto_en           :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_lbuf_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_top_aclk_auto_en   :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu0_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu1_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu2_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu3_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu4_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu5_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu6_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu7_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu8_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu9_aclk_auto_en  :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu10_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int rdma_mmu_tbu11_aclk_auto_en :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int smmu_tbu0_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int smmu_tbu1_aclk_auto_en      :  1; /* RW, reset: 0x0, 工作时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                  :  7; /* NA, reserved */
    } reg;
} dpu_p1h0_top_aclk_auto_en_t;
/**
  * @union       dpu_p1h0_top_dma_clk_en_t
  * @address     0x0134
  * @brief       DMA_CLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rdma_aclk_auto_en          : 16; /* RW, reset: 0x0000, IP内部工作时钟硬件自动门控使能\nbit15~14 not use\nbit13：reorder_mem\nbit12：dmmu\nbit11：arb\nbit10：rdma_share_mem\nbit9：reorder\nbit8：output_ctl\nbit7：data_convert\nbit6: y_arb_gen\nbit5:rotate_regmem0/1\nbit4:fdc_mem\nbit3:fbc_share\nbit2:tile_rot\nbit1:tile_cmd\nbit0:fbc_dec/rawrd_top\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_path_cfg_aclk_auto_en :  6; /* RW, reset: 0x00, IP内部配置时钟硬件自动门控使能\nbit0表示rdma_path0和rdma_top\nbit1~5表示rdma_path1~5\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_path_cfg_pclk_auto_en :  1; /* RW, reset: 0x0, IP内部lbus跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_cfg_sync_aclk_auto_en :  1; /* RW, reset: 0x0, IP内部lbus跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_dbg_aclk_cg_en        :  1; /* RW, reset: 0x1, IP内部debug时钟门控使能\n1'b0:关闭时钟\n1'b1:打开时钟 */
        unsigned int ip_rdma_cdc_sync_mclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_rdma_cdc_sync_aclk_auto_en :  1; /* RW, reset: 0x0, IP内部跨域时钟硬件自动门控使能\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                    :  5; /* NA, reserved */
    } reg;
} dpu_p1h0_top_dma_clk_en_t;
/**
  * @union       dpu_p1h0_top_pipe0_pclk_en_t
  * @address     0x01c0
  * @brief       PIPE0_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe0_pclk_auto_en : 12; /* RW, reset: 0x000, IP内部配置时钟硬件自动门控使能\nbit11：Histogram\nbit10：3DLUT\nbit9：CM_Lite\nbit8：PreLTM\nbit7：GTM/GTM_lite\nbit6:2d_scl\nbit5:DE\nbit4:pq_scl_de_blur_top\nbit3:1d_scl_8x8\nbit2:TPG\nbit1:pipe regfile\nbit0:lbus_mux\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe0_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe0_mclk_en_t
  * @address     0x01c4
  * @brief       PIPE0_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe0_mclk_auto_en   : 16; /* RW, reset: 0x0000, IP内部配置时钟硬件自动门控使能\nbit15:CRC\nbit14:Hist\nbit13:Dither_lite\nbit12: 3DLUT\nbit11：CM_lite\nbit10：PreLTM\nbit9：GTM/GTM_lite\nbit8：Y2R\nbit7：NonPreAlpha\nbit6:2d_scl\nbit5:DE\nbit4:pq_scl_de_blur_top\nbit3:1d_scl_8x8\nbit2:X2Y\nbit1:PreAlpha\nbit0:TPG\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int ip_prepipe0_mixclk_auto_en :  3; /* RW, reset: 0x0, IP内部配置时钟硬件自动门控使能\nbit2：Histogram\nbit1：3DLUT\nbit0：PreLTM\n1'b0:不使能硬件自动门控\n1'b1:使能硬件自动门控 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe0_mclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe1_pclk_en_t
  * @address     0x01c8
  * @brief       PIPE1_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe1_pclk_auto_en : 12; /* RW, reset: 0x000, 参考prepipe0 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe1_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe1_mclk_en_t
  * @address     0x01cc
  * @brief       PIPE1_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe1_mclk_auto_en   : 16; /* RW, reset: 0x0000, 参考prepipe0 */
        unsigned int ip_prepipe1_mixclk_auto_en :  3; /* RW, reset: 0x0, 参考prepipe0 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe1_mclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe2_pclk_en_t
  * @address     0x01d0
  * @brief       PIPE2_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe2_pclk_auto_en : 12; /* RW, reset: 0x000, 参考prepipe0 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe2_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe2_mclk_en_t
  * @address     0x01d4
  * @brief       PIPE2_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe2_mclk_auto_en   : 16; /* RW, reset: 0x0000, 参考prepipe0 */
        unsigned int ip_prepipe2_mixclk_auto_en :  3; /* RW, reset: 0x0, 参考prepipe0 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe2_mclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe3_pclk_en_t
  * @address     0x01d8
  * @brief       PIPE3_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe3_pclk_auto_en : 12; /* RW, reset: 0x000, 参考prepipe0 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe3_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe3_mclk_en_t
  * @address     0x01dc
  * @brief       PIPE3_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe3_mclk_auto_en   : 16; /* RW, reset: 0x0000, 参考prepipe0 */
        unsigned int ip_prepipe3_mixclk_auto_en :  3; /* RW, reset: 0x0, 参考prepipe0 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe3_mclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe4_pclk_en_t
  * @address     0x01e0
  * @brief       PIPE4_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe4_pclk_auto_en : 12; /* RW, reset: 0x000, 参考prepipe0 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe4_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe4_mclk_en_t
  * @address     0x01e4
  * @brief       PIPE4_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe4_mclk_auto_en   : 16; /* RW, reset: 0x0000, 参考prepipe0 */
        unsigned int ip_prepipe4_mixclk_auto_en :  3; /* RW, reset: 0x0, 参考prepipe0 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe4_mclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe5_pclk_en_t
  * @address     0x01e8
  * @brief       PIPE5_PCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe5_pclk_auto_en : 12; /* RW, reset: 0x000, 参考prepipe0 */
        unsigned int reserved_0               : 20; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe5_pclk_en_t;
/**
  * @union       dpu_p1h0_top_pipe5_mclk_en_t
  * @address     0x01ec
  * @brief       PIPE5_MCLK_EN
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prepipe5_mclk_auto_en   : 16; /* RW, reset: 0x0000, 参考prepipe0 */
        unsigned int ip_prepipe5_mixclk_auto_en :  3; /* RW, reset: 0x0, 参考prepipe0 */
        unsigned int reserved_0                 : 13; /* NA, reserved */
    } reg;
} dpu_p1h0_top_pipe5_mclk_en_t;
/**
  * @union       dpu_p1h0_top_part_tp_sel_p1h0_t
  * @address     0x0300
  * @brief       PART_TP_SEL_P1H0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tp_sel :  8; /* RW, reset: 0x00, part_tp_sel_p1h0 */
        unsigned int reserved_0  : 24; /* NA, reserved */
    } reg;
} dpu_p1h0_top_part_tp_sel_p1h0_t;
/**
  * @union       dpu_p1h0_top_part_tc_sel0_p1h0_t
  * @address     0x0304
  * @brief       PART_TC_SEL0_P1H0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_0 : 32; /* RW, reset: 0x00000000, part_tc_sel_0_p1h0 */
    } reg;
} dpu_p1h0_top_part_tc_sel0_p1h0_t;
/**
  * @union       dpu_p1h0_top_part_tc_sel1_p1h0_t
  * @address     0x0308
  * @brief       PART_TC_SEL1_P1H0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int part_tc_sel_1 : 32; /* RW, reset: 0x00000000, part_tc_sel_1_p1h0 */
    } reg;
} dpu_p1h0_top_part_tc_sel1_p1h0_t;

/*part 'DUMMY' start --> */
/**
  * @union       dpu_p1h0_top_dummy_0_t
  * @address     0x2000
  * @brief       DUMMY
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dummy_0    : 32; /* RW, reset: 0x00000000, dummy */
    } reg;
} dpu_p1h0_top_dummy_0_t;
/*<-- part 'DUMMY' end*/

#endif /* __DPU_P1H0_TOP_REGIF_H__ */
