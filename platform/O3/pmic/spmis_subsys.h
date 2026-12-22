/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for spmis_subsys
 *
 */

#ifndef __SPMIS_SUBSYS_REGIF_H__
#define __SPMIS_SUBSYS_REGIF_H__

#define SPMIS_SUBSYS_CFG_NUM_BT                   0x2e00
#define SPMIS_SUBSYS_CFG_NUM_BT_CFG_NUM_BT_SHIFT               1
#define SPMIS_SUBSYS_CFG_NUM_BT_CFG_NUM_BT_MASK                0x0000003e
#define SPMIS_SUBSYS_SPMI_GSID                    0x2e01
#define SPMIS_SUBSYS_SPMI_GSID_CFG_SPMI_GSID_SHIFT             0
#define SPMIS_SUBSYS_SPMI_GSID_CFG_SPMI_GSID_MASK              0x0000000f
#define SPMIS_SUBSYS_SPMI_GSID_CFG_GSID_EN_SHIFT               4
#define SPMIS_SUBSYS_SPMI_GSID_CFG_GSID_EN_MASK                0x00000010
#define SPMIS_SUBSYS_ECO_CHG_DELAY                0x2e02
#define SPMIS_SUBSYS_ECO_CHG_DELAY_CFG_LP_OUT_DLY_MODE_SHIFT   0
#define SPMIS_SUBSYS_ECO_CHG_DELAY_CFG_LP_OUT_DLY_MODE_MASK    0x00000007
#define SPMIS_SUBSYS_ECO_CHG_DELAY_CFG_LP_IN_DLY_MODE_SHIFT    4
#define SPMIS_SUBSYS_ECO_CHG_DELAY_CFG_LP_IN_DLY_MODE_MASK     0x00000070
#define SPMIS_SUBSYS_TL_CMD                       0x2e03
#define SPMIS_SUBSYS_TL_CMD0_0                    0x2e04
#define SPMIS_SUBSYS_TL_CMD0_1                    0x2e05
#define SPMIS_SUBSYS_TL_CMD0_2                    0x2e06
#define SPMIS_SUBSYS_TL_CMD0_3                    0x2e07
#define SPMIS_SUBSYS_TL_CMD0_4                    0x2e08
#define SPMIS_SUBSYS_TL_CMD0_5                    0x2e09
#define SPMIS_SUBSYS_TL_CMD0_6                    0x2e0a
#define SPMIS_SUBSYS_TL_CMD0_7                    0x2e0b
#define SPMIS_SUBSYS_TL_CMD1_0                    0x2e0c
#define SPMIS_SUBSYS_TL_CMD1_1                    0x2e0d
#define SPMIS_SUBSYS_TL_CMD1_2                    0x2e0e
#define SPMIS_SUBSYS_TL_CMD1_3                    0x2e0f
#define SPMIS_SUBSYS_TL_CMD1_4                    0x2e10
#define SPMIS_SUBSYS_TL_CMD1_5                    0x2e11
#define SPMIS_SUBSYS_TL_CMD1_6                    0x2e12
#define SPMIS_SUBSYS_TL_CMD1_7                    0x2e13
#define SPMIS_SUBSYS_TL_CMD2_0                    0x2e14
#define SPMIS_SUBSYS_TL_CMD2_1                    0x2e15
#define SPMIS_SUBSYS_TL_CMD2_2                    0x2e16
#define SPMIS_SUBSYS_TL_CMD2_3                    0x2e17
#define SPMIS_SUBSYS_TL_CMD2_4                    0x2e18
#define SPMIS_SUBSYS_TL_CMD2_5                    0x2e19
#define SPMIS_SUBSYS_TL_CMD2_6                    0x2e1a
#define SPMIS_SUBSYS_TL_CMD2_7                    0x2e1b
#define SPMIS_SUBSYS_TL_CMD2_8                    0x2e1c
#define SPMIS_SUBSYS_TL_CMD2_9                    0x2e1d
#define SPMIS_SUBSYS_TL_CMD2_10                   0x2e1e
#define SPMIS_SUBSYS_TL_CMD2_11                   0x2e1f
#define SPMIS_SUBSYS_TL_CMD2_12                   0x2e20
#define SPMIS_SUBSYS_TL_CMD2_13                   0x2e21
#define SPMIS_SUBSYS_TL_CMD2_14                   0x2e22
#define SPMIS_SUBSYS_TL_CMD2_15                   0x2e23
#define SPMIS_SUBSYS_TL_CMD2_16                   0x2e24
#define SPMIS_SUBSYS_TL_CMD2_17                   0x2e25
#define SPMIS_SUBSYS_TL_CMD2_18                   0x2e26
#define SPMIS_SUBSYS_TL_CMD2_19                   0x2e27
#define SPMIS_SUBSYS_TL_CMD3_0                    0x2e28
#define SPMIS_SUBSYS_TL_CMD3_1                    0x2e29
#define SPMIS_SUBSYS_TL_CMD3_2                    0x2e2a
#define SPMIS_SUBSYS_TL_CMD3_3                    0x2e2b
#define SPMIS_SUBSYS_TL_CMD3_4                    0x2e2c
#define SPMIS_SUBSYS_TL_CMD3_5                    0x2e2d
#define SPMIS_SUBSYS_TL_CMD3_6                    0x2e2e
#define SPMIS_SUBSYS_TL_CMD3_7                    0x2e2f
#define SPMIS_SUBSYS_TL_CMD3_8                    0x2e30
#define SPMIS_SUBSYS_TL_CMD3_9                    0x2e31
#define SPMIS_SUBSYS_TL_CMD3_10                   0x2e32
#define SPMIS_SUBSYS_TL_CMD3_11                   0x2e33
#define SPMIS_SUBSYS_TL_CMD3_12                   0x2e34
#define SPMIS_SUBSYS_TL_CMD3_13                   0x2e35
#define SPMIS_SUBSYS_TL_CMD3_14                   0x2e36
#define SPMIS_SUBSYS_TL_CMD3_15                   0x2e37
#define SPMIS_SUBSYS_TL_CMD3_16                   0x2e38
#define SPMIS_SUBSYS_TL_CMD3_17                   0x2e39
#define SPMIS_SUBSYS_TL_CMD3_18                   0x2e3a
#define SPMIS_SUBSYS_TL_CMD3_19                   0x2e3b
#define SPMIS_SUBSYS_TL_CMD4_0                    0x2e3c
#define SPMIS_SUBSYS_TL_CMD4_1                    0x2e3d
#define SPMIS_SUBSYS_TL_CMD4_2                    0x2e3e
#define SPMIS_SUBSYS_TL_CMD4_3                    0x2e3f
#define SPMIS_SUBSYS_TL_CMD4_4                    0x2e40
#define SPMIS_SUBSYS_TL_CMD4_5                    0x2e41
#define SPMIS_SUBSYS_TL_CMD4_6                    0x2e42
#define SPMIS_SUBSYS_TL_CMD4_7                    0x2e43
#define SPMIS_SUBSYS_TL_CMD4_8                    0x2e44
#define SPMIS_SUBSYS_TL_CMD4_9                    0x2e45
#define SPMIS_SUBSYS_TL_CMD4_10                   0x2e46
#define SPMIS_SUBSYS_TL_CMD4_11                   0x2e47
#define SPMIS_SUBSYS_TL_CMD4_12                   0x2e48
#define SPMIS_SUBSYS_TL_CMD4_13                   0x2e49
#define SPMIS_SUBSYS_TL_CMD4_14                   0x2e4a
#define SPMIS_SUBSYS_TL_CMD4_15                   0x2e4b
#define SPMIS_SUBSYS_TL_CMD5_0                    0x2e4c
#define SPMIS_SUBSYS_TL_CMD5_1                    0x2e4d
#define SPMIS_SUBSYS_TL_CMD5_2                    0x2e4e
#define SPMIS_SUBSYS_TL_CMD5_3                    0x2e4f
#define SPMIS_SUBSYS_TL_CMD5_4                    0x2e50
#define SPMIS_SUBSYS_TL_CMD5_5                    0x2e51
#define SPMIS_SUBSYS_TL_CMD5_6                    0x2e52
#define SPMIS_SUBSYS_TL_CMD5_7                    0x2e53
#define SPMIS_SUBSYS_TL_CMD5_8                    0x2e54
#define SPMIS_SUBSYS_TL_CMD5_9                    0x2e55
#define SPMIS_SUBSYS_TL_CMD5_10                   0x2e56
#define SPMIS_SUBSYS_TL_CMD5_11                   0x2e57
#define SPMIS_SUBSYS_TL_CMD5_12                   0x2e58
#define SPMIS_SUBSYS_TL_CMD5_13                   0x2e59
#define SPMIS_SUBSYS_TL_CMD5_14                   0x2e5a
#define SPMIS_SUBSYS_TL_CMD5_15                   0x2e5b
#define SPMIS_SUBSYS_TL_CMD6_0                    0x2e5c
#define SPMIS_SUBSYS_TL_CMD6_1                    0x2e5d
#define SPMIS_SUBSYS_TL_CMD6_2                    0x2e5e
#define SPMIS_SUBSYS_TL_CMD6_3                    0x2e5f
#define SPMIS_SUBSYS_TL_CMD6_4                    0x2e60
#define SPMIS_SUBSYS_TL_CMD6_5                    0x2e61
#define SPMIS_SUBSYS_TL_CMD6_6                    0x2e62
#define SPMIS_SUBSYS_TL_CMD6_7                    0x2e63
#define SPMIS_SUBSYS_TL_CMD7_0                    0x2e64
#define SPMIS_SUBSYS_TL_CMD7_1                    0x2e65
#define SPMIS_SUBSYS_TL_CMD7_2                    0x2e66
#define SPMIS_SUBSYS_TL_CMD7_3                    0x2e67
#define SPMIS_SUBSYS_TL_CMD7_4                    0x2e68
#define SPMIS_SUBSYS_TL_CMD7_5                    0x2e69
#define SPMIS_SUBSYS_TL_CMD7_6                    0x2e6a
#define SPMIS_SUBSYS_TL_CMD7_7                    0x2e6b
#define SPMIS_SUBSYS_TL_CMD8_0                    0x2e6c
#define SPMIS_SUBSYS_TL_CMD8_1                    0x2e6d
#define SPMIS_SUBSYS_TL_CMD8_2                    0x2e6e
#define SPMIS_SUBSYS_TL_CMD8_3                    0x2e6f
#define SPMIS_SUBSYS_TL_CMD8_4                    0x2e70
#define SPMIS_SUBSYS_TL_CMD9_0                    0x2e71
#define SPMIS_SUBSYS_TL_CMD9_1                    0x2e72
#define SPMIS_SUBSYS_TL_CMD9_2                    0x2e73
#define SPMIS_SUBSYS_TL_CMD9_3                    0x2e74
#define SPMIS_SUBSYS_TL_CMD9_4                    0x2e75
#define SPMIS_SUBSYS_TL_CMD10_0                   0x2e76
#define SPMIS_SUBSYS_TL_CMD10_1                   0x2e77
#define SPMIS_SUBSYS_TL_CMD10_2                   0x2e78
#define SPMIS_SUBSYS_TL_CMD10_3                   0x2e79
#define SPMIS_SUBSYS_TL_CMD10_4                   0x2e7a
#define SPMIS_SUBSYS_TL_CMD10_5                   0x2e7b
#define SPMIS_SUBSYS_TL_CMD10_6                   0x2e7c
#define SPMIS_SUBSYS_TL_CMD10_7                   0x2e7d
#define SPMIS_SUBSYS_TL_CMD10_8                   0x2e7e
#define SPMIS_SUBSYS_TL_CMD10_9                   0x2e7f
#define SPMIS_SUBSYS_TL_CMD10_10                  0x2e80
#define SPMIS_SUBSYS_TL_CMD10_11                  0x2e81
#define SPMIS_SUBSYS_TL_CMD10_12                  0x2e82
#define SPMIS_SUBSYS_TL_CMD10_13                  0x2e83
#define SPMIS_SUBSYS_TL_CMD11_0                   0x2e84
#define SPMIS_SUBSYS_TL_CMD11_1                   0x2e85
#define SPMIS_SUBSYS_TL_CMD11_2                   0x2e86
#define SPMIS_SUBSYS_TL_CMD11_3                   0x2e87
#define SPMIS_SUBSYS_TL_CMD11_4                   0x2e88
#define SPMIS_SUBSYS_TL_CMD11_5                   0x2e89
#define SPMIS_SUBSYS_TL_CMD11_6                   0x2e8a
#define SPMIS_SUBSYS_TL_CMD11_7                   0x2e8b
#define SPMIS_SUBSYS_TL_CMD11_8                   0x2e8c
#define SPMIS_SUBSYS_TL_CMD11_9                   0x2e8d
#define SPMIS_SUBSYS_TL_CMD11_10                  0x2e8e
#define SPMIS_SUBSYS_TL_CMD11_11                  0x2e8f
#define SPMIS_SUBSYS_TL_CMD11_12                  0x2e90
#define SPMIS_SUBSYS_TL_CMD11_13                  0x2e91
#define SPMIS_SUBSYS_TL_CMD11_14                  0x2e92
#define SPMIS_SUBSYS_TL_CMD11_15                  0x2e93
#define SPMIS_SUBSYS_VRID0_EN                     0x2ea5
#define SPMIS_SUBSYS_VRID0_EN_VRID0_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID0_EN_VRID0_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID0_EN_VRID0_LP1_EN_SHIFT               1
#define SPMIS_SUBSYS_VRID0_EN_VRID0_LP1_EN_MASK                0x00000002
#define SPMIS_SUBSYS_VRID0_NML                    0x2ea6
#define SPMIS_SUBSYS_VRID0_LP0                    0x2ea7
#define SPMIS_SUBSYS_VRID0_LP1                    0x2ea8
#define SPMIS_SUBSYS_VRID1_EN                     0x2ea9
#define SPMIS_SUBSYS_VRID1_NML                    0x2eaa
#define SPMIS_SUBSYS_VRID1_NML_VRID1_NML_SHIFT                 0
#define SPMIS_SUBSYS_VRID1_NML_VRID1_NML_MASK                  0x0000007f
#define SPMIS_SUBSYS_VRID1_LP0                    0x2eab
#define SPMIS_SUBSYS_VRID1_LP0_VRID1_LP0_SHIFT                 0
#define SPMIS_SUBSYS_VRID1_LP0_VRID1_LP0_MASK                  0x0000007f
#define SPMIS_SUBSYS_VRID1_LP1                    0x2eac
#define SPMIS_SUBSYS_VRID1_LP1_VRID1_LP1_SHIFT                 0
#define SPMIS_SUBSYS_VRID1_LP1_VRID1_LP1_MASK                  0x0000007f
#define SPMIS_SUBSYS_VRID2_EN                     0x2ead
#define SPMIS_SUBSYS_VRID2_EN_VRID2_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID2_EN_VRID2_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID2_EN_VRID2_LP1_EN_SHIFT               1
#define SPMIS_SUBSYS_VRID2_EN_VRID2_LP1_EN_MASK                0x00000002
#define SPMIS_SUBSYS_VRID2_NML                    0x2eae
#define SPMIS_SUBSYS_VRID2_LP0                    0x2eaf
#define SPMIS_SUBSYS_VRID2_LP1                    0x2eb0
#define SPMIS_SUBSYS_VRID3_EN                     0x2eb1
#define SPMIS_SUBSYS_VRID3_EN_VRID3_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID3_EN_VRID3_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID3_EN_VRID3_LP1_EN_SHIFT               1
#define SPMIS_SUBSYS_VRID3_EN_VRID3_LP1_EN_MASK                0x00000002
#define SPMIS_SUBSYS_VRID3_NML                    0x2eb2
#define SPMIS_SUBSYS_VRID3_LP0                    0x2eb3
#define SPMIS_SUBSYS_VRID3_LP1                    0x2eb4
#define SPMIS_SUBSYS_VRID4_EN                     0x2eb5
#define SPMIS_SUBSYS_VRID4_NML                    0x2eb6
#define SPMIS_SUBSYS_VRID4_LP0                    0x2eb7
#define SPMIS_SUBSYS_VRID4_LP1                    0x2eb8
#define SPMIS_SUBSYS_VRID5_EN                     0x2eb9
#define SPMIS_SUBSYS_VRID5_NML                    0x2eba
#define SPMIS_SUBSYS_VRID5_NML_VRID5_NML_SHIFT                 0
#define SPMIS_SUBSYS_VRID5_NML_VRID5_NML_MASK                  0x0000007f
#define SPMIS_SUBSYS_VRID5_LP0                    0x2ebb
#define SPMIS_SUBSYS_VRID5_LP1                    0x2ebc
#define SPMIS_SUBSYS_VRID6_EN                     0x2ebd
#define SPMIS_SUBSYS_VRID6_NML                    0x2ebe
#define SPMIS_SUBSYS_VRID6_NML_VRID6_NML_SHIFT                 0
#define SPMIS_SUBSYS_VRID6_NML_VRID6_NML_MASK                  0x0000007f
#define SPMIS_SUBSYS_VRID6_LP0                    0x2ebf
#define SPMIS_SUBSYS_VRID6_LP1                    0x2ec0
#define SPMIS_SUBSYS_VRID7_EN                     0x2ec1
#define SPMIS_SUBSYS_VRID7_EN_VRID7_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID7_EN_VRID7_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID7_NML                    0x2ec2
#define SPMIS_SUBSYS_VRID7_LP0                    0x2ec3
#define SPMIS_SUBSYS_VRID7_LP1                    0x2ec4
#define SPMIS_SUBSYS_VRID8_EN                     0x2ec5
#define SPMIS_SUBSYS_VRID8_EN_VRID8_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID8_EN_VRID8_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID8_NML                    0x2ec6
#define SPMIS_SUBSYS_VRID8_LP0                    0x2ec7
#define SPMIS_SUBSYS_VRID8_LP1                    0x2ec8
#define SPMIS_SUBSYS_VRID9_EN                     0x2ec9
#define SPMIS_SUBSYS_VRID9_EN_VRID9_LP0_EN_SHIFT               0
#define SPMIS_SUBSYS_VRID9_EN_VRID9_LP0_EN_MASK                0x00000001
#define SPMIS_SUBSYS_VRID9_NML                    0x2eca
#define SPMIS_SUBSYS_VRID9_LP0                    0x2ecb
#define SPMIS_SUBSYS_VRID9_LP1                    0x2ecc
#define SPMIS_SUBSYS_VRID10_EN                    0x2ecd
#define SPMIS_SUBSYS_VRID10_EN_VRID10_LP0_EN_SHIFT             0
#define SPMIS_SUBSYS_VRID10_EN_VRID10_LP0_EN_MASK              0x00000001
#define SPMIS_SUBSYS_VRID10_EN_VRID10_LP1_EN_SHIFT             1
#define SPMIS_SUBSYS_VRID10_EN_VRID10_LP1_EN_MASK              0x00000002
#define SPMIS_SUBSYS_VRID10_NML                   0x2ece
#define SPMIS_SUBSYS_VRID10_LP0                   0x2ecf
#define SPMIS_SUBSYS_VRID10_LP1                   0x2ed0
#define SPMIS_SUBSYS_VRID11_EN                    0x2ed1
#define SPMIS_SUBSYS_VRID11_EN_VRID11_LP0_EN_SHIFT             0
#define SPMIS_SUBSYS_VRID11_EN_VRID11_LP0_EN_MASK              0x00000001
#define SPMIS_SUBSYS_VRID11_EN_VRID11_LP1_EN_SHIFT             1
#define SPMIS_SUBSYS_VRID11_EN_VRID11_LP1_EN_MASK              0x00000002
#define SPMIS_SUBSYS_VRID11_NML                   0x2ed2
#define SPMIS_SUBSYS_VRID11_NML_VRID11_NML_SHIFT               0
#define SPMIS_SUBSYS_VRID11_NML_VRID11_NML_MASK                0x0000007f
#define SPMIS_SUBSYS_VRID11_LP0                   0x2ed3
#define SPMIS_SUBSYS_VRID11_LP0_VRID11_LP0_SHIFT               0
#define SPMIS_SUBSYS_VRID11_LP0_VRID11_LP0_MASK                0x0000007f
#define SPMIS_SUBSYS_VRID11_LP1                   0x2ed4
#define SPMIS_SUBSYS_VRID11_LP1_VRID11_LP1_SHIFT               0
#define SPMIS_SUBSYS_VRID11_LP1_VRID11_LP1_MASK                0x0000007f
#define SPMIS_SUBSYS_VRID12_EN                    0x2ed5
#define SPMIS_SUBSYS_VRID12_NML                   0x2ed6
#define SPMIS_SUBSYS_VRID12_NML_VRID12_NML_SHIFT               0
#define SPMIS_SUBSYS_VRID12_NML_VRID12_NML_MASK                0x0000001f
#define SPMIS_SUBSYS_VRID12_LP0                   0x2ed7
#define SPMIS_SUBSYS_VRID12_LP0_VRID12_LP0_SHIFT               0
#define SPMIS_SUBSYS_VRID12_LP0_VRID12_LP0_MASK                0x0000001f
#define SPMIS_SUBSYS_VRID12_LP1                   0x2ed8
#define SPMIS_SUBSYS_VRID13_EN                    0x2ed9
#define SPMIS_SUBSYS_VRID13_EN_VRID13_LP0_EN_SHIFT             0
#define SPMIS_SUBSYS_VRID13_EN_VRID13_LP0_EN_MASK              0x00000001
#define SPMIS_SUBSYS_VRID13_EN_VRID13_LP1_EN_SHIFT             1
#define SPMIS_SUBSYS_VRID13_EN_VRID13_LP1_EN_MASK              0x00000002
#define SPMIS_SUBSYS_VRID13_NML                   0x2eda
#define SPMIS_SUBSYS_VRID13_LP0                   0x2edb
#define SPMIS_SUBSYS_VRID13_LP1                   0x2edc
#define SPMIS_SUBSYS_VRID14_EN                    0x2edd
#define SPMIS_SUBSYS_VRID14_NML                   0x2ede
#define SPMIS_SUBSYS_VRID14_NML_VRID14_NML_SHIFT               0
#define SPMIS_SUBSYS_VRID14_NML_VRID14_NML_MASK                0x0000007f
#define SPMIS_SUBSYS_VRID14_LP0                   0x2edf
#define SPMIS_SUBSYS_VRID14_LP1                   0x2ee0
#define SPMIS_SUBSYS_VRID15_EN                    0x2ee1
#define SPMIS_SUBSYS_VRID15_NML                   0x2ee2
#define SPMIS_SUBSYS_VRID15_NML_VRID15_NML_SHIFT               0
#define SPMIS_SUBSYS_VRID15_NML_VRID15_NML_MASK                0x0000007f
#define SPMIS_SUBSYS_VRID15_LP0                   0x2ee3
#define SPMIS_SUBSYS_VRID15_LP1                   0x2ee4
#define SPMIS_SUBSYS_VRID0_SID_BKNUM              0x2ee6
#define SPMIS_SUBSYS_VRID1_SID_BKNUM              0x2ee7
#define SPMIS_SUBSYS_VRID2_SID_BKNUM              0x2ee8
#define SPMIS_SUBSYS_VRID2_SID_BKNUM_VRID2_SLAVEID_SHIFT       0
#define SPMIS_SUBSYS_VRID2_SID_BKNUM_VRID2_SLAVEID_MASK        0x0000000f
#define SPMIS_SUBSYS_VRID2_SID_BKNUM_VRID2_BUCKNUM_SHIFT       4
#define SPMIS_SUBSYS_VRID2_SID_BKNUM_VRID2_BUCKNUM_MASK        0x00000070
#define SPMIS_SUBSYS_VRID3_SID_BKNUM              0x2ee9
#define SPMIS_SUBSYS_VRID3_SID_BKNUM_VRID3_SLAVEID_SHIFT       0
#define SPMIS_SUBSYS_VRID3_SID_BKNUM_VRID3_SLAVEID_MASK        0x0000000f
#define SPMIS_SUBSYS_VRID3_SID_BKNUM_VRID3_BUCKNUM_SHIFT       4
#define SPMIS_SUBSYS_VRID3_SID_BKNUM_VRID3_BUCKNUM_MASK        0x00000070
#define SPMIS_SUBSYS_VRID4_SID_BKNUM              0x2eea
#define SPMIS_SUBSYS_VRID5_SID_BKNUM              0x2eeb
#define SPMIS_SUBSYS_VRID6_SID_BKNUM              0x2eec
#define SPMIS_SUBSYS_VRID7_SID_BKNUM              0x2eed
#define SPMIS_SUBSYS_VRID7_SID_BKNUM_VRID7_SLAVEID_SHIFT       0
#define SPMIS_SUBSYS_VRID7_SID_BKNUM_VRID7_SLAVEID_MASK        0x0000000f
#define SPMIS_SUBSYS_VRID7_SID_BKNUM_VRID7_BUCKNUM_SHIFT       4
#define SPMIS_SUBSYS_VRID7_SID_BKNUM_VRID7_BUCKNUM_MASK        0x00000070
#define SPMIS_SUBSYS_VRID8_SID_BKNUM              0x2eee
#define SPMIS_SUBSYS_VRID9_SID_BKNUM              0x2eef
#define SPMIS_SUBSYS_VRID10_SID_BKNUM             0x2ef0
#define SPMIS_SUBSYS_VRID11_SID_BKNUM             0x2ef1
#define SPMIS_SUBSYS_VRID12_SID_BKNUM             0x2ef2
#define SPMIS_SUBSYS_VRID13_SID_BKNUM             0x2ef3
#define SPMIS_SUBSYS_VRID14_SID_BKNUM             0x2ef4
#define SPMIS_SUBSYS_VRID15_SID_BKNUM             0x2ef5
#define SPMIS_SUBSYS_CLK_GATE_BYPASS              0x2ef8
#define SPMIS_SUBSYS_CLK_GATE_BYPASS_TL_CLK_GATE_BYP_SHIFT     0
#define SPMIS_SUBSYS_CLK_GATE_BYPASS_TL_CLK_GATE_BYP_MASK      0x00000001
#define SPMIS_SUBSYS_CLK_GATE_BYPASS_SPMI_TOPREG_CLK_BYP_SHIFT 2
#define SPMIS_SUBSYS_CLK_GATE_BYPASS_SPMI_TOPREG_CLK_BYP_MASK  0x00000004
#define SPMIS_SUBSYS_PER_REQ                      0x2ef9
#define SPMIS_SUBSYS_PER_REQ_A_CMD_REQ_STA_SHIFT               0
#define SPMIS_SUBSYS_PER_REQ_A_CMD_REQ_STA_MASK                0x00000001
#define SPMIS_SUBSYS_PER_REQ_INFOR0               0x2efa
#define SPMIS_SUBSYS_PER_REQ_INFOR1               0x2efb
#define SPMIS_SUBSYS_CMD_DB_STA                   0x2efc
#define SPMIS_SUBSYS_TL_CUR_STA                   0x2efd
#define SPMIS_SUBSYS_TL_NXT_STA                   0x2efe
#define SPMIS_SUBSYS_TL_VR_CLASH                  0x2eff
#define SPMIS_SUBSYS_TL_VR_CLASH_TL_VR_CLASH_SHIFT             0
#define SPMIS_SUBSYS_SPMI_DS_CFG                  0x2f00
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_DS_CFG_SHIFT   0
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_DS_CFG_MASK    0x00000001
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_DS_CFG_SHIFT    1
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_DS_CFG_MASK     0x00000002
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_PE_CFG_SHIFT   2
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_PE_CFG_MASK    0x00000004
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_PE_CFG_SHIFT    3
#define SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_PE_CFG_MASK     0x00000008
#define SPMIS_SUBSYS_CLK_GATE_STA                 0x2f01
#define SPMIS_SUBSYS_CLK_GATE_STA_TL_CLK_GATE_STA_SHIFT        0
#define SPMIS_SUBSYS_CLK_GATE_STA_TL_CLK_GATE_STA_MASK         0x00000001
#define SPMIS_SUBSYS_TL_LP_CHG                    0x2f02
#define SPMIS_SUBSYS_TL_LP_CHG_TL_BUCK_LP_CHG_SHIFT            1
#define SPMIS_SUBSYS_TL_LP_CHG_TL_BUCK_LP_CHG_MASK             0x00000002
#define SPMIS_SUBSYS_TL_LP_EN0                    0x2f03
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK1_LP_EN_SHIFT            0
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK1_LP_EN_MASK             0x00000001
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK2_LP_EN_SHIFT            1
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK2_LP_EN_MASK             0x00000002
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK3_LP_EN_SHIFT            2
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK3_LP_EN_MASK             0x00000004
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK4_LP_EN_SHIFT            3
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK4_LP_EN_MASK             0x00000008
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK5_LP_EN_SHIFT            4
#define SPMIS_SUBSYS_TL_LP_EN0_TL_BUCK5_LP_EN_MASK             0x00000010
#define SPMIS_SUBSYS_TL_LP_EN1                    0x2f04
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK6_LP_EN_SHIFT            2
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK6_LP_EN_MASK             0x00000004
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK7_LP_EN_SHIFT            3
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK7_LP_EN_MASK             0x00000008
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK8_LP_EN_SHIFT            4
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK8_LP_EN_MASK             0x00000010
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK9_LP_EN_SHIFT            5
#define SPMIS_SUBSYS_TL_LP_EN1_TL_BUCK9_LP_EN_MASK             0x00000020
#define SPMIS_SUBSYS_TL_SOC_LP_FLG                0x2f05
#define SPMIS_SUBSYS_TL_SOC_LP_FLG_TL_SOC_LP_FLG_SHIFT         0
#define SPMIS_SUBSYS_TL_SOC_LP_FLG_TL_SOC_LP_FLG_MASK          0x00000001
#define SPMIS_SUBSYS_PER_INFOR                    0x2f06
#define SPMIS_SUBSYS_PER_INFOR_PMU_INT_SHIFT                   0
#define SPMIS_SUBSYS_PER_INFOR_PMU_INT_MASK                    0x00000001
#define SPMIS_SUBSYS_PER_INFOR_VBD_FLG_SHIFT                   1
#define SPMIS_SUBSYS_PER_INFOR_VBD_FLG_MASK                    0x00000002
#define SPMIS_SUBSYS_PER_INFOR_SF_IRQ_SHIFT                    2
#define SPMIS_SUBSYS_PER_INFOR_SF_IRQ_MASK                     0x00000004
#define SPMIS_SUBSYS_PER_INFOR_TLOK_FLG_SHIFT                  3
#define SPMIS_SUBSYS_PER_INFOR_TLOK_FLG_MASK                   0x00000008
#define SPMIS_SUBSYS_PER_INFOR_DPU_PGVOK_FLG_SHIFT             4
#define SPMIS_SUBSYS_PER_INFOR_DPU_PGVOK_FLG_MASK              0x00000010
#define SPMIS_SUBSYS_PER_INFOR_DDR_PGVOK_FLG_SHIFT             5
#define SPMIS_SUBSYS_PER_INFOR_DDR_PGVOK_FLG_MASK              0x00000020
#define SPMIS_SUBSYS_TL_VR_CHG0                   0x2f07
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_0_SHIFT              0
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_0_MASK               0x00000001
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_1_SHIFT              1
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_1_MASK               0x00000002
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_2_SHIFT              2
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_2_MASK               0x00000004
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_3_SHIFT              3
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_3_MASK               0x00000008
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_4_SHIFT              4
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_4_MASK               0x00000010
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_5_SHIFT              5
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_5_MASK               0x00000020
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_6_SHIFT              6
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_6_MASK               0x00000040
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_7_SHIFT              7
#define SPMIS_SUBSYS_TL_VR_CHG0_TL_VR_CHG_7_MASK               0x00000080
#define SPMIS_SUBSYS_TL_VR_CHG1                   0x2f08
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_8_SHIFT              0
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_8_MASK               0x00000001
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_9_SHIFT              1
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_9_MASK               0x00000002
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_10_SHIFT             2
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_10_MASK              0x00000004
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_11_SHIFT             3
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_11_MASK              0x00000008
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_12_SHIFT             4
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_12_MASK              0x00000010
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_13_SHIFT             5
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_13_MASK              0x00000020
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_14_SHIFT             6
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_14_MASK              0x00000040
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_15_SHIFT             7
#define SPMIS_SUBSYS_TL_VR_CHG1_TL_VR_CHG_15_MASK              0x00000080
#define SPMIS_SUBSYS_TL_VR_PWR_EN0                0x2f09
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_0_SHIFT        0
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_0_MASK         0x00000001
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_1_SHIFT        1
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_1_MASK         0x00000002
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_2_SHIFT        2
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_2_MASK         0x00000004
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_3_SHIFT        3
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_3_MASK         0x00000008
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_4_SHIFT        4
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_4_MASK         0x00000010
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_5_SHIFT        5
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_5_MASK         0x00000020
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_6_SHIFT        6
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_6_MASK         0x00000040
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_7_SHIFT        7
#define SPMIS_SUBSYS_TL_VR_PWR_EN0_TL_VR_PWR_EN_7_MASK         0x00000080
#define SPMIS_SUBSYS_TL_VR_PWR_EN1                0x2f0a
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_8_SHIFT        0
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_8_MASK         0x00000001
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_9_SHIFT        1
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_9_MASK         0x00000002
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_10_SHIFT       2
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_10_MASK        0x00000004
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_11_SHIFT       3
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_11_MASK        0x00000008
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_12_SHIFT       4
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_12_MASK        0x00000010
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_13_SHIFT       5
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_13_MASK        0x00000020
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_14_SHIFT       6
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_14_MASK        0x00000040
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_15_SHIFT       7
#define SPMIS_SUBSYS_TL_VR_PWR_EN1_TL_VR_PWR_EN_15_MASK        0x00000080
#define SPMIS_SUBSYS_TL_VR_VSET0                  0x2f0b
#define SPMIS_SUBSYS_TL_VR_VSET1                  0x2f0c
#define SPMIS_SUBSYS_TL_VR_VSET2                  0x2f0d
#define SPMIS_SUBSYS_TL_VR_VSET3                  0x2f0e
#define SPMIS_SUBSYS_TL_VR_VSET4                  0x2f0f
#define SPMIS_SUBSYS_TL_VR_VSET5                  0x2f10
#define SPMIS_SUBSYS_TL_VR_VSET6                  0x2f11
#define SPMIS_SUBSYS_TL_VR_VSET7                  0x2f12
#define SPMIS_SUBSYS_TL_VR_VSET8                  0x2f13
#define SPMIS_SUBSYS_TL_VR_VSET9                  0x2f14
#define SPMIS_SUBSYS_TL_VR_VSET10                 0x2f15
#define SPMIS_SUBSYS_TL_VR_VSET11                 0x2f16
#define SPMIS_SUBSYS_TL_VR_VSET12                 0x2f17
#define SPMIS_SUBSYS_TL_VR_VSET13                 0x2f18
#define SPMIS_SUBSYS_TL_VR_VSET14                 0x2f19
#define SPMIS_SUBSYS_TL_VR_VSET15                 0x2f1a
#define SPMIS_SUBSYS_SPMI_ERR_INFOR               0x2f1b
#define SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_WCMD_ERR_SHIFT     0
#define SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_RCMD_ERR_SHIFT     1
#define SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_ERR_CMD_SHIFT      2
#define SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_SSC_ERR_SHIFT         3
#define SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_PER_CMD_DB_SHIFT      4
#define SPMIS_SUBSYS_SR_CMD_END                   0x2f1d
#define SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_END_SHIFT          0
#define SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_END_MASK           0x00000001
#define SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_ERR_SHIFT          1
#define SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_ERR_MASK           0x00000002
#define SPMIS_SUBSYS_SR_ERR_CNT                   0x2f1e
#define SPMIS_SUBSYS_SR_ERR_CNT_SW_SR_ERR_CNT_SHIFT            0
#define SPMIS_SUBSYS_SR_ERR_CNT_SW_SR_ERR_CNT_MASK             0x00000007
#define SPMIS_SUBSYS_ERR_STA_SEL                  0x2f1f
#define SPMIS_SUBSYS_ERR_STA_SEL_SW_ERR_STA_SEL_SHIFT          0
#define SPMIS_SUBSYS_ERR_STA_SEL_SW_ERR_STA_SEL_MASK           0x00000001
#define SPMIS_SUBSYS_GPIO2_SWITCH_SEL             0x2f20
#define SPMIS_SUBSYS_GPIO2_SWITCH_SEL_SW_GPIO2_SWITCH_SEL_SHIFT 0
#define SPMIS_SUBSYS_GPIO2_SWITCH_SEL_SW_GPIO2_SWITCH_SEL_MASK  0x00000001
#define SPMIS_SUBSYS_GPIO2_SWITCH_BYP             0x2f21
#define SPMIS_SUBSYS_GPIO2_SWITCH_BYP_SW_GPIO2_SWITCH_BYP_SHIFT 0
#define SPMIS_SUBSYS_GPIO2_SWITCH_BYP_SW_GPIO2_SWITCH_BYP_MASK  0x00000001
#define SPMIS_SUBSYS_SVR_ERR_ADDR                 0x2f22
#define SPMIS_SUBSYS_SVR_ERR_ADDR_SVR_ERR_ADDR_SHIFT           0
#define SPMIS_SUBSYS_SVR_ERR_ADDR_SVR_ERR_ADDR_MASK            0x0000001f

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  1;
        unsigned int cfg_num_bt :  5;
        unsigned int reserved_1 :  2;
    } reg;
} spmis_subsys_cfg_num_bt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_spmi_gsid :  4;
        unsigned int cfg_gsid_en   :  1;
        unsigned int reserved_0    :  3;
    } reg;
} spmis_subsys_spmi_gsid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_lp_out_dly_mode :  3;
        unsigned int reserved_0          :  1;
        unsigned int cfg_lp_in_dly_mode  :  3;
        unsigned int reserved_1          :  1;
    } reg;
} spmis_subsys_eco_chg_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd :  8;
    } reg;
} spmis_subsys_tl_cmd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd0_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd0_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd0_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd0_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd0_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd0_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd1_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd1_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd1_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd1_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd1_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd1_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd2_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd2_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd2_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd2_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd2_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd2_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd2_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd2_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd2_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd2_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd2_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor14 :  8;
    } reg;
} spmis_subsys_tl_cmd2_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor15 :  8;
    } reg;
} spmis_subsys_tl_cmd2_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor16 :  8;
    } reg;
} spmis_subsys_tl_cmd2_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor17 :  8;
    } reg;
} spmis_subsys_tl_cmd2_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor18 :  8;
    } reg;
} spmis_subsys_tl_cmd2_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd2_infor19 :  8;
    } reg;
} spmis_subsys_tl_cmd2_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd3_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd3_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd3_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd3_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd3_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd3_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd3_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd3_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd3_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd3_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd3_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd3_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd3_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd3_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor14 :  8;
    } reg;
} spmis_subsys_tl_cmd3_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor15 :  8;
    } reg;
} spmis_subsys_tl_cmd3_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor16 :  8;
    } reg;
} spmis_subsys_tl_cmd3_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor17 :  8;
    } reg;
} spmis_subsys_tl_cmd3_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor18 :  8;
    } reg;
} spmis_subsys_tl_cmd3_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd3_infor19 :  8;
    } reg;
} spmis_subsys_tl_cmd3_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd4_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd4_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd4_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd4_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd4_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd4_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd4_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd4_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd4_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd4_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd4_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd4_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd4_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd4_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor14 :  8;
    } reg;
} spmis_subsys_tl_cmd4_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd4_infor15 :  8;
    } reg;
} spmis_subsys_tl_cmd4_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd5_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd5_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd5_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd5_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd5_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd5_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd5_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd5_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd5_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd5_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd5_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd5_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd5_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd5_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor14 :  8;
    } reg;
} spmis_subsys_tl_cmd5_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd5_infor15 :  8;
    } reg;
} spmis_subsys_tl_cmd5_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd6_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd6_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd6_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd6_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd6_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd6_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd6_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd6_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd6_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd7_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd7_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd7_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd7_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd7_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd7_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd7_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd7_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd7_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd8_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd8_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd8_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd8_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd8_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd8_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd8_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd8_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd8_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd8_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd9_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd9_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd9_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd9_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd9_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd9_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd9_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd9_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd9_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd9_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd10_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd10_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd10_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd10_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd10_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd10_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd10_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd10_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd10_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd10_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd10_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd10_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd10_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd10_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd10_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor0 :  8;
    } reg;
} spmis_subsys_tl_cmd11_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor1 :  8;
    } reg;
} spmis_subsys_tl_cmd11_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor2 :  8;
    } reg;
} spmis_subsys_tl_cmd11_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor3 :  8;
    } reg;
} spmis_subsys_tl_cmd11_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor4 :  8;
    } reg;
} spmis_subsys_tl_cmd11_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor5 :  8;
    } reg;
} spmis_subsys_tl_cmd11_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor6 :  8;
    } reg;
} spmis_subsys_tl_cmd11_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor7 :  8;
    } reg;
} spmis_subsys_tl_cmd11_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor8 :  8;
    } reg;
} spmis_subsys_tl_cmd11_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor9 :  8;
    } reg;
} spmis_subsys_tl_cmd11_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor10 :  8;
    } reg;
} spmis_subsys_tl_cmd11_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor11 :  8;
    } reg;
} spmis_subsys_tl_cmd11_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor12 :  8;
    } reg;
} spmis_subsys_tl_cmd11_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor13 :  8;
    } reg;
} spmis_subsys_tl_cmd11_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor14 :  8;
    } reg;
} spmis_subsys_tl_cmd11_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_tl_cmd11_infor15 :  8;
    } reg;
} spmis_subsys_tl_cmd11_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid0_lp0_en :  1;
        unsigned int vrid0_lp1_en :  1;
        unsigned int reserved_0   :  6;
    } reg;
} spmis_subsys_vrid0_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid0_nml  :  8;
    } reg;
} spmis_subsys_vrid0_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid0_lp0  :  8;
    } reg;
} spmis_subsys_vrid0_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid0_lp1  :  8;
    } reg;
} spmis_subsys_vrid0_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid1_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid1_nml  :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid1_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid1_lp0  :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid1_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid1_lp1  :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid1_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid2_lp0_en :  1;
        unsigned int vrid2_lp1_en :  1;
        unsigned int reserved_0   :  6;
    } reg;
} spmis_subsys_vrid2_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid2_nml  :  8;
    } reg;
} spmis_subsys_vrid2_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid2_lp0  :  8;
    } reg;
} spmis_subsys_vrid2_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid2_lp1  :  8;
    } reg;
} spmis_subsys_vrid2_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid3_lp0_en :  1;
        unsigned int vrid3_lp1_en :  1;
        unsigned int reserved_0   :  6;
    } reg;
} spmis_subsys_vrid3_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid3_nml  :  8;
    } reg;
} spmis_subsys_vrid3_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid3_lp0  :  8;
    } reg;
} spmis_subsys_vrid3_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid3_lp1  :  8;
    } reg;
} spmis_subsys_vrid3_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid4_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid4_nml  :  8;
    } reg;
} spmis_subsys_vrid4_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid4_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid4_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid5_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid5_nml  :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid5_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid5_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid5_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid6_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid6_nml  :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid6_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid6_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid6_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid7_lp0_en :  1;
        unsigned int reserved_0   :  7;
    } reg;
} spmis_subsys_vrid7_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid7_nml  :  8;
    } reg;
} spmis_subsys_vrid7_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid7_lp0  :  8;
    } reg;
} spmis_subsys_vrid7_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid7_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid8_lp0_en :  1;
        unsigned int reserved_0   :  7;
    } reg;
} spmis_subsys_vrid8_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid8_nml  :  8;
    } reg;
} spmis_subsys_vrid8_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid8_lp0  :  8;
    } reg;
} spmis_subsys_vrid8_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid8_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid9_lp0_en :  1;
        unsigned int reserved_0   :  7;
    } reg;
} spmis_subsys_vrid9_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid9_nml  :  8;
    } reg;
} spmis_subsys_vrid9_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid9_lp0  :  8;
    } reg;
} spmis_subsys_vrid9_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid9_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid10_lp0_en :  1;
        unsigned int vrid10_lp1_en :  1;
        unsigned int reserved_0    :  6;
    } reg;
} spmis_subsys_vrid10_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid10_nml :  8;
    } reg;
} spmis_subsys_vrid10_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid10_lp0 :  8;
    } reg;
} spmis_subsys_vrid10_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid10_lp1 :  8;
    } reg;
} spmis_subsys_vrid10_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid11_lp0_en :  1;
        unsigned int vrid11_lp1_en :  1;
        unsigned int reserved_0    :  6;
    } reg;
} spmis_subsys_vrid11_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid11_nml :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid11_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid11_lp0 :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid11_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid11_lp1 :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid11_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid12_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid12_nml :  5;
        unsigned int reserved_0 :  3;
    } reg;
} spmis_subsys_vrid12_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid12_lp0 :  5;
        unsigned int reserved_0 :  3;
    } reg;
} spmis_subsys_vrid12_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid12_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid13_lp0_en :  1;
        unsigned int vrid13_lp1_en :  1;
        unsigned int reserved_0    :  6;
    } reg;
} spmis_subsys_vrid13_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid13_nml :  8;
    } reg;
} spmis_subsys_vrid13_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid13_lp0 :  8;
    } reg;
} spmis_subsys_vrid13_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid13_lp1 :  8;
    } reg;
} spmis_subsys_vrid13_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid14_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid14_nml :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid14_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid14_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid14_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid15_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid15_nml :  7;
        unsigned int reserved_0 :  1;
    } reg;
} spmis_subsys_vrid15_nml_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid15_lp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid15_lp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid0_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid1_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid2_slaveid :  4;
        unsigned int vrid2_bucknum :  3;
        unsigned int reserved_0    :  1;
    } reg;
} spmis_subsys_vrid2_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid3_slaveid :  4;
        unsigned int vrid3_bucknum :  3;
        unsigned int reserved_0    :  1;
    } reg;
} spmis_subsys_vrid3_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid4_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid5_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid6_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrid7_slaveid :  4;
        unsigned int vrid7_bucknum :  3;
        unsigned int reserved_0    :  1;
    } reg;
} spmis_subsys_vrid7_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid8_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid9_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid10_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid11_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid12_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid13_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid14_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  8;
    } reg;
} spmis_subsys_vrid15_sid_bknum_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_clk_gate_byp     :  1;
        unsigned int reserved_0          :  1;
        unsigned int spmi_topreg_clk_byp :  1;
        unsigned int reserved_1          :  5;
    } reg;
} spmis_subsys_clk_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_req_sta :  1;
        unsigned int reserved_0    :  7;
    } reg;
} spmis_subsys_per_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_infor0_sta :  8;
    } reg;
} spmis_subsys_per_req_infor0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_infor1_sta :  8;
    } reg;
} spmis_subsys_per_req_infor1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_db_sta :  8;
    } reg;
} spmis_subsys_cmd_db_sta_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_cur_sta :  8;
    } reg;
} spmis_subsys_tl_cur_sta_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_nxt_sta :  8;
    } reg;
} spmis_subsys_tl_nxt_sta_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_clash :  1;
        unsigned int reserved_0  :  7;
    } reg;
} spmis_subsys_tl_vr_clash_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_pad_sdata_ds_cfg :  1;
        unsigned int spmi_pad_sclk_ds_cfg  :  1;
        unsigned int spmi_pad_sdata_pe_cfg :  1;
        unsigned int spmi_pad_sclk_pe_cfg  :  1;
        unsigned int reserved_0            :  4;
    } reg;
} spmis_subsys_spmi_ds_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_clk_gate_sta :  1;
        unsigned int reserved_0      :  7;
    } reg;
} spmis_subsys_clk_gate_sta_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0     :  1;
        unsigned int tl_buck_lp_chg :  1;
        unsigned int reserved_1     :  6;
    } reg;
} spmis_subsys_tl_lp_chg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_buck1_lp_en :  1;
        unsigned int tl_buck2_lp_en :  1;
        unsigned int tl_buck3_lp_en :  1;
        unsigned int tl_buck4_lp_en :  1;
        unsigned int tl_buck5_lp_en :  1;
        unsigned int reserved_0     :  3;
    } reg;
} spmis_subsys_tl_lp_en0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0     :  2;
        unsigned int tl_buck6_lp_en :  1;
        unsigned int tl_buck7_lp_en :  1;
        unsigned int tl_buck8_lp_en :  1;
        unsigned int tl_buck9_lp_en :  1;
        unsigned int reserved_1     :  2;
    } reg;
} spmis_subsys_tl_lp_en1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_soc_lp_flg :  1;
        unsigned int reserved_0    :  7;
    } reg;
} spmis_subsys_tl_soc_lp_flg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu_int       :  1;
        unsigned int vbd_flg       :  1;
        unsigned int sf_irq        :  1;
        unsigned int tlok_flg      :  1;
        unsigned int dpu_pgvok_flg :  1;
        unsigned int ddr_pgvok_flg :  1;
        unsigned int reserved_0    :  2;
    } reg;
} spmis_subsys_per_infor_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_chg_0 :  1;
        unsigned int tl_vr_chg_1 :  1;
        unsigned int tl_vr_chg_2 :  1;
        unsigned int tl_vr_chg_3 :  1;
        unsigned int tl_vr_chg_4 :  1;
        unsigned int tl_vr_chg_5 :  1;
        unsigned int tl_vr_chg_6 :  1;
        unsigned int tl_vr_chg_7 :  1;
    } reg;
} spmis_subsys_tl_vr_chg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_chg_8  :  1;
        unsigned int tl_vr_chg_9  :  1;
        unsigned int tl_vr_chg_10 :  1;
        unsigned int tl_vr_chg_11 :  1;
        unsigned int tl_vr_chg_12 :  1;
        unsigned int tl_vr_chg_13 :  1;
        unsigned int tl_vr_chg_14 :  1;
        unsigned int tl_vr_chg_15 :  1;
    } reg;
} spmis_subsys_tl_vr_chg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_pwr_en_0 :  1;
        unsigned int tl_vr_pwr_en_1 :  1;
        unsigned int tl_vr_pwr_en_2 :  1;
        unsigned int tl_vr_pwr_en_3 :  1;
        unsigned int tl_vr_pwr_en_4 :  1;
        unsigned int tl_vr_pwr_en_5 :  1;
        unsigned int tl_vr_pwr_en_6 :  1;
        unsigned int tl_vr_pwr_en_7 :  1;
    } reg;
} spmis_subsys_tl_vr_pwr_en0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_pwr_en_8  :  1;
        unsigned int tl_vr_pwr_en_9  :  1;
        unsigned int tl_vr_pwr_en_10 :  1;
        unsigned int tl_vr_pwr_en_11 :  1;
        unsigned int tl_vr_pwr_en_12 :  1;
        unsigned int tl_vr_pwr_en_13 :  1;
        unsigned int tl_vr_pwr_en_14 :  1;
        unsigned int tl_vr_pwr_en_15 :  1;
    } reg;
} spmis_subsys_tl_vr_pwr_en1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_0 :  8;
    } reg;
} spmis_subsys_tl_vr_vset0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_1 :  8;
    } reg;
} spmis_subsys_tl_vr_vset1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_2 :  8;
    } reg;
} spmis_subsys_tl_vr_vset2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_3 :  8;
    } reg;
} spmis_subsys_tl_vr_vset3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_4 :  8;
    } reg;
} spmis_subsys_tl_vr_vset4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_5 :  8;
    } reg;
} spmis_subsys_tl_vr_vset5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_6 :  8;
    } reg;
} spmis_subsys_tl_vr_vset6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_7 :  8;
    } reg;
} spmis_subsys_tl_vr_vset7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_8 :  8;
    } reg;
} spmis_subsys_tl_vr_vset8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_9 :  8;
    } reg;
} spmis_subsys_tl_vr_vset9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_10 :  8;
    } reg;
} spmis_subsys_tl_vr_vset10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_11 :  8;
    } reg;
} spmis_subsys_tl_vr_vset11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_12 :  8;
    } reg;
} spmis_subsys_tl_vr_vset12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_13 :  8;
    } reg;
} spmis_subsys_tl_vr_vset13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_14 :  8;
    } reg;
} spmis_subsys_tl_vr_vset14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset_15 :  8;
    } reg;
} spmis_subsys_tl_vr_vset15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_rx_wcmd_err :  1;
        unsigned int spmi_rx_rcmd_err :  1;
        unsigned int spmi_rx_err_cmd  :  1;
        unsigned int spmi_ssc_err     :  1;
        unsigned int spmi_per_cmd_db  :  1;
        unsigned int reserved_0       :  3;
    } reg;
} spmis_subsys_spmi_err_infor_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_sr_cmd_end :  1;
        unsigned int spmi_sr_cmd_err :  1;
        unsigned int reserved_0      :  6;
    } reg;
} spmis_subsys_sr_cmd_end_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_sr_err_cnt :  3;
        unsigned int reserved_0    :  5;
    } reg;
} spmis_subsys_sr_err_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_err_sta_sel :  1;
        unsigned int reserved_0     :  7;
    } reg;
} spmis_subsys_err_sta_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_gpio2_switch_sel :  1;
        unsigned int reserved_0          :  7;
    } reg;
} spmis_subsys_gpio2_switch_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_gpio2_switch_byp :  1;
        unsigned int reserved_0          :  7;
    } reg;
} spmis_subsys_gpio2_switch_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int svr_err_addr :  5;
        unsigned int reserved_0   :  3;
    } reg;
} spmis_subsys_svr_err_addr_t;

#endif
