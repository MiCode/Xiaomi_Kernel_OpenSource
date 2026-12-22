/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_wdma_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2025-02-18 19:18:21
 * author/date  : 2024.2.28/wangtiancheng
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_WDMA_TOP_REGIF_H__
#define __DPU_WDMA_TOP_REGIF_H__

#define DPU_WDMA_TOP_REG_DEFAULT_NS                      0x0000
#define DPU_WDMA_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                         0 /* reg_default_ns, W1P, 1 bit */
#define DPU_WDMA_TOP_RELOAD_EN_NS                        0x000c
#define DPU_WDMA_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                          0
#define DPU_WDMA_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                           0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_WDMA_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                          1
#define DPU_WDMA_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                           0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_WDMA_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                           2
#define DPU_WDMA_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                            0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_WDMA_TOP_FORCE_PULSE                         0x0014
#define DPU_WDMA_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                        0 /* force_update_pulse, W1P, 1 bit */
#define DPU_WDMA_TOP_ARB0_WDMA_TIMELIMIT                 0x0040
#define DPU_WDMA_TOP_ARB0_WDMA_TIMELIMIT_ARB0_WDMA_TIMELIMIT_SHIFT               0
#define DPU_WDMA_TOP_ARB0_WDMA_TIMELIMIT_ARB0_WDMA_TIMELIMIT_MASK                0x0000ffff /* arb0_wdma_timelimit, RW, 16 bit */
#define DPU_WDMA_TOP_ARB0_STATIC_MODE                    0x0044
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_DMAC_ID_MODE_SHIFT                    0
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_DMAC_ID_MODE_MASK                     0x00000001 /* arb0_dmac_id_mode, RW, 1 bit */
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_DMAC_BURST_LENGTH_SHIFT               1
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_DMAC_BURST_LENGTH_MASK                0x0000000e /* arb0_dmac_burst_length, RW, 3 bit */
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_ROUND_ROBIN_MODE_SHIFT                4
#define DPU_WDMA_TOP_ARB0_STATIC_MODE_ARB0_ROUND_ROBIN_MODE_MASK                 0x00000010 /* arb0_round_robin_mode, RW, 1 bit */
#define DPU_WDMA_TOP_ARB0_DMAC_WR_OUTS_NUM               0x0048
#define DPU_WDMA_TOP_ARB0_DMAC_WR_OUTS_NUM_ARB0_DMAC_WR_OUTS_NUM_SHIFT           0
#define DPU_WDMA_TOP_ARB0_DMAC_WR_OUTS_NUM_ARB0_DMAC_WR_OUTS_NUM_MASK            0x000000ff /* arb0_dmac_wr_outs_num, RW, 8 bit */
#define DPU_WDMA_TOP_ARB1_WDMA_TIMELIMIT                 0x004c
#define DPU_WDMA_TOP_ARB1_WDMA_TIMELIMIT_ARB1_WDMA_TIMELIMIT_SHIFT               0
#define DPU_WDMA_TOP_ARB1_WDMA_TIMELIMIT_ARB1_WDMA_TIMELIMIT_MASK                0x0000ffff /* arb1_wdma_timelimit, RW, 16 bit */
#define DPU_WDMA_TOP_ARB1_STATIC_MODE                    0x0050
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_DMAC_ID_MODE_SHIFT                    0
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_DMAC_ID_MODE_MASK                     0x00000001 /* arb1_dmac_id_mode, RW, 1 bit */
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_DMAC_BURST_LENGTH_SHIFT               1
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_DMAC_BURST_LENGTH_MASK                0x0000000e /* arb1_dmac_burst_length, RW, 3 bit */
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_ROUND_ROBIN_MODE_SHIFT                4
#define DPU_WDMA_TOP_ARB1_STATIC_MODE_ARB1_ROUND_ROBIN_MODE_MASK                 0x00000010 /* arb1_round_robin_mode, RW, 1 bit */
#define DPU_WDMA_TOP_ARB1_DMAC_WR_OUTS_NUM               0x0054
#define DPU_WDMA_TOP_ARB1_DMAC_WR_OUTS_NUM_ARB1_DMAC_WR_OUTS_NUM_SHIFT           0
#define DPU_WDMA_TOP_ARB1_DMAC_WR_OUTS_NUM_ARB1_DMAC_WR_OUTS_NUM_MASK            0x000000ff /* arb1_dmac_wr_outs_num, RW, 8 bit */
#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT                0x0058
#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_WB0_CRC_XOR_OUT_SHIFT                  0
#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_WB0_CRC_XOR_OUT_MASK                   0x0000ffff /* wb0_crc_xor_out, RW, 16 bit */
#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_WB0_CRC_INIT_SHIFT                     16
#define DPU_WDMA_TOP_WB0_CRC_INIT_XOR_OUT_WB0_CRC_INIT_MASK                      0xffff0000 /* wb0_crc_init, RW, 16 bit */
#define DPU_WDMA_TOP_WB0_CRC_VALUE01                     0x005c
#define DPU_WDMA_TOP_WB0_CRC_VALUE01_WB0_CRC_VALUE1_SHIFT                        0
#define DPU_WDMA_TOP_WB0_CRC_VALUE01_WB0_CRC_VALUE1_MASK                         0x0000ffff /* wb0_crc_value1, RO, 16 bit */
#define DPU_WDMA_TOP_WB0_CRC_VALUE01_WB0_CRC_VALUE0_SHIFT                        16
#define DPU_WDMA_TOP_WB0_CRC_VALUE01_WB0_CRC_VALUE0_MASK                         0xffff0000 /* wb0_crc_value0, RO, 16 bit */
#define DPU_WDMA_TOP_WB0_CRC_VALUE23                     0x0060
#define DPU_WDMA_TOP_WB0_CRC_VALUE23_WB0_CRC_VALUE3_SHIFT                        0
#define DPU_WDMA_TOP_WB0_CRC_VALUE23_WB0_CRC_VALUE3_MASK                         0x0000ffff /* wb0_crc_value3, RO, 16 bit */
#define DPU_WDMA_TOP_WB0_CRC_VALUE23_WB0_CRC_VALUE2_SHIFT                        16
#define DPU_WDMA_TOP_WB0_CRC_VALUE23_WB0_CRC_VALUE2_MASK                         0xffff0000 /* wb0_crc_value2, RO, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT                0x0064
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_WB1_CRC_XOR_OUT_SHIFT                  0
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_WB1_CRC_XOR_OUT_MASK                   0x0000ffff /* wb1_crc_xor_out, RW, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_WB1_CRC_INIT_SHIFT                     16
#define DPU_WDMA_TOP_WB1_CRC_INIT_XOR_OUT_WB1_CRC_INIT_MASK                      0xffff0000 /* wb1_crc_init, RW, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_VALUE01                     0x0068
#define DPU_WDMA_TOP_WB1_CRC_VALUE01_WB1_CRC_VALUE1_SHIFT                        0
#define DPU_WDMA_TOP_WB1_CRC_VALUE01_WB1_CRC_VALUE1_MASK                         0x0000ffff /* wb1_crc_value1, RO, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_VALUE01_WB1_CRC_VALUE0_SHIFT                        16
#define DPU_WDMA_TOP_WB1_CRC_VALUE01_WB1_CRC_VALUE0_MASK                         0xffff0000 /* wb1_crc_value0, RO, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_VALUE23                     0x006c
#define DPU_WDMA_TOP_WB1_CRC_VALUE23_WB1_CRC_VALUE3_SHIFT                        0
#define DPU_WDMA_TOP_WB1_CRC_VALUE23_WB1_CRC_VALUE3_MASK                         0x0000ffff /* wb1_crc_value3, RO, 16 bit */
#define DPU_WDMA_TOP_WB1_CRC_VALUE23_WB1_CRC_VALUE2_SHIFT                        16
#define DPU_WDMA_TOP_WB1_CRC_VALUE23_WB1_CRC_VALUE2_MASK                         0xffff0000 /* wb1_crc_value2, RO, 16 bit */
#define DPU_WDMA_TOP_WB_CRC_ENABLE                       0x0070
#define DPU_WDMA_TOP_WB_CRC_ENABLE_WB0_CRC_ENABLE_SHIFT                          0
#define DPU_WDMA_TOP_WB_CRC_ENABLE_WB0_CRC_ENABLE_MASK                           0x00000001 /* wb0_crc_enable, RW, 1 bit */
#define DPU_WDMA_TOP_WB_CRC_ENABLE_WB1_CRC_ENABLE_SHIFT                          1
#define DPU_WDMA_TOP_WB_CRC_ENABLE_WB1_CRC_ENABLE_MASK                           0x00000002 /* wb1_crc_enable, RW, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW                0x0080
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_ARB1_MASTER_WR_TIMEOUT_RAW_SHIFT       0 /* arb1_master_wr_timeout_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_ARB0_MASTER_WR_TIMEOUT_RAW_SHIFT       3 /* arb0_master_wr_timeout_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_MMU_TIMEOUT_RAW_SHIFT                  5 /* mmu_timeout_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_MMU_TBU_SIZE_ERR_RAW_SHIFT             8 /* mmu_tbu_size_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_MMU_TLB_MISS_RAW_SHIFT                 11 /* mmu_tlb_miss_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_VA_MISMATCH_RAW_SHIFT                  14 /* va_mismatch_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_MMU_RESP_ERR_RAW_SHIFT                 17 /* mmu_resp_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_WDMA_RESP_ERR1_RAW_SHIFT               20 /* wdma_resp_err1_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_WDMA_RESP_ERR0_RAW_SHIFT               21 /* wdma_resp_err0_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW_DD_DBG_IN_PNUM_ERR_RAW_SHIFT           22 /* dd_dbg_in_pnum_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE              0x0084
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_ARB1_MASTER_WR_TIMEOUT_RAW_SHIFT     0 /* arb1_master_wr_timeout_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_ARB0_MASTER_WR_TIMEOUT_RAW_SHIFT     3 /* arb0_master_wr_timeout_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_MMU_TIMEOUT_RAW_SHIFT                5 /* mmu_timeout_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_MMU_TBU_SIZE_ERR_RAW_SHIFT           8 /* mmu_tbu_size_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_MMU_TLB_MISS_RAW_SHIFT               11 /* mmu_tlb_miss_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_VA_MISMATCH_RAW_SHIFT                14 /* va_mismatch_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_MMU_RESP_ERR_RAW_SHIFT               17 /* mmu_resp_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_WDMA_RESP_ERR1_RAW_SHIFT             20 /* wdma_resp_err1_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_WDMA_RESP_ERR0_RAW_SHIFT             21 /* wdma_resp_err0_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_FORCE_DD_DBG_IN_PNUM_ERR_RAW_SHIFT         22 /* dd_dbg_in_pnum_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK               0x0088
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_ARB1_MASTER_WR_TIMEOUT_MASK_SHIFT     0
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_ARB1_MASTER_WR_TIMEOUT_MASK_MASK      0x00000007 /* arb1_master_wr_timeout_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_ARB0_MASTER_WR_TIMEOUT_MASK_SHIFT     3
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_ARB0_MASTER_WR_TIMEOUT_MASK_MASK      0x00000018 /* arb0_master_wr_timeout_mask, RW, 2 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TIMEOUT_MASK_SHIFT                5
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TIMEOUT_MASK_MASK                 0x000000e0 /* mmu_timeout_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TBU_SIZE_ERR_MASK_SHIFT           8
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TBU_SIZE_ERR_MASK_MASK            0x00000700 /* mmu_tbu_size_err_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TLB_MISS_MASK_SHIFT               11
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_TLB_MISS_MASK_MASK                0x00003800 /* mmu_tlb_miss_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_VA_MISMATCH_MASK_SHIFT                14
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_VA_MISMATCH_MASK_MASK                 0x0001c000 /* va_mismatch_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_RESP_ERR_MASK_SHIFT               17
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_MMU_RESP_ERR_MASK_MASK                0x000e0000 /* mmu_resp_err_mask, RW, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_WDMA_RESP_ERR1_MASK_SHIFT             20
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_WDMA_RESP_ERR1_MASK_MASK              0x00100000 /* wdma_resp_err1_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_WDMA_RESP_ERR0_MASK_SHIFT             21
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_WDMA_RESP_ERR0_MASK_MASK              0x00200000 /* wdma_resp_err0_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_DD_DBG_IN_PNUM_ERR_MASK_SHIFT         22
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK_DD_DBG_IN_PNUM_ERR_MASK_MASK          0x00400000 /* dd_dbg_in_pnum_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS             0x008c
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_ARB1_MASTER_WR_TIMEOUT_STATUS_SHIFT 0
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_ARB1_MASTER_WR_TIMEOUT_STATUS_MASK  0x00000007 /* arb1_master_wr_timeout_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_ARB0_MASTER_WR_TIMEOUT_STATUS_SHIFT 3
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_ARB0_MASTER_WR_TIMEOUT_STATUS_MASK  0x00000018 /* arb0_master_wr_timeout_status, RO, 2 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TIMEOUT_STATUS_SHIFT            5
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TIMEOUT_STATUS_MASK             0x000000e0 /* mmu_timeout_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TBU_SIZE_ERR_STATUS_SHIFT       8
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TBU_SIZE_ERR_STATUS_MASK        0x00000700 /* mmu_tbu_size_err_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TLB_MISS_STATUS_SHIFT           11
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_TLB_MISS_STATUS_MASK            0x00003800 /* mmu_tlb_miss_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_VA_MISMATCH_STATUS_SHIFT            14
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_VA_MISMATCH_STATUS_MASK             0x0001c000 /* va_mismatch_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_RESP_ERR_STATUS_SHIFT           17
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_MMU_RESP_ERR_STATUS_MASK            0x000e0000 /* mmu_resp_err_status, RO, 3 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_WDMA_RESP_ERR1_STATUS_SHIFT         20
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_WDMA_RESP_ERR1_STATUS_MASK          0x00100000 /* wdma_resp_err1_status, RO, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_WDMA_RESP_ERR0_STATUS_SHIFT         21
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_WDMA_RESP_ERR0_STATUS_MASK          0x00200000 /* wdma_resp_err0_status, RO, 1 bit */
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_DD_DBG_IN_PNUM_ERR_STATUS_SHIFT     22
#define DPU_WDMA_TOP_WDMA_DBG_INT_INT_STATUS_DD_DBG_IN_PNUM_ERR_STATUS_MASK      0x00400000 /* dd_dbg_in_pnum_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW                  0x0090
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_ROT_FBC16X16_ERR_RAW_SHIFT           0 /* wb0_rot_fbc16x16_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_BASE_ADDR_16A_ERR_RAW_SHIFT          1 /* wb0_base_addr_16a_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_LTOPXY_ALIGN_ERR_RAW_SHIFT           2 /* wb0_ltopxy_align_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_YUV_2ALIGN_ERR_RAW_SHIFT             3 /* wb0_yuv_2align_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_OUTSIZE_SUB_GT_ORI_RAW_SHIFT         4 /* wb0_outsize_sub_gt_ori_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_CVT_A_ERR_RAW_SHIFT                  5 /* wb0_cvt_a_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_S2T_MEM_ERR_RAW_SHIFT                6 /* wb0_s2t_mem_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_TMG_ONLINE_ERR_RAW_SHIFT             7 /* wb0_tmg_online_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_TMG_UNDERRUN_IRQ_RAW_SHIFT           8 /* wb0_tmg_underrun_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_TMG_START_TIMEOUT_IRQ_RAW_SHIFT      9 /* wb0_tmg_start_timeout_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT       10 /* wb0_tmg_done_timeout_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_TMG_CFG_ERR_RAW_SHIFT                11 /* wb0_tmg_cfg_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_SCL_MEM_ERR_RAW_SHIFT                12 /* wb0_scl_mem_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_SLICE_HEADER_ERR_RAW_SHIFT           13 /* wb0_slice_header_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_WB_IN_PNUM_ERR_RAW_SHIFT             14 /* wb0_wb_in_pnum_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB0_DCT_OUT_PNUM_ERR_RAW_SHIFT           15 /* wb0_dct_out_pnum_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_ROT_FBC16X16_ERR_RAW_SHIFT           16 /* wb1_rot_fbc16x16_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_BASE_ADDR_16A_ERR_RAW_SHIFT          17 /* wb1_base_addr_16a_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_LTOPXY_ALIGN_ERR_RAW_SHIFT           18 /* wb1_ltopxy_align_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_YUV_2ALIGN_ERR_RAW_SHIFT             19 /* wb1_yuv_2align_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_OUTSIZE_SUB_GT_ORI_RAW_SHIFT         20 /* wb1_outsize_sub_gt_ori_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_CVT_A_ERR_RAW_SHIFT                  21 /* wb1_cvt_a_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_S2T_MEM_ERR_RAW_SHIFT                22 /* wb1_s2t_mem_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_TMG_ONLINE_ERR_RAW_SHIFT             23 /* wb1_tmg_online_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_TMG_UNDERRUN_IRQ_RAW_SHIFT           24 /* wb1_tmg_underrun_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_TMG_START_TIMEOUT_IRQ_RAW_SHIFT      25 /* wb1_tmg_start_timeout_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT       26 /* wb1_tmg_done_timeout_irq_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_TMG_CFG_ERR_RAW_SHIFT                27 /* wb1_tmg_cfg_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_SCL_MEM_ERR_RAW_SHIFT                28 /* wb1_scl_mem_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_SLICE_HEADER_ERR_RAW_SHIFT           29 /* wb1_slice_header_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_WB_IN_PNUM_ERR_RAW_SHIFT             30 /* wb1_wb_in_pnum_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_RAW_WB1_DCT_OUT_PNUM_ERR_RAW_SHIFT           31 /* wb1_dct_out_pnum_err_raw, W1C, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE                0x0094
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_ROT_FBC16X16_ERR_RAW_SHIFT         0 /* wb0_rot_fbc16x16_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_BASE_ADDR_16A_ERR_RAW_SHIFT        1 /* wb0_base_addr_16a_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_LTOPXY_ALIGN_ERR_RAW_SHIFT         2 /* wb0_ltopxy_align_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_YUV_2ALIGN_ERR_RAW_SHIFT           3 /* wb0_yuv_2align_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_OUTSIZE_SUB_GT_ORI_RAW_SHIFT       4 /* wb0_outsize_sub_gt_ori_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_CVT_A_ERR_RAW_SHIFT                5 /* wb0_cvt_a_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_S2T_MEM_ERR_RAW_SHIFT              6 /* wb0_s2t_mem_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_TMG_ONLINE_ERR_RAW_SHIFT           7 /* wb0_tmg_online_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_TMG_UNDERRUN_IRQ_RAW_SHIFT         8 /* wb0_tmg_underrun_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_TMG_START_TIMEOUT_IRQ_RAW_SHIFT    9 /* wb0_tmg_start_timeout_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT     10 /* wb0_tmg_done_timeout_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_TMG_CFG_ERR_RAW_SHIFT              11 /* wb0_tmg_cfg_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_SCL_MEM_ERR_RAW_SHIFT              12 /* wb0_scl_mem_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_SLICE_HEADER_ERR_RAW_SHIFT         13 /* wb0_slice_header_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_WB_IN_PNUM_ERR_RAW_SHIFT           14 /* wb0_wb_in_pnum_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB0_DCT_OUT_PNUM_ERR_RAW_SHIFT         15 /* wb0_dct_out_pnum_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_ROT_FBC16X16_ERR_RAW_SHIFT         16 /* wb1_rot_fbc16x16_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_BASE_ADDR_16A_ERR_RAW_SHIFT        17 /* wb1_base_addr_16a_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_LTOPXY_ALIGN_ERR_RAW_SHIFT         18 /* wb1_ltopxy_align_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_YUV_2ALIGN_ERR_RAW_SHIFT           19 /* wb1_yuv_2align_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_OUTSIZE_SUB_GT_ORI_RAW_SHIFT       20 /* wb1_outsize_sub_gt_ori_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_CVT_A_ERR_RAW_SHIFT                21 /* wb1_cvt_a_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_S2T_MEM_ERR_RAW_SHIFT              22 /* wb1_s2t_mem_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_TMG_ONLINE_ERR_RAW_SHIFT           23 /* wb1_tmg_online_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_TMG_UNDERRUN_IRQ_RAW_SHIFT         24 /* wb1_tmg_underrun_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_TMG_START_TIMEOUT_IRQ_RAW_SHIFT    25 /* wb1_tmg_start_timeout_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT     26 /* wb1_tmg_done_timeout_irq_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_TMG_CFG_ERR_RAW_SHIFT              27 /* wb1_tmg_cfg_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_SCL_MEM_ERR_RAW_SHIFT              28 /* wb1_scl_mem_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_SLICE_HEADER_ERR_RAW_SHIFT         29 /* wb1_slice_header_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_WB_IN_PNUM_ERR_RAW_SHIFT           30 /* wb1_wb_in_pnum_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_FORCE_WB1_DCT_OUT_PNUM_ERR_RAW_SHIFT         31 /* wb1_dct_out_pnum_err_raw, W1S, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK                 0x0098
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_ROT_FBC16X16_ERR_MASK_SHIFT         0
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_ROT_FBC16X16_ERR_MASK_MASK          0x00000001 /* wb0_rot_fbc16x16_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_BASE_ADDR_16A_ERR_MASK_SHIFT        1
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_BASE_ADDR_16A_ERR_MASK_MASK         0x00000002 /* wb0_base_addr_16a_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_LTOPXY_ALIGN_ERR_MASK_SHIFT         2
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_LTOPXY_ALIGN_ERR_MASK_MASK          0x00000004 /* wb0_ltopxy_align_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_YUV_2ALIGN_ERR_MASK_SHIFT           3
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_YUV_2ALIGN_ERR_MASK_MASK            0x00000008 /* wb0_yuv_2align_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_OUTSIZE_SUB_GT_ORI_MASK_SHIFT       4
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_OUTSIZE_SUB_GT_ORI_MASK_MASK        0x00000010 /* wb0_outsize_sub_gt_ori_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_CVT_A_ERR_MASK_SHIFT                5
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_CVT_A_ERR_MASK_MASK                 0x00000020 /* wb0_cvt_a_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_S2T_MEM_ERR_MASK_SHIFT              6
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_S2T_MEM_ERR_MASK_MASK               0x00000040 /* wb0_s2t_mem_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_ONLINE_ERR_MASK_SHIFT           7
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_ONLINE_ERR_MASK_MASK            0x00000080 /* wb0_tmg_online_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_UNDERRUN_IRQ_MASK_SHIFT         8
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_UNDERRUN_IRQ_MASK_MASK          0x00000100 /* wb0_tmg_underrun_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_START_TIMEOUT_IRQ_MASK_SHIFT    9
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_START_TIMEOUT_IRQ_MASK_MASK     0x00000200 /* wb0_tmg_start_timeout_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_DONE_TIMEOUT_IRQ_MASK_SHIFT     10
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_DONE_TIMEOUT_IRQ_MASK_MASK      0x00000400 /* wb0_tmg_done_timeout_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_CFG_ERR_MASK_SHIFT              11
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_TMG_CFG_ERR_MASK_MASK               0x00000800 /* wb0_tmg_cfg_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_SCL_MEM_ERR_MASK_SHIFT              12
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_SCL_MEM_ERR_MASK_MASK               0x00001000 /* wb0_scl_mem_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_SLICE_HEADER_ERR_MASK_SHIFT         13
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_SLICE_HEADER_ERR_MASK_MASK          0x00002000 /* wb0_slice_header_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_WB_IN_PNUM_ERR_MASK_SHIFT           14
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_WB_IN_PNUM_ERR_MASK_MASK            0x00004000 /* wb0_wb_in_pnum_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_DCT_OUT_PNUM_ERR_MASK_SHIFT         15
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB0_DCT_OUT_PNUM_ERR_MASK_MASK          0x00008000 /* wb0_dct_out_pnum_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_ROT_FBC16X16_ERR_MASK_SHIFT         16
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_ROT_FBC16X16_ERR_MASK_MASK          0x00010000 /* wb1_rot_fbc16x16_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_BASE_ADDR_16A_ERR_MASK_SHIFT        17
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_BASE_ADDR_16A_ERR_MASK_MASK         0x00020000 /* wb1_base_addr_16a_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_LTOPXY_ALIGN_ERR_MASK_SHIFT         18
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_LTOPXY_ALIGN_ERR_MASK_MASK          0x00040000 /* wb1_ltopxy_align_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_YUV_2ALIGN_ERR_MASK_SHIFT           19
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_YUV_2ALIGN_ERR_MASK_MASK            0x00080000 /* wb1_yuv_2align_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_OUTSIZE_SUB_GT_ORI_MASK_SHIFT       20
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_OUTSIZE_SUB_GT_ORI_MASK_MASK        0x00100000 /* wb1_outsize_sub_gt_ori_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_CVT_A_ERR_MASK_SHIFT                21
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_CVT_A_ERR_MASK_MASK                 0x00200000 /* wb1_cvt_a_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_S2T_MEM_ERR_MASK_SHIFT              22
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_S2T_MEM_ERR_MASK_MASK               0x00400000 /* wb1_s2t_mem_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_ONLINE_ERR_MASK_SHIFT           23
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_ONLINE_ERR_MASK_MASK            0x00800000 /* wb1_tmg_online_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_UNDERRUN_IRQ_MASK_SHIFT         24
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_UNDERRUN_IRQ_MASK_MASK          0x01000000 /* wb1_tmg_underrun_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_START_TIMEOUT_IRQ_MASK_SHIFT    25
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_START_TIMEOUT_IRQ_MASK_MASK     0x02000000 /* wb1_tmg_start_timeout_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_DONE_TIMEOUT_IRQ_MASK_SHIFT     26
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_DONE_TIMEOUT_IRQ_MASK_MASK      0x04000000 /* wb1_tmg_done_timeout_irq_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_CFG_ERR_MASK_SHIFT              27
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_TMG_CFG_ERR_MASK_MASK               0x08000000 /* wb1_tmg_cfg_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_SCL_MEM_ERR_MASK_SHIFT              28
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_SCL_MEM_ERR_MASK_MASK               0x10000000 /* wb1_scl_mem_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_SLICE_HEADER_ERR_MASK_SHIFT         29
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_SLICE_HEADER_ERR_MASK_MASK          0x20000000 /* wb1_slice_header_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_WB_IN_PNUM_ERR_MASK_SHIFT           30
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_WB_IN_PNUM_ERR_MASK_MASK            0x40000000 /* wb1_wb_in_pnum_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_DCT_OUT_PNUM_ERR_MASK_SHIFT         31
#define DPU_WDMA_TOP_WB_DBG_INT_INT_MASK_WB1_DCT_OUT_PNUM_ERR_MASK_MASK          0x80000000 /* wb1_dct_out_pnum_err_mask, RW, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS               0x009c
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_ROT_FBC16X16_ERR_STATUS_SHIFT     0
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_ROT_FBC16X16_ERR_STATUS_MASK      0x00000001 /* wb0_rot_fbc16x16_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_BASE_ADDR_16A_ERR_STATUS_SHIFT    1
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_BASE_ADDR_16A_ERR_STATUS_MASK     0x00000002 /* wb0_base_addr_16a_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_LTOPXY_ALIGN_ERR_STATUS_SHIFT     2
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_LTOPXY_ALIGN_ERR_STATUS_MASK      0x00000004 /* wb0_ltopxy_align_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_YUV_2ALIGN_ERR_STATUS_SHIFT       3
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_YUV_2ALIGN_ERR_STATUS_MASK        0x00000008 /* wb0_yuv_2align_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_OUTSIZE_SUB_GT_ORI_STATUS_SHIFT   4
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_OUTSIZE_SUB_GT_ORI_STATUS_MASK    0x00000010 /* wb0_outsize_sub_gt_ori_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_CVT_A_ERR_STATUS_SHIFT            5
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_CVT_A_ERR_STATUS_MASK             0x00000020 /* wb0_cvt_a_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_S2T_MEM_ERR_STATUS_SHIFT          6
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_S2T_MEM_ERR_STATUS_MASK           0x00000040 /* wb0_s2t_mem_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_ONLINE_ERR_STATUS_SHIFT       7
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_ONLINE_ERR_STATUS_MASK        0x00000080 /* wb0_tmg_online_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_UNDERRUN_IRQ_STATUS_SHIFT     8
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_UNDERRUN_IRQ_STATUS_MASK      0x00000100 /* wb0_tmg_underrun_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_START_TIMEOUT_IRQ_STATUS_SHIFT 9
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_START_TIMEOUT_IRQ_STATUS_MASK  0x00000200 /* wb0_tmg_start_timeout_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_DONE_TIMEOUT_IRQ_STATUS_SHIFT 10
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_DONE_TIMEOUT_IRQ_STATUS_MASK  0x00000400 /* wb0_tmg_done_timeout_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_CFG_ERR_STATUS_SHIFT          11
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_TMG_CFG_ERR_STATUS_MASK           0x00000800 /* wb0_tmg_cfg_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_SCL_MEM_ERR_STATUS_SHIFT          12
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_SCL_MEM_ERR_STATUS_MASK           0x00001000 /* wb0_scl_mem_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_SLICE_HEADER_ERR_STATUS_SHIFT     13
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_SLICE_HEADER_ERR_STATUS_MASK      0x00002000 /* wb0_slice_header_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_WB_IN_PNUM_ERR_STATUS_SHIFT       14
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_WB_IN_PNUM_ERR_STATUS_MASK        0x00004000 /* wb0_wb_in_pnum_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_DCT_OUT_PNUM_ERR_STATUS_SHIFT     15
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB0_DCT_OUT_PNUM_ERR_STATUS_MASK      0x00008000 /* wb0_dct_out_pnum_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_ROT_FBC16X16_ERR_STATUS_SHIFT     16
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_ROT_FBC16X16_ERR_STATUS_MASK      0x00010000 /* wb1_rot_fbc16x16_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_BASE_ADDR_16A_ERR_STATUS_SHIFT    17
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_BASE_ADDR_16A_ERR_STATUS_MASK     0x00020000 /* wb1_base_addr_16a_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_LTOPXY_ALIGN_ERR_STATUS_SHIFT     18
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_LTOPXY_ALIGN_ERR_STATUS_MASK      0x00040000 /* wb1_ltopxy_align_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_YUV_2ALIGN_ERR_STATUS_SHIFT       19
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_YUV_2ALIGN_ERR_STATUS_MASK        0x00080000 /* wb1_yuv_2align_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_OUTSIZE_SUB_GT_ORI_STATUS_SHIFT   20
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_OUTSIZE_SUB_GT_ORI_STATUS_MASK    0x00100000 /* wb1_outsize_sub_gt_ori_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_CVT_A_ERR_STATUS_SHIFT            21
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_CVT_A_ERR_STATUS_MASK             0x00200000 /* wb1_cvt_a_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_S2T_MEM_ERR_STATUS_SHIFT          22
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_S2T_MEM_ERR_STATUS_MASK           0x00400000 /* wb1_s2t_mem_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_ONLINE_ERR_STATUS_SHIFT       23
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_ONLINE_ERR_STATUS_MASK        0x00800000 /* wb1_tmg_online_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_UNDERRUN_IRQ_STATUS_SHIFT     24
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_UNDERRUN_IRQ_STATUS_MASK      0x01000000 /* wb1_tmg_underrun_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_START_TIMEOUT_IRQ_STATUS_SHIFT 25
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_START_TIMEOUT_IRQ_STATUS_MASK  0x02000000 /* wb1_tmg_start_timeout_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_DONE_TIMEOUT_IRQ_STATUS_SHIFT 26
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_DONE_TIMEOUT_IRQ_STATUS_MASK  0x04000000 /* wb1_tmg_done_timeout_irq_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_CFG_ERR_STATUS_SHIFT          27
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_TMG_CFG_ERR_STATUS_MASK           0x08000000 /* wb1_tmg_cfg_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_SCL_MEM_ERR_STATUS_SHIFT          28
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_SCL_MEM_ERR_STATUS_MASK           0x10000000 /* wb1_scl_mem_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_SLICE_HEADER_ERR_STATUS_SHIFT     29
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_SLICE_HEADER_ERR_STATUS_MASK      0x20000000 /* wb1_slice_header_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_WB_IN_PNUM_ERR_STATUS_SHIFT       30
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_WB_IN_PNUM_ERR_STATUS_MASK        0x40000000 /* wb1_wb_in_pnum_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_DCT_OUT_PNUM_ERR_STATUS_SHIFT     31
#define DPU_WDMA_TOP_WB_DBG_INT_INT_STATUS_WB1_DCT_OUT_PNUM_ERR_STATUS_MASK      0x80000000 /* wb1_dct_out_pnum_err_status, RO, 1 bit */
#define DPU_WDMA_TOP_ARB0_DEBUG_INFO                     0x00d0
#define DPU_WDMA_TOP_ARB1_DEBUG_INFO                     0x00d4



/**
  * @union       dpu_wdma_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_wdma_top_reg_default_ns_t;
/**
  * @union       dpu_wdma_top_reload_en_ns_t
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
} dpu_wdma_top_reload_en_ns_t;
/**
  * @union       dpu_wdma_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_wdma_top_force_pulse_t;
/**
  * @union       dpu_wdma_top_arb0_wdma_timelimit_t
  * @address     0x0040
  * @brief       wdma axi latency timelimit
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_wdma_timelimit : 16; /* RW, reset: 0xffff, wdma timeout threshold，总线latency限制。 */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb0_wdma_timelimit_t;
/**
  * @union       dpu_wdma_top_arb0_static_mode_t
  * @address     0x0044
  * @brief       arbiter mode and feature
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_dmac_id_mode      :  1; /* RW, reset: 0x1, 1:Axid=layer_id(3b)+otsd_cnt(5b)\n0:Axid=dmac_ch_id */
        unsigned int arb0_dmac_burst_length :  3; /* RW, reset: 0x3, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB\nid_mode==1,dmac_burst_length must>=3 */
        unsigned int arb0_round_robin_mode  :  1; /* RW, reset: 0x1, 1：round_robin仲裁 0：固定优先级仲裁 */
        unsigned int reserved_0             : 27; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb0_static_mode_t;
/**
  * @union       dpu_wdma_top_arb0_dmac_wr_outs_num_t
  * @address     0x0048
  * @brief       arbiter outstanding num
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_dmac_wr_outs_num :  8; /* RW, reset: 0x40, dmac write outstanding num\n0: there is no write outstanding limitation on dmac\n1-255: max restrictions of  dmac write outstanding */
        unsigned int reserved_0            : 24; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb0_dmac_wr_outs_num_t;
/**
  * @union       dpu_wdma_top_arb1_wdma_timelimit_t
  * @address     0x004c
  * @brief       wdma axi latency timelimit
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_wdma_timelimit : 16; /* RW, reset: 0xffff, wdma timeout threshold */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb1_wdma_timelimit_t;
/**
  * @union       dpu_wdma_top_arb1_static_mode_t
  * @address     0x0050
  * @brief       arbiter mode and feature
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_dmac_id_mode      :  1; /* RW, reset: 0x1, 1:Axid=layer_id(3b)+otsd_cnt(5b)\n0:Axid=dmac_ch_id */
        unsigned int arb1_dmac_burst_length :  3; /* RW, reset: 0x3, 0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB\nid_mode==1,dmac_burst_length must>=3 */
        unsigned int arb1_round_robin_mode  :  1; /* RW, reset: 0x1, 1：round_robin仲裁 0：固定优先级仲裁 */
        unsigned int reserved_0             : 27; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb1_static_mode_t;
/**
  * @union       dpu_wdma_top_arb1_dmac_wr_outs_num_t
  * @address     0x0054
  * @brief       arbiter outstanding num
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_dmac_wr_outs_num :  8; /* RW, reset: 0x40, dmac write outstanding num\n0: there is no write outstanding limitation on dmac\n1-255: max restrictions of  dmac write outstanding */
        unsigned int reserved_0            : 24; /* NA, reserved */
    } reg;
} dpu_wdma_top_arb1_dmac_wr_outs_num_t;
/**
  * @union       dpu_wdma_top_wb0_crc_init_xor_out_t
  * @address     0x0058
  * @brief       wb0 crc init value and last or value
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_crc_xor_out : 16; /* RW, reset: 0x0000, crc last xor value */
        unsigned int wb0_crc_init    : 16; /* RW, reset: 0x0000, crc init value */
    } reg;
} dpu_wdma_top_wb0_crc_init_xor_out_t;
/**
  * @union       dpu_wdma_top_wb0_crc_value01_t
  * @address     0x005c
  * @brief       wb0 crc value part0 and part1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_crc_value1 : 16; /* RO, reset: 0x0000, crc vaule [31:16] of 128bit axi wdata */
        unsigned int wb0_crc_value0 : 16; /* RO, reset: 0x0000, crc vaule [15:0] of 128bit axi wdata */
    } reg;
} dpu_wdma_top_wb0_crc_value01_t;
/**
  * @union       dpu_wdma_top_wb0_crc_value23_t
  * @address     0x0060
  * @brief       wb0 crc value part2 and part3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_crc_value3 : 16; /* RO, reset: 0x0000, crc vaule [63:48] of 128bit axi wdata */
        unsigned int wb0_crc_value2 : 16; /* RO, reset: 0x0000, crc vaule [47:32] of 128bit axi wdata */
    } reg;
} dpu_wdma_top_wb0_crc_value23_t;
/**
  * @union       dpu_wdma_top_wb1_crc_init_xor_out_t
  * @address     0x0064
  * @brief       wb1 crc init value and last or value
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb1_crc_xor_out : 16; /* RW, reset: 0x0000, crc last xor value */
        unsigned int wb1_crc_init    : 16; /* RW, reset: 0x0000, crc init value */
    } reg;
} dpu_wdma_top_wb1_crc_init_xor_out_t;
/**
  * @union       dpu_wdma_top_wb1_crc_value01_t
  * @address     0x0068
  * @brief       wb1 crc value part0 and part1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb1_crc_value1 : 16; /* RO, reset: 0x0000, crc vaule [31:16] of 128bit axi wdata */
        unsigned int wb1_crc_value0 : 16; /* RO, reset: 0x0000, crc vaule [15:0] of 128bit axi wdata */
    } reg;
} dpu_wdma_top_wb1_crc_value01_t;
/**
  * @union       dpu_wdma_top_wb1_crc_value23_t
  * @address     0x006c
  * @brief       wb1 crc value part2 and part3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb1_crc_value3 : 16; /* RO, reset: 0x0000, crc vaule [63:48] of 128bit axi wdata */
        unsigned int wb1_crc_value2 : 16; /* RO, reset: 0x0000, crc vaule [47:32] of 128bit axi wdata */
    } reg;
} dpu_wdma_top_wb1_crc_value23_t;
/**
  * @union       dpu_wdma_top_wb_crc_enable_t
  * @address     0x0070
  * @brief       wb crc enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_crc_enable :  1; /* RW, reset: 0x0, crc wb0使能 */
        unsigned int wb1_crc_enable :  1; /* RW, reset: 0x0, crc wb1使能 */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_wdma_top_wb_crc_enable_t;
/**
  * @union       dpu_wdma_top_wdma_dbg_int_int_raw_t
  * @address     0x0080
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:wdma_dbg_int_raw,W1C，复位值为0 0x84:wdma_dbg_int_force,W1P，复位值为0 0x88:wdma_dbg_int_mask,RW，复位值为1 0x8c:wdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_master_wr_timeout_raw :  3; /* W1C, reset: 0x0, wdma arb1写axi总线超时中断 raw, default 0 */
        unsigned int arb0_master_wr_timeout_raw :  2; /* W1C, reset: 0x0, wdma arb0写axi总线超时中断 raw, default 0 */
        unsigned int mmu_timeout_raw            :  3; /* W1C, reset: 0x0, wdma dmmu 预取tlb总线超时中断 raw, default 0 */
        unsigned int mmu_tbu_size_err_raw       :  3; /* W1C, reset: 0x0, wdma dmmu 返回mmu_tbu_size_err raw, default 0 */
        unsigned int mmu_tlb_miss_raw           :  3; /* W1C, reset: 0x0, wdma dmmu 返回mmu_tlb_miss_irq raw, default 0 */
        unsigned int va_mismatch_raw            :  3; /* W1C, reset: 0x0, wdma dmmu 返回va_mismatch_irq raw, default 0 */
        unsigned int mmu_resp_err_raw           :  3; /* W1C, reset: 0x0, wdma mmu读axi总线resp err raw, default 0 */
        unsigned int wdma_resp_err1_raw         :  1; /* W1C, reset: 0x0, wdma arb1写axi总线resp err raw, default 0 */
        unsigned int wdma_resp_err0_raw         :  1; /* W1C, reset: 0x0, wdma arb0写axi总线resp err raw, default 0 */
        unsigned int dd_dbg_in_pnum_err_raw     :  1; /* W1C, reset: 0x0, dd输入数据量错误中断 raw, default 0 */
        unsigned int reserved_0                 :  9; /* NA, reserved */
    } reg;
} dpu_wdma_top_wdma_dbg_int_int_raw_t;
/**
  * @union       dpu_wdma_top_wdma_dbg_int_int_force_t
  * @address     0x0084
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:wdma_dbg_int_raw,W1C，复位值为0 0x84:wdma_dbg_int_force,W1P，复位值为0 0x88:wdma_dbg_int_mask,RW，复位值为1 0x8c:wdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_master_wr_timeout_raw :  3; /* W1S, reset: 0x0, wdma arb1写axi总线超时中断 force, write 1 set, debug use */
        unsigned int arb0_master_wr_timeout_raw :  2; /* W1S, reset: 0x0, wdma arb0写axi总线超时中断 force, write 1 set, debug use */
        unsigned int mmu_timeout_raw            :  3; /* W1S, reset: 0x0, wdma dmmu 预取tlb总线超时中断 force, write 1 set, debug use */
        unsigned int mmu_tbu_size_err_raw       :  3; /* W1S, reset: 0x0, wdma dmmu 返回mmu_tbu_size_err force, write 1 set, debug use */
        unsigned int mmu_tlb_miss_raw           :  3; /* W1S, reset: 0x0, wdma dmmu 返回mmu_tlb_miss_irq force, write 1 set, debug use */
        unsigned int va_mismatch_raw            :  3; /* W1S, reset: 0x0, wdma dmmu 返回va_mismatch_irq force, write 1 set, debug use */
        unsigned int mmu_resp_err_raw           :  3; /* W1S, reset: 0x0, wdma mmu读axi总线resp err force, write 1 set, debug use */
        unsigned int wdma_resp_err1_raw         :  1; /* W1S, reset: 0x0, wdma arb1写axi总线resp err force, write 1 set, debug use */
        unsigned int wdma_resp_err0_raw         :  1; /* W1S, reset: 0x0, wdma arb0写axi总线resp err force, write 1 set, debug use */
        unsigned int dd_dbg_in_pnum_err_raw     :  1; /* W1S, reset: 0x0, dd输入数据量错误中断 force, write 1 set, debug use */
        unsigned int reserved_0                 :  9; /* NA, reserved */
    } reg;
} dpu_wdma_top_wdma_dbg_int_int_force_t;
/**
  * @union       dpu_wdma_top_wdma_dbg_int_int_mask_t
  * @address     0x0088
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:wdma_dbg_int_raw,W1C，复位值为0 0x84:wdma_dbg_int_force,W1P，复位值为0 0x88:wdma_dbg_int_mask,RW，复位值为1 0x8c:wdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_master_wr_timeout_mask :  3; /* RW, reset: 0x7, wdma arb1写axi总线超时中断 mask, default 1, int off */
        unsigned int arb0_master_wr_timeout_mask :  2; /* RW, reset: 0x3, wdma arb0写axi总线超时中断 mask, default 1, int off */
        unsigned int mmu_timeout_mask            :  3; /* RW, reset: 0x7, wdma dmmu 预取tlb总线超时中断 mask, default 1, int off */
        unsigned int mmu_tbu_size_err_mask       :  3; /* RW, reset: 0x7, wdma dmmu 返回mmu_tbu_size_err mask, default 1, int off */
        unsigned int mmu_tlb_miss_mask           :  3; /* RW, reset: 0x7, wdma dmmu 返回mmu_tlb_miss_irq mask, default 1, int off */
        unsigned int va_mismatch_mask            :  3; /* RW, reset: 0x7, wdma dmmu 返回va_mismatch_irq mask, default 1, int off */
        unsigned int mmu_resp_err_mask           :  3; /* RW, reset: 0x7, wdma mmu读axi总线resp err mask, default 1, int off */
        unsigned int wdma_resp_err1_mask         :  1; /* RW, reset: 0x1, wdma arb1写axi总线resp err mask, default 1, int off */
        unsigned int wdma_resp_err0_mask         :  1; /* RW, reset: 0x1, wdma arb0写axi总线resp err mask, default 1, int off */
        unsigned int dd_dbg_in_pnum_err_mask     :  1; /* RW, reset: 0x1, dd输入数据量错误中断 mask, default 1, int off */
        unsigned int reserved_0                  :  9; /* NA, reserved */
    } reg;
} dpu_wdma_top_wdma_dbg_int_int_mask_t;
/**
  * @union       dpu_wdma_top_wdma_dbg_int_int_status_t
  * @address     0x008c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x80:wdma_dbg_int_raw,W1C，复位值为0 0x84:wdma_dbg_int_force,W1P，复位值为0 0x88:wdma_dbg_int_mask,RW，复位值为1 0x8c:wdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_master_wr_timeout_status :  3; /* RO, reset: 0x0, wdma arb1写axi总线超时中断 stauts default 0 */
        unsigned int arb0_master_wr_timeout_status :  2; /* RO, reset: 0x0, wdma arb0写axi总线超时中断 stauts default 0 */
        unsigned int mmu_timeout_status            :  3; /* RO, reset: 0x0, wdma dmmu 预取tlb总线超时中断 stauts default 0 */
        unsigned int mmu_tbu_size_err_status       :  3; /* RO, reset: 0x0, wdma dmmu 返回mmu_tbu_size_err stauts default 0 */
        unsigned int mmu_tlb_miss_status           :  3; /* RO, reset: 0x0, wdma dmmu 返回mmu_tlb_miss_irq stauts default 0 */
        unsigned int va_mismatch_status            :  3; /* RO, reset: 0x0, wdma dmmu 返回va_mismatch_irq stauts default 0 */
        unsigned int mmu_resp_err_status           :  3; /* RO, reset: 0x0, wdma mmu读axi总线resp err stauts default 0 */
        unsigned int wdma_resp_err1_status         :  1; /* RO, reset: 0x0, wdma arb1写axi总线resp err stauts default 0 */
        unsigned int wdma_resp_err0_status         :  1; /* RO, reset: 0x0, wdma arb0写axi总线resp err stauts default 0 */
        unsigned int dd_dbg_in_pnum_err_status     :  1; /* RO, reset: 0x0, dd输入数据量错误中断 stauts default 0 */
        unsigned int reserved_0                    :  9; /* NA, reserved */
    } reg;
} dpu_wdma_top_wdma_dbg_int_int_status_t;
/**
  * @union       dpu_wdma_top_wb_dbg_int_int_raw_t
  * @address     0x0090
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x90:wb_int_raw,W1C，复位值为0 0x94:wb_int_force,W1P，复位值为0 0x98:wb_int_mask,RW，复位值为1 0x9c:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_rot_fbc16x16_err_raw      :  1; /* W1C, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 raw, default 0 */
        unsigned int wb0_base_addr_16a_err_raw     :  1; /* W1C, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align raw, default 0 */
        unsigned int wb0_ltopxy_align_err_raw      :  1; /* W1C, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align raw, default 0 */
        unsigned int wb0_yuv_2align_err_raw        :  1; /* W1C, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV raw, default 0 */
        unsigned int wb0_outsize_sub_gt_ori_raw    :  1; /* W1C, reset: 0x0, bit[4] wb0_over max frame width/height raw, default 0 */
        unsigned int wb0_cvt_a_err_raw             :  1; /* W1C, reset: 0x0, bit[5] wb0_cvt_alpha_err raw, default 0 */
        unsigned int wb0_s2t_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[6] wb0_s2t_mem_err raw, default 0 */
        unsigned int wb0_tmg_online_err_raw        :  1; /* W1C, reset: 0x0, bit[7] wb0_tmg &offline raw, default 0 */
        unsigned int wb0_tmg_underrun_irq_raw      :  1; /* W1C, reset: 0x0, bit[8] wb0_tmg_underrun_irq raw, default 0 */
        unsigned int wb0_tmg_start_timeout_irq_raw :  1; /* W1C, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq raw, default 0 */
        unsigned int wb0_tmg_done_timeout_irq_raw  :  1; /* W1C, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq raw, default 0 */
        unsigned int wb0_tmg_cfg_err_raw           :  1; /* W1C, reset: 0x0, bit[11]wb0_tmg_cfg_err raw, default 0 */
        unsigned int wb0_scl_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 raw, default 0 */
        unsigned int wb0_slice_header_err_raw      :  1; /* W1C, reset: 0x0, bit[13]wb0_slice_header_err raw, default 0 */
        unsigned int wb0_wb_in_pnum_err_raw        :  1; /* W1C, reset: 0x0, bit[14]wb0_in_pnum_err raw, default 0 */
        unsigned int wb0_dct_out_pnum_err_raw      :  1; /* W1C, reset: 0x0, bit[15]wb0 dat cvt out pnum err raw, default 0 */
        unsigned int wb1_rot_fbc16x16_err_raw      :  1; /* W1C, reset: 0x0, bit[0] wb1_rot&fbc&~16x16 raw, default 0 */
        unsigned int wb1_base_addr_16a_err_raw     :  1; /* W1C, reset: 0x0, bit[1] fbc mode wb1_base addr not 16align raw, default 0 */
        unsigned int wb1_ltopxy_align_err_raw      :  1; /* W1C, reset: 0x0, bit[2] wb1_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align raw, default 0 */
        unsigned int wb1_yuv_2align_err_raw        :  1; /* W1C, reset: 0x0, bit[3] wb1_crop width 2alogn when YUV raw, default 0 */
        unsigned int wb1_outsize_sub_gt_ori_raw    :  1; /* W1C, reset: 0x0, bit[4] wb1_over max frame width/height raw, default 0 */
        unsigned int wb1_cvt_a_err_raw             :  1; /* W1C, reset: 0x0, bit[5] wb1_cvt_alpha_err raw, default 0 */
        unsigned int wb1_s2t_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[6] wb1_s2t_mem_err raw, default 0 */
        unsigned int wb1_tmg_online_err_raw        :  1; /* W1C, reset: 0x0, bit[7] wb1_tmg &offline raw, default 0 */
        unsigned int wb1_tmg_underrun_irq_raw      :  1; /* W1C, reset: 0x0, bit[8] wb1_tmg_underrun_irq raw, default 0 */
        unsigned int wb1_tmg_start_timeout_irq_raw :  1; /* W1C, reset: 0x0, bit[9] wb1_tmg_start_timeout_irq raw, default 0 */
        unsigned int wb1_tmg_done_timeout_irq_raw  :  1; /* W1C, reset: 0x0, bit[10]wb1_tmg_done_timeout_irq raw, default 0 */
        unsigned int wb1_tmg_cfg_err_raw           :  1; /* W1C, reset: 0x0, bit[11]wb1_tmg_cfg_err raw, default 0 */
        unsigned int wb1_scl_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 raw, default 0 */
        unsigned int wb1_slice_header_err_raw      :  1; /* W1C, reset: 0x0, bit[13]wb1_slice_header_err raw, default 0 */
        unsigned int wb1_wb_in_pnum_err_raw        :  1; /* W1C, reset: 0x0, bit[14]wb1_in_pnum_err raw, default 0 */
        unsigned int wb1_dct_out_pnum_err_raw      :  1; /* W1C, reset: 0x0, bit[15]wb1 dat cvt out pnum err raw, default 0 */
    } reg;
} dpu_wdma_top_wb_dbg_int_int_raw_t;
/**
  * @union       dpu_wdma_top_wb_dbg_int_int_force_t
  * @address     0x0094
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x90:wb_int_raw,W1C，复位值为0 0x94:wb_int_force,W1P，复位值为0 0x98:wb_int_mask,RW，复位值为1 0x9c:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_rot_fbc16x16_err_raw      :  1; /* W1S, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 force, write 1 set, debug use */
        unsigned int wb0_base_addr_16a_err_raw     :  1; /* W1S, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align force, write 1 set, debug use */
        unsigned int wb0_ltopxy_align_err_raw      :  1; /* W1S, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align force, write 1 set, debug use */
        unsigned int wb0_yuv_2align_err_raw        :  1; /* W1S, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV force, write 1 set, debug use */
        unsigned int wb0_outsize_sub_gt_ori_raw    :  1; /* W1S, reset: 0x0, bit[4] wb0_over max frame width/height force, write 1 set, debug use */
        unsigned int wb0_cvt_a_err_raw             :  1; /* W1S, reset: 0x0, bit[5] wb0_cvt_alpha_err force, write 1 set, debug use */
        unsigned int wb0_s2t_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[6] wb0_s2t_mem_err force, write 1 set, debug use */
        unsigned int wb0_tmg_online_err_raw        :  1; /* W1S, reset: 0x0, bit[7] wb0_tmg &offline force, write 1 set, debug use */
        unsigned int wb0_tmg_underrun_irq_raw      :  1; /* W1S, reset: 0x0, bit[8] wb0_tmg_underrun_irq force, write 1 set, debug use */
        unsigned int wb0_tmg_start_timeout_irq_raw :  1; /* W1S, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq force, write 1 set, debug use */
        unsigned int wb0_tmg_done_timeout_irq_raw  :  1; /* W1S, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq force, write 1 set, debug use */
        unsigned int wb0_tmg_cfg_err_raw           :  1; /* W1S, reset: 0x0, bit[11]wb0_tmg_cfg_err force, write 1 set, debug use */
        unsigned int wb0_scl_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 force, write 1 set, debug use */
        unsigned int wb0_slice_header_err_raw      :  1; /* W1S, reset: 0x0, bit[13]wb0_slice_header_err force, write 1 set, debug use */
        unsigned int wb0_wb_in_pnum_err_raw        :  1; /* W1S, reset: 0x0, bit[14]wb0_in_pnum_err force, write 1 set, debug use */
        unsigned int wb0_dct_out_pnum_err_raw      :  1; /* W1S, reset: 0x0, bit[15]wb0 dat cvt out pnum err force, write 1 set, debug use */
        unsigned int wb1_rot_fbc16x16_err_raw      :  1; /* W1S, reset: 0x0, bit[0] wb1_rot&fbc&~16x16 force, write 1 set, debug use */
        unsigned int wb1_base_addr_16a_err_raw     :  1; /* W1S, reset: 0x0, bit[1] fbc mode wb1_base addr not 16align force, write 1 set, debug use */
        unsigned int wb1_ltopxy_align_err_raw      :  1; /* W1S, reset: 0x0, bit[2] wb1_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align force, write 1 set, debug use */
        unsigned int wb1_yuv_2align_err_raw        :  1; /* W1S, reset: 0x0, bit[3] wb1_crop width 2alogn when YUV force, write 1 set, debug use */
        unsigned int wb1_outsize_sub_gt_ori_raw    :  1; /* W1S, reset: 0x0, bit[4] wb1_over max frame width/height force, write 1 set, debug use */
        unsigned int wb1_cvt_a_err_raw             :  1; /* W1S, reset: 0x0, bit[5] wb1_cvt_alpha_err force, write 1 set, debug use */
        unsigned int wb1_s2t_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[6] wb1_s2t_mem_err force, write 1 set, debug use */
        unsigned int wb1_tmg_online_err_raw        :  1; /* W1S, reset: 0x0, bit[7] wb1_tmg &offline force, write 1 set, debug use */
        unsigned int wb1_tmg_underrun_irq_raw      :  1; /* W1S, reset: 0x0, bit[8] wb1_tmg_underrun_irq force, write 1 set, debug use */
        unsigned int wb1_tmg_start_timeout_irq_raw :  1; /* W1S, reset: 0x0, bit[9] wb1_tmg_start_timeout_irq force, write 1 set, debug use */
        unsigned int wb1_tmg_done_timeout_irq_raw  :  1; /* W1S, reset: 0x0, bit[10]wb1_tmg_done_timeout_irq force, write 1 set, debug use */
        unsigned int wb1_tmg_cfg_err_raw           :  1; /* W1S, reset: 0x0, bit[11]wb1_tmg_cfg_err force, write 1 set, debug use */
        unsigned int wb1_scl_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 force, write 1 set, debug use */
        unsigned int wb1_slice_header_err_raw      :  1; /* W1S, reset: 0x0, bit[13]wb1_slice_header_err force, write 1 set, debug use */
        unsigned int wb1_wb_in_pnum_err_raw        :  1; /* W1S, reset: 0x0, bit[14]wb1_in_pnum_err force, write 1 set, debug use */
        unsigned int wb1_dct_out_pnum_err_raw      :  1; /* W1S, reset: 0x0, bit[15]wb1 dat cvt out pnum err force, write 1 set, debug use */
    } reg;
} dpu_wdma_top_wb_dbg_int_int_force_t;
/**
  * @union       dpu_wdma_top_wb_dbg_int_int_mask_t
  * @address     0x0098
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x90:wb_int_raw,W1C，复位值为0 0x94:wb_int_force,W1P，复位值为0 0x98:wb_int_mask,RW，复位值为1 0x9c:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_rot_fbc16x16_err_mask      :  1; /* RW, reset: 0x1, bit[0] wb0_rot&fbc&~16x16 mask, default 1, int off */
        unsigned int wb0_base_addr_16a_err_mask     :  1; /* RW, reset: 0x1, bit[1] fbc mode wb0_base addr not 16align mask, default 1, int off */
        unsigned int wb0_ltopxy_align_err_mask      :  1; /* RW, reset: 0x1, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align mask, default 1, int off */
        unsigned int wb0_yuv_2align_err_mask        :  1; /* RW, reset: 0x1, bit[3] wb0_crop width 2alogn when YUV mask, default 1, int off */
        unsigned int wb0_outsize_sub_gt_ori_mask    :  1; /* RW, reset: 0x1, bit[4] wb0_over max frame width/height mask, default 1, int off */
        unsigned int wb0_cvt_a_err_mask             :  1; /* RW, reset: 0x1, bit[5] wb0_cvt_alpha_err mask, default 1, int off */
        unsigned int wb0_s2t_mem_err_mask           :  1; /* RW, reset: 0x1, bit[6] wb0_s2t_mem_err mask, default 1, int off */
        unsigned int wb0_tmg_online_err_mask        :  1; /* RW, reset: 0x1, bit[7] wb0_tmg &offline mask, default 1, int off */
        unsigned int wb0_tmg_underrun_irq_mask      :  1; /* RW, reset: 0x1, bit[8] wb0_tmg_underrun_irq mask, default 1, int off */
        unsigned int wb0_tmg_start_timeout_irq_mask :  1; /* RW, reset: 0x1, bit[9] wb0_tmg_start_timeout_irq mask, default 1, int off */
        unsigned int wb0_tmg_done_timeout_irq_mask  :  1; /* RW, reset: 0x1, bit[10]wb0_tmg_done_timeout_irq mask, default 1, int off */
        unsigned int wb0_tmg_cfg_err_mask           :  1; /* RW, reset: 0x1, bit[11]wb0_tmg_cfg_err mask, default 1, int off */
        unsigned int wb0_scl_mem_err_mask           :  1; /* RW, reset: 0x1, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 mask, default 1, int off */
        unsigned int wb0_slice_header_err_mask      :  1; /* RW, reset: 0x1, bit[13]wb0_slice_header_err mask, default 1, int off */
        unsigned int wb0_wb_in_pnum_err_mask        :  1; /* RW, reset: 0x1, bit[14]wb0_in_pnum_err mask, default 1, int off */
        unsigned int wb0_dct_out_pnum_err_mask      :  1; /* RW, reset: 0x1, bit[15]wb0 dat cvt out pnum err mask, default 1, int off */
        unsigned int wb1_rot_fbc16x16_err_mask      :  1; /* RW, reset: 0x1, bit[0] wb1_rot&fbc&~16x16 mask, default 1, int off */
        unsigned int wb1_base_addr_16a_err_mask     :  1; /* RW, reset: 0x1, bit[1] fbc mode wb1_base addr not 16align mask, default 1, int off */
        unsigned int wb1_ltopxy_align_err_mask      :  1; /* RW, reset: 0x1, bit[2] wb1_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align mask, default 1, int off */
        unsigned int wb1_yuv_2align_err_mask        :  1; /* RW, reset: 0x1, bit[3] wb1_crop width 2alogn when YUV mask, default 1, int off */
        unsigned int wb1_outsize_sub_gt_ori_mask    :  1; /* RW, reset: 0x1, bit[4] wb1_over max frame width/height mask, default 1, int off */
        unsigned int wb1_cvt_a_err_mask             :  1; /* RW, reset: 0x1, bit[5] wb1_cvt_alpha_err mask, default 1, int off */
        unsigned int wb1_s2t_mem_err_mask           :  1; /* RW, reset: 0x1, bit[6] wb1_s2t_mem_err mask, default 1, int off */
        unsigned int wb1_tmg_online_err_mask        :  1; /* RW, reset: 0x1, bit[7] wb1_tmg &offline mask, default 1, int off */
        unsigned int wb1_tmg_underrun_irq_mask      :  1; /* RW, reset: 0x1, bit[8] wb1_tmg_underrun_irq mask, default 1, int off */
        unsigned int wb1_tmg_start_timeout_irq_mask :  1; /* RW, reset: 0x1, bit[9] wb1_tmg_start_timeout_irq mask, default 1, int off */
        unsigned int wb1_tmg_done_timeout_irq_mask  :  1; /* RW, reset: 0x1, bit[10]wb1_tmg_done_timeout_irq mask, default 1, int off */
        unsigned int wb1_tmg_cfg_err_mask           :  1; /* RW, reset: 0x1, bit[11]wb1_tmg_cfg_err mask, default 1, int off */
        unsigned int wb1_scl_mem_err_mask           :  1; /* RW, reset: 0x1, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 mask, default 1, int off */
        unsigned int wb1_slice_header_err_mask      :  1; /* RW, reset: 0x1, bit[13]wb1_slice_header_err mask, default 1, int off */
        unsigned int wb1_wb_in_pnum_err_mask        :  1; /* RW, reset: 0x1, bit[14]wb1_in_pnum_err mask, default 1, int off */
        unsigned int wb1_dct_out_pnum_err_mask      :  1; /* RW, reset: 0x1, bit[15]wb1 dat cvt out pnum err mask, default 1, int off */
    } reg;
} dpu_wdma_top_wb_dbg_int_int_mask_t;
/**
  * @union       dpu_wdma_top_wb_dbg_int_int_status_t
  * @address     0x009c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x90:wb_int_raw,W1C，复位值为0 0x94:wb_int_force,W1P，复位值为0 0x98:wb_int_mask,RW，复位值为1 0x9c:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_rot_fbc16x16_err_status      :  1; /* RO, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 stauts default 0 */
        unsigned int wb0_base_addr_16a_err_status     :  1; /* RO, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align stauts default 0 */
        unsigned int wb0_ltopxy_align_err_status      :  1; /* RO, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align stauts default 0 */
        unsigned int wb0_yuv_2align_err_status        :  1; /* RO, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV stauts default 0 */
        unsigned int wb0_outsize_sub_gt_ori_status    :  1; /* RO, reset: 0x0, bit[4] wb0_over max frame width/height stauts default 0 */
        unsigned int wb0_cvt_a_err_status             :  1; /* RO, reset: 0x0, bit[5] wb0_cvt_alpha_err stauts default 0 */
        unsigned int wb0_s2t_mem_err_status           :  1; /* RO, reset: 0x0, bit[6] wb0_s2t_mem_err stauts default 0 */
        unsigned int wb0_tmg_online_err_status        :  1; /* RO, reset: 0x0, bit[7] wb0_tmg &offline stauts default 0 */
        unsigned int wb0_tmg_underrun_irq_status      :  1; /* RO, reset: 0x0, bit[8] wb0_tmg_underrun_irq stauts default 0 */
        unsigned int wb0_tmg_start_timeout_irq_status :  1; /* RO, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq stauts default 0 */
        unsigned int wb0_tmg_done_timeout_irq_status  :  1; /* RO, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq stauts default 0 */
        unsigned int wb0_tmg_cfg_err_status           :  1; /* RO, reset: 0x0, bit[11]wb0_tmg_cfg_err stauts default 0 */
        unsigned int wb0_scl_mem_err_status           :  1; /* RO, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 stauts default 0 */
        unsigned int wb0_slice_header_err_status      :  1; /* RO, reset: 0x0, bit[13]wb0_slice_header_err stauts default 0 */
        unsigned int wb0_wb_in_pnum_err_status        :  1; /* RO, reset: 0x0, bit[14]wb0_in_pnum_err stauts default 0 */
        unsigned int wb0_dct_out_pnum_err_status      :  1; /* RO, reset: 0x0, bit[15]wb0 dat cvt out pnum err stauts default 0 */
        unsigned int wb1_rot_fbc16x16_err_status      :  1; /* RO, reset: 0x0, bit[0] wb1_rot&fbc&~16x16 stauts default 0 */
        unsigned int wb1_base_addr_16a_err_status     :  1; /* RO, reset: 0x0, bit[1] fbc mode wb1_base addr not 16align stauts default 0 */
        unsigned int wb1_ltopxy_align_err_status      :  1; /* RO, reset: 0x0, bit[2] wb1_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align stauts default 0 */
        unsigned int wb1_yuv_2align_err_status        :  1; /* RO, reset: 0x0, bit[3] wb1_crop width 2alogn when YUV stauts default 0 */
        unsigned int wb1_outsize_sub_gt_ori_status    :  1; /* RO, reset: 0x0, bit[4] wb1_over max frame width/height stauts default 0 */
        unsigned int wb1_cvt_a_err_status             :  1; /* RO, reset: 0x0, bit[5] wb1_cvt_alpha_err stauts default 0 */
        unsigned int wb1_s2t_mem_err_status           :  1; /* RO, reset: 0x0, bit[6] wb1_s2t_mem_err stauts default 0 */
        unsigned int wb1_tmg_online_err_status        :  1; /* RO, reset: 0x0, bit[7] wb1_tmg &offline stauts default 0 */
        unsigned int wb1_tmg_underrun_irq_status      :  1; /* RO, reset: 0x0, bit[8] wb1_tmg_underrun_irq stauts default 0 */
        unsigned int wb1_tmg_start_timeout_irq_status :  1; /* RO, reset: 0x0, bit[9] wb1_tmg_start_timeout_irq stauts default 0 */
        unsigned int wb1_tmg_done_timeout_irq_status  :  1; /* RO, reset: 0x0, bit[10]wb1_tmg_done_timeout_irq stauts default 0 */
        unsigned int wb1_tmg_cfg_err_status           :  1; /* RO, reset: 0x0, bit[11]wb1_tmg_cfg_err stauts default 0 */
        unsigned int wb1_scl_mem_err_status           :  1; /* RO, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 stauts default 0 */
        unsigned int wb1_slice_header_err_status      :  1; /* RO, reset: 0x0, bit[13]wb1_slice_header_err stauts default 0 */
        unsigned int wb1_wb_in_pnum_err_status        :  1; /* RO, reset: 0x0, bit[14]wb1_in_pnum_err stauts default 0 */
        unsigned int wb1_dct_out_pnum_err_status      :  1; /* RO, reset: 0x0, bit[15]wb1 dat cvt out pnum err stauts default 0 */
    } reg;
} dpu_wdma_top_wb_dbg_int_int_status_t;
/**
  * @union       dpu_wdma_top_arb0_debug_info_t
  * @address     0x00d0
  * @brief       arbiter debug0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb0_debug_info : 32; /* RO, reset: 0x00030000, bit7:0 axi read outstanding counter\nbit15:8 axi write outstanding counter\nbit16 axi wid fifo empty status (1: empty)\nbit17 axi wdata fifo empty status (1:empty)\nothers: rsvd */
    } reg;
} dpu_wdma_top_arb0_debug_info_t;
/**
  * @union       dpu_wdma_top_arb1_debug_info_t
  * @address     0x00d4
  * @brief       arbiter debug1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int arb1_debug_info : 32; /* RO, reset: 0x00030000, bit7:0 axi read outstanding counter\nbit15:8 axi write outstanding counter\nbit16 axi wid fifo empty status (1: empty)\nbit17 axi wdata fifo empty status (1:empty)\nothers: rsvd */
    } reg;
} dpu_wdma_top_arb1_debug_info_t;


#endif /* __DPU_WDMA_TOP_REGIF_H__ */
