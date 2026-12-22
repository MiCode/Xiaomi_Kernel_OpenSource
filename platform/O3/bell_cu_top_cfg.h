/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for bell_cu_top_cfg
 *
 */

#ifndef __BELL_CU_TOP_CFG_REGIF_H__
#define __BELL_CU_TOP_CFG_REGIF_H__

#define BEL05_HEAD                      0x0000
#define BEL05_TBS_AUTO_CG_EN            0x0004
#define BEL05_TBS_AUTO_CG_EN_TBS_CG_DISABLE_SHIFT            0
#define BEL05_TBS_AUTO_CG_EN_TBS_CG_DISABLE_MASK             0x00000001
#define BEL05_TBS_AUTO_CG_EN_TBS_RESERVED_0_SHIFT            1
#define BEL05_TBS_AUTO_CG_EN_TBS_RESERVED_0_MASK             0xfffffffe
#define BEL05_L1D_AUTO_CG_EN            0x0400
#define BEL05_L1D_AUTO_CG_EN_L1D_CG_DISABLE_SHIFT            0
#define BEL05_L1D_AUTO_CG_EN_L1D_CG_DISABLE_MASK             0x00000001
#define BEL05_L1D_AUTO_CG_EN_L1D_C0_CG_DISABLE_SHIFT         1
#define BEL05_L1D_AUTO_CG_EN_L1D_C0_CG_DISABLE_MASK          0x00000002
#define BEL05_L1D_AUTO_CG_EN_L1D_C1_CG_DISABLE_SHIFT         2
#define BEL05_L1D_AUTO_CG_EN_L1D_C1_CG_DISABLE_MASK          0x00000004
#define BEL05_L1D_AUTO_CG_EN_L1D_C2_CG_DISABLE_SHIFT         3
#define BEL05_L1D_AUTO_CG_EN_L1D_C2_CG_DISABLE_MASK          0x00000008
#define BEL05_L1D_AUTO_CG_EN_L1D_C3_CG_DISABLE_SHIFT         4
#define BEL05_L1D_AUTO_CG_EN_L1D_C3_CG_DISABLE_MASK          0x00000010
#define BEL05_L1D_AUTO_CG_EN_L1D_D0_CG_DISABLE_SHIFT         5
#define BEL05_L1D_AUTO_CG_EN_L1D_D0_CG_DISABLE_MASK          0x00000020
#define BEL05_L1D_AUTO_CG_EN_L1D_D1_CG_DISABLE_SHIFT         6
#define BEL05_L1D_AUTO_CG_EN_L1D_D1_CG_DISABLE_MASK          0x00000040
#define BEL05_L1D_AUTO_CG_EN_L1D_SLS_CG_DISABLE_SHIFT        7
#define BEL05_L1D_AUTO_CG_EN_L1D_SLS_CG_DISABLE_MASK         0x00000080
#define BEL05_L1D_AUTO_CG_EN_L1D_VLS_CG_DISABLE_SHIFT        8
#define BEL05_L1D_AUTO_CG_EN_L1D_VLS_CG_DISABLE_MASK         0x00000100
#define BEL05_L1D_AUTO_CG_EN_L1D_RESERVED_0_SHIFT            9
#define BEL05_L1D_AUTO_CG_EN_L1D_RESERVED_0_MASK             0xfffffe00
#define BEL05_L1D_CHICKEN_BITS          0x0404
#define BEL05_L1D_CHICKEN_BITS_HASH_DISABLE_SHIFT            0
#define BEL05_L1D_CHICKEN_BITS_HASH_DISABLE_MASK             0x00000001
#define BEL05_L1D_CHICKEN_BITS_ST_DEFER_EVT_SHIFT            1
#define BEL05_L1D_CHICKEN_BITS_ST_DEFER_EVT_MASK             0x00000002
#define BEL05_L1D_CHICKEN_BITS_OOO_DIFF_MAST_SHIFT           2
#define BEL05_L1D_CHICKEN_BITS_OOO_DIFF_MAST_MASK            0x00000004
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_MOM_SHIFT              3
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_MOM_MASK               0x00000008
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_MOH_SHIFT              4
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_MOH_MASK               0x00000010
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_HOH_SHIFT              5
#define BEL05_L1D_CHICKEN_BITS_OOO_CA_HOH_MASK               0x00000020
#define BEL05_L1D_CHICKEN_BITS_LD_DEFER_EVT_SHIFT            6
#define BEL05_L1D_CHICKEN_BITS_LD_DEFER_EVT_MASK             0x00000040
#define BEL05_L1D_CHICKEN_BITS_L1_CCTL_WOF_SHIFT             7
#define BEL05_L1D_CHICKEN_BITS_L1_CCTL_WOF_MASK              0x00000080
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_F_SHIFT           8
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_F_MASK            0x00000100
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_C2_SHIFT          9
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_C2_MASK           0x00000200
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_C1_SHIFT          10
#define BEL05_L1D_CHICKEN_BITS_IS_SYNC_ALW_C1_MASK           0x00000400
#define BEL05_L1D_CHICKEN_BITS_GT_SYNC_ALW_SHIFT             11
#define BEL05_L1D_CHICKEN_BITS_GT_SYNC_ALW_MASK              0x00000800
#define BEL05_L1D_CHICKEN_BITS_FAST_RTN_SS_SHIFT             12
#define BEL05_L1D_CHICKEN_BITS_FAST_RTN_SS_MASK              0x00001000
#define BEL05_L1D_CHICKEN_BITS_FAST_RTN_BS_SHIFT             13
#define BEL05_L1D_CHICKEN_BITS_FAST_RTN_BS_MASK              0x00002000
#define BEL05_L1D_CHICKEN_BITS_MASK_MODE_SHIFT               14
#define BEL05_L1D_CHICKEN_BITS_MASK_MODE_MASK                0x00004000
#define BEL05_L1D_CHICKEN_BITS_INIT_MODE_SHIFT               15
#define BEL05_L1D_CHICKEN_BITS_INIT_MODE_MASK                0x00008000
#define BEL05_L1D_CHICKEN_BITS_FLUSH_MODE_SHIFT              16
#define BEL05_L1D_CHICKEN_BITS_FLUSH_MODE_MASK               0x00010000
#define BEL05_L1D_CHICKEN_BITS_HIT_MODE_SHIFT                17
#define BEL05_L1D_CHICKEN_BITS_HIT_MODE_MASK                 0x00020000
#define BEL05_L1D_CHICKEN_BITS_SC_MODE0_SHIFT                18
#define BEL05_L1D_CHICKEN_BITS_SC_MODE0_MASK                 0x00040000
#define BEL05_L1D_CHICKEN_BITS_SC_MODE1_SHIFT                19
#define BEL05_L1D_CHICKEN_BITS_SC_MODE1_MASK                 0x00080000
#define BEL05_L1D_CHICKEN_BITS_THRPT_MODE_SHIFT              20
#define BEL05_L1D_CHICKEN_BITS_THRPT_MODE_MASK               0x00f00000
#define BEL05_L1D_CHICKEN_BITS_SEC_MODE_SHIFT                24
#define BEL05_L1D_CHICKEN_BITS_SEC_MODE_MASK                 0x01000000
#define BEL05_L1D_CHICKEN_BITS_L1D_RESERVED_1_SHIFT          25
#define BEL05_L1D_CHICKEN_BITS_L1D_RESERVED_1_MASK           0xfe000000
#define BEL05_VLSU_CHICKEN_BITS         0x0800
#define BEL05_VLSU_CHICKEN_BITS_VLSU_VMEM_CG_DISABLE_SHIFT   0
#define BEL05_VLSU_CHICKEN_BITS_VLSU_VMEM_CG_DISABLE_MASK    0x00000001
#define BEL05_VLSU_CHICKEN_BITS_VLSU_DSM_CG_DISABLE_SHIFT    1
#define BEL05_VLSU_CHICKEN_BITS_VLSU_DSM_CG_DISABLE_MASK     0x00000002
#define BEL05_VLSU_CHICKEN_BITS_VLSU_MBAR_CG_DISABLE_SHIFT   2
#define BEL05_VLSU_CHICKEN_BITS_VLSU_MBAR_CG_DISABLE_MASK    0x00000004
#define BEL05_VLSU_CHICKEN_BITS_VLSU_MISC_CG_DISABLE_SHIFT   3
#define BEL05_VLSU_CHICKEN_BITS_VLSU_MISC_CG_DISABLE_MASK    0x00000008
#define BEL05_VLSU_CHICKEN_BITS_VMEM_SPLIT_BUBBLE_SHIFT      4
#define BEL05_VLSU_CHICKEN_BITS_VMEM_SPLIT_BUBBLE_MASK       0x00000010
#define BEL05_VLSU_CHICKEN_BITS_VLSU_RESERVED1_SHIFT         5
#define BEL05_VLSU_CHICKEN_BITS_VLSU_RESERVED1_MASK          0xffffffe0
#define BEL05_SDP_AUTO_CG_EN            0x0c00
#define BEL05_SDP_AUTO_CG_EN_SDP_ATCG_DISABLE_SHIFT          0
#define BEL05_SDP_AUTO_CG_EN_SDP_ATCG_DISABLE_MASK           0x00000001
#define BEL05_SDP_AUTO_CG_EN_SDP_RESERVED_0_SHIFT            1
#define BEL05_SDP_AUTO_CG_EN_SDP_RESERVED_0_MASK             0xfffffffe
#define BEL05_TMA_AUTO_CG_EN            0x1000
#define BEL05_TMA_AUTO_CG_EN_LD_ATCG_DISABLE_SHIFT           0
#define BEL05_TMA_AUTO_CG_EN_LD_ATCG_DISABLE_MASK            0x00000001
#define BEL05_TMA_AUTO_CG_EN_ST_ATCG_DISABLE_SHIFT           1
#define BEL05_TMA_AUTO_CG_EN_ST_ATCG_DISABLE_MASK            0x00000002
#define BEL05_TMA_AUTO_CG_EN_CP_ATCG_DISABLE_SHIFT           2
#define BEL05_TMA_AUTO_CG_EN_CP_ATCG_DISABLE_MASK            0x00000004
#define BEL05_TMA_AUTO_CG_EN_TMA_RESERVED_0_SHIFT            3
#define BEL05_TMA_AUTO_CG_EN_TMA_RESERVED_0_MASK             0xfffffff8
#define BEL05_WD_AUTO_CG_EN             0x1004
#define BEL05_WD_AUTO_CG_EN_WD_ATCG_DISABLE_SHIFT            0
#define BEL05_WD_AUTO_CG_EN_WD_ATCG_DISABLE_MASK             0x00000001
#define BEL05_WD_AUTO_CG_EN_WD_RESERVED_0_SHIFT              1
#define BEL05_WD_AUTO_CG_EN_WD_RESERVED_0_MASK               0xfffffffe
#define BEL05_MIF_AUTO_CG_EN            0x1400
#define BEL05_MIF_AUTO_CG_EN_MIF_ATCG_DISABLE_SHIFT          0
#define BEL05_MIF_AUTO_CG_EN_MIF_ATCG_DISABLE_MASK           0x00000001
#define BEL05_MIF_AUTO_CG_EN_MIF_RESERVED_0_SHIFT            1
#define BEL05_MIF_AUTO_CG_EN_MIF_RESERVED_0_MASK             0xfffffffe
#define BEL05_MIF_OTS                   0x1404
#define BEL05_MIF_OTS_RD_OTS_SHIFT                           0
#define BEL05_MIF_OTS_RD_OTS_MASK                            0x0000ffff
#define BEL05_MIF_OTS_WR_OTS_SHIFT                           16
#define BEL05_MIF_OTS_WR_OTS_MASK                            0xffff0000
#define BEL05_MIF_QOS                   0x1408
#define BEL05_MIF_QOS_L0I0_QOS_SHIFT                         0
#define BEL05_MIF_QOS_L0I0_QOS_MASK                          0x0000000f
#define BEL05_MIF_QOS_L0I1_QOS_SHIFT                         4
#define BEL05_MIF_QOS_L0I1_QOS_MASK                          0x000000f0
#define BEL05_MIF_QOS_TMAR_QOS_SHIFT                         8
#define BEL05_MIF_QOS_TMAR_QOS_MASK                          0x00000f00
#define BEL05_MIF_QOS_TMAW_QOS_SHIFT                         12
#define BEL05_MIF_QOS_TMAW_QOS_MASK                          0x0000f000
#define BEL05_MIF_QOS_L1D0_QOS_SHIFT                         16
#define BEL05_MIF_QOS_L1D0_QOS_MASK                          0x000f0000
#define BEL05_MIF_QOS_L1D1_QOS_SHIFT                         20
#define BEL05_MIF_QOS_L1D1_QOS_MASK                          0x00f00000
#define BEL05_MIF_QOS_PCB_QOS_SHIFT                          24
#define BEL05_MIF_QOS_PCB_QOS_MASK                           0x0f000000
#define BEL05_MIF_QOS_QOS_RSV_SHIFT                          28
#define BEL05_MIF_QOS_QOS_RSV_MASK                           0xf0000000
#define BEL05_MIF_BYPASS_L2C_FORCE      0x140c
#define BEL05_MIF_BYPASS_L2C_FORCE_BYPASS_L2C_FORCE_SHIFT    0
#define BEL05_MIF_BYPASS_L2C_FORCE_BYPASS_L2C_FORCE_MASK     0x00000001
#define BEL05_MIF_BYPASS_L2C_FORCE_ADDR_CHK_DIS_SHIFT        1
#define BEL05_MIF_BYPASS_L2C_FORCE_ADDR_CHK_DIS_MASK         0x00000002
#define BEL05_MIF_BYPASS_L2C_FORCE_MIF_RESERVED_2_SHIFT      2
#define BEL05_MIF_BYPASS_L2C_FORCE_MIF_RESERVED_2_MASK       0xfffffffc
#define BEL05_MIF_PBHA_0                0x1410
#define BEL05_MIF_PBHA_1                0x1414
#define BEL05_MIF_PBHA_2                0x1418
#define BEL05_MIF_PBHA_3                0x141c
#define BEL05_MIF_TC                    0x1420
#define BEL05_MIF_TC_TC_INS_SHIFT                            0
#define BEL05_MIF_TC_TC_INS_MASK                             0x0000000f
#define BEL05_MIF_TC_TC_L2C_SHIFT                            4
#define BEL05_MIF_TC_TC_L2C_MASK                             0x000000f0
#define BEL05_MIF_TC_TC_L2B_SHIFT                            8
#define BEL05_MIF_TC_TC_L2B_MASK                             0x00000f00
#define BEL05_MIF_TC_TC_DDR_SHIFT                            12
#define BEL05_MIF_TC_TC_DDR_MASK                             0x0000f000
#define BEL05_MIF_TC_TC_RSV_SHIFT                            16
#define BEL05_MIF_TC_TC_RSV_MASK                             0xffff0000
#define BEL05_MIF_ACTIVE_CTL            0x1424
#define BEL05_MIF_ACTIVE_CTL_ACT_EN_SHIFT                    0
#define BEL05_MIF_ACTIVE_CTL_ACT_EN_MASK                     0x00000001
#define BEL05_MIF_ACTIVE_CTL_URG_EN_SHIFT                    1
#define BEL05_MIF_ACTIVE_CTL_URG_EN_MASK                     0x00000002
#define BEL05_MIF_ACTIVE_CTL_CBUSY_EN_SHIFT                  2
#define BEL05_MIF_ACTIVE_CTL_CBUSY_EN_MASK                   0x00000004
#define BEL05_MIF_ACTIVE_CTL_ACT_SCALE_SHIFT                 3
#define BEL05_MIF_ACTIVE_CTL_ACT_SCALE_MASK                  0x00000038
#define BEL05_MIF_ACTIVE_CTL_ACT_SAT_SHIFT                   6
#define BEL05_MIF_ACTIVE_CTL_ACT_SAT_MASK                    0x003fffc0
#define BEL05_MIF_ACTIVE_CTL_ACT_RSV_SHIFT                   22
#define BEL05_MIF_ACTIVE_CTL_ACT_RSV_MASK                    0xffc00000
#define BEL05_MIF_STATIC_CTL            0x1428
#define BEL05_MIF_STATIC_CTL_STA_EN_SHIFT                    0
#define BEL05_MIF_STATIC_CTL_STA_EN_MASK                     0x00000001
#define BEL05_MIF_STATIC_CTL_STA_TGT_SEL_SHIFT               1
#define BEL05_MIF_STATIC_CTL_STA_TGT_SEL_MASK                0x00000002
#define BEL05_MIF_STATIC_CTL_STA_SCALE_SHIFT                 2
#define BEL05_MIF_STATIC_CTL_STA_SCALE_MASK                  0x0000001c
#define BEL05_MIF_STATIC_CTL_STA_SAT_SHIFT                   5
#define BEL05_MIF_STATIC_CTL_STA_SAT_MASK                    0x001fffe0
#define BEL05_MIF_STATIC_CTL_STA_RSV_SHIFT                   21
#define BEL05_MIF_STATIC_CTL_STA_RSV_MASK                    0xffe00000
#define BEL05_MIF_BW_TGTS_0             0x142c
#define BEL05_MIF_BW_TGTS_0_BW_TGT_1_SHIFT                   0
#define BEL05_MIF_BW_TGTS_0_BW_TGT_1_MASK                    0x0000ffff
#define BEL05_MIF_BW_TGTS_0_BW_TGT_2_SHIFT                   16
#define BEL05_MIF_BW_TGTS_0_BW_TGT_2_MASK                    0xffff0000
#define BEL05_MIF_BW_TGTS_1             0x1430
#define BEL05_MIF_BW_TGTS_1_BW_TGT_3_SHIFT                   0
#define BEL05_MIF_BW_TGTS_1_BW_TGT_3_MASK                    0x0000ffff
#define BEL05_MIF_BW_TGTS_1_BW_TGT_4_SHIFT                   16
#define BEL05_MIF_BW_TGTS_1_BW_TGT_4_MASK                    0xffff0000
#define BEL05_MIF_BW_TGTS_2             0x1434
#define BEL05_MIF_BW_TGTS_2_BW_TGT_5_SHIFT                   0
#define BEL05_MIF_BW_TGTS_2_BW_TGT_5_MASK                    0x0000ffff
#define BEL05_MIF_BW_TGTS_2_BW_TGT_6_SHIFT                   16
#define BEL05_MIF_BW_TGTS_2_BW_TGT_6_MASK                    0xffff0000
#define BEL05_MIF_BW_TGTS_3             0x1438
#define BEL05_MIF_BW_TGTS_3_BW_TGT_7_SHIFT                   0
#define BEL05_MIF_BW_TGTS_3_BW_TGT_7_MASK                    0x0000ffff
#define BEL05_MIF_BW_TGTS_3_BW_TGT_RSV_SHIFT                 16
#define BEL05_MIF_BW_TGTS_3_BW_TGT_RSV_MASK                  0xffff0000
#define BEL05_MIF_OTS_TGTS_0            0x143c
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_1_SHIFT                 0
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_1_MASK                  0x000000ff
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_2_SHIFT                 8
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_2_MASK                  0x0000ff00
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_3_SHIFT                 16
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_3_MASK                  0x00ff0000
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_4_SHIFT                 24
#define BEL05_MIF_OTS_TGTS_0_OTS_TGT_4_MASK                  0xff000000
#define BEL05_MIF_OTS_TGTS_1            0x1440
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_5_SHIFT                 0
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_5_MASK                  0x000000ff
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_6_SHIFT                 8
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_6_MASK                  0x0000ff00
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_7_SHIFT                 16
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_7_MASK                  0x00ff0000
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_RSV_SHIFT               24
#define BEL05_MIF_OTS_TGTS_1_OTS_TGT_RSV_MASK                0xff000000
#define BEL05_DSMEM_SRAM_MODE           0x1800
#define BEL05_DSMEM_SRAM_MODE_DSMEM_SIZE_TYPE_SHIFT          0
#define BEL05_DSMEM_SRAM_MODE_DSMEM_SIZE_TYPE_MASK           0x00000003
#define BEL05_DSMEM_SRAM_MODE_L1B_RESERVED_0_SHIFT           2
#define BEL05_DSMEM_SRAM_MODE_L1B_RESERVED_0_MASK            0xfffffffc
#define BEL05_L1B_AUTO_CG_EN            0x1804
#define BEL05_L1B_AUTO_CG_EN_L1B_CG_DISABLE_SHIFT            0
#define BEL05_L1B_AUTO_CG_EN_L1B_CG_DISABLE_MASK             0x00000001
#define BEL05_L1B_AUTO_CG_EN_L1B_RESERVED_1_SHIFT            1
#define BEL05_L1B_AUTO_CG_EN_L1B_RESERVED_1_MASK             0xfffffffe
#define BEL05_MATRIX_AUTO_CG_EN         0x1c00
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_TOP_CG_DISABLE_SHIFT  0
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_TOP_CG_DISABLE_MASK   0x00000001
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_MAC0_CG_DISABLE_SHIFT 1
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_MAC0_CG_DISABLE_MASK  0x00000002
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_MAC1_CG_DISABLE_SHIFT 2
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_MAC1_CG_DISABLE_MASK  0x00000004
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_A_DAT_CG_DISABLE_SHIFT 3
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_A_DAT_CG_DISABLE_MASK  0x00000008
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_M16_CG_DISABLE_SHIFT  4
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_M16_CG_DISABLE_MASK   0x00000010
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_RESERVED_0_SHIFT      5
#define BEL05_MATRIX_AUTO_CG_EN_MATRIX_RESERVED_0_MASK       0xffffffe0
#define BEL05_MBAR_TMO_CFG              0x2000
#define BEL05_MBAR_RTY_CFG              0x2004
#define BEL05_MBAR_CHICKEN_BITS         0x2008
#define BEL05_MBAR_CHICKEN_BITS_MBC_OFF_SHIFT                0
#define BEL05_MBAR_CHICKEN_BITS_MBC_OFF_MASK                 0x00000001
#define BEL05_MBAR_CHICKEN_BITS_TWB_OFF_SHIFT                1
#define BEL05_MBAR_CHICKEN_BITS_TWB_OFF_MASK                 0x00000002
#define BEL05_MBAR_CHICKEN_BITS_MBAR_CG_DISABLE_SHIFT        2
#define BEL05_MBAR_CHICKEN_BITS_MBAR_CG_DISABLE_MASK         0x00000004
#define BEL05_MBAR_CHICKEN_BITS_MBAR_RESERVED_SHIFT          3
#define BEL05_MBAR_CHICKEN_BITS_MBAR_RESERVED_MASK           0xfffffff8
#define BEL05_AILS_AUTO_CG_EN           0x2400
#define BEL05_AILS_AUTO_CG_EN_ALL_ATCG_DISABLE_SHIFT         0
#define BEL05_AILS_AUTO_CG_EN_ALL_ATCG_DISABLE_MASK          0x00000001
#define BEL05_AILS_AUTO_CG_EN_ELW_ATCG_DISABLE_SHIFT         1
#define BEL05_AILS_AUTO_CG_EN_ELW_ATCG_DISABLE_MASK          0x00000002
#define BEL05_AILS_AUTO_CG_EN_PARAM_ATCG_DISABLE_SHIFT       2
#define BEL05_AILS_AUTO_CG_EN_PARAM_ATCG_DISABLE_MASK        0x00000004
#define BEL05_AILS_AUTO_CG_EN_AILS_RESERVED_0_SHIFT          3
#define BEL05_AILS_AUTO_CG_EN_AILS_RESERVED_0_MASK           0xfffffff8
#define BEL05_AISEQ_AUTO_CG_EN          0x2800
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_ATCG_DISABLE_SHIFT      0
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_ATCG_DISABLE_MASK       0x00000001
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_REUSE_DIS_SHIFT         1
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_REUSE_DIS_MASK          0x00000002
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_RESERVED_0_SHIFT        2
#define BEL05_AISEQ_AUTO_CG_EN_AISEQ_RESERVED_0_MASK         0xfffffffc
#define BEL05_AISEQ_PI_ENABLE           0x2804
#define BEL05_AISEQ_PI_ENABLE_AISEQ_PI_EN_SHIFT              0
#define BEL05_AISEQ_PI_ENABLE_AISEQ_PI_EN_MASK               0x00000001
#define BEL05_AISEQ_PI_ENABLE_AISEQ_RESERVED_1_SHIFT         1
#define BEL05_AISEQ_PI_ENABLE_AISEQ_RESERVED_1_MASK          0xfffffffe
#define BEL05_AISEQ_PI_THRES            0x280c
#define BEL05_TAIL                      0x2c00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel05_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbs_cg_disable :  1;
        unsigned int tbs_reserved_0 : 31;
    } reg;
} bel05_tbs_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1d_cg_disable     :  1;
        unsigned int l1d_c0_cg_disable  :  1;
        unsigned int l1d_c1_cg_disable  :  1;
        unsigned int l1d_c2_cg_disable  :  1;
        unsigned int l1d_c3_cg_disable  :  1;
        unsigned int l1d_d0_cg_disable  :  1;
        unsigned int l1d_d1_cg_disable  :  1;
        unsigned int l1d_sls_cg_disable :  1;
        unsigned int l1d_vls_cg_disable :  1;
        unsigned int l1d_reserved_0     : 23;
    } reg;
} bel05_l1d_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hash_disable   :  1;
        unsigned int st_defer_evt   :  1;
        unsigned int ooo_diff_mast  :  1;
        unsigned int ooo_ca_mom     :  1;
        unsigned int ooo_ca_moh     :  1;
        unsigned int ooo_ca_hoh     :  1;
        unsigned int ld_defer_evt   :  1;
        unsigned int l1_cctl_wof    :  1;
        unsigned int is_sync_alw_f  :  1;
        unsigned int is_sync_alw_c2 :  1;
        unsigned int is_sync_alw_c1 :  1;
        unsigned int gt_sync_alw    :  1;
        unsigned int fast_rtn_ss    :  1;
        unsigned int fast_rtn_bs    :  1;
        unsigned int mask_mode      :  1;
        unsigned int init_mode      :  1;
        unsigned int flush_mode     :  1;
        unsigned int hit_mode       :  1;
        unsigned int sc_mode0       :  1;
        unsigned int sc_mode1       :  1;
        unsigned int thrpt_mode     :  4;
        unsigned int sec_mode       :  1;
        unsigned int l1d_reserved_1 :  7;
    } reg;
} bel05_l1d_chicken_bits_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vlsu_vmem_cg_disable :  1;
        unsigned int vlsu_dsm_cg_disable  :  1;
        unsigned int vlsu_mbar_cg_disable :  1;
        unsigned int vlsu_misc_cg_disable :  1;
        unsigned int vmem_split_bubble    :  1;
        unsigned int vlsu_reserved1       : 27;
    } reg;
} bel05_vlsu_chicken_bits_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdp_atcg_disable :  1;
        unsigned int sdp_reserved_0   : 31;
    } reg;
} bel05_sdp_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld_atcg_disable :  1;
        unsigned int st_atcg_disable :  1;
        unsigned int cp_atcg_disable :  1;
        unsigned int tma_reserved_0  : 29;
    } reg;
} bel05_tma_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wd_atcg_disable :  1;
        unsigned int wd_reserved_0   : 31;
    } reg;
} bel05_wd_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mif_atcg_disable :  1;
        unsigned int mif_reserved_0   : 31;
    } reg;
} bel05_mif_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_ots     : 16;
        unsigned int wr_ots     : 16;
    } reg;
} bel05_mif_ots_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l0i0_qos   :  4;
        unsigned int l0i1_qos   :  4;
        unsigned int tmar_qos   :  4;
        unsigned int tmaw_qos   :  4;
        unsigned int l1d0_qos   :  4;
        unsigned int l1d1_qos   :  4;
        unsigned int pcb_qos    :  4;
        unsigned int qos_rsv    :  4;
    } reg;
} bel05_mif_qos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_l2c_force :  1;
        unsigned int addr_chk_dis     :  1;
        unsigned int mif_reserved_2   : 30;
    } reg;
} bel05_mif_bypass_l2c_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pbha_entry_0_7 : 32;
    } reg;
} bel05_mif_pbha_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pbha_entry_8_15 : 32;
    } reg;
} bel05_mif_pbha_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pbha_entry_16_23 : 32;
    } reg;
} bel05_mif_pbha_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pbha_entry_24_31 : 32;
    } reg;
} bel05_mif_pbha_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tc_ins     :  4;
        unsigned int tc_l2c     :  4;
        unsigned int tc_l2b     :  4;
        unsigned int tc_ddr     :  4;
        unsigned int tc_rsv     : 16;
    } reg;
} bel05_mif_tc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int act_en     :  1;
        unsigned int urg_en     :  1;
        unsigned int cbusy_en   :  1;
        unsigned int act_scale  :  3;
        unsigned int act_sat    : 16;
        unsigned int act_rsv    : 10;
    } reg;
} bel05_mif_active_ctl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sta_en      :  1;
        unsigned int sta_tgt_sel :  1;
        unsigned int sta_scale   :  3;
        unsigned int sta_sat     : 16;
        unsigned int sta_rsv     : 11;
    } reg;
} bel05_mif_static_ctl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_tgt_1   : 16;
        unsigned int bw_tgt_2   : 16;
    } reg;
} bel05_mif_bw_tgts_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_tgt_3   : 16;
        unsigned int bw_tgt_4   : 16;
    } reg;
} bel05_mif_bw_tgts_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_tgt_5   : 16;
        unsigned int bw_tgt_6   : 16;
    } reg;
} bel05_mif_bw_tgts_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bw_tgt_7   : 16;
        unsigned int bw_tgt_rsv : 16;
    } reg;
} bel05_mif_bw_tgts_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ots_tgt_1  :  8;
        unsigned int ots_tgt_2  :  8;
        unsigned int ots_tgt_3  :  8;
        unsigned int ots_tgt_4  :  8;
    } reg;
} bel05_mif_ots_tgts_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ots_tgt_5   :  8;
        unsigned int ots_tgt_6   :  8;
        unsigned int ots_tgt_7   :  8;
        unsigned int ots_tgt_rsv :  8;
    } reg;
} bel05_mif_ots_tgts_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsmem_size_type :  2;
        unsigned int l1b_reserved_0  : 30;
    } reg;
} bel05_dsmem_sram_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1b_cg_disable :  1;
        unsigned int l1b_reserved_1 : 31;
    } reg;
} bel05_l1b_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int matrix_top_cg_disable   :  1;
        unsigned int matrix_mac0_cg_disable  :  1;
        unsigned int matrix_mac1_cg_disable  :  1;
        unsigned int matrix_a_dat_cg_disable :  1;
        unsigned int matrix_m16_cg_disable   :  1;
        unsigned int matrix_reserved_0       : 27;
    } reg;
} bel05_matrix_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbar_out_time : 32;
    } reg;
} bel05_mbar_tmo_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbar_rty_time : 32;
    } reg;
} bel05_mbar_rty_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mbc_off         :  1;
        unsigned int twb_off         :  1;
        unsigned int mbar_cg_disable :  1;
        unsigned int mbar_reserved   : 29;
    } reg;
} bel05_mbar_chicken_bits_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int all_atcg_disable   :  1;
        unsigned int elw_atcg_disable   :  1;
        unsigned int param_atcg_disable :  1;
        unsigned int ails_reserved_0    : 29;
    } reg;
} bel05_ails_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aiseq_atcg_disable :  1;
        unsigned int aiseq_reuse_dis    :  1;
        unsigned int aiseq_reserved_0   : 30;
    } reg;
} bel05_aiseq_auto_cg_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aiseq_pi_en      :  1;
        unsigned int aiseq_reserved_1 : 31;
    } reg;
} bel05_aiseq_pi_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int threshold  : 32;
    } reg;
} bel05_aiseq_pi_thres_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel05_tail_t;

#endif
