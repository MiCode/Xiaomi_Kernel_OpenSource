/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_obuf
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 3KiB
 * GenerateDate : 2025-02-18 19:19:12
 * author/date  : 2024.8.29/wangmingguang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_OBUF_REGIF_H__
#define __DPU_OBUF_REGIF_H__

#define DPU_OBUF_REG_DEFAULT_NS                   0x0000
#define DPU_OBUF_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                            0 /* reg_default_ns, W1P, 1 bit */
#define DPU_OBUF_REG_DEFAULT_SE                   0x0004
#define DPU_OBUF_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                            0 /* reg_default_se, W1P, 1 bit */
#define DPU_OBUF_RELOAD_EN_NS                     0x000c
#define DPU_OBUF_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                             0
#define DPU_OBUF_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                              0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_OBUF_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                             1
#define DPU_OBUF_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                              0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_OBUF_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                              2
#define DPU_OBUF_RELOAD_EN_NS_SHADOW_READ_EN_MASK                               0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_OBUF_RELOAD_EN_SE                     0x0010
#define DPU_OBUF_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                          0
#define DPU_OBUF_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                           0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_OBUF_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                          1
#define DPU_OBUF_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                           0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_OBUF_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                           2
#define DPU_OBUF_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                            0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_OBUF_FORCE_PULSE                      0x0014
#define DPU_OBUF_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                           0 /* force_update_pulse, W1P, 1 bit */
#define DPU_OBUF_FORCE_PULSE_SE                   0x0018
#define DPU_OBUF_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                     0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_OBUF_SECU_EN                          0x001c
#define DPU_OBUF_SECU_EN_SECU_EN_SHIFT                                          0
#define DPU_OBUF_SECU_EN_SECU_EN_MASK                                           0x00000001 /* secu_en, RW, 1 bit */
#define DPU_OBUF_LBUS_ERR_IRQ_INT_RAW             0x0020
#define DPU_OBUF_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                    0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_OBUF_LBUS_ERR_IRQ_INT_FORCE           0x0024
#define DPU_OBUF_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                  0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_OBUF_LBUS_ERR_IRQ_INT_MASK            0x0028
#define DPU_OBUF_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                  0
#define DPU_OBUF_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                   0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_OBUF_LBUS_ERR_IRQ_INT_STATUS          0x002c
#define DPU_OBUF_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT              0
#define DPU_OBUF_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK               0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_OBUF_LBUS_ERR_INT_ADDR                0x0030
#define DPU_OBUF_OBUF0_EN                         0x0040
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM0_EN_SHIFT                                   0
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM0_EN_MASK                                    0x00000001 /* OBUF0_MEM0_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM1_EN_SHIFT                                   1
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM1_EN_MASK                                    0x00000002 /* OBUF0_MEM1_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM2_EN_SHIFT                                   2
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM2_EN_MASK                                    0x00000004 /* OBUF0_MEM2_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM3_EN_SHIFT                                   3
#define DPU_OBUF_OBUF0_EN_OBUF0_MEM3_EN_MASK                                    0x00000008 /* OBUF0_MEM3_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_EN_OBUF0_EN_SHIFT                                        16
#define DPU_OBUF_OBUF0_EN_OBUF0_EN_MASK                                         0x00010000 /* OBUF0_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_EN_OBUF0_SBS_SEL_SHIFT                                   17
#define DPU_OBUF_OBUF0_EN_OBUF0_SBS_SEL_MASK                                    0x00020000 /* OBUF0_SBS_SEL, RW, 1 bit */
#define DPU_OBUF_OBUF0_URGENT_EN                  0x0044
#define DPU_OBUF_OBUF0_URGENT_EN_OBUF0_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF0_URGENT_EN_OBUF0_URGENT_EN_MASK                           0x00000001 /* OBUF0_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_DDR_DVFSOK_MSK             0x0048
#define DPU_OBUF_OBUF0_DDR_DVFSOK_MSK_OBUF0_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF0_DDR_DVFSOK_MSK_OBUF0_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF0_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF0_QOS_LVL_CFG0               0x0050
#define DPU_OBUF_OBUF0_QOS_LVL_CFG0_OBUF0_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF0_QOS_LVL_CFG0_OBUF0_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF0_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF0_QOS_LVL_CFG0_OBUF0_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF0_QOS_LVL_CFG0_OBUF0_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF0_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF0_QOS_LVL_CFG1               0x0054
#define DPU_OBUF_OBUF0_QOS_LVL_CFG1_OBUF0_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF0_QOS_LVL_CFG1_OBUF0_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF0_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF0_QOS_LVL_CFG1_OBUF0_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF0_QOS_LVL_CFG1_OBUF0_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF0_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG           0x0058
#define DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG_OBUF0_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG_OBUF0_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF0_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG_OBUF0_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG_OBUF0_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF0_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_URGENT_LVL_CFG             0x005c
#define DPU_OBUF_OBUF0_URGENT_LVL_CFG_OBUF0_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF0_URGENT_LVL_CFG_OBUF0_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF0_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_URGENT_LVL_CFG_OBUF0_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF0_URGENT_LVL_CFG_OBUF0_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF0_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG            0x0060
#define DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG_OBUF0_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG_OBUF0_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF0_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG_OBUF0_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF0_DDR_DFC_LVL_CFG_OBUF0_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF0_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF0_EMPTY_FULL_ST              0x0064
#define DPU_OBUF_OBUF0_EMPTY_FULL_ST_BUF0_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF0_EMPTY_FULL_ST_BUF0_MEM_EMPTY_MASK                        0x00000001 /* buf0_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF0_EMPTY_FULL_ST_BUF0_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF0_EMPTY_FULL_ST_BUF0_MEM_FULL_MASK                         0x00000002 /* buf0_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF1_EN                         0x0080
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM4_EN_SHIFT                                   4
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM4_EN_MASK                                    0x00000010 /* OBUF1_MEM4_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM5_EN_SHIFT                                   5
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM5_EN_MASK                                    0x00000020 /* OBUF1_MEM5_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM6_EN_SHIFT                                   6
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM6_EN_MASK                                    0x00000040 /* OBUF1_MEM6_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM7_EN_SHIFT                                   7
#define DPU_OBUF_OBUF1_EN_OBUF1_MEM7_EN_MASK                                    0x00000080 /* OBUF1_MEM7_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_EN_OBUF1_EN_SHIFT                                        16
#define DPU_OBUF_OBUF1_EN_OBUF1_EN_MASK                                         0x00010000 /* OBUF1_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_URGENT_EN                  0x0084
#define DPU_OBUF_OBUF1_URGENT_EN_OBUF1_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF1_URGENT_EN_OBUF1_URGENT_EN_MASK                           0x00000001 /* OBUF1_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_DDR_DVFSOK_MSK             0x0088
#define DPU_OBUF_OBUF1_DDR_DVFSOK_MSK_OBUF1_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF1_DDR_DVFSOK_MSK_OBUF1_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF1_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF1_QOS_LVL_CFG0               0x0090
#define DPU_OBUF_OBUF1_QOS_LVL_CFG0_OBUF1_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF1_QOS_LVL_CFG0_OBUF1_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF1_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF1_QOS_LVL_CFG0_OBUF1_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF1_QOS_LVL_CFG0_OBUF1_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF1_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF1_QOS_LVL_CFG1               0x0094
#define DPU_OBUF_OBUF1_QOS_LVL_CFG1_OBUF1_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF1_QOS_LVL_CFG1_OBUF1_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF1_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF1_QOS_LVL_CFG1_OBUF1_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF1_QOS_LVL_CFG1_OBUF1_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF1_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG           0x0098
#define DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG_OBUF1_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG_OBUF1_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF1_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG_OBUF1_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG_OBUF1_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF1_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_URGENT_LVL_CFG             0x009c
#define DPU_OBUF_OBUF1_URGENT_LVL_CFG_OBUF1_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF1_URGENT_LVL_CFG_OBUF1_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF1_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_URGENT_LVL_CFG_OBUF1_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF1_URGENT_LVL_CFG_OBUF1_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF1_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_DDR_DFC_LVL_CFG            0x00a0
#define DPU_OBUF_OBUF1_DDR_DFC_LVL_CFG_OBUF1_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF1_DDR_DFC_LVL_CFG_OBUF1_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF1_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_DDR_DFC_LVL_CFG_OBUF1_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF1_DDR_DFC_LVL_CFG_OBUF1_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF1_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF1_EMPTY_FULL_ST              0x00a4
#define DPU_OBUF_OBUF1_EMPTY_FULL_ST_BUF1_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF1_EMPTY_FULL_ST_BUF1_MEM_EMPTY_MASK                        0x00000001 /* buf1_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF1_EMPTY_FULL_ST_BUF1_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF1_EMPTY_FULL_ST_BUF1_MEM_FULL_MASK                         0x00000002 /* buf1_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF2_EN                         0x00c0
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM3_EN_SHIFT                                   3
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM3_EN_MASK                                    0x00000008 /* OBUF2_MEM3_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM7_EN_SHIFT                                   7
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM7_EN_MASK                                    0x00000080 /* OBUF2_MEM7_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM8_EN_SHIFT                                   8
#define DPU_OBUF_OBUF2_EN_OBUF2_MEM8_EN_MASK                                    0x00000100 /* OBUF2_MEM8_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_EN_OBUF2_EN_SHIFT                                        16
#define DPU_OBUF_OBUF2_EN_OBUF2_EN_MASK                                         0x00010000 /* OBUF2_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_URGENT_EN                  0x00c4
#define DPU_OBUF_OBUF2_URGENT_EN_OBUF2_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF2_URGENT_EN_OBUF2_URGENT_EN_MASK                           0x00000001 /* OBUF2_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_DDR_DVFSOK_MSK             0x00c8
#define DPU_OBUF_OBUF2_DDR_DVFSOK_MSK_OBUF2_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF2_DDR_DVFSOK_MSK_OBUF2_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF2_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF2_QOS_LVL_CFG0               0x00d0
#define DPU_OBUF_OBUF2_QOS_LVL_CFG0_OBUF2_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF2_QOS_LVL_CFG0_OBUF2_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF2_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF2_QOS_LVL_CFG0_OBUF2_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF2_QOS_LVL_CFG0_OBUF2_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF2_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF2_QOS_LVL_CFG1               0x00d4
#define DPU_OBUF_OBUF2_QOS_LVL_CFG1_OBUF2_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF2_QOS_LVL_CFG1_OBUF2_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF2_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF2_QOS_LVL_CFG1_OBUF2_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF2_QOS_LVL_CFG1_OBUF2_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF2_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF2_DPU_DVFS_LVL_CFG           0x00d8
#define DPU_OBUF_OBUF2_DPU_DVFS_LVL_CFG_OBUF2_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF2_DPU_DVFS_LVL_CFG_OBUF2_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF2_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_DPU_DVFS_LVL_CFG_OBUF2_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF2_DPU_DVFS_LVL_CFG_OBUF2_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF2_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_URGENT_LVL_CFG             0x00dc
#define DPU_OBUF_OBUF2_URGENT_LVL_CFG_OBUF2_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF2_URGENT_LVL_CFG_OBUF2_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF2_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_URGENT_LVL_CFG_OBUF2_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF2_URGENT_LVL_CFG_OBUF2_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF2_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_DDR_DFC_LVL_CFG            0x00e0
#define DPU_OBUF_OBUF2_DDR_DFC_LVL_CFG_OBUF2_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF2_DDR_DFC_LVL_CFG_OBUF2_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF2_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_DDR_DFC_LVL_CFG_OBUF2_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF2_DDR_DFC_LVL_CFG_OBUF2_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF2_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF2_EMPTY_FULL_ST              0x00e4
#define DPU_OBUF_OBUF2_EMPTY_FULL_ST_BUF2_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF2_EMPTY_FULL_ST_BUF2_MEM_EMPTY_MASK                        0x00000001 /* buf2_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF2_EMPTY_FULL_ST_BUF2_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF2_EMPTY_FULL_ST_BUF2_MEM_FULL_MASK                         0x00000002 /* buf2_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF3_EN                         0x0100
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM1_EN_SHIFT                                   1
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM1_EN_MASK                                    0x00000002 /* OBUF3_MEM1_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM2_EN_SHIFT                                   2
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM2_EN_MASK                                    0x00000004 /* OBUF3_MEM2_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM3_EN_SHIFT                                   3
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM3_EN_MASK                                    0x00000008 /* OBUF3_MEM3_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM5_EN_SHIFT                                   5
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM5_EN_MASK                                    0x00000020 /* OBUF3_MEM5_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM6_EN_SHIFT                                   6
#define DPU_OBUF_OBUF3_EN_OBUF3_MEM6_EN_MASK                                    0x00000040 /* OBUF3_MEM6_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_EN_OBUF3_EN_SHIFT                                        16
#define DPU_OBUF_OBUF3_EN_OBUF3_EN_MASK                                         0x00010000 /* OBUF3_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_URGENT_EN                  0x0104
#define DPU_OBUF_OBUF3_URGENT_EN_OBUF3_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF3_URGENT_EN_OBUF3_URGENT_EN_MASK                           0x00000001 /* OBUF3_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_DDR_DVFSOK_MSK             0x0108
#define DPU_OBUF_OBUF3_DDR_DVFSOK_MSK_OBUF3_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF3_DDR_DVFSOK_MSK_OBUF3_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF3_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF3_QOS_LVL_CFG0               0x0110
#define DPU_OBUF_OBUF3_QOS_LVL_CFG0_OBUF3_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF3_QOS_LVL_CFG0_OBUF3_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF3_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF3_QOS_LVL_CFG0_OBUF3_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF3_QOS_LVL_CFG0_OBUF3_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF3_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF3_QOS_LVL_CFG1               0x0114
#define DPU_OBUF_OBUF3_QOS_LVL_CFG1_OBUF3_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF3_QOS_LVL_CFG1_OBUF3_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF3_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF3_QOS_LVL_CFG1_OBUF3_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF3_QOS_LVL_CFG1_OBUF3_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF3_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF3_DPU_DVFS_LVL_CFG           0x0118
#define DPU_OBUF_OBUF3_DPU_DVFS_LVL_CFG_OBUF3_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF3_DPU_DVFS_LVL_CFG_OBUF3_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF3_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_DPU_DVFS_LVL_CFG_OBUF3_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF3_DPU_DVFS_LVL_CFG_OBUF3_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF3_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_URGENT_LVL_CFG             0x011c
#define DPU_OBUF_OBUF3_URGENT_LVL_CFG_OBUF3_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF3_URGENT_LVL_CFG_OBUF3_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF3_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_URGENT_LVL_CFG_OBUF3_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF3_URGENT_LVL_CFG_OBUF3_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF3_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_DDR_DFC_LVL_CFG            0x0120
#define DPU_OBUF_OBUF3_DDR_DFC_LVL_CFG_OBUF3_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF3_DDR_DFC_LVL_CFG_OBUF3_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF3_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_DDR_DFC_LVL_CFG_OBUF3_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF3_DDR_DFC_LVL_CFG_OBUF3_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF3_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF3_EMPTY_FULL_ST              0x0124
#define DPU_OBUF_OBUF3_EMPTY_FULL_ST_BUF3_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF3_EMPTY_FULL_ST_BUF3_MEM_EMPTY_MASK                        0x00000001 /* buf3_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF3_EMPTY_FULL_ST_BUF3_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF3_EMPTY_FULL_ST_BUF3_MEM_FULL_MASK                         0x00000002 /* buf3_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF4_EN                         0x0140
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM5_EN_SHIFT                                   5
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM5_EN_MASK                                    0x00000020 /* OBUF4_MEM5_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM6_EN_SHIFT                                   6
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM6_EN_MASK                                    0x00000040 /* OBUF4_MEM6_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM7_EN_SHIFT                                   7
#define DPU_OBUF_OBUF4_EN_OBUF4_MEM7_EN_MASK                                    0x00000080 /* OBUF4_MEM7_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_EN_OBUF4_EN_SHIFT                                        16
#define DPU_OBUF_OBUF4_EN_OBUF4_EN_MASK                                         0x00010000 /* OBUF4_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_URGENT_EN                  0x0144
#define DPU_OBUF_OBUF4_URGENT_EN_OBUF4_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF4_URGENT_EN_OBUF4_URGENT_EN_MASK                           0x00000001 /* OBUF4_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_DDR_DVFSOK_MSK             0x0148
#define DPU_OBUF_OBUF4_DDR_DVFSOK_MSK_OBUF4_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF4_DDR_DVFSOK_MSK_OBUF4_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF4_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF4_QOS_LVL_CFG0               0x0150
#define DPU_OBUF_OBUF4_QOS_LVL_CFG0_OBUF4_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF4_QOS_LVL_CFG0_OBUF4_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF4_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF4_QOS_LVL_CFG0_OBUF4_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF4_QOS_LVL_CFG0_OBUF4_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF4_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF4_QOS_LVL_CFG1               0x0154
#define DPU_OBUF_OBUF4_QOS_LVL_CFG1_OBUF4_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF4_QOS_LVL_CFG1_OBUF4_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF4_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF4_QOS_LVL_CFG1_OBUF4_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF4_QOS_LVL_CFG1_OBUF4_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF4_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF4_DPU_DVFS_LVL_CFG           0x0158
#define DPU_OBUF_OBUF4_DPU_DVFS_LVL_CFG_OBUF4_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF4_DPU_DVFS_LVL_CFG_OBUF4_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF4_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_DPU_DVFS_LVL_CFG_OBUF4_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF4_DPU_DVFS_LVL_CFG_OBUF4_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF4_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_URGENT_LVL_CFG             0x015c
#define DPU_OBUF_OBUF4_URGENT_LVL_CFG_OBUF4_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF4_URGENT_LVL_CFG_OBUF4_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF4_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_URGENT_LVL_CFG_OBUF4_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF4_URGENT_LVL_CFG_OBUF4_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF4_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_DDR_DFC_LVL_CFG            0x0160
#define DPU_OBUF_OBUF4_DDR_DFC_LVL_CFG_OBUF4_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF4_DDR_DFC_LVL_CFG_OBUF4_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF4_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_DDR_DFC_LVL_CFG_OBUF4_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF4_DDR_DFC_LVL_CFG_OBUF4_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF4_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF4_EMPTY_FULL_ST              0x0164
#define DPU_OBUF_OBUF4_EMPTY_FULL_ST_BUF4_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF4_EMPTY_FULL_ST_BUF4_MEM_EMPTY_MASK                        0x00000001 /* buf4_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF4_EMPTY_FULL_ST_BUF4_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF4_EMPTY_FULL_ST_BUF4_MEM_FULL_MASK                         0x00000002 /* buf4_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF5_EN                         0x0180
#define DPU_OBUF_OBUF5_EN_OBUF5_MEM2_EN_SHIFT                                   2
#define DPU_OBUF_OBUF5_EN_OBUF5_MEM2_EN_MASK                                    0x00000004 /* OBUF5_MEM2_EN, RW, 1 bit */
#define DPU_OBUF_OBUF5_EN_OBUF5_MEM5_EN_SHIFT                                   5
#define DPU_OBUF_OBUF5_EN_OBUF5_MEM5_EN_MASK                                    0x00000020 /* OBUF5_MEM5_EN, RW, 1 bit */
#define DPU_OBUF_OBUF5_EN_OBUF5_EN_SHIFT                                        16
#define DPU_OBUF_OBUF5_EN_OBUF5_EN_MASK                                         0x00010000 /* OBUF5_EN, RW, 1 bit */
#define DPU_OBUF_OBUF5_URGENT_EN                  0x0184
#define DPU_OBUF_OBUF5_URGENT_EN_OBUF5_URGENT_EN_SHIFT                          0
#define DPU_OBUF_OBUF5_URGENT_EN_OBUF5_URGENT_EN_MASK                           0x00000001 /* OBUF5_URGENT_EN, RW, 1 bit */
#define DPU_OBUF_OBUF5_DDR_DVFSOK_MSK             0x0188
#define DPU_OBUF_OBUF5_DDR_DVFSOK_MSK_OBUF5_DDR_DVFSOK_MASK_SHIFT               0
#define DPU_OBUF_OBUF5_DDR_DVFSOK_MSK_OBUF5_DDR_DVFSOK_MASK_MASK                0x00000001 /* OBUF5_DDR_DVFSOK_MASK, RW, 1 bit */
#define DPU_OBUF_OBUF5_QOS_LVL_CFG0               0x0190
#define DPU_OBUF_OBUF5_QOS_LVL_CFG0_OBUF5_QOS_LVL_THRE0_SHIFT                   0
#define DPU_OBUF_OBUF5_QOS_LVL_CFG0_OBUF5_QOS_LVL_THRE0_MASK                    0x0000ffff /* OBUF5_QOS_LVL_THRE0, RW, 16 bit */
#define DPU_OBUF_OBUF5_QOS_LVL_CFG0_OBUF5_QOS_LVL_THRE1_SHIFT                   16
#define DPU_OBUF_OBUF5_QOS_LVL_CFG0_OBUF5_QOS_LVL_THRE1_MASK                    0xffff0000 /* OBUF5_QOS_LVL_THRE1, RW, 16 bit */
#define DPU_OBUF_OBUF5_QOS_LVL_CFG1               0x0194
#define DPU_OBUF_OBUF5_QOS_LVL_CFG1_OBUF5_QOS_LVL_THRE2_SHIFT                   0
#define DPU_OBUF_OBUF5_QOS_LVL_CFG1_OBUF5_QOS_LVL_THRE2_MASK                    0x0000ffff /* OBUF5_QOS_LVL_THRE2, RW, 16 bit */
#define DPU_OBUF_OBUF5_QOS_LVL_CFG1_OBUF5_QOS_LVL_TH_SHIFT                      16
#define DPU_OBUF_OBUF5_QOS_LVL_CFG1_OBUF5_QOS_LVL_TH_MASK                       0xffff0000 /* OBUF5_QOS_LVL_TH, RW, 16 bit */
#define DPU_OBUF_OBUF5_DPU_DVFS_LVL_CFG           0x0198
#define DPU_OBUF_OBUF5_DPU_DVFS_LVL_CFG_OBUF5_DPU_DVFS_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF5_DPU_DVFS_LVL_CFG_OBUF5_DPU_DVFS_L_THRE_MASK              0x0000ffff /* OBUF5_DPU_DVFS_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_DPU_DVFS_LVL_CFG_OBUF5_DPU_DVFS_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF5_DPU_DVFS_LVL_CFG_OBUF5_DPU_DVFS_H_THRE_MASK              0xffff0000 /* OBUF5_DPU_DVFS_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_URGENT_LVL_CFG             0x019c
#define DPU_OBUF_OBUF5_URGENT_LVL_CFG_OBUF5_DPU_URGENT_L_THRE_SHIFT             0
#define DPU_OBUF_OBUF5_URGENT_LVL_CFG_OBUF5_DPU_URGENT_L_THRE_MASK              0x0000ffff /* OBUF5_DPU_URGENT_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_URGENT_LVL_CFG_OBUF5_DPU_URGENT_H_THRE_SHIFT             16
#define DPU_OBUF_OBUF5_URGENT_LVL_CFG_OBUF5_DPU_URGENT_H_THRE_MASK              0xffff0000 /* OBUF5_DPU_URGENT_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_DDR_DFC_LVL_CFG            0x01a0
#define DPU_OBUF_OBUF5_DDR_DFC_LVL_CFG_OBUF5_DDR_DFC_L_THRE_SHIFT               0
#define DPU_OBUF_OBUF5_DDR_DFC_LVL_CFG_OBUF5_DDR_DFC_L_THRE_MASK                0x0000ffff /* OBUF5_DDR_DFC_L_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_DDR_DFC_LVL_CFG_OBUF5_DDR_DFC_H_THRE_SHIFT               16
#define DPU_OBUF_OBUF5_DDR_DFC_LVL_CFG_OBUF5_DDR_DFC_H_THRE_MASK                0xffff0000 /* OBUF5_DDR_DFC_H_THRE, RW, 16 bit */
#define DPU_OBUF_OBUF5_EMPTY_FULL_ST              0x01a4
#define DPU_OBUF_OBUF5_EMPTY_FULL_ST_BUF5_MEM_EMPTY_SHIFT                       0
#define DPU_OBUF_OBUF5_EMPTY_FULL_ST_BUF5_MEM_EMPTY_MASK                        0x00000001 /* buf5_mem_empty, RO, 1 bit */
#define DPU_OBUF_OBUF5_EMPTY_FULL_ST_BUF5_MEM_FULL_SHIFT                        1
#define DPU_OBUF_OBUF5_EMPTY_FULL_ST_BUF5_MEM_FULL_MASK                         0x00000002 /* buf5_mem_full, RO, 1 bit */
#define DPU_OBUF_OBUF_RESERVE_CFG0                0x01c0
#define DPU_OBUF_OBUF0_LVL_TEST_EN_CFG0           0x0200
#define DPU_OBUF_OBUF0_LVL_TEST_EN_CFG0_OBUF0_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF0_LVL_TEST_EN_CFG0_OBUF0_LVL_TEST_EN_MASK                  0x00000001 /* OBUF0_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_EN_CFG0_OBUF0_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF0_LVL_TEST_EN_CFG0_OBUF0_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF0_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_CLR_CFG0          0x0204
#define DPU_OBUF_OBUF0_LVL_TEST_CLR_CFG0_OBUF0_LVL_TEST_CLR_SHIFT               0 /* OBUF0_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS0              0x0208
#define DPU_OBUF_OBUF0_LVL_TEST_STS0_OBUF0_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF0_LVL_TEST_STS0_OBUF0_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF0_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS0_OBUF0_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF0_LVL_TEST_STS0_OBUF0_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF0_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS1              0x020c
#define DPU_OBUF_OBUF0_LVL_TEST_STS1_OBUF0_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF0_LVL_TEST_STS1_OBUF0_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF0_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS1_OBUF0_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF0_LVL_TEST_STS1_OBUF0_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF0_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS2              0x0210
#define DPU_OBUF_OBUF0_LVL_TEST_STS2_OBUF0_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF0_LVL_TEST_STS2_OBUF0_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF0_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS2_OBUF0_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF0_LVL_TEST_STS2_OBUF0_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF0_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS3              0x0214
#define DPU_OBUF_OBUF0_LVL_TEST_STS3_OBUF0_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF0_LVL_TEST_STS3_OBUF0_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF0_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS3_OBUF0_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF0_LVL_TEST_STS3_OBUF0_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF0_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS4              0x0218
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_VACT_MASK                     0x00000003 /* OBUF0_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_EOF_MASK                      0x0000000c /* OBUF0_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF0_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF0_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF0_LVL_TEST_STS4_OBUF0_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF0_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_EN_CFG0           0x0220
#define DPU_OBUF_OBUF1_LVL_TEST_EN_CFG0_OBUF1_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF1_LVL_TEST_EN_CFG0_OBUF1_LVL_TEST_EN_MASK                  0x00000001 /* OBUF1_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_EN_CFG0_OBUF1_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF1_LVL_TEST_EN_CFG0_OBUF1_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF1_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_CLR_CFG0          0x0224
#define DPU_OBUF_OBUF1_LVL_TEST_CLR_CFG0_OBUF1_LVL_TEST_CLR_SHIFT               0 /* OBUF1_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS0              0x0228
#define DPU_OBUF_OBUF1_LVL_TEST_STS0_OBUF1_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF1_LVL_TEST_STS0_OBUF1_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF1_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS0_OBUF1_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF1_LVL_TEST_STS0_OBUF1_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF1_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS1              0x022c
#define DPU_OBUF_OBUF1_LVL_TEST_STS1_OBUF1_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF1_LVL_TEST_STS1_OBUF1_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF1_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS1_OBUF1_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF1_LVL_TEST_STS1_OBUF1_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF1_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS2              0x0230
#define DPU_OBUF_OBUF1_LVL_TEST_STS2_OBUF1_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF1_LVL_TEST_STS2_OBUF1_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF1_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS2_OBUF1_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF1_LVL_TEST_STS2_OBUF1_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF1_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS3              0x0234
#define DPU_OBUF_OBUF1_LVL_TEST_STS3_OBUF1_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF1_LVL_TEST_STS3_OBUF1_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF1_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS3_OBUF1_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF1_LVL_TEST_STS3_OBUF1_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF1_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS4              0x0238
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_VACT_MASK                     0x00000003 /* OBUF1_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_EOF_MASK                      0x0000000c /* OBUF1_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF1_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF1_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF1_LVL_TEST_STS4_OBUF1_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF1_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_EN_CFG0           0x0240
#define DPU_OBUF_OBUF2_LVL_TEST_EN_CFG0_OBUF2_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF2_LVL_TEST_EN_CFG0_OBUF2_LVL_TEST_EN_MASK                  0x00000001 /* OBUF2_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_EN_CFG0_OBUF2_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF2_LVL_TEST_EN_CFG0_OBUF2_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF2_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_CLR_CFG0          0x0244
#define DPU_OBUF_OBUF2_LVL_TEST_CLR_CFG0_OBUF2_LVL_TEST_CLR_SHIFT               0 /* OBUF2_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS0              0x0248
#define DPU_OBUF_OBUF2_LVL_TEST_STS0_OBUF2_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF2_LVL_TEST_STS0_OBUF2_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF2_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS0_OBUF2_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF2_LVL_TEST_STS0_OBUF2_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF2_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS1              0x024c
#define DPU_OBUF_OBUF2_LVL_TEST_STS1_OBUF2_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF2_LVL_TEST_STS1_OBUF2_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF2_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS1_OBUF2_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF2_LVL_TEST_STS1_OBUF2_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF2_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS2              0x0250
#define DPU_OBUF_OBUF2_LVL_TEST_STS2_OBUF2_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF2_LVL_TEST_STS2_OBUF2_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF2_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS2_OBUF2_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF2_LVL_TEST_STS2_OBUF2_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF2_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS3              0x0254
#define DPU_OBUF_OBUF2_LVL_TEST_STS3_OBUF2_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF2_LVL_TEST_STS3_OBUF2_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF2_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS3_OBUF2_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF2_LVL_TEST_STS3_OBUF2_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF2_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS4              0x0258
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_VACT_MASK                     0x00000003 /* OBUF2_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_EOF_MASK                      0x0000000c /* OBUF2_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF2_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF2_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF2_LVL_TEST_STS4_OBUF2_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF2_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_EN_CFG0           0x0260
#define DPU_OBUF_OBUF3_LVL_TEST_EN_CFG0_OBUF3_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF3_LVL_TEST_EN_CFG0_OBUF3_LVL_TEST_EN_MASK                  0x00000001 /* OBUF3_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_EN_CFG0_OBUF3_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF3_LVL_TEST_EN_CFG0_OBUF3_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF3_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_CLR_CFG0          0x0264
#define DPU_OBUF_OBUF3_LVL_TEST_CLR_CFG0_OBUF3_LVL_TEST_CLR_SHIFT               0 /* OBUF3_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS0              0x0268
#define DPU_OBUF_OBUF3_LVL_TEST_STS0_OBUF3_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF3_LVL_TEST_STS0_OBUF3_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF3_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS0_OBUF3_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF3_LVL_TEST_STS0_OBUF3_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF3_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS1              0x026c
#define DPU_OBUF_OBUF3_LVL_TEST_STS1_OBUF3_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF3_LVL_TEST_STS1_OBUF3_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF3_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS1_OBUF3_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF3_LVL_TEST_STS1_OBUF3_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF3_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS2              0x0270
#define DPU_OBUF_OBUF3_LVL_TEST_STS2_OBUF3_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF3_LVL_TEST_STS2_OBUF3_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF3_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS2_OBUF3_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF3_LVL_TEST_STS2_OBUF3_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF3_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS3              0x0274
#define DPU_OBUF_OBUF3_LVL_TEST_STS3_OBUF3_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF3_LVL_TEST_STS3_OBUF3_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF3_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS3_OBUF3_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF3_LVL_TEST_STS3_OBUF3_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF3_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS4              0x0278
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_VACT_MASK                     0x00000003 /* OBUF3_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_EOF_MASK                      0x0000000c /* OBUF3_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF3_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF3_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF3_LVL_TEST_STS4_OBUF3_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF3_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_EN_CFG0           0x0280
#define DPU_OBUF_OBUF4_LVL_TEST_EN_CFG0_OBUF4_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF4_LVL_TEST_EN_CFG0_OBUF4_LVL_TEST_EN_MASK                  0x00000001 /* OBUF4_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_EN_CFG0_OBUF4_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF4_LVL_TEST_EN_CFG0_OBUF4_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF4_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_CLR_CFG0          0x0284
#define DPU_OBUF_OBUF4_LVL_TEST_CLR_CFG0_OBUF4_LVL_TEST_CLR_SHIFT               0 /* OBUF4_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS0              0x0288
#define DPU_OBUF_OBUF4_LVL_TEST_STS0_OBUF4_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF4_LVL_TEST_STS0_OBUF4_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF4_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS0_OBUF4_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF4_LVL_TEST_STS0_OBUF4_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF4_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS1              0x028c
#define DPU_OBUF_OBUF4_LVL_TEST_STS1_OBUF4_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF4_LVL_TEST_STS1_OBUF4_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF4_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS1_OBUF4_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF4_LVL_TEST_STS1_OBUF4_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF4_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS2              0x0290
#define DPU_OBUF_OBUF4_LVL_TEST_STS2_OBUF4_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF4_LVL_TEST_STS2_OBUF4_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF4_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS2_OBUF4_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF4_LVL_TEST_STS2_OBUF4_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF4_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS3              0x0294
#define DPU_OBUF_OBUF4_LVL_TEST_STS3_OBUF4_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF4_LVL_TEST_STS3_OBUF4_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF4_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS3_OBUF4_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF4_LVL_TEST_STS3_OBUF4_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF4_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS4              0x0298
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_VACT_MASK                     0x00000003 /* OBUF4_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_EOF_MASK                      0x0000000c /* OBUF4_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF4_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF4_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF4_LVL_TEST_STS4_OBUF4_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF4_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_EN_CFG0           0x02a0
#define DPU_OBUF_OBUF5_LVL_TEST_EN_CFG0_OBUF5_LVL_TEST_EN_SHIFT                 0
#define DPU_OBUF_OBUF5_LVL_TEST_EN_CFG0_OBUF5_LVL_TEST_EN_MASK                  0x00000001 /* OBUF5_LVL_TEST_EN, RW, 1 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_EN_CFG0_OBUF5_WR_CNT_TH_AT_VACT_SHIFT           1
#define DPU_OBUF_OBUF5_LVL_TEST_EN_CFG0_OBUF5_WR_CNT_TH_AT_VACT_MASK            0x0001fffe /* OBUF5_WR_CNT_TH_AT_VACT, RW, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_CLR_CFG0          0x02a4
#define DPU_OBUF_OBUF5_LVL_TEST_CLR_CFG0_OBUF5_LVL_TEST_CLR_SHIFT               0 /* OBUF5_LVL_TEST_CLR, W1P, 1 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS0              0x02a8
#define DPU_OBUF_OBUF5_LVL_TEST_STS0_OBUF5_LVL_TOTAL_CHG_0_RISE_SHIFT           0
#define DPU_OBUF_OBUF5_LVL_TEST_STS0_OBUF5_LVL_TOTAL_CHG_0_RISE_MASK            0x0000ffff /* OBUF5_LVL_TOTAL_CHG_0_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS0_OBUF5_LVL_TOTAL_CHG_0_FALL_SHIFT           16
#define DPU_OBUF_OBUF5_LVL_TEST_STS0_OBUF5_LVL_TOTAL_CHG_0_FALL_MASK            0xffff0000 /* OBUF5_LVL_TOTAL_CHG_0_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS1              0x02ac
#define DPU_OBUF_OBUF5_LVL_TEST_STS1_OBUF5_LVL_TOTAL_CHG_1_RISE_SHIFT           0
#define DPU_OBUF_OBUF5_LVL_TEST_STS1_OBUF5_LVL_TOTAL_CHG_1_RISE_MASK            0x0000ffff /* OBUF5_LVL_TOTAL_CHG_1_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS1_OBUF5_LVL_TOTAL_CHG_1_FALL_SHIFT           16
#define DPU_OBUF_OBUF5_LVL_TEST_STS1_OBUF5_LVL_TOTAL_CHG_1_FALL_MASK            0xffff0000 /* OBUF5_LVL_TOTAL_CHG_1_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS2              0x02b0
#define DPU_OBUF_OBUF5_LVL_TEST_STS2_OBUF5_LVL_TOTAL_CHG_2_RISE_SHIFT           0
#define DPU_OBUF_OBUF5_LVL_TEST_STS2_OBUF5_LVL_TOTAL_CHG_2_RISE_MASK            0x0000ffff /* OBUF5_LVL_TOTAL_CHG_2_RISE, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS2_OBUF5_LVL_TOTAL_CHG_2_FALL_SHIFT           16
#define DPU_OBUF_OBUF5_LVL_TEST_STS2_OBUF5_LVL_TOTAL_CHG_2_FALL_MASK            0xffff0000 /* OBUF5_LVL_TOTAL_CHG_2_FALL, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS3              0x02b4
#define DPU_OBUF_OBUF5_LVL_TEST_STS3_OBUF5_WR_CNT_AT_VACT_SHIFT                 0
#define DPU_OBUF_OBUF5_LVL_TEST_STS3_OBUF5_WR_CNT_AT_VACT_MASK                  0x0000ffff /* OBUF5_WR_CNT_AT_VACT, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS3_OBUF5_WR_CNT_AT_EOF_SHIFT                  16
#define DPU_OBUF_OBUF5_LVL_TEST_STS3_OBUF5_WR_CNT_AT_EOF_MASK                   0xffff0000 /* OBUF5_WR_CNT_AT_EOF, RO, 16 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS4              0x02b8
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_VACT_SHIFT                    0
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_VACT_MASK                     0x00000003 /* OBUF5_LVL_AT_VACT, RO, 2 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_EOF_SHIFT                     2
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_EOF_MASK                      0x0000000c /* OBUF5_LVL_AT_EOF, RO, 2 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_1TO4_SHIFT                    4
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_1TO4_MASK                     0x00000030 /* OBUF5_LVL_AT_1TO4, RO, 2 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_2TO4_SHIFT                    6
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_2TO4_MASK                     0x000000c0 /* OBUF5_LVL_AT_2TO4, RO, 2 bit */
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_3TO4_SHIFT                    8
#define DPU_OBUF_OBUF5_LVL_TEST_STS4_OBUF5_LVL_AT_3TO4_MASK                     0x00000300 /* OBUF5_LVL_AT_3TO4, RO, 2 bit */
#define DPU_OBUF_OBUF_PERF_STAT_CFG               0x02c0
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUF_STAT_SEL0_SHIFT                    0
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUF_STAT_SEL0_MASK                     0x00000003 /* cfg_obuf_stat_sel0, RW, 2 bit */
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUF_STAT_SEL1_SHIFT                    2
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUF_STAT_SEL1_MASK                     0x0000000c /* cfg_obuf_stat_sel1, RW, 2 bit */
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUFCNT_MAX0_SHIFT                      4
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUFCNT_MAX0_MASK                       0x00000030 /* cfg_obufcnt_max0, RW, 2 bit */
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUFCNT_MAX1_SHIFT                      6
#define DPU_OBUF_OBUF_PERF_STAT_CFG_CFG_OBUFCNT_MAX1_MASK                       0x000000c0 /* cfg_obufcnt_max1, RW, 2 bit */
#define DPU_OBUF_OBUF_PEF_STAT_ST                 0x02c4
#define DPU_OBUF_OBUF_PEF_STAT_ST_IDLE_FLAG_PERFSTAT_0_SHIFT                    0
#define DPU_OBUF_OBUF_PEF_STAT_ST_IDLE_FLAG_PERFSTAT_0_MASK                     0x00000001 /* idle_flag_perfstat_0, RO, 1 bit */
#define DPU_OBUF_OBUF_PEF_STAT_ST_IDLE_FLAG_PERFSTAT_1_SHIFT                    1
#define DPU_OBUF_OBUF_PEF_STAT_ST_IDLE_FLAG_PERFSTAT_1_MASK                     0x00000002 /* idle_flag_perfstat_1, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW            0x02d0
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM0_CFG_CHECK_IRQ_RAW_SHIFT        0 /* obuf_mem0_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM1_CFG_CHECK_IRQ_RAW_SHIFT        1 /* obuf_mem1_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM2_CFG_CHECK_IRQ_RAW_SHIFT        2 /* obuf_mem2_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM3_CFG_CHECK_IRQ_RAW_SHIFT        3 /* obuf_mem3_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM4_CFG_CHECK_IRQ_RAW_SHIFT        4 /* obuf_mem4_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM5_CFG_CHECK_IRQ_RAW_SHIFT        5 /* obuf_mem5_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM6_CFG_CHECK_IRQ_RAW_SHIFT        6 /* obuf_mem6_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM7_CFG_CHECK_IRQ_RAW_SHIFT        7 /* obuf_mem7_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_RAW_OBUF_MEM8_CFG_CHECK_IRQ_RAW_SHIFT        8 /* obuf_mem8_cfg_check_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE          0x02d4
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM0_CFG_CHECK_IRQ_RAW_SHIFT      0 /* obuf_mem0_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM1_CFG_CHECK_IRQ_RAW_SHIFT      1 /* obuf_mem1_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM2_CFG_CHECK_IRQ_RAW_SHIFT      2 /* obuf_mem2_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM3_CFG_CHECK_IRQ_RAW_SHIFT      3 /* obuf_mem3_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM4_CFG_CHECK_IRQ_RAW_SHIFT      4 /* obuf_mem4_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM5_CFG_CHECK_IRQ_RAW_SHIFT      5 /* obuf_mem5_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM6_CFG_CHECK_IRQ_RAW_SHIFT      6 /* obuf_mem6_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM7_CFG_CHECK_IRQ_RAW_SHIFT      7 /* obuf_mem7_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_FORCE_OBUF_MEM8_CFG_CHECK_IRQ_RAW_SHIFT      8 /* obuf_mem8_cfg_check_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK           0x02d8
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM0_CFG_CHECK_IRQ_MASK_SHIFT      0
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM0_CFG_CHECK_IRQ_MASK_MASK       0x00000001 /* obuf_mem0_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM1_CFG_CHECK_IRQ_MASK_SHIFT      1
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM1_CFG_CHECK_IRQ_MASK_MASK       0x00000002 /* obuf_mem1_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM2_CFG_CHECK_IRQ_MASK_SHIFT      2
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM2_CFG_CHECK_IRQ_MASK_MASK       0x00000004 /* obuf_mem2_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM3_CFG_CHECK_IRQ_MASK_SHIFT      3
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM3_CFG_CHECK_IRQ_MASK_MASK       0x00000008 /* obuf_mem3_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM4_CFG_CHECK_IRQ_MASK_SHIFT      4
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM4_CFG_CHECK_IRQ_MASK_MASK       0x00000010 /* obuf_mem4_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM5_CFG_CHECK_IRQ_MASK_SHIFT      5
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM5_CFG_CHECK_IRQ_MASK_MASK       0x00000020 /* obuf_mem5_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM6_CFG_CHECK_IRQ_MASK_SHIFT      6
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM6_CFG_CHECK_IRQ_MASK_MASK       0x00000040 /* obuf_mem6_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM7_CFG_CHECK_IRQ_MASK_SHIFT      7
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM7_CFG_CHECK_IRQ_MASK_MASK       0x00000080 /* obuf_mem7_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM8_CFG_CHECK_IRQ_MASK_SHIFT      8
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_MASK_OBUF_MEM8_CFG_CHECK_IRQ_MASK_MASK       0x00000100 /* obuf_mem8_cfg_check_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS         0x02dc
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM0_CFG_CHECK_IRQ_STATUS_SHIFT  0
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM0_CFG_CHECK_IRQ_STATUS_MASK   0x00000001 /* obuf_mem0_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM1_CFG_CHECK_IRQ_STATUS_SHIFT  1
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM1_CFG_CHECK_IRQ_STATUS_MASK   0x00000002 /* obuf_mem1_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM2_CFG_CHECK_IRQ_STATUS_SHIFT  2
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM2_CFG_CHECK_IRQ_STATUS_MASK   0x00000004 /* obuf_mem2_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM3_CFG_CHECK_IRQ_STATUS_SHIFT  3
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM3_CFG_CHECK_IRQ_STATUS_MASK   0x00000008 /* obuf_mem3_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM4_CFG_CHECK_IRQ_STATUS_SHIFT  4
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM4_CFG_CHECK_IRQ_STATUS_MASK   0x00000010 /* obuf_mem4_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM5_CFG_CHECK_IRQ_STATUS_SHIFT  5
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM5_CFG_CHECK_IRQ_STATUS_MASK   0x00000020 /* obuf_mem5_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM6_CFG_CHECK_IRQ_STATUS_SHIFT  6
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM6_CFG_CHECK_IRQ_STATUS_MASK   0x00000040 /* obuf_mem6_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM7_CFG_CHECK_IRQ_STATUS_SHIFT  7
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM7_CFG_CHECK_IRQ_STATUS_MASK   0x00000080 /* obuf_mem7_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM8_CFG_CHECK_IRQ_STATUS_SHIFT  8
#define DPU_OBUF_OBUF_DBG_IRQ0_INT_STATUS_OBUF_MEM8_CFG_CHECK_IRQ_STATUS_MASK   0x00000100 /* obuf_mem8_cfg_check_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW            0x02e0
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF0_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      0 /* obuf0_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF0_NOT_0_AT_END_IRQ_RAW_SHIFT         1 /* obuf0_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF1_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      2 /* obuf1_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF1_NOT_0_AT_END_IRQ_RAW_SHIFT         3 /* obuf1_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF2_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      4 /* obuf2_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF2_NOT_0_AT_END_IRQ_RAW_SHIFT         5 /* obuf2_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF3_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      6 /* obuf3_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF3_NOT_0_AT_END_IRQ_RAW_SHIFT         7 /* obuf3_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF4_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      8 /* obuf4_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF4_NOT_0_AT_END_IRQ_RAW_SHIFT         9 /* obuf4_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF5_NO_DATA_AT_VACT_IRQ_RAW_SHIFT      10 /* obuf5_no_data_at_vact_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_RAW_OBUF5_NOT_0_AT_END_IRQ_RAW_SHIFT         11 /* obuf5_not_0_at_end_irq_raw, W1C, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE          0x02e4
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF0_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    0 /* obuf0_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF0_NOT_0_AT_END_IRQ_RAW_SHIFT       1 /* obuf0_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF1_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    2 /* obuf1_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF1_NOT_0_AT_END_IRQ_RAW_SHIFT       3 /* obuf1_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF2_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    4 /* obuf2_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF2_NOT_0_AT_END_IRQ_RAW_SHIFT       5 /* obuf2_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF3_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    6 /* obuf3_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF3_NOT_0_AT_END_IRQ_RAW_SHIFT       7 /* obuf3_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF4_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    8 /* obuf4_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF4_NOT_0_AT_END_IRQ_RAW_SHIFT       9 /* obuf4_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF5_NO_DATA_AT_VACT_IRQ_RAW_SHIFT    10 /* obuf5_no_data_at_vact_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_FORCE_OBUF5_NOT_0_AT_END_IRQ_RAW_SHIFT       11 /* obuf5_not_0_at_end_irq_raw, W1S, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK           0x02e8
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF0_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    0
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF0_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000001 /* obuf0_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF0_NOT_0_AT_END_IRQ_MASK_SHIFT       1
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF0_NOT_0_AT_END_IRQ_MASK_MASK        0x00000002 /* obuf0_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF1_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    2
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF1_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000004 /* obuf1_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF1_NOT_0_AT_END_IRQ_MASK_SHIFT       3
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF1_NOT_0_AT_END_IRQ_MASK_MASK        0x00000008 /* obuf1_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF2_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    4
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF2_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000010 /* obuf2_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF2_NOT_0_AT_END_IRQ_MASK_SHIFT       5
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF2_NOT_0_AT_END_IRQ_MASK_MASK        0x00000020 /* obuf2_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF3_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    6
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF3_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000040 /* obuf3_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF3_NOT_0_AT_END_IRQ_MASK_SHIFT       7
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF3_NOT_0_AT_END_IRQ_MASK_MASK        0x00000080 /* obuf3_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF4_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    8
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF4_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000100 /* obuf4_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF4_NOT_0_AT_END_IRQ_MASK_SHIFT       9
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF4_NOT_0_AT_END_IRQ_MASK_MASK        0x00000200 /* obuf4_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF5_NO_DATA_AT_VACT_IRQ_MASK_SHIFT    10
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF5_NO_DATA_AT_VACT_IRQ_MASK_MASK     0x00000400 /* obuf5_no_data_at_vact_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF5_NOT_0_AT_END_IRQ_MASK_SHIFT       11
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_MASK_OBUF5_NOT_0_AT_END_IRQ_MASK_MASK        0x00000800 /* obuf5_not_0_at_end_irq_mask, RW, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS         0x02ec
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF0_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 0
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF0_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000001 /* obuf0_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF0_NOT_0_AT_END_IRQ_STATUS_SHIFT   1
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF0_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000002 /* obuf0_not_0_at_end_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF1_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 2
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF1_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000004 /* obuf1_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF1_NOT_0_AT_END_IRQ_STATUS_SHIFT   3
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF1_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000008 /* obuf1_not_0_at_end_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF2_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 4
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF2_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000010 /* obuf2_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF2_NOT_0_AT_END_IRQ_STATUS_SHIFT   5
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF2_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000020 /* obuf2_not_0_at_end_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF3_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 6
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF3_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000040 /* obuf3_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF3_NOT_0_AT_END_IRQ_STATUS_SHIFT   7
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF3_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000080 /* obuf3_not_0_at_end_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF4_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 8
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF4_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000100 /* obuf4_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF4_NOT_0_AT_END_IRQ_STATUS_SHIFT   9
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF4_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000200 /* obuf4_not_0_at_end_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF5_NO_DATA_AT_VACT_IRQ_STATUS_SHIFT 10
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF5_NO_DATA_AT_VACT_IRQ_STATUS_MASK  0x00000400 /* obuf5_no_data_at_vact_irq_status, RO, 1 bit */
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF5_NOT_0_AT_END_IRQ_STATUS_SHIFT   11
#define DPU_OBUF_OBUF_DBG_IRQ1_INT_STATUS_OBUF5_NOT_0_AT_END_IRQ_STATUS_MASK    0x00000800 /* obuf5_not_0_at_end_irq_status, RO, 1 bit */



/**
  * @union       dpu_obuf_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_obuf_reg_default_ns_t;
/**
  * @union       dpu_obuf_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_obuf_reg_default_se_t;
/**
  * @union       dpu_obuf_reload_en_ns_t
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
} dpu_obuf_reload_en_ns_t;
/**
  * @union       dpu_obuf_reload_en_se_t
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
} dpu_obuf_reload_en_se_t;
/**
  * @union       dpu_obuf_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_force_pulse_t;
/**
  * @union       dpu_obuf_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_force_pulse_se_t;
/**
  * @union       dpu_obuf_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_obuf_secu_en_t;
/**
  * @union       dpu_obuf_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_obuf_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_obuf_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_obuf_lbus_err_irq_int_force_t;
/**
  * @union       dpu_obuf_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_obuf_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_obuf_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_obuf_lbus_err_irq_int_status_t;
/**
  * @union       dpu_obuf_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_obuf_lbus_err_int_addr_t;
/**
  * @union       dpu_obuf_obuf0_en_t
  * @address     0x0040
  * @brief       OBUF0 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_mem0_en :  1; /* RW, reset: 0x0, 0：不使用SRAM0作为OBUF0共享空间\n1：使用SRAM0作为OBUF0共享空间 */
        unsigned int obuf0_mem1_en :  1; /* RW, reset: 0x0, 0：不使用SRAM1作为OBUF0共享空间\n1：使用SRAM1作为OBUF0共享空间 */
        unsigned int obuf0_mem2_en :  1; /* RW, reset: 0x0, 0：不使用SRAM2作为OBUF0共享空间\n1：使用SRAM2作为OBUF0共享空间 */
        unsigned int obuf0_mem3_en :  1; /* RW, reset: 0x0, 0：不使用SRAM3作为OBUF0共享空间\n1：使用SRAM3作为OBUF0共享空间 */
        unsigned int reserved_0    : 12; /* NA, Reserved */
        unsigned int obuf0_en      :  1; /* RW, reset: 0x0, OBUF0使能信号\n1：使能OBUF0；\n0：不使能OBUF0 */
        unsigned int obuf0_sbs_sel :  1; /* RW, reset: 0x1, OBUF0 SBS模式下，QOS LVL/Urgent/DVFS/信号的选择使能信号\n1：选择OBUF1的信号\n0：选择OBUF0； */
        unsigned int reserved_1    : 14; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_en_t;
/**
  * @union       dpu_obuf_obuf0_urgent_en_t
  * @address     0x0044
  * @brief       OBUF0 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_urgent_en :  1; /* RW, reset: 0x0, OBUF0 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_urgent_en_t;
/**
  * @union       dpu_obuf_obuf0_ddr_dvfsok_msk_t
  * @address     0x0048
  * @brief       OBUF0 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF0 DDR DVFSOK Mask寄存器\n1：不论原始的DDR DVFSOK信号值为高还是低，都使输出的DDR DVFSOk信号为High；\n0：使用原始的DDR DVFSOK信号输出； */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf0_qos_lvl_cfg0_t
  * @address     0x0050
  * @brief       OBUF0 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF0 qos三档水线阈值第1档 */
        unsigned int obuf0_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF0 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf0_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf0_qos_lvl_cfg1_t
  * @address     0x0054
  * @brief       OBUF0 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF0 qos三档水线阈值第3档 */
        unsigned int obuf0_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF0 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf0_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf0_dpu_dvfs_lvl_cfg_t
  * @address     0x0058
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF0 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf0_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF0 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf0_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf0_urgent_lvl_cfg_t
  * @address     0x005c
  * @brief       OBUF0 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF0 DPU urgent低水线阈值 */
        unsigned int obuf0_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF0 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf0_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf0_ddr_dfc_lvl_cfg_t
  * @address     0x0060
  * @brief       OBUF0 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF0 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf0_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF0 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf0_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf0_empty_full_st_t
  * @address     0x0064
  * @brief       OBUF0 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf0_mem_empty :  1; /* RO, reset: 0x0, OBUF0的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf0_mem_full  :  1; /* RO, reset: 0x0, OBUF0的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf1_en_t
  * @address     0x0080
  * @brief       OBUF1 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  4; /* NA, Reserved */
        unsigned int obuf1_mem4_en :  1; /* RW, reset: 0x0, 0：不使用SRAM4作为OBUF1共享空间\n1：使用SRAM4作为OBUF1共享空间 */
        unsigned int obuf1_mem5_en :  1; /* RW, reset: 0x0, 0：不使用SRAM5作为OBUF1共享空间\n1：使用SRAM4作为OBUF1共享空间 */
        unsigned int obuf1_mem6_en :  1; /* RW, reset: 0x0, 0：不使用SRAM6作为OBUF1共享空间\n1：使用SRAM6作为OBUF1共享空间 */
        unsigned int obuf1_mem7_en :  1; /* RW, reset: 0x0, 0：不使用SRAM7作为OBUF1共享空间\n1：使用SRAM7作为OBUF1共享空间 */
        unsigned int reserved_1    :  8; /* NA, Reserved */
        unsigned int obuf1_en      :  1; /* RW, reset: 0x0, OBUF1使能信号\n1：使能OBUF1；\n0：不使能OBUF1 */
        unsigned int reserved_2    : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_en_t;
/**
  * @union       dpu_obuf_obuf1_urgent_en_t
  * @address     0x0084
  * @brief       OBUF1 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_urgent_en :  1; /* RW, reset: 0x0, OBUF1 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_urgent_en_t;
/**
  * @union       dpu_obuf_obuf1_ddr_dvfsok_msk_t
  * @address     0x0088
  * @brief       OBUF1 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF1 DDR DVFSOK Mask寄存器\n1：使能输出；\n0：Mask，不使能输出 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf1_qos_lvl_cfg0_t
  * @address     0x0090
  * @brief       OBUF1 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF1 qos三档水线阈值第1档 */
        unsigned int obuf1_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF1 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf1_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf1_qos_lvl_cfg1_t
  * @address     0x0094
  * @brief       OBUF1 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF1 qos三档水线阈值第3档 */
        unsigned int obuf1_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF1 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf1_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf1_dpu_dvfs_lvl_cfg_t
  * @address     0x0098
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF1 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf1_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF1 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf1_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf1_urgent_lvl_cfg_t
  * @address     0x009c
  * @brief       OBUF1 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF1 DPU urgent低水线阈值 */
        unsigned int obuf1_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF1 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf1_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf1_ddr_dfc_lvl_cfg_t
  * @address     0x00a0
  * @brief       OBUF1 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF1 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf1_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF1 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf1_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf1_empty_full_st_t
  * @address     0x00a4
  * @brief       OBUF1 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf1_mem_empty :  1; /* RO, reset: 0x0, OBUF1的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf1_mem_full  :  1; /* RO, reset: 0x0, OBUF1的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf2_en_t
  * @address     0x00c0
  * @brief       OBUF2 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  3; /* NA, Reserved */
        unsigned int obuf2_mem3_en :  1; /* RW, reset: 0x0, 0：不使用SRAM3作为OBUF2共享空间\n1：使用SRAM3作为OBUF2共享空间 */
        unsigned int reserved_1    :  3; /* NA, Reserved */
        unsigned int obuf2_mem7_en :  1; /* RW, reset: 0x0, 0：不使用SRAM7作为OBUF2共享空间\n1：使用SRAM7作为OBUF2共享空间 */
        unsigned int obuf2_mem8_en :  1; /* RW, reset: 0x0, 0：不使用SRAM8作为OBUF2共享空间\n1：使用SRAM8作为OBUF2共享空间 */
        unsigned int reserved_2    :  7; /* NA, Reserved */
        unsigned int obuf2_en      :  1; /* RW, reset: 0x0, OBUF2使能信号\n1：使能OBUF2；\n0：不使能OBUF2 */
        unsigned int reserved_3    : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_en_t;
/**
  * @union       dpu_obuf_obuf2_urgent_en_t
  * @address     0x00c4
  * @brief       OBUF2 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_urgent_en :  1; /* RW, reset: 0x0, OBUF2 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_urgent_en_t;
/**
  * @union       dpu_obuf_obuf2_ddr_dvfsok_msk_t
  * @address     0x00c8
  * @brief       OBUF2 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF2 DDR DVFSOK Mask寄存器\n1：使能输出；\n0：Mask，不使能输出 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf2_qos_lvl_cfg0_t
  * @address     0x00d0
  * @brief       OBUF2 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF2 qos三档水线阈值第1档 */
        unsigned int obuf2_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF2 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf2_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf2_qos_lvl_cfg1_t
  * @address     0x00d4
  * @brief       OBUF2 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF2 qos三档水线阈值第3档 */
        unsigned int obuf2_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF2 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf2_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf2_dpu_dvfs_lvl_cfg_t
  * @address     0x00d8
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF2 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf2_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF2 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf2_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf2_urgent_lvl_cfg_t
  * @address     0x00dc
  * @brief       OBUF2 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF2 DPU urgent低水线阈值 */
        unsigned int obuf2_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF2 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf2_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf2_ddr_dfc_lvl_cfg_t
  * @address     0x00e0
  * @brief       OBUF2 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF2 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf2_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF2 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf2_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf2_empty_full_st_t
  * @address     0x00e4
  * @brief       OBUF2 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf2_mem_empty :  1; /* RO, reset: 0x0, OBUF2的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf2_mem_full  :  1; /* RO, reset: 0x0, OBUF2的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf3_en_t
  * @address     0x0100
  * @brief       OBUF3 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  1; /* NA, Reserved */
        unsigned int obuf3_mem1_en :  1; /* RW, reset: 0x0, 0：不使用SRAM1作为OBUF3共享空间\n1：使用SRAM1作为OBUF3共享空间 */
        unsigned int obuf3_mem2_en :  1; /* RW, reset: 0x0, 0：不使用SRAM2作为OBUF3共享空间\n1：使用SRAM2作为OBUF3共享空间 */
        unsigned int obuf3_mem3_en :  1; /* RW, reset: 0x0, 0：不使用SRAM3作为OBUF3共享空间\n1：使用SRAM3作为OBUF3共享空间 */
        unsigned int reserved_1    :  1; /* NA, Reserved */
        unsigned int obuf3_mem5_en :  1; /* RW, reset: 0x0, 0：不使用SRAM5作为OBUF3共享空间\n1：使用SRAM5作为OBUF3共享空间 */
        unsigned int obuf3_mem6_en :  1; /* RW, reset: 0x0, 0：不使用SRAM6作为OBUF3共享空间\n1：使用SRAM6作为OBUF3共享空间 */
        unsigned int reserved_2    :  9; /* NA, Reserved */
        unsigned int obuf3_en      :  1; /* RW, reset: 0x0, OBUF3使能信号\n1：使能OBUF3；\n0：不使能OBUF3 */
        unsigned int reserved_3    : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_en_t;
/**
  * @union       dpu_obuf_obuf3_urgent_en_t
  * @address     0x0104
  * @brief       OBUF3 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_urgent_en :  1; /* RW, reset: 0x0, OBUF3 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_urgent_en_t;
/**
  * @union       dpu_obuf_obuf3_ddr_dvfsok_msk_t
  * @address     0x0108
  * @brief       OBUF3 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF3 DDR DVFSOK Mask寄存器\n1：使能输出；\n0：Mask，不使能输出 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf3_qos_lvl_cfg0_t
  * @address     0x0110
  * @brief       OBUF3 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF3 qos三档水线阈值第1档 */
        unsigned int obuf3_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF3 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf3_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf3_qos_lvl_cfg1_t
  * @address     0x0114
  * @brief       OBUF3 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF3 qos三档水线阈值第3档 */
        unsigned int obuf3_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF3 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf3_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf3_dpu_dvfs_lvl_cfg_t
  * @address     0x0118
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF3 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf3_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF3 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf3_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf3_urgent_lvl_cfg_t
  * @address     0x011c
  * @brief       OBUF3 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF3 DPU urgent低水线阈值 */
        unsigned int obuf3_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF3 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf3_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf3_ddr_dfc_lvl_cfg_t
  * @address     0x0120
  * @brief       OBUF3 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF3 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf3_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF3 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf3_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf3_empty_full_st_t
  * @address     0x0124
  * @brief       OBUF3 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf3_mem_empty :  1; /* RO, reset: 0x0, OBUF3的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf3_mem_full  :  1; /* RO, reset: 0x0, OBUF3的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf4_en_t
  * @address     0x0140
  * @brief       OBUF4 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  5; /* NA, Reserved */
        unsigned int obuf4_mem5_en :  1; /* RW, reset: 0x0, 0：不使用SRAM5作为OBUF4共享空间\n1：使用SRAM5作为OBUF4共享空间 */
        unsigned int obuf4_mem6_en :  1; /* RW, reset: 0x0, 0：不使用SRAM6作为OBUF4共享空间\n1：使用SRAM6作为OBUF4共享空间 */
        unsigned int obuf4_mem7_en :  1; /* RW, reset: 0x0, 0：不使用SRAM7作为OBUF4共享空间\n1：使用SRAM7作为OBUF4共享空间 */
        unsigned int reserved_1    :  8; /* NA, Reserved */
        unsigned int obuf4_en      :  1; /* RW, reset: 0x0, OBUF4使能信号\n1：使能OBUF4；\n0：不使能OBUF4 */
        unsigned int reserved_2    : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_en_t;
/**
  * @union       dpu_obuf_obuf4_urgent_en_t
  * @address     0x0144
  * @brief       OBUF4 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_urgent_en :  1; /* RW, reset: 0x0, OBUF4 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_urgent_en_t;
/**
  * @union       dpu_obuf_obuf4_ddr_dvfsok_msk_t
  * @address     0x0148
  * @brief       OBUF4 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF4 DDR DVFSOK Mask寄存器\n1：使能输出；\n0：Mask，不使能输出 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf4_qos_lvl_cfg0_t
  * @address     0x0150
  * @brief       OBUF4 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF4 qos三档水线阈值第1档 */
        unsigned int obuf4_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF4 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf4_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf4_qos_lvl_cfg1_t
  * @address     0x0154
  * @brief       OBUF4 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF4 qos三档水线阈值第3档 */
        unsigned int obuf4_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF4 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf4_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf4_dpu_dvfs_lvl_cfg_t
  * @address     0x0158
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF4 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf4_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF4 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf4_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf4_urgent_lvl_cfg_t
  * @address     0x015c
  * @brief       OBUF4 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF4 DPU urgent低水线阈值 */
        unsigned int obuf4_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF4 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf4_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf4_ddr_dfc_lvl_cfg_t
  * @address     0x0160
  * @brief       OBUF4 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF4 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf4_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF4 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf4_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf4_empty_full_st_t
  * @address     0x0164
  * @brief       OBUF4 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf4_mem_empty :  1; /* RO, reset: 0x0, OBUF4的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf4_mem_full  :  1; /* RO, reset: 0x0, OBUF4的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf5_en_t
  * @address     0x0180
  * @brief       OBUF5 Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  2; /* NA, Reserved */
        unsigned int obuf5_mem2_en :  1; /* RW, reset: 0x0, 0：不使用SRAM2作为OBUF5共享空间\n1：使用SRAM2作为OBUF5共享空间 */
        unsigned int reserved_1    :  2; /* NA, Reserved */
        unsigned int obuf5_mem5_en :  1; /* RW, reset: 0x0, 0：不使用SRAM5作为OBUF5共享空间\n1：使用SRAM5作为OBUF5共享空间 */
        unsigned int reserved_2    : 10; /* NA, Reserved */
        unsigned int obuf5_en      :  1; /* RW, reset: 0x0, OBUF5使能信号\n1：使能OBUF5；\n0：不使能OBUF5 */
        unsigned int reserved_3    : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_en_t;
/**
  * @union       dpu_obuf_obuf5_urgent_en_t
  * @address     0x0184
  * @brief       OBUF5 Urgent Enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_urgent_en :  1; /* RW, reset: 0x0, OBUF5 Urgent功能使能信号\n1：使能；\n0：不使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_urgent_en_t;
/**
  * @union       dpu_obuf_obuf5_ddr_dvfsok_msk_t
  * @address     0x0188
  * @brief       OBUF5 DDR DVFSOK Mask
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_ddr_dvfsok_mask :  1; /* RW, reset: 0x0, OBUF5 DDR DVFSOK Mask寄存器\n1：使能输出；\n0：Mask，不使能输出 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_ddr_dvfsok_msk_t;
/**
  * @union       dpu_obuf_obuf5_qos_lvl_cfg0_t
  * @address     0x0190
  * @brief       OBUF5 Inter-Frame QoS Level cfg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_qos_lvl_thre0 : 16; /* RW, reset: 0x0000, OBUF5 qos三档水线阈值第1档 */
        unsigned int obuf5_qos_lvl_thre1 : 16; /* RW, reset: 0x0000, OBUF5 qos三档水线阈值第2档 */
    } reg;
} dpu_obuf_obuf5_qos_lvl_cfg0_t;
/**
  * @union       dpu_obuf_obuf5_qos_lvl_cfg1_t
  * @address     0x0194
  * @brief       OBUF5 Inter-Frame QoS Level cfg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_qos_lvl_thre2 : 16; /* RW, reset: 0x0000, OBUF5 qos三档水线阈值第3档 */
        unsigned int obuf5_qos_lvl_th    : 16; /* RW, reset: 0x0000, OBUF5 qos三档水线阈值的上下阈值 */
    } reg;
} dpu_obuf_obuf5_qos_lvl_cfg1_t;
/**
  * @union       dpu_obuf_obuf5_dpu_dvfs_lvl_cfg_t
  * @address     0x0198
  * @brief       DPU Inter-Frame DPU DVFS Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_dpu_dvfs_l_thre : 16; /* RW, reset: 0x0000, OBUF5 Active区间 DDR DVFS低水线阈值 */
        unsigned int obuf5_dpu_dvfs_h_thre : 16; /* RW, reset: 0x0000, OBUF5 Active区间 DDR DVFS高水线阈值 */
    } reg;
} dpu_obuf_obuf5_dpu_dvfs_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf5_urgent_lvl_cfg_t
  * @address     0x019c
  * @brief       OBUF5 Urgent Level cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_dpu_urgent_l_thre : 16; /* RW, reset: 0x0000, OBUF5 DPU urgent低水线阈值 */
        unsigned int obuf5_dpu_urgent_h_thre : 16; /* RW, reset: 0x0000, OBUF5 DPU urgent高水线阈值 */
    } reg;
} dpu_obuf_obuf5_urgent_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf5_ddr_dfc_lvl_cfg_t
  * @address     0x01a0
  * @brief       OBUF5 DDR DFC Level Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_ddr_dfc_l_thre : 16; /* RW, reset: 0x0000, OBUF5 vactive区间DDR调带宽的低水线阈值 */
        unsigned int obuf5_ddr_dfc_h_thre : 16; /* RW, reset: 0x0000, OBUF5 vactive区间DDR调带宽的高水线阈值 */
    } reg;
} dpu_obuf_obuf5_ddr_dfc_lvl_cfg_t;
/**
  * @union       dpu_obuf_obuf5_empty_full_st_t
  * @address     0x01a4
  * @brief       OBUF5 status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int buf5_mem_empty :  1; /* RO, reset: 0x0, OBUF5的empty status\n1: empty\n0:not empty(默认状态)\n在一帧内发生过一次的empty行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int buf5_mem_full  :  1; /* RO, reset: 0x0, OBUF5的Full status\n1: Full\n0:not Full(默认状态)\n只要在一帧内发生过一次的full行为,就会被记录.并且一直保持,直到clear来了才会被清除; */
        unsigned int reserved_0     : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_empty_full_st_t;
/**
  * @union       dpu_obuf_obuf_reserve_cfg0_t
  * @address     0x01c0
  * @brief       OBUF_RESERVE_CFG0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_reserve_cfg : 32; /* RW, reset: 0x00000000, OBUF Reserve Bit */
    } reg;
} dpu_obuf_obuf_reserve_cfg0_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_en_cfg0_t
  * @address     0x0200
  * @brief       OBUF0 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF0水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf0_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF0在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_clr_cfg0_t
  * @address     0x0204
  * @brief       OBUF0 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF0水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_sts0_t
  * @address     0x0208
  * @brief       OBUF0 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf0_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf0_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_sts1_t
  * @address     0x020c
  * @brief       OBUF0 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf0_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf0_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_sts2_t
  * @address     0x0210
  * @brief       OBUF0 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf0_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF0 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf0_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_sts3_t
  * @address     0x0214
  * @brief       OBUF0 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF0在VACT时刻的水线 */
        unsigned int obuf0_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF0在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf0_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf0_lvl_test_sts4_t
  * @address     0x0218
  * @brief       OBUF0 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF0在VACT时刻的水线阈值 */
        unsigned int obuf0_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF0在EOF时刻的水线阈值 */
        unsigned int obuf0_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF0在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf0_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF0在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf0_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF0在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf0_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_en_cfg0_t
  * @address     0x0220
  * @brief       OBUF1 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF1水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf1_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF1在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_clr_cfg0_t
  * @address     0x0224
  * @brief       OBUF1 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF1水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_sts0_t
  * @address     0x0228
  * @brief       OBUF1 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf1_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf1_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_sts1_t
  * @address     0x022c
  * @brief       OBUF1 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf1_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf1_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_sts2_t
  * @address     0x0230
  * @brief       OBUF1 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf1_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF1 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf1_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_sts3_t
  * @address     0x0234
  * @brief       OBUF1 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF1在VACT时刻的水线 */
        unsigned int obuf1_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF1在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf1_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf1_lvl_test_sts4_t
  * @address     0x0238
  * @brief       OBUF1 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf1_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF1在VACT时刻的水线阈值 */
        unsigned int obuf1_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF1在EOF时刻的水线阈值 */
        unsigned int obuf1_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF1在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf1_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF1在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf1_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF1在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf1_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_en_cfg0_t
  * @address     0x0240
  * @brief       OBUF2 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF2水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf2_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF2在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_clr_cfg0_t
  * @address     0x0244
  * @brief       OBUF2 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF2水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_sts0_t
  * @address     0x0248
  * @brief       OBUF2 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf2_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf2_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_sts1_t
  * @address     0x024c
  * @brief       OBUF2 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf2_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf2_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_sts2_t
  * @address     0x0250
  * @brief       OBUF2 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf2_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF2 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf2_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_sts3_t
  * @address     0x0254
  * @brief       OBUF2 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF2在VACT时刻的水线 */
        unsigned int obuf2_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF2在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf2_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf2_lvl_test_sts4_t
  * @address     0x0258
  * @brief       OBUF2 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf2_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF2在VACT时刻的水线阈值 */
        unsigned int obuf2_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF2在EOF时刻的水线阈值 */
        unsigned int obuf2_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF2在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf2_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF2在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf2_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF2在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf2_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_en_cfg0_t
  * @address     0x0260
  * @brief       OBUF3 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF3水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf3_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF3在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_clr_cfg0_t
  * @address     0x0264
  * @brief       OBUF3 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF3水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_sts0_t
  * @address     0x0268
  * @brief       OBUF3 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf3_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf3_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_sts1_t
  * @address     0x026c
  * @brief       OBUF3 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf3_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf3_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_sts2_t
  * @address     0x0270
  * @brief       OBUF3 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf3_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF3 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf3_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_sts3_t
  * @address     0x0274
  * @brief       OBUF3 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF3在VACT时刻的水线 */
        unsigned int obuf3_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF3在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf3_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf3_lvl_test_sts4_t
  * @address     0x0278
  * @brief       OBUF3 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf3_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF3在VACT时刻的水线阈值 */
        unsigned int obuf3_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF3在EOF时刻的水线阈值 */
        unsigned int obuf3_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF3在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf3_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF3在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf3_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF3在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf3_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_en_cfg0_t
  * @address     0x0280
  * @brief       OBUF4 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF4水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf4_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF4在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_clr_cfg0_t
  * @address     0x0284
  * @brief       OBUF4 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF4水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_sts0_t
  * @address     0x0288
  * @brief       OBUF4 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf4_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf4_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_sts1_t
  * @address     0x028c
  * @brief       OBUF4 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf4_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf4_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_sts2_t
  * @address     0x0290
  * @brief       OBUF4 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf4_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF4 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf4_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_sts3_t
  * @address     0x0294
  * @brief       OBUF4 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF4在VACT时刻的水线 */
        unsigned int obuf4_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF4在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf4_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf4_lvl_test_sts4_t
  * @address     0x0298
  * @brief       OBUF4 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf4_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF4在VACT时刻的水线阈值 */
        unsigned int obuf4_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF4在EOF时刻的水线阈值 */
        unsigned int obuf4_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF4在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf4_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF4在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf4_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF4在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf4_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_en_cfg0_t
  * @address     0x02a0
  * @brief       OBUF5 LVL Test Enable Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_test_en       :  1; /* RW, reset: 0x0, OBUF5水线在指定时间内跳变统计的维测功能使能信号；\n1：使能；\n0：不使能； */
        unsigned int obuf5_wr_cnt_th_at_vact : 16; /* RW, reset: 0x0000, 指定OBUF5在VACT时刻，期望的OBUF水线值的大小。\n仅用于维测，用于确认OBUF的水线在VACT时刻是否达到了预期。 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_lvl_test_en_cfg0_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_clr_cfg0_t
  * @address     0x02a4
  * @brief       OBUF5 LVL Test Clear Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_test_clr :  1; /* W1P, reset: 0x0, OBUF5水线在指定时间内跳变统计的维测状态结果清除信号；\n1：清除；\n0：不清除； */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_lvl_test_clr_cfg0_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_sts0_t
  * @address     0x02a8
  * @brief       OBUF5 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_total_chg_0_rise : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第1档的上冲次数统计值 */
        unsigned int obuf5_lvl_total_chg_0_fall : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第1档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf5_lvl_test_sts0_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_sts1_t
  * @address     0x02ac
  * @brief       OBUF5 Level TEST Status0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_total_chg_1_rise : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第2档的上冲次数统计值 */
        unsigned int obuf5_lvl_total_chg_1_fall : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第2档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf5_lvl_test_sts1_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_sts2_t
  * @address     0x02b0
  * @brief       OBUF5 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_total_chg_2_rise : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第3档的上冲次数统计值 */
        unsigned int obuf5_lvl_total_chg_2_fall : 16; /* RO, reset: 0x0000, OBUF5 三档水线阈值第3档的下冲次数统计值 */
    } reg;
} dpu_obuf_obuf5_lvl_test_sts2_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_sts3_t
  * @address     0x02b4
  * @brief       OBUF5 Level TEST Status2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_wr_cnt_at_vact : 16; /* RO, reset: 0x0000, OBUF5在VACT时刻的水线 */
        unsigned int obuf5_wr_cnt_at_eof  : 16; /* RO, reset: 0x0000, OBUF5在EOF时刻的水线 */
    } reg;
} dpu_obuf_obuf5_lvl_test_sts3_t;
/**
  * @union       dpu_obuf_obuf5_lvl_test_sts4_t
  * @address     0x02b8
  * @brief       OBUF5 Level TEST Status1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf5_lvl_at_vact :  2; /* RO, reset: 0x0, OBUF5在VACT时刻的水线阈值 */
        unsigned int obuf5_lvl_at_eof  :  2; /* RO, reset: 0x0, OBUF5在EOF时刻的水线阈值 */
        unsigned int obuf5_lvl_at_1to4 :  2; /* RO, reset: 0x0, OBUF5在1/4行时刻的水线阈值。默认指定的是1/4行位置，但是实际值可配置 */
        unsigned int obuf5_lvl_at_2to4 :  2; /* RO, reset: 0x0, OBUF5在2/4行时刻的水线阈值。默认指定的是2/4行位置，但是实际值可配置 */
        unsigned int obuf5_lvl_at_3to4 :  2; /* RO, reset: 0x0, OBUF5在3/4行时刻的水线阈值。默认指定的是3/4行位置，但是实际值可配置 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_obuf_obuf5_lvl_test_sts4_t;
/**
  * @union       dpu_obuf_obuf_perf_stat_cfg_t
  * @address     0x02c0
  * @brief       OBUF Perf Stat Cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_obuf_stat_sel0 :  2; /* RW, reset: 0x0, 用于选择obuf0/2/4的读操作或者写操作，记录到perf-stat-36中。\n0：obuf0；\n1：obuf2；\n2：obuf4;\n其他：obuf0 */
        unsigned int cfg_obuf_stat_sel1 :  2; /* RW, reset: 0x0, 用于选择obuf1/3/5的读操作或者写操作，记录到perf-stat-37中。\n0：obuf1；\n1：obuf3；\n2：obuf5;\n其他：obuf1 */
        unsigned int cfg_obufcnt_max0   :  2; /* RW, reset: 0x2, 针对perf-stat-36对应的obuf_cnt配置值，指定每隔多少个obuf读操作或者写操作，进行一次perf-stat数据记录。 */
        unsigned int cfg_obufcnt_max1   :  2; /* RW, reset: 0x2, 针对perf-stat-37对应的obuf_cnt配置值，指定每隔多少个obuf读操作或者写操作，进行一次perf-stat数据记录。 */
        unsigned int reserved_0         : 24; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_perf_stat_cfg_t;
/**
  * @union       dpu_obuf_obuf_pef_stat_st_t
  * @address     0x02c4
  * @brief       OBUF Perf Stat status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_0 :  1; /* RO, reset: 0x1, obuf perf-stat-36的状态信号；\n1：idle;\n0: 处于运行记录数据的状态； */
        unsigned int idle_flag_perfstat_1 :  1; /* RO, reset: 0x1, obuf perf-stat-37的状态信号；\n1：idle;\n0: 处于运行记录数据的状态； */
        unsigned int reserved_0           : 30; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_pef_stat_st_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq0_int_raw_t
  * @address     0x02d0
  * @brief       OBUF Enable Cfg Check RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_mem0_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory0的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem1_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory1的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem2_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory2的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem3_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory3的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem4_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory4的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem5_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory5的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem6_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory6的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem7_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory7的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int obuf_mem8_cfg_check_irq_raw :  1; /* W1C, reset: 0x0, 对Memory8的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； raw, default 0 */
        unsigned int reserved_0                  : 23; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq0_int_raw_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq0_int_force_t
  * @address     0x02d4
  * @brief       OBUF Enable Cfg Check RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_mem0_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory0的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem1_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory1的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem2_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory2的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem3_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory3的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem4_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory4的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem5_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory5的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem6_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory6的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem7_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory7的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int obuf_mem8_cfg_check_irq_raw :  1; /* W1S, reset: 0x0, 对Memory8的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； force, write 1 set, debug use */
        unsigned int reserved_0                  : 23; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq0_int_force_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq0_int_mask_t
  * @address     0x02d8
  * @brief       OBUF Enable Cfg Check RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_mem0_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory0的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem1_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory1的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem2_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory2的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem3_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory3的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem4_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory4的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem5_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory5的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem6_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory6的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem7_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory7的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int obuf_mem8_cfg_check_irq_mask :  1; /* RW, reset: 0x1, 对Memory8的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； mask, default 1, int off */
        unsigned int reserved_0                   : 23; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq0_int_mask_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq0_int_status_t
  * @address     0x02dc
  * @brief       OBUF Enable Cfg Check RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_mem0_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory0的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem1_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory1的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem2_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory2的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem3_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory3的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem4_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory4的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem5_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory5的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem6_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory6的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem7_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory7的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int obuf_mem8_cfg_check_irq_status :  1; /* RO, reset: 0x0, 对Memory8的配置的检查。\n1：当同时有多个OBUF映射到该memory时，视为异常配置，此时该bit为1；\n0：当没有OBUF使用该Memory或者仅有1个OBUF映射到该Memory时，视为正常情况，此时该bit为0； stauts default 0 */
        unsigned int reserved_0                     : 23; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq0_int_status_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq1_int_raw_t
  * @address     0x02e0
  * @brief       OBUF Debug Interrupt1 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF0在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf0_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF0在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int obuf1_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF1在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf1_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF1在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int obuf2_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF2在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf2_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF2在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int obuf3_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF3在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf3_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF3在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int obuf4_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF4在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf4_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF4在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int obuf5_no_data_at_vact_irq_raw :  1; /* W1C, reset: 0x0, OBUF5在Vact时刻点，数据量不满足需求（配置值）时的异常 raw, default 0 */
        unsigned int obuf5_not_0_at_end_irq_raw    :  1; /* W1C, reset: 0x0, OBUF5在eof时刻点的数据量不为0时的异常 raw, default 0 */
        unsigned int reserved_0                    : 20; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq1_int_raw_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq1_int_force_t
  * @address     0x02e4
  * @brief       OBUF Debug Interrupt1 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF0在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf0_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF0在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int obuf1_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF1在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf1_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF1在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int obuf2_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF2在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf2_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF2在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int obuf3_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF3在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf3_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF3在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int obuf4_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF4在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf4_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF4在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int obuf5_no_data_at_vact_irq_raw :  1; /* W1S, reset: 0x0, OBUF5在Vact时刻点，数据量不满足需求（配置值）时的异常 force, write 1 set, debug use */
        unsigned int obuf5_not_0_at_end_irq_raw    :  1; /* W1S, reset: 0x0, OBUF5在eof时刻点的数据量不为0时的异常 force, write 1 set, debug use */
        unsigned int reserved_0                    : 20; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq1_int_force_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq1_int_mask_t
  * @address     0x02e8
  * @brief       OBUF Debug Interrupt1 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF0在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf0_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF0在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int obuf1_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF1在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf1_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF1在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int obuf2_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF2在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf2_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF2在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int obuf3_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF3在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf3_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF3在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int obuf4_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF4在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf4_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF4在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int obuf5_no_data_at_vact_irq_mask :  1; /* RW, reset: 0x1, OBUF5在Vact时刻点，数据量不满足需求（配置值）时的异常 mask, default 1, int off */
        unsigned int obuf5_not_0_at_end_irq_mask    :  1; /* RW, reset: 0x1, OBUF5在eof时刻点的数据量不为0时的异常 mask, default 1, int off */
        unsigned int reserved_0                     : 20; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq1_int_mask_t;
/**
  * @union       dpu_obuf_obuf_dbg_irq1_int_status_t
  * @address     0x02ec
  * @brief       OBUF Debug Interrupt1 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf0_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF0在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf0_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF0在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int obuf1_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF1在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf1_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF1在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int obuf2_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF2在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf2_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF2在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int obuf3_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF3在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf3_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF3在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int obuf4_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF4在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf4_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF4在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int obuf5_no_data_at_vact_irq_status :  1; /* RO, reset: 0x0, OBUF5在Vact时刻点，数据量不满足需求（配置值）时的异常 stauts default 0 */
        unsigned int obuf5_not_0_at_end_irq_status    :  1; /* RO, reset: 0x0, OBUF5在eof时刻点的数据量不为0时的异常 stauts default 0 */
        unsigned int reserved_0                       : 20; /* NA, reserved */
    } reg;
} dpu_obuf_obuf_dbg_irq1_int_status_t;


#endif /* __DPU_OBUF_REGIF_H__ */
