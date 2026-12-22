/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for hss1_crg
 *
 */

#ifndef __HSS1_CRG_REGIF_H__
#define __HSS1_CRG_REGIF_H__

#define HSS1_CRG_CLKGT0_SET                        0x0000
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_UFS_SHIFT                                  1
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_USB_SHIFT                                  2
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_ESM_SHIFT                                  3
#define HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_CORE_SHIFT                                      4
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_APB_SHIFT                                      5
#define HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_MPHY_CFG_SHIFT                                  6
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_PERF_STAT_SHIFT                                7
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_HSS1_SCTRL_SHIFT                                   8
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                            9
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                            10
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                            11
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                             12
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_EUSB_ABRG_SLV_SHIFT                                13
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                         14
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_EUSB_APB_SHIFT                                 15
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_BUS_EARLY_SHIFT                                 16
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_COMBOPHY_FW_SHIFT                               17
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_REF_ALT_SHIFT                                   18
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_EUSB_REF_SHIFT                                  19
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_CONTROLLER_REF_SHIFT                            20
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_PERF_STAT_SHIFT                                21
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USBCTRL_TPC_SHIFT                                  22
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                         23
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                              24
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                              25
#define HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      26
#define HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                             27
#define HSS1_CRG_CLKGT0_SET_GT_CLK_DSI_SYS_SHIFT                                       28
#define HSS1_CRG_CLKGT0_CLR                        0x0004
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_UFS_SHIFT                                  1
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_USB_SHIFT                                  2
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_ESM_SHIFT                                  3
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_UFS_CORE_SHIFT                                      4
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_UFS_APB_SHIFT                                      5
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_UFS_MPHY_CFG_SHIFT                                  6
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_UFS_PERF_STAT_SHIFT                                7
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_HSS1_SCTRL_SHIFT                                   8
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                            9
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                            10
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                            11
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                             12
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_EUSB_ABRG_SLV_SHIFT                                13
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                         14
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_EUSB_APB_SHIFT                                 15
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_BUS_EARLY_SHIFT                                 16
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_COMBOPHY_FW_SHIFT                               17
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_REF_ALT_SHIFT                                   18
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_EUSB_REF_SHIFT                                  19
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_CONTROLLER_REF_SHIFT                            20
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_PERF_STAT_SHIFT                                21
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USBCTRL_TPC_SHIFT                                  22
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                         23
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                              24
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                              25
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      26
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                             27
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_DSI_SYS_SHIFT                                       28
#define HSS1_CRG_CLKGT0_READ                       0x0008
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_SHIFT                                 1
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_MASK                                  0x00000002
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_USB_SHIFT                                 2
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_USB_MASK                                  0x00000004
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_ESM_SHIFT                                 3
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_ESM_MASK                                  0x00000008
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_SHIFT                                     4
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_MASK                                      0x00000010
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_SHIFT                                     5
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_MASK                                      0x00000020
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_SHIFT                                 6
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_MASK                                  0x00000040
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_SHIFT                               7
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_MASK                                0x00000080
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_SHIFT                                  8
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_MASK                                   0x00000100
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                           9
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_SRAM_MASK                            0x00000200
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                           10
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB0_MASK                            0x00000400
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                           11
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB1_MASK                            0x00000800
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                            12
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_TCA_MASK                             0x00001000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_EUSB_ABRG_SLV_SHIFT                               13
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_EUSB_ABRG_SLV_MASK                                0x00002000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                        14
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_SUBSYS_SCTRL_APB_MASK                         0x00004000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_EUSB_APB_SHIFT                                15
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_EUSB_APB_MASK                                 0x00008000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_BUS_EARLY_SHIFT                                16
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_BUS_EARLY_MASK                                 0x00010000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_COMBOPHY_FW_SHIFT                              17
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_COMBOPHY_FW_MASK                               0x00020000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_REF_ALT_SHIFT                                  18
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_REF_ALT_MASK                                   0x00040000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_EUSB_REF_SHIFT                                 19
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_EUSB_REF_MASK                                  0x00080000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_CONTROLLER_REF_SHIFT                           20
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_CONTROLLER_REF_MASK                            0x00100000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_PERF_STAT_SHIFT                               21
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_PERF_STAT_MASK                                0x00200000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USBCTRL_TPC_SHIFT                                 22
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USBCTRL_TPC_MASK                                  0x00400000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                        23
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_CONTROLLER_APB0_MASK                         0x00800000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                             24
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_SCTRL_APB1_MASK                              0x01000000
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                             25
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_MESSAGEBUS_MASK                              0x02000000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                     26
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                      0x04000000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                            27
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_ESM_AUX16MHZ_MASK                             0x08000000
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DSI_SYS_SHIFT                                      28
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DSI_SYS_MASK                                       0x10000000
#define HSS1_CRG_CLKST0                            0x000c
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_UFS_SHIFT                                      1
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_UFS_MASK                                       0x00000002
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_USB_SHIFT                                      2
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_USB_MASK                                       0x00000004
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_ESM_SHIFT                                      3
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_ESM_MASK                                       0x00000008
#define HSS1_CRG_CLKST0_ST_CLK_UFS_CORE_SHIFT                                          4
#define HSS1_CRG_CLKST0_ST_CLK_UFS_CORE_MASK                                           0x00000010
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_APB_SHIFT                                          5
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_APB_MASK                                           0x00000020
#define HSS1_CRG_CLKST0_ST_CLK_UFS_MPHY_CFG_SHIFT                                      6
#define HSS1_CRG_CLKST0_ST_CLK_UFS_MPHY_CFG_MASK                                       0x00000040
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_PERF_STAT_SHIFT                                    7
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_PERF_STAT_MASK                                     0x00000080
#define HSS1_CRG_CLKST0_ST_PCLK_HSS1_SCTRL_SHIFT                                       8
#define HSS1_CRG_CLKST0_ST_PCLK_HSS1_SCTRL_MASK                                        0x00000100
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_SRAM_SHIFT                                9
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_SRAM_MASK                                 0x00000200
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB0_SHIFT                                10
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB0_MASK                                 0x00000400
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB1_SHIFT                                11
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB1_MASK                                 0x00000800
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_TCA_SHIFT                                 12
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_TCA_MASK                                  0x00001000
#define HSS1_CRG_CLKST0_ST_PCLK_EUSB_ABRG_SLV_SHIFT                                    13
#define HSS1_CRG_CLKST0_ST_PCLK_EUSB_ABRG_SLV_MASK                                     0x00002000
#define HSS1_CRG_CLKST0_ST_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                             14
#define HSS1_CRG_CLKST0_ST_PCLK_USB_SUBSYS_SCTRL_APB_MASK                              0x00004000
#define HSS1_CRG_CLKST0_ST_PCLK_USB_EUSB_APB_SHIFT                                     15
#define HSS1_CRG_CLKST0_ST_PCLK_USB_EUSB_APB_MASK                                      0x00008000
#define HSS1_CRG_CLKST0_ST_CLK_USB_BUS_EARLY_SHIFT                                     16
#define HSS1_CRG_CLKST0_ST_CLK_USB_BUS_EARLY_MASK                                      0x00010000
#define HSS1_CRG_CLKST0_ST_CLK_USB_COMBOPHY_FW_SHIFT                                   17
#define HSS1_CRG_CLKST0_ST_CLK_USB_COMBOPHY_FW_MASK                                    0x00020000
#define HSS1_CRG_CLKST0_ST_CLK_USB_REF_ALT_SHIFT                                       18
#define HSS1_CRG_CLKST0_ST_CLK_USB_REF_ALT_MASK                                        0x00040000
#define HSS1_CRG_CLKST0_ST_CLK_USB_EUSB_REF_SHIFT                                      19
#define HSS1_CRG_CLKST0_ST_CLK_USB_EUSB_REF_MASK                                       0x00080000
#define HSS1_CRG_CLKST0_ST_CLK_USB_CONTROLLER_REF_SHIFT                                20
#define HSS1_CRG_CLKST0_ST_CLK_USB_CONTROLLER_REF_MASK                                 0x00100000
#define HSS1_CRG_CLKST0_ST_PCLK_USB_PERF_STAT_SHIFT                                    21
#define HSS1_CRG_CLKST0_ST_PCLK_USB_PERF_STAT_MASK                                     0x00200000
#define HSS1_CRG_CLKST0_ST_PCLK_USBCTRL_TPC_SHIFT                                      22
#define HSS1_CRG_CLKST0_ST_PCLK_USBCTRL_TPC_MASK                                       0x00400000
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_CONTROLLER_APB0_SHIFT                             23
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_CONTROLLER_APB0_MASK                              0x00800000
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_SCTRL_APB1_SHIFT                                  24
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_SCTRL_APB1_MASK                                   0x01000000
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_MESSAGEBUS_SHIFT                                  25
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_MESSAGEBUS_MASK                                   0x02000000
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                          26
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                           0x04000000
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_ESM_AUX16MHZ_SHIFT                                 27
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_ESM_AUX16MHZ_MASK                                  0x08000000
#define HSS1_CRG_CLKST0_ST_CLK_DSI_SYS_SHIFT                                           28
#define HSS1_CRG_CLKST0_ST_CLK_DSI_SYS_MASK                                            0x10000000
#define HSS1_CRG_CLKGT1_SET                        0x0010
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              0
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              1
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              2
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              3
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             4
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             5
#define HSS1_CRG_CLKGT1_SET_GT_CLK_REF_CDPHY_SHIFT                                     6
#define HSS1_CRG_CLKGT1_SET_GT_PCLK_UFSCTRL_TPC_SHIFT                                  7
#define HSS1_CRG_CLKGT1_SET_GT_CLK_UFS_ELA_SHIFT                                       8
#define HSS1_CRG_CLKGT1_CLR                        0x0014
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              0
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              1
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              2
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              3
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             4
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             5
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_REF_CDPHY_SHIFT                                     6
#define HSS1_CRG_CLKGT1_CLR_GT_PCLK_UFSCTRL_TPC_SHIFT                                  7
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_UFS_ELA_SHIFT                                       8
#define HSS1_CRG_CLKGT1_READ                       0x0018
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                             0
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI0_MASK                              0x00000001
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                             1
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI1_MASK                              0x00000002
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                             2
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI2_MASK                              0x00000004
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                             3
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI3_MASK                              0x00000008
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                            4
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI0_MASK                             0x00000010
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                            5
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI1_MASK                             0x00000020
#define HSS1_CRG_CLKGT1_READ_GT_CLK_REF_CDPHY_SHIFT                                    6
#define HSS1_CRG_CLKGT1_READ_GT_CLK_REF_CDPHY_MASK                                     0x00000040
#define HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_SHIFT                                 7
#define HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_MASK                                  0x00000080
#define HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_SHIFT                                      8
#define HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_MASK                                       0x00000100
#define HSS1_CRG_CLKST1                            0x001c
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI0_SHIFT                                  0
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI0_MASK                                   0x00000001
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI1_SHIFT                                  1
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI1_MASK                                   0x00000002
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI2_SHIFT                                  2
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI2_MASK                                   0x00000004
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI3_SHIFT                                  3
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI3_MASK                                   0x00000008
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI0_SHIFT                                 4
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI0_MASK                                  0x00000010
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI1_SHIFT                                 5
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI1_MASK                                  0x00000020
#define HSS1_CRG_CLKST1_ST_CLK_REF_CDPHY_SHIFT                                         6
#define HSS1_CRG_CLKST1_ST_CLK_REF_CDPHY_MASK                                          0x00000040
#define HSS1_CRG_CLKST1_ST_PCLK_UFSCTRL_TPC_SHIFT                                      7
#define HSS1_CRG_CLKST1_ST_PCLK_UFSCTRL_TPC_MASK                                       0x00000080
#define HSS1_CRG_CLKST1_ST_CLK_UFS_ELA_SHIFT                                           8
#define HSS1_CRG_CLKST1_ST_CLK_UFS_ELA_MASK                                            0x00000100
#define HSS1_CRG_RST0_SET                          0x0020
#define HSS1_CRG_RST0_SET_IP_RST_HSS1_SCTRL_N_SHIFT                                    0
#define HSS1_CRG_RST0_SET_IP_RST_USB_GLB_N_SHIFT                                       1
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                            2
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                            3
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                            4
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                             5
#define HSS1_CRG_RST0_SET_IP_PRST_USB_EUSB_APB_N_SHIFT                                 6
#define HSS1_CRG_RST0_SET_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                         7
#define HSS1_CRG_RST0_SET_IP_RST_DPTX_VCC_N_SHIFT                                      8
#define HSS1_CRG_RST0_SET_IP_PRST_DPTX_SCTRL_N_SHIFT                                   9
#define HSS1_CRG_RST0_SET_IP_PRST_DPTX_TRNG_N_SHIFT                                    10
#define HSS1_CRG_RST0_SET_IP_RST_UFS_ELA_N_SHIFT                                       11
#define HSS1_CRG_RST0_CLR                          0x0024
#define HSS1_CRG_RST0_CLR_IP_RST_HSS1_SCTRL_N_SHIFT                                    0
#define HSS1_CRG_RST0_CLR_IP_RST_USB_GLB_N_SHIFT                                       1
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                            2
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                            3
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                            4
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                             5
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_EUSB_APB_N_SHIFT                                 6
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                         7
#define HSS1_CRG_RST0_CLR_IP_RST_DPTX_VCC_N_SHIFT                                      8
#define HSS1_CRG_RST0_CLR_IP_PRST_DPTX_SCTRL_N_SHIFT                                   9
#define HSS1_CRG_RST0_CLR_IP_PRST_DPTX_TRNG_N_SHIFT                                    10
#define HSS1_CRG_RST0_CLR_IP_RST_UFS_ELA_N_SHIFT                                       11
#define HSS1_CRG_RST0_READ                         0x0028
#define HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_SHIFT                                   0
#define HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_MASK                                    0x00000001
#define HSS1_CRG_RST0_READ_IP_RST_USB_GLB_N_SHIFT                                      1
#define HSS1_CRG_RST0_READ_IP_RST_USB_GLB_N_MASK                                       0x00000002
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                           2
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_SRAM_N_MASK                            0x00000004
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                           3
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB0_N_MASK                            0x00000008
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                           4
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB1_N_MASK                            0x00000010
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                            5
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_TCA_N_MASK                             0x00000020
#define HSS1_CRG_RST0_READ_IP_PRST_USB_EUSB_APB_N_SHIFT                                6
#define HSS1_CRG_RST0_READ_IP_PRST_USB_EUSB_APB_N_MASK                                 0x00000040
#define HSS1_CRG_RST0_READ_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                        7
#define HSS1_CRG_RST0_READ_IP_PRST_USB_SUBSYS_SCTRL_APB_N_MASK                         0x00000080
#define HSS1_CRG_RST0_READ_IP_RST_DPTX_VCC_N_SHIFT                                     8
#define HSS1_CRG_RST0_READ_IP_RST_DPTX_VCC_N_MASK                                      0x00000100
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_SCTRL_N_SHIFT                                  9
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_SCTRL_N_MASK                                   0x00000200
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_TRNG_N_SHIFT                                   10
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_TRNG_N_MASK                                    0x00000400
#define HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_SHIFT                                      11
#define HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_MASK                                       0x00000800
#define HSS1_CRG_CLKDIV0                           0x0030
#define HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_SHIFT                                    0
#define HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_MASK                                     0x0000003f
#define HSS1_CRG_CLKDIV1                           0x0040
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_SHIFT                                    0
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_MASK                                     0x0000003f
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_SHIFT                                        6
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_MASK                                         0x00000fc0
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_SHIFT                                  12
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_MASK                                   0x00001000
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_SHIFT                                      13
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_MASK                                       0x00002000
#define HSS1_CRG_CLKDIV1_SC_GT_PCLK_USB_EUSB_APB_SHIFT                                 14
#define HSS1_CRG_CLKDIV1_SC_GT_PCLK_USB_EUSB_APB_MASK                                  0x00004000
#define HSS1_CRG_CLKDIV2                           0x0050
#define HSS1_CRG_CLKDIV2_DIV_CLK_USB_BUS_EARLY_SHIFT                                   0
#define HSS1_CRG_CLKDIV2_DIV_CLK_USB_BUS_EARLY_MASK                                    0x0000003f
#define HSS1_CRG_CLKDIV2_DIV_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                        6
#define HSS1_CRG_CLKDIV2_DIV_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                         0x00000fc0
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_USB_BUS_EARLY_SHIFT                                 12
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_USB_BUS_EARLY_MASK                                  0x00001000
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      13
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                       0x00002000
#define HSS1_CRG_CLKDIV4                           0x0070
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_SHIFT                                0
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_MASK                                 0x0000003f
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI1_SHIFT                                6
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI1_MASK                                 0x00000fc0
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              12
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_MASK                               0x00001000
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              13
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI1_MASK                               0x00002000
#define HSS1_CRG_CLKDIV5                           0x0080
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI2_SHIFT                                0
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI2_MASK                                 0x0000003f
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI3_SHIFT                                6
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI3_MASK                                 0x00000fc0
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              12
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI2_MASK                               0x00001000
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              13
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI3_MASK                               0x00002000
#define HSS1_CRG_CLKDIV6                           0x0090
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI0_SHIFT                               0
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI0_MASK                                0x0000003f
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI1_SHIFT                               6
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI1_MASK                                0x00000fc0
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             12
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI0_MASK                              0x00001000
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             13
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI1_MASK                              0x00002000
#define HSS1_CRG_CLKDIV7                           0x00a0
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL0_TEST_SHIFT                                    0
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL0_TEST_MASK                                     0x0000003f
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL1_TEST_SHIFT                                    6
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL1_TEST_MASK                                     0x00000fc0
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL0_TEST_SHIFT                                  12
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL0_TEST_MASK                                   0x00001000
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL1_TEST_SHIFT                                  13
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL1_TEST_MASK                                   0x00002000
#define HSS1_CRG_CLKDIV8                           0x00b0
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL2_TEST_SHIFT                                    0
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL2_TEST_MASK                                     0x0000003f
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL3_TEST_SHIFT                                    6
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL3_TEST_MASK                                     0x00000fc0
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL2_TEST_SHIFT                                  12
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL2_TEST_MASK                                   0x00001000
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL3_TEST_SHIFT                                  13
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL3_TEST_MASK                                   0x00002000
#define HSS1_CRG_CLKDIV9                           0x00c0
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL0_TEST_SHIFT                                   0
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL0_TEST_MASK                                    0x0000003f
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL1_TEST_SHIFT                                   6
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL1_TEST_MASK                                    0x00000fc0
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL0_TEST_SHIFT                                 12
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL0_TEST_MASK                                  0x00001000
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL1_TEST_SHIFT                                 13
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL1_TEST_MASK                                  0x00002000
#define HSS1_CRG_CLKDIV10                          0x00d0
#define HSS1_CRG_CLKDIV10_DIV_CLK_DSI_SYS_SHIFT                                        0
#define HSS1_CRG_CLKDIV10_DIV_CLK_DSI_SYS_MASK                                         0x0000003f
#define HSS1_CRG_CLKDIV10_SC_GT_CLK_DSI_SYS_SHIFT                                      6
#define HSS1_CRG_CLKDIV10_SC_GT_CLK_DSI_SYS_MASK                                       0x00000040
#define HSS1_CRG_CLKST3                            0x00e0
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_SHIFT                                0
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_MASK                                 0x00000001
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_SHIFT                                    2
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_MASK                                     0x00000004
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_SHIFT                                3
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_MASK                                 0x00000008
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_USB_BUS_EARLY_SHIFT                               4
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_USB_BUS_EARLY_MASK                                0x00000010
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                    5
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                     0x00000020
#define HSS1_CRG_CLKST3_DIV_DONE_ACLK_DPTX_ESM_SHIFT                                   6
#define HSS1_CRG_CLKST3_DIV_DONE_ACLK_DPTX_ESM_MASK                                    0x00000040
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI0_SHIFT                            7
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI0_MASK                             0x00000080
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI1_SHIFT                            8
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI1_MASK                             0x00000100
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI2_SHIFT                            9
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI2_MASK                             0x00000200
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI3_SHIFT                            10
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI3_MASK                             0x00000400
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI0_SHIFT                           11
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI0_MASK                            0x00000800
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI1_SHIFT                           12
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI1_MASK                            0x00001000
#define HSS1_CRG_CLKST3_SC_ST_CLK_UFS_CORE_SHIFT                                       13
#define HSS1_CRG_CLKST3_SC_ST_CLK_UFS_CORE_MASK                                        0x00002000
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DSI_SYS_SHIFT                                     14
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DSI_SYS_MASK                                      0x00004000
#define HSS1_CRG_HSS1CTRL0                         0x0100
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI0_SHIFT                             0
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI0_MASK                              0x00000001
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI1_SHIFT                             1
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI1_MASK                              0x00000002
#define HSS1_CRG_HSS1CTRL1                         0x0110
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_HSS1_PLL_TEST_SHIFT                                 0
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_HSS1_PLL_TEST_MASK                                  0x00000001
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DSI_PLL_TEST_SHIFT                                  1
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DSI_PLL_TEST_MASK                                   0x00000002
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DP_PLL_TEST_SHIFT                                   2
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DP_PLL_TEST_MASK                                    0x0000000c
#define HSS1_CRG_HSS1CTRL2                         0x0120
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_BUS_EARLY_BYPASS_SHIFT                          0
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_BUS_EARLY_BYPASS_MASK                           0x00000001
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_COMBOPHY_FW_BYPASS_SHIFT                        1
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_COMBOPHY_FW_BYPASS_MASK                         0x00000002
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_REF_ALT_BYPASS_SHIFT                            2
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_REF_ALT_BYPASS_MASK                             0x00000004
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_EUSB_REF_BYPASS_SHIFT                           3
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_EUSB_REF_BYPASS_MASK                            0x00000008
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_CONTROLLER_REF_BYPASS_SHIFT                     4
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_CONTROLLER_REF_BYPASS_MASK                      0x00000010
#define HSS1_CRG_HSS1STAT0                         0x0130
#define HSS1_CRG_HSS1STAT0_USB_IDLE_STATE_SHIFT                                        0
#define HSS1_CRG_HSS1STAT0_USB_IDLE_STATE_MASK                                         0x00000001
#define HSS1_CRG_HSS1STAT0_UFS_HIBERNATE_STATE_SHIFT                                   1
#define HSS1_CRG_HSS1STAT0_UFS_HIBERNATE_STATE_MASK                                    0x00000002
#define HSS1_CRG_HSS1STAT0_DPTX_IDLE_SHIFT                                             2
#define HSS1_CRG_HSS1STAT0_DPTX_IDLE_MASK                                              0x00000004
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_USB_SHIFT                                3
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_USB_MASK                                 0x00000008
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_UFS_SHIFT                                4
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_UFS_MASK                                 0x00000010
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_BUS_EARLY_SHIFT                                 5
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_BUS_EARLY_MASK                                  0x00000020
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_COMBOPHY_FW_SHIFT                               6
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_COMBOPHY_FW_MASK                                0x00000040
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_REF_ALT_SHIFT                                   7
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_REF_ALT_MASK                                    0x00000080
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_EUSB_REF_SHIFT                                  8
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_EUSB_REF_MASK                                   0x00000100
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_CONTROLLER_REF_SHIFT                            9
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_CONTROLLER_REF_MASK                             0x00000200
#define HSS1_CRG_HSS1CTRL3                         0x0140
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_TPC_BYPASS_SHIFT                            0
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_TPC_BYPASS_MASK                             0x00000001
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_TPC_BYPASS_SHIFT                            1
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_TPC_BYPASS_MASK                             0x00000002
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_SUBSYS_BYPASS_SHIFT                         2
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_SUBSYS_BYPASS_MASK                          0x00000004
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_HSS1_SCTRL_BYPASS_SHIFT                         3
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_HSS1_SCTRL_BYPASS_MASK                          0x00000008
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_MESSAGEBUS_BYPASS_SHIFT                      4
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_MESSAGEBUS_BYPASS_MASK                       0x00000010
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_SCTRL_BYPASS_SHIFT                           5
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_SCTRL_BYPASS_MASK                            0x00000020
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_TRNG_BYPASS_SHIFT                            6
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_TRNG_BYPASS_MASK                             0x00000040
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_ESM_HDCP22_BYPASS_SHIFT                      7
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_ESM_HDCP22_BYPASS_MASK                       0x00000080
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DW_DPC_BYPASS_SHIFT                             8
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DW_DPC_BYPASS_MASK                              0x00000100
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_EUSB_APB_BYPASS_SHIFT                       9
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_EUSB_APB_BYPASS_MASK                        0x00000200
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_SRAM_BYPASS_SHIFT                  10
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_SRAM_BYPASS_MASK                   0x00000400
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_TCA_BYPASS_SHIFT                   11
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_TCA_BYPASS_MASK                    0x00000800
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB1_BYPASS_SHIFT                  12
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB1_BYPASS_MASK                   0x00001000
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB0_BYPASS_SHIFT                  13
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB0_BYPASS_MASK                   0x00002000
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_SCTRL_APB_BYPASS_SHIFT                      14
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_SCTRL_APB_BYPASS_MASK                       0x00004000
#define HSS1_CRG_AUTOFSCTRL0                       0x0150
#define HSS1_CRG_AUTOFSCTRL0_USB_IDLE_STATE_CFG_BYPASS_SHIFT                           0
#define HSS1_CRG_AUTOFSCTRL0_USB_IDLE_STATE_CFG_BYPASS_MASK                            0x00000001
#define HSS1_CRG_AUTOFSCTRL0_UFS_HIBERNATE_STATE_CFG_BYPASS_SHIFT                      1
#define HSS1_CRG_AUTOFSCTRL0_UFS_HIBERNATE_STATE_CFG_BYPASS_MASK                       0x00000002
#define HSS1_CRG_AUTOFSCTRL0_DPTX_IDLE_CFG_BYPASS_SHIFT                                2
#define HSS1_CRG_AUTOFSCTRL0_DPTX_IDLE_CFG_BYPASS_MASK                                 0x00000004
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_USB_CFG_BYPASS_SHIFT                   3
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_USB_CFG_BYPASS_MASK                    0x00000008
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_UFS_CFG_BYPASS_SHIFT                   4
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_UFS_CFG_BYPASS_MASK                    0x00000010
#define HSS1_CRG_AUTOFSCTRL0_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT 5
#define HSS1_CRG_AUTOFSCTRL0_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_CFG_BYPASS_MASK  0x00000020
#define HSS1_CRG_AUTOFSCTRL0_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT           6
#define HSS1_CRG_AUTOFSCTRL0_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK            0x007fffc0
#define HSS1_CRG_AUTOFSCTRL1                       0x0154
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_IN_HSS1_NOC_CFG_SHIFT                            0
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_IN_HSS1_NOC_CFG_MASK                             0x000003ff
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_HSS1_NOC_CFG_SHIFT                           10
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_HSS1_NOC_CFG_MASK                            0x000ffc00
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_HSS1_NOC_CFG_SHIFT                        20
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_HSS1_NOC_CFG_MASK                         0x00100000
#define HSS1_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_HSS1_NOC_CFG_SHIFT                           21
#define HSS1_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_HSS1_NOC_CFG_MASK                            0x07e00000
#define HSS1_CRG_AUTOFSCTRL1_AUTOFS_EN_HSS1_NOC_CFG_SHIFT                              31
#define HSS1_CRG_AUTOFSCTRL1_AUTOFS_EN_HSS1_NOC_CFG_MASK                               0x80000000
#define HSS1_CRG_AUTOFSCTRL2                       0x0158
#define HSS1_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_HSS1_NOC_CFG_SHIFT                          0
#define HSS1_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_HSS1_NOC_CFG_MASK                           0x0000ffff
#define HSS1_CRG_PLL_LOCK_STATE                    0x0200
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL0_SHIFT                           0
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL0_MASK                            0x00000001
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL0_SHIFT                                 1
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL0_MASK                                  0x00000002
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL1_SHIFT                           2
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL1_MASK                            0x00000004
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL1_SHIFT                                 3
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL1_MASK                                  0x00000008
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL2_SHIFT                           4
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL2_MASK                            0x00000010
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL2_SHIFT                                 5
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL2_MASK                                  0x00000020
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL3_SHIFT                           6
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL3_MASK                            0x00000040
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL3_SHIFT                                 7
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL3_MASK                                  0x00000080
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL0_SHIFT                          8
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL0_MASK                           0x00000100
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL0_SHIFT                                9
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL0_MASK                                 0x00000200
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL1_SHIFT                          10
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL1_MASK                           0x00000400
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL1_SHIFT                                11
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL1_MASK                                 0x00000800
#define HSS1_CRG_INTR_MASK_DSI_PLL1                0x0210
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_VOTE_EN_ERR_DSI_PLL1_SHIFT               0
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_VOTE_EN_ERR_DSI_PLL1_MASK                0x00000001
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_UNLOCK_DSI_PLL1_SHIFT                1
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_UNLOCK_DSI_PLL1_MASK                 0x00000002
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_INI_ERR_DSI_PLL1_SHIFT               2
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_INI_ERR_DSI_PLL1_MASK                0x00000004
#define HSS1_CRG_INTR_MASK_DSI_PLL0                0x0220
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_VOTE_EN_ERR_DSI_PLL0_SHIFT               0
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_VOTE_EN_ERR_DSI_PLL0_MASK                0x00000001
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_UNLOCK_DSI_PLL0_SHIFT                1
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_UNLOCK_DSI_PLL0_MASK                 0x00000002
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_INI_ERR_DSI_PLL0_SHIFT               2
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_INI_ERR_DSI_PLL0_MASK                0x00000004
#define HSS1_CRG_INTR_MASK_DP_PLL3                 0x0230
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_VOTE_EN_ERR_DP_PLL3_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_VOTE_EN_ERR_DP_PLL3_MASK                  0x00000001
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_UNLOCK_DP_PLL3_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_UNLOCK_DP_PLL3_MASK                   0x00000002
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_INI_ERR_DP_PLL3_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_INI_ERR_DP_PLL3_MASK                  0x00000004
#define HSS1_CRG_INTR_MASK_DP_PLL2                 0x0240
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_VOTE_EN_ERR_DP_PLL2_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_VOTE_EN_ERR_DP_PLL2_MASK                  0x00000001
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_UNLOCK_DP_PLL2_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_UNLOCK_DP_PLL2_MASK                   0x00000002
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_INI_ERR_DP_PLL2_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_INI_ERR_DP_PLL2_MASK                  0x00000004
#define HSS1_CRG_INTR_MASK_DP_PLL1                 0x0250
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_VOTE_EN_ERR_DP_PLL1_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_VOTE_EN_ERR_DP_PLL1_MASK                  0x00000001
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_UNLOCK_DP_PLL1_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_UNLOCK_DP_PLL1_MASK                   0x00000002
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_INI_ERR_DP_PLL1_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_INI_ERR_DP_PLL1_MASK                  0x00000004
#define HSS1_CRG_INTR_MASK_DP_PLL0                 0x0260
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_VOTE_EN_ERR_DP_PLL0_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_VOTE_EN_ERR_DP_PLL0_MASK                  0x00000001
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_UNLOCK_DP_PLL0_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_UNLOCK_DP_PLL0_MASK                   0x00000002
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_INI_ERR_DP_PLL0_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_INI_ERR_DP_PLL0_MASK                  0x00000004
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1               0x0270
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL1_SHIFT             0
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL1_MASK              0x00000001
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_UNLOCK_DSI_PLL1_SHIFT              1
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_UNLOCK_DSI_PLL1_MASK               0x00000002
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_INI_ERR_DSI_PLL1_SHIFT             2
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_INI_ERR_DSI_PLL1_MASK              0x00000004
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0               0x0280
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL0_SHIFT             0
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL0_MASK              0x00000001
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_UNLOCK_DSI_PLL0_SHIFT              1
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_UNLOCK_DSI_PLL0_MASK               0x00000002
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_INI_ERR_DSI_PLL0_SHIFT             2
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_INI_ERR_DSI_PLL0_MASK              0x00000004
#define HSS1_CRG_INTR_CLEAR_DP_PLL3                0x0290
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_VOTE_EN_ERR_DP_PLL3_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_VOTE_EN_ERR_DP_PLL3_MASK                0x00000001
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_UNLOCK_DP_PLL3_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_UNLOCK_DP_PLL3_MASK                 0x00000002
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_INI_ERR_DP_PLL3_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_INI_ERR_DP_PLL3_MASK                0x00000004
#define HSS1_CRG_INTR_CLEAR_DP_PLL2                0x02a0
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_VOTE_EN_ERR_DP_PLL2_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_VOTE_EN_ERR_DP_PLL2_MASK                0x00000001
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_UNLOCK_DP_PLL2_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_UNLOCK_DP_PLL2_MASK                 0x00000002
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_INI_ERR_DP_PLL2_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_INI_ERR_DP_PLL2_MASK                0x00000004
#define HSS1_CRG_INTR_CLEAR_DP_PLL1                0x02b0
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_VOTE_EN_ERR_DP_PLL1_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_VOTE_EN_ERR_DP_PLL1_MASK                0x00000001
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_UNLOCK_DP_PLL1_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_UNLOCK_DP_PLL1_MASK                 0x00000002
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_INI_ERR_DP_PLL1_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_INI_ERR_DP_PLL1_MASK                0x00000004
#define HSS1_CRG_INTR_CLEAR_DP_PLL0                0x02c0
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_VOTE_EN_ERR_DP_PLL0_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_VOTE_EN_ERR_DP_PLL0_MASK                0x00000001
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_UNLOCK_DP_PLL0_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_UNLOCK_DP_PLL0_MASK                 0x00000002
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_INI_ERR_DP_PLL0_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_INI_ERR_DP_PLL0_MASK                0x00000004
#define HSS1_CRG_INTR_STATUS_DSI_PLL1              0x02d0
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_DSI_PLL1_SHIFT           0
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_DSI_PLL1_MASK            0x00000001
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_DSI_PLL1_SHIFT            1
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_DSI_PLL1_MASK             0x00000002
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_DSI_PLL1_SHIFT           2
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_DSI_PLL1_MASK            0x00000004
#define HSS1_CRG_INTR_STATUS_DSI_PLL0              0x02e0
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_DSI_PLL0_SHIFT           0
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_DSI_PLL0_MASK            0x00000001
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_DSI_PLL0_SHIFT            1
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_DSI_PLL0_MASK             0x00000002
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_DSI_PLL0_SHIFT           2
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_DSI_PLL0_MASK            0x00000004
#define HSS1_CRG_INTR_STATUS_DP_PLL3               0x02f0
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_DP_PLL3_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_DP_PLL3_MASK              0x00000001
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_UNLOCK_STATUS_DP_PLL3_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_UNLOCK_STATUS_DP_PLL3_MASK               0x00000002
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_INI_ERR_STATUS_DP_PLL3_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_INI_ERR_STATUS_DP_PLL3_MASK              0x00000004
#define HSS1_CRG_INTR_STATUS_DP_PLL2               0x0300
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_DP_PLL2_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_DP_PLL2_MASK              0x00000001
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_UNLOCK_STATUS_DP_PLL2_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_UNLOCK_STATUS_DP_PLL2_MASK               0x00000002
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_INI_ERR_STATUS_DP_PLL2_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_INI_ERR_STATUS_DP_PLL2_MASK              0x00000004
#define HSS1_CRG_INTR_STATUS_DP_PLL1               0x0310
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_DP_PLL1_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_DP_PLL1_MASK              0x00000001
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_UNLOCK_STATUS_DP_PLL1_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_UNLOCK_STATUS_DP_PLL1_MASK               0x00000002
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_INI_ERR_STATUS_DP_PLL1_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_INI_ERR_STATUS_DP_PLL1_MASK              0x00000004
#define HSS1_CRG_INTR_STATUS_DP_PLL0               0x0320
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_DP_PLL0_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_DP_PLL0_MASK              0x00000001
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_UNLOCK_STATUS_DP_PLL0_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_UNLOCK_STATUS_DP_PLL0_MASK               0x00000002
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_INI_ERR_STATUS_DP_PLL0_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_INI_ERR_STATUS_DP_PLL0_MASK              0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1         0x0330
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL1_SHIFT  0
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL1_MASK   0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL1_SHIFT   1
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL1_MASK    0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL1_SHIFT  2
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL1_MASK   0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0         0x0340
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL0_SHIFT  0
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL0_MASK   0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL0_SHIFT   1
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL0_MASK    0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL0_SHIFT  2
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL0_MASK   0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3          0x0350
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL3_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL3_MASK     0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL3_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL3_MASK      0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL3_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL3_MASK     0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2          0x0360
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL2_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL2_MASK     0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL2_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL2_MASK      0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL2_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL2_MASK     0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1          0x0370
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL1_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL1_MASK     0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL1_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL1_MASK      0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL1_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL1_MASK     0x00000004
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0          0x0380
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL0_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL0_MASK     0x00000001
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL0_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL0_MASK      0x00000002
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL0_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL0_MASK     0x00000004
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0               0x0400
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0_PLL_VOTE_EN_DP_PLL0_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0_PLL_VOTE_EN_DP_PLL0_MASK                          0x000000ff
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1               0x0410
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1_PLL_VOTE_EN_DP_PLL1_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1_PLL_VOTE_EN_DP_PLL1_MASK                          0x000000ff
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2               0x0420
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2_PLL_VOTE_EN_DP_PLL2_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2_PLL_VOTE_EN_DP_PLL2_MASK                          0x000000ff
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3               0x0430
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3_PLL_VOTE_EN_DP_PLL3_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3_PLL_VOTE_EN_DP_PLL3_MASK                          0x000000ff
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0              0x0440
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0_PLL_VOTE_EN_DSI_PLL0_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0_PLL_VOTE_EN_DSI_PLL0_MASK                        0x000000ff
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1              0x0450
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1_PLL_VOTE_EN_DSI_PLL1_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1_PLL_VOTE_EN_DSI_PLL1_MASK                        0x000000ff
#define HSS1_CRG_CLKGT2_SET                        0x3000
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_ESM_APB2_SHIFT                                0
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_TRNG_APB3_SHIFT                               1
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                           2
#define HSS1_CRG_CLKGT2_SET_GT_ACLK_DPTX_ESM_SHIFT                                     3
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL0_LOGIC_SHIFT                                 4
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL1_LOGIC_SHIFT                                 5
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL2_LOGIC_SHIFT                                 6
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL3_LOGIC_SHIFT                                 7
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DSI_PLL0_LOGIC_SHIFT                                8
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DSI_PLL1_LOGIC_SHIFT                                9
#define HSS1_CRG_CLKGT2_CLR                        0x3004
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_ESM_APB2_SHIFT                                0
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_TRNG_APB3_SHIFT                               1
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                           2
#define HSS1_CRG_CLKGT2_CLR_GT_ACLK_DPTX_ESM_SHIFT                                     3
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL0_LOGIC_SHIFT                                 4
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL1_LOGIC_SHIFT                                 5
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL2_LOGIC_SHIFT                                 6
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL3_LOGIC_SHIFT                                 7
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DSI_PLL0_LOGIC_SHIFT                                8
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DSI_PLL1_LOGIC_SHIFT                                9
#define HSS1_CRG_CLKGT2_READ                       0x3008
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_ESM_APB2_SHIFT                               0
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_ESM_APB2_MASK                                0x00000001
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_APB3_SHIFT                              1
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_APB3_MASK                               0x00000002
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                          2
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_ABRG_SLV_MASK                           0x00000004
#define HSS1_CRG_CLKGT2_READ_GT_ACLK_DPTX_ESM_SHIFT                                    3
#define HSS1_CRG_CLKGT2_READ_GT_ACLK_DPTX_ESM_MASK                                     0x00000008
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL0_LOGIC_SHIFT                                4
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL0_LOGIC_MASK                                 0x00000010
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL1_LOGIC_SHIFT                                5
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL1_LOGIC_MASK                                 0x00000020
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL2_LOGIC_SHIFT                                6
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL2_LOGIC_MASK                                 0x00000040
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL3_LOGIC_SHIFT                                7
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL3_LOGIC_MASK                                 0x00000080
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL0_LOGIC_SHIFT                               8
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL0_LOGIC_MASK                                0x00000100
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL1_LOGIC_SHIFT                               9
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL1_LOGIC_MASK                                0x00000200
#define HSS1_CRG_CLKST2                            0x300c
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_ESM_APB2_SHIFT                                    0
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_ESM_APB2_MASK                                     0x00000001
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_APB3_SHIFT                                   1
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_APB3_MASK                                    0x00000002
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                               2
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_ABRG_SLV_MASK                                0x00000004
#define HSS1_CRG_CLKST2_ST_ACLK_DPTX_ESM_SHIFT                                         3
#define HSS1_CRG_CLKST2_ST_ACLK_DPTX_ESM_MASK                                          0x00000008
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL0_LOGIC_SHIFT                                     4
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL0_LOGIC_MASK                                      0x00000010
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL1_LOGIC_SHIFT                                     5
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL1_LOGIC_MASK                                      0x00000020
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL2_LOGIC_SHIFT                                     6
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL2_LOGIC_MASK                                      0x00000040
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL3_LOGIC_SHIFT                                     7
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL3_LOGIC_MASK                                      0x00000080
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL0_LOGIC_SHIFT                                    8
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL0_LOGIC_MASK                                     0x00000100
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL1_LOGIC_SHIFT                                    9
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL1_LOGIC_MASK                                     0x00000200
#define HSS1_CRG_RST1_SET                          0x3020
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                 0
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                 1
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                 2
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                 3
#define HSS1_CRG_RST1_SET_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                                4
#define HSS1_CRG_RST1_SET_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                                5
#define HSS1_CRG_RST1_CLR                          0x3024
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                 0
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                 1
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                 2
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                 3
#define HSS1_CRG_RST1_CLR_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                                4
#define HSS1_CRG_RST1_CLR_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                                5
#define HSS1_CRG_RST1_READ                         0x3028
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                0
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL0_LOGIC_N_MASK                                 0x00000001
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                1
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL1_LOGIC_N_MASK                                 0x00000002
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                2
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL2_LOGIC_N_MASK                                 0x00000004
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                3
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL3_LOGIC_N_MASK                                 0x00000008
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                               4
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL0_LOGIC_N_MASK                                0x00000010
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                               5
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL1_LOGIC_N_MASK                                0x00000020
#define HSS1_CRG_CLKDIV3                           0x3030
#define HSS1_CRG_CLKDIV3_DIV_ACLK_DPTX_ESM_SHIFT                                       0
#define HSS1_CRG_CLKDIV3_DIV_ACLK_DPTX_ESM_MASK                                        0x0000003f
#define HSS1_CRG_CLKDIV3_SC_GT_ACLK_DPTX_ESM_SHIFT                                     6
#define HSS1_CRG_CLKDIV3_SC_GT_ACLK_DPTX_ESM_MASK                                      0x00000040
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0              0x3100
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_BYPASS_DP_PLL0_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_BYPASS_DP_PLL0_MASK                      0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_LOCK_TIMEOUT_DP_PLL0_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_LOCK_TIMEOUT_DP_PLL0_MASK                    0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_RETRY_TIMES_CFG_DP_PLL0_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_RETRY_TIMES_CFG_DP_PLL0_MASK                 0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_EN_DP_PLL0_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_EN_DP_PLL0_MASK                          0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_CFG_RSV0_DP_PLL0_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_CFG_RSV0_DP_PLL0_MASK                        0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0            0x3110
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_EN_DP_PLL0_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_EN_DP_PLL0_MASK                 0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_TIMES_DP_PLL0_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_TIMES_DP_PLL0_MASK              0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_CFG_RSV1_DP_PLL0_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_CFG_RSV1_DP_PLL0_MASK                      0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0          0x3120
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_ERR_BOOT_CNT_DP_PLL0_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_ERR_BOOT_CNT_DP_PLL0_MASK                    0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_PRESS_TEST_END_DP_PLL0_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_PRESS_TEST_END_DP_PLL0_MASK                  0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0             0x3130
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_HW_VOTE_MASK_DP_PLL0_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_HW_VOTE_MASK_DP_PLL0_MASK                   0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_SFT_VOTE_MASK_DP_PLL0_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_SFT_VOTE_MASK_DP_PLL0_MASK                  0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_CFG_RSV2_DP_PLL0_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_CFG_RSV2_DP_PLL0_MASK                       0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0           0x3150
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0_PLL_VOTE_BYPASS_DP_PLL0_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0_PLL_VOTE_BYPASS_DP_PLL0_MASK                  0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0               0x3160
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0_PLL_VOTE_GT_DP_PLL0_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0_PLL_VOTE_GT_DP_PLL0_MASK                          0x000000ff
#define HSS1_CRG_PLL_CTRL0_DP_PLL0                 0x3170
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_EN_DP_PLL0_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_EN_DP_PLL0_MASK                                 0x00000001
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_BYPASS_DP_PLL0_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_BYPASS_DP_PLL0_MASK                             0x00000002
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_REFDIV_DP_PLL0_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_REFDIV_DP_PLL0_MASK                             0x000000fc
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_FBDIV_DP_PLL0_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_FBDIV_DP_PLL0_MASK                              0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_POSTDIV_DP_PLL0_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_POSTDIV_DP_PLL0_MASK                            0x001c0000
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_VALID_DP_PLL0_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_VALID_DP_PLL0_MASK                          0x00200000
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_GT_DP_PLL0_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_GT_DP_PLL0_MASK                                 0x00400000
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_RSV3_DP_PLL0_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_RSV3_DP_PLL0_MASK                           0xff800000
#define HSS1_CRG_PLL_CTRL1_DP_PLL0                 0x3180
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_FRAC_DP_PLL0_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_FRAC_DP_PLL0_MASK                               0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DSMEN_DP_PLL0_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DSMEN_DP_PLL0_MASK                              0x01000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DACEN_DP_PLL0_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DACEN_DP_PLL0_MASK                              0x02000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_CFG_RSV4_DP_PLL0_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_CFG_RSV4_DP_PLL0_MASK                           0xfc000000
#define HSS1_CRG_PLL_DEBUG_DP_PLL0                 0x3190
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALBYP_DP_PLL0_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALBYP_DP_PLL0_MASK                       0x00000001
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALCNT_DP_PLL0_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALCNT_DP_PLL0_MASK                       0x0000000e
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALEN_DP_PLL0_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALEN_DP_PLL0_MASK                        0x00000010
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALIN_DP_PLL0_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALIN_DP_PLL0_MASK                        0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETFASTCAL_DP_PLL0_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETFASTCAL_DP_PLL0_MASK                      0x00020000
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_CFG_RSV5_DP_PLL0_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_CFG_RSV5_DP_PLL0_MASK                           0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0           0x31a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_EN_STATE_DP_PLL0_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_EN_STATE_DP_PLL0_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALOUT_DP_PLL0_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALOUT_DP_PLL0_MASK                     0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALLOCK_DP_PLL0_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALLOCK_DP_PLL0_MASK                    0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_FSM_CUR_STATE_DP_PLL0_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_FSM_CUR_STATE_DP_PLL0_MASK                0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_RETRY_TIMES_CNT_DP_PLL0_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_RETRY_TIMES_CNT_DP_PLL0_MASK              0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_ST_CLK_PLL_DP_PLL0_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_ST_CLK_PLL_DP_PLL0_MASK                       0x00200000
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1              0x3200
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_BYPASS_DP_PLL1_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_BYPASS_DP_PLL1_MASK                      0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_LOCK_TIMEOUT_DP_PLL1_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_LOCK_TIMEOUT_DP_PLL1_MASK                    0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_RETRY_TIMES_CFG_DP_PLL1_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_RETRY_TIMES_CFG_DP_PLL1_MASK                 0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_EN_DP_PLL1_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_EN_DP_PLL1_MASK                          0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_CFG_RSV0_DP_PLL1_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_CFG_RSV0_DP_PLL1_MASK                        0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1            0x3210
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_EN_DP_PLL1_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_EN_DP_PLL1_MASK                 0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_TIMES_DP_PLL1_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_TIMES_DP_PLL1_MASK              0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_CFG_RSV1_DP_PLL1_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_CFG_RSV1_DP_PLL1_MASK                      0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1          0x3220
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_ERR_BOOT_CNT_DP_PLL1_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_ERR_BOOT_CNT_DP_PLL1_MASK                    0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_PRESS_TEST_END_DP_PLL1_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_PRESS_TEST_END_DP_PLL1_MASK                  0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1             0x3230
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_HW_VOTE_MASK_DP_PLL1_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_HW_VOTE_MASK_DP_PLL1_MASK                   0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_SFT_VOTE_MASK_DP_PLL1_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_SFT_VOTE_MASK_DP_PLL1_MASK                  0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_CFG_RSV2_DP_PLL1_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_CFG_RSV2_DP_PLL1_MASK                       0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1           0x3250
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1_PLL_VOTE_BYPASS_DP_PLL1_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1_PLL_VOTE_BYPASS_DP_PLL1_MASK                  0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1               0x3260
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1_PLL_VOTE_GT_DP_PLL1_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1_PLL_VOTE_GT_DP_PLL1_MASK                          0x000000ff
#define HSS1_CRG_PLL_CTRL0_DP_PLL1                 0x3270
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_EN_DP_PLL1_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_EN_DP_PLL1_MASK                                 0x00000001
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_BYPASS_DP_PLL1_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_BYPASS_DP_PLL1_MASK                             0x00000002
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_REFDIV_DP_PLL1_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_REFDIV_DP_PLL1_MASK                             0x000000fc
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_FBDIV_DP_PLL1_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_FBDIV_DP_PLL1_MASK                              0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_POSTDIV_DP_PLL1_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_POSTDIV_DP_PLL1_MASK                            0x001c0000
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_VALID_DP_PLL1_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_VALID_DP_PLL1_MASK                          0x00200000
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_GT_DP_PLL1_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_GT_DP_PLL1_MASK                                 0x00400000
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_RSV3_DP_PLL1_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_RSV3_DP_PLL1_MASK                           0xff800000
#define HSS1_CRG_PLL_CTRL1_DP_PLL1                 0x3280
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_FRAC_DP_PLL1_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_FRAC_DP_PLL1_MASK                               0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DSMEN_DP_PLL1_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DSMEN_DP_PLL1_MASK                              0x01000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DACEN_DP_PLL1_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DACEN_DP_PLL1_MASK                              0x02000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_CFG_RSV4_DP_PLL1_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_CFG_RSV4_DP_PLL1_MASK                           0xfc000000
#define HSS1_CRG_PLL_DEBUG_DP_PLL1                 0x3290
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALBYP_DP_PLL1_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALBYP_DP_PLL1_MASK                       0x00000001
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALCNT_DP_PLL1_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALCNT_DP_PLL1_MASK                       0x0000000e
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALEN_DP_PLL1_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALEN_DP_PLL1_MASK                        0x00000010
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALIN_DP_PLL1_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALIN_DP_PLL1_MASK                        0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETFASTCAL_DP_PLL1_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETFASTCAL_DP_PLL1_MASK                      0x00020000
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_CFG_RSV5_DP_PLL1_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_CFG_RSV5_DP_PLL1_MASK                           0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1           0x32a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_EN_STATE_DP_PLL1_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_EN_STATE_DP_PLL1_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALOUT_DP_PLL1_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALOUT_DP_PLL1_MASK                     0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALLOCK_DP_PLL1_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALLOCK_DP_PLL1_MASK                    0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_FSM_CUR_STATE_DP_PLL1_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_FSM_CUR_STATE_DP_PLL1_MASK                0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_RETRY_TIMES_CNT_DP_PLL1_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_RETRY_TIMES_CNT_DP_PLL1_MASK              0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_ST_CLK_PLL_DP_PLL1_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_ST_CLK_PLL_DP_PLL1_MASK                       0x00200000
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2              0x3300
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_BYPASS_DP_PLL2_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_BYPASS_DP_PLL2_MASK                      0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_LOCK_TIMEOUT_DP_PLL2_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_LOCK_TIMEOUT_DP_PLL2_MASK                    0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_RETRY_TIMES_CFG_DP_PLL2_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_RETRY_TIMES_CFG_DP_PLL2_MASK                 0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_EN_DP_PLL2_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_EN_DP_PLL2_MASK                          0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_CFG_RSV0_DP_PLL2_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_CFG_RSV0_DP_PLL2_MASK                        0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2            0x3310
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_EN_DP_PLL2_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_EN_DP_PLL2_MASK                 0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_TIMES_DP_PLL2_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_TIMES_DP_PLL2_MASK              0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_CFG_RSV1_DP_PLL2_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_CFG_RSV1_DP_PLL2_MASK                      0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2          0x3320
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_ERR_BOOT_CNT_DP_PLL2_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_ERR_BOOT_CNT_DP_PLL2_MASK                    0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_PRESS_TEST_END_DP_PLL2_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_PRESS_TEST_END_DP_PLL2_MASK                  0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2             0x3330
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_HW_VOTE_MASK_DP_PLL2_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_HW_VOTE_MASK_DP_PLL2_MASK                   0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_SFT_VOTE_MASK_DP_PLL2_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_SFT_VOTE_MASK_DP_PLL2_MASK                  0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_CFG_RSV2_DP_PLL2_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_CFG_RSV2_DP_PLL2_MASK                       0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2           0x3350
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2_PLL_VOTE_BYPASS_DP_PLL2_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2_PLL_VOTE_BYPASS_DP_PLL2_MASK                  0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2               0x3360
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2_PLL_VOTE_GT_DP_PLL2_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2_PLL_VOTE_GT_DP_PLL2_MASK                          0x000000ff
#define HSS1_CRG_PLL_CTRL0_DP_PLL2                 0x3370
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_EN_DP_PLL2_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_EN_DP_PLL2_MASK                                 0x00000001
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_BYPASS_DP_PLL2_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_BYPASS_DP_PLL2_MASK                             0x00000002
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_REFDIV_DP_PLL2_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_REFDIV_DP_PLL2_MASK                             0x000000fc
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_FBDIV_DP_PLL2_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_FBDIV_DP_PLL2_MASK                              0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_POSTDIV_DP_PLL2_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_POSTDIV_DP_PLL2_MASK                            0x001c0000
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_VALID_DP_PLL2_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_VALID_DP_PLL2_MASK                          0x00200000
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_GT_DP_PLL2_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_GT_DP_PLL2_MASK                                 0x00400000
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_RSV3_DP_PLL2_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_RSV3_DP_PLL2_MASK                           0xff800000
#define HSS1_CRG_PLL_CTRL1_DP_PLL2                 0x3380
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_FRAC_DP_PLL2_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_FRAC_DP_PLL2_MASK                               0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DSMEN_DP_PLL2_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DSMEN_DP_PLL2_MASK                              0x01000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DACEN_DP_PLL2_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DACEN_DP_PLL2_MASK                              0x02000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_CFG_RSV4_DP_PLL2_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_CFG_RSV4_DP_PLL2_MASK                           0xfc000000
#define HSS1_CRG_PLL_DEBUG_DP_PLL2                 0x3390
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALBYP_DP_PLL2_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALBYP_DP_PLL2_MASK                       0x00000001
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALCNT_DP_PLL2_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALCNT_DP_PLL2_MASK                       0x0000000e
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALEN_DP_PLL2_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALEN_DP_PLL2_MASK                        0x00000010
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALIN_DP_PLL2_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALIN_DP_PLL2_MASK                        0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETFASTCAL_DP_PLL2_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETFASTCAL_DP_PLL2_MASK                      0x00020000
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_CFG_RSV5_DP_PLL2_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_CFG_RSV5_DP_PLL2_MASK                           0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2           0x33a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_EN_STATE_DP_PLL2_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_EN_STATE_DP_PLL2_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALOUT_DP_PLL2_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALOUT_DP_PLL2_MASK                     0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALLOCK_DP_PLL2_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALLOCK_DP_PLL2_MASK                    0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_FSM_CUR_STATE_DP_PLL2_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_FSM_CUR_STATE_DP_PLL2_MASK                0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_RETRY_TIMES_CNT_DP_PLL2_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_RETRY_TIMES_CNT_DP_PLL2_MASK              0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_ST_CLK_PLL_DP_PLL2_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_ST_CLK_PLL_DP_PLL2_MASK                       0x00200000
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3              0x3400
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_BYPASS_DP_PLL3_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_BYPASS_DP_PLL3_MASK                      0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_LOCK_TIMEOUT_DP_PLL3_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_LOCK_TIMEOUT_DP_PLL3_MASK                    0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_RETRY_TIMES_CFG_DP_PLL3_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_RETRY_TIMES_CFG_DP_PLL3_MASK                 0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_EN_DP_PLL3_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_EN_DP_PLL3_MASK                          0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_CFG_RSV0_DP_PLL3_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_CFG_RSV0_DP_PLL3_MASK                        0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3            0x3410
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_EN_DP_PLL3_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_EN_DP_PLL3_MASK                 0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_TIMES_DP_PLL3_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_TIMES_DP_PLL3_MASK              0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_CFG_RSV1_DP_PLL3_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_CFG_RSV1_DP_PLL3_MASK                      0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3          0x3420
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_ERR_BOOT_CNT_DP_PLL3_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_ERR_BOOT_CNT_DP_PLL3_MASK                    0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_PRESS_TEST_END_DP_PLL3_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_PRESS_TEST_END_DP_PLL3_MASK                  0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3             0x3430
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_HW_VOTE_MASK_DP_PLL3_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_HW_VOTE_MASK_DP_PLL3_MASK                   0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_SFT_VOTE_MASK_DP_PLL3_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_SFT_VOTE_MASK_DP_PLL3_MASK                  0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_CFG_RSV2_DP_PLL3_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_CFG_RSV2_DP_PLL3_MASK                       0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3           0x3450
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3_PLL_VOTE_BYPASS_DP_PLL3_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3_PLL_VOTE_BYPASS_DP_PLL3_MASK                  0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3               0x3460
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3_PLL_VOTE_GT_DP_PLL3_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3_PLL_VOTE_GT_DP_PLL3_MASK                          0x000000ff
#define HSS1_CRG_PLL_CTRL0_DP_PLL3                 0x3470
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_EN_DP_PLL3_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_EN_DP_PLL3_MASK                                 0x00000001
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_BYPASS_DP_PLL3_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_BYPASS_DP_PLL3_MASK                             0x00000002
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_REFDIV_DP_PLL3_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_REFDIV_DP_PLL3_MASK                             0x000000fc
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_FBDIV_DP_PLL3_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_FBDIV_DP_PLL3_MASK                              0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_POSTDIV_DP_PLL3_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_POSTDIV_DP_PLL3_MASK                            0x001c0000
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_VALID_DP_PLL3_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_VALID_DP_PLL3_MASK                          0x00200000
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_GT_DP_PLL3_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_GT_DP_PLL3_MASK                                 0x00400000
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_RSV3_DP_PLL3_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_RSV3_DP_PLL3_MASK                           0xff800000
#define HSS1_CRG_PLL_CTRL1_DP_PLL3                 0x3480
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_FRAC_DP_PLL3_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_FRAC_DP_PLL3_MASK                               0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DSMEN_DP_PLL3_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DSMEN_DP_PLL3_MASK                              0x01000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DACEN_DP_PLL3_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DACEN_DP_PLL3_MASK                              0x02000000
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_CFG_RSV4_DP_PLL3_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_CFG_RSV4_DP_PLL3_MASK                           0xfc000000
#define HSS1_CRG_PLL_DEBUG_DP_PLL3                 0x3490
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALBYP_DP_PLL3_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALBYP_DP_PLL3_MASK                       0x00000001
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALCNT_DP_PLL3_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALCNT_DP_PLL3_MASK                       0x0000000e
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALEN_DP_PLL3_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALEN_DP_PLL3_MASK                        0x00000010
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALIN_DP_PLL3_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALIN_DP_PLL3_MASK                        0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETFASTCAL_DP_PLL3_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETFASTCAL_DP_PLL3_MASK                      0x00020000
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_CFG_RSV5_DP_PLL3_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_CFG_RSV5_DP_PLL3_MASK                           0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3           0x34a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_EN_STATE_DP_PLL3_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_EN_STATE_DP_PLL3_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALOUT_DP_PLL3_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALOUT_DP_PLL3_MASK                     0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALLOCK_DP_PLL3_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALLOCK_DP_PLL3_MASK                    0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_FSM_CUR_STATE_DP_PLL3_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_FSM_CUR_STATE_DP_PLL3_MASK                0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_RETRY_TIMES_CNT_DP_PLL3_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_RETRY_TIMES_CNT_DP_PLL3_MASK              0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_ST_CLK_PLL_DP_PLL3_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_ST_CLK_PLL_DP_PLL3_MASK                       0x00200000
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0             0x3500
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_BYPASS_DSI_PLL0_SHIFT                   0
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_BYPASS_DSI_PLL0_MASK                    0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_LOCK_TIMEOUT_DSI_PLL0_SHIFT                 1
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_LOCK_TIMEOUT_DSI_PLL0_MASK                  0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_RETRY_TIMES_CFG_DSI_PLL0_SHIFT              8
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_RETRY_TIMES_CFG_DSI_PLL0_MASK               0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_EN_DSI_PLL0_SHIFT                       11
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_EN_DSI_PLL0_MASK                        0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_CFG_RSV0_DSI_PLL0_SHIFT                     12
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_CFG_RSV0_DSI_PLL0_MASK                      0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0           0x3510
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_EN_DSI_PLL0_SHIFT              0
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_EN_DSI_PLL0_MASK               0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_TIMES_DSI_PLL0_SHIFT           1
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_TIMES_DSI_PLL0_MASK            0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_CFG_RSV1_DSI_PLL0_SHIFT                   25
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_CFG_RSV1_DSI_PLL0_MASK                    0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0         0x3520
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_ERR_BOOT_CNT_DSI_PLL0_SHIFT                 0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_ERR_BOOT_CNT_DSI_PLL0_MASK                  0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_PRESS_TEST_END_DSI_PLL0_SHIFT               24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_PRESS_TEST_END_DSI_PLL0_MASK                0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0            0x3530
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_HW_VOTE_MASK_DSI_PLL0_SHIFT                0
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_HW_VOTE_MASK_DSI_PLL0_MASK                 0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_SFT_VOTE_MASK_DSI_PLL0_SHIFT               8
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_SFT_VOTE_MASK_DSI_PLL0_MASK                0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_CFG_RSV2_DSI_PLL0_SHIFT                    16
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_CFG_RSV2_DSI_PLL0_MASK                     0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0          0x3550
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0_PLL_VOTE_BYPASS_DSI_PLL0_SHIFT               0
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0_PLL_VOTE_BYPASS_DSI_PLL0_MASK                0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0              0x3560
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0_PLL_VOTE_GT_DSI_PLL0_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0_PLL_VOTE_GT_DSI_PLL0_MASK                        0x000000ff
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0                0x3570
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_EN_DSI_PLL0_SHIFT                              0
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_EN_DSI_PLL0_MASK                               0x00000001
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_BYPASS_DSI_PLL0_SHIFT                          1
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_BYPASS_DSI_PLL0_MASK                           0x00000002
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_REFDIV_DSI_PLL0_SHIFT                          2
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_REFDIV_DSI_PLL0_MASK                           0x000000fc
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_FBDIV_DSI_PLL0_SHIFT                           8
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_FBDIV_DSI_PLL0_MASK                            0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_POSTDIV_DSI_PLL0_SHIFT                         18
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_POSTDIV_DSI_PLL0_MASK                          0x001c0000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_VALID_DSI_PLL0_SHIFT                       21
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_VALID_DSI_PLL0_MASK                        0x00200000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_GT_DSI_PLL0_SHIFT                              22
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_GT_DSI_PLL0_MASK                               0x00400000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_RSV3_DSI_PLL0_SHIFT                        23
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_RSV3_DSI_PLL0_MASK                         0xff800000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0                0x3580
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_FRAC_DSI_PLL0_SHIFT                            0
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_FRAC_DSI_PLL0_MASK                             0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DSMEN_DSI_PLL0_SHIFT                           24
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DSMEN_DSI_PLL0_MASK                            0x01000000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DACEN_DSI_PLL0_SHIFT                           25
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DACEN_DSI_PLL0_MASK                            0x02000000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_CFG_RSV4_DSI_PLL0_SHIFT                        26
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_CFG_RSV4_DSI_PLL0_MASK                         0xfc000000
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0                0x3590
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALBYP_DSI_PLL0_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALBYP_DSI_PLL0_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALCNT_DSI_PLL0_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALCNT_DSI_PLL0_MASK                     0x0000000e
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALEN_DSI_PLL0_SHIFT                     4
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALEN_DSI_PLL0_MASK                      0x00000010
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALIN_DSI_PLL0_SHIFT                     5
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALIN_DSI_PLL0_MASK                      0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETFASTCAL_DSI_PLL0_SHIFT                   17
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETFASTCAL_DSI_PLL0_MASK                    0x00020000
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_CFG_RSV5_DSI_PLL0_SHIFT                        18
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_CFG_RSV5_DSI_PLL0_MASK                         0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0          0x35a0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_EN_STATE_DSI_PLL0_SHIFT                  0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_EN_STATE_DSI_PLL0_MASK                   0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALOUT_DSI_PLL0_SHIFT                  1
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALOUT_DSI_PLL0_MASK                   0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALLOCK_DSI_PLL0_SHIFT                 13
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALLOCK_DSI_PLL0_MASK                  0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_FSM_CUR_STATE_DSI_PLL0_SHIFT             14
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_FSM_CUR_STATE_DSI_PLL0_MASK              0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_RETRY_TIMES_CNT_DSI_PLL0_SHIFT           18
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_RETRY_TIMES_CNT_DSI_PLL0_MASK            0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_ST_CLK_PLL_DSI_PLL0_SHIFT                    21
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_ST_CLK_PLL_DSI_PLL0_MASK                     0x00200000
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1             0x3600
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_BYPASS_DSI_PLL1_SHIFT                   0
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_BYPASS_DSI_PLL1_MASK                    0x00000001
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_LOCK_TIMEOUT_DSI_PLL1_SHIFT                 1
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_LOCK_TIMEOUT_DSI_PLL1_MASK                  0x000000fe
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_RETRY_TIMES_CFG_DSI_PLL1_SHIFT              8
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_RETRY_TIMES_CFG_DSI_PLL1_MASK               0x00000700
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_EN_DSI_PLL1_SHIFT                       11
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_EN_DSI_PLL1_MASK                        0x00000800
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_CFG_RSV0_DSI_PLL1_SHIFT                     12
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_CFG_RSV0_DSI_PLL1_MASK                      0xfffff000
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1           0x3610
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_EN_DSI_PLL1_SHIFT              0
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_EN_DSI_PLL1_MASK               0x00000001
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_TIMES_DSI_PLL1_SHIFT           1
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_TIMES_DSI_PLL1_MASK            0x01fffffe
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_CFG_RSV1_DSI_PLL1_SHIFT                   25
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_CFG_RSV1_DSI_PLL1_MASK                    0xfe000000
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1         0x3620
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_ERR_BOOT_CNT_DSI_PLL1_SHIFT                 0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_ERR_BOOT_CNT_DSI_PLL1_MASK                  0x00ffffff
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_PRESS_TEST_END_DSI_PLL1_SHIFT               24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_PRESS_TEST_END_DSI_PLL1_MASK                0x01000000
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1            0x3630
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_HW_VOTE_MASK_DSI_PLL1_SHIFT                0
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_HW_VOTE_MASK_DSI_PLL1_MASK                 0x000000ff
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_SFT_VOTE_MASK_DSI_PLL1_SHIFT               8
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_SFT_VOTE_MASK_DSI_PLL1_MASK                0x0000ff00
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_CFG_RSV2_DSI_PLL1_SHIFT                    16
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_CFG_RSV2_DSI_PLL1_MASK                     0xffff0000
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1          0x3650
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1_PLL_VOTE_BYPASS_DSI_PLL1_SHIFT               0
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1_PLL_VOTE_BYPASS_DSI_PLL1_MASK                0x000000ff
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1              0x3660
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1_PLL_VOTE_GT_DSI_PLL1_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1_PLL_VOTE_GT_DSI_PLL1_MASK                        0x000000ff
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1                0x3670
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_EN_DSI_PLL1_SHIFT                              0
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_EN_DSI_PLL1_MASK                               0x00000001
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_BYPASS_DSI_PLL1_SHIFT                          1
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_BYPASS_DSI_PLL1_MASK                           0x00000002
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_REFDIV_DSI_PLL1_SHIFT                          2
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_REFDIV_DSI_PLL1_MASK                           0x000000fc
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_FBDIV_DSI_PLL1_SHIFT                           8
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_FBDIV_DSI_PLL1_MASK                            0x0003ff00
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_POSTDIV_DSI_PLL1_SHIFT                         18
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_POSTDIV_DSI_PLL1_MASK                          0x001c0000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_VALID_DSI_PLL1_SHIFT                       21
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_VALID_DSI_PLL1_MASK                        0x00200000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_GT_DSI_PLL1_SHIFT                              22
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_GT_DSI_PLL1_MASK                               0x00400000
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_RSV3_DSI_PLL1_SHIFT                        23
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_RSV3_DSI_PLL1_MASK                         0xff800000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1                0x3680
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_FRAC_DSI_PLL1_SHIFT                            0
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_FRAC_DSI_PLL1_MASK                             0x00ffffff
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DSMEN_DSI_PLL1_SHIFT                           24
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DSMEN_DSI_PLL1_MASK                            0x01000000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DACEN_DSI_PLL1_SHIFT                           25
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DACEN_DSI_PLL1_MASK                            0x02000000
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_CFG_RSV4_DSI_PLL1_SHIFT                        26
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_CFG_RSV4_DSI_PLL1_MASK                         0xfc000000
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1                0x3690
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALBYP_DSI_PLL1_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALBYP_DSI_PLL1_MASK                     0x00000001
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALCNT_DSI_PLL1_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALCNT_DSI_PLL1_MASK                     0x0000000e
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALEN_DSI_PLL1_SHIFT                     4
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALEN_DSI_PLL1_MASK                      0x00000010
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALIN_DSI_PLL1_SHIFT                     5
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALIN_DSI_PLL1_MASK                      0x0001ffe0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETFASTCAL_DSI_PLL1_SHIFT                   17
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETFASTCAL_DSI_PLL1_MASK                    0x00020000
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_CFG_RSV5_DSI_PLL1_SHIFT                        18
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_CFG_RSV5_DSI_PLL1_MASK                         0xfffc0000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1          0x36a0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_EN_STATE_DSI_PLL1_SHIFT                  0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_EN_STATE_DSI_PLL1_MASK                   0x00000001
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALOUT_DSI_PLL1_SHIFT                  1
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALOUT_DSI_PLL1_MASK                   0x00001ffe
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALLOCK_DSI_PLL1_SHIFT                 13
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALLOCK_DSI_PLL1_MASK                  0x00002000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_FSM_CUR_STATE_DSI_PLL1_SHIFT             14
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_FSM_CUR_STATE_DSI_PLL1_MASK              0x0003c000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_RETRY_TIMES_CNT_DSI_PLL1_SHIFT           18
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_RETRY_TIMES_CNT_DSI_PLL1_MASK            0x001c0000
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_ST_CLK_PLL_DSI_PLL1_SHIFT                    21
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_ST_CLK_PLL_DSI_PLL1_MASK                     0x00200000
#define HSS1_CRG_VERSION                           0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1;
        unsigned int gt_clk_hss1_noc_ufs             :  1;
        unsigned int gt_clk_hss1_noc_usb             :  1;
        unsigned int gt_clk_hss1_noc_esm             :  1;
        unsigned int gt_clk_ufs_core                 :  1;
        unsigned int gt_pclk_ufs_apb                 :  1;
        unsigned int gt_clk_ufs_mphy_cfg             :  1;
        unsigned int gt_pclk_ufs_perf_stat           :  1;
        unsigned int gt_pclk_hss1_sctrl              :  1;
        unsigned int gt_pclk_usb_combophy_sram       :  1;
        unsigned int gt_pclk_usb_combophy_apb0       :  1;
        unsigned int gt_pclk_usb_combophy_apb1       :  1;
        unsigned int gt_pclk_usb_combophy_tca        :  1;
        unsigned int gt_pclk_eusb_abrg_slv           :  1;
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1;
        unsigned int gt_pclk_usb_eusb_apb            :  1;
        unsigned int gt_clk_usb_bus_early            :  1;
        unsigned int gt_clk_usb_combophy_fw          :  1;
        unsigned int gt_clk_usb_ref_alt              :  1;
        unsigned int gt_clk_usb_eusb_ref             :  1;
        unsigned int gt_clk_usb_controller_ref       :  1;
        unsigned int gt_pclk_usb_perf_stat           :  1;
        unsigned int gt_pclk_usbctrl_tpc             :  1;
        unsigned int gt_pclk_dptx_controller_apb0    :  1;
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1;
        unsigned int gt_pclk_dptx_messagebus         :  1;
        unsigned int gt_clk_dptx_controller_aux16mhz :  1;
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1;
        unsigned int gt_clk_dsi_sys                  :  1;
        unsigned int reserved_1                      :  3;
    } reg;
} hss1_crg_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1;
        unsigned int gt_clk_hss1_noc_ufs             :  1;
        unsigned int gt_clk_hss1_noc_usb             :  1;
        unsigned int gt_clk_hss1_noc_esm             :  1;
        unsigned int gt_clk_ufs_core                 :  1;
        unsigned int gt_pclk_ufs_apb                 :  1;
        unsigned int gt_clk_ufs_mphy_cfg             :  1;
        unsigned int gt_pclk_ufs_perf_stat           :  1;
        unsigned int gt_pclk_hss1_sctrl              :  1;
        unsigned int gt_pclk_usb_combophy_sram       :  1;
        unsigned int gt_pclk_usb_combophy_apb0       :  1;
        unsigned int gt_pclk_usb_combophy_apb1       :  1;
        unsigned int gt_pclk_usb_combophy_tca        :  1;
        unsigned int gt_pclk_eusb_abrg_slv           :  1;
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1;
        unsigned int gt_pclk_usb_eusb_apb            :  1;
        unsigned int gt_clk_usb_bus_early            :  1;
        unsigned int gt_clk_usb_combophy_fw          :  1;
        unsigned int gt_clk_usb_ref_alt              :  1;
        unsigned int gt_clk_usb_eusb_ref             :  1;
        unsigned int gt_clk_usb_controller_ref       :  1;
        unsigned int gt_pclk_usb_perf_stat           :  1;
        unsigned int gt_pclk_usbctrl_tpc             :  1;
        unsigned int gt_pclk_dptx_controller_apb0    :  1;
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1;
        unsigned int gt_pclk_dptx_messagebus         :  1;
        unsigned int gt_clk_dptx_controller_aux16mhz :  1;
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1;
        unsigned int gt_clk_dsi_sys                  :  1;
        unsigned int reserved_1                      :  3;
    } reg;
} hss1_crg_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1;
        unsigned int gt_clk_hss1_noc_ufs             :  1;
        unsigned int gt_clk_hss1_noc_usb             :  1;
        unsigned int gt_clk_hss1_noc_esm             :  1;
        unsigned int gt_clk_ufs_core                 :  1;
        unsigned int gt_pclk_ufs_apb                 :  1;
        unsigned int gt_clk_ufs_mphy_cfg             :  1;
        unsigned int gt_pclk_ufs_perf_stat           :  1;
        unsigned int gt_pclk_hss1_sctrl              :  1;
        unsigned int gt_pclk_usb_combophy_sram       :  1;
        unsigned int gt_pclk_usb_combophy_apb0       :  1;
        unsigned int gt_pclk_usb_combophy_apb1       :  1;
        unsigned int gt_pclk_usb_combophy_tca        :  1;
        unsigned int gt_pclk_eusb_abrg_slv           :  1;
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1;
        unsigned int gt_pclk_usb_eusb_apb            :  1;
        unsigned int gt_clk_usb_bus_early            :  1;
        unsigned int gt_clk_usb_combophy_fw          :  1;
        unsigned int gt_clk_usb_ref_alt              :  1;
        unsigned int gt_clk_usb_eusb_ref             :  1;
        unsigned int gt_clk_usb_controller_ref       :  1;
        unsigned int gt_pclk_usb_perf_stat           :  1;
        unsigned int gt_pclk_usbctrl_tpc             :  1;
        unsigned int gt_pclk_dptx_controller_apb0    :  1;
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1;
        unsigned int gt_pclk_dptx_messagebus         :  1;
        unsigned int gt_clk_dptx_controller_aux16mhz :  1;
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1;
        unsigned int gt_clk_dsi_sys                  :  1;
        unsigned int reserved_1                      :  3;
    } reg;
} hss1_crg_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1;
        unsigned int st_clk_hss1_noc_ufs             :  1;
        unsigned int st_clk_hss1_noc_usb             :  1;
        unsigned int st_clk_hss1_noc_esm             :  1;
        unsigned int st_clk_ufs_core                 :  1;
        unsigned int st_pclk_ufs_apb                 :  1;
        unsigned int st_clk_ufs_mphy_cfg             :  1;
        unsigned int st_pclk_ufs_perf_stat           :  1;
        unsigned int st_pclk_hss1_sctrl              :  1;
        unsigned int st_pclk_usb_combophy_sram       :  1;
        unsigned int st_pclk_usb_combophy_apb0       :  1;
        unsigned int st_pclk_usb_combophy_apb1       :  1;
        unsigned int st_pclk_usb_combophy_tca        :  1;
        unsigned int st_pclk_eusb_abrg_slv           :  1;
        unsigned int st_pclk_usb_subsys_sctrl_apb    :  1;
        unsigned int st_pclk_usb_eusb_apb            :  1;
        unsigned int st_clk_usb_bus_early            :  1;
        unsigned int st_clk_usb_combophy_fw          :  1;
        unsigned int st_clk_usb_ref_alt              :  1;
        unsigned int st_clk_usb_eusb_ref             :  1;
        unsigned int st_clk_usb_controller_ref       :  1;
        unsigned int st_pclk_usb_perf_stat           :  1;
        unsigned int st_pclk_usbctrl_tpc             :  1;
        unsigned int st_pclk_dptx_controller_apb0    :  1;
        unsigned int st_pclk_dptx_sctrl_apb1         :  1;
        unsigned int st_pclk_dptx_messagebus         :  1;
        unsigned int st_clk_dptx_controller_aux16mhz :  1;
        unsigned int st_clk_dptx_esm_aux16mhz        :  1;
        unsigned int st_clk_dsi_sys                  :  1;
        unsigned int reserved_1                      :  3;
    } reg;
} hss1_crg_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int gt_clk_ref_cdphy         :  1;
        unsigned int gt_pclk_ufsctrl_tpc      :  1;
        unsigned int gt_clk_ufs_ela           :  1;
        unsigned int reserved_0               : 23;
    } reg;
} hss1_crg_clkgt1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int gt_clk_ref_cdphy         :  1;
        unsigned int gt_pclk_ufsctrl_tpc      :  1;
        unsigned int gt_clk_ufs_ela           :  1;
        unsigned int reserved_0               : 23;
    } reg;
} hss1_crg_clkgt1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1;
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int gt_clk_ref_cdphy         :  1;
        unsigned int gt_pclk_ufsctrl_tpc      :  1;
        unsigned int gt_clk_ufs_ela           :  1;
        unsigned int reserved_0               : 23;
    } reg;
} hss1_crg_clkgt1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_hss12dpu_dp_ipi0  :  1;
        unsigned int st_clk_hss12dpu_dp_ipi1  :  1;
        unsigned int st_clk_hss12dpu_dp_ipi2  :  1;
        unsigned int st_clk_hss12dpu_dp_ipi3  :  1;
        unsigned int st_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int st_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int st_clk_ref_cdphy         :  1;
        unsigned int st_pclk_ufsctrl_tpc      :  1;
        unsigned int st_clk_ufs_ela           :  1;
        unsigned int reserved_0               : 23;
    } reg;
} hss1_crg_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1;
        unsigned int ip_rst_usb_glb_n               :  1;
        unsigned int ip_prst_usb_combophy_sram_n    :  1;
        unsigned int ip_prst_usb_combophy_apb0_n    :  1;
        unsigned int ip_prst_usb_combophy_apb1_n    :  1;
        unsigned int ip_prst_usb_combophy_tca_n     :  1;
        unsigned int ip_prst_usb_eusb_apb_n         :  1;
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1;
        unsigned int ip_rst_dptx_vcc_n              :  1;
        unsigned int ip_prst_dptx_sctrl_n           :  1;
        unsigned int ip_prst_dptx_trng_n            :  1;
        unsigned int ip_rst_ufs_ela_n               :  1;
        unsigned int reserved_0                     : 20;
    } reg;
} hss1_crg_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1;
        unsigned int ip_rst_usb_glb_n               :  1;
        unsigned int ip_prst_usb_combophy_sram_n    :  1;
        unsigned int ip_prst_usb_combophy_apb0_n    :  1;
        unsigned int ip_prst_usb_combophy_apb1_n    :  1;
        unsigned int ip_prst_usb_combophy_tca_n     :  1;
        unsigned int ip_prst_usb_eusb_apb_n         :  1;
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1;
        unsigned int ip_rst_dptx_vcc_n              :  1;
        unsigned int ip_prst_dptx_sctrl_n           :  1;
        unsigned int ip_prst_dptx_trng_n            :  1;
        unsigned int ip_rst_ufs_ela_n               :  1;
        unsigned int reserved_0                     : 20;
    } reg;
} hss1_crg_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1;
        unsigned int ip_rst_usb_glb_n               :  1;
        unsigned int ip_prst_usb_combophy_sram_n    :  1;
        unsigned int ip_prst_usb_combophy_apb0_n    :  1;
        unsigned int ip_prst_usb_combophy_apb1_n    :  1;
        unsigned int ip_prst_usb_combophy_tca_n     :  1;
        unsigned int ip_prst_usb_eusb_apb_n         :  1;
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1;
        unsigned int ip_rst_dptx_vcc_n              :  1;
        unsigned int ip_prst_dptx_sctrl_n           :  1;
        unsigned int ip_prst_dptx_trng_n            :  1;
        unsigned int ip_rst_ufs_ela_n               :  1;
        unsigned int reserved_0                     : 20;
    } reg;
} hss1_crg_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss1_noc_cfg :  6;
        unsigned int reserved_0           : 10;
        unsigned int _bm_                 : 16;
    } reg;
} hss1_crg_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_ufs_mphy_cfg    :  6;
        unsigned int div_clk_ufs_core        :  6;
        unsigned int sc_gt_clk_ufs_mphy_cfg  :  1;
        unsigned int sc_gt_clk_ufs_core      :  1;
        unsigned int sc_gt_pclk_usb_eusb_apb :  1;
        unsigned int reserved_0              :  1;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_clkdiv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_usb_bus_early              :  6;
        unsigned int div_clk_dptx_controller_aux16mhz   :  6;
        unsigned int sc_gt_clk_usb_bus_early            :  1;
        unsigned int sc_gt_clk_dptx_controller_aux16mhz :  1;
        unsigned int reserved_0                         :  2;
        unsigned int _bm_                               : 16;
    } reg;
} hss1_crg_clkdiv2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dp_ipi0   :  6;
        unsigned int div_clk_hss12dpu_dp_ipi1   :  6;
        unsigned int sc_gt_clk_hss12dpu_dp_ipi0 :  1;
        unsigned int sc_gt_clk_hss12dpu_dp_ipi1 :  1;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} hss1_crg_clkdiv4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dp_ipi2   :  6;
        unsigned int div_clk_hss12dpu_dp_ipi3   :  6;
        unsigned int sc_gt_clk_hss12dpu_dp_ipi2 :  1;
        unsigned int sc_gt_clk_hss12dpu_dp_ipi3 :  1;
        unsigned int reserved_0                 :  2;
        unsigned int _bm_                       : 16;
    } reg;
} hss1_crg_clkdiv5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dsi_ipi0   :  6;
        unsigned int div_clk_hss12dpu_dsi_ipi1   :  6;
        unsigned int sc_gt_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int sc_gt_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int reserved_0                  :  2;
        unsigned int _bm_                        : 16;
    } reg;
} hss1_crg_clkdiv6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dp_pll0_test   :  6;
        unsigned int div_clk_dp_pll1_test   :  6;
        unsigned int sc_gt_clk_dp_pll0_test :  1;
        unsigned int sc_gt_clk_dp_pll1_test :  1;
        unsigned int reserved_0             :  2;
        unsigned int _bm_                   : 16;
    } reg;
} hss1_crg_clkdiv7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dp_pll2_test   :  6;
        unsigned int div_clk_dp_pll3_test   :  6;
        unsigned int sc_gt_clk_dp_pll2_test :  1;
        unsigned int sc_gt_clk_dp_pll3_test :  1;
        unsigned int reserved_0             :  2;
        unsigned int _bm_                   : 16;
    } reg;
} hss1_crg_clkdiv8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll0_test   :  6;
        unsigned int div_clk_dsi_pll1_test   :  6;
        unsigned int sc_gt_clk_dsi_pll0_test :  1;
        unsigned int sc_gt_clk_dsi_pll1_test :  1;
        unsigned int reserved_0              :  2;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_clkdiv9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_sys   :  6;
        unsigned int sc_gt_clk_dsi_sys :  1;
        unsigned int reserved_0        :  9;
        unsigned int _bm_              : 16;
    } reg;
} hss1_crg_clkdiv10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_hss1_noc_cfg             :  1;
        unsigned int reserved_0                            :  1;
        unsigned int div_done_clk_ufs_core                 :  1;
        unsigned int div_done_clk_ufs_mphy_cfg             :  1;
        unsigned int div_done_clk_usb_bus_early            :  1;
        unsigned int div_done_clk_dptx_controller_aux16mhz :  1;
        unsigned int div_done_aclk_dptx_esm                :  1;
        unsigned int div_done_clk_hss12dpu_dp_ipi0         :  1;
        unsigned int div_done_clk_hss12dpu_dp_ipi1         :  1;
        unsigned int div_done_clk_hss12dpu_dp_ipi2         :  1;
        unsigned int div_done_clk_hss12dpu_dp_ipi3         :  1;
        unsigned int div_done_clk_hss12dpu_dsi_ipi0        :  1;
        unsigned int div_done_clk_hss12dpu_dsi_ipi1        :  1;
        unsigned int sc_st_clk_ufs_core                    :  1;
        unsigned int div_done_clk_dsi_sys                  :  1;
        unsigned int reserved_1                            : 17;
    } reg;
} hss1_crg_clkst3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_hss12dpu_dsi_ipi0 :  1;
        unsigned int sel_clk_hss12dpu_dsi_ipi1 :  1;
        unsigned int reserved_0                : 14;
        unsigned int _bm_                      : 16;
    } reg;
} hss1_crg_hss1ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_hss1_pll_test :  1;
        unsigned int sel_clk_dsi_pll_test  :  1;
        unsigned int sel_clk_dp_pll_test   :  2;
        unsigned int reserved_0            : 12;
        unsigned int _bm_                  : 16;
    } reg;
} hss1_crg_hss1ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int req_clk_usb_bus_early_bypass      :  1;
        unsigned int req_clk_usb_combophy_fw_bypass    :  1;
        unsigned int req_clk_usb_ref_alt_bypass        :  1;
        unsigned int req_clk_usb_eusb_ref_bypass       :  1;
        unsigned int req_clk_usb_controller_ref_bypass :  1;
        unsigned int reserved_0                        : 27;
    } reg;
} hss1_crg_hss1ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usb_idle_state             :  1;
        unsigned int ufs_hibernate_state        :  1;
        unsigned int dptx_idle                  :  1;
        unsigned int idle_flag_perfstat_usb     :  1;
        unsigned int idle_flag_perfstat_ufs     :  1;
        unsigned int req_clk_usb_bus_early      :  1;
        unsigned int req_clk_usb_combophy_fw    :  1;
        unsigned int req_clk_usb_ref_alt        :  1;
        unsigned int req_clk_usb_eusb_ref       :  1;
        unsigned int req_clk_usb_controller_ref :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} hss1_crg_hss1stat0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_usb_tpc_bypass           :  1;
        unsigned int clkrst_flag_ufs_tpc_bypass           :  1;
        unsigned int clkrst_flag_ufs_subsys_bypass        :  1;
        unsigned int clkrst_flag_hss1_sctrl_bypass        :  1;
        unsigned int clkrst_flag_dp_messagebus_bypass     :  1;
        unsigned int clkrst_flag_dp_sctrl_bypass          :  1;
        unsigned int clkrst_flag_dp_trng_bypass           :  1;
        unsigned int clkrst_flag_dp_esm_hdcp22_bypass     :  1;
        unsigned int clkrst_flag_dw_dpc_bypass            :  1;
        unsigned int clkrst_flag_usb_eusb_apb_bypass      :  1;
        unsigned int clkrst_flag_usb_combophy_sram_bypass :  1;
        unsigned int clkrst_flag_usb_combophy_tca_bypass  :  1;
        unsigned int clkrst_flag_usb_combophy_apb1_bypass :  1;
        unsigned int clkrst_flag_usb_combophy_apb0_bypass :  1;
        unsigned int clkrst_flag_usb_sctrl_apb_bypass     :  1;
        unsigned int reserved_0                           : 17;
    } reg;
} hss1_crg_hss1ctrl3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usb_idle_state_cfg_bypass                            :  1;
        unsigned int ufs_hibernate_state_cfg_bypass                       :  1;
        unsigned int dptx_idle_cfg_bypass                                 :  1;
        unsigned int idle_flag_perfstat_usb_cfg_bypass                    :  1;
        unsigned int idle_flag_perfstat_ufs_cfg_bypass                    :  1;
        unsigned int sys0_hss1_cfg_nsp_32_tgt_no_pending_trans_cfg_bypass :  1;
        unsigned int hss1_noc_port_no_pending_trans_cfg_bypass            : 17;
        unsigned int reserved_0                                           :  9;
    } reg;
} hss1_crg_autofsctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_hss1_noc_cfg     : 10;
        unsigned int debounce_out_hss1_noc_cfg    : 10;
        unsigned int debounce_bypass_hss1_noc_cfg :  1;
        unsigned int div_auto_clk_hss1_noc_cfg    :  6;
        unsigned int reserved_0                   :  4;
        unsigned int autofs_en_hss1_noc_cfg       :  1;
    } reg;
} hss1_crg_autofsctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_hss1_noc_cfg : 16;
        unsigned int _bm_                       : 16;
    } reg;
} hss1_crg_autofsctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_lock_state_dp_pll0  :  1;
        unsigned int pll_lock_dp_pll0        :  1;
        unsigned int pll_lock_state_dp_pll1  :  1;
        unsigned int pll_lock_dp_pll1        :  1;
        unsigned int pll_lock_state_dp_pll2  :  1;
        unsigned int pll_lock_dp_pll2        :  1;
        unsigned int pll_lock_state_dp_pll3  :  1;
        unsigned int pll_lock_dp_pll3        :  1;
        unsigned int pll_lock_state_dsi_pll0 :  1;
        unsigned int pll_lock_dsi_pll0       :  1;
        unsigned int pll_lock_state_dsi_pll1 :  1;
        unsigned int pll_lock_dsi_pll1       :  1;
        unsigned int reserved_0              : 20;
    } reg;
} hss1_crg_pll_lock_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dsi_pll1 :  1;
        unsigned int intr_mask_pll_unlock_dsi_pll1  :  1;
        unsigned int intr_mask_pll_ini_err_dsi_pll1 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_mask_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dsi_pll0 :  1;
        unsigned int intr_mask_pll_unlock_dsi_pll0  :  1;
        unsigned int intr_mask_pll_ini_err_dsi_pll0 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_mask_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll3 :  1;
        unsigned int intr_mask_pll_unlock_dp_pll3  :  1;
        unsigned int intr_mask_pll_ini_err_dp_pll3 :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} hss1_crg_intr_mask_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll2 :  1;
        unsigned int intr_mask_pll_unlock_dp_pll2  :  1;
        unsigned int intr_mask_pll_ini_err_dp_pll2 :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} hss1_crg_intr_mask_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll1 :  1;
        unsigned int intr_mask_pll_unlock_dp_pll1  :  1;
        unsigned int intr_mask_pll_ini_err_dp_pll1 :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} hss1_crg_intr_mask_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll0 :  1;
        unsigned int intr_mask_pll_unlock_dp_pll0  :  1;
        unsigned int intr_mask_pll_ini_err_dp_pll0 :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} hss1_crg_intr_mask_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dsi_pll1 :  1;
        unsigned int intr_clear_pll_unlock_dsi_pll1  :  1;
        unsigned int intr_clear_pll_ini_err_dsi_pll1 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_clear_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dsi_pll0 :  1;
        unsigned int intr_clear_pll_unlock_dsi_pll0  :  1;
        unsigned int intr_clear_pll_ini_err_dsi_pll0 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_clear_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll3 :  1;
        unsigned int intr_clear_pll_unlock_dp_pll3  :  1;
        unsigned int intr_clear_pll_ini_err_dp_pll3 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_clear_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll2 :  1;
        unsigned int intr_clear_pll_unlock_dp_pll2  :  1;
        unsigned int intr_clear_pll_ini_err_dp_pll2 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_clear_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll1 :  1;
        unsigned int intr_clear_pll_unlock_dp_pll1  :  1;
        unsigned int intr_clear_pll_ini_err_dp_pll1 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_clear_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll0 :  1;
        unsigned int intr_clear_pll_unlock_dp_pll0  :  1;
        unsigned int intr_clear_pll_ini_err_dp_pll0 :  1;
        unsigned int reserved_0                     : 29;
    } reg;
} hss1_crg_intr_clear_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dsi_pll1 :  1;
        unsigned int intr_pll_unlock_status_dsi_pll1  :  1;
        unsigned int intr_pll_ini_err_status_dsi_pll1 :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} hss1_crg_intr_status_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dsi_pll0 :  1;
        unsigned int intr_pll_unlock_status_dsi_pll0  :  1;
        unsigned int intr_pll_ini_err_status_dsi_pll0 :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} hss1_crg_intr_status_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll3 :  1;
        unsigned int intr_pll_unlock_status_dp_pll3  :  1;
        unsigned int intr_pll_ini_err_status_dp_pll3 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_status_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll2 :  1;
        unsigned int intr_pll_unlock_status_dp_pll2  :  1;
        unsigned int intr_pll_ini_err_status_dp_pll2 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_status_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll1 :  1;
        unsigned int intr_pll_unlock_status_dp_pll1  :  1;
        unsigned int intr_pll_ini_err_status_dp_pll1 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_status_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll0 :  1;
        unsigned int intr_pll_unlock_status_dp_pll0  :  1;
        unsigned int intr_pll_ini_err_status_dp_pll0 :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} hss1_crg_intr_status_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dsi_pll1 :  1;
        unsigned int intr_pll_unlock_status_msk_dsi_pll1  :  1;
        unsigned int intr_pll_ini_err_status_msk_dsi_pll1 :  1;
        unsigned int reserved_0                           : 29;
    } reg;
} hss1_crg_intr_status_mask_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dsi_pll0 :  1;
        unsigned int intr_pll_unlock_status_msk_dsi_pll0  :  1;
        unsigned int intr_pll_ini_err_status_msk_dsi_pll0 :  1;
        unsigned int reserved_0                           : 29;
    } reg;
} hss1_crg_intr_status_mask_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll3 :  1;
        unsigned int intr_pll_unlock_status_msk_dp_pll3  :  1;
        unsigned int intr_pll_ini_err_status_msk_dp_pll3 :  1;
        unsigned int reserved_0                          : 29;
    } reg;
} hss1_crg_intr_status_mask_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll2 :  1;
        unsigned int intr_pll_unlock_status_msk_dp_pll2  :  1;
        unsigned int intr_pll_ini_err_status_msk_dp_pll2 :  1;
        unsigned int reserved_0                          : 29;
    } reg;
} hss1_crg_intr_status_mask_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll1 :  1;
        unsigned int intr_pll_unlock_status_msk_dp_pll1  :  1;
        unsigned int intr_pll_ini_err_status_msk_dp_pll1 :  1;
        unsigned int reserved_0                          : 29;
    } reg;
} hss1_crg_intr_status_mask_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll0 :  1;
        unsigned int intr_pll_unlock_status_msk_dp_pll0  :  1;
        unsigned int intr_pll_ini_err_status_msk_dp_pll0 :  1;
        unsigned int reserved_0                          : 29;
    } reg;
} hss1_crg_intr_status_mask_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll0 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_en_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll1 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_en_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll2 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_en_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll3 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_en_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dsi_pll0 :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} hss1_crg_pll_vote_en_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dsi_pll1 :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} hss1_crg_pll_vote_en_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1;
        unsigned int gt_pclk_dptx_trng_apb3     :  1;
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1;
        unsigned int gt_aclk_dptx_esm           :  1;
        unsigned int gt_clk_dp_pll0_logic       :  1;
        unsigned int gt_clk_dp_pll1_logic       :  1;
        unsigned int gt_clk_dp_pll2_logic       :  1;
        unsigned int gt_clk_dp_pll3_logic       :  1;
        unsigned int gt_clk_dsi_pll0_logic      :  1;
        unsigned int gt_clk_dsi_pll1_logic      :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} hss1_crg_clkgt2_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1;
        unsigned int gt_pclk_dptx_trng_apb3     :  1;
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1;
        unsigned int gt_aclk_dptx_esm           :  1;
        unsigned int gt_clk_dp_pll0_logic       :  1;
        unsigned int gt_clk_dp_pll1_logic       :  1;
        unsigned int gt_clk_dp_pll2_logic       :  1;
        unsigned int gt_clk_dp_pll3_logic       :  1;
        unsigned int gt_clk_dsi_pll0_logic      :  1;
        unsigned int gt_clk_dsi_pll1_logic      :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} hss1_crg_clkgt2_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1;
        unsigned int gt_pclk_dptx_trng_apb3     :  1;
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1;
        unsigned int gt_aclk_dptx_esm           :  1;
        unsigned int gt_clk_dp_pll0_logic       :  1;
        unsigned int gt_clk_dp_pll1_logic       :  1;
        unsigned int gt_clk_dp_pll2_logic       :  1;
        unsigned int gt_clk_dp_pll3_logic       :  1;
        unsigned int gt_clk_dsi_pll0_logic      :  1;
        unsigned int gt_clk_dsi_pll1_logic      :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} hss1_crg_clkgt2_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_dptx_esm_apb2      :  1;
        unsigned int st_pclk_dptx_trng_apb3     :  1;
        unsigned int st_pclk_dptx_trng_abrg_slv :  1;
        unsigned int st_aclk_dptx_esm           :  1;
        unsigned int st_clk_dp_pll0_logic       :  1;
        unsigned int st_clk_dp_pll1_logic       :  1;
        unsigned int st_clk_dp_pll2_logic       :  1;
        unsigned int st_clk_dp_pll3_logic       :  1;
        unsigned int st_clk_dsi_pll0_logic      :  1;
        unsigned int st_clk_dsi_pll1_logic      :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} hss1_crg_clkst2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1;
        unsigned int ip_rst_dp_pll1_logic_n  :  1;
        unsigned int ip_rst_dp_pll2_logic_n  :  1;
        unsigned int ip_rst_dp_pll3_logic_n  :  1;
        unsigned int ip_rst_dsi_pll0_logic_n :  1;
        unsigned int ip_rst_dsi_pll1_logic_n :  1;
        unsigned int reserved_0              : 26;
    } reg;
} hss1_crg_rst1_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1;
        unsigned int ip_rst_dp_pll1_logic_n  :  1;
        unsigned int ip_rst_dp_pll2_logic_n  :  1;
        unsigned int ip_rst_dp_pll3_logic_n  :  1;
        unsigned int ip_rst_dsi_pll0_logic_n :  1;
        unsigned int ip_rst_dsi_pll1_logic_n :  1;
        unsigned int reserved_0              : 26;
    } reg;
} hss1_crg_rst1_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1;
        unsigned int ip_rst_dp_pll1_logic_n  :  1;
        unsigned int ip_rst_dp_pll2_logic_n  :  1;
        unsigned int ip_rst_dp_pll3_logic_n  :  1;
        unsigned int ip_rst_dsi_pll0_logic_n :  1;
        unsigned int ip_rst_dsi_pll1_logic_n :  1;
        unsigned int reserved_0              : 26;
    } reg;
} hss1_crg_rst1_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_dptx_esm   :  6;
        unsigned int sc_gt_aclk_dptx_esm :  1;
        unsigned int reserved_0          :  9;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_clkdiv3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll0      :  1;
        unsigned int pll_lock_timeout_dp_pll0    :  7;
        unsigned int pll_retry_times_cfg_dp_pll0 :  3;
        unsigned int pll_fsm_en_dp_pll0          :  1;
        unsigned int pll_cfg_rsv0_dp_pll0        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll0    :  1;
        unsigned int pll_press_test_times_dp_pll0 : 24;
        unsigned int pll_cfg_rsv1_dp_pll0         :  7;
    } reg;
} hss1_crg_pll_press_test_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll0   : 24;
        unsigned int press_test_end_dp_pll0 :  1;
        unsigned int reserved_0             :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll0  :  8;
        unsigned int pll_sft_vote_mask_dp_pll0 :  8;
        unsigned int pll_cfg_rsv2_dp_pll0      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll0 :  8;
        unsigned int reserved_0              :  8;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll0 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_gt_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll0        :  1;
        unsigned int pll_bypass_dp_pll0    :  1;
        unsigned int pll_refdiv_dp_pll0    :  6;
        unsigned int pll_fbdiv_dp_pll0     : 10;
        unsigned int pll_postdiv_dp_pll0   :  3;
        unsigned int pll_cfg_valid_dp_pll0 :  1;
        unsigned int pll_gt_dp_pll0        :  1;
        unsigned int pll_cfg_rsv3_dp_pll0  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll0     : 24;
        unsigned int pll_dsmen_dp_pll0    :  1;
        unsigned int pll_dacen_dp_pll0    :  1;
        unsigned int pll_cfg_rsv4_dp_pll0 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll0  :  1;
        unsigned int pll_offsetcalcnt_dp_pll0  :  3;
        unsigned int pll_offsetcalen_dp_pll0   :  1;
        unsigned int pll_offsetcalin_dp_pll0   : 12;
        unsigned int pll_offsetfastcal_dp_pll0 :  1;
        unsigned int pll_cfg_rsv5_dp_pll0      : 14;
    } reg;
} hss1_crg_pll_debug_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll0        :  1;
        unsigned int offsetcalout_dp_pll0        : 12;
        unsigned int offsetcallock_dp_pll0       :  1;
        unsigned int pll_fsm_cur_state_dp_pll0   :  4;
        unsigned int pll_retry_times_cnt_dp_pll0 :  3;
        unsigned int st_clk_pll_dp_pll0          :  1;
        unsigned int reserved_0                  : 10;
    } reg;
} hss1_crg_pll_debug_state_dp_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll1      :  1;
        unsigned int pll_lock_timeout_dp_pll1    :  7;
        unsigned int pll_retry_times_cfg_dp_pll1 :  3;
        unsigned int pll_fsm_en_dp_pll1          :  1;
        unsigned int pll_cfg_rsv0_dp_pll1        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll1    :  1;
        unsigned int pll_press_test_times_dp_pll1 : 24;
        unsigned int pll_cfg_rsv1_dp_pll1         :  7;
    } reg;
} hss1_crg_pll_press_test_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll1   : 24;
        unsigned int press_test_end_dp_pll1 :  1;
        unsigned int reserved_0             :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll1  :  8;
        unsigned int pll_sft_vote_mask_dp_pll1 :  8;
        unsigned int pll_cfg_rsv2_dp_pll1      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll1 :  8;
        unsigned int reserved_0              :  8;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll1 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_gt_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll1        :  1;
        unsigned int pll_bypass_dp_pll1    :  1;
        unsigned int pll_refdiv_dp_pll1    :  6;
        unsigned int pll_fbdiv_dp_pll1     : 10;
        unsigned int pll_postdiv_dp_pll1   :  3;
        unsigned int pll_cfg_valid_dp_pll1 :  1;
        unsigned int pll_gt_dp_pll1        :  1;
        unsigned int pll_cfg_rsv3_dp_pll1  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll1     : 24;
        unsigned int pll_dsmen_dp_pll1    :  1;
        unsigned int pll_dacen_dp_pll1    :  1;
        unsigned int pll_cfg_rsv4_dp_pll1 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll1  :  1;
        unsigned int pll_offsetcalcnt_dp_pll1  :  3;
        unsigned int pll_offsetcalen_dp_pll1   :  1;
        unsigned int pll_offsetcalin_dp_pll1   : 12;
        unsigned int pll_offsetfastcal_dp_pll1 :  1;
        unsigned int pll_cfg_rsv5_dp_pll1      : 14;
    } reg;
} hss1_crg_pll_debug_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll1        :  1;
        unsigned int offsetcalout_dp_pll1        : 12;
        unsigned int offsetcallock_dp_pll1       :  1;
        unsigned int pll_fsm_cur_state_dp_pll1   :  4;
        unsigned int pll_retry_times_cnt_dp_pll1 :  3;
        unsigned int st_clk_pll_dp_pll1          :  1;
        unsigned int reserved_0                  : 10;
    } reg;
} hss1_crg_pll_debug_state_dp_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll2      :  1;
        unsigned int pll_lock_timeout_dp_pll2    :  7;
        unsigned int pll_retry_times_cfg_dp_pll2 :  3;
        unsigned int pll_fsm_en_dp_pll2          :  1;
        unsigned int pll_cfg_rsv0_dp_pll2        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll2    :  1;
        unsigned int pll_press_test_times_dp_pll2 : 24;
        unsigned int pll_cfg_rsv1_dp_pll2         :  7;
    } reg;
} hss1_crg_pll_press_test_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll2   : 24;
        unsigned int press_test_end_dp_pll2 :  1;
        unsigned int reserved_0             :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll2  :  8;
        unsigned int pll_sft_vote_mask_dp_pll2 :  8;
        unsigned int pll_cfg_rsv2_dp_pll2      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll2 :  8;
        unsigned int reserved_0              :  8;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll2 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_gt_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll2        :  1;
        unsigned int pll_bypass_dp_pll2    :  1;
        unsigned int pll_refdiv_dp_pll2    :  6;
        unsigned int pll_fbdiv_dp_pll2     : 10;
        unsigned int pll_postdiv_dp_pll2   :  3;
        unsigned int pll_cfg_valid_dp_pll2 :  1;
        unsigned int pll_gt_dp_pll2        :  1;
        unsigned int pll_cfg_rsv3_dp_pll2  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll2     : 24;
        unsigned int pll_dsmen_dp_pll2    :  1;
        unsigned int pll_dacen_dp_pll2    :  1;
        unsigned int pll_cfg_rsv4_dp_pll2 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll2  :  1;
        unsigned int pll_offsetcalcnt_dp_pll2  :  3;
        unsigned int pll_offsetcalen_dp_pll2   :  1;
        unsigned int pll_offsetcalin_dp_pll2   : 12;
        unsigned int pll_offsetfastcal_dp_pll2 :  1;
        unsigned int pll_cfg_rsv5_dp_pll2      : 14;
    } reg;
} hss1_crg_pll_debug_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll2        :  1;
        unsigned int offsetcalout_dp_pll2        : 12;
        unsigned int offsetcallock_dp_pll2       :  1;
        unsigned int pll_fsm_cur_state_dp_pll2   :  4;
        unsigned int pll_retry_times_cnt_dp_pll2 :  3;
        unsigned int st_clk_pll_dp_pll2          :  1;
        unsigned int reserved_0                  : 10;
    } reg;
} hss1_crg_pll_debug_state_dp_pll2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll3      :  1;
        unsigned int pll_lock_timeout_dp_pll3    :  7;
        unsigned int pll_retry_times_cfg_dp_pll3 :  3;
        unsigned int pll_fsm_en_dp_pll3          :  1;
        unsigned int pll_cfg_rsv0_dp_pll3        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll3    :  1;
        unsigned int pll_press_test_times_dp_pll3 : 24;
        unsigned int pll_cfg_rsv1_dp_pll3         :  7;
    } reg;
} hss1_crg_pll_press_test_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll3   : 24;
        unsigned int press_test_end_dp_pll3 :  1;
        unsigned int reserved_0             :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll3  :  8;
        unsigned int pll_sft_vote_mask_dp_pll3 :  8;
        unsigned int pll_cfg_rsv2_dp_pll3      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll3 :  8;
        unsigned int reserved_0              :  8;
        unsigned int _bm_                    : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll3 :  8;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} hss1_crg_pll_vote_gt_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll3        :  1;
        unsigned int pll_bypass_dp_pll3    :  1;
        unsigned int pll_refdiv_dp_pll3    :  6;
        unsigned int pll_fbdiv_dp_pll3     : 10;
        unsigned int pll_postdiv_dp_pll3   :  3;
        unsigned int pll_cfg_valid_dp_pll3 :  1;
        unsigned int pll_gt_dp_pll3        :  1;
        unsigned int pll_cfg_rsv3_dp_pll3  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll3     : 24;
        unsigned int pll_dsmen_dp_pll3    :  1;
        unsigned int pll_dacen_dp_pll3    :  1;
        unsigned int pll_cfg_rsv4_dp_pll3 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll3  :  1;
        unsigned int pll_offsetcalcnt_dp_pll3  :  3;
        unsigned int pll_offsetcalen_dp_pll3   :  1;
        unsigned int pll_offsetcalin_dp_pll3   : 12;
        unsigned int pll_offsetfastcal_dp_pll3 :  1;
        unsigned int pll_cfg_rsv5_dp_pll3      : 14;
    } reg;
} hss1_crg_pll_debug_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll3        :  1;
        unsigned int offsetcalout_dp_pll3        : 12;
        unsigned int offsetcallock_dp_pll3       :  1;
        unsigned int pll_fsm_cur_state_dp_pll3   :  4;
        unsigned int pll_retry_times_cnt_dp_pll3 :  3;
        unsigned int st_clk_pll_dp_pll3          :  1;
        unsigned int reserved_0                  : 10;
    } reg;
} hss1_crg_pll_debug_state_dp_pll3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dsi_pll0      :  1;
        unsigned int pll_lock_timeout_dsi_pll0    :  7;
        unsigned int pll_retry_times_cfg_dsi_pll0 :  3;
        unsigned int pll_fsm_en_dsi_pll0          :  1;
        unsigned int pll_cfg_rsv0_dsi_pll0        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dsi_pll0    :  1;
        unsigned int pll_press_test_times_dsi_pll0 : 24;
        unsigned int pll_cfg_rsv1_dsi_pll0         :  7;
    } reg;
} hss1_crg_pll_press_test_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dsi_pll0   : 24;
        unsigned int press_test_end_dsi_pll0 :  1;
        unsigned int reserved_0              :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dsi_pll0  :  8;
        unsigned int pll_sft_vote_mask_dsi_pll0 :  8;
        unsigned int pll_cfg_rsv2_dsi_pll0      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dsi_pll0 :  8;
        unsigned int reserved_0               :  8;
        unsigned int _bm_                     : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dsi_pll0 :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} hss1_crg_pll_vote_gt_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dsi_pll0        :  1;
        unsigned int pll_bypass_dsi_pll0    :  1;
        unsigned int pll_refdiv_dsi_pll0    :  6;
        unsigned int pll_fbdiv_dsi_pll0     : 10;
        unsigned int pll_postdiv_dsi_pll0   :  3;
        unsigned int pll_cfg_valid_dsi_pll0 :  1;
        unsigned int pll_gt_dsi_pll0        :  1;
        unsigned int pll_cfg_rsv3_dsi_pll0  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dsi_pll0     : 24;
        unsigned int pll_dsmen_dsi_pll0    :  1;
        unsigned int pll_dacen_dsi_pll0    :  1;
        unsigned int pll_cfg_rsv4_dsi_pll0 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dsi_pll0  :  1;
        unsigned int pll_offsetcalcnt_dsi_pll0  :  3;
        unsigned int pll_offsetcalen_dsi_pll0   :  1;
        unsigned int pll_offsetcalin_dsi_pll0   : 12;
        unsigned int pll_offsetfastcal_dsi_pll0 :  1;
        unsigned int pll_cfg_rsv5_dsi_pll0      : 14;
    } reg;
} hss1_crg_pll_debug_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dsi_pll0        :  1;
        unsigned int offsetcalout_dsi_pll0        : 12;
        unsigned int offsetcallock_dsi_pll0       :  1;
        unsigned int pll_fsm_cur_state_dsi_pll0   :  4;
        unsigned int pll_retry_times_cnt_dsi_pll0 :  3;
        unsigned int st_clk_pll_dsi_pll0          :  1;
        unsigned int reserved_0                   : 10;
    } reg;
} hss1_crg_pll_debug_state_dsi_pll0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dsi_pll1      :  1;
        unsigned int pll_lock_timeout_dsi_pll1    :  7;
        unsigned int pll_retry_times_cfg_dsi_pll1 :  3;
        unsigned int pll_fsm_en_dsi_pll1          :  1;
        unsigned int pll_cfg_rsv0_dsi_pll1        : 20;
    } reg;
} hss1_crg_pll_vote_cfg_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dsi_pll1    :  1;
        unsigned int pll_press_test_times_dsi_pll1 : 24;
        unsigned int pll_cfg_rsv1_dsi_pll1         :  7;
    } reg;
} hss1_crg_pll_press_test_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dsi_pll1   : 24;
        unsigned int press_test_end_dsi_pll1 :  1;
        unsigned int reserved_0              :  7;
    } reg;
} hss1_crg_pll_err_boot_cnt_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dsi_pll1  :  8;
        unsigned int pll_sft_vote_mask_dsi_pll1 :  8;
        unsigned int pll_cfg_rsv2_dsi_pll1      : 16;
    } reg;
} hss1_crg_pll_vote_mask_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dsi_pll1 :  8;
        unsigned int reserved_0               :  8;
        unsigned int _bm_                     : 16;
    } reg;
} hss1_crg_pll_vote_bypass_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dsi_pll1 :  8;
        unsigned int reserved_0           :  8;
        unsigned int _bm_                 : 16;
    } reg;
} hss1_crg_pll_vote_gt_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dsi_pll1        :  1;
        unsigned int pll_bypass_dsi_pll1    :  1;
        unsigned int pll_refdiv_dsi_pll1    :  6;
        unsigned int pll_fbdiv_dsi_pll1     : 10;
        unsigned int pll_postdiv_dsi_pll1   :  3;
        unsigned int pll_cfg_valid_dsi_pll1 :  1;
        unsigned int pll_gt_dsi_pll1        :  1;
        unsigned int pll_cfg_rsv3_dsi_pll1  :  9;
    } reg;
} hss1_crg_pll_ctrl0_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dsi_pll1     : 24;
        unsigned int pll_dsmen_dsi_pll1    :  1;
        unsigned int pll_dacen_dsi_pll1    :  1;
        unsigned int pll_cfg_rsv4_dsi_pll1 :  6;
    } reg;
} hss1_crg_pll_ctrl1_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dsi_pll1  :  1;
        unsigned int pll_offsetcalcnt_dsi_pll1  :  3;
        unsigned int pll_offsetcalen_dsi_pll1   :  1;
        unsigned int pll_offsetcalin_dsi_pll1   : 12;
        unsigned int pll_offsetfastcal_dsi_pll1 :  1;
        unsigned int pll_cfg_rsv5_dsi_pll1      : 14;
    } reg;
} hss1_crg_pll_debug_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dsi_pll1        :  1;
        unsigned int offsetcalout_dsi_pll1        : 12;
        unsigned int offsetcallock_dsi_pll1       :  1;
        unsigned int pll_fsm_cur_state_dsi_pll1   :  4;
        unsigned int pll_retry_times_cnt_dsi_pll1 :  3;
        unsigned int st_clk_pll_dsi_pll1          :  1;
        unsigned int reserved_0                   : 10;
    } reg;
} hss1_crg_pll_debug_state_dsi_pll1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_crg_version : 32;
    } reg;
} hss1_crg_version_t;

#endif
