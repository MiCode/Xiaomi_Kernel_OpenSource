/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cub_trace
 *
 */

#ifndef __CUB_TRACE_REGIF_H__
#define __CUB_TRACE_REGIF_H__

#define TRAC_HEAD_REG            0x0000
#define TRAC_INTR_INT_RAW        0x0080
#define TRAC_INTR_INT_RAW_TRACE_NUMBER_REACH_RAW_SHIFT      0
#define TRAC_INTR_INT_RAW_TRACE_TIMING_REACH_RAW_SHIFT      1
#define TRAC_INTR_INT_RAW_DDR_BUF_FULL_RAW_SHIFT            2
#define TRAC_INTR_INT_RAW_TRKR0_WPT_MATCH_RAW_SHIFT         3
#define TRAC_INTR_INT_RAW_TRKR1_WPT_MATCH_RAW_SHIFT         4
#define TRAC_INTR_INT_FORCE      0x0084
#define TRAC_INTR_INT_FORCE_TRACE_NUMBER_REACH_RAW_SHIFT    0
#define TRAC_INTR_INT_FORCE_TRACE_TIMING_REACH_RAW_SHIFT    1
#define TRAC_INTR_INT_FORCE_DDR_BUF_FULL_RAW_SHIFT          2
#define TRAC_INTR_INT_FORCE_TRKR0_WPT_MATCH_RAW_SHIFT       3
#define TRAC_INTR_INT_FORCE_TRKR1_WPT_MATCH_RAW_SHIFT       4
#define TRAC_INTR_INT_MASK       0x0088
#define TRAC_INTR_INT_MASK_TRACE_NUMBER_REACH_MASK_SHIFT    0
#define TRAC_INTR_INT_MASK_TRACE_NUMBER_REACH_MASK_MASK     0x00000001
#define TRAC_INTR_INT_MASK_TRACE_TIMING_REACH_MASK_SHIFT    1
#define TRAC_INTR_INT_MASK_TRACE_TIMING_REACH_MASK_MASK     0x00000002
#define TRAC_INTR_INT_MASK_DDR_BUF_FULL_MASK_SHIFT          2
#define TRAC_INTR_INT_MASK_DDR_BUF_FULL_MASK_MASK           0x00000004
#define TRAC_INTR_INT_MASK_TRKR0_WPT_MATCH_MASK_SHIFT       3
#define TRAC_INTR_INT_MASK_TRKR0_WPT_MATCH_MASK_MASK        0x00000008
#define TRAC_INTR_INT_MASK_TRKR1_WPT_MATCH_MASK_SHIFT       4
#define TRAC_INTR_INT_MASK_TRKR1_WPT_MATCH_MASK_MASK        0x00000010
#define TRAC_INTR_INT_STATUS     0x008c
#define TRAC_INTR_INT_STATUS_TRACE_NUMBER_REACH_STATUS_SHIFT 0
#define TRAC_INTR_INT_STATUS_TRACE_NUMBER_REACH_STATUS_MASK  0x00000001
#define TRAC_INTR_INT_STATUS_TRACE_TIMING_REACH_STATUS_SHIFT 1
#define TRAC_INTR_INT_STATUS_TRACE_TIMING_REACH_STATUS_MASK  0x00000002
#define TRAC_INTR_INT_STATUS_DDR_BUF_FULL_STATUS_SHIFT      2
#define TRAC_INTR_INT_STATUS_DDR_BUF_FULL_STATUS_MASK       0x00000004
#define TRAC_INTR_INT_STATUS_TRKR0_WPT_MATCH_STATUS_SHIFT   3
#define TRAC_INTR_INT_STATUS_TRKR0_WPT_MATCH_STATUS_MASK    0x00000008
#define TRAC_INTR_INT_STATUS_TRKR1_WPT_MATCH_STATUS_SHIFT   4
#define TRAC_INTR_INT_STATUS_TRKR1_WPT_MATCH_STATUS_MASK    0x00000010
#define TRAC_TRACE_EN            0x0100
#define TRAC_TRACE_EN_TRACE_EN_SHIFT                        0
#define TRAC_TRACE_EN_TRACE_EN_MASK                         0x00000001
#define TRAC_MODE_CFG0           0x0104
#define TRAC_MODE_CFG0_INTRUSIVE_DIS_SHIFT                  0
#define TRAC_MODE_CFG0_INTRUSIVE_DIS_MASK                   0x00000001
#define TRAC_MODE_CFG1           0x0108
#define TRAC_MODE_CFG1_TRACE_MODE_SHIFT                     0
#define TRAC_MODE_CFG1_TRACE_MODE_MASK                      0x00000001
#define TRAC_MODE_CFG1_TRACE_NUM_SHIFT                      1
#define TRAC_MODE_CFG1_TRACE_NUM_MASK                       0x00003ffe
#define TRAC_MODE_CFG1_TRACE_TIMING_SHIFT                   14
#define TRAC_MODE_CFG1_TRACE_TIMING_MASK                    0xffffc000
#define TRAC_DDR_CFG0            0x010c
#define TRAC_DDR_CFG0_DDR_BUF_BASE_ADDR_SHIFT               0
#define TRAC_DDR_CFG0_DDR_BUF_BASE_ADDR_MASK                0x000fffff
#define TRAC_DDR_CFG1            0x0110
#define TRAC_DDR_CFG1_DDR_BUF_SIZE_SHIFT                    0
#define TRAC_DDR_CFG1_DDR_BUF_SIZE_MASK                     0x00001fff
#define TRAC_DDR_STATE0          0x0114
#define TRAC_DDR_STATE0_DDR_BUF_ROLL_NUM_SHIFT              0
#define TRAC_DDR_STATE0_DDR_BUF_ROLL_NUM_MASK               0x0000000f
#define TRAC_DDR_STATE0_DDR_BUF_WR_PTR_LO_SHIFT             7
#define TRAC_DDR_STATE0_DDR_BUF_WR_PTR_LO_MASK              0xffffff80
#define TRAC_DDR_STATE1          0x0118
#define TRAC_DDR_STATE1_DDR_BUF_WR_PTR_HI_SHIFT             0
#define TRAC_DDR_STATE1_DDR_BUF_WR_PTR_HI_MASK              0x000000ff
#define TRAC_DVFS_CFG            0x011c
#define TRAC_DVFS_CFG_DVFS_PROFILE_SHIFT                    0
#define TRAC_DVFS_CFG_DVFS_PROFILE_MASK                     0x0000000f
#define TRAC_DVFS_STATE          0x0120
#define TRAC_DVFS_STATE_PREVIOUS_PROFILE_SHIFT              0
#define TRAC_DVFS_STATE_PREVIOUS_PROFILE_MASK               0x0000000f
#define TRAC_NORMAL_CFG          0x0124
#define TRAC_NORMAL_CFG_CUP_REQ_QOS_SHIFT                   0
#define TRAC_NORMAL_CFG_CUP_REQ_QOS_MASK                    0x0000000f
#define TRAC_NORMAL_CFG_CUP_DAT_QOS_SHIFT                   4
#define TRAC_NORMAL_CFG_CUP_DAT_QOS_MASK                    0x000000f0
#define TRAC_NORMAL_CFG_CKG_BYP_SHIFT                       8
#define TRAC_NORMAL_CFG_CKG_BYP_MASK                        0x00000100
#define TRAC_NORMAL_CFG_CKG_DLY_SHIFT                       9
#define TRAC_NORMAL_CFG_CKG_DLY_MASK                        0x00000200
#define TRAC_NORMAL_STATE        0x0128
#define TRAC_NORMAL_STATE_PKTR_IDLE_N_SHIFT                 0
#define TRAC_NORMAL_STATE_PKTR_IDLE_N_MASK                  0x00000001
#define TRAC_NORMAL_STATE_CKG0_STATE_SHIFT                  1
#define TRAC_NORMAL_STATE_CKG0_STATE_MASK                   0x00000002
#define TRAC_NORMAL_STATE_CKG1_STATE_SHIFT                  2
#define TRAC_NORMAL_STATE_CKG1_STATE_MASK                   0x00000004
#define TRAC_PKTR_STATE          0x012c
#define TRAC_SYS_TS_LO           0x0130
#define TRAC_SYS_TS_HI           0x0134
#define TRAC_TRKR0_CFG           0x0138
#define TRAC_TRKR0_CFG_TRKR0_EN_SHIFT                       0
#define TRAC_TRKR0_CFG_TRKR0_EN_MASK                        0x00000001
#define TRAC_TRKR0_CFG_TRKR0_WPT_EN_SHIFT                   1
#define TRAC_TRKR0_CFG_TRKR0_WPT_EN_MASK                    0x00000002
#define TRAC_TRKR0_CFG_TRKR0_WPT_STOP_SHIFT                 2
#define TRAC_TRKR0_CFG_TRKR0_WPT_STOP_MASK                  0x00000004
#define TRAC_TRKR0_STATE0        0x013c
#define TRAC_TRKR0_STATE0_TRKR0_CAPTURE_NUM_SHIFT           0
#define TRAC_TRKR0_STATE0_TRKR0_CAPTURE_NUM_MASK            0x0fffffff
#define TRAC_TRKR0_STATE1        0x0140
#define TRAC_TRKR0_STATE1_TRKR0_DISCARD_NUM_SHIFT           0
#define TRAC_TRKR0_STATE1_TRKR0_DISCARD_NUM_MASK            0x0fffffff
#define TRAC_TRKR1_CFG           0x0144
#define TRAC_TRKR1_CFG_TRKR1_EN_SHIFT                       0
#define TRAC_TRKR1_CFG_TRKR1_EN_MASK                        0x00000001
#define TRAC_TRKR1_CFG_TRKR1_WPT_EN_SHIFT                   1
#define TRAC_TRKR1_CFG_TRKR1_WPT_EN_MASK                    0x00000002
#define TRAC_TRKR1_CFG_TRKR1_WPT_STOP_SHIFT                 2
#define TRAC_TRKR1_CFG_TRKR1_WPT_STOP_MASK                  0x00000004
#define TRAC_TRKR1_STATE0        0x0148
#define TRAC_TRKR1_STATE0_TRKR1_CAPTURE_NUM_SHIFT           0
#define TRAC_TRKR1_STATE0_TRKR1_CAPTURE_NUM_MASK            0x0fffffff
#define TRAC_TRKR1_STATE1        0x014c
#define TRAC_TRKR1_STATE1_TRKR1_DISCARD_NUM_SHIFT           0
#define TRAC_TRKR1_STATE1_TRKR1_DISCARD_NUM_MASK            0x0fffffff
#define TRAC_TAIL_REG            0x3ffc

#define FLTR_CFG0_BASE_0  0x200
#define FLTR_CFG0_BASE_1  0x268
#define FLTR_CFG0_BASE_2  0x2d0
#define FLTR_CFG0_BASE_3  0x338
#define FLTR_CFG0_BASE_4  0x3a0

#define TRAC_FLTR_CFG0_4(base)       base + 0x00
#define TRAC_FLTR_CFG0_4_TRKR0_QOS_BASE_4_SHIFT     0
#define TRAC_FLTR_CFG0_4_TRKR0_QOS_BASE_4_MASK      0x00000007
#define TRAC_FLTR_CFG1_4(base)       base + 0x04
#define TRAC_FLTR_CFG1_4_TRKR0_TGTID_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG1_4_TRKR0_TGTID_BASE_4_MASK    0x00000fff
#define TRAC_FLTR_CFG2_4(base)       base + 0x08
#define TRAC_FLTR_CFG2_4_TRKR0_SRCID_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG2_4_TRKR0_SRCID_BASE_4_MASK    0x00000fff
#define TRAC_FLTR_CFG3_4(base)       base + 0x0c
#define TRAC_FLTR_CFG3_4_TRKR0_OPC_BASE_4_SHIFT     0
#define TRAC_FLTR_CFG3_4_TRKR0_OPC_BASE_4_MASK      0x000000ff
#define TRAC_FLTR_CFG4_4(base)       base + 0x10
#define TRAC_FLTR_CFG4_4_TRKR0_TSIZE_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG4_4_TRKR0_TSIZE_BASE_4_MASK    0x0000007f
#define TRAC_FLTR_CFG5_4(base)       base + 0x14
#define TRAC_FLTR_CFG6_4(base)       base + 0x18
#define TRAC_FLTR_CFG6_4_TRKR0_ADDR_BASE_HI_4_SHIFT 0
#define TRAC_FLTR_CFG6_4_TRKR0_ADDR_BASE_HI_4_MASK  0x0000003f
#define TRAC_FLTR_CFG7_4(base)       base + 0x1c
#define TRAC_FLTR_CFG7_4_TRKR0_NS_BASE_4_SHIFT      0
#define TRAC_FLTR_CFG7_4_TRKR0_NS_BASE_4_MASK       0x00000001
#define TRAC_FLTR_CFG8_4(base)       base + 0x20
#define TRAC_FLTR_CFG8_4_TRKR0_ALWRTY_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG8_4_TRKR0_ALWRTY_BASE_4_MASK   0x00000001
#define TRAC_FLTR_CFG9_4(base)       base + 0x24
#define TRAC_FLTR_CFG9_4_TRKR0_TC_BASE_4_SHIFT      0
#define TRAC_FLTR_CFG9_4_TRKR0_TC_BASE_4_MASK       0x0000000f
#define TRAC_FLTR_CFG10_4(base)      base + 0x28
#define TRAC_FLTR_CFG10_4_TRKR0_LPID_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG10_4_TRKR0_LPID_BASE_4_MASK    0x000000ff
#define TRAC_FLTR_CFG11_4(base)      base + 0x2c
#define TRAC_FLTR_CFG11_4_TRKR0_MPAM_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG11_4_TRKR0_MPAM_BASE_4_MASK    0x000000ff
#define TRAC_FLTR_CFG12_4(base)      base + 0x30
#define TRAC_FLTR_CFG12_4_TRKR0_RSVDC_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG12_4_TRKR0_RSVDC_BASE_4_MASK   0x003fffff
#define TRAC_FLTR_CFG13_4(base)      base + 0x34
#define TRAC_FLTR_CFG13_4_TRKR0_QOS_MASK_4_SHIFT    0
#define TRAC_FLTR_CFG13_4_TRKR0_QOS_MASK_4_MASK     0x00000007
#define TRAC_FLTR_CFG14_4(base)      base + 0x38
#define TRAC_FLTR_CFG14_4_TRKR0_TGTID_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG14_4_TRKR0_TGTID_MASK_4_MASK   0x00000fff
#define TRAC_FLTR_CFG15_4(base)      base + 0x3c
#define TRAC_FLTR_CFG15_4_TRKR0_SRCID_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG15_4_TRKR0_SRCID_MASK_4_MASK   0x00000fff
#define TRAC_FLTR_CFG16_4(base)      base + 0x40
#define TRAC_FLTR_CFG16_4_TRKR0_OPC_MASK_4_SHIFT    0
#define TRAC_FLTR_CFG16_4_TRKR0_OPC_MASK_4_MASK     0x000000ff
#define TRAC_FLTR_CFG17_4(base)      base + 0x44
#define TRAC_FLTR_CFG17_4_TRKR0_TSIZE_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG17_4_TRKR0_TSIZE_MASK_4_MASK   0x0000007f
#define TRAC_FLTR_CFG18_4(base)      base + 0x48
#define TRAC_FLTR_CFG19_4(base)      base + 0x4c
#define TRAC_FLTR_CFG19_4_TRKR0_ADDR_MASK_HI_4_SHIFT 0
#define TRAC_FLTR_CFG19_4_TRKR0_ADDR_MASK_HI_4_MASK  0x0000003f
#define TRAC_FLTR_CFG20_4(base)      base + 0x50
#define TRAC_FLTR_CFG20_4_TRKR0_NS_MASK_4_SHIFT     0
#define TRAC_FLTR_CFG20_4_TRKR0_NS_MASK_4_MASK      0x00000001
#define TRAC_FLTR_CFG21_4(base)      base + 0x54
#define TRAC_FLTR_CFG21_4_TRKR0_ALWRTY_MASK_4_SHIFT 0
#define TRAC_FLTR_CFG21_4_TRKR0_ALWRTY_MASK_4_MASK  0x00000001
#define TRAC_FLTR_CFG22_4(base)      base + 0x58
#define TRAC_FLTR_CFG22_4_TRKR0_TC_MASK_4_SHIFT     0
#define TRAC_FLTR_CFG22_4_TRKR0_TC_MASK_4_MASK      0x0000000f
#define TRAC_FLTR_CFG23_4(base)      base + 0x5c
#define TRAC_FLTR_CFG23_4_TRKR0_LPID_MASK_4_SHIFT   0
#define TRAC_FLTR_CFG23_4_TRKR0_LPID_MASK_4_MASK    0x000000ff
#define TRAC_FLTR_CFG24_4(base)      base + 0x60
#define TRAC_FLTR_CFG24_4_TRKR0_MPAM_MASK_4_SHIFT   0
#define TRAC_FLTR_CFG24_4_TRKR0_MPAM_MASK_4_MASK    0x000000ff
#define TRAC_FLTR_CFG25_4(base)      base + 0x64
#define TRAC_FLTR_CFG25_4_TRKR0_RSVDC_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG25_4_TRKR0_RSVDC_MASK_4_MASK   0x003fffff

#define FLTR_CFG26_BASE_0  0x600
#define FLTR_CFG26_BASE_1  0x668
#define FLTR_CFG26_BASE_2  0x6d0
#define FLTR_CFG26_BASE_3  0x738
#define FLTR_CFG26_BASE_4  0x7a0

#define TRAC_FLTR_CFG26_4(base)      base + 0x00
#define TRAC_FLTR_CFG26_4_TRKR1_QOS_BASE_4_SHIFT    0
#define TRAC_FLTR_CFG26_4_TRKR1_QOS_BASE_4_MASK     0x00000007
#define TRAC_FLTR_CFG27_4(base)      base + 0x04
#define TRAC_FLTR_CFG27_4_TRKR1_TGTID_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG27_4_TRKR1_TGTID_BASE_4_MASK   0x00000fff
#define TRAC_FLTR_CFG28_4(base)      base + 0x08
#define TRAC_FLTR_CFG28_4_TRKR1_SRCID_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG28_4_TRKR1_SRCID_BASE_4_MASK   0x00000fff
#define TRAC_FLTR_CFG29_4(base)      base + 0x0c
#define TRAC_FLTR_CFG29_4_TRKR1_OPC_BASE_4_SHIFT    0
#define TRAC_FLTR_CFG29_4_TRKR1_OPC_BASE_4_MASK     0x000000ff
#define TRAC_FLTR_CFG30_4(base)      base + 0x10
#define TRAC_FLTR_CFG30_4_TRKR1_TSIZE_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG30_4_TRKR1_TSIZE_BASE_4_MASK   0x0000007f
#define TRAC_FLTR_CFG31_4(base)      base + 0x14
#define TRAC_FLTR_CFG32_4(base)      base + 0x18
#define TRAC_FLTR_CFG32_4_TRKR1_ADDR_BASE_HI_4_SHIFT 0
#define TRAC_FLTR_CFG32_4_TRKR1_ADDR_BASE_HI_4_MASK  0x0000003f
#define TRAC_FLTR_CFG33_4(base)      base + 0x1c
#define TRAC_FLTR_CFG33_4_TRKR1_NS_BASE_4_SHIFT     0
#define TRAC_FLTR_CFG33_4_TRKR1_NS_BASE_4_MASK      0x00000001
#define TRAC_FLTR_CFG34_4(base)      base + 0x20
#define TRAC_FLTR_CFG34_4_TRKR1_ALWRTY_BASE_4_SHIFT 0
#define TRAC_FLTR_CFG34_4_TRKR1_ALWRTY_BASE_4_MASK  0x00000001
#define TRAC_FLTR_CFG35_4(base)      base + 0x24
#define TRAC_FLTR_CFG35_4_TRKR1_TC_BASE_4_SHIFT     0
#define TRAC_FLTR_CFG35_4_TRKR1_TC_BASE_4_MASK      0x0000000f
#define TRAC_FLTR_CFG36_4(base)      base + 0x28
#define TRAC_FLTR_CFG36_4_TRKR1_LPID_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG36_4_TRKR1_LPID_BASE_4_MASK    0x000000ff
#define TRAC_FLTR_CFG37_4(base)      base + 0x2c
#define TRAC_FLTR_CFG37_4_TRKR1_MPAM_BASE_4_SHIFT   0
#define TRAC_FLTR_CFG37_4_TRKR1_MPAM_BASE_4_MASK    0x000000ff
#define TRAC_FLTR_CFG38_4(base)      base + 0x30
#define TRAC_FLTR_CFG38_4_TRKR1_RSVDC_BASE_4_SHIFT  0
#define TRAC_FLTR_CFG38_4_TRKR1_RSVDC_BASE_4_MASK   0x003fffff
#define TRAC_FLTR_CFG39_4(base)      base + 0x34
#define TRAC_FLTR_CFG39_4_TRKR1_QOS_MASK_4_SHIFT    0
#define TRAC_FLTR_CFG39_4_TRKR1_QOS_MASK_4_MASK     0x00000007
#define TRAC_FLTR_CFG40_4(base)      base + 0x38
#define TRAC_FLTR_CFG40_4_TRKR1_TGTID_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG40_4_TRKR1_TGTID_MASK_4_MASK   0x00000fff
#define TRAC_FLTR_CFG41_4(base)      base + 0x3c
#define TRAC_FLTR_CFG41_4_TRKR1_SRCID_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG41_4_TRKR1_SRCID_MASK_4_MASK   0x00000fff
#define TRAC_FLTR_CFG42_4(base)      base + 0x40
#define TRAC_FLTR_CFG42_4_TRKR1_OPC_MASK_4_SHIFT    0
#define TRAC_FLTR_CFG42_4_TRKR1_OPC_MASK_4_MASK     0x000000ff
#define TRAC_FLTR_CFG43_4(base)      base + 0x44
#define TRAC_FLTR_CFG43_4_TRKR1_TSIZE_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG43_4_TRKR1_TSIZE_MASK_4_MASK   0x0000007f
#define TRAC_FLTR_CFG44_4(base)      base + 0x48
#define TRAC_FLTR_CFG45_4(base)      base + 0x4c
#define TRAC_FLTR_CFG45_4_TRKR1_ADDR_MASK_HI_4_SHIFT 0
#define TRAC_FLTR_CFG45_4_TRKR1_ADDR_MASK_HI_4_MASK  0x0000003f
#define TRAC_FLTR_CFG46_4(base)      base + 0x50
#define TRAC_FLTR_CFG46_4_TRKR1_NS_MASK_4_SHIFT     0
#define TRAC_FLTR_CFG46_4_TRKR1_NS_MASK_4_MASK      0x00000001
#define TRAC_FLTR_CFG47_4(base)      base + 0x54
#define TRAC_FLTR_CFG47_4_TRKR1_ALWRTY_MASK_4_SHIFT 0
#define TRAC_FLTR_CFG47_4_TRKR1_ALWRTY_MASK_4_MASK  0x00000001
#define TRAC_FLTR_CFG48_4(base)      base + 0x58
#define TRAC_FLTR_CFG48_4_TRKR1_TC_MASK_4_SHIFT     0
#define TRAC_FLTR_CFG48_4_TRKR1_TC_MASK_4_MASK      0x0000000f
#define TRAC_FLTR_CFG49_4(base)      base + 0x5c
#define TRAC_FLTR_CFG49_4_TRKR1_LPID_MASK_4_SHIFT   0
#define TRAC_FLTR_CFG49_4_TRKR1_LPID_MASK_4_MASK    0x000000ff
#define TRAC_FLTR_CFG50_4(base)      base + 0x60
#define TRAC_FLTR_CFG50_4_TRKR1_MPAM_MASK_4_SHIFT   0
#define TRAC_FLTR_CFG50_4_TRKR1_MPAM_MASK_4_MASK    0x000000ff
#define TRAC_FLTR_CFG51_4(base)      base + 0x64
#define TRAC_FLTR_CFG51_4_TRKR1_RSVDC_MASK_4_SHIFT  0
#define TRAC_FLTR_CFG51_4_TRKR1_RSVDC_MASK_4_MASK   0x003fffff

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} trac_head_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_number_reach_raw :  1;
        unsigned int trace_timing_reach_raw :  1;
        unsigned int ddr_buf_full_raw       :  1;
        unsigned int trkr0_wpt_match_raw    :  1;
        unsigned int trkr1_wpt_match_raw    :  1;
        unsigned int reserved_0             : 27;
    } reg;
} trac_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_number_reach_raw :  1;
        unsigned int trace_timing_reach_raw :  1;
        unsigned int ddr_buf_full_raw       :  1;
        unsigned int trkr0_wpt_match_raw    :  1;
        unsigned int trkr1_wpt_match_raw    :  1;
        unsigned int reserved_0             : 27;
    } reg;
} trac_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_number_reach_mask :  1;
        unsigned int trace_timing_reach_mask :  1;
        unsigned int ddr_buf_full_mask       :  1;
        unsigned int trkr0_wpt_match_mask    :  1;
        unsigned int trkr1_wpt_match_mask    :  1;
        unsigned int reserved_0              : 27;
    } reg;
} trac_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_number_reach_status :  1;
        unsigned int trace_timing_reach_status :  1;
        unsigned int ddr_buf_full_status       :  1;
        unsigned int trkr0_wpt_match_status    :  1;
        unsigned int trkr1_wpt_match_status    :  1;
        unsigned int reserved_0                : 27;
    } reg;
} trac_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_en   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} trac_trace_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intrusive_dis :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trac_mode_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trace_mode   :  1;
        unsigned int trace_num    : 13;
        unsigned int trace_timing : 18;
    } reg;
} trac_mode_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_buf_base_addr : 20;
        unsigned int reserved_0        : 12;
    } reg;
} trac_ddr_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_buf_size : 13;
        unsigned int reserved_0   : 19;
    } reg;
} trac_ddr_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_buf_roll_num  :  4;
        unsigned int reserved_0        :  3;
        unsigned int ddr_buf_wr_ptr_lo : 25;
    } reg;
} trac_ddr_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_buf_wr_ptr_hi :  8;
        unsigned int reserved_0        : 24;
    } reg;
} trac_ddr_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dvfs_profile :  4;
        unsigned int reserved_0   : 28;
    } reg;
} trac_dvfs_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int previous_profile :  4;
        unsigned int reserved_0       : 28;
    } reg;
} trac_dvfs_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cup_req_qos :  4;
        unsigned int cup_dat_qos :  4;
        unsigned int ckg_byp     :  1;
        unsigned int ckg_dly     :  1;
        unsigned int reserved_0  : 22;
    } reg;
} trac_normal_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pktr_idle_n :  1;
        unsigned int ckg0_state  :  1;
        unsigned int ckg1_state  :  1;
        unsigned int reserved_0  : 29;
    } reg;
} trac_normal_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pktr_info : 32;
    } reg;
} trac_pktr_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys_ts_lo  : 32;
    } reg;
} trac_sys_ts_lo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys_ts_hi  : 32;
    } reg;
} trac_sys_ts_hi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_en       :  1;
        unsigned int trkr0_wpt_en   :  1;
        unsigned int trkr0_wpt_stop :  1;
        unsigned int reserved_0     : 29;
    } reg;
} trac_trkr0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_capture_num : 28;
        unsigned int reserved_0        :  4;
    } reg;
} trac_trkr0_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_discard_num : 28;
        unsigned int reserved_0        :  4;
    } reg;
} trac_trkr0_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_en       :  1;
        unsigned int trkr1_wpt_en   :  1;
        unsigned int trkr1_wpt_stop :  1;
        unsigned int reserved_0     : 29;
    } reg;
} trac_trkr1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_capture_num : 28;
        unsigned int reserved_0        :  4;
    } reg;
} trac_trkr1_state0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_discard_num : 28;
        unsigned int reserved_0        :  4;
    } reg;
} trac_trkr1_state1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} trac_tail_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_qos_base :  3;
        unsigned int reserved_0     : 29;
    } reg;
} trac_fltr_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tgtid_base : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_srcid_base : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_opc_base :  8;
        unsigned int reserved_0     : 24;
    } reg;
} trac_fltr_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tsize_base :  7;
        unsigned int reserved_0       : 25;
    } reg;
} trac_fltr_cfg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_addr_base_lo : 32;
    } reg;
} trac_fltr_cfg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_addr_base_hi :  6;
        unsigned int reserved_0         : 26;
    } reg;
} trac_fltr_cfg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_ns_base :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trac_fltr_cfg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_alwrty_base :  1;
        unsigned int reserved_0        : 31;
    } reg;
} trac_fltr_cfg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tc_base :  4;
        unsigned int reserved_0    : 28;
    } reg;
} trac_fltr_cfg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_lpid_base :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_mpam_base :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_rsvdc_base : 22;
        unsigned int reserved_0       : 10;
    } reg;
} trac_fltr_cfg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_qos_mask :  3;
        unsigned int reserved_0     : 29;
    } reg;
} trac_fltr_cfg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tgtid_mask : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_srcid_mask : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_opc_mask :  8;
        unsigned int reserved_0     : 24;
    } reg;
} trac_fltr_cfg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tsize_mask :  7;
        unsigned int reserved_0       : 25;
    } reg;
} trac_fltr_cfg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_addr_mask_lo : 32;
    } reg;
} trac_fltr_cfg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_addr_mask_hi :  6;
        unsigned int reserved_0         : 26;
    } reg;
} trac_fltr_cfg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_ns_mask :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trac_fltr_cfg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_alwrty_mask :  1;
        unsigned int reserved_0        : 31;
    } reg;
} trac_fltr_cfg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_tc_mask :  4;
        unsigned int reserved_0    : 28;
    } reg;
} trac_fltr_cfg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_lpid_mask :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_mpam_mask :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr0_rsvdc_mask : 22;
        unsigned int reserved_0       : 10;
    } reg;
} trac_fltr_cfg25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_qos_base :  3;
        unsigned int reserved_0     : 29;
    } reg;
} trac_fltr_cfg26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tgtid_base : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_srcid_base : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_opc_base :  8;
        unsigned int reserved_0     : 24;
    } reg;
} trac_fltr_cfg29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tsize_base :  7;
        unsigned int reserved_0       : 25;
    } reg;
} trac_fltr_cfg30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_addr_base_lo : 32;
    } reg;
} trac_fltr_cfg31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_addr_base_hi :  6;
        unsigned int reserved_0         : 26;
    } reg;
} trac_fltr_cfg32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_ns_base :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trac_fltr_cfg33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_alwrty_base :  1;
        unsigned int reserved_0        : 31;
    } reg;
} trac_fltr_cfg34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tc_base :  4;
        unsigned int reserved_0    : 28;
    } reg;
} trac_fltr_cfg35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_lpid_base :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_mpam_base :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_rsvdc_base : 22;
        unsigned int reserved_0       : 10;
    } reg;
} trac_fltr_cfg38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_qos_mask :  3;
        unsigned int reserved_0     : 29;
    } reg;
} trac_fltr_cfg39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tgtid_mask : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_srcid_mask : 12;
        unsigned int reserved_0       : 20;
    } reg;
} trac_fltr_cfg41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_opc_mask :  8;
        unsigned int reserved_0     : 24;
    } reg;
} trac_fltr_cfg42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tsize_mask :  7;
        unsigned int reserved_0       : 25;
    } reg;
} trac_fltr_cfg43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_addr_mask_lo : 32;
    } reg;
} trac_fltr_cfg44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_addr_mask_hi :  6;
        unsigned int reserved_0         : 26;
    } reg;
} trac_fltr_cfg45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_ns_mask :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trac_fltr_cfg46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_alwrty_mask :  1;
        unsigned int reserved_0        : 31;
    } reg;
} trac_fltr_cfg47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_tc_mask :  4;
        unsigned int reserved_0    : 28;
    } reg;
} trac_fltr_cfg48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_lpid_mask :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_mpam_mask :  8;
        unsigned int reserved_0      : 24;
    } reg;
} trac_fltr_cfg50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trkr1_rsvdc_mask : 22;
        unsigned int reserved_0       : 10;
    } reg;
} trac_fltr_cfg51_t;

#endif
