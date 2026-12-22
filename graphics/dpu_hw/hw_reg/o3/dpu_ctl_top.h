/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_ctl_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:22
 * author/date  : 2024.6.13/XZY
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_CTL_TOP_REGIF_H__
#define __DPU_CTL_TOP_REGIF_H__

#define DPU_CTL_TOP_REG_DEFAULT_NS                                      0x0000
#define DPU_CTL_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                                                   0 /* reg_default_ns, W1P, 1 bit */
#define DPU_CTL_TOP_REG_DEFAULT_SE                                      0x0004
#define DPU_CTL_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                                                   0 /* reg_default_se, W1P, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_NS                                        0x000c
#define DPU_CTL_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                                                    0
#define DPU_CTL_TOP_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                                                     0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                                                    1
#define DPU_CTL_TOP_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                                                     0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                                                     2
#define DPU_CTL_TOP_RELOAD_EN_NS_SHADOW_READ_EN_MASK                                                      0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_SE                                        0x0010
#define DPU_CTL_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                                                 0
#define DPU_CTL_TOP_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                                                  0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                                                 1
#define DPU_CTL_TOP_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                                                  0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_CTL_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                                                  2
#define DPU_CTL_TOP_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                                                   0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_CTL_TOP_FORCE_PULSE                                         0x0014
#define DPU_CTL_TOP_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                                                  0 /* force_update_pulse, W1P, 1 bit */
#define DPU_CTL_TOP_FORCE_PULSE_SE                                      0x0018
#define DPU_CTL_TOP_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                                            0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_CTL_TOP_SECU_EN                                             0x001c
#define DPU_CTL_TOP_SECU_EN_WB_SEL_SECU_SHIFT                                                             0
#define DPU_CTL_TOP_SECU_EN_WB_SEL_SECU_MASK                                                              0x00000001 /* wb_sel_secu, RW, 1 bit */
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_RAW                                0x0020
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                                           0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_FORCE                              0x0024
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT                                         0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_MASK                               0x0028
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT                                         0
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK                                          0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_STATUS                             0x002c
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT                                     0
#define DPU_CTL_TOP_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK                                      0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_CTL_TOP_LBUS_ERR_INT_ADDR                                   0x0030
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN0                             0x0040
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN0_CMDLIST_RCH_EN0_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN0_CMDLIST_RCH_EN0_MASK                                          0x00000001 /* cmdlist_rch_en0, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN1                             0x0044
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN1_CMDLIST_RCH_EN1_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN1_CMDLIST_RCH_EN1_MASK                                          0x00000001 /* cmdlist_rch_en1, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN2                             0x0048
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN2_CMDLIST_RCH_EN2_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN2_CMDLIST_RCH_EN2_MASK                                          0x00000001 /* cmdlist_rch_en2, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN3                             0x004c
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN3_CMDLIST_RCH_EN3_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN3_CMDLIST_RCH_EN3_MASK                                          0x00000001 /* cmdlist_rch_en3, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN4                             0x0050
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN4_CMDLIST_RCH_EN4_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN4_CMDLIST_RCH_EN4_MASK                                          0x00000001 /* cmdlist_rch_en4, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN5                             0x0054
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN5_CMDLIST_RCH_EN5_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN5_CMDLIST_RCH_EN5_MASK                                          0x00000001 /* cmdlist_rch_en5, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN6                             0x0058
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN6_CMDLIST_RCH_EN6_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN6_CMDLIST_RCH_EN6_MASK                                          0x00000001 /* cmdlist_rch_en6, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN7                             0x005c
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN7_CMDLIST_RCH_EN7_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN7_CMDLIST_RCH_EN7_MASK                                          0x00000001 /* cmdlist_rch_en7, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN8                             0x0060
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN8_CMDLIST_RCH_EN8_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN8_CMDLIST_RCH_EN8_MASK                                          0x00000001 /* cmdlist_rch_en8, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN9                             0x0064
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN9_CMDLIST_RCH_EN9_SHIFT                                         0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_RCH_EN9_CMDLIST_RCH_EN9_MASK                                          0x00000001 /* cmdlist_rch_en9, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0                            0x0070
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0_CMDLIST_CMPS_OTHER_EN0_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0_CMDLIST_CMPS_OTHER_EN0_MASK                                  0x00000001 /* cmdlist_cmps_other_en0, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0_CMDLIST_CMPS_TOP_EN0_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN0_CMDLIST_CMPS_TOP_EN0_MASK                                    0x00000002 /* cmdlist_cmps_top_en0, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN1                            0x0074
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN1_CMDLIST_CMPS_OTHER_EN1_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN1_CMDLIST_CMPS_OTHER_EN1_MASK                                  0x00000001 /* cmdlist_cmps_other_en1, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN1_CMDLIST_CMPS_TOP_EN1_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN1_CMDLIST_CMPS_TOP_EN1_MASK                                    0x00000002 /* cmdlist_cmps_top_en1, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN2                            0x0078
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN2_CMDLIST_CMPS_OTHER_EN2_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN2_CMDLIST_CMPS_OTHER_EN2_MASK                                  0x00000001 /* cmdlist_cmps_other_en2, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN2_CMDLIST_CMPS_TOP_EN2_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN2_CMDLIST_CMPS_TOP_EN2_MASK                                    0x00000002 /* cmdlist_cmps_top_en2, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN3                            0x007c
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN3_CMDLIST_CMPS_OTHER_EN3_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN3_CMDLIST_CMPS_OTHER_EN3_MASK                                  0x00000001 /* cmdlist_cmps_other_en3, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN3_CMDLIST_CMPS_TOP_EN3_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN3_CMDLIST_CMPS_TOP_EN3_MASK                                    0x00000002 /* cmdlist_cmps_top_en3, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN4                            0x0080
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN4_CMDLIST_CMPS_OTHER_EN4_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN4_CMDLIST_CMPS_OTHER_EN4_MASK                                  0x00000001 /* cmdlist_cmps_other_en4, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN4_CMDLIST_CMPS_TOP_EN4_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN4_CMDLIST_CMPS_TOP_EN4_MASK                                    0x00000002 /* cmdlist_cmps_top_en4, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN5                            0x0084
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN5_CMDLIST_CMPS_OTHER_EN5_SHIFT                                 0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN5_CMDLIST_CMPS_OTHER_EN5_MASK                                  0x00000001 /* cmdlist_cmps_other_en5, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN5_CMDLIST_CMPS_TOP_EN5_SHIFT                                   1
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CMPS_EN5_CMDLIST_CMPS_TOP_EN5_MASK                                    0x00000002 /* cmdlist_cmps_top_en5, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY                             0x0090
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA0_CFG_RDY_SHIFT                                   0 /* cmdlist_rdma0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA1_CFG_RDY_SHIFT                                   1 /* cmdlist_rdma1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA2_CFG_RDY_SHIFT                                   2 /* cmdlist_rdma2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA3_CFG_RDY_SHIFT                                   3 /* cmdlist_rdma3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA4_CFG_RDY_SHIFT                                   4 /* cmdlist_rdma4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA5_CFG_RDY_SHIFT                                   5 /* cmdlist_rdma5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA6_CFG_RDY_SHIFT                                   6 /* cmdlist_rdma6_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA7_CFG_RDY_SHIFT                                   7 /* cmdlist_rdma7_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA8_CFG_RDY_SHIFT                                   8 /* cmdlist_rdma8_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_RDMA9_CFG_RDY_SHIFT                                   9 /* cmdlist_rdma9_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ0_CFG_RDY_SHIFT                                  10 /* cmdlist_prepq0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ1_CFG_RDY_SHIFT                                  11 /* cmdlist_prepq1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ2_CFG_RDY_SHIFT                                  12 /* cmdlist_prepq2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ3_CFG_RDY_SHIFT                                  13 /* cmdlist_prepq3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ4_CFG_RDY_SHIFT                                  14 /* cmdlist_prepq4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ5_CFG_RDY_SHIFT                                  15 /* cmdlist_prepq5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ6_CFG_RDY_SHIFT                                  16 /* cmdlist_prepq6_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ7_CFG_RDY_SHIFT                                  17 /* cmdlist_prepq7_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ8_CFG_RDY_SHIFT                                  18 /* cmdlist_prepq8_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_PREPQ9_CFG_RDY_SHIFT                                  19 /* cmdlist_prepq9_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS0_CFG_RDY_SHIFT                                   20 /* cmdlist_cmps0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS1_CFG_RDY_SHIFT                                   21 /* cmdlist_cmps1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS2_CFG_RDY_SHIFT                                   22 /* cmdlist_cmps2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS3_CFG_RDY_SHIFT                                   23 /* cmdlist_cmps3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS4_CFG_RDY_SHIFT                                   24 /* cmdlist_cmps4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_CMPS5_CFG_RDY_SHIFT                                   25 /* cmdlist_cmps5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_WB0_CFG_RDY_SHIFT                                     26 /* cmdlist_wb0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_RDY_CMDLIST_WB1_CFG_RDY_SHIFT                                     27 /* cmdlist_wb1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_WB0_SEL                                     0x0094
#define DPU_CTL_TOP_DPU_CTL_WB0_SEL_WB0_SEL_ID_SHIFT                                                      0
#define DPU_CTL_TOP_DPU_CTL_WB0_SEL_WB0_SEL_ID_MASK                                                       0x0000003f /* wb0_sel_id, RW, 6 bit */
#define DPU_CTL_TOP_DPU_CTL_WB1_SEL                                     0x0098
#define DPU_CTL_TOP_DPU_CTL_WB1_SEL_WB1_SEL_ID_SHIFT                                                      0
#define DPU_CTL_TOP_DPU_CTL_WB1_SEL_WB1_SEL_ID_MASK                                                       0x0000003f /* wb1_sel_id, RW, 6 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH0_START_Y                                0x00f0
#define DPU_CTL_TOP_DPU_CTL_RCH0_START_Y_RCH0_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH0_START_Y_RCH0_START_CMPS_Y_MASK                                           0x0000ffff /* rch0_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH1_START_Y                                0x00f4
#define DPU_CTL_TOP_DPU_CTL_RCH1_START_Y_RCH1_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH1_START_Y_RCH1_START_CMPS_Y_MASK                                           0x0000ffff /* rch1_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH2_START_Y                                0x00f8
#define DPU_CTL_TOP_DPU_CTL_RCH2_START_Y_RCH2_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH2_START_Y_RCH2_START_CMPS_Y_MASK                                           0x0000ffff /* rch2_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH3_START_Y                                0x00fc
#define DPU_CTL_TOP_DPU_CTL_RCH3_START_Y_RCH3_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH3_START_Y_RCH3_START_CMPS_Y_MASK                                           0x0000ffff /* rch3_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH4_START_Y                                0x0100
#define DPU_CTL_TOP_DPU_CTL_RCH4_START_Y_RCH4_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH4_START_Y_RCH4_START_CMPS_Y_MASK                                           0x0000ffff /* rch4_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH5_START_Y                                0x0104
#define DPU_CTL_TOP_DPU_CTL_RCH5_START_Y_RCH5_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH5_START_Y_RCH5_START_CMPS_Y_MASK                                           0x0000ffff /* rch5_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH6_START_Y                                0x0108
#define DPU_CTL_TOP_DPU_CTL_RCH6_START_Y_RCH6_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH6_START_Y_RCH6_START_CMPS_Y_MASK                                           0x0000ffff /* rch6_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH7_START_Y                                0x010c
#define DPU_CTL_TOP_DPU_CTL_RCH7_START_Y_RCH7_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH7_START_Y_RCH7_START_CMPS_Y_MASK                                           0x0000ffff /* rch7_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH8_START_Y                                0x0110
#define DPU_CTL_TOP_DPU_CTL_RCH8_START_Y_RCH8_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH8_START_Y_RCH8_START_CMPS_Y_MASK                                           0x0000ffff /* rch8_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_RCH9_START_Y                                0x0114
#define DPU_CTL_TOP_DPU_CTL_RCH9_START_Y_RCH9_START_CMPS_Y_SHIFT                                          0
#define DPU_CTL_TOP_DPU_CTL_RCH9_START_Y_RCH9_START_CMPS_Y_MASK                                           0x0000ffff /* rch9_start_cmps_y, RW, 16 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH                                0x0120
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH0_CFG_RDY_SHIFT                                              0 /* both0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH1_CFG_RDY_SHIFT                                              1 /* both1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH2_CFG_RDY_SHIFT                                              2 /* both2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH3_CFG_RDY_SHIFT                                              3 /* both3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH4_CFG_RDY_SHIFT                                              4 /* both4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH_BOTH5_CFG_RDY_SHIFT                                              5 /* both5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML                                 0x0124
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML0_CFG_RDY_SHIFT                                                0 /* nml0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML1_CFG_RDY_SHIFT                                                1 /* nml1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML2_CFG_RDY_SHIFT                                                2 /* nml2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML3_CFG_RDY_SHIFT                                                3 /* nml3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML4_CFG_RDY_SHIFT                                                4 /* nml4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_NML_NML5_CFG_RDY_SHIFT                                                5 /* nml5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU                                0x0128
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU0_CFG_RDY_SHIFT                                              0 /* secu0_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU1_CFG_RDY_SHIFT                                              1 /* secu1_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU2_CFG_RDY_SHIFT                                              2 /* secu2_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU3_CFG_RDY_SHIFT                                              3 /* secu3_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU4_CFG_RDY_SHIFT                                              4 /* secu4_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CFG_RDY_SECU_SECU5_CFG_RDY_SHIFT                                              5 /* secu5_cfg_rdy, W1SHS, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT                             0x0200
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_RDMA_ACT_SHIFT                                        0
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_RDMA_ACT_MASK                                         0x000003ff /* cmdlist_rdma_act, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_PREPQ_ACT_SHIFT                                       10
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_PREPQ_ACT_MASK                                        0x000ffc00 /* cmdlist_prepq_act, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_CMPS_ACT_SHIFT                                        20
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_CMPS_ACT_MASK                                         0x03f00000 /* cmdlist_cmps_act, RO, 6 bit */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_WB_ACT_SHIFT                                          26
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_CFG_ACT_CMDLIST_WB_ACT_MASK                                           0x0c000000 /* cmdlist_wb_act, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_DBG_REG                                     0x0204
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB0_STRIPE_CNT_SHIFT                                                  0
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB0_STRIPE_CNT_MASK                                                   0x0000001f /* wb0_stripe_cnt, RO, 5 bit */
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB1_STRIPE_CNT_SHIFT                                                  5
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB1_STRIPE_CNT_MASK                                                   0x000003e0 /* wb1_stripe_cnt, RO, 5 bit */
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB_BUSY_SHIFT                                                         10
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_WB_BUSY_MASK                                                          0x00000c00 /* wb_busy, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_LM_BUSY_SHIFT                                                         12
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_LM_BUSY_MASK                                                          0x00003000 /* lm_busy, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_DSCW_BUSY_SHIFT                                                       14
#define DPU_CTL_TOP_DPU_CTL_DBG_REG_DSCW_BUSY_MASK                                                        0x0000c000 /* dscw_busy, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW               0x02a0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_RCH_CONFLICT_INTS_RAW_SHIFT                     0 /* rch_conflict_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_LM_TIMEOUT_INTS_RAW_SHIFT                       10 /* lm_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_WB_TIMEOUT_INTS_RAW_SHIFT                       11 /* wb_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_RDMA_CFG_TIMEOUT_INTS_RAW_SHIFT         13 /* cmdlist_rdma_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_RAW_SHIFT        23 /* cmdlist_prepq_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_RAW_CMDLIST_WB_CFG_TIMEOUT_INTS_RAW_SHIFT           27 /* cmdlist_wb_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE             0x02a4
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_RCH_CONFLICT_INTS_RAW_SHIFT                   0 /* rch_conflict_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_LM_TIMEOUT_INTS_RAW_SHIFT                     10 /* lm_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_WB_TIMEOUT_INTS_RAW_SHIFT                     11 /* wb_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_CMDLIST_RDMA_CFG_TIMEOUT_INTS_RAW_SHIFT       13 /* cmdlist_rdma_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_RAW_SHIFT      23 /* cmdlist_prepq_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_FORCE_CMDLIST_WB_CFG_TIMEOUT_INTS_RAW_SHIFT         27 /* cmdlist_wb_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK              0x02a8
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_RCH_CONFLICT_INTS_MASK_SHIFT                   0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_RCH_CONFLICT_INTS_MASK_MASK                    0x000003ff /* rch_conflict_ints_mask, RW, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_LM_TIMEOUT_INTS_MASK_SHIFT                     10
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_LM_TIMEOUT_INTS_MASK_MASK                      0x00000400 /* lm_timeout_ints_mask, RW, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_WB_TIMEOUT_INTS_MASK_SHIFT                     11
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_WB_TIMEOUT_INTS_MASK_MASK                      0x00001800 /* wb_timeout_ints_mask, RW, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_RDMA_CFG_TIMEOUT_INTS_MASK_SHIFT       13
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_RDMA_CFG_TIMEOUT_INTS_MASK_MASK        0x007fe000 /* cmdlist_rdma_cfg_timeout_ints_mask, RW, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_MASK_SHIFT      23
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_MASK_MASK       0x07800000 /* cmdlist_prepq_cfg_timeout_ints_mask, RW, 4 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_WB_CFG_TIMEOUT_INTS_MASK_SHIFT         27
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_MASK_CMDLIST_WB_CFG_TIMEOUT_INTS_MASK_MASK          0x18000000 /* cmdlist_wb_cfg_timeout_ints_mask, RW, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS            0x02ac
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_RCH_CONFLICT_INTS_STATUS_SHIFT               0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_RCH_CONFLICT_INTS_STATUS_MASK                0x000003ff /* rch_conflict_ints_status, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_LM_TIMEOUT_INTS_STATUS_SHIFT                 10
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_LM_TIMEOUT_INTS_STATUS_MASK                  0x00000400 /* lm_timeout_ints_status, RO, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_WB_TIMEOUT_INTS_STATUS_SHIFT                 11
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_WB_TIMEOUT_INTS_STATUS_MASK                  0x00001800 /* wb_timeout_ints_status, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_RDMA_CFG_TIMEOUT_INTS_STATUS_SHIFT   13
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_RDMA_CFG_TIMEOUT_INTS_STATUS_MASK    0x007fe000 /* cmdlist_rdma_cfg_timeout_ints_status, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_STATUS_SHIFT  23
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_PREPQ_CFG_TIMEOUT_INTS_STATUS_MASK   0x07800000 /* cmdlist_prepq_cfg_timeout_ints_status, RO, 4 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_WB_CFG_TIMEOUT_INTS_STATUS_SHIFT     27
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_REUSE_ERR_INT_INT_STATUS_CMDLIST_WB_CFG_TIMEOUT_INTS_STATUS_MASK      0x18000000 /* cmdlist_wb_cfg_timeout_ints_status, RO, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW                 0x02b0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT       0 /* cmdlist_cmps_onl_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT       6 /* cmdlist_rdma_1st_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT      16 /* cmdlist_prepq_1st_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_RAW_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT         27 /* cmdlist_wb_onl_cfg_timeout_ints_raw, W1C, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_FORCE               0x02b4
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_FORCE_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT     0 /* cmdlist_cmps_onl_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_FORCE_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT     6 /* cmdlist_rdma_1st_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_FORCE_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_RAW_SHIFT    16 /* cmdlist_prepq_1st_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_FORCE_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_RAW_SHIFT       27 /* cmdlist_wb_onl_cfg_timeout_ints_raw, W1S, 1 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK                0x02b8
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_MASK_SHIFT     0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_MASK_MASK      0x0000003f /* cmdlist_cmps_onl_cfg_timeout_ints_mask, RW, 6 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_MASK_SHIFT     6
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_MASK_MASK      0x0000ffc0 /* cmdlist_rdma_1st_cfg_timeout_ints_mask, RW, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_MASK_SHIFT    16
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_MASK_MASK     0x03ff0000 /* cmdlist_prepq_1st_cfg_timeout_ints_mask, RW, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_MASK_SHIFT       27
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_MASK_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_MASK_MASK        0x18000000 /* cmdlist_wb_onl_cfg_timeout_ints_mask, RW, 2 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS              0x02bc
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_STATUS_SHIFT 0
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_CMPS_ONL_CFG_TIMEOUT_INTS_STATUS_MASK  0x0000003f /* cmdlist_cmps_onl_cfg_timeout_ints_status, RO, 6 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_STATUS_SHIFT 6
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_RDMA_1ST_CFG_TIMEOUT_INTS_STATUS_MASK  0x0000ffc0 /* cmdlist_rdma_1st_cfg_timeout_ints_status, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_STATUS_SHIFT 16
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_PREPQ_1ST_CFG_TIMEOUT_INTS_STATUS_MASK  0x03ff0000 /* cmdlist_prepq_1st_cfg_timeout_ints_status, RO, 10 bit */
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_STATUS_SHIFT   27
#define DPU_CTL_TOP_DPU_CTL_TIMEOUT_1ST_ERR_INT_INT_STATUS_CMDLIST_WB_ONL_CFG_TIMEOUT_INTS_STATUS_MASK    0x18000000 /* cmdlist_wb_onl_cfg_timeout_ints_status, RO, 2 bit */


/* part 'dpu_ctl_cmdlist_sw_event' declare --> */
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_0   0xb0
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_1   0xb4
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_2   0xb8
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_3   0xbc
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_4   0xc0
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_5   0xc4
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_6   0xc8
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_7   0xcc
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_8   0xd0
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_9   0xd4
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_10  0xd8
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_11  0xdc
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_12  0xe0
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_13  0xe4
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_14  0xe8
#define DPU_CTL_CMDLIST_SW_EVENT_BASE_15  0xec
/* part 'dpu_ctl_cmdlist_sw_event' defines */
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_SW_EVENT_4(base)             base + 0x00
#define DPU_CTL_TOP_DPU_CTL_CMDLIST_SW_EVENT_4_CMDLIST_CH_SW_EVENT_4_SHIFT 0 /* cmdlist_ch_sw_event_4, W1P, 1 bit */
/* <--- part 'dpu_ctl_cmdlist_sw_event' declare */


/**
  * @union       dpu_ctl_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_reg_default_ns_t;
/**
  * @union       dpu_ctl_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_reg_default_se_t;
/**
  * @union       dpu_ctl_top_reload_en_ns_t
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
} dpu_ctl_top_reload_en_ns_t;
/**
  * @union       dpu_ctl_top_reload_en_se_t
  * @address     0x0010
  * @brief       sdw_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_ctl_top_reload_en_se_t;
/**
  * @union       dpu_ctl_top_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_force_pulse_t;
/**
  * @union       dpu_ctl_top_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_force_pulse_se_t;
/**
  * @union       dpu_ctl_top_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_sel_secu :  1; /* RW, reset: 0x0, 指示wb回写的选择端转换为安全寄存器指示，此处用1bit控制两个wb\n0: wb_sel非安全;\n1: wb_sel为安全 */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_secu_en_t;
/**
  * @union       dpu_ctl_top_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_ctl_top_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_lbus_err_irq_int_force_t;
/**
  * @union       dpu_ctl_top_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_ctl_top_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_lbus_err_irq_int_status_t;
/**
  * @union       dpu_ctl_top_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, reserved */
    } reg;
} dpu_ctl_top_lbus_err_int_addr_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en0_t
  * @address     0x0040
  * @brief       cmdlist_ch_en
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en0 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en0_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en1_t
  * @address     0x0044
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en1 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en1_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en2_t
  * @address     0x0048
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en2 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en2_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en3_t
  * @address     0x004c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en3 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en3_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en4_t
  * @address     0x0050
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en4 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en4_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en5_t
  * @address     0x0054
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en5 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en5_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en6_t
  * @address     0x0058
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en6 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en6_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en7_t
  * @address     0x005c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en7 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en7_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en8_t
  * @address     0x0060
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en8 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en8_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_rch_en9_t
  * @address     0x0064
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_en9 :  1; /* RW, reset: 0x0, cmdlist配置模式：rch使能 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_rch_en9_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en0_t
  * @address     0x0070
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en0 :  1; /* RW, reset: 0x0, 安全tui场景的非安全图层，或者非tui场景的所有图层，是否是cmdlist配置\n只要有非安全图层由cmdlist配置，那么需要配置\nctl_cmdlist_cmps_other_en =1; */
        unsigned int cmdlist_cmps_top_en0   :  1; /* RW, reset: 0x0, 仅安全TUI条件下有用，安全UI层(top_en)指cmps合成的前一层或前两层TUI图层中任意一层\ncmdlist配置模式：\n1,安全UI图层由CPU配置，其他layer由cmdlist配置时，设置\n  ctl_cmdlist_cmps_top_en=0，\n  ctl_cmdlist_cmps_other_en =1; \n2,安全UI图层和其他layer都由cmdlist配置时，设置\n  ctl_cmdlist_cmps_top_en=1，\n  ctl_cmdlist_cmps_other_en =1; \n3,安全UI图层和其他layer都由cpu配置时，设置\n  ctl_cmdlist_cmps_top_en=0，\n  ctl_cmdlist_cmps_other_en =0;\n4,安全UI图层由cmdlist配置，其他layer都由cpu配置时，设置\n  ctl_cmdlist_cmps_top_en=1，\n  ctl_cmdlist_cmps_other_en =0; */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en0_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en1_t
  * @address     0x0074
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en1 :  1; /* RW, reset: 0x0,  */
        unsigned int cmdlist_cmps_top_en1   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en1_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en2_t
  * @address     0x0078
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en2 :  1; /* RW, reset: 0x0,  */
        unsigned int cmdlist_cmps_top_en2   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en2_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en3_t
  * @address     0x007c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en3 :  1; /* RW, reset: 0x0,  */
        unsigned int cmdlist_cmps_top_en3   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en3_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en4_t
  * @address     0x0080
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en4 :  1; /* RW, reset: 0x0,  */
        unsigned int cmdlist_cmps_top_en4   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en4_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cmps_en5_t
  * @address     0x0084
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_other_en5 :  1; /* RW, reset: 0x0,  */
        unsigned int cmdlist_cmps_top_en5   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 30; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cmps_en5_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cfg_rdy_t
  * @address     0x0090
  * @brief       cmdlist_ch_cfg_rdy
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma0_cfg_rdy  :  1; /* W1SHS, reset: 0x0, cmdlist配置：rdma配置完成，bit9-0分别代表rdma9-0\n需要软件建立在cmdlist节点中，CPU不能直接配置 */
        unsigned int cmdlist_rdma1_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma2_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma3_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma4_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma5_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma6_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma7_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma8_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_rdma9_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq0_cfg_rdy :  1; /* W1SHS, reset: 0x0, cmdlist配置：prepq配置完成，bit9-0分别代表prepq9-0\n需要软件建立在cmdlist节点中，CPU不能直接配置 */
        unsigned int cmdlist_prepq1_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq2_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq3_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq4_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq5_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq6_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq7_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq8_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_prepq9_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_cmps0_cfg_rdy  :  1; /* W1SHS, reset: 0x0, cmdlist配置：cmps以及其后面的通路配置完成，bit5-0分别表cmps5-0\n需要软件建立在cmdlist节点中，CPU不能直接配置 */
        unsigned int cmdlist_cmps1_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_cmps2_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_cmps3_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_cmps4_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_cmps5_cfg_rdy  :  1; /* W1SHS, reset: 0x0,  */
        unsigned int cmdlist_wb0_cfg_rdy    :  1; /* W1SHS, reset: 0x0, cmdlist配置：wb配置完成,bit1-0分别代表wb1-0\n需要软件建立在cmdlist节点中，CPU不能直接配置 */
        unsigned int cmdlist_wb1_cfg_rdy    :  1; /* W1SHS, reset: 0x0,  */
        unsigned int reserved_0             :  4; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cfg_rdy_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_wb0_sel_t
  * @address     0x0094
  * @brief       wb_sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_sel_id :  6; /* RW, reset: 0x20, DPU离线回写时，两个回写不要接同一回写点.\nVEU模式回写点只能选择prqpq输出，即置位1.\n0: 选择prepq0的输入;  1: 选择prepq0的输出；\n2：选择prepq1的输入；  3：选择prepq1的输出；\n。。。\n18：选择prepq9的输入； 19：选择prepq9的输出；\n20：选择cmps0的输出；  21：选择cmps1的输出；\n22：选择cmps2的输出；  23；选择cmps3的输出；\n24；选择cmps4的输出；   25；选择cmps5的输出；\n26：选择postpq0的输出；27：选择postpq1的输出；\n28；选择postpq2的输出； 29：选择postpq3的输出；\n30；选择postpq4的输出； 31：选择postpq5的输出；\n32：选择DD的输出。\nothers: wb没有输入 */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_wb0_sel_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_wb1_sel_t
  * @address     0x0098
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb1_sel_id :  6; /* RW, reset: 0x20, DPU离线回写时，两个回写不要接同一回写点.\nVEU模式回写点只能选择prqpq输出，即置位1.\n0: 选择prepq0的输入;  1: 选择prepq0的输出；\n2：选择prepq1的输入；  3：选择prepq1的输出；\n。。。\n18：选择prepq9的输入； 19：选择prepq9的输出；\n20：选择cmps0的输出；  21：选择cmps1的输出；\n22：选择cmps2的输出；  23；选择cmps3的输出；\n24；选择cmps4的输出；   25；选择cmps5的输出；\n26：选择postpq0的输出；27：选择postpq1的输出；\n28；选择postpq2的输出； 29：选择postpq3的输出；\n30；选择postpq4的输出； 31：选择postpq5的输出；\nothers: wb没有输入 */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_wb1_sel_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch0_start_y_t
  * @address     0x00f0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch0_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch0_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch1_start_y_t
  * @address     0x00f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch1_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch1_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch2_start_y_t
  * @address     0x00f8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch2_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch2_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch3_start_y_t
  * @address     0x00fc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch3_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch3_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch4_start_y_t
  * @address     0x0100
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch4_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch4_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch5_start_y_t
  * @address     0x0104
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch5_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch5_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch6_start_y_t
  * @address     0x0108
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch6_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch6_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch7_start_y_t
  * @address     0x010c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch7_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch7_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch8_start_y_t
  * @address     0x0110
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch8_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch8_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_rch9_start_y_t
  * @address     0x0114
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch9_start_cmps_y : 16; /* RW, reset: 0x0000, rch start参考的cmps行数\nctl控制cmps运行到哪一行启动对应rch通道\n配置推荐为提前cmps合成位置24行，不足24行时配置为0 */
        unsigned int reserved_0        : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_rch9_start_y_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cfg_rdy_both_t
  * @address     0x0120
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int both0_cfg_rdy :  1; /* W1SHS, reset: 0x0, 非安全配置完成写1，reload后HW自动清零\n用于非TUI场景 */
        unsigned int both1_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int both2_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int both3_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int both4_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int both5_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int reserved_0    : 26; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cfg_rdy_both_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cfg_rdy_nml_t
  * @address     0x0124
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nml0_cfg_rdy :  1; /* W1SHS, reset: 0x0, 非安全配置完成写1，reload后HW自动清零\n用于TUI场景 */
        unsigned int nml1_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int nml2_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int nml3_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int nml4_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int nml5_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int reserved_0   : 26; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cfg_rdy_nml_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cfg_rdy_secu_t
  * @address     0x0128
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu0_cfg_rdy :  1; /* W1SHS, reset: 0x0, 安全配置完成写1，reload后HW自动清零\n用于TUI场景 */
        unsigned int secu1_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int secu2_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int secu3_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int secu4_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int secu5_cfg_rdy :  1; /* W1SHS, reset: 0x0,  */
        unsigned int reserved_0    : 26; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cfg_rdy_secu_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_cfg_act_t
  * @address     0x0200
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rdma_act  : 10; /* RO, reset: 0x000, 9-0对应rdma9-0，每bit含义如下\n0：cmdlist 配置 rdmaX处于idle\n1：cmdlist 配置 rdma处于busy */
        unsigned int cmdlist_prepq_act : 10; /* RO, reset: 0x000, 9-0对应prepq9-0，每bit含义如下\n0：cmdlist 配置 prepq处于idle\n1：cmdlist 配置 prepq处于busy */
        unsigned int cmdlist_cmps_act  :  6; /* RO, reset: 0x00, 5-0对应cmps5-0，每bit含义如下\n0：cmdlist 配置 cmps处于idle\n1：cmdlist 配置 cmps处于busy */
        unsigned int cmdlist_wb_act    :  2; /* RO, reset: 0x0, 1-0对应wb1-0，每bit含义如下\n0：cmdlist 配置 wb处于idle\n1：cmdlist 配置 wb处于busy */
        unsigned int reserved_0        :  4; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_cfg_act_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_dbg_reg_t
  * @address     0x0204
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb0_stripe_cnt :  5; /* RO, reset: 0x00, wb0 计数处理完几个stripe(纵向切) */
        unsigned int wb1_stripe_cnt :  5; /* RO, reset: 0x00, wb1 计数处理完几stripe(纵向切) */
        unsigned int wb_busy        :  2; /* RO, reset: 0x0, wb_busy */
        unsigned int lm_busy        :  2; /* RO, reset: 0x0, lm（acad）_busy  onl0、onl1 indix */
        unsigned int dscw_busy      :  2; /* RO, reset: 0x0, dscw_busy */
        unsigned int reserved_0     : 16; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_dbg_reg_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_raw_t
  * @address     0x02a0
  * @brief        二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch_conflict_ints_raw              : 10; /* W1C, reset: 0x000, rch挂载冲突(同时会造成cmdlist配置通道挂载冲突）\n硬件按照错误情况继续运行，当前帧会出错，后续需要软件主动调整挂载关系 raw, default 0 */
        unsigned int lm_timeout_ints_raw                :  1; /* W1C, reset: 0x0, lm(acad)超时\n回写超时时硬件主动立即结束，当前帧acad回写会出错，下一帧硬件自动恢复，软件可不做处理 raw, default 0 */
        unsigned int wb_timeout_ints_raw                :  2; /* W1C, reset: 0x0, online wb/dscw回写超时\n回写超时时硬件主动立即结束，当前帧wb\dscw回写会出错，下一帧硬件自动恢复，软件可不做处理 raw, default 0 */
        unsigned int cmdlist_rdma_cfg_timeout_ints_raw  : 10; /* W1C, reset: 0x000, cmdlist_rdma配置超时\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 raw, default 0 */
        unsigned int cmdlist_prepq_cfg_timeout_ints_raw :  4; /* W1C, reset: 0x0, cmdlist_prepq配置超时，对应VDMA链接的通道\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 raw, default 0 */
        unsigned int cmdlist_wb_cfg_timeout_ints_raw    :  2; /* W1C, reset: 0x0, stripe模式非第一个stripe配置超时中断 raw, default 0 */
        unsigned int reserved_0                         :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_raw_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_force_t
  * @address     0x02a4
  * @brief        二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch_conflict_ints_raw              : 10; /* W1S, reset: 0x000, rch挂载冲突(同时会造成cmdlist配置通道挂载冲突）\n硬件按照错误情况继续运行，当前帧会出错，后续需要软件主动调整挂载关系 force, write 1 set, debug use */
        unsigned int lm_timeout_ints_raw                :  1; /* W1S, reset: 0x0, lm(acad)超时\n回写超时时硬件主动立即结束，当前帧acad回写会出错，下一帧硬件自动恢复，软件可不做处理 force, write 1 set, debug use */
        unsigned int wb_timeout_ints_raw                :  2; /* W1S, reset: 0x0, online wb/dscw回写超时\n回写超时时硬件主动立即结束，当前帧wb\dscw回写会出错，下一帧硬件自动恢复，软件可不做处理 force, write 1 set, debug use */
        unsigned int cmdlist_rdma_cfg_timeout_ints_raw  : 10; /* W1S, reset: 0x000, cmdlist_rdma配置超时\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 force, write 1 set, debug use */
        unsigned int cmdlist_prepq_cfg_timeout_ints_raw :  4; /* W1S, reset: 0x0, cmdlist_prepq配置超时，对应VDMA链接的通道\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 force, write 1 set, debug use */
        unsigned int cmdlist_wb_cfg_timeout_ints_raw    :  2; /* W1S, reset: 0x0, stripe模式非第一个stripe配置超时中断 force, write 1 set, debug use */
        unsigned int reserved_0                         :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_force_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_mask_t
  * @address     0x02a8
  * @brief        二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch_conflict_ints_mask              : 10; /* RW, reset: 0x3ff, rch挂载冲突(同时会造成cmdlist配置通道挂载冲突）\n硬件按照错误情况继续运行，当前帧会出错，后续需要软件主动调整挂载关系 mask, default 1, int off */
        unsigned int lm_timeout_ints_mask                :  1; /* RW, reset: 0x1, lm(acad)超时\n回写超时时硬件主动立即结束，当前帧acad回写会出错，下一帧硬件自动恢复，软件可不做处理 mask, default 1, int off */
        unsigned int wb_timeout_ints_mask                :  2; /* RW, reset: 0x3, online wb/dscw回写超时\n回写超时时硬件主动立即结束，当前帧wb\dscw回写会出错，下一帧硬件自动恢复，软件可不做处理 mask, default 1, int off */
        unsigned int cmdlist_rdma_cfg_timeout_ints_mask  : 10; /* RW, reset: 0x3ff, cmdlist_rdma配置超时\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 mask, default 1, int off */
        unsigned int cmdlist_prepq_cfg_timeout_ints_mask :  4; /* RW, reset: 0xf, cmdlist_prepq配置超时，对应VDMA链接的通道\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 mask, default 1, int off */
        unsigned int cmdlist_wb_cfg_timeout_ints_mask    :  2; /* RW, reset: 0x3, stripe模式非第一个stripe配置超时中断 mask, default 1, int off */
        unsigned int reserved_0                          :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_mask_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_status_t
  * @address     0x02ac
  * @brief        二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步；  RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rch_conflict_ints_status              : 10; /* RO, reset: 0x000, rch挂载冲突(同时会造成cmdlist配置通道挂载冲突）\n硬件按照错误情况继续运行，当前帧会出错，后续需要软件主动调整挂载关系 stauts default 0 */
        unsigned int lm_timeout_ints_status                :  1; /* RO, reset: 0x0, lm(acad)超时\n回写超时时硬件主动立即结束，当前帧acad回写会出错，下一帧硬件自动恢复，软件可不做处理 stauts default 0 */
        unsigned int wb_timeout_ints_status                :  2; /* RO, reset: 0x0, online wb/dscw回写超时\n回写超时时硬件主动立即结束，当前帧wb\dscw回写会出错，下一帧硬件自动恢复，软件可不做处理 stauts default 0 */
        unsigned int cmdlist_rdma_cfg_timeout_ints_status  : 10; /* RO, reset: 0x000, cmdlist_rdma配置超时\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 stauts default 0 */
        unsigned int cmdlist_prepq_cfg_timeout_ints_status :  4; /* RO, reset: 0x0, cmdlist_prepq配置超时，对应VDMA链接的通道\n配置超时硬件还会继续配置，但当前帧有可能出错，时软件可以不处理，下一帧硬件可以恢复。 stauts default 0 */
        unsigned int cmdlist_wb_cfg_timeout_ints_status    :  2; /* RO, reset: 0x0, stripe模式非第一个stripe配置超时中断 stauts default 0 */
        unsigned int reserved_0                            :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_status_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_raw_t
  * @address     0x02b0
  * @brief       二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_onl_cfg_timeout_ints_raw  :  6; /* W1C, reset: 0x00, cmps通路配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断，onl模式下 raw, default 0 */
        unsigned int cmdlist_rdma_1st_cfg_timeout_ints_raw  : 10; /* W1C, reset: 0x000, cmdlist_rdma配置超时 onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 raw, default 0 */
        unsigned int cmdlist_prepq_1st_cfg_timeout_ints_raw : 10; /* W1C, reset: 0x000, cmdlist_prepq配置超时，onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 raw, default 0 */
        unsigned int reserved_0                             :  1; /* NA, Reserved */
        unsigned int cmdlist_wb_onl_cfg_timeout_ints_raw    :  2; /* W1C, reset: 0x0, cmdlist 配置wb在线回写配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断 raw, default 0 */
        unsigned int reserved_1                             :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_raw_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_force_t
  * @address     0x02b4
  * @brief       二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_onl_cfg_timeout_ints_raw  :  6; /* W1S, reset: 0x00, cmps通路配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断，onl模式下 force, write 1 set, debug use */
        unsigned int cmdlist_rdma_1st_cfg_timeout_ints_raw  : 10; /* W1S, reset: 0x000, cmdlist_rdma配置超时 onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 force, write 1 set, debug use */
        unsigned int cmdlist_prepq_1st_cfg_timeout_ints_raw : 10; /* W1S, reset: 0x000, cmdlist_prepq配置超时，onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 force, write 1 set, debug use */
        unsigned int reserved_0                             :  1; /* NA, Reserved */
        unsigned int cmdlist_wb_onl_cfg_timeout_ints_raw    :  2; /* W1S, reset: 0x0, cmdlist 配置wb在线回写配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断 force, write 1 set, debug use */
        unsigned int reserved_1                             :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_force_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_mask_t
  * @address     0x02b8
  * @brief       二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_onl_cfg_timeout_ints_mask  :  6; /* RW, reset: 0x3f, cmps通路配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断，onl模式下 mask, default 1, int off */
        unsigned int cmdlist_rdma_1st_cfg_timeout_ints_mask  : 10; /* RW, reset: 0x3ff, cmdlist_rdma配置超时 onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 mask, default 1, int off */
        unsigned int cmdlist_prepq_1st_cfg_timeout_ints_mask : 10; /* RW, reset: 0x3ff, cmdlist_prepq配置超时，onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 mask, default 1, int off */
        unsigned int reserved_0                              :  1; /* NA, Reserved */
        unsigned int cmdlist_wb_onl_cfg_timeout_ints_mask    :  2; /* RW, reset: 0x3, cmdlist 配置wb在线回写配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断 mask, default 1, int off */
        unsigned int reserved_1                              :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_mask_t;
/**
  * @union       dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_status_t
  * @address     0x02bc
  * @brief       二级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x0:rdma_dbg_int_raw,W1C，复位值为0 0x4:rdma_dbg_int_force,W1P，复位值为0 0x8:rdma_dbg_int_mask,RW，复位值为1 0xc:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_cmps_onl_cfg_timeout_ints_status  :  6; /* RO, reset: 0x00, cmps通路配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断，onl模式下 stauts default 0 */
        unsigned int cmdlist_rdma_1st_cfg_timeout_ints_status  : 10; /* RO, reset: 0x000, cmdlist_rdma配置超时 onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 stauts default 0 */
        unsigned int cmdlist_prepq_1st_cfg_timeout_ints_status : 10; /* RO, reset: 0x000, cmdlist_prepq配置超时，onl模式下\n非上下图层复用配置通道配置超时或上下图层复用第一个图层配置超时 stauts default 0 */
        unsigned int reserved_0                                :  1; /* NA, Reserved */
        unsigned int cmdlist_wb_onl_cfg_timeout_ints_status    :  2; /* RO, reset: 0x0, cmdlist 配置wb在线回写配置超时中断tmg_acvtive区开始时仍未配置完毕时上报中断 stauts default 0 */
        unsigned int reserved_1                                :  3; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_status_t;

/*part 'dpu_ctl_cmdlist_sw_event' start --> */
/**
  * @union       dpu_ctl_top_dpu_ctl_cmdlist_sw_event_t
  * @address     0x00b0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_sw_event :  4; /* W1P, reset: 0x0, cmdlist channel sw event，对应cmdlist软事件的3-0,软件可以选择任意单或多bit作为软事件应用。\nVEU用的为通道10(第11个通道)的事件。 */
        unsigned int reserved_0          : 28; /* NA, reserved */
    } reg;
} dpu_ctl_top_dpu_ctl_cmdlist_sw_event_t;
/*<-- part 'dpu_ctl_cmdlist_sw_event' end*/

struct dpu_hw_ctl_top_common {
  dpu_ctl_top_reg_default_ns_t def_ns;
  dpu_ctl_top_reg_default_se_t def_se;
  dpu_ctl_top_reload_en_ns_t reload_en_ns;
  dpu_ctl_top_reload_en_se_t reload_en_se;
  dpu_ctl_top_force_pulse_t force_pulse;
  dpu_ctl_top_force_pulse_se_t force_pulse_se;
  dpu_ctl_top_secu_en_t secu_en;
};

struct dpu_hw_ctl_top_func {
  dpu_ctl_top_dpu_ctl_cmdlist_rch_en0_t cmdlist_rch_en[10];
  dpu_ctl_top_dpu_ctl_cmdlist_cmps_en0_t cmdlist_cmps_en[5];

  dpu_ctl_top_dpu_ctl_cmdlist_cfg_rdy_t cmdlist_cfg_rdy;
  dpu_ctl_top_dpu_ctl_wb0_sel_t wb0_sel;
  dpu_ctl_top_dpu_ctl_wb1_sel_t wb1_sel;

  dpu_ctl_top_dpu_ctl_cmdlist_sw_event_t cmdlist_sw_event[16];
  dpu_ctl_top_dpu_ctl_rch0_start_y_t rch_start_y[10];
  dpu_ctl_top_dpu_ctl_cfg_rdy_both_t cfg_rdy_both;
  dpu_ctl_top_dpu_ctl_cfg_rdy_nml_t cfg_rdy_nml;
  dpu_ctl_top_dpu_ctl_cfg_rdy_secu_t cfg_rdy_secu;
};

struct dpu_hw_ctrl_top_reuse_err_int {
  dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_raw_t int_raw;
  dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_force_t int_force;
  dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_mask_t int_mask;
  dpu_ctl_top_dpu_ctl_timeout_reuse_err_int_int_status_t int_status;
};

struct dpu_hw_ctrl_top_1st_err_int {
  dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_raw_t int_raw;
  dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_force_t int_force;
  dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_mask_t int_mask;
  dpu_ctl_top_dpu_ctl_timeout_1st_err_int_int_status_t int_status;
};


struct dpu_hw_ctl_top_dbg {
  dpu_ctl_top_dpu_ctl_cmdlist_cfg_act_t cmdlist_cfg_act;
  dpu_ctl_top_dpu_ctl_dbg_reg_t dbg_reg;


  struct dpu_hw_ctrl_top_reuse_err_int resuce_err_int;
  struct dpu_hw_ctrl_top_1st_err_int first_err_int;
};

struct dpu_hw_ctl_top_config {
  struct dpu_hw_ctl_top_common common;

  struct dpu_hw_ctl_top_func func;

  struct dpu_hw_ctl_top_dbg debug;
};
#endif /* __DPU_CTL_TOP_REGIF_H__ */
