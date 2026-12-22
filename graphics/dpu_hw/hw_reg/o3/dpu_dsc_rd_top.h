/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_dsc_rd_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 32KiB
 * GenerateDate : 2024-12-19 19:27:27
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_DSC_RD_TOP_REGIF_H__
#define __DPU_DSC_RD_TOP_REGIF_H__

#define DPU_DSC_RD_TOP_REG_DEFAULT_NS                           0x0000
#define DPU_DSC_RD_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                           0 /* reg_default_ns, W1P, 1 bit */
#define DPU_DSC_RD_TOP_REG_DEFAULT_SE                           0x0004
#define DPU_DSC_RD_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                           0 /* reg_default_se, W1P, 1 bit */
#define DPU_DSC_RD_TOP_ICG_OVERRIDE                             0x0008
#define DPU_DSC_RD_TOP_ICG_OVERRIDE_ICG_OVERRIDE_SHIFT                               0
#define DPU_DSC_RD_TOP_ICG_OVERRIDE_ICG_OVERRIDE_MASK                                0x00000001 /* icg_override, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_NS                             0x000c
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                            0
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                             0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                            1
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                             0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                             2
#define DPU_DSC_RD_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                              0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_SE                             0x0010
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                         0
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                          0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                         1
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                          0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                          2
#define DPU_DSC_RD_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                           0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_DSC_RD_TOP_FORCE_PULSE                              0x0014
#define DPU_DSC_RD_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                          0 /* force_update_pulse, W1P, 1 bit */
#define DPU_DSC_RD_TOP_FORCE_PULSE_SE                           0x0018
#define DPU_DSC_RD_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                    0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_DSC_RD_TOP_SECU_EN                                  0x001c
#define DPU_DSC_RD_TOP_SECU_EN_SECU_EN_SHIFT                                         0
#define DPU_DSC_RD_TOP_SECU_EN_SECU_EN_MASK                                          0x00000001 /* secu_en, RW, 1 bit */
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_RAW                     0x0020
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                   0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_FORCE                   0x0024
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                 0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_MASK                    0x0028
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                 0
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                  0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_STATUS                  0x002c
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT             0
#define DPU_DSC_RD_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK              0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_LBUS_ERR_INT_ADDR                        0x0030
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG                       0x0040
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_ID_TRANS_SHIFT                        0
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_ID_TRANS_MASK                         0x00000001 /* dmac_id_trans, RW, 1 bit */
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_BURST_LEN_SHIFT                       1
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_BURST_LEN_MASK                        0x0000000e /* dmac_burst_len, RW, 3 bit */
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_QOS_MODE_SHIFT                        4
#define DPU_DSC_RD_TOP_DMAC_ID_BL_QOS_CFG_DMAC_QOS_MODE_MASK                         0x00000010 /* dmac_qos_mode, RW, 1 bit */
#define DPU_DSC_RD_TOP_DMAC_OSD_CFG                             0x0044
#define DPU_DSC_RD_TOP_DMAC_TIMEOUT_CNT                         0x0048
#define DPU_DSC_RD_TOP_DMAC_TIMEOUT_CNT_DMAC_RDMA_LIMIT_SHIFT                        0
#define DPU_DSC_RD_TOP_DMAC_TIMEOUT_CNT_DMAC_RDMA_LIMIT_MASK                         0x0000ffff /* dmac_rdma_limit, RW, 16 bit */
#define DPU_DSC_RD_TOP_ARB_CFG                                  0x004c
#define DPU_DSC_RD_TOP_ARB_CFG_ROUND_ROBIN_MODE_SHIFT                                0
#define DPU_DSC_RD_TOP_ARB_CFG_ROUND_ROBIN_MODE_MASK                                 0x00000001 /* round_robin_mode, RW, 1 bit */
#define DPU_DSC_RD_TOP_ARB_CFG_IMG_RR_RATIO_SHIFT                                    8
#define DPU_DSC_RD_TOP_ARB_CFG_IMG_RR_RATIO_MASK                                     0x0000ff00 /* img_rr_ratio, RW, 8 bit */
#define DPU_DSC_RD_TOP_ARB_CFG_PIXEL_NUM_TH_SHIFT                                    16
#define DPU_DSC_RD_TOP_ARB_CFG_PIXEL_NUM_TH_MASK                                     0x003f0000 /* pixel_num_th, RW, 6 bit */
#define DPU_DSC_RD_TOP_ARB_CFG_CMDLIST_ENABLE_SHIFT                                  22
#define DPU_DSC_RD_TOP_ARB_CFG_CMDLIST_ENABLE_MASK                                   0x00400000 /* cmdlist_enable, RW, 1 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG                               0x0050
#define DPU_DSC_RD_TOP_DEPACK_CFG_DSC_SEL_SHIFT                                      0
#define DPU_DSC_RD_TOP_DEPACK_CFG_DSC_SEL_MASK                                       0x00000001 /* dsc_sel, RW, 1 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG_DBR_SEL_SHIFT                                      4
#define DPU_DSC_RD_TOP_DEPACK_CFG_DBR_SEL_MASK                                       0x00000010 /* dbr_sel, RW, 1 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG_DMR_SEL_SHIFT                                      8
#define DPU_DSC_RD_TOP_DEPACK_CFG_DMR_SEL_MASK                                       0x00000100 /* dmr_sel, RW, 1 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG_SINGLE_SBS_SEL_SHIFT                               12
#define DPU_DSC_RD_TOP_DEPACK_CFG_SINGLE_SBS_SEL_MASK                                0x00001000 /* single_sbs_sel, RW, 1 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG_REFRESH_SEL_SHIFT                                  16
#define DPU_DSC_RD_TOP_DEPACK_CFG_REFRESH_SEL_MASK                                   0x00030000 /* refresh_sel, RW, 2 bit */
#define DPU_DSC_RD_TOP_DEPACK_CFG_OBUF_ID_SHIFT                                      20
#define DPU_DSC_RD_TOP_DEPACK_CFG_OBUF_ID_MASK                                       0x00300000 /* obuf_id, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW                    0x0060
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MASTER_RD_TIMEOUT_IRQ_RAW_SHIFT         0 /* master_rd_timeout_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MASTER_RD_RSP_EXOK_IRQ_RAW_SHIFT        3 /* master_rd_rsp_exok_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MASTER_RD_RSP_SLVERR_IRQ_RAW_SHIFT      6 /* master_rd_rsp_slverr_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MASTER_RD_RSP_DECERR_IRQ_RAW_SHIFT      9 /* master_rd_rsp_decerr_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MMU_SLICE_BREAK_IRQ_RAW_SHIFT           12 /* mmu_slice_break_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MMU_DMA_RSP_DECERR_IRQ_RAW_SHIFT        14 /* mmu_dma_rsp_decerr_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MMU_DMA_RSP_SLVERR_IRQ_RAW_SHIFT        16 /* mmu_dma_rsp_slverr_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MMU_DMA_RSP_EXOK_IRQ_RAW_SHIFT          18 /* mmu_dma_rsp_exok_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MMU_DMA_TIMEOUT_IRQ_RAW_SHIFT           20 /* mmu_dma_timeout_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_TBU_SIZE_ERR_IRQ_RAW_SHIFT              22 /* tbu_size_err_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_TLB_MISS_IRQ_RAW_SHIFT                  24 /* tlb_miss_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_VA_MISMATCH_IRQ_RAW_SHIFT               26 /* va_mismatch_irq_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MST0_RD_EOF_RAW_SHIFT                   28 /* mst0_rd_eof_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW_MST1_RD_EOF_RAW_SHIFT                   29 /* mst1_rd_eof_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE                  0x0064
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MASTER_RD_TIMEOUT_IRQ_RAW_SHIFT       0 /* master_rd_timeout_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MASTER_RD_RSP_EXOK_IRQ_RAW_SHIFT      3 /* master_rd_rsp_exok_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MASTER_RD_RSP_SLVERR_IRQ_RAW_SHIFT    6 /* master_rd_rsp_slverr_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MASTER_RD_RSP_DECERR_IRQ_RAW_SHIFT    9 /* master_rd_rsp_decerr_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MMU_SLICE_BREAK_IRQ_RAW_SHIFT         12 /* mmu_slice_break_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MMU_DMA_RSP_DECERR_IRQ_RAW_SHIFT      14 /* mmu_dma_rsp_decerr_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MMU_DMA_RSP_SLVERR_IRQ_RAW_SHIFT      16 /* mmu_dma_rsp_slverr_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MMU_DMA_RSP_EXOK_IRQ_RAW_SHIFT        18 /* mmu_dma_rsp_exok_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MMU_DMA_TIMEOUT_IRQ_RAW_SHIFT         20 /* mmu_dma_timeout_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_TBU_SIZE_ERR_IRQ_RAW_SHIFT            22 /* tbu_size_err_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_TLB_MISS_IRQ_RAW_SHIFT                24 /* tlb_miss_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_VA_MISMATCH_IRQ_RAW_SHIFT             26 /* va_mismatch_irq_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MST0_RD_EOF_RAW_SHIFT                 28 /* mst0_rd_eof_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_FORCE_MST1_RD_EOF_RAW_SHIFT                 29 /* mst1_rd_eof_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK                   0x0068
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_TIMEOUT_IRQ_MASK_SHIFT       0
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_TIMEOUT_IRQ_MASK_MASK        0x00000007 /* master_rd_timeout_irq_mask, RW, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_EXOK_IRQ_MASK_SHIFT      3
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_EXOK_IRQ_MASK_MASK       0x00000038 /* master_rd_rsp_exok_irq_mask, RW, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_SLVERR_IRQ_MASK_SHIFT    6
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_SLVERR_IRQ_MASK_MASK     0x000001c0 /* master_rd_rsp_slverr_irq_mask, RW, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_DECERR_IRQ_MASK_SHIFT    9
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MASTER_RD_RSP_DECERR_IRQ_MASK_MASK     0x00000e00 /* master_rd_rsp_decerr_irq_mask, RW, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_SLICE_BREAK_IRQ_MASK_SHIFT         12
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_SLICE_BREAK_IRQ_MASK_MASK          0x00003000 /* mmu_slice_break_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_DECERR_IRQ_MASK_SHIFT      14
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_DECERR_IRQ_MASK_MASK       0x0000c000 /* mmu_dma_rsp_decerr_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_SLVERR_IRQ_MASK_SHIFT      16
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_SLVERR_IRQ_MASK_MASK       0x00030000 /* mmu_dma_rsp_slverr_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_EXOK_IRQ_MASK_SHIFT        18
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_RSP_EXOK_IRQ_MASK_MASK         0x000c0000 /* mmu_dma_rsp_exok_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_TIMEOUT_IRQ_MASK_SHIFT         20
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MMU_DMA_TIMEOUT_IRQ_MASK_MASK          0x00300000 /* mmu_dma_timeout_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_TBU_SIZE_ERR_IRQ_MASK_SHIFT            22
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_TBU_SIZE_ERR_IRQ_MASK_MASK             0x00c00000 /* tbu_size_err_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_TLB_MISS_IRQ_MASK_SHIFT                24
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_TLB_MISS_IRQ_MASK_MASK                 0x03000000 /* tlb_miss_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_VA_MISMATCH_IRQ_MASK_SHIFT             26
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_VA_MISMATCH_IRQ_MASK_MASK              0x0c000000 /* va_mismatch_irq_mask, RW, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MST0_RD_EOF_MASK_SHIFT                 28
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MST0_RD_EOF_MASK_MASK                  0x10000000 /* mst0_rd_eof_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MST1_RD_EOF_MASK_SHIFT                 29
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK_MST1_RD_EOF_MASK_MASK                  0x20000000 /* mst1_rd_eof_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS                 0x006c
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_TIMEOUT_IRQ_STATUS_SHIFT   0
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_TIMEOUT_IRQ_STATUS_MASK    0x00000007 /* master_rd_timeout_irq_status, RO, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_EXOK_IRQ_STATUS_SHIFT  3
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_EXOK_IRQ_STATUS_MASK   0x00000038 /* master_rd_rsp_exok_irq_status, RO, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_SLVERR_IRQ_STATUS_SHIFT 6
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_SLVERR_IRQ_STATUS_MASK  0x000001c0 /* master_rd_rsp_slverr_irq_status, RO, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_DECERR_IRQ_STATUS_SHIFT 9
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MASTER_RD_RSP_DECERR_IRQ_STATUS_MASK  0x00000e00 /* master_rd_rsp_decerr_irq_status, RO, 3 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_SLICE_BREAK_IRQ_STATUS_SHIFT     12
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_SLICE_BREAK_IRQ_STATUS_MASK      0x00003000 /* mmu_slice_break_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_DECERR_IRQ_STATUS_SHIFT  14
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_DECERR_IRQ_STATUS_MASK   0x0000c000 /* mmu_dma_rsp_decerr_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_SLVERR_IRQ_STATUS_SHIFT  16
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_SLVERR_IRQ_STATUS_MASK   0x00030000 /* mmu_dma_rsp_slverr_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_EXOK_IRQ_STATUS_SHIFT    18
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_RSP_EXOK_IRQ_STATUS_MASK     0x000c0000 /* mmu_dma_rsp_exok_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_TIMEOUT_IRQ_STATUS_SHIFT     20
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MMU_DMA_TIMEOUT_IRQ_STATUS_MASK      0x00300000 /* mmu_dma_timeout_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_TBU_SIZE_ERR_IRQ_STATUS_SHIFT        22
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_TBU_SIZE_ERR_IRQ_STATUS_MASK         0x00c00000 /* tbu_size_err_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_TLB_MISS_IRQ_STATUS_SHIFT            24
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_TLB_MISS_IRQ_STATUS_MASK             0x03000000 /* tlb_miss_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_VA_MISMATCH_IRQ_STATUS_SHIFT         26
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_VA_MISMATCH_IRQ_STATUS_MASK          0x0c000000 /* va_mismatch_irq_status, RO, 2 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MST0_RD_EOF_STATUS_SHIFT             28
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MST0_RD_EOF_STATUS_MASK              0x10000000 /* mst0_rd_eof_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MST1_RD_EOF_STATUS_SHIFT             29
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_STATUS_MST1_RD_EOF_STATUS_MASK              0x20000000 /* mst1_rd_eof_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_RAW                  0x0070
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_RAW_SMMU_TBU_PMU_IRPT_1_RAW_SHIFT         0 /* smmu_tbu_pmu_irpt_1_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_RAW_SMMU_TBU_RAS_IRPT_1_RAW_SHIFT         1 /* smmu_tbu_ras_irpt_1_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_RAW_SMMU_TBU_PMU_IRPT_0_RAW_SHIFT         2 /* smmu_tbu_pmu_irpt_0_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_RAW_SMMU_TBU_RAS_IRPT_0_RAW_SHIFT         3 /* smmu_tbu_ras_irpt_0_raw, W1C, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_FORCE                0x0074
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_FORCE_SMMU_TBU_PMU_IRPT_1_RAW_SHIFT       0 /* smmu_tbu_pmu_irpt_1_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_FORCE_SMMU_TBU_RAS_IRPT_1_RAW_SHIFT       1 /* smmu_tbu_ras_irpt_1_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_FORCE_SMMU_TBU_PMU_IRPT_0_RAW_SHIFT       2 /* smmu_tbu_pmu_irpt_0_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_FORCE_SMMU_TBU_RAS_IRPT_0_RAW_SHIFT       3 /* smmu_tbu_ras_irpt_0_raw, W1S, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK                 0x0078
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_PMU_IRPT_1_MASK_SHIFT       0
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_PMU_IRPT_1_MASK_MASK        0x00000001 /* smmu_tbu_pmu_irpt_1_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_RAS_IRPT_1_MASK_SHIFT       1
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_RAS_IRPT_1_MASK_MASK        0x00000002 /* smmu_tbu_ras_irpt_1_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_PMU_IRPT_0_MASK_SHIFT       2
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_PMU_IRPT_0_MASK_MASK        0x00000004 /* smmu_tbu_pmu_irpt_0_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_RAS_IRPT_0_MASK_SHIFT       3
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK_SMMU_TBU_RAS_IRPT_0_MASK_MASK        0x00000008 /* smmu_tbu_ras_irpt_0_mask, RW, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS               0x007c
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_PMU_IRPT_1_STATUS_SHIFT   0
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_PMU_IRPT_1_STATUS_MASK    0x00000001 /* smmu_tbu_pmu_irpt_1_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_RAS_IRPT_1_STATUS_SHIFT   1
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_RAS_IRPT_1_STATUS_MASK    0x00000002 /* smmu_tbu_ras_irpt_1_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_PMU_IRPT_0_STATUS_SHIFT   2
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_PMU_IRPT_0_STATUS_MASK    0x00000004 /* smmu_tbu_pmu_irpt_0_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_RAS_IRPT_0_STATUS_SHIFT   3
#define DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_STATUS_SMMU_TBU_RAS_IRPT_0_STATUS_MASK    0x00000008 /* smmu_tbu_ras_irpt_0_status, RO, 1 bit */
#define DPU_DSC_RD_TOP_ARB_DEBUG                                0x0080



/**
  * @union       dpu_dsc_rd_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_reg_default_ns_t;
/**
  * @union       dpu_dsc_rd_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_reg_default_se_t;
/**
  * @union       dpu_dsc_rd_top_icg_override_t
  * @address     0x0008
  * @brief       icg override
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int icg_override :  1; /* RW, reset: 0x0, hw icg disable */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_icg_override_t;
/**
  * @union       dpu_dsc_rd_top_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_reload_en_ns_t;
/**
  * @union       dpu_dsc_rd_top_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_reload_en_se_t;
/**
  * @union       dpu_dsc_rd_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_force_pulse_t;
/**
  * @union       dpu_dsc_rd_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_force_pulse_se_t;
/**
  * @union       dpu_dsc_rd_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_secu_en_t;
/**
  * @union       dpu_dsc_rd_top_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_dsc_rd_top_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_dsc_rd_top_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_dsc_rd_top_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x110:onl0_int_raw,W1C，复位值为0 0x114:onl0_int_force,W1P，复位值为0 0x118:onl0_int_mask,RW，复位值为1 0x11c:onl0_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_dsc_rd_top_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_dsc_rd_top_lbus_err_int_addr_t;
/**
  * @union       dpu_dsc_rd_top_dmac_id_bl_qos_cfg_t
  * @address     0x0040
  * @brief       ARB DMAC配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac_id_trans  :  1; /* RW, reset: 0x1, 1: axi id transfer from rdma master(layer_id+osd_id);\n0: axi id generate by dmac; */
        unsigned int dmac_burst_len :  3; /* RW, reset: 0x0, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int dmac_qos_mode  :  1; /* RW, reset: 0x1, 0: dmac arbitration by first-in first-out;\n1: dmac arbitration by qos; */
        unsigned int reserved_0     : 27; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dmac_id_bl_qos_cfg_t;
/**
  * @union       dpu_dsc_rd_top_dmac_osd_cfg_t
  * @address     0x0044
  * @brief       ARB DMAC OSD配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac_outstanding_num : 32; /* RW, reset: 0x0000001f, [31:8]: not use\n[7:0]: dmac read outstanding num\n[0]: there is no read outstanding limitation on dmac\n1-255: max restrictions of  dmac read outstanding */
    } reg;
} dpu_dsc_rd_top_dmac_osd_cfg_t;
/**
  * @union       dpu_dsc_rd_top_dmac_timeout_cnt_t
  * @address     0x0048
  * @brief       ARB DMAC timeout配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac_rdma_limit : 16; /* RW, reset: 0xffff, dmac_timeout_counter\narb超时中断计数阈值，debug使用；\n不可配置为0，否则会一直触发超时中断 */
        unsigned int reserved_0      : 16; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dmac_timeout_cnt_t;
/**
  * @union       dpu_dsc_rd_top_arb_cfg_t
  * @address     0x004c
  * @brief       ARB配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int round_robin_mode :  1; /* RW, reset: 0x0, 1: round-robin mode for arbiter\n0: hardware auro-arbitration */
        unsigned int reserved_0       :  7; /* NA, Reserved */
        unsigned int img_rr_ratio     :  8; /* RW, reset: 0x00, the round-robin ratio between cmdlist and dsc maser read(not use) */
        unsigned int pixel_num_th     :  6; /* RW, reset: 0x00, the threshold buffer level(not use) */
        unsigned int cmdlist_enable   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_1       :  9; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_arb_cfg_t;
/**
  * @union       dpu_dsc_rd_top_depack_cfg_t
  * @address     0x0050
  * @brief       DEPACK配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_sel        :  1; /* RW, reset: 0x0, 0: select NA; 1: select dsc; */
        unsigned int reserved_0     :  3; /* NA, Reserved */
        unsigned int dbr_sel        :  1; /* RW, reset: 0x0, 0: select NA; 1: select deburnin; */
        unsigned int reserved_1     :  3; /* NA, Reserved */
        unsigned int dmr_sel        :  1; /* RW, reset: 0x0, 0: select NA; 1: select demura */
        unsigned int reserved_2     :  3; /* NA, Reserved */
        unsigned int single_sbs_sel :  1; /* RW, reset: 0x0, Dsc mode, 0: select single mode; 1:select SBS mode */
        unsigned int reserved_3     :  3; /* NA, Reserved */
        unsigned int refresh_sel    :  2; /* RW, reset: 0x0, refresh data of mux before obuf select, 0: select normal display; 1:select DSC refresh\nbit0: ctrl mux before obuf0;\nbit1: ctrl mux before obuf1 */
        unsigned int reserved_4     :  2; /* NA, Reserved */
        unsigned int obuf_id        :  2; /* RW, reset: 0x0, select current using obuf0/obuf1 qos/urgent/prefetch information\n[0] - 0: select obuf0 to dd_rdma; 1: select obuf1 to dd_rdma\n[1] - 0: select obuf0 to demura_rdma; 1: select obuf1 to demura_rdma */
        unsigned int reserved_5     : 10; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_depack_cfg_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_int_raw_t
  * @address     0x0060
  * @brief       中断寄存器 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int master_rd_timeout_irq_raw    :  3; /* W1C, reset: 0x0, master_rd_timeout_irq[2:0] raw, default 0 */
        unsigned int master_rd_rsp_exok_irq_raw   :  3; /* W1C, reset: 0x0, master_rd_rsp_exok_irq[2:0] raw, default 0 */
        unsigned int master_rd_rsp_slverr_irq_raw :  3; /* W1C, reset: 0x0, master_rd_rsp_slverr_irq[2:0] raw, default 0 */
        unsigned int master_rd_rsp_decerr_irq_raw :  3; /* W1C, reset: 0x0, master_rd_rsp_decerr_irq[2:0] raw, default 0 */
        unsigned int mmu_slice_break_irq_raw      :  2; /* W1C, reset: 0x0, mmu_slice_break_irq[1:0] raw, default 0 */
        unsigned int mmu_dma_rsp_decerr_irq_raw   :  2; /* W1C, reset: 0x0, mmu_dma_rsp_decerr_irq[1:0] raw, default 0 */
        unsigned int mmu_dma_rsp_slverr_irq_raw   :  2; /* W1C, reset: 0x0, mmu_dma_rsp_slverr_irq[1:0] raw, default 0 */
        unsigned int mmu_dma_rsp_exok_irq_raw     :  2; /* W1C, reset: 0x0, mmu_dma_rsp_exok_irq[1:0] raw, default 0 */
        unsigned int mmu_dma_timeout_irq_raw      :  2; /* W1C, reset: 0x0, mmu_dma_timeout_irq[1:0] raw, default 0 */
        unsigned int tbu_size_err_irq_raw         :  2; /* W1C, reset: 0x0, tbu_size_err_irq[1:0] raw, default 0 */
        unsigned int tlb_miss_irq_raw             :  2; /* W1C, reset: 0x0, tlb_miss_irq[1:0] raw, default 0 */
        unsigned int va_mismatch_irq_raw          :  2; /* W1C, reset: 0x0, va_mismatch_irq[1:0] raw, default 0 */
        unsigned int mst0_rd_eof_raw              :  1; /* W1C, reset: 0x0, mst0_rd_eof raw, default 0 */
        unsigned int mst1_rd_eof_raw              :  1; /* W1C, reset: 0x0, mst1_rd_eof raw, default 0 */
        unsigned int reserved_0                   :  2; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_int_raw_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_int_force_t
  * @address     0x0064
  * @brief       中断寄存器 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int master_rd_timeout_irq_raw    :  3; /* W1S, reset: 0x0, master_rd_timeout_irq[2:0] force, write 1 set, debug use */
        unsigned int master_rd_rsp_exok_irq_raw   :  3; /* W1S, reset: 0x0, master_rd_rsp_exok_irq[2:0] force, write 1 set, debug use */
        unsigned int master_rd_rsp_slverr_irq_raw :  3; /* W1S, reset: 0x0, master_rd_rsp_slverr_irq[2:0] force, write 1 set, debug use */
        unsigned int master_rd_rsp_decerr_irq_raw :  3; /* W1S, reset: 0x0, master_rd_rsp_decerr_irq[2:0] force, write 1 set, debug use */
        unsigned int mmu_slice_break_irq_raw      :  2; /* W1S, reset: 0x0, mmu_slice_break_irq[1:0] force, write 1 set, debug use */
        unsigned int mmu_dma_rsp_decerr_irq_raw   :  2; /* W1S, reset: 0x0, mmu_dma_rsp_decerr_irq[1:0] force, write 1 set, debug use */
        unsigned int mmu_dma_rsp_slverr_irq_raw   :  2; /* W1S, reset: 0x0, mmu_dma_rsp_slverr_irq[1:0] force, write 1 set, debug use */
        unsigned int mmu_dma_rsp_exok_irq_raw     :  2; /* W1S, reset: 0x0, mmu_dma_rsp_exok_irq[1:0] force, write 1 set, debug use */
        unsigned int mmu_dma_timeout_irq_raw      :  2; /* W1S, reset: 0x0, mmu_dma_timeout_irq[1:0] force, write 1 set, debug use */
        unsigned int tbu_size_err_irq_raw         :  2; /* W1S, reset: 0x0, tbu_size_err_irq[1:0] force, write 1 set, debug use */
        unsigned int tlb_miss_irq_raw             :  2; /* W1S, reset: 0x0, tlb_miss_irq[1:0] force, write 1 set, debug use */
        unsigned int va_mismatch_irq_raw          :  2; /* W1S, reset: 0x0, va_mismatch_irq[1:0] force, write 1 set, debug use */
        unsigned int mst0_rd_eof_raw              :  1; /* W1S, reset: 0x0, mst0_rd_eof force, write 1 set, debug use */
        unsigned int mst1_rd_eof_raw              :  1; /* W1S, reset: 0x0, mst1_rd_eof force, write 1 set, debug use */
        unsigned int reserved_0                   :  2; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_int_force_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_int_mask_t
  * @address     0x0068
  * @brief       中断寄存器 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int master_rd_timeout_irq_mask    :  3; /* RW, reset: 0x7, master_rd_timeout_irq[2:0] mask, default 1, int off */
        unsigned int master_rd_rsp_exok_irq_mask   :  3; /* RW, reset: 0x7, master_rd_rsp_exok_irq[2:0] mask, default 1, int off */
        unsigned int master_rd_rsp_slverr_irq_mask :  3; /* RW, reset: 0x7, master_rd_rsp_slverr_irq[2:0] mask, default 1, int off */
        unsigned int master_rd_rsp_decerr_irq_mask :  3; /* RW, reset: 0x7, master_rd_rsp_decerr_irq[2:0] mask, default 1, int off */
        unsigned int mmu_slice_break_irq_mask      :  2; /* RW, reset: 0x3, mmu_slice_break_irq[1:0] mask, default 1, int off */
        unsigned int mmu_dma_rsp_decerr_irq_mask   :  2; /* RW, reset: 0x3, mmu_dma_rsp_decerr_irq[1:0] mask, default 1, int off */
        unsigned int mmu_dma_rsp_slverr_irq_mask   :  2; /* RW, reset: 0x3, mmu_dma_rsp_slverr_irq[1:0] mask, default 1, int off */
        unsigned int mmu_dma_rsp_exok_irq_mask     :  2; /* RW, reset: 0x3, mmu_dma_rsp_exok_irq[1:0] mask, default 1, int off */
        unsigned int mmu_dma_timeout_irq_mask      :  2; /* RW, reset: 0x3, mmu_dma_timeout_irq[1:0] mask, default 1, int off */
        unsigned int tbu_size_err_irq_mask         :  2; /* RW, reset: 0x3, tbu_size_err_irq[1:0] mask, default 1, int off */
        unsigned int tlb_miss_irq_mask             :  2; /* RW, reset: 0x3, tlb_miss_irq[1:0] mask, default 1, int off */
        unsigned int va_mismatch_irq_mask          :  2; /* RW, reset: 0x3, va_mismatch_irq[1:0] mask, default 1, int off */
        unsigned int mst0_rd_eof_mask              :  1; /* RW, reset: 0x1, mst0_rd_eof mask, default 1, int off */
        unsigned int mst1_rd_eof_mask              :  1; /* RW, reset: 0x1, mst1_rd_eof mask, default 1, int off */
        unsigned int reserved_0                    :  2; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_int_mask_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_int_status_t
  * @address     0x006c
  * @brief       中断寄存器 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int master_rd_timeout_irq_status    :  3; /* RO, reset: 0x0, master_rd_timeout_irq[2:0] stauts default 0 */
        unsigned int master_rd_rsp_exok_irq_status   :  3; /* RO, reset: 0x0, master_rd_rsp_exok_irq[2:0] stauts default 0 */
        unsigned int master_rd_rsp_slverr_irq_status :  3; /* RO, reset: 0x0, master_rd_rsp_slverr_irq[2:0] stauts default 0 */
        unsigned int master_rd_rsp_decerr_irq_status :  3; /* RO, reset: 0x0, master_rd_rsp_decerr_irq[2:0] stauts default 0 */
        unsigned int mmu_slice_break_irq_status      :  2; /* RO, reset: 0x0, mmu_slice_break_irq[1:0] stauts default 0 */
        unsigned int mmu_dma_rsp_decerr_irq_status   :  2; /* RO, reset: 0x0, mmu_dma_rsp_decerr_irq[1:0] stauts default 0 */
        unsigned int mmu_dma_rsp_slverr_irq_status   :  2; /* RO, reset: 0x0, mmu_dma_rsp_slverr_irq[1:0] stauts default 0 */
        unsigned int mmu_dma_rsp_exok_irq_status     :  2; /* RO, reset: 0x0, mmu_dma_rsp_exok_irq[1:0] stauts default 0 */
        unsigned int mmu_dma_timeout_irq_status      :  2; /* RO, reset: 0x0, mmu_dma_timeout_irq[1:0] stauts default 0 */
        unsigned int tbu_size_err_irq_status         :  2; /* RO, reset: 0x0, tbu_size_err_irq[1:0] stauts default 0 */
        unsigned int tlb_miss_irq_status             :  2; /* RO, reset: 0x0, tlb_miss_irq[1:0] stauts default 0 */
        unsigned int va_mismatch_irq_status          :  2; /* RO, reset: 0x0, va_mismatch_irq[1:0] stauts default 0 */
        unsigned int mst0_rd_eof_status              :  1; /* RO, reset: 0x0, mst0_rd_eof stauts default 0 */
        unsigned int mst1_rd_eof_status              :  1; /* RO, reset: 0x0, mst1_rd_eof stauts default 0 */
        unsigned int reserved_0                      :  2; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_int_status_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_2_int_raw_t
  * @address     0x0070
  * @brief       中断寄存器 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tbu_pmu_irpt_1_raw :  1; /* W1C, reset: 0x0, smmu_tbu_pmu_irpt_1 raw, default 0 */
        unsigned int smmu_tbu_ras_irpt_1_raw :  1; /* W1C, reset: 0x0, smmu_tbu_ras_irpt_1 raw, default 0 */
        unsigned int smmu_tbu_pmu_irpt_0_raw :  1; /* W1C, reset: 0x0, smmu_tbu_pmu_irpt_0 raw, default 0 */
        unsigned int smmu_tbu_ras_irpt_0_raw :  1; /* W1C, reset: 0x0, smmu_tbu_ras_irpt_0 raw, default 0 */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_2_int_raw_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_2_int_force_t
  * @address     0x0074
  * @brief       中断寄存器 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tbu_pmu_irpt_1_raw :  1; /* W1S, reset: 0x0, smmu_tbu_pmu_irpt_1 force, write 1 set, debug use */
        unsigned int smmu_tbu_ras_irpt_1_raw :  1; /* W1S, reset: 0x0, smmu_tbu_ras_irpt_1 force, write 1 set, debug use */
        unsigned int smmu_tbu_pmu_irpt_0_raw :  1; /* W1S, reset: 0x0, smmu_tbu_pmu_irpt_0 force, write 1 set, debug use */
        unsigned int smmu_tbu_ras_irpt_0_raw :  1; /* W1S, reset: 0x0, smmu_tbu_ras_irpt_0 force, write 1 set, debug use */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_2_int_force_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_2_int_mask_t
  * @address     0x0078
  * @brief       中断寄存器 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tbu_pmu_irpt_1_mask :  1; /* RW, reset: 0x1, smmu_tbu_pmu_irpt_1 mask, default 1, int off */
        unsigned int smmu_tbu_ras_irpt_1_mask :  1; /* RW, reset: 0x1, smmu_tbu_ras_irpt_1 mask, default 1, int off */
        unsigned int smmu_tbu_pmu_irpt_0_mask :  1; /* RW, reset: 0x1, smmu_tbu_pmu_irpt_0 mask, default 1, int off */
        unsigned int smmu_tbu_ras_irpt_0_mask :  1; /* RW, reset: 0x1, smmu_tbu_ras_irpt_0 mask, default 1, int off */
        unsigned int reserved_0               : 28; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_2_int_mask_t;
/**
  * @union       dpu_dsc_rd_top_dd_top_rd_int_2_int_status_t
  * @address     0x007c
  * @brief       中断寄存器 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tbu_pmu_irpt_1_status :  1; /* RO, reset: 0x0, smmu_tbu_pmu_irpt_1 stauts default 0 */
        unsigned int smmu_tbu_ras_irpt_1_status :  1; /* RO, reset: 0x0, smmu_tbu_ras_irpt_1 stauts default 0 */
        unsigned int smmu_tbu_pmu_irpt_0_status :  1; /* RO, reset: 0x0, smmu_tbu_pmu_irpt_0 stauts default 0 */
        unsigned int smmu_tbu_ras_irpt_0_status :  1; /* RO, reset: 0x0, smmu_tbu_ras_irpt_0 stauts default 0 */
        unsigned int reserved_0                 : 28; /* NA, reserved */
    } reg;
} dpu_dsc_rd_top_dd_top_rd_int_2_int_status_t;
/**
  * @union       dpu_dsc_rd_top_arb_debug_t
  * @address     0x0080
  * @brief       ARB debug寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb_debug_sta : 32; /* RO, reset: 0x00000000, arb_debug status */
    } reg;
} dpu_dsc_rd_top_arb_debug_t;


#endif /* __DPU_DSC_RD_TOP_REGIF_H__ */
