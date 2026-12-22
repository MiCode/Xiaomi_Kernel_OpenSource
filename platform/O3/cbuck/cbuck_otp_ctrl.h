/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for otp_ctrl
 *
 */

#ifndef __CBUCK_OTP_CTRL_REGIF_H__
#define __CBUCK_OTP_CTRL_REGIF_H__

#define CBUCK_OTP_CTRL_SW_OTP_PROG_EN                     0x0600
#define CBUCK_OTP_CTRL_SW_OTP_PROG_EN_SW_OTP_PROG_EN_SHIFT                     0
#define CBUCK_OTP_CTRL_SW_OTP_PROG_EN_SW_OTP_PROG_EN_MASK                      0x00000001
#define CBUCK_OTP_CTRL_SW_OTP_RD_EN                       0x0601
#define CBUCK_OTP_CTRL_SW_OTP_RD_EN_SW_OTP_RD_EN_SHIFT                         0
#define CBUCK_OTP_CTRL_SW_OTP_RD_EN_SW_OTP_RD_EN_MASK                          0x00000001
#define CBUCK_OTP_CTRL_SW_OTP_RW_DLEN                     0x0602
#define CBUCK_OTP_CTRL_SW_OTP_RW_ADDR                     0x0603
#define CBUCK_OTP_CTRL_SW_OTP_TEST_MODE                   0x0604
#define CBUCK_OTP_CTRL_SW_OTP_TEST_MODE_SW_OTP_TEST_MODE_SHIFT                 0
#define CBUCK_OTP_CTRL_SW_OTP_TEST_MODE_SW_OTP_TEST_MODE_MASK                  0x00000001
#define CBUCK_OTP_CTRL_SW_OTP_PPROG                       0x0605
#define CBUCK_OTP_CTRL_SW_OTP_PPROG_SW_OTP1_PPROG_SHIFT                        0
#define CBUCK_OTP_CTRL_SW_OTP_PPROG_SW_OTP1_PPROG_MASK                         0x00000001
#define CBUCK_OTP_CTRL_SW_OTP_PPROG_SW_OTP2_PPROG_SHIFT                        1
#define CBUCK_OTP_CTRL_SW_OTP_PPROG_SW_OTP2_PPROG_MASK                         0x00000002
#define CBUCK_OTP_CTRL_SW_OTP_REG_PRETUNE                 0x0606
#define CBUCK_OTP_CTRL_DEBUG1_REG                         0x0607
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_LOAD_DONE_SHIFT                          0
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_LOAD_DONE_MASK                           0x00000001
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_REG_WEN_VLD_SHIFT                        1
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_REG_WEN_VLD_MASK                         0x00000002
#define CBUCK_OTP_CTRL_DEBUG1_REG_HW_OTP_REG_WEN_VLD_SHIFT                     2
#define CBUCK_OTP_CTRL_DEBUG1_REG_HW_OTP_REG_WEN_VLD_MASK                      0x00000004
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_PTM_SHIFT                                3
#define CBUCK_OTP_CTRL_DEBUG1_REG_OTP_PTM_MASK                                 0x00000018
#define CBUCK_OTP_CTRL_DEBUG1_REG_FSM_SHIFT                                    5
#define CBUCK_OTP_CTRL_DEBUG1_REG_FSM_MASK                                     0x00000060
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG                  0x0608
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG_REJECT_STATUS1_SHIFT                  0
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG_REJECT_STATUS2_SHIFT                  1
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG_REJECT_STATUS3_SHIFT                  2
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG_REJECT_STATUS4_SHIFT                  3
#define CBUCK_OTP_CTRL_REJECT_STATUS_REG_REJECT_STATUS5_SHIFT                  4
#define CBUCK_OTP_CTRL_OTP_TIME_OUT_EVT_REG               0x0609
#define CBUCK_OTP_CTRL_OTP_TIME_OUT_EVT_REG_OTP_TIME_OUT_EVT_SHIFT             0
#define CBUCK_OTP_CTRL_DONE_REG                           0x060a
#define CBUCK_OTP_CTRL_DONE_REG_OTP_SW_PROG_DONE_SHIFT                         0
#define CBUCK_OTP_CTRL_DONE_REG_OTP_SW_PROG_DONE_MASK                          0x00000001
#define CBUCK_OTP_CTRL_DONE_REG_OTP_SW_RD_DONE_SHIFT                           1
#define CBUCK_OTP_CTRL_DONE_REG_OTP_SW_RD_DONE_MASK                            0x00000002
#define CBUCK_OTP_CTRL_OTP_FLAG_DIGITAL_REG               0x060b
#define CBUCK_OTP_CTRL_OTP_FLAG_DIGITAL_REG_OTP_FLAG_DIGITAL_SHIFT             0
#define CBUCK_OTP_CTRL_OTP_FLAG_DIGITAL_REG_OTP_FLAG_DIGITAL_MASK              0x00000001
#define CBUCK_OTP_CTRL_INTF_SPMI_SLAVE_ID_REG             0x060c
#define CBUCK_OTP_CTRL_INTF_SPMI_SLAVE_ID_REG_INTF_SPMI_SLAVE_ID_SHIFT         0
#define CBUCK_OTP_CTRL_INTF_SPMI_SLAVE_ID_REG_INTF_SPMI_SLAVE_ID_MASK          0x00000003
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_FAIL_EVT_REG         0x060d
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_FAIL_EVT_REG_SLAVE_ID_LOCK_FAIL_EVT_SHIFT 0
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_SUC_TP_REG           0x060e
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_SUC_TP_REG_SLAVE_ID_LOCK_SUC_SHIFT        0
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_SUC_TP_REG_SLAVE_ID_LOCK_SUC_MASK         0x00000001
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_SUC_TP_REG_SLAVE_ID_LOCK_TP_SHIFT         1
#define CBUCK_OTP_CTRL_SLAVE_ID_LOCK_SUC_TP_REG_SLAVE_ID_LOCK_TP_MASK          0x00000002
#define CBUCK_OTP_CTRL_OTP_REG0                           0x0700
#define CBUCK_OTP_CTRL_OTP_REG1                           0x0701
#define CBUCK_OTP_CTRL_OTP_REG2                           0x0702
#define CBUCK_OTP_CTRL_OTP_REG3                           0x0703
#define CBUCK_OTP_CTRL_OTP_REG4                           0x0704
#define CBUCK_OTP_CTRL_OTP_REG5                           0x0705
#define CBUCK_OTP_CTRL_OTP_REG6                           0x0706
#define CBUCK_OTP_CTRL_OTP_REG7                           0x0707
#define CBUCK_OTP_CTRL_OTP_REG8                           0x0708
#define CBUCK_OTP_CTRL_OTP_REG9                           0x0709
#define CBUCK_OTP_CTRL_OTP_REG10                          0x070a
#define CBUCK_OTP_CTRL_OTP_REG11                          0x070b
#define CBUCK_OTP_CTRL_OTP_REG12                          0x070c
#define CBUCK_OTP_CTRL_OTP_REG13                          0x070d
#define CBUCK_OTP_CTRL_OTP_REG14                          0x070e
#define CBUCK_OTP_CTRL_OTP_REG15                          0x070f
#define CBUCK_OTP_CTRL_OTP_REG16                          0x0710
#define CBUCK_OTP_CTRL_OTP_REG17                          0x0711
#define CBUCK_OTP_CTRL_OTP_REG18                          0x0712
#define CBUCK_OTP_CTRL_OTP_REG19                          0x0713
#define CBUCK_OTP_CTRL_OTP_REG20                          0x0714
#define CBUCK_OTP_CTRL_OTP_REG21                          0x0715
#define CBUCK_OTP_CTRL_OTP_REG22                          0x0716
#define CBUCK_OTP_CTRL_OTP_REG23                          0x0717
#define CBUCK_OTP_CTRL_OTP_REG24                          0x0718
#define CBUCK_OTP_CTRL_OTP_REG25                          0x0719
#define CBUCK_OTP_CTRL_OTP_REG26                          0x071a
#define CBUCK_OTP_CTRL_OTP_REG27                          0x071b
#define CBUCK_OTP_CTRL_OTP_REG28                          0x071c
#define CBUCK_OTP_CTRL_OTP_REG29                          0x071d
#define CBUCK_OTP_CTRL_OTP_REG30                          0x071e
#define CBUCK_OTP_CTRL_OTP_REG31                          0x071f
#define CBUCK_OTP_CTRL_OTP_REG32                          0x0720
#define CBUCK_OTP_CTRL_OTP_REG33                          0x0721
#define CBUCK_OTP_CTRL_OTP_REG34                          0x0722
#define CBUCK_OTP_CTRL_OTP_REG35                          0x0723
#define CBUCK_OTP_CTRL_OTP_REG36                          0x0724
#define CBUCK_OTP_CTRL_OTP_REG37                          0x0725
#define CBUCK_OTP_CTRL_OTP_REG38                          0x0726
#define CBUCK_OTP_CTRL_OTP_REG39                          0x0727
#define CBUCK_OTP_CTRL_OTP_REG40                          0x0728
#define CBUCK_OTP_CTRL_OTP_REG41                          0x0729
#define CBUCK_OTP_CTRL_OTP_REG42                          0x072a
#define CBUCK_OTP_CTRL_OTP_REG43                          0x072b
#define CBUCK_OTP_CTRL_OTP_REG44                          0x072c
#define CBUCK_OTP_CTRL_OTP_REG45                          0x072d
#define CBUCK_OTP_CTRL_OTP_REG46                          0x072e
#define CBUCK_OTP_CTRL_OTP_REG47                          0x072f
#define CBUCK_OTP_CTRL_OTP_REG48                          0x0730
#define CBUCK_OTP_CTRL_OTP_REG49                          0x0731
#define CBUCK_OTP_CTRL_OTP_REG50                          0x0732
#define CBUCK_OTP_CTRL_OTP_REG51                          0x0733
#define CBUCK_OTP_CTRL_OTP_REG52                          0x0734
#define CBUCK_OTP_CTRL_OTP_REG53                          0x0735
#define CBUCK_OTP_CTRL_OTP_REG54                          0x0736
#define CBUCK_OTP_CTRL_OTP_REG55                          0x0737
#define CBUCK_OTP_CTRL_OTP_REG55_OTP_B6_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG55_OTP_B6_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG55_OTP_B6_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG55_OTP_B6_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG56                          0x0738
#define CBUCK_OTP_CTRL_OTP_REG56_OTP_B5_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG56_OTP_B5_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG56_OTP_B5_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG56_OTP_B5_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG57                          0x0739
#define CBUCK_OTP_CTRL_OTP_REG57_OTP_B4_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG57_OTP_B4_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG57_OTP_B4_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG57_OTP_B4_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG58                          0x073a
#define CBUCK_OTP_CTRL_OTP_REG58_OTP_B3_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG58_OTP_B3_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG58_OTP_B3_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG58_OTP_B3_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG59                          0x073b
#define CBUCK_OTP_CTRL_OTP_REG59_OTP_B2_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG59_OTP_B2_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG59_OTP_B2_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG59_OTP_B2_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG60                          0x073c
#define CBUCK_OTP_CTRL_OTP_REG60_OTP_B1_SLOT_SHIFT                             0
#define CBUCK_OTP_CTRL_OTP_REG60_OTP_B1_SLOT_MASK                              0x00000007
#define CBUCK_OTP_CTRL_OTP_REG60_OTP_B1_VSET_SHIFT                             3
#define CBUCK_OTP_CTRL_OTP_REG60_OTP_B1_VSET_MASK                              0x000000f8
#define CBUCK_OTP_CTRL_OTP_REG61                          0x073d
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B3_PON_EN_SHIFT                           0
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B3_PON_EN_MASK                            0x00000001
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B4_PON_EN_SHIFT                           1
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B4_PON_EN_MASK                            0x00000002
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B5_PON_EN_SHIFT                           2
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B5_PON_EN_MASK                            0x00000004
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B6_PON_EN_SHIFT                           3
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_B6_PON_EN_MASK                            0x00000008
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_REG_SPMI_SLAVE_ID_SHIFT                   4
#define CBUCK_OTP_CTRL_OTP_REG61_OTP_REG_SPMI_SLAVE_ID_MASK                    0x000000f0
#define CBUCK_OTP_CTRL_OTP_REG62                          0x073e
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_DVS_FLAG_SHIFT                            0
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_DVS_FLAG_MASK                             0x00000001
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_DVS_RESULT_SHIFT                          1
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_DVS_RESULT_MASK                           0x00000002
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP3_PASSFLAG_SHIFT                        2
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP3_PASSFLAG_MASK                         0x00000004
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP2_PASSFLAG_SHIFT                        3
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP2_PASSFLAG_MASK                         0x00000008
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP1_PASSFLAG_SHIFT                        4
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_CP1_PASSFLAG_MASK                         0x00000010
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_SLAVE_ID_LOCK_TIME_SHIFT                  5
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_SLAVE_ID_LOCK_TIME_MASK                   0x00000020
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_B1_PON_EN_SHIFT                           6
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_B1_PON_EN_MASK                            0x00000040
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_B2_PON_EN_SHIFT                           7
#define CBUCK_OTP_CTRL_OTP_REG62_OTP_B2_PON_EN_MASK                            0x00000080
#define CBUCK_OTP_CTRL_OTP_LOTID1_2_REG                   0x073f
#define CBUCK_OTP_CTRL_OTP_LOTID1_2_REG_OTP_LOTID1_SHIFT                       0
#define CBUCK_OTP_CTRL_OTP_LOTID1_2_REG_OTP_LOTID1_MASK                        0x0000003f
#define CBUCK_OTP_CTRL_OTP_LOTID1_2_REG_OTP_LOTID2_1_0_SHIFT                   6
#define CBUCK_OTP_CTRL_OTP_LOTID1_2_REG_OTP_LOTID2_1_0_MASK                    0x000000c0
#define CBUCK_OTP_CTRL_OTP_LOTID2_3_REG                   0x0740
#define CBUCK_OTP_CTRL_OTP_LOTID2_3_REG_OTP_LOTID2_5_2_SHIFT                   0
#define CBUCK_OTP_CTRL_OTP_LOTID2_3_REG_OTP_LOTID2_5_2_MASK                    0x0000000f
#define CBUCK_OTP_CTRL_OTP_LOTID2_3_REG_OTP_LOTID3_3_0_SHIFT                   4
#define CBUCK_OTP_CTRL_OTP_LOTID2_3_REG_OTP_LOTID3_3_0_MASK                    0x000000f0
#define CBUCK_OTP_CTRL_OTP_LOTID3_4_REG                   0x0741
#define CBUCK_OTP_CTRL_OTP_LOTID3_4_REG_OTP_LOTID3_5_4_SHIFT                   0
#define CBUCK_OTP_CTRL_OTP_LOTID3_4_REG_OTP_LOTID3_5_4_MASK                    0x00000003
#define CBUCK_OTP_CTRL_OTP_LOTID3_4_REG_OTP_LOTID4_SHIFT                       2
#define CBUCK_OTP_CTRL_OTP_LOTID3_4_REG_OTP_LOTID4_MASK                        0x000000fc
#define CBUCK_OTP_CTRL_OTP_LOTID5_6_REG                   0x0742
#define CBUCK_OTP_CTRL_OTP_LOTID5_6_REG_OTP_LOTID5_SHIFT                       0
#define CBUCK_OTP_CTRL_OTP_LOTID5_6_REG_OTP_LOTID5_MASK                        0x0000003f
#define CBUCK_OTP_CTRL_OTP_LOTID5_6_REG_OTP_LOTID6_1_0_SHIFT                   6
#define CBUCK_OTP_CTRL_OTP_LOTID5_6_REG_OTP_LOTID6_1_0_MASK                    0x000000c0
#define CBUCK_OTP_CTRL_OTP_LOTID6_WAFER_ID_REG            0x0743
#define CBUCK_OTP_CTRL_OTP_LOTID6_WAFER_ID_REG_OTP_LOTID6_5_2_SHIFT            0
#define CBUCK_OTP_CTRL_OTP_LOTID6_WAFER_ID_REG_OTP_LOTID6_5_2_MASK             0x0000000f
#define CBUCK_OTP_CTRL_OTP_LOTID6_WAFER_ID_REG_OTP_WAFER_ID_3_0_SHIFT          4
#define CBUCK_OTP_CTRL_OTP_LOTID6_WAFER_ID_REG_OTP_WAFER_ID_3_0_MASK           0x000000f0
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG             0x0744
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_WAFER_ID_4_SHIFT             0
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_WAFER_ID_4_MASK              0x00000001
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_DIX_X_SHIFT                  1
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_DIX_X_MASK                   0x0000007e
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_DIE_Y_0_SHIFT                7
#define CBUCK_OTP_CTRL_OTP_WAFER_ID_DIE_X_REG_OTP_DIE_Y_0_MASK                 0x00000080
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG                0x0745
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_DIE_Y_5_1_SHIFT                     0
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_DIE_Y_5_1_MASK                      0x0000001f
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT3_PASSFLAG_SHIFT              5
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT3_PASSFLAG_MASK               0x00000020
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT2_PASSFLAG_SHIFT              6
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT2_PASSFLAG_MASK               0x00000040
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT1_PASSFLAG_SHIFT              7
#define CBUCK_OTP_CTRL_OTP_DIE_X_DIE_Y_REG_OTP_FT1_PASSFLAG_MASK               0x00000080
#define CBUCK_OTP_CTRL_OTP_MON_SITE_IDX_FT_REG            0x0746
#define CBUCK_OTP_CTRL_OTP_MON_SITE_IDX_FT_REG_OTP_SITE_IDX_FT_SHIFT           0
#define CBUCK_OTP_CTRL_OTP_MON_SITE_IDX_FT_REG_OTP_SITE_IDX_FT_MASK            0x0000000f
#define CBUCK_OTP_CTRL_OTP_MON_SITE_IDX_FT_REG_OTP_MON_SHIFT                   4
#define CBUCK_OTP_CTRL_OTP_MON_SITE_IDX_FT_REG_OTP_MON_MASK                    0x000000f0
#define CBUCK_OTP_CTRL_OTP_HOUR_SEC_REG                   0x0747
#define CBUCK_OTP_CTRL_OTP_HOUR_SEC_REG_OTP_SEC_SHIFT                          0
#define CBUCK_OTP_CTRL_OTP_HOUR_SEC_REG_OTP_SEC_MASK                           0x0000003f
#define CBUCK_OTP_CTRL_OTP_HOUR_SEC_REG_OTP_HOUR_1_0_SHIFT                     6
#define CBUCK_OTP_CTRL_OTP_HOUR_SEC_REG_OTP_HOUR_1_0_MASK                      0x000000c0
#define CBUCK_OTP_CTRL_OTP_DAY_HOUR_REG                   0x0748
#define CBUCK_OTP_CTRL_OTP_DAY_HOUR_REG_OTP_HOUR_4_2_SHIFT                     0
#define CBUCK_OTP_CTRL_OTP_DAY_HOUR_REG_OTP_HOUR_4_2_MASK                      0x00000007
#define CBUCK_OTP_CTRL_OTP_DAY_HOUR_REG_OTP_DAY_SHIFT                          3
#define CBUCK_OTP_CTRL_OTP_DAY_HOUR_REG_OTP_DAY_MASK                           0x000000f8
#define CBUCK_OTP_CTRL_OTP_MIN_YEAR_REG                   0x0749
#define CBUCK_OTP_CTRL_OTP_MIN_YEAR_REG_OTP_MIN_SHIFT                          0
#define CBUCK_OTP_CTRL_OTP_MIN_YEAR_REG_OTP_MIN_MASK                           0x0000003f
#define CBUCK_OTP_CTRL_OTP_MIN_YEAR_REG_OTP_YEAR_1_0_SHIFT                     6
#define CBUCK_OTP_CTRL_OTP_MIN_YEAR_REG_OTP_YEAR_1_0_MASK                      0x000000c0
#define CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG                 0x074a
#define CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG_OTP_YEAR_6_2_SHIFT                   0
#define CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG_OTP_YEAR_6_2_MASK                    0x0000001f
#define CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG_OTP_CP_CK_SHIFT                      5
#define CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG_OTP_CP_CK_MASK                       0x000000e0
#define CBUCK_OTP_CTRL_OTP_ATE_IPADDR1_REG                0x074b
#define CBUCK_OTP_CTRL_OTP_ATE_IPADDR2_REG                0x074c
#define CBUCK_OTP_CTRL_OTP_ATE_IPADDR3_REG                0x074d
#define CBUCK_OTP_CTRL_OTP_ATE_IPADDR4_REG                0x074e
#define CBUCK_OTP_CTRL_OTP_RESERVE_ATE_FLAG_REG           0x074f
#define CBUCK_OTP_CTRL_OTP_RESERVE_ATE_FLAG_REG_OTP_RESERVE_ATE_SHIFT          0
#define CBUCK_OTP_CTRL_OTP_RESERVE_ATE_FLAG_REG_OTP_RESERVE_ATE_MASK           0x0000007f
#define CBUCK_OTP_CTRL_OTP_RESERVE_ATE_FLAG_REG_OTP_FLAG_SHIFT                 7
#define CBUCK_OTP_CTRL_OTP_RESERVE_ATE_FLAG_REG_OTP_FLAG_MASK                  0x00000080

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_prog_en :  1;
        unsigned int reserved_0     :  7;
    } reg;
} cbuck_otp_ctrl_sw_otp_prog_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_rd_en :  1;
        unsigned int reserved_0   :  7;
    } reg;
} cbuck_otp_ctrl_sw_otp_rd_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_rw_dlen :  8;
    } reg;
} cbuck_otp_ctrl_sw_otp_rw_dlen_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_rw_addr :  8;
    } reg;
} cbuck_otp_ctrl_sw_otp_rw_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_test_mode :  1;
        unsigned int reserved_0       :  7;
    } reg;
} cbuck_otp_ctrl_sw_otp_test_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp1_pprog :  1;
        unsigned int sw_otp2_pprog :  1;
        unsigned int reserved_0    :  6;
    } reg;
} cbuck_otp_ctrl_sw_otp_pprog_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_otp_reg_pretune :  8;
    } reg;
} cbuck_otp_ctrl_sw_otp_reg_pretune_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_load_done      :  1;
        unsigned int otp_reg_wen_vld    :  1;
        unsigned int hw_otp_reg_wen_vld :  1;
        unsigned int otp_ptm            :  2;
        unsigned int otp_ctrl_fsm       :  2;
        unsigned int reserved_0         :  1;
    } reg;
} cbuck_otp_ctrl_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ctrl_reject_status1 :  1;
        unsigned int otp_ctrl_reject_status2 :  1;
        unsigned int otp_ctrl_reject_status3 :  1;
        unsigned int otp_ctrl_reject_status4 :  1;
        unsigned int otp_ctrl_reject_status5 :  1;
        unsigned int reserved_0              :  3;
    } reg;
} cbuck_otp_ctrl_reject_status_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_time_out_evt :  1;
        unsigned int reserved_0       :  7;
    } reg;
} cbuck_otp_ctrl_otp_time_out_evt_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_sw_prog_done :  1;
        unsigned int otp_sw_rd_done   :  1;
        unsigned int reserved_0       :  6;
    } reg;
} cbuck_otp_ctrl_done_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_flag_digital :  1;
        unsigned int reserved_0       :  7;
    } reg;
} cbuck_otp_ctrl_otp_flag_digital_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intf_spmi_slave_id :  2;
        unsigned int reserved_0         :  6;
    } reg;
} cbuck_otp_ctrl_intf_spmi_slave_id_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slave_id_lock_fail_evt :  1;
        unsigned int reserved_0             :  7;
    } reg;
} cbuck_otp_ctrl_slave_id_lock_fail_evt_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slave_id_lock_suc :  1;
        unsigned int slave_id_lock_tp  :  1;
        unsigned int reserved_0        :  6;
    } reg;
} cbuck_otp_ctrl_slave_id_lock_suc_tp_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana0   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana1   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana2   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana3   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana4   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana5   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana6   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana7   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana8   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana9   :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana10  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana11  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana12  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana13  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana14  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana15  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana16  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana17  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana18  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana19  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana20  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana21  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana22  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana23  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana24  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana25  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana26  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana27  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana28  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana29  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana30  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana31  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana32  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana33  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana34  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana35  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana36  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana37  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana38  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana39  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana40  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana41  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana42  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana43  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana44  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana45  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana46  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana47  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana48  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana49  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana50  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana51  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana52  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana53  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ana54  :  8;
    } reg;
} cbuck_otp_ctrl_otp_reg54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b6_slot :  3;
        unsigned int otp_b6_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b5_slot :  3;
        unsigned int otp_b5_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b4_slot :  3;
        unsigned int otp_b4_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b3_slot :  3;
        unsigned int otp_b3_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b2_slot :  3;
        unsigned int otp_b2_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b1_slot :  3;
        unsigned int otp_b1_vset :  5;
    } reg;
} cbuck_otp_ctrl_otp_reg60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_b3_pon_en         :  1;
        unsigned int otp_b4_pon_en         :  1;
        unsigned int otp_b5_pon_en         :  1;
        unsigned int otp_b6_pon_en         :  1;
        unsigned int otp_reg_spmi_slave_id :  4;
    } reg;
} cbuck_otp_ctrl_otp_reg61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_dvs_flag           :  1;
        unsigned int otp_dvs_result         :  1;
        unsigned int otp_cp3_passflag       :  1;
        unsigned int otp_cp2_passflag       :  1;
        unsigned int otp_cp1_passflag       :  1;
        unsigned int otp_slave_id_lock_time :  1;
        unsigned int otp_b1_pon_en          :  1;
        unsigned int otp_b2_pon_en          :  1;
    } reg;
} cbuck_otp_ctrl_otp_reg62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_lotid1     :  6;
        unsigned int otp_lotid2_1_0 :  2;
    } reg;
} cbuck_otp_ctrl_otp_lotid1_2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_lotid2_5_2 :  4;
        unsigned int otp_lotid3_3_0 :  4;
    } reg;
} cbuck_otp_ctrl_otp_lotid2_3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_lotid3_5_4 :  2;
        unsigned int otp_lotid4     :  6;
    } reg;
} cbuck_otp_ctrl_otp_lotid3_4_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_lotid5     :  6;
        unsigned int otp_lotid6_1_0 :  2;
    } reg;
} cbuck_otp_ctrl_otp_lotid5_6_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_lotid6_5_2   :  4;
        unsigned int otp_wafer_id_3_0 :  4;
    } reg;
} cbuck_otp_ctrl_otp_lotid6_wafer_id_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_wafer_id_4 :  1;
        unsigned int otp_dix_x      :  6;
        unsigned int otp_die_y_0    :  1;
    } reg;
} cbuck_otp_ctrl_otp_wafer_id_die_x_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int die_y_5_1        :  5;
        unsigned int otp_ft3_passflag :  1;
        unsigned int otp_ft2_passflag :  1;
        unsigned int otp_ft1_passflag :  1;
    } reg;
} cbuck_otp_ctrl_otp_die_x_die_y_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_site_idx_ft :  4;
        unsigned int otp_mon         :  4;
    } reg;
} cbuck_otp_ctrl_otp_mon_site_idx_ft_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_sec      :  6;
        unsigned int otp_hour_1_0 :  2;
    } reg;
} cbuck_otp_ctrl_otp_hour_sec_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_hour_4_2 :  3;
        unsigned int otp_day      :  5;
    } reg;
} cbuck_otp_ctrl_otp_day_hour_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_min      :  6;
        unsigned int otp_year_1_0 :  2;
    } reg;
} cbuck_otp_ctrl_otp_min_year_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_year_6_2 :  5;
        unsigned int otp_cp_ck    :  3;
    } reg;
} cbuck_otp_ctrl_otp_cp_ck_year_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ate_ipaddr1 :  8;
    } reg;
} cbuck_otp_ctrl_otp_ate_ipaddr1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ate_ipaddr2 :  8;
    } reg;
} cbuck_otp_ctrl_otp_ate_ipaddr2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ate_ipaddr3 :  8;
    } reg;
} cbuck_otp_ctrl_otp_ate_ipaddr3_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_ate_ipaddr4 :  8;
    } reg;
} cbuck_otp_ctrl_otp_ate_ipaddr4_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int otp_reserve_ate :  7;
        unsigned int otp_flag        :  1;
    } reg;
} cbuck_otp_ctrl_otp_reserve_ate_flag_reg_t;

#endif
