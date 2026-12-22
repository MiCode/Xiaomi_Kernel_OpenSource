/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_l1d_dgb
 *
 */

#ifndef __BELL_L1D_DGB_REGIF_H__
#define __BELL_L1D_DGB_REGIF_H__

#define BEL07_HEAD               0x0000
#define BEL07_DEBUG_L1D_G0       0x0004
#define BEL07_DEBUG_L1D_G0_INCTRL_VLS_BUSY0_SHIFT   0
#define BEL07_DEBUG_L1D_G0_INCTRL_VLS_BUSY0_MASK    0x00000001
#define BEL07_DEBUG_L1D_G0_CUR_STATE0_SHIFT         1
#define BEL07_DEBUG_L1D_G0_CUR_STATE0_MASK          0x00000006
#define BEL07_DEBUG_L1D_G0_VLS_ARB_VLD0_SHIFT       3
#define BEL07_DEBUG_L1D_G0_VLS_ARB_VLD0_MASK        0x00000008
#define BEL07_DEBUG_L1D_G0_VLS_ARB_RDY0_SHIFT       4
#define BEL07_DEBUG_L1D_G0_VLS_ARB_RDY0_MASK        0x00000010
#define BEL07_DEBUG_L1D_G0_VALID_ARRAY0_SHIFT       5
#define BEL07_DEBUG_L1D_G0_VALID_ARRAY0_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G0_L1D_RSV0_SHIFT           21
#define BEL07_DEBUG_L1D_G0_L1D_RSV0_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G1       0x0008
#define BEL07_DEBUG_L1D_G1_INCTRL_VLS_BUSY1_SHIFT   0
#define BEL07_DEBUG_L1D_G1_INCTRL_VLS_BUSY1_MASK    0x00000001
#define BEL07_DEBUG_L1D_G1_CUR_STATE1_SHIFT         1
#define BEL07_DEBUG_L1D_G1_CUR_STATE1_MASK          0x00000006
#define BEL07_DEBUG_L1D_G1_VLS_ARB_VLD1_SHIFT       3
#define BEL07_DEBUG_L1D_G1_VLS_ARB_VLD1_MASK        0x00000008
#define BEL07_DEBUG_L1D_G1_VLS_ARB_RDY1_SHIFT       4
#define BEL07_DEBUG_L1D_G1_VLS_ARB_RDY1_MASK        0x00000010
#define BEL07_DEBUG_L1D_G1_VALID_ARRAY1_SHIFT       5
#define BEL07_DEBUG_L1D_G1_VALID_ARRAY1_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G1_L1D_RSV1_SHIFT           21
#define BEL07_DEBUG_L1D_G1_L1D_RSV1_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G2       0x000c
#define BEL07_DEBUG_L1D_G2_INCTRL_VLS_BUSY2_SHIFT   0
#define BEL07_DEBUG_L1D_G2_INCTRL_VLS_BUSY2_MASK    0x00000001
#define BEL07_DEBUG_L1D_G2_CUR_STATE2_SHIFT         1
#define BEL07_DEBUG_L1D_G2_CUR_STATE2_MASK          0x00000006
#define BEL07_DEBUG_L1D_G2_VLS_ARB_VLD2_SHIFT       3
#define BEL07_DEBUG_L1D_G2_VLS_ARB_VLD2_MASK        0x00000008
#define BEL07_DEBUG_L1D_G2_VLS_ARB_RDY2_SHIFT       4
#define BEL07_DEBUG_L1D_G2_VLS_ARB_RDY2_MASK        0x00000010
#define BEL07_DEBUG_L1D_G2_VALID_ARRAY2_SHIFT       5
#define BEL07_DEBUG_L1D_G2_VALID_ARRAY2_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G2_L1D_RSV2_SHIFT           21
#define BEL07_DEBUG_L1D_G2_L1D_RSV2_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G3       0x0010
#define BEL07_DEBUG_L1D_G3_INCTRL_VLS_BUSY3_SHIFT   0
#define BEL07_DEBUG_L1D_G3_INCTRL_VLS_BUSY3_MASK    0x00000001
#define BEL07_DEBUG_L1D_G3_CUR_STATE3_SHIFT         1
#define BEL07_DEBUG_L1D_G3_CUR_STATE3_MASK          0x00000006
#define BEL07_DEBUG_L1D_G3_VLS_ARB_VLD3_SHIFT       3
#define BEL07_DEBUG_L1D_G3_VLS_ARB_VLD3_MASK        0x00000008
#define BEL07_DEBUG_L1D_G3_VLS_ARB_RDY3_SHIFT       4
#define BEL07_DEBUG_L1D_G3_VLS_ARB_RDY3_MASK        0x00000010
#define BEL07_DEBUG_L1D_G3_VALID_ARRAY3_SHIFT       5
#define BEL07_DEBUG_L1D_G3_VALID_ARRAY3_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G3_L1D_RSV3_SHIFT           21
#define BEL07_DEBUG_L1D_G3_L1D_RSV3_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G4       0x0014
#define BEL07_DEBUG_L1D_G4_INCTRL_SLS_BUSY4_SHIFT   0
#define BEL07_DEBUG_L1D_G4_INCTRL_SLS_BUSY4_MASK    0x00000001
#define BEL07_DEBUG_L1D_G4_FIRST4_SHIFT             1
#define BEL07_DEBUG_L1D_G4_FIRST4_MASK              0x00000002
#define BEL07_DEBUG_L1D_G4_LAST4_SHIFT              2
#define BEL07_DEBUG_L1D_G4_LAST4_MASK               0x00000004
#define BEL07_DEBUG_L1D_G4_SLS_ARB_VLD4_SHIFT       3
#define BEL07_DEBUG_L1D_G4_SLS_ARB_VLD4_MASK        0x00000008
#define BEL07_DEBUG_L1D_G4_SLS_ARB_RDY4_SHIFT       4
#define BEL07_DEBUG_L1D_G4_SLS_ARB_RDY4_MASK        0x00000010
#define BEL07_DEBUG_L1D_G4_VALID_ARRAY4_SHIFT       5
#define BEL07_DEBUG_L1D_G4_VALID_ARRAY4_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G4_L1D_RSV4_SHIFT           21
#define BEL07_DEBUG_L1D_G4_L1D_RSV4_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G5       0x0018
#define BEL07_DEBUG_L1D_G5_INCTRL_VLS_BUSY5_SHIFT   0
#define BEL07_DEBUG_L1D_G5_INCTRL_VLS_BUSY5_MASK    0x00000001
#define BEL07_DEBUG_L1D_G5_FIRST5_SHIFT             1
#define BEL07_DEBUG_L1D_G5_FIRST5_MASK              0x00000002
#define BEL07_DEBUG_L1D_G5_LAST5_SHIFT              2
#define BEL07_DEBUG_L1D_G5_LAST5_MASK               0x00000004
#define BEL07_DEBUG_L1D_G5_VLS_ARB_VLD5_SHIFT       3
#define BEL07_DEBUG_L1D_G5_VLS_ARB_VLD5_MASK        0x00000008
#define BEL07_DEBUG_L1D_G5_VLS_ARB_RDY5_SHIFT       4
#define BEL07_DEBUG_L1D_G5_VLS_ARB_RDY5_MASK        0x00000010
#define BEL07_DEBUG_L1D_G5_VALID_ARRAY5_SHIFT       5
#define BEL07_DEBUG_L1D_G5_VALID_ARRAY5_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G5_L1D_RSV5_SHIFT           21
#define BEL07_DEBUG_L1D_G5_L1D_RSV5_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G6       0x001c
#define BEL07_DEBUG_L1D_G6_INCTRL_SLS_BUSY6_SHIFT   0
#define BEL07_DEBUG_L1D_G6_INCTRL_SLS_BUSY6_MASK    0x00000001
#define BEL07_DEBUG_L1D_G6_FIRST6_SHIFT             1
#define BEL07_DEBUG_L1D_G6_FIRST6_MASK              0x00000002
#define BEL07_DEBUG_L1D_G6_LAST6_SHIFT              2
#define BEL07_DEBUG_L1D_G6_LAST6_MASK               0x00000004
#define BEL07_DEBUG_L1D_G6_SLS_ARB_VLD6_SHIFT       3
#define BEL07_DEBUG_L1D_G6_SLS_ARB_VLD6_MASK        0x00000008
#define BEL07_DEBUG_L1D_G6_SLS_ARB_RDY6_SHIFT       4
#define BEL07_DEBUG_L1D_G6_SLS_ARB_RDY6_MASK        0x00000010
#define BEL07_DEBUG_L1D_G6_VALID_ARRAY6_SHIFT       5
#define BEL07_DEBUG_L1D_G6_VALID_ARRAY6_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G6_L1D_RSV6_SHIFT           21
#define BEL07_DEBUG_L1D_G6_L1D_RSV6_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G7       0x0020
#define BEL07_DEBUG_L1D_G7_INCTRL_SLS_BUSY7_SHIFT   0
#define BEL07_DEBUG_L1D_G7_INCTRL_SLS_BUSY7_MASK    0x00000001
#define BEL07_DEBUG_L1D_G7_FIRST7_SHIFT             1
#define BEL07_DEBUG_L1D_G7_FIRST7_MASK              0x00000002
#define BEL07_DEBUG_L1D_G7_LAST7_SHIFT              2
#define BEL07_DEBUG_L1D_G7_LAST7_MASK               0x00000004
#define BEL07_DEBUG_L1D_G7_SLS_ARB_VLD7_SHIFT       3
#define BEL07_DEBUG_L1D_G7_SLS_ARB_VLD7_MASK        0x00000008
#define BEL07_DEBUG_L1D_G7_SLS_ARB_RDY7_SHIFT       4
#define BEL07_DEBUG_L1D_G7_SLS_ARB_RDY7_MASK        0x00000010
#define BEL07_DEBUG_L1D_G7_VALID_ARRAY7_SHIFT       5
#define BEL07_DEBUG_L1D_G7_VALID_ARRAY7_MASK        0x001fffe0
#define BEL07_DEBUG_L1D_G7_L1D_RSV7_SHIFT           21
#define BEL07_DEBUG_L1D_G7_L1D_RSV7_MASK            0xffe00000
#define BEL07_DEBUG_L1D_G8       0x0024
#define BEL07_DEBUG_L1D_G8_INCTRL_BUSY_SHIFT        0
#define BEL07_DEBUG_L1D_G8_INCTRL_BUSY_MASK         0x00000001
#define BEL07_DEBUG_L1D_G8_INCTRL_ARB_BUSY_SHIFT    1
#define BEL07_DEBUG_L1D_G8_INCTRL_ARB_BUSY_MASK     0x00000002
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG0_VLD_SHIFT    2
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG0_VLD_MASK     0x00000004
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG0_RDY_SHIFT    3
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG0_RDY_MASK     0x00000008
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG1_VLD_SHIFT    4
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG1_VLD_MASK     0x00000010
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG1_RDY_SHIFT    5
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG1_RDY_MASK     0x00000020
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG2_VLD_SHIFT    6
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG2_VLD_MASK     0x00000040
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG2_RDY_SHIFT    7
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG2_RDY_MASK     0x00000080
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG3_VLD_SHIFT    8
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG3_VLD_MASK     0x00000100
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG3_RDY_SHIFT    9
#define BEL07_DEBUG_L1D_G8_INCTRL_TAG3_RDY_MASK     0x00000200
#define BEL07_DEBUG_L1D_G8_CACHE_FLUSH_AVL_IN_SHIFT 10
#define BEL07_DEBUG_L1D_G8_CACHE_FLUSH_AVL_IN_MASK  0x00000400
#define BEL07_DEBUG_L1D_G8_FLUSH_DONE_OUT_SHIFT     11
#define BEL07_DEBUG_L1D_G8_FLUSH_DONE_OUT_MASK      0x00000800
#define BEL07_DEBUG_L1D_G8_DP_INCTRL_AVL_SHIFT      12
#define BEL07_DEBUG_L1D_G8_DP_INCTRL_AVL_MASK       0x0000f000
#define BEL07_DEBUG_L1D_G8_INCTRL_DP_AVL_ARRAY_SHIFT 16
#define BEL07_DEBUG_L1D_G8_INCTRL_DP_AVL_ARRAY_MASK  0x000f0000
#define BEL07_DEBUG_L1D_G8_L1D_RSV8_SHIFT           20
#define BEL07_DEBUG_L1D_G8_L1D_RSV8_MASK            0xfff00000
#define BEL07_DEBUG_L1D_G9       0x0028
#define BEL07_DEBUG_L1D_G9_DP0_CORE_BUSY_0_SHIFT    0
#define BEL07_DEBUG_L1D_G9_DP0_CORE_BUSY_0_MASK     0x00000001
#define BEL07_DEBUG_L1D_G9_DP1_CORE_BUSY_0_SHIFT    1
#define BEL07_DEBUG_L1D_G9_DP1_CORE_BUSY_0_MASK     0x00000002
#define BEL07_DEBUG_L1D_G9_FB_BUSY_0_SHIFT          2
#define BEL07_DEBUG_L1D_G9_FB_BUSY_0_MASK           0x00000004
#define BEL07_DEBUG_L1D_G9_DP_MB_OUT_VLD_0_SHIFT    3
#define BEL07_DEBUG_L1D_G9_DP_MB_OUT_VLD_0_MASK     0x00000008
#define BEL07_DEBUG_L1D_G9_DP_MB_OUT_RDY_0_SHIFT    4
#define BEL07_DEBUG_L1D_G9_DP_MB_OUT_RDY_0_MASK     0x00000010
#define BEL07_DEBUG_L1D_G9_DP0_FB_AVL_0_SHIFT       5
#define BEL07_DEBUG_L1D_G9_DP0_FB_AVL_0_MASK        0x00000020
#define BEL07_DEBUG_L1D_G9_DP1_FB_AVL_0_SHIFT       6
#define BEL07_DEBUG_L1D_G9_DP1_FB_AVL_0_MASK        0x00000040
#define BEL07_DEBUG_L1D_G9_FB_DP0_AVL_0_SHIFT       7
#define BEL07_DEBUG_L1D_G9_FB_DP0_AVL_0_MASK        0x00000080
#define BEL07_DEBUG_L1D_G9_FB_DP1_AVL_0_SHIFT       8
#define BEL07_DEBUG_L1D_G9_FB_DP1_AVL_0_MASK        0x00000100
#define BEL07_DEBUG_L1D_G9_FB_VALID_ARRAY_0_SHIFT   9
#define BEL07_DEBUG_L1D_G9_FB_VALID_ARRAY_0_MASK    0x01fffe00
#define BEL07_DEBUG_L1D_G9_L1D_RSV9_SHIFT           25
#define BEL07_DEBUG_L1D_G9_L1D_RSV9_MASK            0xfe000000
#define BEL07_DEBUG_L1D_G10      0x002c
#define BEL07_DEBUG_L1D_G10_DP0_CORE_BUSY_1_SHIFT   0
#define BEL07_DEBUG_L1D_G10_DP0_CORE_BUSY_1_MASK    0x00000001
#define BEL07_DEBUG_L1D_G10_DP1_CORE_BUSY_1_SHIFT   1
#define BEL07_DEBUG_L1D_G10_DP1_CORE_BUSY_1_MASK    0x00000002
#define BEL07_DEBUG_L1D_G10_FB_BUSY_1_SHIFT         2
#define BEL07_DEBUG_L1D_G10_FB_BUSY_1_MASK          0x00000004
#define BEL07_DEBUG_L1D_G10_DP_MB_OUT_VLD_1_SHIFT   3
#define BEL07_DEBUG_L1D_G10_DP_MB_OUT_VLD_1_MASK    0x00000008
#define BEL07_DEBUG_L1D_G10_DP_MB_OUT_RDY_1_SHIFT   4
#define BEL07_DEBUG_L1D_G10_DP_MB_OUT_RDY_1_MASK    0x00000010
#define BEL07_DEBUG_L1D_G10_DP0_FB_AVL_1_SHIFT      5
#define BEL07_DEBUG_L1D_G10_DP0_FB_AVL_1_MASK       0x00000020
#define BEL07_DEBUG_L1D_G10_DP1_FB_AVL_1_SHIFT      6
#define BEL07_DEBUG_L1D_G10_DP1_FB_AVL_1_MASK       0x00000040
#define BEL07_DEBUG_L1D_G10_FB_DP0_AVL_1_SHIFT      7
#define BEL07_DEBUG_L1D_G10_FB_DP0_AVL_1_MASK       0x00000080
#define BEL07_DEBUG_L1D_G10_FB_DP1_AVL_1_SHIFT      8
#define BEL07_DEBUG_L1D_G10_FB_DP1_AVL_1_MASK       0x00000100
#define BEL07_DEBUG_L1D_G10_FB_VALID_ARRAY_1_SHIFT  9
#define BEL07_DEBUG_L1D_G10_FB_VALID_ARRAY_1_MASK   0x01fffe00
#define BEL07_DEBUG_L1D_G10_L1D_RSVA_SHIFT          25
#define BEL07_DEBUG_L1D_G10_L1D_RSVA_MASK           0xfe000000
#define BEL07_DEBUG_L1D_G11      0x0030
#define BEL07_DEBUG_L1D_G11_BUSY_CORE0_SHIFT        0
#define BEL07_DEBUG_L1D_G11_BUSY_CORE0_MASK         0x00000001
#define BEL07_DEBUG_L1D_G11_BUSY_OA0_SHIFT          1
#define BEL07_DEBUG_L1D_G11_BUSY_OA0_MASK           0x00000002
#define BEL07_DEBUG_L1D_G11_BUSY_TAG0_SHIFT         2
#define BEL07_DEBUG_L1D_G11_BUSY_TAG0_MASK          0x00000004
#define BEL07_DEBUG_L1D_G11_BUSY_TQ0_SHIFT          3
#define BEL07_DEBUG_L1D_G11_BUSY_TQ0_MASK           0x00000008
#define BEL07_DEBUG_L1D_G11_BUSY_DB0_SHIFT          4
#define BEL07_DEBUG_L1D_G11_BUSY_DB0_MASK           0x00000010
#define BEL07_DEBUG_L1D_G11_BUSY_DMB0_SHIFT         5
#define BEL07_DEBUG_L1D_G11_BUSY_DMB0_MASK          0x00000020
#define BEL07_DEBUG_L1D_G11_BUSY_CORE1_SHIFT        6
#define BEL07_DEBUG_L1D_G11_BUSY_CORE1_MASK         0x00000040
#define BEL07_DEBUG_L1D_G11_BUSY_OA1_SHIFT          7
#define BEL07_DEBUG_L1D_G11_BUSY_OA1_MASK           0x00000080
#define BEL07_DEBUG_L1D_G11_BUSY_TAG1_SHIFT         8
#define BEL07_DEBUG_L1D_G11_BUSY_TAG1_MASK          0x00000100
#define BEL07_DEBUG_L1D_G11_BUSY_TQ1_SHIFT          9
#define BEL07_DEBUG_L1D_G11_BUSY_TQ1_MASK           0x00000200
#define BEL07_DEBUG_L1D_G11_BUSY_DB1_SHIFT          10
#define BEL07_DEBUG_L1D_G11_BUSY_DB1_MASK           0x00000400
#define BEL07_DEBUG_L1D_G11_BUSY_DMB1_SHIFT         11
#define BEL07_DEBUG_L1D_G11_BUSY_DMB1_MASK          0x00000800
#define BEL07_DEBUG_L1D_G11_BUSY_CORE2_SHIFT        12
#define BEL07_DEBUG_L1D_G11_BUSY_CORE2_MASK         0x00001000
#define BEL07_DEBUG_L1D_G11_BUSY_OA2_SHIFT          13
#define BEL07_DEBUG_L1D_G11_BUSY_OA2_MASK           0x00002000
#define BEL07_DEBUG_L1D_G11_BUSY_TAG2_SHIFT         14
#define BEL07_DEBUG_L1D_G11_BUSY_TAG2_MASK          0x00004000
#define BEL07_DEBUG_L1D_G11_BUSY_TQ2_SHIFT          15
#define BEL07_DEBUG_L1D_G11_BUSY_TQ2_MASK           0x00008000
#define BEL07_DEBUG_L1D_G11_BUSY_DB2_SHIFT          16
#define BEL07_DEBUG_L1D_G11_BUSY_DB2_MASK           0x00010000
#define BEL07_DEBUG_L1D_G11_BUSY_DMB2_SHIFT         17
#define BEL07_DEBUG_L1D_G11_BUSY_DMB2_MASK          0x00020000
#define BEL07_DEBUG_L1D_G11_BUSY_CORE3_SHIFT        18
#define BEL07_DEBUG_L1D_G11_BUSY_CORE3_MASK         0x00040000
#define BEL07_DEBUG_L1D_G11_BUSY_OA3_SHIFT          19
#define BEL07_DEBUG_L1D_G11_BUSY_OA3_MASK           0x00080000
#define BEL07_DEBUG_L1D_G11_BUSY_TAG3_SHIFT         20
#define BEL07_DEBUG_L1D_G11_BUSY_TAG3_MASK          0x00100000
#define BEL07_DEBUG_L1D_G11_BUSY_TQ3_SHIFT          21
#define BEL07_DEBUG_L1D_G11_BUSY_TQ3_MASK           0x00200000
#define BEL07_DEBUG_L1D_G11_BUSY_DB3_SHIFT          22
#define BEL07_DEBUG_L1D_G11_BUSY_DB3_MASK           0x00400000
#define BEL07_DEBUG_L1D_G11_BUSY_DMB3_SHIFT         23
#define BEL07_DEBUG_L1D_G11_BUSY_DMB3_MASK          0x00800000
#define BEL07_DEBUG_L1D_G11_L1D_RSVB_SHIFT          24
#define BEL07_DEBUG_L1D_G11_L1D_RSVB_MASK           0xff000000
#define BEL07_DEBUG_L1D_G12      0x0034
#define BEL07_DEBUG_L1D_G12_MIF0_ST_CNT_SHIFT       0
#define BEL07_DEBUG_L1D_G12_MIF0_ST_CNT_MASK        0x0000ffff
#define BEL07_DEBUG_L1D_G12_MIF0_LD_CNT_SHIFT       16
#define BEL07_DEBUG_L1D_G12_MIF0_LD_CNT_MASK        0xffff0000
#define BEL07_DEBUG_L1D_G13      0x0038
#define BEL07_DEBUG_L1D_G13_MIF0_ATMST_CNT_SHIFT    0
#define BEL07_DEBUG_L1D_G13_MIF0_ATMST_CNT_MASK     0x0000ffff
#define BEL07_DEBUG_L1D_G13_MIF0_ATMLD_CNT_SHIFT    16
#define BEL07_DEBUG_L1D_G13_MIF0_ATMLD_CNT_MASK     0xffff0000
#define BEL07_DEBUG_L1D_G14      0x003c
#define BEL07_DEBUG_L1D_G14_MIF0_RSP_CNT_SHIFT      0
#define BEL07_DEBUG_L1D_G14_MIF0_RSP_CNT_MASK       0x0000ffff
#define BEL07_DEBUG_L1D_G14_MIF0_RDATA_CNT_SHIFT    16
#define BEL07_DEBUG_L1D_G14_MIF0_RDATA_CNT_MASK     0xffff0000
#define BEL07_DEBUG_L1D_G15      0x0040
#define BEL07_DEBUG_L1D_G15_MIF1_ST_CNT_SHIFT       0
#define BEL07_DEBUG_L1D_G15_MIF1_ST_CNT_MASK        0x0000ffff
#define BEL07_DEBUG_L1D_G15_MIF1_LD_CNT_SHIFT       16
#define BEL07_DEBUG_L1D_G15_MIF1_LD_CNT_MASK        0xffff0000
#define BEL07_DEBUG_L1D_G16      0x0044
#define BEL07_DEBUG_L1D_G16_MIF1_ATMST_CNT_SHIFT    0
#define BEL07_DEBUG_L1D_G16_MIF1_ATMST_CNT_MASK     0x0000ffff
#define BEL07_DEBUG_L1D_G16_MIF1_ATMLD_CNT_SHIFT    16
#define BEL07_DEBUG_L1D_G16_MIF1_ATMLD_CNT_MASK     0xffff0000
#define BEL07_DEBUG_L1D_G17      0x0048
#define BEL07_DEBUG_L1D_G17_MIF1_RSP_CNT_SHIFT      0
#define BEL07_DEBUG_L1D_G17_MIF1_RSP_CNT_MASK       0x0000ffff
#define BEL07_DEBUG_L1D_G17_MIF1_RDATA_CNT_SHIFT    16
#define BEL07_DEBUG_L1D_G17_MIF1_RDATA_CNT_MASK     0xffff0000
#define BEL07_TAIL               0x0ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel07_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_vls_busy0 :  1;
        unsigned int cur_state0       :  2;
        unsigned int vls_arb_vld0     :  1;
        unsigned int vls_arb_rdy0     :  1;
        unsigned int valid_array0     : 16;
        unsigned int l1d_rsv0         : 11;
    } reg;
} bel07_debug_l1d_g0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_vls_busy1 :  1;
        unsigned int cur_state1       :  2;
        unsigned int vls_arb_vld1     :  1;
        unsigned int vls_arb_rdy1     :  1;
        unsigned int valid_array1     : 16;
        unsigned int l1d_rsv1         : 11;
    } reg;
} bel07_debug_l1d_g1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_vls_busy2 :  1;
        unsigned int cur_state2       :  2;
        unsigned int vls_arb_vld2     :  1;
        unsigned int vls_arb_rdy2     :  1;
        unsigned int valid_array2     : 16;
        unsigned int l1d_rsv2         : 11;
    } reg;
} bel07_debug_l1d_g2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_vls_busy3 :  1;
        unsigned int cur_state3       :  2;
        unsigned int vls_arb_vld3     :  1;
        unsigned int vls_arb_rdy3     :  1;
        unsigned int valid_array3     : 16;
        unsigned int l1d_rsv3         : 11;
    } reg;
} bel07_debug_l1d_g3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_sls_busy4 :  1;
        unsigned int first4           :  1;
        unsigned int last4            :  1;
        unsigned int sls_arb_vld4     :  1;
        unsigned int sls_arb_rdy4     :  1;
        unsigned int valid_array4     : 16;
        unsigned int l1d_rsv4         : 11;
    } reg;
} bel07_debug_l1d_g4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_vls_busy5 :  1;
        unsigned int first5           :  1;
        unsigned int last5            :  1;
        unsigned int vls_arb_vld5     :  1;
        unsigned int vls_arb_rdy5     :  1;
        unsigned int valid_array5     : 16;
        unsigned int l1d_rsv5         : 11;
    } reg;
} bel07_debug_l1d_g5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_sls_busy6 :  1;
        unsigned int first6           :  1;
        unsigned int last6            :  1;
        unsigned int sls_arb_vld6     :  1;
        unsigned int sls_arb_rdy6     :  1;
        unsigned int valid_array6     : 16;
        unsigned int l1d_rsv6         : 11;
    } reg;
} bel07_debug_l1d_g6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_sls_busy7 :  1;
        unsigned int first7           :  1;
        unsigned int last7            :  1;
        unsigned int sls_arb_vld7     :  1;
        unsigned int sls_arb_rdy7     :  1;
        unsigned int valid_array7     : 16;
        unsigned int l1d_rsv7         : 11;
    } reg;
} bel07_debug_l1d_g7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inctrl_busy         :  1;
        unsigned int inctrl_arb_busy     :  1;
        unsigned int inctrl_tag0_vld     :  1;
        unsigned int inctrl_tag0_rdy     :  1;
        unsigned int inctrl_tag1_vld     :  1;
        unsigned int inctrl_tag1_rdy     :  1;
        unsigned int inctrl_tag2_vld     :  1;
        unsigned int inctrl_tag2_rdy     :  1;
        unsigned int inctrl_tag3_vld     :  1;
        unsigned int inctrl_tag3_rdy     :  1;
        unsigned int cache_flush_avl_in  :  1;
        unsigned int flush_done_out      :  1;
        unsigned int dp_inctrl_avl       :  4;
        unsigned int inctrl_dp_avl_array :  4;
        unsigned int l1d_rsv8            : 12;
    } reg;
} bel07_debug_l1d_g8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dp0_core_busy_0  :  1;
        unsigned int dp1_core_busy_0  :  1;
        unsigned int fb_busy_0        :  1;
        unsigned int dp_mb_out_vld_0  :  1;
        unsigned int dp_mb_out_rdy_0  :  1;
        unsigned int dp0_fb_avl_0     :  1;
        unsigned int dp1_fb_avl_0     :  1;
        unsigned int fb_dp0_avl_0     :  1;
        unsigned int fb_dp1_avl_0     :  1;
        unsigned int fb_valid_array_0 : 16;
        unsigned int l1d_rsv9         :  7;
    } reg;
} bel07_debug_l1d_g9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dp0_core_busy_1  :  1;
        unsigned int dp1_core_busy_1  :  1;
        unsigned int fb_busy_1        :  1;
        unsigned int dp_mb_out_vld_1  :  1;
        unsigned int dp_mb_out_rdy_1  :  1;
        unsigned int dp0_fb_avl_1     :  1;
        unsigned int dp1_fb_avl_1     :  1;
        unsigned int fb_dp0_avl_1     :  1;
        unsigned int fb_dp1_avl_1     :  1;
        unsigned int fb_valid_array_1 : 16;
        unsigned int l1d_rsva         :  7;
    } reg;
} bel07_debug_l1d_g10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int busy_core0 :  1;
        unsigned int busy_oa0   :  1;
        unsigned int busy_tag0  :  1;
        unsigned int busy_tq0   :  1;
        unsigned int busy_db0   :  1;
        unsigned int busy_dmb0  :  1;
        unsigned int busy_core1 :  1;
        unsigned int busy_oa1   :  1;
        unsigned int busy_tag1  :  1;
        unsigned int busy_tq1   :  1;
        unsigned int busy_db1   :  1;
        unsigned int busy_dmb1  :  1;
        unsigned int busy_core2 :  1;
        unsigned int busy_oa2   :  1;
        unsigned int busy_tag2  :  1;
        unsigned int busy_tq2   :  1;
        unsigned int busy_db2   :  1;
        unsigned int busy_dmb2  :  1;
        unsigned int busy_core3 :  1;
        unsigned int busy_oa3   :  1;
        unsigned int busy_tag3  :  1;
        unsigned int busy_tq3   :  1;
        unsigned int busy_db3   :  1;
        unsigned int busy_dmb3  :  1;
        unsigned int l1d_rsvb   :  8;
    } reg;
} bel07_debug_l1d_g11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif0_st_cnt : 16;
        unsigned int mif0_ld_cnt : 16;
    } reg;
} bel07_debug_l1d_g12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif0_atmst_cnt : 16;
        unsigned int mif0_atmld_cnt : 16;
    } reg;
} bel07_debug_l1d_g13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif0_rsp_cnt   : 16;
        unsigned int mif0_rdata_cnt : 16;
    } reg;
} bel07_debug_l1d_g14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif1_st_cnt : 16;
        unsigned int mif1_ld_cnt : 16;
    } reg;
} bel07_debug_l1d_g15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif1_atmst_cnt : 16;
        unsigned int mif1_atmld_cnt : 16;
    } reg;
} bel07_debug_l1d_g16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif1_rsp_cnt   : 16;
        unsigned int mif1_rdata_cnt : 16;
    } reg;
} bel07_debug_l1d_g17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel07_tail_t;

#endif
