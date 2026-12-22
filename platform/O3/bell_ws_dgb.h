/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_ws_dgb
 *
 */

#ifndef __BELL_WS_DGB_REGIF_H__
#define __BELL_WS_DGB_REGIF_H__

#define BEL12_HEAD            0x0000
#define BEL12_WS_DB0          0x0004
#define BEL12_WS_DB0_WS_BUSY_SHIFT                  0
#define BEL12_WS_DB0_WS_BUSY_MASK                   0x00000001
#define BEL12_WS_DB0_WS_SE_INIT_SRF_REQ_SHIFT       1
#define BEL12_WS_DB0_WS_SE_INIT_SRF_REQ_MASK        0x00000002
#define BEL12_WS_DB0_WS_SE_INIT_SRF_GNT_SHIFT       2
#define BEL12_WS_DB0_WS_SE_INIT_SRF_GNT_MASK        0x00000004
#define BEL12_WS_DB0_INIT_WARP_ID_SHIFT             3
#define BEL12_WS_DB0_INIT_WARP_ID_MASK              0x000000f8
#define BEL12_WS_DB0_SREG_NUM_SHIFT                 8
#define BEL12_WS_DB0_SREG_NUM_MASK                  0x00007f00
#define BEL12_WS_DB0_THDBLK_DIM_EN_SHIFT            15
#define BEL12_WS_DB0_THDBLK_DIM_EN_MASK             0x00008000
#define BEL12_WS_DB0_THD0_IDX_EN_SHIFT              16
#define BEL12_WS_DB0_THD0_IDX_EN_MASK               0x00010000
#define BEL12_WS_DB0_THDBLK_IDX_X_EN_SHIFT          17
#define BEL12_WS_DB0_THDBLK_IDX_X_EN_MASK           0x00020000
#define BEL12_WS_DB0_THDBLK_IDX_Y_EN_SHIFT          18
#define BEL12_WS_DB0_THDBLK_IDX_Y_EN_MASK           0x00040000
#define BEL12_WS_DB0_THDBLK_IDX_Z_EN_SHIFT          19
#define BEL12_WS_DB0_THDBLK_IDX_Z_EN_MASK           0x00080000
#define BEL12_WS_DB0_PRVT_BASE_EN_SHIFT             20
#define BEL12_WS_DB0_PRVT_BASE_EN_MASK              0x00100000
#define BEL12_WS_DB0_GRID_ID_EN_SHIFT               21
#define BEL12_WS_DB0_GRID_ID_EN_MASK                0x00200000
#define BEL12_WS_DB0_RSV_DB0_SHIFT                  22
#define BEL12_WS_DB0_RSV_DB0_MASK                   0xffc00000
#define BEL12_WS_DB1          0x0008
#define BEL12_WS_DB1_SLOT_CL_MAP_VLD_SHIFT          0
#define BEL12_WS_DB1_SLOT_CL_MAP_VLD_MASK           0x0000ffff
#define BEL12_WS_DB1_L0I_MIF_CRDT_CNT_SHIFT         16
#define BEL12_WS_DB1_L0I_MIF_CRDT_CNT_MASK          0x000f0000
#define BEL12_WS_DB1_L0I_MIF_OTSD_CNT_SHIFT         20
#define BEL12_WS_DB1_L0I_MIF_OTSD_CNT_MASK          0x07f00000
#define BEL12_WS_DB1_L0I_BUSY_SHIFT                 27
#define BEL12_WS_DB1_L0I_BUSY_MASK                  0x08000000
#define BEL12_WS_DB1_RSV_DB1_SHIFT                  28
#define BEL12_WS_DB1_RSV_DB1_MASK                   0xf0000000
#define BEL12_WS_DB2          0x000c
#define BEL12_WS_DB2_WARP_MSG_CREDIT_SHIFT          0
#define BEL12_WS_DB2_WARP_MSG_CREDIT_MASK           0x00000007
#define BEL12_WS_DB2_SCTL_MSG_FIFO0_EMP_SHIFT       3
#define BEL12_WS_DB2_SCTL_MSG_FIFO0_EMP_MASK        0x00000008
#define BEL12_WS_DB2_SCTL_MSG_FIFO1_EMP_SHIFT       4
#define BEL12_WS_DB2_SCTL_MSG_FIFO1_EMP_MASK        0x00000010
#define BEL12_WS_DB2_WARP_DONE_FLAG_OR_SHIFT        5
#define BEL12_WS_DB2_WARP_DONE_FLAG_OR_MASK         0x00000020
#define BEL12_WS_DB2_WARP_EXCP_FLAG_OR_SHIFT        6
#define BEL12_WS_DB2_WARP_EXCP_FLAG_OR_MASK         0x00000040
#define BEL12_WS_DB2_RSV_DB2_SHIFT                  7
#define BEL12_WS_DB2_RSV_DB2_MASK                   0xffffff80
#define BEL12_WS_DB12         0x02d8
#define BEL12_WS_DB12_SLS0_CREDIT_NUM_SHIFT         0
#define BEL12_WS_DB12_SLS0_CREDIT_NUM_MASK          0x0000000f
#define BEL12_WS_DB12_SLS1_CREDIT_NUM_SHIFT         4
#define BEL12_WS_DB12_SLS1_CREDIT_NUM_MASK          0x000000f0
#define BEL12_WS_DB12_SLS2_CREDIT_NUM_SHIFT         8
#define BEL12_WS_DB12_SLS2_CREDIT_NUM_MASK          0x00000f00
#define BEL12_WS_DB12_SLS3_CREDIT_NUM_SHIFT         12
#define BEL12_WS_DB12_SLS3_CREDIT_NUM_MASK          0x0000f000
#define BEL12_WS_DB12_VMEM01_CREDIT_NUM_SHIFT       16
#define BEL12_WS_DB12_VMEM01_CREDIT_NUM_MASK        0x001f0000
#define BEL12_WS_DB12_VMEM23_CREDIT_NUM_SHIFT       21
#define BEL12_WS_DB12_VMEM23_CREDIT_NUM_MASK        0x03e00000
#define BEL12_WS_DB12_DSM23_CRD_NUM_SHIFT           26
#define BEL12_WS_DB12_DSM23_CRD_NUM_MASK            0x7c000000
#define BEL12_WS_DB12_RSV_DB12_SHIFT                31
#define BEL12_WS_DB12_RSV_DB12_MASK                 0x80000000
#define BEL12_WS_DB13         0x02dc
#define BEL12_WS_DB13_DSM01_CRD_NUM_SHIFT           0
#define BEL12_WS_DB13_DSM01_CRD_NUM_MASK            0x0000001f
#define BEL12_WS_DB13_RSV_DB13_SHIFT                5
#define BEL12_WS_DB13_RSV_DB13_MASK                 0x000000e0
#define BEL12_WS_DB13_MBAR01_CRD_NUM_SHIFT          8
#define BEL12_WS_DB13_MBAR01_CRD_NUM_MASK           0x00000f00
#define BEL12_WS_DB13_MBAR23_CRD_NUM_SHIFT          12
#define BEL12_WS_DB13_MBAR23_CRD_NUM_MASK           0x0000f000
#define BEL12_WS_DB13_AIE_CREDIT_NUM_SHIFT          16
#define BEL12_WS_DB13_AIE_CREDIT_NUM_MASK           0x000f0000
#define BEL12_WS_DB13_TMA_LD_CRD_NUM_SHIFT          20
#define BEL12_WS_DB13_TMA_LD_CRD_NUM_MASK           0x00f00000
#define BEL12_WS_DB13_TMA_ST_CRD_NUM_SHIFT          24
#define BEL12_WS_DB13_TMA_ST_CRD_NUM_MASK           0x0f000000
#define BEL12_WS_DB13_TMA_CP_CRD_NUM_SHIFT          28
#define BEL12_WS_DB13_TMA_CP_CRD_NUM_MASK           0xf0000000
#define BEL12_TAIL            0x0ffc

#define WS_DB4_BASE_0   0x90
#define WS_DB4_BASE_1   0x94
#define WS_DB4_BASE_2   0x98
#define WS_DB4_BASE_3   0x9c
#define WS_DB4_BASE_4   0xa0
#define WS_DB4_BASE_5   0xa4
#define WS_DB4_BASE_6   0xa8
#define WS_DB4_BASE_7   0xac
#define WS_DB4_BASE_8   0xb0
#define WS_DB4_BASE_9   0xb4
#define WS_DB4_BASE_10  0xb8
#define WS_DB4_BASE_11  0xbc
#define WS_DB4_BASE_12  0xc0
#define WS_DB4_BASE_13  0xc4
#define WS_DB4_BASE_14  0xc8
#define WS_DB4_BASE_15  0xcc
#define WS_DB4_BASE_16  0xd0
#define WS_DB4_BASE_17  0xd4
#define WS_DB4_BASE_18  0xd8
#define WS_DB4_BASE_19  0xdc
#define WS_DB4_BASE_20  0xe0
#define WS_DB4_BASE_21  0xe4
#define WS_DB4_BASE_22  0xe8
#define WS_DB4_BASE_23  0xec
#define WS_DB4_BASE_24  0xf0
#define WS_DB4_BASE_25  0xf4
#define WS_DB4_BASE_26  0xf8
#define WS_DB4_BASE_27  0xfc
#define WS_DB4_BASE_28  0x100
#define WS_DB4_BASE_29  0x104
#define WS_DB4_BASE_30  0x108
#define WS_DB4_BASE_31  0x10c

#define BEL12_WS_DB4_23(base)       base + 0x00
#define BEL12_WS_DB4_23_OST_EMP_SMEM_LD_23_SHIFT 0
#define BEL12_WS_DB4_23_OST_EMP_SMEM_LD_23_MASK  0x00000001
#define BEL12_WS_DB4_23_OST_EMP_SMEM_ST_23_SHIFT 1
#define BEL12_WS_DB4_23_OST_EMP_SMEM_ST_23_MASK  0x00000002
#define BEL12_WS_DB4_23_OST_EMP_VMEM_LD_23_SHIFT 2
#define BEL12_WS_DB4_23_OST_EMP_VMEM_LD_23_MASK  0x00000004
#define BEL12_WS_DB4_23_OST_EMP_VMEM_ST_23_SHIFT 3
#define BEL12_WS_DB4_23_OST_EMP_VMEM_ST_23_MASK  0x00000008
#define BEL12_WS_DB4_23_OST_EMP_DSMLDST_23_SHIFT 4
#define BEL12_WS_DB4_23_OST_EMP_DSMLDST_23_MASK  0x00000010
#define BEL12_WS_DB4_23_OST_EMP_TMA_LD_23_SHIFT 5
#define BEL12_WS_DB4_23_OST_EMP_TMA_LD_23_MASK  0x00000020
#define BEL12_WS_DB4_23_OST_EMP_TMA_ST_23_SHIFT 6
#define BEL12_WS_DB4_23_OST_EMP_TMA_ST_23_MASK  0x00000040
#define BEL12_WS_DB4_23_OST_EMP_TMA_CP_23_SHIFT 7
#define BEL12_WS_DB4_23_OST_EMP_TMA_CP_23_MASK  0x00000080
#define BEL12_WS_DB4_23_OST_EMP_MBAR_23_SHIFT   8
#define BEL12_WS_DB4_23_OST_EMP_MBAR_23_MASK    0x00000100
#define BEL12_WS_DB4_23_OST_EMP_CONVMMA_23_SHIFT 9
#define BEL12_WS_DB4_23_OST_EMP_CONVMMA_23_MASK  0x00000200
#define BEL12_WS_DB4_23_OST_EMP_SFENBLK_23_SHIFT 10
#define BEL12_WS_DB4_23_OST_EMP_SFENBLK_23_MASK  0x00000400
#define BEL12_WS_DB4_23_OST_EMP_SFENGLB_23_SHIFT 11
#define BEL12_WS_DB4_23_OST_EMP_SFENGLB_23_MASK  0x00000800
#define BEL12_WS_DB4_23_OST_EMP_SDPFTCH_23_SHIFT 12
#define BEL12_WS_DB4_23_OST_EMP_SDPFTCH_23_MASK  0x00001000
#define BEL12_WS_DB4_23_OST_EMP_SWBINV_23_SHIFT 13
#define BEL12_WS_DB4_23_OST_EMP_SWBINV_23_MASK  0x00002000
#define BEL12_WS_DB4_23_OST_EMP_VFBLK_23_SHIFT  14
#define BEL12_WS_DB4_23_OST_EMP_VFBLK_23_MASK   0x00004000
#define BEL12_WS_DB4_23_OST_EMP_VFGLB_23_SHIFT  15
#define BEL12_WS_DB4_23_OST_EMP_VFGLB_23_MASK   0x00008000
#define BEL12_WS_DB4_23_OST_EMP_VDPFTCH_23_SHIFT 16
#define BEL12_WS_DB4_23_OST_EMP_VDPFTCH_23_MASK  0x00010000
#define BEL12_WS_DB4_23_OST_EMP_VWBINV_23_SHIFT 17
#define BEL12_WS_DB4_23_OST_EMP_VWBINV_23_MASK  0x00020000
#define BEL12_WS_DB4_23_RSV_DB4_23_SHIFT        18
#define BEL12_WS_DB4_23_RSV_DB4_23_MASK         0xfffc0000

#define WS_DB8_BASE_0   0x210
#define WS_DB8_BASE_1   0x214
#define WS_DB8_BASE_2   0x218
#define WS_DB8_BASE_3   0x21c
#define WS_DB8_BASE_4   0x220
#define WS_DB8_BASE_5   0x224
#define WS_DB8_BASE_6   0x228
#define WS_DB8_BASE_7   0x22c
#define WS_DB8_BASE_8   0x230
#define WS_DB8_BASE_9   0x234
#define WS_DB8_BASE_10  0x238
#define WS_DB8_BASE_11  0x23c
#define WS_DB8_BASE_12  0x240
#define WS_DB8_BASE_13  0x244
#define WS_DB8_BASE_14  0x248
#define WS_DB8_BASE_15  0x24c

#define BEL12_WS_DB8_9(base)       base + 0x00
#define BEL12_WS_DB8_9_SLOT_VLD_9_SHIFT          0
#define BEL12_WS_DB8_9_SLOT_VLD_9_MASK           0x00000001
#define BEL12_WS_DB8_9_SLOT_WARP_ID_9_SHIFT      1
#define BEL12_WS_DB8_9_SLOT_WARP_ID_9_MASK       0x0000000e
#define BEL12_WS_DB8_9_SLOT_INST_VLD_9_SHIFT     4
#define BEL12_WS_DB8_9_SLOT_INST_VLD_9_MASK      0x00000010
#define BEL12_WS_DB8_9_SLOT_IB_CREDIT_9_SHIFT    5
#define BEL12_WS_DB8_9_SLOT_IB_CREDIT_9_MASK     0x000001e0
#define BEL12_WS_DB8_9_SLOT_READ_INL0_9_SHIFT    9
#define BEL12_WS_DB8_9_SLOT_READ_INL0_9_MASK     0x00000200
#define BEL12_WS_DB8_9_SLOT_WAIT_SCTL_RTN_9_SHIFT 10
#define BEL12_WS_DB8_9_SLOT_WAIT_SCTL_RTN_9_MASK  0x00000400
#define BEL12_WS_DB8_9_SLOT_OCCP_TOUT_9_SHIFT    11
#define BEL12_WS_DB8_9_SLOT_OCCP_TOUT_9_MASK     0x00000800
#define BEL12_WS_DB8_9_SLOT_BRA_IN_PIPE_9_SHIFT  12
#define BEL12_WS_DB8_9_SLOT_BRA_IN_PIPE_9_MASK   0x00001000
#define BEL12_WS_DB8_9_SLOT_SEXIT_IN_PIPE_9_SHIFT 13
#define BEL12_WS_DB8_9_SLOT_SEXIT_IN_PIPE_9_MASK  0x00002000
#define BEL12_WS_DB8_9_SLOT_SCTL_IN_DEC_9_SHIFT  14
#define BEL12_WS_DB8_9_SLOT_SCTL_IN_DEC_9_MASK   0x00004000
#define BEL12_WS_DB8_9_SLOT_SWAIT_IN_DEC_9_SHIFT 15
#define BEL12_WS_DB8_9_SLOT_SWAIT_IN_DEC_9_MASK  0x00008000
#define BEL12_WS_DB8_9_RSV_DB8_9_SHIFT           16
#define BEL12_WS_DB8_9_RSV_DB8_9_MASK            0xffff0000

#define WS_DB14_BASE_0   0x400
#define WS_DB14_BASE_1   0x404
#define WS_DB14_BASE_2   0x408
#define WS_DB14_BASE_3   0x40c
#define WS_DB14_BASE_4   0x410
#define WS_DB14_BASE_5   0x414
#define WS_DB14_BASE_6   0x418
#define WS_DB14_BASE_7   0x41c
#define WS_DB14_BASE_8   0x420
#define WS_DB14_BASE_9   0x424
#define WS_DB14_BASE_10  0x428
#define WS_DB14_BASE_11  0x42c
#define WS_DB14_BASE_12  0x430
#define WS_DB14_BASE_13  0x434
#define WS_DB14_BASE_14  0x438
#define WS_DB14_BASE_15  0x43c
#define WS_DB14_BASE_16  0x440
#define WS_DB14_BASE_17  0x444
#define WS_DB14_BASE_18  0x448
#define WS_DB14_BASE_19  0x44c
#define WS_DB14_BASE_20  0x450
#define WS_DB14_BASE_21  0x454
#define WS_DB14_BASE_22  0x458
#define WS_DB14_BASE_23  0x45c
#define WS_DB14_BASE_24  0x460
#define WS_DB14_BASE_25  0x464
#define WS_DB14_BASE_26  0x468
#define WS_DB14_BASE_27  0x46c
#define WS_DB14_BASE_28  0x470
#define WS_DB14_BASE_29  0x474
#define WS_DB14_BASE_30  0x478
#define WS_DB14_BASE_31  0x47c

#define BEL12_WS_DB14_23(base)       base + 0x00
#define BEL12_WS_DB14_23_WARP_EXCP_STATUS_23_SHIFT 0
#define BEL12_WS_DB14_23_WARP_EXCP_STATUS_23_MASK  0x000fffff
#define BEL12_WS_DB14_23_RSV_DB14_23_SHIFT        20
#define BEL12_WS_DB14_23_RSV_DB14_23_MASK         0xfff00000

#define WS_DB5_BASE_0   0x110
#define WS_DB5_BASE_1   0x114
#define WS_DB5_BASE_2   0x118
#define WS_DB5_BASE_3   0x11c
#define WS_DB5_BASE_4   0x120
#define WS_DB5_BASE_5   0x124
#define WS_DB5_BASE_6   0x128
#define WS_DB5_BASE_7   0x12c
#define WS_DB5_BASE_8   0x130
#define WS_DB5_BASE_9   0x134
#define WS_DB5_BASE_10  0x138
#define WS_DB5_BASE_11  0x13c
#define WS_DB5_BASE_12  0x140
#define WS_DB5_BASE_13  0x144
#define WS_DB5_BASE_14  0x148
#define WS_DB5_BASE_15  0x14c

#define BEL12_WS_DB5_4(base)       base + 0x00
#define BEL12_WS_DB5_4_SMEM_LD_4_SHIFT 0
#define BEL12_WS_DB5_4_SMEM_LD_4_MASK  0x00000001
#define BEL12_WS_DB5_4_SMEM_ST_4_SHIFT 1
#define BEL12_WS_DB5_4_SMEM_ST_4_MASK  0x00000002
#define BEL12_WS_DB5_4_VMEM_LD_4_SHIFT 2
#define BEL12_WS_DB5_4_VMEM_LD_4_MASK  0x00000004
#define BEL12_WS_DB5_4_VMEM_ST_4_SHIFT 3
#define BEL12_WS_DB5_4_VMEM_ST_4_MASK  0x00000008
#define BEL12_WS_DB5_4_DSMLDST_4_SHIFT 4
#define BEL12_WS_DB5_4_DSMLDST_4_MASK  0x00000010
#define BEL12_WS_DB5_4_TMA_LD_4_SHIFT  5
#define BEL12_WS_DB5_4_TMA_LD_4_MASK   0x00000020
#define BEL12_WS_DB5_4_TMA_ST_4_SHIFT  6
#define BEL12_WS_DB5_4_TMA_ST_4_MASK   0x00000040
#define BEL12_WS_DB5_4_TMA_CP_4_SHIFT  7
#define BEL12_WS_DB5_4_TMA_CP_4_MASK   0x00000080
#define BEL12_WS_DB5_4_MBAR_4_SHIFT    8
#define BEL12_WS_DB5_4_MBAR_4_MASK     0x00000100
#define BEL12_WS_DB5_4_CONVMMA_4_SHIFT 9
#define BEL12_WS_DB5_4_CONVMMA_4_MASK  0x00000200
#define BEL12_WS_DB5_4_SFENBLK_4_SHIFT 10
#define BEL12_WS_DB5_4_SFENBLK_4_MASK  0x00000400
#define BEL12_WS_DB5_4_SFENGLB_4_SHIFT 11
#define BEL12_WS_DB5_4_SFENGLB_4_MASK  0x00000800
#define BEL12_WS_DB5_4_SPFTCH_4_SHIFT  12
#define BEL12_WS_DB5_4_SPFTCH_4_MASK   0x00001000
#define BEL12_WS_DB5_4_SWBINV_4_SHIFT  13
#define BEL12_WS_DB5_4_SWBINV_4_MASK   0x00002000
#define BEL12_WS_DB5_4_VFBLK_4_SHIFT   14
#define BEL12_WS_DB5_4_VFBLK_4_MASK    0x00004000
#define BEL12_WS_DB5_4_VFGLB_4_SHIFT   15
#define BEL12_WS_DB5_4_VFGLB_4_MASK    0x00008000
#define BEL12_WS_DB5_4_VPFTCH_4_SHIFT  16
#define BEL12_WS_DB5_4_VPFTCH_4_MASK   0x00010000
#define BEL12_WS_DB5_4_VWBINV_4_SHIFT  17
#define BEL12_WS_DB5_4_VWBINV_4_MASK   0x00020000
#define BEL12_WS_DB5_4_RSV_DB5_4_SHIFT 18
#define BEL12_WS_DB5_4_RSV_DB5_4_MASK  0xfffc0000

#define WS_DB15_BASE_0   0x480
#define WS_DB15_BASE_1   0x484
#define WS_DB15_BASE_2   0x488
#define WS_DB15_BASE_3   0x48c
#define WS_DB15_BASE_4   0x490
#define WS_DB15_BASE_5   0x494
#define WS_DB15_BASE_6   0x498
#define WS_DB15_BASE_7   0x49c
#define WS_DB15_BASE_8   0x4a0
#define WS_DB15_BASE_9   0x4a4
#define WS_DB15_BASE_10  0x4a8
#define WS_DB15_BASE_11  0x4ac
#define WS_DB15_BASE_12  0x4b0
#define WS_DB15_BASE_13  0x4b4
#define WS_DB15_BASE_14  0x4b8
#define WS_DB15_BASE_15  0x4bc

#define BEL12_WS_DB15_6(base)       base + 0x00
#define BEL12_WS_DB15_6_DEC_OOB_EXCP_6_SHIFT 0
#define BEL12_WS_DB15_6_DEC_OOB_EXCP_6_MASK  0x00000001
#define BEL12_WS_DB15_6_RSV_DB15_6_SHIFT    1
#define BEL12_WS_DB15_6_RSV_DB15_6_MASK     0xfffffffe

#define WS_DB9_BASE_0   0x250
#define WS_DB9_BASE_1   0x254
#define WS_DB9_BASE_2   0x258
#define WS_DB9_BASE_3   0x25c
#define WS_DB9_BASE_4   0x260
#define WS_DB9_BASE_5   0x264
#define WS_DB9_BASE_6   0x268
#define WS_DB9_BASE_7   0x26c
#define WS_DB9_BASE_8   0x270
#define WS_DB9_BASE_9   0x274
#define WS_DB9_BASE_10  0x278
#define WS_DB9_BASE_11  0x27c
#define WS_DB9_BASE_12  0x280
#define WS_DB9_BASE_13  0x284
#define WS_DB9_BASE_14  0x288
#define WS_DB9_BASE_15  0x28c

#define BEL12_WS_DB9_8(base)       base + 0x00
#define BEL12_WS_DB9_8_CHK_PSS_8_SHIFT        0
#define BEL12_WS_DB9_8_CHK_PSS_8_MASK         0x00000001
#define BEL12_WS_DB9_8_SWAIT_CHK_PSS_8_SHIFT  1
#define BEL12_WS_DB9_8_SWAIT_CHK_PSS_8_MASK   0x00000002
#define BEL12_WS_DB9_8_EXIT_CHK_PSS_8_SHIFT   2
#define BEL12_WS_DB9_8_EXIT_CHK_PSS_8_MASK    0x00000004
#define BEL12_WS_DB9_8_SNOP_CHK_PSS_8_SHIFT   3
#define BEL12_WS_DB9_8_SNOP_CHK_PSS_8_MASK    0x00000008
#define BEL12_WS_DB9_8_SCTL_CHK_PSS_8_SHIFT   4
#define BEL12_WS_DB9_8_SCTL_CHK_PSS_8_MASK    0x00000010
#define BEL12_WS_DB9_8_ISS_ST_CHK_PSS_8_SHIFT 5
#define BEL12_WS_DB9_8_ISS_ST_CHK_PSS_8_MASK  0x00000020
#define BEL12_WS_DB9_8_TENSOR_WAR_PSS_8_SHIFT 6
#define BEL12_WS_DB9_8_TENSOR_WAR_PSS_8_MASK  0x00000040
#define BEL12_WS_DB9_8_HINT_CHK_PSS_8_SHIFT   7
#define BEL12_WS_DB9_8_HINT_CHK_PSS_8_MASK    0x00000080
#define BEL12_WS_DB9_8_HINT_ENTRY_PSS_8_SHIFT 8
#define BEL12_WS_DB9_8_HINT_ENTRY_PSS_8_MASK  0x00000100
#define BEL12_WS_DB9_8_TMA_LD_LOCK_PSS_8_SHIFT 9
#define BEL12_WS_DB9_8_TMA_LD_LOCK_PSS_8_MASK  0x00000200
#define BEL12_WS_DB9_8_MT_OST_CHK_PSS_8_SHIFT 10
#define BEL12_WS_DB9_8_MT_OST_CHK_PSS_8_MASK  0x00000400
#define BEL12_WS_DB9_8_ISS_STATE_8_SHIFT      11
#define BEL12_WS_DB9_8_ISS_STATE_8_MASK       0x0001f800
#define BEL12_WS_DB9_8_SLEEPING_8_SHIFT       17
#define BEL12_WS_DB9_8_SLEEPING_8_MASK        0x00020000
#define BEL12_WS_DB9_8_BAR_BLOCKING_8_SHIFT   18
#define BEL12_WS_DB9_8_BAR_BLOCKING_8_MASK    0x00040000
#define BEL12_WS_DB9_8_SWAIT_BLK_8_SHIFT      19
#define BEL12_WS_DB9_8_SWAIT_BLK_8_MASK       0x00080000
#define BEL12_WS_DB9_8_ISS_PRI_AGE_8_SHIFT    20
#define BEL12_WS_DB9_8_ISS_PRI_AGE_8_MASK     0x00300000
#define BEL12_WS_DB9_8_ISS_PRI_KNL_8_SHIFT    22
#define BEL12_WS_DB9_8_ISS_PRI_KNL_8_MASK     0x00c00000
#define BEL12_WS_DB9_8_RSV_DB9_8_SHIFT        24
#define BEL12_WS_DB9_8_RSV_DB9_8_MASK         0xff000000

#define WS_DB11_BASE_0  0x2d0
#define WS_DB11_BASE_1  0x2d4

#define BEL12_WS_DB11(base)       base + 0x00
#define BEL12_WS_DB11_S0_PRI0_SLOT_ID_SHIFT 0
#define BEL12_WS_DB11_S0_PRI0_SLOT_ID_MASK  0x00000003
#define BEL12_WS_DB11_S0_PRI0_RSV_SHIFT     2
#define BEL12_WS_DB11_S0_PRI0_RSV_MASK      0x00000004
#define BEL12_WS_DB11_S0_PRI0_SLOT_VLD_SHIFT 3
#define BEL12_WS_DB11_S0_PRI0_SLOT_VLD_MASK  0x00000008
#define BEL12_WS_DB11_S0_PRI1_SLOT_ID_SHIFT 4
#define BEL12_WS_DB11_S0_PRI1_SLOT_ID_MASK  0x00000030
#define BEL12_WS_DB11_S0_PRI1_RSV_SHIFT     6
#define BEL12_WS_DB11_S0_PRI1_RSV_MASK      0x00000040
#define BEL12_WS_DB11_S0_PRI1_SLOT_VLD_SHIFT 7
#define BEL12_WS_DB11_S0_PRI1_SLOT_VLD_MASK  0x00000080
#define BEL12_WS_DB11_S0_PRI2_SLOT_ID_SHIFT 8
#define BEL12_WS_DB11_S0_PRI2_SLOT_ID_MASK  0x00000300
#define BEL12_WS_DB11_S0_PRI2_RSV_SHIFT     10
#define BEL12_WS_DB11_S0_PRI2_RSV_MASK      0x00000400
#define BEL12_WS_DB11_S0_PRI2_SLOT_VLD_SHIFT 11
#define BEL12_WS_DB11_S0_PRI2_SLOT_VLD_MASK  0x00000800
#define BEL12_WS_DB11_S0_PRI3_SLOT_ID_SHIFT 12
#define BEL12_WS_DB11_S0_PRI3_SLOT_ID_MASK  0x00003000
#define BEL12_WS_DB11_S0_PRI3_RSV_SHIFT     14
#define BEL12_WS_DB11_S0_PRI3_RSV_MASK      0x00004000
#define BEL12_WS_DB11_S0_PRI3_SLOT_VLD_SHIFT 15
#define BEL12_WS_DB11_S0_PRI3_SLOT_VLD_MASK  0x00008000
#define BEL12_WS_DB11_S1_PRI0_SLOT_ID_SHIFT 16
#define BEL12_WS_DB11_S1_PRI0_SLOT_ID_MASK  0x00030000
#define BEL12_WS_DB11_S1_PRI0_RSV_SHIFT     18
#define BEL12_WS_DB11_S1_PRI0_RSV_MASK      0x00040000
#define BEL12_WS_DB11_S1_PRI0_SLOT_VLD_SHIFT 19
#define BEL12_WS_DB11_S1_PRI0_SLOT_VLD_MASK  0x00080000
#define BEL12_WS_DB11_S1_PRI1_SLOT_ID_SHIFT 20
#define BEL12_WS_DB11_S1_PRI1_SLOT_ID_MASK  0x00300000
#define BEL12_WS_DB11_S1_PRI1_RSV_SHIFT     22
#define BEL12_WS_DB11_S1_PRI1_RSV_MASK      0x00400000
#define BEL12_WS_DB11_S1_PRI1_SLOT_VLD_SHIFT 23
#define BEL12_WS_DB11_S1_PRI1_SLOT_VLD_MASK  0x00800000
#define BEL12_WS_DB11_S1_PRI2_SLOT_ID_SHIFT 24
#define BEL12_WS_DB11_S1_PRI2_SLOT_ID_MASK  0x03000000
#define BEL12_WS_DB11_S1_PRI2_RSV_SHIFT     26
#define BEL12_WS_DB11_S1_PRI2_RSV_MASK      0x04000000
#define BEL12_WS_DB11_S1_PRI2_SLOT_VLD_SHIFT 27
#define BEL12_WS_DB11_S1_PRI2_SLOT_VLD_MASK  0x08000000
#define BEL12_WS_DB11_S1_PRI3_SLOT_ID_SHIFT 28
#define BEL12_WS_DB11_S1_PRI3_SLOT_ID_MASK  0x30000000
#define BEL12_WS_DB11_S1_PRI3_RSV_SHIFT     30
#define BEL12_WS_DB11_S1_PRI3_RSV_MASK      0x40000000
#define BEL12_WS_DB11_S1_PRI3_SLOT_VLD_SHIFT 31
#define BEL12_WS_DB11_S1_PRI3_SLOT_VLD_MASK  0x80000000

#define WS_DB16_BASE_0   0x4c0
#define WS_DB16_BASE_1   0x4c4
#define WS_DB16_BASE_2   0x4c8
#define WS_DB16_BASE_3   0x4cc
#define WS_DB16_BASE_4   0x4d0
#define WS_DB16_BASE_5   0x4d4
#define WS_DB16_BASE_6   0x4d8
#define WS_DB16_BASE_7   0x4dc
#define WS_DB16_BASE_8   0x4e0
#define WS_DB16_BASE_9   0x4e4
#define WS_DB16_BASE_10  0x4e8
#define WS_DB16_BASE_11  0x4ec
#define WS_DB16_BASE_12  0x4f0
#define WS_DB16_BASE_13  0x4f4
#define WS_DB16_BASE_14  0x4f8
#define WS_DB16_BASE_15  0x4fc

#define BEL12_WS_DB16_7(base)       base + 0x00

#define WS_DB6_BASE_0   0x150
#define WS_DB6_BASE_1   0x154
#define WS_DB6_BASE_2   0x158
#define WS_DB6_BASE_3   0x15c
#define WS_DB6_BASE_4   0x160
#define WS_DB6_BASE_5   0x164
#define WS_DB6_BASE_6   0x168
#define WS_DB6_BASE_7   0x16c
#define WS_DB6_BASE_8   0x170
#define WS_DB6_BASE_9   0x174
#define WS_DB6_BASE_10  0x178
#define WS_DB6_BASE_11  0x17c
#define WS_DB6_BASE_12  0x180
#define WS_DB6_BASE_13  0x184
#define WS_DB6_BASE_14  0x188
#define WS_DB6_BASE_15  0x18c
#define WS_DB6_BASE_16  0x190
#define WS_DB6_BASE_17  0x194
#define WS_DB6_BASE_18  0x198
#define WS_DB6_BASE_19  0x19c
#define WS_DB6_BASE_20  0x1a0
#define WS_DB6_BASE_21  0x1a4
#define WS_DB6_BASE_22  0x1a8
#define WS_DB6_BASE_23  0x1ac
#define WS_DB6_BASE_24  0x1b0
#define WS_DB6_BASE_25  0x1b4
#define WS_DB6_BASE_26  0x1b8
#define WS_DB6_BASE_27  0x1bc
#define WS_DB6_BASE_28  0x1c0
#define WS_DB6_BASE_29  0x1c4
#define WS_DB6_BASE_30  0x1c8
#define WS_DB6_BASE_31  0x1cc

#define BEL12_WS_DB6_20(base)       base + 0x00

#define WS_DB7_BASE_0   0x1d0
#define WS_DB7_BASE_1   0x1d4
#define WS_DB7_BASE_2   0x1d8
#define WS_DB7_BASE_3   0x1dc
#define WS_DB7_BASE_4   0x1e0
#define WS_DB7_BASE_5   0x1e4
#define WS_DB7_BASE_6   0x1e8
#define WS_DB7_BASE_7   0x1ec
#define WS_DB7_BASE_8   0x1f0
#define WS_DB7_BASE_9   0x1f4
#define WS_DB7_BASE_10  0x1f8
#define WS_DB7_BASE_11  0x1fc
#define WS_DB7_BASE_12  0x200
#define WS_DB7_BASE_13  0x204
#define WS_DB7_BASE_14  0x208
#define WS_DB7_BASE_15  0x20c

#define BEL12_WS_DB7_2(base)       base + 0x00

#define WS_DB10_BASE_0   0x290
#define WS_DB10_BASE_1   0x294
#define WS_DB10_BASE_2   0x298
#define WS_DB10_BASE_3   0x29c
#define WS_DB10_BASE_4   0x2a0
#define WS_DB10_BASE_5   0x2a4
#define WS_DB10_BASE_6   0x2a8
#define WS_DB10_BASE_7   0x2ac
#define WS_DB10_BASE_8   0x2b0
#define WS_DB10_BASE_9   0x2b4
#define WS_DB10_BASE_10  0x2b8
#define WS_DB10_BASE_11  0x2bc
#define WS_DB10_BASE_12  0x2c0
#define WS_DB10_BASE_13  0x2c4
#define WS_DB10_BASE_14  0x2c8
#define WS_DB10_BASE_15  0x2cc

#define BEL12_WS_DB10_9(base)       base + 0x00
#define BEL12_WS_DB10_9_IS_VALID_9_SHIFT  0
#define BEL12_WS_DB10_9_IS_VALID_9_MASK   0x00000001
#define BEL12_WS_DB10_9_IS_SWAIT_9_SHIFT  1
#define BEL12_WS_DB10_9_IS_SWAIT_9_MASK   0x00000002
#define BEL12_WS_DB10_9_IS_SEXIT_9_SHIFT  2
#define BEL12_WS_DB10_9_IS_SEXIT_9_MASK   0x00000004
#define BEL12_WS_DB10_9_IS_SNOP_9_SHIFT   3
#define BEL12_WS_DB10_9_IS_SNOP_9_MASK    0x00000008
#define BEL12_WS_DB10_9_IS_SALU_9_SHIFT   4
#define BEL12_WS_DB10_9_IS_SALU_9_MASK    0x00000010
#define BEL12_WS_DB10_9_IS_SCTL_9_SHIFT   5
#define BEL12_WS_DB10_9_IS_SCTL_9_MASK    0x00000020
#define BEL12_WS_DB10_9_IS_VALU_9_SHIFT   6
#define BEL12_WS_DB10_9_IS_VALU_9_MASK    0x00000040
#define BEL12_WS_DB10_9_IS_FMA_9_SHIFT    7
#define BEL12_WS_DB10_9_IS_FMA_9_MASK     0x00000080
#define BEL12_WS_DB10_9_IS_CLA_9_SHIFT    8
#define BEL12_WS_DB10_9_IS_CLA_9_MASK     0x00000100
#define BEL12_WS_DB10_9_IS_SLS_9_SHIFT    9
#define BEL12_WS_DB10_9_IS_SLS_9_MASK     0x00000200
#define BEL12_WS_DB10_9_IS_VMEM_9_SHIFT   10
#define BEL12_WS_DB10_9_IS_VMEM_9_MASK    0x00000400
#define BEL12_WS_DB10_9_IS_DSMEM_9_SHIFT  11
#define BEL12_WS_DB10_9_IS_DSMEM_9_MASK   0x00000800
#define BEL12_WS_DB10_9_IS_MBAR_9_SHIFT   12
#define BEL12_WS_DB10_9_IS_MBAR_9_MASK    0x00001000
#define BEL12_WS_DB10_9_IS_TCONV_9_SHIFT  13
#define BEL12_WS_DB10_9_IS_TCONV_9_MASK   0x00002000
#define BEL12_WS_DB10_9_IS_TMM_9_SHIFT    14
#define BEL12_WS_DB10_9_IS_TMM_9_MASK     0x00004000
#define BEL12_WS_DB10_9_IS_TMA_LD_9_SHIFT 15
#define BEL12_WS_DB10_9_IS_TMA_LD_9_MASK  0x00008000
#define BEL12_WS_DB10_9_IS_TMA_ST_9_SHIFT 16
#define BEL12_WS_DB10_9_IS_TMA_ST_9_MASK  0x00010000
#define BEL12_WS_DB10_9_IS_TMA_CP_9_SHIFT 17
#define BEL12_WS_DB10_9_IS_TMA_CP_9_MASK  0x00020000
#define BEL12_WS_DB10_9_IS_TMA_RLS_9_SHIFT 18
#define BEL12_WS_DB10_9_IS_TMA_RLS_9_MASK  0x00040000
#define BEL12_WS_DB10_9_RSV_DB10_9_SHIFT  19
#define BEL12_WS_DB10_9_RSV_DB10_9_MASK   0xfff80000

#define WS_DB3_BASE_0   0x10
#define WS_DB3_BASE_1   0x14
#define WS_DB3_BASE_2   0x18
#define WS_DB3_BASE_3   0x1c
#define WS_DB3_BASE_4   0x20
#define WS_DB3_BASE_5   0x24
#define WS_DB3_BASE_6   0x28
#define WS_DB3_BASE_7   0x2c
#define WS_DB3_BASE_8   0x30
#define WS_DB3_BASE_9   0x34
#define WS_DB3_BASE_10  0x38
#define WS_DB3_BASE_11  0x3c
#define WS_DB3_BASE_12  0x40
#define WS_DB3_BASE_13  0x44
#define WS_DB3_BASE_14  0x48
#define WS_DB3_BASE_15  0x4c
#define WS_DB3_BASE_16  0x50
#define WS_DB3_BASE_17  0x54
#define WS_DB3_BASE_18  0x58
#define WS_DB3_BASE_19  0x5c
#define WS_DB3_BASE_20  0x60
#define WS_DB3_BASE_21  0x64
#define WS_DB3_BASE_22  0x68
#define WS_DB3_BASE_23  0x6c
#define WS_DB3_BASE_24  0x70
#define WS_DB3_BASE_25  0x74
#define WS_DB3_BASE_26  0x78
#define WS_DB3_BASE_27  0x7c
#define WS_DB3_BASE_28  0x80
#define WS_DB3_BASE_29  0x84
#define WS_DB3_BASE_30  0x88
#define WS_DB3_BASE_31  0x8c

#define BEL12_WS_DB3_4(base)       base + 0x00
#define BEL12_WS_DB3_4_WARP_VLD_4_SHIFT           0
#define BEL12_WS_DB3_4_WARP_VLD_4_MASK            0x00000001
#define BEL12_WS_DB3_4_WARP_ISSUE_STATE_4_SHIFT   1
#define BEL12_WS_DB3_4_WARP_ISSUE_STATE_4_MASK    0x0000007e
#define BEL12_WS_DB3_4_WARP_INSTR_STATE_4_SHIFT   7
#define BEL12_WS_DB3_4_WARP_INSTR_STATE_4_MASK    0x00000380
#define BEL12_WS_DB3_4_WARP_WORKING_FLAG_4_SHIFT  10
#define BEL12_WS_DB3_4_WARP_WORKING_FLAG_4_MASK   0x00000400
#define BEL12_WS_DB3_4_WARP_BAR_BLOCKING_4_SHIFT  11
#define BEL12_WS_DB3_4_WARP_BAR_BLOCKING_4_MASK   0x00000800
#define BEL12_WS_DB3_4_WARP_SWAIT_BLOCKING_4_SHIFT 12
#define BEL12_WS_DB3_4_WARP_SWAIT_BLOCKING_4_MASK  0x00001000
#define BEL12_WS_DB3_4_WARP_SLEEPING_4_SHIFT      13
#define BEL12_WS_DB3_4_WARP_SLEEPING_4_MASK       0x00002000
#define BEL12_WS_DB3_4_WARP_TMA_SEQ_STALL_4_SHIFT 14
#define BEL12_WS_DB3_4_WARP_TMA_SEQ_STALL_4_MASK  0x00004000
#define BEL12_WS_DB3_4_WARP_TMA_SEQ_LOCK_4_SHIFT  15
#define BEL12_WS_DB3_4_WARP_TMA_SEQ_LOCK_4_MASK   0x00008000
#define BEL12_WS_DB3_4_WARP_BRA_IN_PIPE_4_SHIFT   16
#define BEL12_WS_DB3_4_WARP_BRA_IN_PIPE_4_MASK    0x00010000
#define BEL12_WS_DB3_4_WARP_SEXIT_IN_PIPE_4_SHIFT 17
#define BEL12_WS_DB3_4_WARP_SEXIT_IN_PIPE_4_MASK  0x00020000
#define BEL12_WS_DB3_4_WARP_KERNEL_PRI_4_SHIFT    18
#define BEL12_WS_DB3_4_WARP_KERNEL_PRI_4_MASK     0x000c0000
#define BEL12_WS_DB3_4_WARP_SLOT_ID_4_SHIFT       20
#define BEL12_WS_DB3_4_WARP_SLOT_ID_4_MASK        0x00300000
#define BEL12_WS_DB3_4_WARP_VALU_OST_DONE_4_SHIFT 22
#define BEL12_WS_DB3_4_WARP_VALU_OST_DONE_4_MASK  0x00400000
#define BEL12_WS_DB3_4_RSV_DB3_4_SHIFT            23
#define BEL12_WS_DB3_4_RSV_DB3_4_MASK             0x00800000
#define BEL12_WS_DB3_4_WARP_DISP_ID_4_SHIFT       24
#define BEL12_WS_DB3_4_WARP_DISP_ID_4_MASK        0xff000000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel12_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ws_busy            :  1;
        unsigned int ws_se_init_srf_req :  1;
        unsigned int ws_se_init_srf_gnt :  1;
        unsigned int init_warp_id       :  5;
        unsigned int sreg_num           :  7;
        unsigned int thdblk_dim_en      :  1;
        unsigned int thd0_idx_en        :  1;
        unsigned int thdblk_idx_x_en    :  1;
        unsigned int thdblk_idx_y_en    :  1;
        unsigned int thdblk_idx_z_en    :  1;
        unsigned int prvt_base_en       :  1;
        unsigned int grid_id_en         :  1;
        unsigned int rsv_db0            : 10;
    } reg;
} bel12_ws_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slot_cl_map_vld  : 16;
        unsigned int l0i_mif_crdt_cnt :  4;
        unsigned int l0i_mif_otsd_cnt :  7;
        unsigned int l0i_busy         :  1;
        unsigned int rsv_db1          :  4;
    } reg;
} bel12_ws_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int warp_msg_credit    :  3;
        unsigned int sctl_msg_fifo0_emp :  1;
        unsigned int sctl_msg_fifo1_emp :  1;
        unsigned int warp_done_flag_or  :  1;
        unsigned int warp_excp_flag_or  :  1;
        unsigned int rsv_db2            : 25;
    } reg;
} bel12_ws_db2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sls0_credit_num   :  4;
        unsigned int sls1_credit_num   :  4;
        unsigned int sls2_credit_num   :  4;
        unsigned int sls3_credit_num   :  4;
        unsigned int vmem01_credit_num :  5;
        unsigned int vmem23_credit_num :  5;
        unsigned int dsm23_crd_num     :  5;
        unsigned int rsv_db12          :  1;
    } reg;
} bel12_ws_db12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm01_crd_num  :  5;
        unsigned int rsv_db13       :  3;
        unsigned int mbar01_crd_num :  4;
        unsigned int mbar23_crd_num :  4;
        unsigned int aie_credit_num :  4;
        unsigned int tma_ld_crd_num :  4;
        unsigned int tma_st_crd_num :  4;
        unsigned int tma_cp_crd_num :  4;
    } reg;
} bel12_ws_db13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel12_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ost_emp_smem_ld :  1;
        unsigned int ost_emp_smem_st :  1;
        unsigned int ost_emp_vmem_ld :  1;
        unsigned int ost_emp_vmem_st :  1;
        unsigned int ost_emp_dsmldst :  1;
        unsigned int ost_emp_tma_ld  :  1;
        unsigned int ost_emp_tma_st  :  1;
        unsigned int ost_emp_tma_cp  :  1;
        unsigned int ost_emp_mbar    :  1;
        unsigned int ost_emp_convmma :  1;
        unsigned int ost_emp_sfenblk :  1;
        unsigned int ost_emp_sfenglb :  1;
        unsigned int ost_emp_sdpftch :  1;
        unsigned int ost_emp_swbinv  :  1;
        unsigned int ost_emp_vfblk   :  1;
        unsigned int ost_emp_vfglb   :  1;
        unsigned int ost_emp_vdpftch :  1;
        unsigned int ost_emp_vwbinv  :  1;
        unsigned int rsv_db4         : 14;
    } reg;
} bel12_ws_db4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slot_vld           :  1;
        unsigned int slot_warp_id       :  3;
        unsigned int slot_inst_vld      :  1;
        unsigned int slot_ib_credit     :  4;
        unsigned int slot_read_inl0     :  1;
        unsigned int slot_wait_sctl_rtn :  1;
        unsigned int slot_occp_tout     :  1;
        unsigned int slot_bra_in_pipe   :  1;
        unsigned int slot_sexit_in_pipe :  1;
        unsigned int slot_sctl_in_dec   :  1;
        unsigned int slot_swait_in_dec  :  1;
        unsigned int rsv_db8            : 16;
    } reg;
} bel12_ws_db8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int warp_excp_status : 20;
        unsigned int rsv_db14         : 12;
    } reg;
} bel12_ws_db14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smem_ld    :  1;
        unsigned int smem_st    :  1;
        unsigned int vmem_ld    :  1;
        unsigned int vmem_st    :  1;
        unsigned int dsmldst    :  1;
        unsigned int tma_ld     :  1;
        unsigned int tma_st     :  1;
        unsigned int tma_cp     :  1;
        unsigned int mbar       :  1;
        unsigned int convmma    :  1;
        unsigned int sfenblk    :  1;
        unsigned int sfenglb    :  1;
        unsigned int spftch     :  1;
        unsigned int swbinv     :  1;
        unsigned int vfblk      :  1;
        unsigned int vfglb      :  1;
        unsigned int vpftch     :  1;
        unsigned int vwbinv     :  1;
        unsigned int rsv_db5    : 14;
    } reg;
} bel12_ws_db5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dec_oob_excp :  1;
        unsigned int rsv_db15     : 31;
    } reg;
} bel12_ws_db15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int chk_pss         :  1;
        unsigned int swait_chk_pss   :  1;
        unsigned int exit_chk_pss    :  1;
        unsigned int snop_chk_pss    :  1;
        unsigned int sctl_chk_pss    :  1;
        unsigned int iss_st_chk_pss  :  1;
        unsigned int tensor_war_pss  :  1;
        unsigned int hint_chk_pss    :  1;
        unsigned int hint_entry_pss  :  1;
        unsigned int tma_ld_lock_pss :  1;
        unsigned int mt_ost_chk_pss  :  1;
        unsigned int iss_state       :  6;
        unsigned int sleeping        :  1;
        unsigned int bar_blocking    :  1;
        unsigned int swait_blk       :  1;
        unsigned int iss_pri_age     :  2;
        unsigned int iss_pri_knl     :  2;
        unsigned int rsv_db9         :  8;
    } reg;
} bel12_ws_db9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int s0_pri0_slot_id  :  2;
        unsigned int s0_pri0_rsv      :  1;
        unsigned int s0_pri0_slot_vld :  1;
        unsigned int s0_pri1_slot_id  :  2;
        unsigned int s0_pri1_rsv      :  1;
        unsigned int s0_pri1_slot_vld :  1;
        unsigned int s0_pri2_slot_id  :  2;
        unsigned int s0_pri2_rsv      :  1;
        unsigned int s0_pri2_slot_vld :  1;
        unsigned int s0_pri3_slot_id  :  2;
        unsigned int s0_pri3_rsv      :  1;
        unsigned int s0_pri3_slot_vld :  1;
        unsigned int s1_pri0_slot_id  :  2;
        unsigned int s1_pri0_rsv      :  1;
        unsigned int s1_pri0_slot_vld :  1;
        unsigned int s1_pri1_slot_id  :  2;
        unsigned int s1_pri1_rsv      :  1;
        unsigned int s1_pri1_slot_vld :  1;
        unsigned int s1_pri2_slot_id  :  2;
        unsigned int s1_pri2_rsv      :  1;
        unsigned int s1_pri2_slot_vld :  1;
        unsigned int s1_pri3_slot_id  :  2;
        unsigned int s1_pri3_rsv      :  1;
        unsigned int s1_pri3_slot_vld :  1;
    } reg;
} bel12_ws_db11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dec_excp_pc : 32;
    } reg;
} bel12_ws_db16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int warp_read_pc : 32;
    } reg;
} bel12_ws_db6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slot_cur_pc : 32;
    } reg;
} bel12_ws_db7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int is_valid   :  1;
        unsigned int is_swait   :  1;
        unsigned int is_sexit   :  1;
        unsigned int is_snop    :  1;
        unsigned int is_salu    :  1;
        unsigned int is_sctl    :  1;
        unsigned int is_valu    :  1;
        unsigned int is_fma     :  1;
        unsigned int is_cla     :  1;
        unsigned int is_sls     :  1;
        unsigned int is_vmem    :  1;
        unsigned int is_dsmem   :  1;
        unsigned int is_mbar    :  1;
        unsigned int is_tconv   :  1;
        unsigned int is_tmm     :  1;
        unsigned int is_tma_ld  :  1;
        unsigned int is_tma_st  :  1;
        unsigned int is_tma_cp  :  1;
        unsigned int is_tma_rls :  1;
        unsigned int rsv_db10   : 13;
    } reg;
} bel12_ws_db10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int warp_vld            :  1;
        unsigned int warp_issue_state    :  6;
        unsigned int warp_instr_state    :  3;
        unsigned int warp_working_flag   :  1;
        unsigned int warp_bar_blocking   :  1;
        unsigned int warp_swait_blocking :  1;
        unsigned int warp_sleeping       :  1;
        unsigned int warp_tma_seq_stall  :  1;
        unsigned int warp_tma_seq_lock   :  1;
        unsigned int warp_bra_in_pipe    :  1;
        unsigned int warp_sexit_in_pipe  :  1;
        unsigned int warp_kernel_pri     :  2;
        unsigned int warp_slot_id        :  2;
        unsigned int warp_valu_ost_done  :  1;
        unsigned int rsv_db3             :  1;
        unsigned int warp_disp_id        :  8;
    } reg;
} bel12_ws_db3_t;

#endif
