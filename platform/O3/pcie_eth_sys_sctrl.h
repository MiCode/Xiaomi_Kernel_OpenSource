/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pcie_eth_sys_sctrl
 *
 */

#ifndef __PCIE_ETH_SYS_SCTRL_REGIF_H__
#define __PCIE_ETH_SYS_SCTRL_REGIF_H__

#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_CLEAR                    0x0000
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_CLEAR_SC_NSFW_PCIE4_CLEAR_SHIFT        0
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR0                   0x0004
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR0_SC_NSFW_PCIE4_AWERROR_SHIFT     0
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR0_SC_NSFW_PCIE4_AWERROR_MASK      0x00000001
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR0_SC_NSFW_PCIE4_AWERROR_MID_SHIFT 1
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR0_SC_NSFW_PCIE4_AWERROR_MID_MASK  0x000001fe
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR1                   0x0008
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR2                   0x000c
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR2_SC_NSFW_PCIE4_ARERROR_SHIFT     0
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR2_SC_NSFW_PCIE4_ARERROR_MASK      0x00000001
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR2_SC_NSFW_PCIE4_ARERROR_MID_SHIFT 1
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR2_SC_NSFW_PCIE4_ARERROR_MID_MASK  0x000001fe
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_PCIE4_ERROR3                   0x0010
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_CLEAR                      0x0028
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_CLEAR_SC_NSFW_APB_CLEAR_SHIFT            0
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR0                     0x002c
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR0_SC_NSFW_APB_ERROR_SHIFT           0
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR0_SC_NSFW_APB_ERROR_MASK            0x00000001
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR0_SC_NSFW_APB_ERROR_MID_SHIFT       1
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR0_SC_NSFW_APB_ERROR_MID_MASK        0x000001fe
#define PCIE_ETH_SYS_SCTRL_NS_FIREWALL_APB_ERROR1                     0x0030
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID                                0x4000
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_ARSECSID_SHIFT                    0
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_ARSECSID_MASK                     0x00000001
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_ARSID_SHIFT                       1
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_ARSID_MASK                        0x000001fe
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_AWSECSID_SHIFT                    9
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_AWSECSID_MASK                     0x00000200
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_AWSID_SHIFT                       10
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SID_SC_TBU_ETH_AWSID_MASK                        0x0003fc00
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID0                             0x4004
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID1                             0x4008
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID2                             0x400c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID3                             0x4010
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID4                             0x4014
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID5                             0x4018
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID6                             0x401c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID7                             0x4020
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID8                             0x4024
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID9                             0x4028
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID10                            0x402c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID11                            0x4030
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID12                            0x4034
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID13                            0x4038
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID14                            0x403c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID15                            0x4040
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID16                            0x4044
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID17                            0x4048
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID18                            0x404c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID19                            0x4050
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID20                            0x4054
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID21                            0x4058
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID22                            0x405c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID23                            0x4060
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID24                            0x4064
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID25                            0x4068
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID26                            0x406c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID27                            0x4070
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID28                            0x4074
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID29                            0x4078
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID30                            0x407c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID31                            0x4080
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID32                            0x4084
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID33                            0x4088
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID34                            0x408c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID35                            0x4090
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID36                            0x4094
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID37                            0x4098
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID38                            0x409c
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID39                            0x40a0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID40                            0x40a4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID41                            0x40a8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID42                            0x40ac
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID43                            0x40b0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID44                            0x40b4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID45                            0x40b8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID46                            0x40bc
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID47                            0x40c0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID48                            0x40c4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID49                            0x40c8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID50                            0x40cc
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID51                            0x40d0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID52                            0x40d4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID53                            0x40d8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID54                            0x40dc
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID55                            0x40e0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID56                            0x40e4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID57                            0x40e8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID58                            0x40ec
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID59                            0x40f0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID60                            0x40f4
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID61                            0x40f8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID62                            0x40fc
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SID63                            0x4100
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID                             0x8000
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_ARSSID_SHIFT                 0
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_ARSSID_MASK                  0x000000ff
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_ARSSIDV_SHIFT                8
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_ARSSIDV_MASK                 0x00000100
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_AWSSID_SHIFT                 9
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_AWSSID_MASK                  0x0001fe00
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_AWSSIDV_SHIFT                17
#define PCIE_ETH_SYS_SCTRL_TBU_PCIE4_SSID_SC_TBU_PCIE4_AWSSIDV_MASK                 0x00020000
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID                               0x8004
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_ARSSID_SHIFT                     0
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_ARSSID_MASK                      0x000000ff
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_ARSSIDV_SHIFT                    8
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_ARSSIDV_MASK                     0x00000100
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_AWSSID_SHIFT                     9
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_AWSSID_MASK                      0x0001fe00
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_AWSSIDV_SHIFT                    17
#define PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID_SC_TBU_ETH_AWSSIDV_MASK                     0x00020000
#define PCIE_ETH_SYS_SCTRL_HSS2_RAM_CTRL_BUS_0                        0xc000
#define PCIE_ETH_SYS_SCTRL_HSS2_RAM_CTRL_BUS_1                        0xc004
#define PCIE_ETH_SYS_SCTRL_HSS2_RAM_CTRL_BUS_2                        0xc008
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG                          0xc00c
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_EN_SHIFT    2
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_EN_MASK     0x00000004
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_TX_EN_SHIFT           3
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_TX_EN_MASK            0x00000008
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_VAL_SHIFT   4
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_VAL_MASK    0x00000010
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_IMP_CTRL_SHIFT        5
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_IMP_CTRL_MASK         0x000003e0
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_CLK_SEL_SHIFT         10
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_CLK_SEL_MASK          0x00000c00
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_DE_EMP_EN_SHIFT       12
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_DE_EMP_EN_MASK        0x00001000
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_DE_EMP_SHIFT          13
#define PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_DE_EMP_MASK           0x0000e000
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG                          0xc010
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_PULL_DOWN_EN_SHIFT    2
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_PULL_DOWN_EN_MASK     0x00000004
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_TX_EN_SHIFT           3
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_TX_EN_MASK            0x00000008
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_PULL_DOWN_VAL_SHIFT   4
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_PULL_DOWN_VAL_MASK    0x00000010
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_IMP_CTRL_SHIFT        5
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_IMP_CTRL_MASK         0x000003e0
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_CLK_SEL_SHIFT         10
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_CLK_SEL_MASK          0x00000c00
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_DE_EMP_EN_SHIFT       12
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_DE_EMP_EN_MASK        0x00001000
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_DE_EMP_SHIFT          13
#define PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG_SW_PCIE1_DIFFBUF_DE_EMP_MASK           0x0000e000
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG                          0xc014
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_PULL_DOWN_EN_SHIFT    2
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_PULL_DOWN_EN_MASK     0x00000004
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_TX_EN_SHIFT           3
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_TX_EN_MASK            0x00000008
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_PULL_DOWN_VAL_SHIFT   4
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_PULL_DOWN_VAL_MASK    0x00000010
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_IMP_CTRL_SHIFT        5
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_IMP_CTRL_MASK         0x000003e0
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_CLK_SEL_SHIFT         10
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_CLK_SEL_MASK          0x00000c00
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_DE_EMP_EN_SHIFT       12
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_DE_EMP_EN_MASK        0x00001000
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_DE_EMP_SHIFT          13
#define PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG_SW_PCIE2_DIFFBUF_DE_EMP_MASK           0x0000e000
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG                          0xc018
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_PULL_DOWN_EN_SHIFT    2
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_PULL_DOWN_EN_MASK     0x00000004
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_TX_EN_SHIFT           3
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_TX_EN_MASK            0x00000008
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_PULL_DOWN_VAL_SHIFT   4
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_PULL_DOWN_VAL_MASK    0x00000010
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_IMP_CTRL_SHIFT        5
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_IMP_CTRL_MASK         0x000003e0
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_CLK_SEL_SHIFT         10
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_CLK_SEL_MASK          0x00000c00
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_DE_EMP_EN_SHIFT       12
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_DE_EMP_EN_MASK        0x00001000
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_DE_EMP_SHIFT          13
#define PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG_SW_PCIE3_DIFFBUF_DE_EMP_MASK           0x0000e000
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG                          0xc01c
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_PULL_DOWN_EN_SHIFT    2
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_PULL_DOWN_EN_MASK     0x00000004
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_TX_EN_SHIFT           3
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_TX_EN_MASK            0x00000008
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_PULL_DOWN_VAL_SHIFT   4
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_PULL_DOWN_VAL_MASK    0x00000010
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_IMP_CTRL_SHIFT        5
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_IMP_CTRL_MASK         0x000003e0
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_CLK_SEL_SHIFT         10
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_CLK_SEL_MASK          0x00000c00
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_DE_EMP_EN_SHIFT       12
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_DE_EMP_EN_MASK        0x00001000
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_DE_EMP_SHIFT          13
#define PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG_SW_PCIE4_DIFFBUF_DE_EMP_MASK           0x0000e000
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERF_GATE_BYPASS                     0xc020
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERF_GATE_BYPASS_PCIE4_PERF_GATE_BYPASS_SHIFT      0
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERF_GATE_BYPASS_PCIE4_PERF_GATE_BYPASS_MASK       0x00000001
#define PCIE_ETH_SYS_SCTRL_ETH_PERF_GATE_BYPASS                       0xc024
#define PCIE_ETH_SYS_SCTRL_ETH_PERF_GATE_BYPASS_ETH_PERF_GATE_BYPASS_SHIFT          0
#define PCIE_ETH_SYS_SCTRL_ETH_PERF_GATE_BYPASS_ETH_PERF_GATE_BYPASS_MASK           0x00000001
#define PCIE_ETH_SYS_SCTRL_PCIE_ETH_SYS_TESTPIN_SEL                   0xc028
#define PCIE_ETH_SYS_SCTRL_PCIE_ETH_SYS_TESTPIN_SEL_PCIE_ETH_SYS_TESTPIN_SEL_SHIFT  0
#define PCIE_ETH_SYS_SCTRL_PCIE_ETH_SYS_TESTPIN_SEL_PCIE_ETH_SYS_TESTPIN_SEL_MASK   0x00000001
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERFSTAT_IDLE_FALG                   0xc02c
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERFSTAT_IDLE_FALG_PCIE4_IDLE_FLAG_PERFSTAT_SHIFT  0
#define PCIE_ETH_SYS_SCTRL_PCIE4_PERFSTAT_IDLE_FALG_PCIE4_IDLE_FLAG_PERFSTAT_MASK   0x00000001
#define PCIE_ETH_SYS_SCTRL_ETH_PERFSTAT_IDLE_FALG                     0xc030
#define PCIE_ETH_SYS_SCTRL_ETH_PERFSTAT_IDLE_FALG_ETH_IDLE_FLAG_PERFSTAT_SHIFT      0
#define PCIE_ETH_SYS_SCTRL_ETH_PERFSTAT_IDLE_FALG_ETH_IDLE_FLAG_PERFSTAT_MASK       0x00000001
#define PCIE_ETH_SYS_SCTRL_ETH_SEL_REG                                0xc034
#define PCIE_ETH_SYS_SCTRL_ETH_SEL_REG_SEL_PCIE_ETH_SHIFT                           0
#define PCIE_ETH_SYS_SCTRL_ETH_SEL_REG_SEL_PCIE_ETH_MASK                            0x00000001
#define PCIE_ETH_SYS_SCTRL_PCIE_SUB2_ATE                              0xc038
#define PCIE_ETH_SYS_SCTRL_PCIE_SUB2_ATE_SUB2_MUX_SHIFT                             0
#define PCIE_ETH_SYS_SCTRL_PCIE_SUB2_ATE_SUB2_MUX_MASK                              0x00000001
#define PCIE_ETH_SYS_SCTRL_PCIE_SUB2_ATE_SUB2_SEL_RDATA_SHIFT                       1
#define PCIE_ETH_SYS_SCTRL_PCIE_SUB2_ATE_SUB2_SEL_RDATA_MASK                        0x00000002

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_pcie4_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_pcie4_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_pcie4_awerror     :  1;
        unsigned int sc_nsfw_pcie4_awerror_mid :  8;
        unsigned int reserved_0                : 23;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_pcie4_error0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_pcie4_awerror_addr : 32;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_pcie4_error1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_pcie4_arerror     :  1;
        unsigned int sc_nsfw_pcie4_arerror_mid :  8;
        unsigned int reserved_0                : 23;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_pcie4_error2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_pcie4_arerror_addr : 32;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_pcie4_error3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_apb_clear :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_apb_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_apb_error     :  1;
        unsigned int sc_nsfw_apb_error_mid :  8;
        unsigned int reserved_0            : 23;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_apb_error0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_nsfw_apb_error_addr : 32;
    } reg;
} pcie_eth_sys_sctrl_ns_firewall_apb_error1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_arsecsid :  1;
        unsigned int sc_tbu_eth_arsid    :  8;
        unsigned int sc_tbu_eth_awsecsid :  1;
        unsigned int sc_tbu_eth_awsid    :  8;
        unsigned int reserved_0          : 14;
    } reg;
} pcie_eth_sys_sctrl_tbu_eth_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_0  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_1  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_2  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_3  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_4  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_5  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_6  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_7  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_8  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_9  : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_10 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_11 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_12 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_13 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_14 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_15 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_16 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_17 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_18 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_19 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_20 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_21 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_22 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_23 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_24 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_25 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_26 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_27 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_28 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_29 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_30 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_31 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_32 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_33 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_34 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_35 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_36 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_37 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_38 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_39 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_40 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_41 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_42 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_43 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_44 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_45 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_46 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_47 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_48 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_49 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_50 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_51 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_52 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_53 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_54 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_55 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_56 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_57 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_58 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_59 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_60 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_61 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_62 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sid_map_63 : 32;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_sid63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_pcie4_arssid  :  8;
        unsigned int sc_tbu_pcie4_arssidv :  1;
        unsigned int sc_tbu_pcie4_awssid  :  8;
        unsigned int sc_tbu_pcie4_awssidv :  1;
        unsigned int reserved_0           : 14;
    } reg;
} pcie_eth_sys_sctrl_tbu_pcie4_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_tbu_eth_arssid  :  8;
        unsigned int sc_tbu_eth_arssidv :  1;
        unsigned int sc_tbu_eth_awssid  :  8;
        unsigned int sc_tbu_eth_awssidv :  1;
        unsigned int reserved_0         : 14;
    } reg;
} pcie_eth_sys_sctrl_tbu_eth_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_cfg_reg_0 : 32;
    } reg;
} pcie_eth_sys_sctrl_hss2_ram_ctrl_bus_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_cfg_reg_1 : 32;
    } reg;
} pcie_eth_sys_sctrl_hss2_ram_ctrl_bus_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_cfg_reg_2 : 32;
    } reg;
} pcie_eth_sys_sctrl_hss2_ram_ctrl_bus_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  2;
        unsigned int sw_pcie0_diffbuf_pull_down_en  :  1;
        unsigned int sw_pcie0_diffbuf_tx_en         :  1;
        unsigned int sw_pcie0_diffbuf_pull_down_val :  1;
        unsigned int sw_pcie0_diffbuf_imp_ctrl      :  5;
        unsigned int sw_pcie0_diffbuf_clk_sel       :  2;
        unsigned int sw_pcie0_diffbuf_de_emp_en     :  1;
        unsigned int sw_pcie0_diffbuf_de_emp        :  3;
        unsigned int reserved_1                     : 16;
    } reg;
} pcie_eth_sys_sctrl_pcie0_diffbuf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  2;
        unsigned int sw_pcie1_diffbuf_pull_down_en  :  1;
        unsigned int sw_pcie1_diffbuf_tx_en         :  1;
        unsigned int sw_pcie1_diffbuf_pull_down_val :  1;
        unsigned int sw_pcie1_diffbuf_imp_ctrl      :  5;
        unsigned int sw_pcie1_diffbuf_clk_sel       :  2;
        unsigned int sw_pcie1_diffbuf_de_emp_en     :  1;
        unsigned int sw_pcie1_diffbuf_de_emp        :  3;
        unsigned int reserved_1                     : 16;
    } reg;
} pcie_eth_sys_sctrl_pcie1_diffbuf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  2;
        unsigned int sw_pcie2_diffbuf_pull_down_en  :  1;
        unsigned int sw_pcie2_diffbuf_tx_en         :  1;
        unsigned int sw_pcie2_diffbuf_pull_down_val :  1;
        unsigned int sw_pcie2_diffbuf_imp_ctrl      :  5;
        unsigned int sw_pcie2_diffbuf_clk_sel       :  2;
        unsigned int sw_pcie2_diffbuf_de_emp_en     :  1;
        unsigned int sw_pcie2_diffbuf_de_emp        :  3;
        unsigned int reserved_1                     : 16;
    } reg;
} pcie_eth_sys_sctrl_pcie2_diffbuf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  2;
        unsigned int sw_pcie3_diffbuf_pull_down_en  :  1;
        unsigned int sw_pcie3_diffbuf_tx_en         :  1;
        unsigned int sw_pcie3_diffbuf_pull_down_val :  1;
        unsigned int sw_pcie3_diffbuf_imp_ctrl      :  5;
        unsigned int sw_pcie3_diffbuf_clk_sel       :  2;
        unsigned int sw_pcie3_diffbuf_de_emp_en     :  1;
        unsigned int sw_pcie3_diffbuf_de_emp        :  3;
        unsigned int reserved_1                     : 16;
    } reg;
} pcie_eth_sys_sctrl_pcie3_diffbuf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                     :  2;
        unsigned int sw_pcie4_diffbuf_pull_down_en  :  1;
        unsigned int sw_pcie4_diffbuf_tx_en         :  1;
        unsigned int sw_pcie4_diffbuf_pull_down_val :  1;
        unsigned int sw_pcie4_diffbuf_imp_ctrl      :  5;
        unsigned int sw_pcie4_diffbuf_clk_sel       :  2;
        unsigned int sw_pcie4_diffbuf_de_emp_en     :  1;
        unsigned int sw_pcie4_diffbuf_de_emp        :  3;
        unsigned int reserved_1                     : 16;
    } reg;
} pcie_eth_sys_sctrl_pcie4_diffbuf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie4_perf_gate_bypass :  1;
        unsigned int reserved_0             : 31;
    } reg;
} pcie_eth_sys_sctrl_pcie4_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_perf_gate_bypass :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pcie_eth_sys_sctrl_eth_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie_eth_sys_testpin_sel :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pcie_eth_sys_sctrl_pcie_eth_sys_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie4_idle_flag_perfstat :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pcie_eth_sys_sctrl_pcie4_perfstat_idle_falg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_idle_flag_perfstat :  1;
        unsigned int reserved_0             : 31;
    } reg;
} pcie_eth_sys_sctrl_eth_perfstat_idle_falg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_pcie_eth :  1;
        unsigned int reserved_0   : 31;
    } reg;
} pcie_eth_sys_sctrl_eth_sel_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sub2_mux       :  1;
        unsigned int sub2_sel_rdata :  1;
        unsigned int reserved_0     : 30;
    } reg;
} pcie_eth_sys_sctrl_pcie_sub2_ate_t;

#endif
