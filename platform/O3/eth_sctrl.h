/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for eth_sctrl
 *
 */

#ifndef __ETH_SCTRL_REGIF_H__
#define __ETH_SCTRL_REGIF_H__

#define ETH_SCTRL_OBV0                         0x0000
#define ETH_SCTRL_OBV0_RST_CLK_TX_312PT5_N_SHIFT                   0
#define ETH_SCTRL_OBV0_RST_CLK_TX_312PT5_N_MASK                    0x00000001
#define ETH_SCTRL_OBV0_RST_CLK_RX_312PT5_N_SHIFT                   1
#define ETH_SCTRL_OBV0_RST_CLK_RX_312PT5_N_MASK                    0x00000002
#define ETH_SCTRL_OBV0_RST_CLK_APP_N_SHIFT                         2
#define ETH_SCTRL_OBV0_RST_CLK_APP_N_MASK                          0x00000004
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_PTP_SHIFT                      3
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_PTP_MASK                       0x00000008
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_LOCAL_PTP_SHIFT                4
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_LOCAL_PTP_MASK                 0x00000010
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_CSR_SHIFT                      5
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_CSR_MASK                       0x00000020
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_APP_SHIFT                      6
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_APP_MASK                       0x00000040
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_TX_SHIFT                       7
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_TX_MASK                        0x00000080
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_RX_SHIFT                       8
#define ETH_SCTRL_OBV0_ACTV_RST_CLK_RX_MASK                        0x00000100
#define ETH_SCTRL_OBV0_XGMAC_SBD_RST_IN_PRGS_SHIFT                 9
#define ETH_SCTRL_OBV0_XGMAC_SBD_RST_IN_PRGS_MASK                  0x00000200
#define ETH_SCTRL_OBV0_CR_TS_TIME_SRC_SEL_SHIFT                    10
#define ETH_SCTRL_OBV0_CR_TS_TIME_SRC_SEL_MASK                     0x00000400
#define ETH_SCTRL_OBV0_CR_PPS_TIME_SRC_SEL_SHIFT                   11
#define ETH_SCTRL_OBV0_CR_PPS_TIME_SRC_SEL_MASK                    0x00000800
#define ETH_SCTRL_OBV0_CR_SCH_TIME_SRC_SEL_SHIFT                   12
#define ETH_SCTRL_OBV0_CR_SCH_TIME_SRC_SEL_MASK                    0x00001000
#define ETH_SCTRL_OBV0_XGMAC_TX_ACTIVE_SHIFT                       13
#define ETH_SCTRL_OBV0_XGMAC_TX_ACTIVE_MASK                        0x00002000
#define ETH_SCTRL_OBV0_XGMAC_RX_ACTIVE_SHIFT                       14
#define ETH_SCTRL_OBV0_XGMAC_RX_ACTIVE_MASK                        0x00004000
#define ETH_SCTRL_OBV0_MTL_TX_ACTIVE_SHIFT                         15
#define ETH_SCTRL_OBV0_MTL_TX_ACTIVE_MASK                          0x00008000
#define ETH_SCTRL_OBV0_MTL_RX_ACTIVE_SHIFT                         16
#define ETH_SCTRL_OBV0_MTL_RX_ACTIVE_MASK                          0x00010000
#define ETH_SCTRL_OBV0_XPCS_RESET_N_SHIFT                          17
#define ETH_SCTRL_OBV0_XPCS_RESET_N_MASK                           0x00020000
#define ETH_SCTRL_OBV0_XGMAC_CACTIVE_SHIFT                         18
#define ETH_SCTRL_OBV0_XGMAC_CACTIVE_MASK                          0x00040000
#define ETH_SCTRL_OBV0_SBD_TX_CLK_GATING_CTRL_SHIFT                19
#define ETH_SCTRL_OBV0_SBD_TX_CLK_GATING_CTRL_MASK                 0x00080000
#define ETH_SCTRL_OBV60                        0x0004
#define ETH_SCTRL_OBV60_ETHPMT_LPMCU_INTR_STATUS_SHIFT             0
#define ETH_SCTRL_OBV60_ETHPMT_LPMCU_INTR_STATUS_MASK              0x00000003
#define ETH_SCTRL_OBV60_ETHPMT_ACPU_INTR_STATUS_SHIFT              2
#define ETH_SCTRL_OBV60_ETHPMT_ACPU_INTR_STATUS_MASK               0x0000000c
#define ETH_SCTRL_OBV60_ETHPMT_ADSP_INTR_STATUS_SHIFT              4
#define ETH_SCTRL_OBV60_ETHPMT_ADSP_INTR_STATUS_MASK               0x00000030
#define ETH_SCTRL_OBV60_ETHPMT_SH_INTR_STATUS_SHIFT                6
#define ETH_SCTRL_OBV60_ETHPMT_SH_INTR_STATUS_MASK                 0x000000c0
#define ETH_SCTRL_CFG60                        0x0008
#define ETH_SCTRL_CFG60_ETH_IDLE_SHIFT                             0
#define ETH_SCTRL_CFG60_ETH_IDLE_MASK                              0x00000001
#define ETH_SCTRL_OBV61                        0x000c
#define ETH_SCTRL_OBV61_ETH_ACPU_INTR_STATUS_SHIFT                 0
#define ETH_SCTRL_OBV61_ETH_ACPU_INTR_STATUS_MASK                  0x007fffff
#define ETH_SCTRL_OBV62                        0x0010
#define ETH_SCTRL_OBV62_ETH_ADSP_INTR_STATUS_SHIFT                 0
#define ETH_SCTRL_OBV62_ETH_ADSP_INTR_STATUS_MASK                  0x0007ffff
#define ETH_SCTRL_CFG0                         0x0014
#define ETH_SCTRL_CFG1                         0x0018
#define ETH_SCTRL_CFG2                         0x001c
#define ETH_SCTRL_CFG3                         0x0020
#define ETH_SCTRL_OBV5                         0x0028
#define ETH_SCTRL_OBV5_MCGR_DMA_REQ_SHIFT                          0
#define ETH_SCTRL_OBV5_MCGR_DMA_REQ_MASK                           0x00000001
#define ETH_SCTRL_OBV51                        0x0030
#define ETH_SCTRL_OBV11                        0x0048
#define ETH_SCTRL_OBV12                        0x004c
#define ETH_SCTRL_CFG7                         0x0050
#define ETH_SCTRL_CFG8                         0x0054
#define ETH_SCTRL_CFG9                         0x0058
#define ETH_SCTRL_CFG9_CFG_XGMAC_DFC_VLD_SHIFT                     0
#define ETH_SCTRL_OBV13                        0x005c
#define ETH_SCTRL_OBV13_SBD_AR_DMA_CH_NO_SHIFT                     0
#define ETH_SCTRL_OBV13_SBD_AR_DMA_CH_NO_MASK                      0x0000000f
#define ETH_SCTRL_OBV13_SBD_AW_DMA_CH_NO_SHIFT                     4
#define ETH_SCTRL_OBV13_SBD_AW_DMA_CH_NO_MASK                      0x00000070
#define ETH_SCTRL_OBV13_SBD_W_DMA_CH_NO_SHIFT                      7
#define ETH_SCTRL_OBV13_SBD_W_DMA_CH_NO_MASK                       0x00000380
#define ETH_SCTRL_OBV14                        0x0060
#define ETH_SCTRL_OBV14_CSYSACK_SYNC_SHIFT                         0
#define ETH_SCTRL_OBV14_CSYSACK_SYNC_MASK                          0x00000001
#define ETH_SCTRL_OBV15                        0x0068
#define ETH_SCTRL_OBV15_ATI_DATATXON_SHIFT                         0
#define ETH_SCTRL_OBV15_ATI_DATATXON_MASK                          0x00000001
#define ETH_SCTRL_OBV15_ATI_PMAC_TXON_SHIFT                        1
#define ETH_SCTRL_OBV15_ATI_PMAC_TXON_MASK                         0x00000002
#define ETH_SCTRL_OBV15_ATI_PMAC_ACTV_SHIFT                        2
#define ETH_SCTRL_OBV15_ATI_PMAC_ACTV_MASK                         0x00000004
#define ETH_SCTRL_OBV16                        0x006c
#define ETH_SCTRL_OBV16_MTI_TX_PAUSE_SYNC_SHIFT                    0
#define ETH_SCTRL_OBV16_MTI_TX_PAUSE_SYNC_MASK                     0x00000001
#define ETH_SCTRL_OBV17                        0x0070
#define ETH_SCTRL_OBV17_SBD_PWR_DOWN_ACK_SHIFT                     0
#define ETH_SCTRL_OBV17_SBD_PWR_DOWN_ACK_MASK                      0x00000001
#define ETH_SCTRL_OBV18                        0x0074
#define ETH_SCTRL_OBV18_MAC_SPEED_SHIFT                            0
#define ETH_SCTRL_OBV18_MAC_SPEED_MASK                             0x00000007
#define ETH_SCTRL_OBV19                        0x0078
#define ETH_SCTRL_OBV19_LOOPBACK_MODE_SHIFT                        0
#define ETH_SCTRL_OBV19_LOOPBACK_MODE_MASK                         0x00000001
#define ETH_SCTRL_OBV20                        0x007c
#define ETH_SCTRL_OBV20_SBD_TXDMA_STATUS_SHIFT                     0
#define ETH_SCTRL_OBV20_SBD_TXDMA_STATUS_MASK                      0x000000ff
#define ETH_SCTRL_OBV20_SBD_RXDMA_STATUS_SHIFT                     8
#define ETH_SCTRL_OBV20_SBD_RXDMA_STATUS_MASK                      0x0000ff00
#define ETH_SCTRL_CFG50                        0x0080
#define ETH_SCTRL_CFG50_CFG_PHY_INTF_SEL_SHIFT                     0
#define ETH_SCTRL_CFG50_CFG_PHY_INTF_SEL_MASK                      0x00000003
#define ETH_SCTRL_CFG11                        0x0084
#define ETH_SCTRL_CFG11_CFG_SBD_PC_TIM_WDW_SHIFT                   0
#define ETH_SCTRL_CFG11_CFG_SBD_PC_TIM_WDW_MASK                    0x0000000f
#define ETH_SCTRL_CFG11_CFG_SBD_FLOWCTRL_SHIFT                     4
#define ETH_SCTRL_CFG11_CFG_SBD_FLOWCTRL_MASK                      0x00000ff0
#define ETH_SCTRL_CFG11_CFG_SBD_ENDIANNESS_SHIFT                   12
#define ETH_SCTRL_CFG11_CFG_SBD_ENDIANNESS_MASK                    0x00001000
#define ETH_SCTRL_CFG11_CFG_SBD_LPITXEN_SHIFT                      14
#define ETH_SCTRL_CFG11_CFG_SBD_LPITXEN_MASK                       0x00004000
#define ETH_SCTRL_CFG11_CFG_SBD_LPI_LINK_STS_SHIFT                 15
#define ETH_SCTRL_CFG11_CFG_SBD_LPI_LINK_STS_MASK                  0x00008000
#define ETH_SCTRL_CFG11_CFG_SPEED_SEL_SHIFT                        16
#define ETH_SCTRL_CFG11_CFG_SPEED_SEL_MASK                         0x00070000
#define ETH_SCTRL_CFG12                        0x0088
#define ETH_SCTRL_CFG12_CFG_SBD_MACADDR_H_SHIFT                    0
#define ETH_SCTRL_CFG12_CFG_SBD_MACADDR_H_MASK                     0x0001ffff
#define ETH_SCTRL_CFG13                        0x008c
#define ETH_SCTRL_CFG14                        0x0090
#define ETH_SCTRL_CFG14_PTP_AUX_TS_TRIG_SHIFT                      0
#define ETH_SCTRL_CFG14_PTP_AUX_TS_TRIG_MASK                       0x0000000f
#define ETH_SCTRL_CFG15                        0x0094
#define ETH_SCTRL_CFG15_CFG_MCG_PST_TRIG_SHIFT                     0
#define ETH_SCTRL_CFG15_CFG_MCG_PST_TRIG_MASK                      0x00000001
#define ETH_SCTRL_CFG16                        0x0098
#define ETH_SCTRL_CFG16_CFG_MCGR_DMA_ACK_SHIFT                     0
#define ETH_SCTRL_CFG19                        0x00a4
#define ETH_SCTRL_CFG19_CFG_SBD_PMAC_HOLD_SHIFT                    0
#define ETH_SCTRL_CFG19_CFG_SBD_PMAC_HOLD_MASK                     0x00000001
#define ETH_SCTRL_CFG20                        0x00a8
#define ETH_SCTRL_CFG20_CFG_PWR_ISOLATE_SHIFT                      0
#define ETH_SCTRL_CFG20_CFG_PWR_ISOLATE_MASK                       0x00000001
#define ETH_SCTRL_CFG20_CFG_PWR_CLAMP_CTRL_SHIFT                   1
#define ETH_SCTRL_CFG20_CFG_PWR_CLAMP_CTRL_MASK                    0x00000002
#define ETH_SCTRL_CFG20_CFG_PWR_DOWN_CTRL_SHIFT                    2
#define ETH_SCTRL_CFG20_CFG_PWR_DOWN_CTRL_MASK                     0x00000004
#define ETH_SCTRL_CFG21                        0x00ac
#define ETH_SCTRL_CFG21_CFG_SBD_TXDMA_START_SHIFT                  0
#define ETH_SCTRL_CFG21_CFG_SBD_TXDMA_START_MASK                   0x000000ff
#define ETH_SCTRL_CFG21_CFG_SBD_RXDMA_START_SHIFT                  8
#define ETH_SCTRL_CFG21_CFG_SBD_RXDMA_START_MASK                   0x0000ff00
#define ETH_SCTRL_OBV21                        0x00bc
#define ETH_SCTRL_OBV21_XPCS_2PT5G_MODE_SHIFT                      0
#define ETH_SCTRL_OBV21_XPCS_2PT5G_MODE_MASK                       0x00000001
#define ETH_SCTRL_OBV21_XPCS_XGM_2PT5G_SHIFT                       1
#define ETH_SCTRL_OBV21_XPCS_XGM_2PT5G_MASK                        0x00000002
#define ETH_SCTRL_OBV22                        0x00c0
#define ETH_SCTRL_OBV22_XPCS_LINK_STATUS_SHIFT                     0
#define ETH_SCTRL_OBV22_XPCS_LINK_STATUS_MASK                      0x00000001
#define ETH_SCTRL_OBV24                        0x00c4
#define ETH_SCTRL_OBV24_XPCS_SGMII_LINK_STS_SHIFT                  0
#define ETH_SCTRL_OBV24_XPCS_SGMII_LINK_STS_MASK                   0x00000001
#define ETH_SCTRL_OBV24_XPCS_SGMII_FULL_DUPLEX_SHIFT               1
#define ETH_SCTRL_OBV24_XPCS_SGMII_FULL_DUPLEX_MASK                0x00000002
#define ETH_SCTRL_OBV24_XPCS_SGMII_MODE_SHIFT                      2
#define ETH_SCTRL_OBV24_XPCS_SGMII_MODE_MASK                       0x00000004
#define ETH_SCTRL_OBV25                        0x00c8
#define ETH_SCTRL_OBV25_XPCS_LINK_SPEED_SHIFT                      0
#define ETH_SCTRL_OBV25_XPCS_LINK_SPEED_MASK                       0x00000003
#define ETH_SCTRL_OBV26                        0x00cc
#define ETH_SCTRL_OBV26_XPCS_LRX_ACTIVE_SHIFT                      0
#define ETH_SCTRL_OBV26_XPCS_LRX_ACTIVE_MASK                       0x00000001
#define ETH_SCTRL_OBV27                        0x00d0
#define ETH_SCTRL_OBV28                        0x00d4
#define ETH_SCTRL_OBV29                        0x00d8
#define ETH_SCTRL_OBV30                        0x00dc
#define ETH_SCTRL_OBV30_XPCS_DBG_BUS_CLK_XGXS_TX_99TO96_SHIFT      0
#define ETH_SCTRL_OBV30_XPCS_DBG_BUS_CLK_XGXS_TX_99TO96_MASK       0x0000000f
#define ETH_SCTRL_OBV31                        0x00e0
#define ETH_SCTRL_OBV32                        0x00e4
#define ETH_SCTRL_OBV33                        0x00e8
#define ETH_SCTRL_OBV34                        0x00ec
#define ETH_SCTRL_OBV34_XPCS_DBG_BUS_CLK_XGXS_RX0_97TO96_SHIFT     0
#define ETH_SCTRL_OBV34_XPCS_DBG_BUS_CLK_XGXS_RX0_97TO96_MASK      0x00000003
#define ETH_SCTRL_OBV37                        0x00f8
#define ETH_SCTRL_OBV37_XPCS_DBG_BUS_CLK_EEE_SHIFT                 0
#define ETH_SCTRL_OBV37_XPCS_DBG_BUS_CLK_EEE_MASK                  0x00000007
#define ETH_SCTRL_OBV38                        0x00fc
#define ETH_SCTRL_OBV38_XPCS_DBG_BUS_CLK_CSR_SHIFT                 0
#define ETH_SCTRL_OBV38_XPCS_DBG_BUS_CLK_CSR_MASK                  0x0001ffff
#define ETH_SCTRL_OBV63                        0x0118
#define ETH_SCTRL_OBV63_ETH_SH_INTR_STATUS_SHIFT                   0
#define ETH_SCTRL_OBV63_ETH_SH_INTR_STATUS_MASK                    0x0007ffff
#define ETH_SCTRL_OBV64                        0x011c
#define ETH_SCTRL_OBV64_ETH_LPMCU_INTR_STATUS_SHIFT                0
#define ETH_SCTRL_OBV64_ETH_LPMCU_INTR_STATUS_MASK                 0x0007ffff
#define ETH_SCTRL_CFG31                        0x0124
#define ETH_SCTRL_CFG31_CFG_SBD_PC_TIM_WDW_SYNCPULSE_SHIFT         0
#define ETH_SCTRL_CFG32                        0x0128
#define ETH_SCTRL_CFG32_CFG_PPS_STAGE_SHIFT                        2
#define ETH_SCTRL_CFG32_CFG_PPS_STAGE_MASK                         0x0000003c
#define ETH_SCTRL_CFG34                        0x0130
#define ETH_SCTRL_CFG34_ETH_PARTID_SHIFT                           0
#define ETH_SCTRL_CFG34_ETH_PARTID_MASK                            0x0000001f
#define ETH_SCTRL_OBV65                        0x0134
#define ETH_SCTRL_OBV65_RESETOUT_B_SWITCH_F_SHIFT                  0
#define ETH_SCTRL_OBV65_RESETOUT_B_SWITCH_F_MASK                   0x00000001
#define ETH_SCTRL_OBV65_RESETDONE_F_SHIFT                          1
#define ETH_SCTRL_OBV65_RESETDONE_F_MASK                           0x00000002
#define ETH_SCTRL_OBV65_PMA_RESET_OUT_F_SHIFT                      2
#define ETH_SCTRL_OBV65_PMA_RESET_OUT_F_MASK                       0x00000004
#define ETH_SCTRL_OBV65_MMCM_LOCKED_OUT_F_SHIFT                    3
#define ETH_SCTRL_OBV65_MMCM_LOCKED_OUT_F_MASK                     0x00000008
#define ETH_SCTRL_OBV65_GTPOWERGOOD_F_SHIFT                        4
#define ETH_SCTRL_OBV65_GTPOWERGOOD_F_MASK                         0x00000010
#define ETH_SCTRL_OBV65_STATUS_VECTOR_F_SHIFT                      5
#define ETH_SCTRL_OBV65_STATUS_VECTOR_F_MASK                       0x001fffe0
#define ETH_SCTRL_CFG35                        0x0138
#define ETH_SCTRL_CFG35_PHY_ADDR_F_SHIFT                           0
#define ETH_SCTRL_CFG35_PHY_ADDR_F_MASK                            0x0000001f
#define ETH_SCTRL_CFG36                        0x013c
#define ETH_SCTRL_CFG36_CFG_VECTOR_F_SHIFT                         0
#define ETH_SCTRL_CFG36_CFG_VECTOR_F_MASK                          0x0000001f
#define ETH_SCTRL_CFG37                        0x0140
#define ETH_SCTRL_CFG37_CFG_VLD_F_SHIFT                            0
#define ETH_SCTRL_CFG37_CFG_VLD_F_MASK                             0x00000001
#define ETH_SCTRL_CFG38                        0x0144
#define ETH_SCTRL_CFG38_AN_RESTART_CFG_F_SHIFT                     0
#define ETH_SCTRL_CFG38_AN_RESTART_CFG_F_MASK                      0x00000001
#define ETH_SCTRL_CFG38_AN_ADV_CFG_VAL_F_SHIFT                     1
#define ETH_SCTRL_CFG38_AN_ADV_CFG_VAL_F_MASK                      0x00000002
#define ETH_SCTRL_CFG38_AN_ADV_CFG_VEC_F_SHIFT                     2
#define ETH_SCTRL_CFG38_AN_ADV_CFG_VEC_F_MASK                      0x0003fffc
#define ETH_SCTRL_CFG39                        0x0148
#define ETH_SCTRL_CFG39_SPEED_IS_100_F_SHIFT                       0
#define ETH_SCTRL_CFG39_SPEED_IS_100_F_MASK                        0x00000001
#define ETH_SCTRL_CFG39_SPEED_IS_10_100_F_SHIFT                    1
#define ETH_SCTRL_CFG39_SPEED_IS_10_100_F_MASK                     0x00000002
#define ETH_SCTRL_CFG40                        0x014c
#define ETH_SCTRL_CFG40_SIGNAL_DETECT_F_SHIFT                      0
#define ETH_SCTRL_CFG40_SIGNAL_DETECT_F_MASK                       0x00000001
#define ETH_SCTRL_CFG41                        0x0150
#define ETH_SCTRL_CFG41_SGMII_RGMII_SEL_SHIFT                      0
#define ETH_SCTRL_CFG41_SGMII_RGMII_SEL_MASK                       0x00000001
#define ETH_SCTRL_CFG42                        0x0154
#define ETH_SCTRL_CFG42_PWR_EN_BUCK3V3_F_SHIFT                     0
#define ETH_SCTRL_CFG42_PWR_EN_BUCK3V3_F_MASK                      0x00000001
#define ETH_SCTRL_CFG42_PWR_EN_BUCK1V38_F_SHIFT                    1
#define ETH_SCTRL_CFG42_PWR_EN_BUCK1V38_F_MASK                     0x00000002
#define ETH_SCTRL_CFG42_PWR_EN_1V8_BAK_F_SHIFT                     2
#define ETH_SCTRL_CFG42_PWR_EN_1V8_BAK_F_MASK                      0x00000004
#define ETH_SCTRL_CFG42_PWR_EN_1V0_BAK_F_SHIFT                     3
#define ETH_SCTRL_CFG42_PWR_EN_1V0_BAK_F_MASK                      0x00000008
#define ETH_SCTRL_CFG42_PWR_EN_3V3_PSD_SWITCH_F_SHIFT              4
#define ETH_SCTRL_CFG42_PWR_EN_3V3_PSD_SWITCH_F_MASK               0x00000010
#define ETH_SCTRL_CFG42_PWR_EN_3V3_SWITCH_F_SHIFT                  5
#define ETH_SCTRL_CFG42_PWR_EN_3V3_SWITCH_F_MASK                   0x00000020
#define ETH_SCTRL_CFG42_PWR_EN_3V3_PHY_F_SHIFT                     6
#define ETH_SCTRL_CFG42_PWR_EN_3V3_PHY_F_MASK                      0x00000040
#define ETH_SCTRL_CFG44                        0x015c
#define ETH_SCTRL_CFG44_PSD_WAKE_SWITCH_F_SHIFT                    0
#define ETH_SCTRL_CFG44_PSD_WAKE_SWITCH_F_MASK                     0x00000001
#define ETH_SCTRL_OBV66                        0x0160
#define ETH_SCTRL_OBV66_ETHDMATX_SH_INTR_STATUS_SHIFT              0
#define ETH_SCTRL_OBV66_ETHDMATX_SH_INTR_STATUS_MASK               0x000000ff
#define ETH_SCTRL_OBV67                        0x0164
#define ETH_SCTRL_OBV67_ETHDMATX_ADSP_INTR_STATUS_SHIFT            0
#define ETH_SCTRL_OBV67_ETHDMATX_ADSP_INTR_STATUS_MASK             0x000000ff
#define ETH_SCTRL_CFG45                        0x0168
#define ETH_SCTRL_CFG45_MASK_PME_N_PHY_SHIFT                       0
#define ETH_SCTRL_CFG45_MASK_PME_N_PHY_MASK                        0x00000001
#define ETH_SCTRL_CFG45_MASK_N_SWITCH_SHIFT                        1
#define ETH_SCTRL_CFG45_MASK_N_SWITCH_MASK                         0x00000002
#define ETH_SCTRL_CFG45_MASK_N_PHY_SHIFT                           2
#define ETH_SCTRL_CFG45_MASK_N_PHY_MASK                            0x00000004
#define ETH_SCTRL_CFG45_MASK_AN_INTR_SHIFT                         3
#define ETH_SCTRL_CFG45_MASK_AN_INTR_MASK                          0x00000008
#define ETH_SCTRL_CFG46                        0x016c
#define ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_SHIFT                   0
#define ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK                    0x00000001
#define ETH_SCTRL_CFG46_SW_XPCS_XGM_2PT5G_SHIFT                    1
#define ETH_SCTRL_CFG46_SW_XPCS_XGM_2PT5G_MASK                     0x00000002
#define ETH_SCTRL_CFG46_SW_HW_CTL_FLAG_SHIFT                       2
#define ETH_SCTRL_CFG46_SW_HW_CTL_FLAG_MASK                        0x00000004
#define ETH_SCTRL_CFG47                        0x0170
#define ETH_SCTRL_CFG47_DIV_REFCLK_SHIFT                           0
#define ETH_SCTRL_CFG47_DIV_REFCLK_MASK                            0x0000003f
#define ETH_SCTRL_CFG47_GT_CLK_RX0_SHIFT                           6
#define ETH_SCTRL_CFG47_GT_CLK_RX0_MASK                            0x00000040
#define ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_SHIFT                     7
#define ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_MASK                      0x00000080
#define ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_SHIFT                    8
#define ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_MASK                     0x00000100
#define ETH_SCTRL_CFG48                        0x0174
#define ETH_SCTRL_CFG48_GT_AUTO_SBD_TX_CLK_GATING_CTRL_BYPASS_SHIFT 0
#define ETH_SCTRL_CFG48_GT_AUTO_SBD_TX_CLK_GATING_CTRL_BYPASS_MASK  0x00000001
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LRX_CLK_GAT_BYPASS_SHIFT      1
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LRX_CLK_GAT_BYPASS_MASK       0x00000002
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LPITX_QUIET_BYPASS_SHIFT      2
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LPITX_QUIET_BYPASS_MASK       0x00000004
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LPIRX_QUIET_BYPASS_SHIFT      3
#define ETH_SCTRL_CFG48_GT_AUTO_XPCS_LPIRX_QUIET_BYPASS_MASK       0x00000008
#define ETH_SCTRL_CFG49_SET                    0x0178
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_TXPATH_SHIFT              2
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_RXPATH_SHIFT              3
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_TXPATH_INV_SHIFT          4
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_RXPATH_INV_SHIFT          5
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMIIRX_SHIFT                   6
#define ETH_SCTRL_CFG49_SET_GT_CLK_XGMIITX_SHIFT                   7
#define ETH_SCTRL_CFG49_SET_GT_CLK_MIITX_SHIFT                     8
#define ETH_SCTRL_CFG49_SET_GT_CLK_MIIRX_SHIFT                     9
#define ETH_SCTRL_CFG49_SET_GT_CLK_CKO_ALIVE_SHIFT                 10
#define ETH_SCTRL_CFG49_SET_GT_CLK_EEE_SHIFT                       11
#define ETH_SCTRL_CFG49_CLR                    0x017c
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_TXPATH_SHIFT              2
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_RXPATH_SHIFT              3
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_TXPATH_INV_SHIFT          4
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_RXPATH_INV_SHIFT          5
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMIIRX_SHIFT                   6
#define ETH_SCTRL_CFG49_CLR_GT_CLK_XGMIITX_SHIFT                   7
#define ETH_SCTRL_CFG49_CLR_GT_CLK_MIITX_SHIFT                     8
#define ETH_SCTRL_CFG49_CLR_GT_CLK_MIIRX_SHIFT                     9
#define ETH_SCTRL_CFG49_CLR_GT_CLK_CKO_ALIVE_SHIFT                 10
#define ETH_SCTRL_CFG49_CLR_GT_CLK_EEE_SHIFT                       11
#define ETH_SCTRL_CFG49_READ                   0x0180
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_TXPATH_SHIFT             2
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_TXPATH_MASK              0x00000004
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_RXPATH_SHIFT             3
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_RXPATH_MASK              0x00000008
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_TXPATH_INV_SHIFT         4
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_TXPATH_INV_MASK          0x00000010
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_RXPATH_INV_SHIFT         5
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMAC_RXPATH_INV_MASK          0x00000020
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMIIRX_SHIFT                  6
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMIIRX_MASK                   0x00000040
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMIITX_SHIFT                  7
#define ETH_SCTRL_CFG49_READ_GT_CLK_XGMIITX_MASK                   0x00000080
#define ETH_SCTRL_CFG49_READ_GT_CLK_MIITX_SHIFT                    8
#define ETH_SCTRL_CFG49_READ_GT_CLK_MIITX_MASK                     0x00000100
#define ETH_SCTRL_CFG49_READ_GT_CLK_MIIRX_SHIFT                    9
#define ETH_SCTRL_CFG49_READ_GT_CLK_MIIRX_MASK                     0x00000200
#define ETH_SCTRL_CFG49_READ_GT_CLK_CKO_ALIVE_SHIFT                10
#define ETH_SCTRL_CFG49_READ_GT_CLK_CKO_ALIVE_MASK                 0x00000400
#define ETH_SCTRL_CFG49_READ_GT_CLK_EEE_SHIFT                      11
#define ETH_SCTRL_CFG49_READ_GT_CLK_EEE_MASK                       0x00000800
#define ETH_SCTRL_OBV68                        0x0190
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGXS_TX_SHIFT                  0
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGXS_TX_MASK                   0x00000001
#define ETH_SCTRL_OBV68_ST_CLK_MPLLA_MID_GATE_SHIFT                1
#define ETH_SCTRL_OBV68_ST_CLK_MPLLA_MID_GATE_MASK                 0x00000002
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGXS_RX0_SHIFT                 2
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGXS_RX0_MASK                  0x00000004
#define ETH_SCTRL_OBV68_ST_CLK_RX0_GATE_SHIFT                      3
#define ETH_SCTRL_OBV68_ST_CLK_RX0_GATE_MASK                       0x00000008
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_CKO_ALIVE_SHIFT                4
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_CKO_ALIVE_MASK                 0x00000010
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_EEE_SHIFT                      5
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_EEE_MASK                       0x00000020
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_TXPATH_PMA_SHIFT              6
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_TXPATH_PMA_MASK               0x00000040
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_RXPATH_PMA_SHIFT              7
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_RXPATH_PMA_MASK               0x00000080
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_RXPATH_PMA_INV_SHIFT          8
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_RXPATH_PMA_INV_MASK           0x00000100
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_TXPATH_PMA_INV_SHIFT          9
#define ETH_SCTRL_OBV68_ST_CLK_XGMAC_TXPATH_PMA_INV_MASK           0x00000200
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGMII_RX_SHIFT                 10
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGMII_RX_MASK                  0x00000400
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGMII_TX_SHIFT                 11
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_XGMII_TX_MASK                  0x00000800
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_MII_RX_SHIFT                   12
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_MII_RX_MASK                    0x00001000
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_MII_TX_SHIFT                   13
#define ETH_SCTRL_OBV68_ST_CLK_XPCS_MII_TX_MASK                    0x00002000
#define ETH_SCTRL_OBV68_DIV_DONE_CLK_XPCS_EEE_SHIFT                14
#define ETH_SCTRL_OBV68_DIV_DONE_CLK_XPCS_EEE_MASK                 0x00004000
#define ETH_SCTRL_OBV68_ST_CLK_REF_DIG_FR_SCANMUX_GATE_SHIFT       15
#define ETH_SCTRL_OBV68_ST_CLK_REF_DIG_FR_SCANMUX_GATE_MASK        0x00008000
#define ETH_SCTRL_OBV69                        0x0194
#define ETH_SCTRL_OBV69_XPCS_GMII_COL_SHIFT                        0
#define ETH_SCTRL_OBV69_XPCS_GMII_COL_MASK                         0x00000001
#define ETH_SCTRL_OBV69_XPCS_MII_CTRL_SHIFT                        1
#define ETH_SCTRL_OBV69_XPCS_MII_CTRL_MASK                         0x00000002
#define ETH_SCTRL_OBV69_XGMAC_MTI_DISABLE_PRIORITY_SHIFT           2
#define ETH_SCTRL_OBV69_XGMAC_MTI_DISABLE_PRIORITY_MASK            0x000003fc
#define ETH_SCTRL_CFG51                        0x0198
#define ETH_SCTRL_CFG51_PHASESEL_SHIFT                             0
#define ETH_SCTRL_CFG51_PHASESEL_MASK                              0x0000003f
#define ETH_SCTRL_OBV70                        0x019c
#define ETH_SCTRL_CFG43_SET                    0x0200
#define ETH_SCTRL_CFG43_SET_IP_RST_N_PHY_F_SHIFT                   0
#define ETH_SCTRL_CFG43_SET_IP_RST_N_SWITCH_F_SHIFT                1
#define ETH_SCTRL_CFG43_CLR                    0x0204
#define ETH_SCTRL_CFG43_CLR_IP_RST_N_PHY_F_SHIFT                   0
#define ETH_SCTRL_CFG43_CLR_IP_RST_N_SWITCH_F_SHIFT                1
#define ETH_SCTRL_CFG43_READ                   0x0208
#define ETH_SCTRL_CFG43_READ_IP_RST_N_PHY_F_SHIFT                  0
#define ETH_SCTRL_CFG43_READ_IP_RST_N_PHY_F_MASK                   0x00000001
#define ETH_SCTRL_CFG43_READ_IP_RST_N_SWITCH_F_SHIFT               1
#define ETH_SCTRL_CFG43_READ_IP_RST_N_SWITCH_F_MASK                0x00000002
#define ETH_SCTRL_OBV71                        0x0220
#define ETH_SCTRL_OBV72                        0x0224
#define ETH_SCTRL_OBV73                        0x0228
#define ETH_SCTRL_OBV74                        0x022c
#define ETH_SCTRL_OBV75                        0x0230
#define ETH_SCTRL_OBV76                        0x0234
#define ETH_SCTRL_OBV77                        0x0238
#define ETH_SCTRL_CFG52                        0x023c
#define ETH_SCTRL_CFG52_CMN_CNTX_SEL_SHIFT                         0
#define ETH_SCTRL_CFG52_CMN_CNTX_SEL_MASK                          0x000000ff
#define ETH_SCTRL_CFG52_MPLLB_CNTX_SEL_SHIFT                       8
#define ETH_SCTRL_CFG52_MPLLB_CNTX_SEL_MASK                        0x0000ff00
#define ETH_SCTRL_CFG52_TX_CNTX_SEL_SHIFT                          16
#define ETH_SCTRL_CFG52_TX_CNTX_SEL_MASK                           0x00ff0000
#define ETH_SCTRL_CFG52_RX_CNTX_SEL_SHIFT                          24
#define ETH_SCTRL_CFG52_RX_CNTX_SEL_MASK                           0xff000000
#define ETH_SCTRL_CFG53                        0x0240
#define ETH_SCTRL_CFG53_XPCS_SCTRL_SEL_SHIFT                       0
#define ETH_SCTRL_CFG53_XPCS_SCTRL_SEL_MASK                        0x00000001
#define ETH_SCTRL_CFG54                        0x0244
#define ETH_SCTRL_CFG54_ETH_MPLLB_FORCE_EN_SHIFT                   0
#define ETH_SCTRL_CFG54_ETH_MPLLB_FORCE_EN_MASK                    0x00000001
#define ETH_SCTRL_CFG54_ETH_SRAM_BYPASS_MODE_SHIFT                 1
#define ETH_SCTRL_CFG54_ETH_SRAM_BYPASS_MODE_MASK                  0x00000006
#define ETH_SCTRL_CFG54_ETH_PCS_PWR_STABLE_SHIFT                   3
#define ETH_SCTRL_CFG54_ETH_PCS_PWR_STABLE_MASK                    0x00000008
#define ETH_SCTRL_CFG54_ETH_PMA_PWR_STABLE_SHIFT                   4
#define ETH_SCTRL_CFG54_ETH_PMA_PWR_STABLE_MASK                    0x00000010
#define ETH_SCTRL_CFG54_ETH_PG_MODE_EN_SHIFT                       5
#define ETH_SCTRL_CFG54_ETH_PG_MODE_EN_MASK                        0x00000020
#define ETH_SCTRL_CFG54_ETH_PG_RESET_SHIFT                         6
#define ETH_SCTRL_CFG54_ETH_PG_RESET_MASK                          0x00000040
#define ETH_SCTRL_CFG54_REF_CLK_EN_SEL_SHIFT                       7
#define ETH_SCTRL_CFG54_REF_CLK_EN_SEL_MASK                        0x00000080
#define ETH_SCTRL_CFG55                        0x0248
#define ETH_SCTRL_CFG55_SEL_ARST_OR_IP_SHIFT                       0
#define ETH_SCTRL_CFG55_SEL_ARST_OR_IP_MASK                        0x00000001
#define ETH_SCTRL_CFG56                        0x024c
#define ETH_SCTRL_CFG56_PHASESEL_VLD_SHIFT                         0
#define ETH_SCTRL_CFG57                        0x0250
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_RX_INTR_O_LPMCU_MASK_SHIFT 0
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_RX_INTR_O_LPMCU_MASK_MASK  0x000000ff
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_TX_INTR_O_LPMCU_MASK_SHIFT 8
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_TX_INTR_O_LPMCU_MASK_MASK  0x0000ff00
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_RX_INTR_O_ACPU_MASK_SHIFT  16
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_RX_INTR_O_ACPU_MASK_MASK   0x00ff0000
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_TX_INTR_O_ACPU_MASK_SHIFT  24
#define ETH_SCTRL_CFG57_XGMAC_SBD_PERCH_TX_INTR_O_ACPU_MASK_MASK   0xff000000
#define ETH_SCTRL_CFG58                        0x0254
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_RX_INTR_O_SH_MASK_SHIFT    0
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_RX_INTR_O_SH_MASK_MASK     0x000000ff
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_TX_INTR_O_SH_MASK_SHIFT    8
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_TX_INTR_O_SH_MASK_MASK     0x0000ff00
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_RX_INTR_O_ADSP_MASK_SHIFT  16
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_RX_INTR_O_ADSP_MASK_MASK   0x00ff0000
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_TX_INTR_O_ADSP_MASK_SHIFT  24
#define ETH_SCTRL_CFG58_XGMAC_SBD_PERCH_TX_INTR_O_ADSP_MASK_MASK   0xff000000
#define ETH_SCTRL_CFG59                        0x0258
#define ETH_SCTRL_CFG59_XGMAC_LPI_INTR_O_ACPU_MASK_SHIFT           0
#define ETH_SCTRL_CFG59_XGMAC_LPI_INTR_O_ACPU_MASK_MASK            0x00000001
#define ETH_SCTRL_CFG59_PMT_INTR_O_ACPU_MASK_SHIFT                 1
#define ETH_SCTRL_CFG59_PMT_INTR_O_ACPU_MASK_MASK                  0x00000002
#define ETH_SCTRL_CFG59_XGMAC_LPI_INTR_O_LPMCU_MASK_SHIFT          2
#define ETH_SCTRL_CFG59_XGMAC_LPI_INTR_O_LPMCU_MASK_MASK           0x00000004
#define ETH_SCTRL_CFG59_PMT_INTR_O_LPMCU_MASK_SHIFT                3
#define ETH_SCTRL_CFG59_PMT_INTR_O_LPMCU_MASK_MASK                 0x00000008
#define ETH_SCTRL_CFG59_INTR_PPS_SH_MASK_SHIFT                     4
#define ETH_SCTRL_CFG59_INTR_PPS_SH_MASK_MASK                      0x00000010
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_SH_MASK_SHIFT              5
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_SH_MASK_MASK               0x00000020
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_SH_MASK_SHIFT             6
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_SH_MASK_MASK              0x00000040
#define ETH_SCTRL_CFG59_INTR_PPS_ADSP_MASK_SHIFT                   7
#define ETH_SCTRL_CFG59_INTR_PPS_ADSP_MASK_MASK                    0x00000080
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_ADSP_MASK_SHIFT            8
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_ADSP_MASK_MASK             0x00000100
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_ADSP_MASK_SHIFT           9
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_ADSP_MASK_MASK            0x00000200
#define ETH_SCTRL_CFG59_INTR_PPS_LPMCU_MASK_SHIFT                  10
#define ETH_SCTRL_CFG59_INTR_PPS_LPMCU_MASK_MASK                   0x00000400
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_LPMCU_MASK_SHIFT           11
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_LPMCU_MASK_MASK            0x00000800
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_LPMCU_MASK_SHIFT          12
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_LPMCU_MASK_MASK           0x00001000
#define ETH_SCTRL_CFG59_INTR_PPS_ACPU_MASK_SHIFT                   13
#define ETH_SCTRL_CFG59_INTR_PPS_ACPU_MASK_MASK                    0x00002000
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_ACPU_MASK_SHIFT            14
#define ETH_SCTRL_CFG59_XPCS_SBD_INTR_O_ACPU_MASK_MASK             0x00004000
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_ACPU_MASK_SHIFT           15
#define ETH_SCTRL_CFG59_XGMAC_SBD_INTR_O_ACPU_MASK_MASK            0x00008000
#define ETH_SCTRL_CFG59_DMA_SBD_PERCH_TX_INTR_O_ADSP_MASK_SHIFT    16
#define ETH_SCTRL_CFG59_DMA_SBD_PERCH_TX_INTR_O_ADSP_MASK_MASK     0x00ff0000
#define ETH_SCTRL_CFG59_DMA_SBD_PERCH_TX_INTR_O_SH_MASK_SHIFT      24
#define ETH_SCTRL_CFG59_DMA_SBD_PERCH_TX_INTR_O_SH_MASK_MASK       0xff000000
#define ETH_SCTRL_CFG61                        0x025c
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_SH_MASK_SHIFT             0
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_SH_MASK_MASK              0x00000001
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_ADSP_MASK_SHIFT           1
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_ADSP_MASK_MASK            0x00000002
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_ACPU_MASK_SHIFT           2
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_ACPU_MASK_MASK            0x00000004
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_LPMCU_MASK_SHIFT          3
#define ETH_SCTRL_CFG61_INTR_ETHPMT_HSS2_LPMCU_MASK_MASK           0x00000008
#define ETH_SCTRL_CFG61_INTR_ETHDMA_TX_HSS2_ADSP_MASK_SHIFT        4
#define ETH_SCTRL_CFG61_INTR_ETHDMA_TX_HSS2_ADSP_MASK_MASK         0x00000010
#define ETH_SCTRL_CFG61_INTR_ETHDMA_TX_HSS2_SH_MASK_SHIFT          5
#define ETH_SCTRL_CFG61_INTR_ETHDMA_TX_HSS2_SH_MASK_MASK           0x00000020
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_SH_MASK_SHIFT                6
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_SH_MASK_MASK                 0x00000040
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_ADSP_MASK_SHIFT              7
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_ADSP_MASK_MASK               0x00000080
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_ACPU_MASK_SHIFT              8
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_ACPU_MASK_MASK               0x00000100
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_LPMCU_MASK_SHIFT             9
#define ETH_SCTRL_CFG61_INTR_ETH_HSS2_LPMCU_MASK_MASK              0x00000200
#define ETH_SCTRL_CFG61_XGMAC_LPI_INTR_O_SH_MASK_SHIFT             10
#define ETH_SCTRL_CFG61_XGMAC_LPI_INTR_O_SH_MASK_MASK              0x00000400
#define ETH_SCTRL_CFG61_PMT_INTR_O_SH_MASK_SHIFT                   11
#define ETH_SCTRL_CFG61_PMT_INTR_O_SH_MASK_MASK                    0x00000800
#define ETH_SCTRL_CFG61_XGMAC_LPI_INTR_O_ADSP_MASK_SHIFT           12
#define ETH_SCTRL_CFG61_XGMAC_LPI_INTR_O_ADSP_MASK_MASK            0x00001000
#define ETH_SCTRL_CFG61_PMT_INTR_O_ADSP_MASK_SHIFT                 13
#define ETH_SCTRL_CFG61_PMT_INTR_O_ADSP_MASK_MASK                  0x00002000
#define ETH_SCTRL_CFG62                        0x0260
#define ETH_SCTRL_CFG62_PPS_OUT_SEL_SHIFT                          0
#define ETH_SCTRL_CFG62_PPS_OUT_SEL_MASK                           0x00000001
#define ETH_SCTRL_OBV78                        0x0264
#define ETH_SCTRL_OBV79                        0x0268
#define ETH_SCTRL_OBV80                        0x026c
#define ETH_SCTRL_OBV81                        0x0270
#define ETH_SCTRL_CFG63                        0x0274
#define ETH_SCTRL_CFG63_SW_TESTPIN_MUX_SEL_SHIFT                   0
#define ETH_SCTRL_CFG63_SW_TESTPIN_MUX_SEL_MASK                    0x00000003
#define ETH_SCTRL_CFG64                        0x0278
#define ETH_SCTRL_CFG64_TXDIV_4_SHIFT                              0
#define ETH_SCTRL_CFG64_TXDIV_4_MASK                               0x0000003f
#define ETH_SCTRL_CFG64_RXDIV_4_SHIFT                              6
#define ETH_SCTRL_CFG64_RXDIV_4_MASK                               0x00000fc0
#define ETH_SCTRL_OBV82                        0x027c
#define ETH_SCTRL_OBV83                        0x0280
#define ETH_SCTRL_OBV84                        0x0284
#define ETH_SCTRL_OBV85                        0x0288
#define ETH_SCTRL_CFG65                        0x028c
#define ETH_SCTRL_CFG65_REF_RANGE_SEL_SHIFT                        0
#define ETH_SCTRL_CFG65_REF_RANGE_SEL_MASK                         0x00000001
#define ETH_SCTRL_CFG66                        0x0290
#define ETH_SCTRL_CFG66_CFG_REF_RANGE_SHIFT                        0
#define ETH_SCTRL_CFG66_CFG_REF_RANGE_MASK                         0x0000000f
#define ETH_SCTRL_CFG67                        0x0294
#define ETH_SCTRL_CFG67_MPLLB_STATE_SEL_SHIFT                      0
#define ETH_SCTRL_CFG67_MPLLB_STATE_SEL_MASK                       0x00000001
#define ETH_SCTRL_INTR_PPS_INT_RAW             0x0500
#define ETH_SCTRL_INTR_PPS_INT_RAW_INTR_PPS_PULSE_RAW_SHIFT        0
#define ETH_SCTRL_INTR_PPS_INT_FORCE           0x0504
#define ETH_SCTRL_INTR_PPS_INT_FORCE_INTR_PPS_PULSE_RAW_SHIFT      0
#define ETH_SCTRL_INTR_PPS_INT_MASK            0x0508
#define ETH_SCTRL_INTR_PPS_INT_MASK_INTR_PPS_PULSE_MASK_SHIFT      0
#define ETH_SCTRL_INTR_PPS_INT_MASK_INTR_PPS_PULSE_MASK_MASK       0x00000001
#define ETH_SCTRL_INTR_PPS_INT_STATUS          0x050c
#define ETH_SCTRL_INTR_PPS_INT_STATUS_INTR_PPS_PULSE_STATUS_SHIFT  0
#define ETH_SCTRL_INTR_PPS_INT_STATUS_INTR_PPS_PULSE_STATUS_MASK   0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int rst_clk_tx_312pt5_n    :  1;
        unsigned int rst_clk_rx_312pt5_n    :  1;
        unsigned int rst_clk_app_n          :  1;
        unsigned int actv_rst_clk_ptp       :  1;
        unsigned int actv_rst_clk_local_ptp :  1;
        unsigned int actv_rst_clk_csr       :  1;
        unsigned int actv_rst_clk_app       :  1;
        unsigned int actv_rst_clk_tx        :  1;
        unsigned int actv_rst_clk_rx        :  1;
        unsigned int xgmac_sbd_rst_in_prgs  :  1;
        unsigned int cr_ts_time_src_sel     :  1;
        unsigned int cr_pps_time_src_sel    :  1;
        unsigned int cr_sch_time_src_sel    :  1;
        unsigned int xgmac_tx_active        :  1;
        unsigned int xgmac_rx_active        :  1;
        unsigned int mtl_tx_active          :  1;
        unsigned int mtl_rx_active          :  1;
        unsigned int xpcs_reset_n           :  1;
        unsigned int xgmac_cactive          :  1;
        unsigned int sbd_tx_clk_gating_ctrl :  1;
        unsigned int reserved_0             : 12;
    } reg;
} eth_sctrl_obv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ethpmt_lpmcu_intr_status :  2;
        unsigned int ethpmt_acpu_intr_status  :  2;
        unsigned int ethpmt_adsp_intr_status  :  2;
        unsigned int ethpmt_sh_intr_status    :  2;
        unsigned int reserved_0               : 24;
    } reg;
} eth_sctrl_obv60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_idle   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} eth_sctrl_cfg60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_acpu_intr_status : 23;
        unsigned int reserved_0           :  9;
    } reg;
} eth_sctrl_obv61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_adsp_intr_status : 19;
        unsigned int reserved_0           : 13;
    } reg;
} eth_sctrl_obv62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ptp_timestamp_l : 32;
    } reg;
} eth_sctrl_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ptp_timestamp_h : 32;
    } reg;
} eth_sctrl_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_local_timestamp_l : 32;
    } reg;
} eth_sctrl_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_local_timestamp_h : 32;
    } reg;
} eth_sctrl_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcgr_dma_req :  1;
        unsigned int reserved_0   : 31;
    } reg;
} eth_sctrl_obv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_obv : 32;
    } reg;
} eth_sctrl_obv51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_rcvd_dfc_obv_l : 32;
    } reg;
} eth_sctrl_obv11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_rcvd_dfc_obv_h : 32;
    } reg;
} eth_sctrl_obv12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_dfc_cfg_l : 32;
    } reg;
} eth_sctrl_cfg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_dfc_cfg_h : 32;
    } reg;
} eth_sctrl_cfg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_xgmac_dfc_vld :  1;
        unsigned int reserved_0        : 31;
    } reg;
} eth_sctrl_cfg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sbd_ar_dma_ch_no :  4;
        unsigned int sbd_aw_dma_ch_no :  3;
        unsigned int sbd_w_dma_ch_no  :  3;
        unsigned int reserved_0       : 22;
    } reg;
} eth_sctrl_obv13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int csysack_sync :  1;
        unsigned int reserved_0   : 31;
    } reg;
} eth_sctrl_obv14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ati_datatxon  :  1;
        unsigned int ati_pmac_txon :  1;
        unsigned int ati_pmac_actv :  1;
        unsigned int reserved_0    : 29;
    } reg;
} eth_sctrl_obv15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mti_tx_pause_sync :  1;
        unsigned int reserved_0        : 31;
    } reg;
} eth_sctrl_obv16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sbd_pwr_down_ack :  1;
        unsigned int reserved_0       : 31;
    } reg;
} eth_sctrl_obv17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mac_speed  :  3;
        unsigned int reserved_0 : 29;
    } reg;
} eth_sctrl_obv18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int loopback_mode :  1;
        unsigned int reserved_0    : 31;
    } reg;
} eth_sctrl_obv19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sbd_txdma_status :  8;
        unsigned int sbd_rxdma_status :  8;
        unsigned int reserved_0       : 16;
    } reg;
} eth_sctrl_obv20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_phy_intf_sel :  2;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} eth_sctrl_cfg50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_pc_tim_wdw   :  4;
        unsigned int cfg_sbd_flowctrl     :  8;
        unsigned int cfg_sbd_endianness   :  1;
        unsigned int reserved_0           :  1;
        unsigned int cfg_sbd_lpitxen      :  1;
        unsigned int cfg_sbd_lpi_link_sts :  1;
        unsigned int cfg_speed_sel        :  3;
        unsigned int reserved_1           : 13;
    } reg;
} eth_sctrl_cfg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_macaddr_h : 17;
        unsigned int reserved_0        : 15;
    } reg;
} eth_sctrl_cfg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_macaddr_l : 32;
    } reg;
} eth_sctrl_cfg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ptp_aux_ts_trig :  4;
        unsigned int reserved_0      : 28;
    } reg;
} eth_sctrl_cfg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mcg_pst_trig :  1;
        unsigned int reserved_0       : 31;
    } reg;
} eth_sctrl_cfg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_mcgr_dma_ack :  1;
        unsigned int reserved_0       : 31;
    } reg;
} eth_sctrl_cfg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_pmac_hold :  1;
        unsigned int reserved_0        : 31;
    } reg;
} eth_sctrl_cfg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_pwr_isolate    :  1;
        unsigned int cfg_pwr_clamp_ctrl :  1;
        unsigned int cfg_pwr_down_ctrl  :  1;
        unsigned int reserved_0         : 29;
    } reg;
} eth_sctrl_cfg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_txdma_start :  8;
        unsigned int cfg_sbd_rxdma_start :  8;
        unsigned int reserved_0          : 16;
    } reg;
} eth_sctrl_cfg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_2pt5g_mode :  1;
        unsigned int xpcs_xgm_2pt5g  :  1;
        unsigned int reserved_0      : 30;
    } reg;
} eth_sctrl_obv21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_link_status :  1;
        unsigned int reserved_0       : 31;
    } reg;
} eth_sctrl_obv22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_sgmii_link_sts    :  1;
        unsigned int xpcs_sgmii_full_duplex :  1;
        unsigned int xpcs_sgmii_mode        :  1;
        unsigned int reserved_0             : 29;
    } reg;
} eth_sctrl_obv24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_link_speed :  2;
        unsigned int reserved_0      : 30;
    } reg;
} eth_sctrl_obv25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_lrx_active :  1;
        unsigned int reserved_0      : 31;
    } reg;
} eth_sctrl_obv26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_tx_31to0 : 32;
    } reg;
} eth_sctrl_obv27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_tx_63to32 : 32;
    } reg;
} eth_sctrl_obv28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_tx_95to64 : 32;
    } reg;
} eth_sctrl_obv29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_tx_99to96 :  4;
        unsigned int reserved_0                      : 28;
    } reg;
} eth_sctrl_obv30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_rx0_31to0 : 32;
    } reg;
} eth_sctrl_obv31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_rx0_63to32 : 32;
    } reg;
} eth_sctrl_obv32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_rx0_95to64 : 32;
    } reg;
} eth_sctrl_obv33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_xgxs_rx0_97to96 :  2;
        unsigned int reserved_0                       : 30;
    } reg;
} eth_sctrl_obv34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_eee :  3;
        unsigned int reserved_0           : 29;
    } reg;
} eth_sctrl_obv37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_dbg_bus_clk_csr : 17;
        unsigned int reserved_0           : 15;
    } reg;
} eth_sctrl_obv38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_sh_intr_status : 19;
        unsigned int reserved_0         : 13;
    } reg;
} eth_sctrl_obv63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_lpmcu_intr_status : 19;
        unsigned int reserved_0            : 13;
    } reg;
} eth_sctrl_obv64_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_sbd_pc_tim_wdw_syncpulse :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} eth_sctrl_cfg31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  2;
        unsigned int cfg_pps_stage :  4;
        unsigned int reserved_1    : 26;
    } reg;
} eth_sctrl_cfg32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_partid :  5;
        unsigned int reserved_0 : 27;
    } reg;
} eth_sctrl_cfg34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int resetout_b_switch_f :  1;
        unsigned int resetdone_f         :  1;
        unsigned int pma_reset_out_f     :  1;
        unsigned int mmcm_locked_out_f   :  1;
        unsigned int gtpowergood_f       :  1;
        unsigned int status_vector_f     : 16;
        unsigned int reserved_0          : 11;
    } reg;
} eth_sctrl_obv65_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int phy_addr_f :  5;
        unsigned int reserved_0 : 27;
    } reg;
} eth_sctrl_cfg35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_vector_f :  5;
        unsigned int reserved_0   : 27;
    } reg;
} eth_sctrl_cfg36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_vld_f  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} eth_sctrl_cfg37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int an_restart_cfg_f :  1;
        unsigned int an_adv_cfg_val_f :  1;
        unsigned int an_adv_cfg_vec_f : 16;
        unsigned int reserved_0       : 14;
    } reg;
} eth_sctrl_cfg38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int speed_is_100_f    :  1;
        unsigned int speed_is_10_100_f :  1;
        unsigned int reserved_0        : 30;
    } reg;
} eth_sctrl_cfg39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int signal_detect_f :  1;
        unsigned int reserved_0      : 31;
    } reg;
} eth_sctrl_cfg40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sgmii_rgmii_sel :  1;
        unsigned int reserved_0      : 31;
    } reg;
} eth_sctrl_cfg41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwr_en_buck3v3_f        :  1;
        unsigned int pwr_en_buck1v38_f       :  1;
        unsigned int pwr_en_1v8_bak_f        :  1;
        unsigned int pwr_en_1v0_bak_f        :  1;
        unsigned int pwr_en_3v3_psd_switch_f :  1;
        unsigned int pwr_en_3v3_switch_f     :  1;
        unsigned int pwr_en_3v3_phy_f        :  1;
        unsigned int reserved_0              : 25;
    } reg;
} eth_sctrl_cfg42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int psd_wake_switch_f :  1;
        unsigned int reserved_0        : 31;
    } reg;
} eth_sctrl_cfg44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ethdmatx_sh_intr_status :  8;
        unsigned int reserved_0              : 24;
    } reg;
} eth_sctrl_obv66_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ethdmatx_adsp_intr_status :  8;
        unsigned int reserved_0                : 24;
    } reg;
} eth_sctrl_obv67_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mask_pme_n_phy :  1;
        unsigned int mask_n_switch  :  1;
        unsigned int mask_n_phy     :  1;
        unsigned int mask_an_intr   :  1;
        unsigned int reserved_0     : 28;
    } reg;
} eth_sctrl_cfg45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_xpcs_2pt5g_mode :  1;
        unsigned int sw_xpcs_xgm_2pt5g  :  1;
        unsigned int sw_hw_ctl_flag     :  1;
        unsigned int reserved_0         : 13;
        unsigned int _bm_               : 16;
    } reg;
} eth_sctrl_cfg46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_refclk        :  6;
        unsigned int gt_clk_rx0        :  1;
        unsigned int gt_clk_mplla_mid  :  1;
        unsigned int gt_clk_ref_dig_fr :  1;
        unsigned int reserved_0        :  7;
        unsigned int _bm_              : 16;
    } reg;
} eth_sctrl_cfg47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_sbd_tx_clk_gating_ctrl_bypass :  1;
        unsigned int gt_auto_xpcs_lrx_clk_gat_bypass       :  1;
        unsigned int gt_auto_xpcs_lpitx_quiet_bypass       :  1;
        unsigned int gt_auto_xpcs_lpirx_quiet_bypass       :  1;
        unsigned int reserved_0                            : 28;
    } reg;
} eth_sctrl_cfg48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  2;
        unsigned int gt_clk_xgmac_txpath     :  1;
        unsigned int gt_clk_xgmac_rxpath     :  1;
        unsigned int gt_clk_xgmac_txpath_inv :  1;
        unsigned int gt_clk_xgmac_rxpath_inv :  1;
        unsigned int gt_clk_xgmiirx          :  1;
        unsigned int gt_clk_xgmiitx          :  1;
        unsigned int gt_clk_miitx            :  1;
        unsigned int gt_clk_miirx            :  1;
        unsigned int gt_clk_cko_alive        :  1;
        unsigned int gt_clk_eee              :  1;
        unsigned int reserved_1              : 20;
    } reg;
} eth_sctrl_cfg49_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  2;
        unsigned int gt_clk_xgmac_txpath     :  1;
        unsigned int gt_clk_xgmac_rxpath     :  1;
        unsigned int gt_clk_xgmac_txpath_inv :  1;
        unsigned int gt_clk_xgmac_rxpath_inv :  1;
        unsigned int gt_clk_xgmiirx          :  1;
        unsigned int gt_clk_xgmiitx          :  1;
        unsigned int gt_clk_miitx            :  1;
        unsigned int gt_clk_miirx            :  1;
        unsigned int gt_clk_cko_alive        :  1;
        unsigned int gt_clk_eee              :  1;
        unsigned int reserved_1              : 20;
    } reg;
} eth_sctrl_cfg49_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0              :  2;
        unsigned int gt_clk_xgmac_txpath     :  1;
        unsigned int gt_clk_xgmac_rxpath     :  1;
        unsigned int gt_clk_xgmac_txpath_inv :  1;
        unsigned int gt_clk_xgmac_rxpath_inv :  1;
        unsigned int gt_clk_xgmiirx          :  1;
        unsigned int gt_clk_xgmiitx          :  1;
        unsigned int gt_clk_miitx            :  1;
        unsigned int gt_clk_miirx            :  1;
        unsigned int gt_clk_cko_alive        :  1;
        unsigned int gt_clk_eee              :  1;
        unsigned int reserved_1              : 20;
    } reg;
} eth_sctrl_cfg49_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_xpcs_xgxs_tx            :  1;
        unsigned int st_clk_mplla_mid_gate          :  1;
        unsigned int st_clk_xpcs_xgxs_rx0           :  1;
        unsigned int st_clk_rx0_gate                :  1;
        unsigned int st_clk_xpcs_cko_alive          :  1;
        unsigned int st_clk_xpcs_eee                :  1;
        unsigned int st_clk_xgmac_txpath_pma        :  1;
        unsigned int st_clk_xgmac_rxpath_pma        :  1;
        unsigned int st_clk_xgmac_rxpath_pma_inv    :  1;
        unsigned int st_clk_xgmac_txpath_pma_inv    :  1;
        unsigned int st_clk_xpcs_xgmii_rx           :  1;
        unsigned int st_clk_xpcs_xgmii_tx           :  1;
        unsigned int st_clk_xpcs_mii_rx             :  1;
        unsigned int st_clk_xpcs_mii_tx             :  1;
        unsigned int div_done_clk_xpcs_eee          :  1;
        unsigned int st_clk_ref_dig_fr_scanmux_gate :  1;
        unsigned int reserved_0                     : 16;
    } reg;
} eth_sctrl_obv68_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_gmii_col              :  1;
        unsigned int xpcs_mii_ctrl              :  1;
        unsigned int xgmac_mti_disable_priority :  8;
        unsigned int reserved_0                 : 22;
    } reg;
} eth_sctrl_obv69_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int phasesel   :  6;
        unsigned int reserved_0 : 10;
        unsigned int _bm_       : 16;
    } reg;
} eth_sctrl_cfg51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_ptp_timestamp_misch : 32;
    } reg;
} eth_sctrl_obv70_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_n_phy_f    :  1;
        unsigned int ip_rst_n_switch_f :  1;
        unsigned int reserved_0        : 30;
    } reg;
} eth_sctrl_cfg43_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_n_phy_f    :  1;
        unsigned int ip_rst_n_switch_f :  1;
        unsigned int reserved_0        : 30;
    } reg;
} eth_sctrl_cfg43_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_n_phy_f    :  1;
        unsigned int ip_rst_n_switch_f :  1;
        unsigned int reserved_0        : 30;
    } reg;
} eth_sctrl_cfg43_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_ptp_timestamp_miscl : 32;
    } reg;
} eth_sctrl_obv71_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_localptp_timestamp_misch : 32;
    } reg;
} eth_sctrl_obv72_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_localptp_timestamp_miscl : 32;
    } reg;
} eth_sctrl_obv73_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_ptp_timestamp_iph : 32;
    } reg;
} eth_sctrl_obv74_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_ptp_timestamp_ipl : 32;
    } reg;
} eth_sctrl_obv75_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_localptp_timestamp_iph : 32;
    } reg;
} eth_sctrl_obv76_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_localptp_timestamp_ipl : 32;
    } reg;
} eth_sctrl_obv77_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmn_cntx_sel   :  8;
        unsigned int mpllb_cntx_sel :  8;
        unsigned int tx_cntx_sel    :  8;
        unsigned int rx_cntx_sel    :  8;
    } reg;
} eth_sctrl_cfg52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xpcs_sctrl_sel :  1;
        unsigned int reserved_0     : 31;
    } reg;
} eth_sctrl_cfg53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eth_mpllb_force_en   :  1;
        unsigned int eth_sram_bypass_mode :  2;
        unsigned int eth_pcs_pwr_stable   :  1;
        unsigned int eth_pma_pwr_stable   :  1;
        unsigned int eth_pg_mode_en       :  1;
        unsigned int eth_pg_reset         :  1;
        unsigned int ref_clk_en_sel       :  1;
        unsigned int reserved_0           : 24;
    } reg;
} eth_sctrl_cfg54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_arst_or_ip :  1;
        unsigned int reserved_0     : 31;
    } reg;
} eth_sctrl_cfg55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int phasesel_vld :  1;
        unsigned int reserved_0   : 31;
    } reg;
} eth_sctrl_cfg56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_sbd_perch_rx_intr_o_lpmcu_mask :  8;
        unsigned int xgmac_sbd_perch_tx_intr_o_lpmcu_mask :  8;
        unsigned int xgmac_sbd_perch_rx_intr_o_acpu_mask  :  8;
        unsigned int xgmac_sbd_perch_tx_intr_o_acpu_mask  :  8;
    } reg;
} eth_sctrl_cfg57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_sbd_perch_rx_intr_o_sh_mask   :  8;
        unsigned int xgmac_sbd_perch_tx_intr_o_sh_mask   :  8;
        unsigned int xgmac_sbd_perch_rx_intr_o_adsp_mask :  8;
        unsigned int xgmac_sbd_perch_tx_intr_o_adsp_mask :  8;
    } reg;
} eth_sctrl_cfg58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xgmac_lpi_intr_o_acpu_mask        :  1;
        unsigned int pmt_intr_o_acpu_mask              :  1;
        unsigned int xgmac_lpi_intr_o_lpmcu_mask       :  1;
        unsigned int pmt_intr_o_lpmcu_mask             :  1;
        unsigned int intr_pps_sh_mask                  :  1;
        unsigned int xpcs_sbd_intr_o_sh_mask           :  1;
        unsigned int xgmac_sbd_intr_o_sh_mask          :  1;
        unsigned int intr_pps_adsp_mask                :  1;
        unsigned int xpcs_sbd_intr_o_adsp_mask         :  1;
        unsigned int xgmac_sbd_intr_o_adsp_mask        :  1;
        unsigned int intr_pps_lpmcu_mask               :  1;
        unsigned int xpcs_sbd_intr_o_lpmcu_mask        :  1;
        unsigned int xgmac_sbd_intr_o_lpmcu_mask       :  1;
        unsigned int intr_pps_acpu_mask                :  1;
        unsigned int xpcs_sbd_intr_o_acpu_mask         :  1;
        unsigned int xgmac_sbd_intr_o_acpu_mask        :  1;
        unsigned int dma_sbd_perch_tx_intr_o_adsp_mask :  8;
        unsigned int dma_sbd_perch_tx_intr_o_sh_mask   :  8;
    } reg;
} eth_sctrl_cfg59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ethpmt_hss2_sh_mask      :  1;
        unsigned int intr_ethpmt_hss2_adsp_mask    :  1;
        unsigned int intr_ethpmt_hss2_acpu_mask    :  1;
        unsigned int intr_ethpmt_hss2_lpmcu_mask   :  1;
        unsigned int intr_ethdma_tx_hss2_adsp_mask :  1;
        unsigned int intr_ethdma_tx_hss2_sh_mask   :  1;
        unsigned int intr_eth_hss2_sh_mask         :  1;
        unsigned int intr_eth_hss2_adsp_mask       :  1;
        unsigned int intr_eth_hss2_acpu_mask       :  1;
        unsigned int intr_eth_hss2_lpmcu_mask      :  1;
        unsigned int xgmac_lpi_intr_o_sh_mask      :  1;
        unsigned int pmt_intr_o_sh_mask            :  1;
        unsigned int xgmac_lpi_intr_o_adsp_mask    :  1;
        unsigned int pmt_intr_o_adsp_mask          :  1;
        unsigned int reserved_0                    : 18;
    } reg;
} eth_sctrl_cfg61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pps_out_sel :  1;
        unsigned int reserved_0  : 31;
    } reg;
} eth_sctrl_cfg62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ptppps_timestamp_obv_l : 32;
    } reg;
} eth_sctrl_obv78_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ptppps_timestamp_obv_h : 32;
    } reg;
} eth_sctrl_obv79_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int localptppps_timestamp_obv_l : 32;
    } reg;
} eth_sctrl_obv80_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int localptppps_timestamp_obv_h : 32;
    } reg;
} eth_sctrl_obv81_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_testpin_mux_sel :  2;
        unsigned int reserved_0         : 30;
    } reg;
} eth_sctrl_cfg63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int txdiv_4    :  6;
        unsigned int rxdiv_4    :  6;
        unsigned int reserved_0 :  4;
        unsigned int _bm_       : 16;
    } reg;
} eth_sctrl_cfg64_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_ptppps_timestamp_obv_l : 32;
    } reg;
} eth_sctrl_obv82_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_ptppps_timestamp_obv_h : 32;
    } reg;
} eth_sctrl_obv83_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_localptppps_timestamp_obv_l : 32;
    } reg;
} eth_sctrl_obv84_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_localptppps_timestamp_obv_h : 32;
    } reg;
} eth_sctrl_obv85_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ref_range_sel :  1;
        unsigned int reserved_0    : 31;
    } reg;
} eth_sctrl_cfg65_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ref_range :  4;
        unsigned int reserved_0    : 28;
    } reg;
} eth_sctrl_cfg66_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mpllb_state_sel :  1;
        unsigned int reserved_0      : 31;
    } reg;
} eth_sctrl_cfg67_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pps_pulse_raw :  1;
        unsigned int reserved_0         : 31;
    } reg;
} eth_sctrl_intr_pps_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pps_pulse_raw :  1;
        unsigned int reserved_0         : 31;
    } reg;
} eth_sctrl_intr_pps_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pps_pulse_mask :  1;
        unsigned int reserved_0          : 31;
    } reg;
} eth_sctrl_intr_pps_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pps_pulse_status :  1;
        unsigned int reserved_0            : 31;
    } reg;
} eth_sctrl_intr_pps_int_status_t;

#endif
