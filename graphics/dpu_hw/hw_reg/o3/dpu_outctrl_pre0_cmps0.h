/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_outctrl_pre0_cmps0
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 512Byte
 * GenerateDate : 2025-02-18 19:19:16
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_OUTCTRL_PRE0_CMPS0_REGIF_H__
#define __DPU_OUTCTRL_PRE0_CMPS0_REGIF_H__

#define DPU_OUTCTRL_PRE0_CMPS0_REG_DEFAULT_NS                                    0x0000
#define DPU_OUTCTRL_PRE0_CMPS0_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                                 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_REG_DEFAULT_SE                                    0x0004
#define DPU_OUTCTRL_PRE0_CMPS0_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                                 0 /* reg_default_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS                                      0x000c
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                                  0
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                                   0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                                  1
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                                   0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                                   2
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                    0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE                                      0x0010
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                               0
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                                0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                               1
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                                0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                                2
#define DPU_OUTCTRL_PRE0_CMPS0_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                                 0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_FORCE_PULSE                                       0x0014
#define DPU_OUTCTRL_PRE0_CMPS0_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                                0 /* force_update_pulse, W1P, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_FORCE_PULSE_SE                                    0x0018
#define DPU_OUTCTRL_PRE0_CMPS0_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                          0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_SECU_EN                                           0x001c
#define DPU_OUTCTRL_PRE0_CMPS0_SECU_EN_SECU_EN_SHIFT                                               0
#define DPU_OUTCTRL_PRE0_CMPS0_SECU_EN_SECU_EN_MASK                                                0x00000001 /* secu_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN                                          0x0040
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN_SPLIT_EN_SHIFT                                             3
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_EN_SPLIT_EN_MASK                                              0x00000008 /* split_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_OVERLAP                                     0x0044
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_OVERLAP_SPLIT_OVERLAP_SHIFT                                   0
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_OVERLAP_SPLIT_OVERLAP_MASK                                    0x000000ff /* split_overlap, RW, 8 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_SPLIT_DBG_CNT                                     0x0048
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_X                                            0x0050
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_X_CROP1_X_LEFT_SHIFT                                           0
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_X_CROP1_X_LEFT_MASK                                            0x0000ffff /* crop1_x_left, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_X_CROP1_X_RIGHT_SHIFT                                          16
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_X_CROP1_X_RIGHT_MASK                                           0xffff0000 /* crop1_x_right, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_Y                                            0x0054
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_Y_CROP1_Y_TOP_SHIFT                                            0
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_Y_CROP1_Y_TOP_MASK                                             0x0000ffff /* crop1_y_top, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_Y_CROP1_Y_BOT_SHIFT                                            16
#define DPU_OUTCTRL_PRE0_CMPS0_CROP_Y_CROP1_Y_BOT_MASK                                             0xffff0000 /* crop1_y_bot, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN                                        0x0060
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_EN_SHIFT                                         0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_EN_MASK                                          0x00000001 /* DSC0_P0_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_CLR_PER_FRM_EN_SHIFT                             1
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_CLR_PER_FRM_EN_MASK                              0x00000002 /* DSC0_P0_CLR_PER_FRM_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_RELOAD_MODE_SHIFT                                2
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_EN_DSC0_P0_RELOAD_MODE_MASK                                 0x00000004 /* DSC0_P0_RELOAD_MODE, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN                                        0x0064
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_EN_SHIFT                                         0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_EN_MASK                                          0x00000001 /* DSC0_P1_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_CLR_PER_FRM_EN_SHIFT                             1
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_CLR_PER_FRM_EN_MASK                              0x00000002 /* DSC0_P1_CLR_PER_FRM_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_RELOAD_MODE_SHIFT                                2
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_EN_DSC0_P1_RELOAD_MODE_MASK                                 0x00000004 /* DSC0_P1_RELOAD_MODE, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME                                      0x0068
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME_DSC0_P0_CLR_CNT_MAX_SHIFT                              0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME_DSC0_P0_CLR_CNT_MAX_MASK                               0x0000ffff /* DSC0_P0_CLR_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME_DSC0_P0_RELOAD_CNT_MAX_SHIFT                           16
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_TIME_DSC0_P0_RELOAD_CNT_MAX_MASK                            0xffff0000 /* DSC0_P0_RELOAD_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME                                      0x006c
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME_DSC0_P1_CLR_CNT_MAX_SHIFT                              0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME_DSC0_P1_CLR_CNT_MAX_MASK                               0x0000ffff /* DSC0_P1_CLR_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME_DSC0_P1_RELOAD_CNT_MAX_SHIFT                           16
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_TIME_DSC0_P1_RELOAD_CNT_MAX_MASK                            0xffff0000 /* DSC0_P1_RELOAD_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC                                          0x0070
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC_DSC0_P0_CRC_DAT_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC_DSC0_P0_CRC_DAT_MASK                                       0x0000ffff /* DSC0_P0_CRC_DAT, RO, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC_DSC0_P1_CRC_DAT_SHIFT                                      16
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_CRC_DSC0_P1_CRC_DAT_MASK                                       0xffff0000 /* DSC0_P1_CRC_DAT, RO, 16 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR                                       0x0074
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR_P0_SPR_RB_SWAP_SHIFT                                    0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR_P0_SPR_RB_SWAP_MASK                                     0x00000001 /* p0_spr_rb_swap, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR_P0_SPR_FORMAT_SHIFT                                     1
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_SPR_P0_SPR_FORMAT_MASK                                      0x00000002 /* p0_spr_format, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR                                       0x0078
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR_P1_SPR_RB_SWAP_SHIFT                                    0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR_P1_SPR_RB_SWAP_MASK                                     0x00000001 /* p1_spr_rb_swap, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR_P1_SPR_FORMAT_SHIFT                                     1
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_SPR_P1_SPR_FORMAT_MASK                                      0x00000002 /* p1_spr_format, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR                                 0x0080
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR_DSC0_PQ0_CROP0_SEL_SHIFT                          0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR_DSC0_PQ0_CROP0_SEL_MASK                           0x00000003 /* dsc0_pq0_crop0_sel, RW, 2 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR_DSC0_PQ0_CROP1_SEL_SHIFT                          4
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ0_CROSSBAR_DSC0_PQ0_CROP1_SEL_MASK                           0x00000030 /* dsc0_pq0_crop1_sel, RW, 2 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR                                 0x0084
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR_DSC0_PQ1_SEL_SHIFT                                0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_PQ1_CROSSBAR_DSC0_PQ1_SEL_MASK                                 0x00000003 /* dsc0_pq1_sel, RW, 2 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR                                  0x0088
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_DSC_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_DSC_SEL_MASK                                       0x00000001 /* dsc_sel, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_DBR_SEL_SHIFT                                      4
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_DBR_SEL_MASK                                       0x00000010 /* dbr_sel, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_SINGLE_SBS_SEL_SHIFT                               12
#define DPU_OUTCTRL_PRE0_CMPS0_DSC_DBR_CROSSBAR_SINGLE_SBS_SEL_MASK                                0x00001000 /* single_sbs_sel, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P0_CORE_ERR_MASK                             0x008c
#define DPU_OUTCTRL_PRE0_CMPS0_DSC0_P1_CORE_ERR_MASK                             0x0090
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR                                    0x0094
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR_OBUF0_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF0_CROSSBAR_OBUF0_SEL_MASK                                       0x0000003f /* obuf0_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR                                    0x0098
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR_OBUF1_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF1_CROSSBAR_OBUF1_SEL_MASK                                       0x0000003f /* obuf1_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR                                    0x009c
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR_OBUF2_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF2_CROSSBAR_OBUF2_SEL_MASK                                       0x0000003f /* obuf2_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR                                    0x00a0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR_OBUF3_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF3_CROSSBAR_OBUF3_SEL_MASK                                       0x0000003f /* obuf3_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR                                    0x00a4
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR_OBUF4_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF4_CROSSBAR_OBUF4_SEL_MASK                                       0x0000003f /* obuf4_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR                                    0x00a8
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR_OBUF5_SEL_SHIFT                                      0
#define DPU_OUTCTRL_PRE0_CMPS0_OBUF5_CROSSBAR_OBUF5_SEL_MASK                                       0x0000003f /* obuf5_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST                                          0x00ac
#define DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST_TPG_SRC_SEL_SHIFT                                          0
#define DPU_OUTCTRL_PRE0_CMPS0_TMG_TEST_TPG_SRC_SEL_MASK                                           0x0000003f /* tpg_src_sel, RW, 6 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW                          0x00f0
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_P1_RELOAD_TIMEOUT_RAW_SHIFT           0 /* dsc0_p1_reload_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_P1_CLR_TIMEOUT_RAW_SHIFT              1 /* dsc0_p1_clr_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_P0_RELOAD_TIMEOUT_RAW_SHIFT           2 /* dsc0_p0_reload_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_P0_CLR_TIMEOUT_RAW_SHIFT              3 /* dsc0_p0_clr_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_CROSS_BAR_MUX0_SEL_ERR_RAW_SHIFT      4 /* dsc0_cross_bar_mux0_sel_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DSC0_CROSS_BAR_MUX1_SEL_ERR_RAW_SHIFT      5 /* dsc0_cross_bar_mux1_sel_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL0_ERR_RAW_SHIFT          6 /* obuf_cross_bar_sel0_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL1_ERR_RAW_SHIFT          7 /* obuf_cross_bar_sel1_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL2_ERR_RAW_SHIFT          8 /* obuf_cross_bar_sel2_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL3_ERR_RAW_SHIFT          9 /* obuf_cross_bar_sel3_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL4_ERR_RAW_SHIFT          10 /* obuf_cross_bar_sel4_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_OBUF_CROSS_BAR_SEL5_ERR_RAW_SHIFT          11 /* obuf_cross_bar_sel5_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_RAW_DDWR_PACKING_FIFO_FULL_RAW_SHIFT           12 /* ddwr_packing_fifo_full_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE                        0x00f4
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_P1_RELOAD_TIMEOUT_RAW_SHIFT         0 /* dsc0_p1_reload_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_P1_CLR_TIMEOUT_RAW_SHIFT            1 /* dsc0_p1_clr_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_P0_RELOAD_TIMEOUT_RAW_SHIFT         2 /* dsc0_p0_reload_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_P0_CLR_TIMEOUT_RAW_SHIFT            3 /* dsc0_p0_clr_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_CROSS_BAR_MUX0_SEL_ERR_RAW_SHIFT    4 /* dsc0_cross_bar_mux0_sel_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DSC0_CROSS_BAR_MUX1_SEL_ERR_RAW_SHIFT    5 /* dsc0_cross_bar_mux1_sel_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL0_ERR_RAW_SHIFT        6 /* obuf_cross_bar_sel0_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL1_ERR_RAW_SHIFT        7 /* obuf_cross_bar_sel1_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL2_ERR_RAW_SHIFT        8 /* obuf_cross_bar_sel2_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL3_ERR_RAW_SHIFT        9 /* obuf_cross_bar_sel3_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL4_ERR_RAW_SHIFT        10 /* obuf_cross_bar_sel4_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_OBUF_CROSS_BAR_SEL5_ERR_RAW_SHIFT        11 /* obuf_cross_bar_sel5_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_FORCE_DDWR_PACKING_FIFO_FULL_RAW_SHIFT         12 /* ddwr_packing_fifo_full_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK                         0x00f8
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P1_RELOAD_TIMEOUT_MASK_SHIFT         0
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P1_RELOAD_TIMEOUT_MASK_MASK          0x00000001 /* dsc0_p1_reload_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P1_CLR_TIMEOUT_MASK_SHIFT            1
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P1_CLR_TIMEOUT_MASK_MASK             0x00000002 /* dsc0_p1_clr_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P0_RELOAD_TIMEOUT_MASK_SHIFT         2
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P0_RELOAD_TIMEOUT_MASK_MASK          0x00000004 /* dsc0_p0_reload_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P0_CLR_TIMEOUT_MASK_SHIFT            3
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_P0_CLR_TIMEOUT_MASK_MASK             0x00000008 /* dsc0_p0_clr_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_CROSS_BAR_MUX0_SEL_ERR_MASK_SHIFT    4
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_CROSS_BAR_MUX0_SEL_ERR_MASK_MASK     0x00000010 /* dsc0_cross_bar_mux0_sel_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_CROSS_BAR_MUX1_SEL_ERR_MASK_SHIFT    5
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DSC0_CROSS_BAR_MUX1_SEL_ERR_MASK_MASK     0x00000020 /* dsc0_cross_bar_mux1_sel_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL0_ERR_MASK_SHIFT        6
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL0_ERR_MASK_MASK         0x00000040 /* obuf_cross_bar_sel0_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL1_ERR_MASK_SHIFT        7
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL1_ERR_MASK_MASK         0x00000080 /* obuf_cross_bar_sel1_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL2_ERR_MASK_SHIFT        8
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL2_ERR_MASK_MASK         0x00000100 /* obuf_cross_bar_sel2_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL3_ERR_MASK_SHIFT        9
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL3_ERR_MASK_MASK         0x00000200 /* obuf_cross_bar_sel3_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL4_ERR_MASK_SHIFT        10
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL4_ERR_MASK_MASK         0x00000400 /* obuf_cross_bar_sel4_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL5_ERR_MASK_SHIFT        11
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_OBUF_CROSS_BAR_SEL5_ERR_MASK_MASK         0x00000800 /* obuf_cross_bar_sel5_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DDWR_PACKING_FIFO_FULL_MASK_SHIFT         12
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_MASK_DDWR_PACKING_FIFO_FULL_MASK_MASK          0x00003000 /* ddwr_packing_fifo_full_mask, RW, 2 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS                       0x00fc
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P1_RELOAD_TIMEOUT_STATUS_SHIFT     0
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P1_RELOAD_TIMEOUT_STATUS_MASK      0x00000001 /* dsc0_p1_reload_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P1_CLR_TIMEOUT_STATUS_SHIFT        1
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P1_CLR_TIMEOUT_STATUS_MASK         0x00000002 /* dsc0_p1_clr_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P0_RELOAD_TIMEOUT_STATUS_SHIFT     2
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P0_RELOAD_TIMEOUT_STATUS_MASK      0x00000004 /* dsc0_p0_reload_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P0_CLR_TIMEOUT_STATUS_SHIFT        3
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_P0_CLR_TIMEOUT_STATUS_MASK         0x00000008 /* dsc0_p0_clr_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_CROSS_BAR_MUX0_SEL_ERR_STATUS_SHIFT 4
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_CROSS_BAR_MUX0_SEL_ERR_STATUS_MASK  0x00000010 /* dsc0_cross_bar_mux0_sel_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_CROSS_BAR_MUX1_SEL_ERR_STATUS_SHIFT 5
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DSC0_CROSS_BAR_MUX1_SEL_ERR_STATUS_MASK  0x00000020 /* dsc0_cross_bar_mux1_sel_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL0_ERR_STATUS_SHIFT    6
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL0_ERR_STATUS_MASK     0x00000040 /* obuf_cross_bar_sel0_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL1_ERR_STATUS_SHIFT    7
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL1_ERR_STATUS_MASK     0x00000080 /* obuf_cross_bar_sel1_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL2_ERR_STATUS_SHIFT    8
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL2_ERR_STATUS_MASK     0x00000100 /* obuf_cross_bar_sel2_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL3_ERR_STATUS_SHIFT    9
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL3_ERR_STATUS_MASK     0x00000200 /* obuf_cross_bar_sel3_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL4_ERR_STATUS_SHIFT    10
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL4_ERR_STATUS_MASK     0x00000400 /* obuf_cross_bar_sel4_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL5_ERR_STATUS_SHIFT    11
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_OBUF_CROSS_BAR_SEL5_ERR_STATUS_MASK     0x00000800 /* obuf_cross_bar_sel5_err_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DDWR_PACKING_FIFO_FULL_STATUS_SHIFT     12
#define DPU_OUTCTRL_PRE0_CMPS0_OUTCTRL_PRE0_INT_INT_STATUS_DDWR_PACKING_FIFO_FULL_STATUS_MASK      0x00003000 /* ddwr_packing_fifo_full_status, RO, 2 bit */



/**
  * @union       dpu_outctrl_pre0_cmps0_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_reg_default_ns_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_reg_default_se_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_reload_en_ns_t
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
} dpu_outctrl_pre0_cmps0_reload_en_ns_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_reload_en_se_t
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
} dpu_outctrl_pre0_cmps0_reload_en_se_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_force_pulse_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_force_pulse_se_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_secu_en_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_split_en_t
  * @address     0x0040
  * @brief       split使能寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  3; /* NA, Reserved */
        unsigned int split_en   :  1; /* RW, reset: 0x0, 1:enable 0:disable */
        unsigned int reserved_1 : 28; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_split_en_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_split_overlap_t
  * @address     0x0044
  * @brief       split overlap寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int split_overlap :  8; /* RW, reset: 0x00,  */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_split_overlap_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_split_dbg_cnt_t
  * @address     0x0048
  * @brief       split DEBUG寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int split_proc_location : 32; /* RO, reset: 0x00000000, 统计split_proc_px_cnt和split_proc_ln_cnt（减1读取）, before split.\n{2'h0, split_proc_px_cnt[13:0], 2'h0, split_proc_ln_cnt[13:0]} */
    } reg;
} dpu_outctrl_pre0_cmps0_split_dbg_cnt_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_crop_x_t
  * @address     0x0050
  * @brief       crop x 配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop1_x_left  : 16; /* RW, reset: 0x0000, crop0 horizotal start point */
        unsigned int crop1_x_right : 16; /* RW, reset: 0x0000, crop0 horizotal end point */
    } reg;
} dpu_outctrl_pre0_cmps0_crop_x_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_crop_y_t
  * @address     0x0054
  * @brief       crop y 配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int crop1_y_top : 16; /* RW, reset: 0x0000, crop0 vertical start line */
        unsigned int crop1_y_bot : 16; /* RW, reset: 0x0000, crop0 vertical end line */
    } reg;
} dpu_outctrl_pre0_cmps0_crop_y_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p0_en_t
  * @address     0x0060
  * @brief       DSC0 IP 使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p0_en             :  1; /* RW, reset: 0x0, 1:dsc0 port0 enable */
        unsigned int dsc0_p0_clr_per_frm_en :  1; /* RW, reset: 0x0, 0:dsc0 port0内部自动选择是否接收前级clr；1:dsc0 port0can be clr when clr of input is valid */
        unsigned int dsc0_p0_reload_mode    :  1; /* RW, reset: 0x0, 0：dsc0 port0 can revceive reload every frame;1:dsc0 port0 can't be reloaded when reload of input is valid */
        unsigned int reserved_0             : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p0_en_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p1_en_t
  * @address     0x0064
  * @brief       DSC0 IP 使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_en             :  1; /* RW, reset: 0x0, 1:dsc0 port0 enable */
        unsigned int dsc0_p1_clr_per_frm_en :  1; /* RW, reset: 0x0, 0:dsc0 port0内部自动选择是否接收前级clr；1:dsc0 port0can be clr when clr of input is valid */
        unsigned int dsc0_p1_reload_mode    :  1; /* RW, reset: 0x0, 0：dsc0 port1 can revceive reload every frame;1:dsc0 port1 can't be reloaded when reload of input is valid */
        unsigned int reserved_0             : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p1_en_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p0_time_t
  * @address     0x0068
  * @brief       DSC0 P0 RELOAD CLR CNT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p0_clr_cnt_max    : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 clr timeout counter */
        unsigned int dsc0_p0_reload_cnt_max : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 reload timeout counter */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p0_time_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p1_time_t
  * @address     0x006c
  * @brief       DSC0 P1 RELOAD CLR CNT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_clr_cnt_max    : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 clr timeout counter */
        unsigned int dsc0_p1_reload_cnt_max : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 reload timeout counter */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p1_time_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_crc_t
  * @address     0x0070
  * @brief       DSC0 CRC
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p0_crc_dat : 16; /* RO, reset: 0x0000, for test */
        unsigned int dsc0_p1_crc_dat : 16; /* RO, reset: 0x0000, for test */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_crc_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p0_spr_t
  * @address     0x0074
  * @brief       DSC0 P0 SPR配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p0_spr_rb_swap :  1; /* RW, reset: 0x0, SPR像素 UV对应：\n0：R for Cr\n1：B for Cr */
        unsigned int p0_spr_format  :  1; /* RW, reset: 0x0, SPR像素排布方式：\n0：偶数行RG GB\n1：偶数行GB RG */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p0_spr_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p1_spr_t
  * @address     0x0078
  * @brief       DSC0 P1 SPR配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int p1_spr_rb_swap :  1; /* RW, reset: 0x0, SPR像素 UV对应：\n0：R for Cr\n1：B for Cr */
        unsigned int p1_spr_format  :  1; /* RW, reset: 0x0, SPR像素排布方式：\n0：偶数行RG GB\n1：偶数行GB RG */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p1_spr_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_pq0_crossbar_t
  * @address     0x0080
  * @brief       DSC0_PQ0_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_pq0_crop0_sel :  2; /* RW, reset: 0x0, bit0: mux0; bit1: mux1\n0: off; 1: on */
        unsigned int reserved_0         :  2; /* NA, Reserved */
        unsigned int dsc0_pq0_crop1_sel :  2; /* RW, reset: 0x0, bit0: mux0; bit1: mux1\n0: off; 1: on */
        unsigned int reserved_1         : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_pq0_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_pq1_crossbar_t
  * @address     0x0084
  * @brief       DSC0_PQ1_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_pq1_sel :  2; /* RW, reset: 0x0, bit0: mux0; bit1: mux1\n0: off; 1: on */
        unsigned int reserved_0   : 30; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_pq1_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc_dbr_crossbar_t
  * @address     0x0088
  * @brief       DD通路选择寄存器
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc_sel        :  1; /* RW, reset: 0x0, 0: select NA; 1: select dsc; */
        unsigned int reserved_0     :  3; /* NA, Reserved */
        unsigned int dbr_sel        :  1; /* RW, reset: 0x0, 0: select NA; 1: select deburnin; */
        unsigned int reserved_1     :  7; /* NA, Reserved */
        unsigned int single_sbs_sel :  1; /* RW, reset: 0x0, Dsc mode, 0: select single mode; 1:select SBS mode */
        unsigned int reserved_2     : 19; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc_dbr_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p0_core_err_mask_t
  * @address     0x008c
  * @brief       屏蔽dsc_core输出的对于DPU无效的中断状态
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p0_core_err_mask : 32; /* RW, reset: 0xffffffff, [0]0：dsc_p0_err信号在ECW==120ffff时为1；1：dsc_p0_err信号在ECW==120ffff时为0;\n[13:1]reversed 作为预留寄存器使用 */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p0_core_err_mask_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_dsc0_p1_core_err_mask_t
  * @address     0x0090
  * @brief       屏蔽dsc_core输出的对于DPU无效的中断状态
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_core_err_mask : 32; /* RW, reset: 0xffffffff, [0]0：dsc_p1_err信号在ECW==120ffff时为1；1：dsc_p1_err信号在ECW==120ffff时为0;\n[13:1]reversed 作为预留寄存器使用 */
    } reg;
} dpu_outctrl_pre0_cmps0_dsc0_p1_core_err_mask_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf0_crossbar_t
  * @address     0x0094
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf0_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf1_crossbar_t
  * @address     0x0098
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf1_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf2_crossbar_t
  * @address     0x009c
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf2_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf3_crossbar_t
  * @address     0x00a0
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf3_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf4_crossbar_t
  * @address     0x00a4
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf4_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_obuf5_crossbar_t
  * @address     0x00a8
  * @brief       obuf_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_sel  :  6; /* RW, reset: 0x00, mux X output is controled by bit X;\n0: off; 1: on */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_obuf5_crossbar_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_tmg_test_t
  * @address     0x00ac
  * @brief       TMG自测配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpg_src_sel :  6; /* RW, reset: 0x00, TMG自测，clr/reload/start来源选择\n0: test mode off; 1: test mode on */
        unsigned int reserved_0  : 26; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_tmg_test_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_raw_t
  * @address     0x00f0
  * @brief        RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_reload_timeout_raw      :  1; /* W1C, reset: 0x0, dsc0_p1_reload_timeout raw, default 0 */
        unsigned int dsc0_p1_clr_timeout_raw         :  1; /* W1C, reset: 0x0, dsc0_p1_clr_timeout raw, default 0 */
        unsigned int dsc0_p0_reload_timeout_raw      :  1; /* W1C, reset: 0x0, dsc0_p0_reload_timeout raw, default 0 */
        unsigned int dsc0_p0_clr_timeout_raw         :  1; /* W1C, reset: 0x0, dsc0_p0_clr_timeout raw, default 0 */
        unsigned int dsc0_cross_bar_mux0_sel_err_raw :  1; /* W1C, reset: 0x0, dsc0_cross_bar_mux0_sel_err, mux0 output is multi-driven raw, default 0 */
        unsigned int dsc0_cross_bar_mux1_sel_err_raw :  1; /* W1C, reset: 0x0, dsc0_cross_bar_mux1_sel_err, mux1 output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel0_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel1_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel2_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel3_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel4_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int obuf_cross_bar_sel5_err_raw     :  1; /* W1C, reset: 0x0, mux X output is multi-driven raw, default 0 */
        unsigned int ddwr_packing_fifo_full_raw      :  2; /* W1C, reset: 0x0, ddwr packing fifo full flag raw, default 0 */
        unsigned int reserved_0                      : 18; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_raw_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_force_t
  * @address     0x00f4
  * @brief        RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_reload_timeout_raw      :  1; /* W1S, reset: 0x0, dsc0_p1_reload_timeout force, write 1 set, debug use */
        unsigned int dsc0_p1_clr_timeout_raw         :  1; /* W1S, reset: 0x0, dsc0_p1_clr_timeout force, write 1 set, debug use */
        unsigned int dsc0_p0_reload_timeout_raw      :  1; /* W1S, reset: 0x0, dsc0_p0_reload_timeout force, write 1 set, debug use */
        unsigned int dsc0_p0_clr_timeout_raw         :  1; /* W1S, reset: 0x0, dsc0_p0_clr_timeout force, write 1 set, debug use */
        unsigned int dsc0_cross_bar_mux0_sel_err_raw :  1; /* W1S, reset: 0x0, dsc0_cross_bar_mux0_sel_err, mux0 output is multi-driven force, write 1 set, debug use */
        unsigned int dsc0_cross_bar_mux1_sel_err_raw :  1; /* W1S, reset: 0x0, dsc0_cross_bar_mux1_sel_err, mux1 output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel0_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel1_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel2_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel3_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel4_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int obuf_cross_bar_sel5_err_raw     :  1; /* W1S, reset: 0x0, mux X output is multi-driven force, write 1 set, debug use */
        unsigned int ddwr_packing_fifo_full_raw      :  2; /* W1S, reset: 0x0, ddwr packing fifo full flag force, write 1 set, debug use */
        unsigned int reserved_0                      : 18; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_force_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_mask_t
  * @address     0x00f8
  * @brief        RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_reload_timeout_mask      :  1; /* RW, reset: 0x1, dsc0_p1_reload_timeout mask, default 1, int off */
        unsigned int dsc0_p1_clr_timeout_mask         :  1; /* RW, reset: 0x1, dsc0_p1_clr_timeout mask, default 1, int off */
        unsigned int dsc0_p0_reload_timeout_mask      :  1; /* RW, reset: 0x1, dsc0_p0_reload_timeout mask, default 1, int off */
        unsigned int dsc0_p0_clr_timeout_mask         :  1; /* RW, reset: 0x1, dsc0_p0_clr_timeout mask, default 1, int off */
        unsigned int dsc0_cross_bar_mux0_sel_err_mask :  1; /* RW, reset: 0x1, dsc0_cross_bar_mux0_sel_err, mux0 output is multi-driven mask, default 1, int off */
        unsigned int dsc0_cross_bar_mux1_sel_err_mask :  1; /* RW, reset: 0x1, dsc0_cross_bar_mux1_sel_err, mux1 output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel0_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel1_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel2_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel3_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel4_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int obuf_cross_bar_sel5_err_mask     :  1; /* RW, reset: 0x1, mux X output is multi-driven mask, default 1, int off */
        unsigned int ddwr_packing_fifo_full_mask      :  2; /* RW, reset: 0x3, ddwr packing fifo full flag mask, default 1, int off */
        unsigned int reserved_0                       : 18; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_mask_t;
/**
  * @union       dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_status_t
  * @address     0x00fc
  * @brief        RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc0_p1_reload_timeout_status      :  1; /* RO, reset: 0x0, dsc0_p1_reload_timeout stauts default 0 */
        unsigned int dsc0_p1_clr_timeout_status         :  1; /* RO, reset: 0x0, dsc0_p1_clr_timeout stauts default 0 */
        unsigned int dsc0_p0_reload_timeout_status      :  1; /* RO, reset: 0x0, dsc0_p0_reload_timeout stauts default 0 */
        unsigned int dsc0_p0_clr_timeout_status         :  1; /* RO, reset: 0x0, dsc0_p0_clr_timeout stauts default 0 */
        unsigned int dsc0_cross_bar_mux0_sel_err_status :  1; /* RO, reset: 0x0, dsc0_cross_bar_mux0_sel_err, mux0 output is multi-driven stauts default 0 */
        unsigned int dsc0_cross_bar_mux1_sel_err_status :  1; /* RO, reset: 0x0, dsc0_cross_bar_mux1_sel_err, mux1 output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel0_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel1_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel2_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel3_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel4_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int obuf_cross_bar_sel5_err_status     :  1; /* RO, reset: 0x0, mux X output is multi-driven stauts default 0 */
        unsigned int ddwr_packing_fifo_full_status      :  2; /* RO, reset: 0x0, ddwr packing fifo full flag stauts default 0 */
        unsigned int reserved_0                         : 18; /* NA, reserved */
    } reg;
} dpu_outctrl_pre0_cmps0_outctrl_pre0_int_int_status_t;


#endif /* __DPU_OUTCTRL_PRE0_CMPS0_REGIF_H__ */
