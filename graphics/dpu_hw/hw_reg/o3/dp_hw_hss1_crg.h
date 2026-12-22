/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for hss1_crg
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 16KiB
 * GenerateDate : 2024-12-17 16:21:37
 * author/date  : 2024.7.24/wenhongtao
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __HSS1_CRG_REGIF_H__
#define __HSS1_CRG_REGIF_H__

#define HSS1_CRG_CLKGT0_SET                        0x0000
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_UFS_SHIFT                                  1 /* gt_clk_hss1_noc_ufs, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_USB_SHIFT                                  2 /* gt_clk_hss1_noc_usb, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_HSS1_NOC_ESM_SHIFT                                  3 /* gt_clk_hss1_noc_esm, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_CORE_SHIFT                                      4 /* gt_clk_ufs_core, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_APB_SHIFT                                      5 /* gt_pclk_ufs_apb, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_UFS_MPHY_CFG_SHIFT                                  6 /* gt_clk_ufs_mphy_cfg, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_UFS_PERF_STAT_SHIFT                                7 /* gt_pclk_ufs_perf_stat, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_HSS1_SCTRL_SHIFT                                   8 /* gt_pclk_hss1_sctrl, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                            9 /* gt_pclk_usb_combophy_sram, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                            10 /* gt_pclk_usb_combophy_apb0, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                            11 /* gt_pclk_usb_combophy_apb1, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                             12 /* gt_pclk_usb_combophy_tca, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_EUSB_ABRG_SLV_SHIFT                                13 /* gt_pclk_eusb_abrg_slv, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                         14 /* gt_pclk_usb_subsys_sctrl_apb, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_EUSB_APB_SHIFT                                 15 /* gt_pclk_usb_eusb_apb, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_BUS_EARLY_SHIFT                                 16 /* gt_clk_usb_bus_early, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_COMBOPHY_FW_SHIFT                               17 /* gt_clk_usb_combophy_fw, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_REF_ALT_SHIFT                                   18 /* gt_clk_usb_ref_alt, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_EUSB_REF_SHIFT                                  19 /* gt_clk_usb_eusb_ref, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_USB_CONTROLLER_REF_SHIFT                            20 /* gt_clk_usb_controller_ref, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_PERF_STAT_SHIFT                                21 /* gt_pclk_usb_perf_stat, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_USBCTRL_TPC_SHIFT                                  22 /* gt_pclk_usbctrl_tpc, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                         23 /* gt_pclk_dptx_controller_apb0, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                              24 /* gt_pclk_dptx_sctrl_apb1, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                              25 /* gt_pclk_dptx_messagebus, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      26 /* gt_clk_dptx_controller_aux16mhz, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_SET_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                             27 /* gt_clk_dptx_esm_aux16mhz, W1S, 1 bit */
#define HSS1_CRG_CLKGT0_CLR                        0x0004
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_UFS_SHIFT                                  1 /* gt_clk_hss1_noc_ufs, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_USB_SHIFT                                  2 /* gt_clk_hss1_noc_usb, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_HSS1_NOC_ESM_SHIFT                                  3 /* gt_clk_hss1_noc_esm, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_UFS_CORE_SHIFT                                      4 /* gt_clk_ufs_core, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_UFS_APB_SHIFT                                      5 /* gt_pclk_ufs_apb, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_UFS_MPHY_CFG_SHIFT                                  6 /* gt_clk_ufs_mphy_cfg, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_UFS_PERF_STAT_SHIFT                                7 /* gt_pclk_ufs_perf_stat, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_HSS1_SCTRL_SHIFT                                   8 /* gt_pclk_hss1_sctrl, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                            9 /* gt_pclk_usb_combophy_sram, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                            10 /* gt_pclk_usb_combophy_apb0, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                            11 /* gt_pclk_usb_combophy_apb1, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                             12 /* gt_pclk_usb_combophy_tca, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_EUSB_ABRG_SLV_SHIFT                                13 /* gt_pclk_eusb_abrg_slv, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                         14 /* gt_pclk_usb_subsys_sctrl_apb, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_EUSB_APB_SHIFT                                 15 /* gt_pclk_usb_eusb_apb, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_BUS_EARLY_SHIFT                                 16 /* gt_clk_usb_bus_early, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_COMBOPHY_FW_SHIFT                               17 /* gt_clk_usb_combophy_fw, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_REF_ALT_SHIFT                                   18 /* gt_clk_usb_ref_alt, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_EUSB_REF_SHIFT                                  19 /* gt_clk_usb_eusb_ref, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_USB_CONTROLLER_REF_SHIFT                            20 /* gt_clk_usb_controller_ref, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_PERF_STAT_SHIFT                                21 /* gt_pclk_usb_perf_stat, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_USBCTRL_TPC_SHIFT                                  22 /* gt_pclk_usbctrl_tpc, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                         23 /* gt_pclk_dptx_controller_apb0, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                              24 /* gt_pclk_dptx_sctrl_apb1, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                              25 /* gt_pclk_dptx_messagebus, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      26 /* gt_clk_dptx_controller_aux16mhz, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_CLR_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                             27 /* gt_clk_dptx_esm_aux16mhz, W1C, 1 bit */
#define HSS1_CRG_CLKGT0_READ                       0x0008
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_SHIFT                                 1
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_MASK                                  0x00000002 /* gt_clk_hss1_noc_ufs, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_USB_SHIFT                                 2
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_USB_MASK                                  0x00000004 /* gt_clk_hss1_noc_usb, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_ESM_SHIFT                                 3
#define HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_ESM_MASK                                  0x00000008 /* gt_clk_hss1_noc_esm, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_SHIFT                                     4
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_MASK                                      0x00000010 /* gt_clk_ufs_core, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_SHIFT                                     5
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_MASK                                      0x00000020 /* gt_pclk_ufs_apb, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_SHIFT                                 6
#define HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_MASK                                  0x00000040 /* gt_clk_ufs_mphy_cfg, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_SHIFT                               7
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_MASK                                0x00000080 /* gt_pclk_ufs_perf_stat, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_SHIFT                                  8
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_MASK                                   0x00000100 /* gt_pclk_hss1_sctrl, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_SRAM_SHIFT                           9
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_SRAM_MASK                            0x00000200 /* gt_pclk_usb_combophy_sram, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB0_SHIFT                           10
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB0_MASK                            0x00000400 /* gt_pclk_usb_combophy_apb0, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB1_SHIFT                           11
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_APB1_MASK                            0x00000800 /* gt_pclk_usb_combophy_apb1, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_TCA_SHIFT                            12
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_COMBOPHY_TCA_MASK                             0x00001000 /* gt_pclk_usb_combophy_tca, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_EUSB_ABRG_SLV_SHIFT                               13
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_EUSB_ABRG_SLV_MASK                                0x00002000 /* gt_pclk_eusb_abrg_slv, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                        14
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_SUBSYS_SCTRL_APB_MASK                         0x00004000 /* gt_pclk_usb_subsys_sctrl_apb, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_EUSB_APB_SHIFT                                15
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_EUSB_APB_MASK                                 0x00008000 /* gt_pclk_usb_eusb_apb, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_BUS_EARLY_SHIFT                                16
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_BUS_EARLY_MASK                                 0x00010000 /* gt_clk_usb_bus_early, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_COMBOPHY_FW_SHIFT                              17
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_COMBOPHY_FW_MASK                               0x00020000 /* gt_clk_usb_combophy_fw, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_REF_ALT_SHIFT                                  18
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_REF_ALT_MASK                                   0x00040000 /* gt_clk_usb_ref_alt, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_EUSB_REF_SHIFT                                 19
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_EUSB_REF_MASK                                  0x00080000 /* gt_clk_usb_eusb_ref, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_CONTROLLER_REF_SHIFT                           20
#define HSS1_CRG_CLKGT0_READ_GT_CLK_USB_CONTROLLER_REF_MASK                            0x00100000 /* gt_clk_usb_controller_ref, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_PERF_STAT_SHIFT                               21
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USB_PERF_STAT_MASK                                0x00200000 /* gt_pclk_usb_perf_stat, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USBCTRL_TPC_SHIFT                                 22
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_USBCTRL_TPC_MASK                                  0x00400000 /* gt_pclk_usbctrl_tpc, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_CONTROLLER_APB0_SHIFT                        23
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_CONTROLLER_APB0_MASK                         0x00800000 /* gt_pclk_dptx_controller_apb0, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_SCTRL_APB1_SHIFT                             24
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_SCTRL_APB1_MASK                              0x01000000 /* gt_pclk_dptx_sctrl_apb1, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_MESSAGEBUS_SHIFT                             25
#define HSS1_CRG_CLKGT0_READ_GT_PCLK_DPTX_MESSAGEBUS_MASK                              0x02000000 /* gt_pclk_dptx_messagebus, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                     26
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                      0x04000000 /* gt_clk_dptx_controller_aux16mhz, RO, 1 bit */
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_ESM_AUX16MHZ_SHIFT                            27
#define HSS1_CRG_CLKGT0_READ_GT_CLK_DPTX_ESM_AUX16MHZ_MASK                             0x08000000 /* gt_clk_dptx_esm_aux16mhz, RO, 1 bit */

#define HSS1_CRG_CLKST0                            0x000c
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_UFS_SHIFT                                      1
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_UFS_MASK                                       0x00000002 /* st_clk_hss1_noc_ufs, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_USB_SHIFT                                      2
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_USB_MASK                                       0x00000004 /* st_clk_hss1_noc_usb, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_ESM_SHIFT                                      3
#define HSS1_CRG_CLKST0_ST_CLK_HSS1_NOC_ESM_MASK                                       0x00000008 /* st_clk_hss1_noc_esm, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_UFS_CORE_SHIFT                                          4
#define HSS1_CRG_CLKST0_ST_CLK_UFS_CORE_MASK                                           0x00000010 /* st_clk_ufs_core, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_APB_SHIFT                                          5
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_APB_MASK                                           0x00000020 /* st_pclk_ufs_apb, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_UFS_MPHY_CFG_SHIFT                                      6
#define HSS1_CRG_CLKST0_ST_CLK_UFS_MPHY_CFG_MASK                                       0x00000040 /* st_clk_ufs_mphy_cfg, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_PERF_STAT_SHIFT                                    7
#define HSS1_CRG_CLKST0_ST_PCLK_UFS_PERF_STAT_MASK                                     0x00000080 /* st_pclk_ufs_perf_stat, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_HSS1_SCTRL_SHIFT                                       8
#define HSS1_CRG_CLKST0_ST_PCLK_HSS1_SCTRL_MASK                                        0x00000100 /* st_pclk_hss1_sctrl, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_SRAM_SHIFT                                9
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_SRAM_MASK                                 0x00000200 /* st_pclk_usb_combophy_sram, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB0_SHIFT                                10
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB0_MASK                                 0x00000400 /* st_pclk_usb_combophy_apb0, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB1_SHIFT                                11
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_APB1_MASK                                 0x00000800 /* st_pclk_usb_combophy_apb1, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_TCA_SHIFT                                 12
#define HSS1_CRG_CLKST0_ST_PCLK_USB_COMBOPHY_TCA_MASK                                  0x00001000 /* st_pclk_usb_combophy_tca, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_EUSB_ABRG_SLV_SHIFT                                    13
#define HSS1_CRG_CLKST0_ST_PCLK_EUSB_ABRG_SLV_MASK                                     0x00002000 /* st_pclk_eusb_abrg_slv, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT                             14
#define HSS1_CRG_CLKST0_ST_PCLK_USB_SUBSYS_SCTRL_APB_MASK                              0x00004000 /* st_pclk_usb_subsys_sctrl_apb, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_EUSB_APB_SHIFT                                     15
#define HSS1_CRG_CLKST0_ST_PCLK_USB_EUSB_APB_MASK                                      0x00008000 /* st_pclk_usb_eusb_apb, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_USB_BUS_EARLY_SHIFT                                     16
#define HSS1_CRG_CLKST0_ST_CLK_USB_BUS_EARLY_MASK                                      0x00010000 /* st_clk_usb_bus_early, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_USB_COMBOPHY_FW_SHIFT                                   17
#define HSS1_CRG_CLKST0_ST_CLK_USB_COMBOPHY_FW_MASK                                    0x00020000 /* st_clk_usb_combophy_fw, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_USB_REF_ALT_SHIFT                                       18
#define HSS1_CRG_CLKST0_ST_CLK_USB_REF_ALT_MASK                                        0x00040000 /* st_clk_usb_ref_alt, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_USB_EUSB_REF_SHIFT                                      19
#define HSS1_CRG_CLKST0_ST_CLK_USB_EUSB_REF_MASK                                       0x00080000 /* st_clk_usb_eusb_ref, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_USB_CONTROLLER_REF_SHIFT                                20
#define HSS1_CRG_CLKST0_ST_CLK_USB_CONTROLLER_REF_MASK                                 0x00100000 /* st_clk_usb_controller_ref, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USB_PERF_STAT_SHIFT                                    21
#define HSS1_CRG_CLKST0_ST_PCLK_USB_PERF_STAT_MASK                                     0x00200000 /* st_pclk_usb_perf_stat, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_USBCTRL_TPC_SHIFT                                      22
#define HSS1_CRG_CLKST0_ST_PCLK_USBCTRL_TPC_MASK                                       0x00400000 /* st_pclk_usbctrl_tpc, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_CONTROLLER_APB0_SHIFT                             23
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_CONTROLLER_APB0_MASK                              0x00800000 /* st_pclk_dptx_controller_apb0, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_SCTRL_APB1_SHIFT                                  24
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_SCTRL_APB1_MASK                                   0x01000000 /* st_pclk_dptx_sctrl_apb1, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_MESSAGEBUS_SHIFT                                  25
#define HSS1_CRG_CLKST0_ST_PCLK_DPTX_MESSAGEBUS_MASK                                   0x02000000 /* st_pclk_dptx_messagebus, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                          26
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                           0x04000000 /* st_clk_dptx_controller_aux16mhz, RO, 1 bit */
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_ESM_AUX16MHZ_SHIFT                                 27
#define HSS1_CRG_CLKST0_ST_CLK_DPTX_ESM_AUX16MHZ_MASK                                  0x08000000 /* st_clk_dptx_esm_aux16mhz, RO, 1 bit */

#define HSS1_CRG_CLKGT1_SET                        0x0010
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              0 /* gt_clk_hss12dpu_dp_ipi0, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              1 /* gt_clk_hss12dpu_dp_ipi1, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              2 /* gt_clk_hss12dpu_dp_ipi2, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              3 /* gt_clk_hss12dpu_dp_ipi3, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             4 /* gt_clk_hss12dpu_dsi_ipi0, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             5 /* gt_clk_hss12dpu_dsi_ipi1, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_REF_CDPHY_SHIFT                                     6 /* gt_clk_ref_cdphy, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_PCLK_UFSCTRL_TPC_SHIFT                                  7 /* gt_pclk_ufsctrl_tpc, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_SET_GT_CLK_UFS_ELA_SHIFT                                       8 /* gt_clk_ufs_ela, W1S, 1 bit */
#define HSS1_CRG_CLKGT1_CLR                        0x0014
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              0 /* gt_clk_hss12dpu_dp_ipi0, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              1 /* gt_clk_hss12dpu_dp_ipi1, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              2 /* gt_clk_hss12dpu_dp_ipi2, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              3 /* gt_clk_hss12dpu_dp_ipi3, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             4 /* gt_clk_hss12dpu_dsi_ipi0, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             5 /* gt_clk_hss12dpu_dsi_ipi1, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_REF_CDPHY_SHIFT                                     6 /* gt_clk_ref_cdphy, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_PCLK_UFSCTRL_TPC_SHIFT                                  7 /* gt_pclk_ufsctrl_tpc, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_CLR_GT_CLK_UFS_ELA_SHIFT                                       8 /* gt_clk_ufs_ela, W1C, 1 bit */
#define HSS1_CRG_CLKGT1_READ                       0x0018
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                             0
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI0_MASK                              0x00000001 /* gt_clk_hss12dpu_dp_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                             1
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI1_MASK                              0x00000002 /* gt_clk_hss12dpu_dp_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                             2
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI2_MASK                              0x00000004 /* gt_clk_hss12dpu_dp_ipi2, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                             3
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DP_IPI3_MASK                              0x00000008 /* gt_clk_hss12dpu_dp_ipi3, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                            4
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI0_MASK                             0x00000010 /* gt_clk_hss12dpu_dsi_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                            5
#define HSS1_CRG_CLKGT1_READ_GT_CLK_HSS12DPU_DSI_IPI1_MASK                             0x00000020 /* gt_clk_hss12dpu_dsi_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_REF_CDPHY_SHIFT                                    6
#define HSS1_CRG_CLKGT1_READ_GT_CLK_REF_CDPHY_MASK                                     0x00000040 /* gt_clk_ref_cdphy, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_SHIFT                                 7
#define HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_MASK                                  0x00000080 /* gt_pclk_ufsctrl_tpc, RO, 1 bit */
#define HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_SHIFT                                      8
#define HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_MASK                                       0x00000100 /* gt_clk_ufs_ela, RO, 1 bit */

#define HSS1_CRG_CLKST1                            0x001c
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI0_SHIFT                                  0
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI0_MASK                                   0x00000001 /* st_clk_hss12dpu_dp_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI1_SHIFT                                  1
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI1_MASK                                   0x00000002 /* st_clk_hss12dpu_dp_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI2_SHIFT                                  2
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI2_MASK                                   0x00000004 /* st_clk_hss12dpu_dp_ipi2, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI3_SHIFT                                  3
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DP_IPI3_MASK                                   0x00000008 /* st_clk_hss12dpu_dp_ipi3, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI0_SHIFT                                 4
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI0_MASK                                  0x00000010 /* st_clk_hss12dpu_dsi_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI1_SHIFT                                 5
#define HSS1_CRG_CLKST1_ST_CLK_HSS12DPU_DSI_IPI1_MASK                                  0x00000020 /* st_clk_hss12dpu_dsi_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_REF_CDPHY_SHIFT                                         6
#define HSS1_CRG_CLKST1_ST_CLK_REF_CDPHY_MASK                                          0x00000040 /* st_clk_ref_cdphy, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_PCLK_UFSCTRL_TPC_SHIFT                                      7
#define HSS1_CRG_CLKST1_ST_PCLK_UFSCTRL_TPC_MASK                                       0x00000080 /* st_pclk_ufsctrl_tpc, RO, 1 bit */
#define HSS1_CRG_CLKST1_ST_CLK_UFS_ELA_SHIFT                                           8
#define HSS1_CRG_CLKST1_ST_CLK_UFS_ELA_MASK                                            0x00000100 /* st_clk_ufs_ela, RO, 1 bit */

#define HSS1_CRG_RST0_SET                          0x0020
#define HSS1_CRG_RST0_SET_IP_RST_HSS1_SCTRL_N_SHIFT                                    0 /* ip_rst_hss1_sctrl_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_RST_USB_GLB_N_SHIFT                                       1 /* ip_rst_usb_glb_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                            2 /* ip_prst_usb_combophy_sram_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                            3 /* ip_prst_usb_combophy_apb0_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                            4 /* ip_prst_usb_combophy_apb1_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                             5 /* ip_prst_usb_combophy_tca_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_EUSB_APB_N_SHIFT                                 6 /* ip_prst_usb_eusb_apb_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                         7 /* ip_prst_usb_subsys_sctrl_apb_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_RST_DPTX_VCC_N_SHIFT                                      8 /* ip_rst_dptx_vcc_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_DPTX_SCTRL_N_SHIFT                                   9 /* ip_prst_dptx_sctrl_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_PRST_DPTX_TRNG_N_SHIFT                                    10 /* ip_prst_dptx_trng_n, W1S, 1 bit */
#define HSS1_CRG_RST0_SET_IP_RST_UFS_ELA_N_SHIFT                                       11 /* ip_rst_ufs_ela_n, W1S, 1 bit */
#define HSS1_CRG_RST0_CLR                          0x0024
#define HSS1_CRG_RST0_CLR_IP_RST_HSS1_SCTRL_N_SHIFT                                    0 /* ip_rst_hss1_sctrl_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_RST_USB_GLB_N_SHIFT                                       1 /* ip_rst_usb_glb_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                            2 /* ip_prst_usb_combophy_sram_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                            3 /* ip_prst_usb_combophy_apb0_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                            4 /* ip_prst_usb_combophy_apb1_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                             5 /* ip_prst_usb_combophy_tca_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_EUSB_APB_N_SHIFT                                 6 /* ip_prst_usb_eusb_apb_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                         7 /* ip_prst_usb_subsys_sctrl_apb_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_RST_DPTX_VCC_N_SHIFT                                      8 /* ip_rst_dptx_vcc_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_DPTX_SCTRL_N_SHIFT                                   9 /* ip_prst_dptx_sctrl_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_PRST_DPTX_TRNG_N_SHIFT                                    10 /* ip_prst_dptx_trng_n, W1C, 1 bit */
#define HSS1_CRG_RST0_CLR_IP_RST_UFS_ELA_N_SHIFT                                       11 /* ip_rst_ufs_ela_n, W1C, 1 bit */
#define HSS1_CRG_RST0_READ                         0x0028
#define HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_SHIFT                                   0
#define HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_MASK                                    0x00000001 /* ip_rst_hss1_sctrl_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_RST_USB_GLB_N_SHIFT                                      1
#define HSS1_CRG_RST0_READ_IP_RST_USB_GLB_N_MASK                                       0x00000002 /* ip_rst_usb_glb_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_SRAM_N_SHIFT                           2
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_SRAM_N_MASK                            0x00000004 /* ip_prst_usb_combophy_sram_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB0_N_SHIFT                           3
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB0_N_MASK                            0x00000008 /* ip_prst_usb_combophy_apb0_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB1_N_SHIFT                           4
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_APB1_N_MASK                            0x00000010 /* ip_prst_usb_combophy_apb1_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_TCA_N_SHIFT                            5
#define HSS1_CRG_RST0_READ_IP_PRST_USB_COMBOPHY_TCA_N_MASK                             0x00000020 /* ip_prst_usb_combophy_tca_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_EUSB_APB_N_SHIFT                                6
#define HSS1_CRG_RST0_READ_IP_PRST_USB_EUSB_APB_N_MASK                                 0x00000040 /* ip_prst_usb_eusb_apb_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT                        7
#define HSS1_CRG_RST0_READ_IP_PRST_USB_SUBSYS_SCTRL_APB_N_MASK                         0x00000080 /* ip_prst_usb_subsys_sctrl_apb_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_RST_DPTX_VCC_N_SHIFT                                     8
#define HSS1_CRG_RST0_READ_IP_RST_DPTX_VCC_N_MASK                                      0x00000100 /* ip_rst_dptx_vcc_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_SCTRL_N_SHIFT                                  9
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_SCTRL_N_MASK                                   0x00000200 /* ip_prst_dptx_sctrl_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_TRNG_N_SHIFT                                   10
#define HSS1_CRG_RST0_READ_IP_PRST_DPTX_TRNG_N_MASK                                    0x00000400 /* ip_prst_dptx_trng_n, RO, 1 bit */
#define HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_SHIFT                                      11
#define HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_MASK                                       0x00000800 /* ip_rst_ufs_ela_n, RO, 1 bit */

#define HSS1_CRG_CLKDIV0                           0x0030
#define HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_SHIFT                                    0
#define HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_MASK                                     0x0000003f /* div_clk_hss1_noc_cfg, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV1                           0x0040
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_SHIFT                                    0
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_MASK                                     0x0000003f /* div_clk_ufs_mphy_cfg, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_SHIFT                                        6
#define HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_MASK                                         0x00000fc0 /* div_clk_ufs_core, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_SHIFT                                  12
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_MASK                                   0x00001000 /* sc_gt_clk_ufs_mphy_cfg, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_SHIFT                                      13
#define HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_MASK                                       0x00002000 /* sc_gt_clk_ufs_core, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV1_SC_GT_PCLK_USB_EUSB_APB_SHIFT                                 14
#define HSS1_CRG_CLKDIV1_SC_GT_PCLK_USB_EUSB_APB_MASK                                  0x00004000 /* sc_gt_pclk_usb_eusb_apb, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV2                           0x0050
#define HSS1_CRG_CLKDIV2_DIV_CLK_USB_BUS_EARLY_SHIFT                                   0
#define HSS1_CRG_CLKDIV2_DIV_CLK_USB_BUS_EARLY_MASK                                    0x0000003f /* div_clk_usb_bus_early, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV2_DIV_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                        6
#define HSS1_CRG_CLKDIV2_DIV_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                         0x00000fc0 /* div_clk_dptx_controller_aux16mhz, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_USB_BUS_EARLY_SHIFT                                 12
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_USB_BUS_EARLY_MASK                                  0x00001000 /* sc_gt_clk_usb_bus_early, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                      13
#define HSS1_CRG_CLKDIV2_SC_GT_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                       0x00002000 /* sc_gt_clk_dptx_controller_aux16mhz, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV4                           0x0070
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_SHIFT                                0
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI0_MASK                                 0x0000003f /* div_clk_hss12dpu_dp_ipi0, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI1_SHIFT                                6
#define HSS1_CRG_CLKDIV4_DIV_CLK_HSS12DPU_DP_IPI1_MASK                                 0x00000fc0 /* div_clk_hss12dpu_dp_ipi1, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_SHIFT                              12
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI0_MASK                               0x00001000 /* sc_gt_clk_hss12dpu_dp_ipi0, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI1_SHIFT                              13
#define HSS1_CRG_CLKDIV4_SC_GT_CLK_HSS12DPU_DP_IPI1_MASK                               0x00002000 /* sc_gt_clk_hss12dpu_dp_ipi1, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV5                           0x0080
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI2_SHIFT                                0
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI2_MASK                                 0x0000003f /* div_clk_hss12dpu_dp_ipi2, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI3_SHIFT                                6
#define HSS1_CRG_CLKDIV5_DIV_CLK_HSS12DPU_DP_IPI3_MASK                                 0x00000fc0 /* div_clk_hss12dpu_dp_ipi3, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI2_SHIFT                              12
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI2_MASK                               0x00001000 /* sc_gt_clk_hss12dpu_dp_ipi2, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI3_SHIFT                              13
#define HSS1_CRG_CLKDIV5_SC_GT_CLK_HSS12DPU_DP_IPI3_MASK                               0x00002000 /* sc_gt_clk_hss12dpu_dp_ipi3, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV6                           0x0090
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI0_SHIFT                               0
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI0_MASK                                0x0000003f /* div_clk_hss12dpu_dsi_ipi0, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI1_SHIFT                               6
#define HSS1_CRG_CLKDIV6_DIV_CLK_HSS12DPU_DSI_IPI1_MASK                                0x00000fc0 /* div_clk_hss12dpu_dsi_ipi1, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI0_SHIFT                             12
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI0_MASK                              0x00001000 /* sc_gt_clk_hss12dpu_dsi_ipi0, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI1_SHIFT                             13
#define HSS1_CRG_CLKDIV6_SC_GT_CLK_HSS12DPU_DSI_IPI1_MASK                              0x00002000 /* sc_gt_clk_hss12dpu_dsi_ipi1, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV7                           0x00a0
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL0_TEST_SHIFT                                    0
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL0_TEST_MASK                                     0x0000003f /* div_clk_dp_pll0_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL1_TEST_SHIFT                                    6
#define HSS1_CRG_CLKDIV7_DIV_CLK_DP_PLL1_TEST_MASK                                     0x00000fc0 /* div_clk_dp_pll1_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL0_TEST_SHIFT                                  12
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL0_TEST_MASK                                   0x00001000 /* sc_gt_clk_dp_pll0_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL1_TEST_SHIFT                                  13
#define HSS1_CRG_CLKDIV7_SC_GT_CLK_DP_PLL1_TEST_MASK                                   0x00002000 /* sc_gt_clk_dp_pll1_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV8                           0x00b0
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL2_TEST_SHIFT                                    0
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL2_TEST_MASK                                     0x0000003f /* div_clk_dp_pll2_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL3_TEST_SHIFT                                    6
#define HSS1_CRG_CLKDIV8_DIV_CLK_DP_PLL3_TEST_MASK                                     0x00000fc0 /* div_clk_dp_pll3_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL2_TEST_SHIFT                                  12
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL2_TEST_MASK                                   0x00001000 /* sc_gt_clk_dp_pll2_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL3_TEST_SHIFT                                  13
#define HSS1_CRG_CLKDIV8_SC_GT_CLK_DP_PLL3_TEST_MASK                                   0x00002000 /* sc_gt_clk_dp_pll3_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV9                           0x00c0
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL0_TEST_SHIFT                                   0
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL0_TEST_MASK                                    0x0000003f /* div_clk_dsi_pll0_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL1_TEST_SHIFT                                   6
#define HSS1_CRG_CLKDIV9_DIV_CLK_DSI_PLL1_TEST_MASK                                    0x00000fc0 /* div_clk_dsi_pll1_test, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL0_TEST_SHIFT                                 12
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL0_TEST_MASK                                  0x00001000 /* sc_gt_clk_dsi_pll0_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL1_TEST_SHIFT                                 13
#define HSS1_CRG_CLKDIV9_SC_GT_CLK_DSI_PLL1_TEST_MASK                                  0x00002000 /* sc_gt_clk_dsi_pll1_test, BMRW, 1 bit */
#define HSS1_CRG_CLKDIV10                          0x00d0
#define HSS1_CRG_CLKDIV10_DIV_CLK_DSI_SYS_SHIFT                                        0
#define HSS1_CRG_CLKDIV10_DIV_CLK_DSI_SYS_MASK                                         0x0000003f /* div_clk_dsi_sys, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV10_SC_GT_CLK_DSI_SYS_SHIFT                                      6
#define HSS1_CRG_CLKDIV10_SC_GT_CLK_DSI_SYS_MASK                                       0x00000040 /* sc_gt_clk_dsi_sys, BMRW, 1 bit */

#define HSS1_CRG_CLKST3                            0x00e0
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_SHIFT                                0
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_MASK                                 0x00000001 /* div_done_clk_hss1_noc_cfg, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_SHIFT                                    2
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_MASK                                     0x00000004 /* div_done_clk_ufs_core, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_SHIFT                                3
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_MASK                                 0x00000008 /* div_done_clk_ufs_mphy_cfg, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_USB_BUS_EARLY_SHIFT                               4
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_USB_BUS_EARLY_MASK                                0x00000010 /* div_done_clk_usb_bus_early, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DPTX_CONTROLLER_AUX16MHZ_SHIFT                    5
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DPTX_CONTROLLER_AUX16MHZ_MASK                     0x00000020 /* div_done_clk_dptx_controller_aux16mhz, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_ACLK_DPTX_ESM_SHIFT                                   6
#define HSS1_CRG_CLKST3_DIV_DONE_ACLK_DPTX_ESM_MASK                                    0x00000040 /* div_done_aclk_dptx_esm, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI0_SHIFT                            7
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI0_MASK                             0x00000080 /* div_done_clk_hss12dpu_dp_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI1_SHIFT                            8
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI1_MASK                             0x00000100 /* div_done_clk_hss12dpu_dp_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI2_SHIFT                            9
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI2_MASK                             0x00000200 /* div_done_clk_hss12dpu_dp_ipi2, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI3_SHIFT                            10
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DP_IPI3_MASK                             0x00000400 /* div_done_clk_hss12dpu_dp_ipi3, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI0_SHIFT                           11
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI0_MASK                            0x00000800 /* div_done_clk_hss12dpu_dsi_ipi0, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI1_SHIFT                           12
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS12DPU_DSI_IPI1_MASK                            0x00001000 /* div_done_clk_hss12dpu_dsi_ipi1, RO, 1 bit */
#define HSS1_CRG_CLKST3_SC_ST_CLK_UFS_CORE_SHIFT                                       13
#define HSS1_CRG_CLKST3_SC_ST_CLK_UFS_CORE_MASK                                        0x00002000 /* sc_st_clk_ufs_core, RO, 1 bit */
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DSI_SYS_SHIFT                                     14
#define HSS1_CRG_CLKST3_DIV_DONE_CLK_DSI_SYS_MASK                                      0x00004000 /* div_done_clk_dsi_sys, RO, 1 bit */

#define HSS1_CRG_HSS1CTRL0                         0x0100
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI0_SHIFT                             0
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI0_MASK                              0x00000001 /* sel_clk_hss12dpu_dsi_ipi0, BMRW, 1 bit */
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI1_SHIFT                             1
#define HSS1_CRG_HSS1CTRL0_SEL_CLK_HSS12DPU_DSI_IPI1_MASK                              0x00000002 /* sel_clk_hss12dpu_dsi_ipi1, BMRW, 1 bit */
#define HSS1_CRG_HSS1CTRL1                         0x0110
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_HSS1_PLL_TEST_SHIFT                                 0
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_HSS1_PLL_TEST_MASK                                  0x00000001 /* sel_clk_hss1_pll_test, BMRW, 1 bit */
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DSI_PLL_TEST_SHIFT                                  1
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DSI_PLL_TEST_MASK                                   0x00000002 /* sel_clk_dsi_pll_test, BMRW, 1 bit */
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DP_PLL_TEST_SHIFT                                   2
#define HSS1_CRG_HSS1CTRL1_SEL_CLK_DP_PLL_TEST_MASK                                    0x0000000c /* sel_clk_dp_pll_test, BMRW, 2 bit */
#define HSS1_CRG_HSS1CTRL2                         0x0120
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_BUS_EARLY_BYPASS_SHIFT                          0
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_BUS_EARLY_BYPASS_MASK                           0x00000001 /* req_clk_usb_bus_early_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_COMBOPHY_FW_BYPASS_SHIFT                        1
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_COMBOPHY_FW_BYPASS_MASK                         0x00000002 /* req_clk_usb_combophy_fw_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_REF_ALT_BYPASS_SHIFT                            2
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_REF_ALT_BYPASS_MASK                             0x00000004 /* req_clk_usb_ref_alt_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_EUSB_REF_BYPASS_SHIFT                           3
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_EUSB_REF_BYPASS_MASK                            0x00000008 /* req_clk_usb_eusb_ref_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_CONTROLLER_REF_BYPASS_SHIFT                     4
#define HSS1_CRG_HSS1CTRL2_REQ_CLK_USB_CONTROLLER_REF_BYPASS_MASK                      0x00000010 /* req_clk_usb_controller_ref_bypass, RW, 1 bit */

#define HSS1_CRG_HSS1STAT0                         0x0130
#define HSS1_CRG_HSS1STAT0_USB_IDLE_STATE_SHIFT                                        0
#define HSS1_CRG_HSS1STAT0_USB_IDLE_STATE_MASK                                         0x00000001 /* usb_idle_state, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_UFS_HIBERNATE_STATE_SHIFT                                   1
#define HSS1_CRG_HSS1STAT0_UFS_HIBERNATE_STATE_MASK                                    0x00000002 /* ufs_hibernate_state, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_DPTX_IDLE_SHIFT                                             2
#define HSS1_CRG_HSS1STAT0_DPTX_IDLE_MASK                                              0x00000004 /* dptx_idle, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_USB_SHIFT                                3
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_USB_MASK                                 0x00000008 /* idle_flag_perfstat_usb, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_UFS_SHIFT                                4
#define HSS1_CRG_HSS1STAT0_IDLE_FLAG_PERFSTAT_UFS_MASK                                 0x00000010 /* idle_flag_perfstat_ufs, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_BUS_EARLY_SHIFT                                 5
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_BUS_EARLY_MASK                                  0x00000020 /* req_clk_usb_bus_early, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_COMBOPHY_FW_SHIFT                               6
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_COMBOPHY_FW_MASK                                0x00000040 /* req_clk_usb_combophy_fw, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_REF_ALT_SHIFT                                   7
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_REF_ALT_MASK                                    0x00000080 /* req_clk_usb_ref_alt, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_EUSB_REF_SHIFT                                  8
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_EUSB_REF_MASK                                   0x00000100 /* req_clk_usb_eusb_ref, RO, 1 bit */
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_CONTROLLER_REF_SHIFT                            9
#define HSS1_CRG_HSS1STAT0_REQ_CLK_USB_CONTROLLER_REF_MASK                             0x00000200 /* req_clk_usb_controller_ref, RO, 1 bit */

#define HSS1_CRG_HSS1CTRL3                         0x0140
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_TPC_BYPASS_SHIFT                            0
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_TPC_BYPASS_MASK                             0x00000001 /* clkrst_flag_usb_tpc_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_TPC_BYPASS_SHIFT                            1
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_TPC_BYPASS_MASK                             0x00000002 /* clkrst_flag_ufs_tpc_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_SUBSYS_BYPASS_SHIFT                         2
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_UFS_SUBSYS_BYPASS_MASK                          0x00000004 /* clkrst_flag_ufs_subsys_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_HSS1_SCTRL_BYPASS_SHIFT                         3
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_HSS1_SCTRL_BYPASS_MASK                          0x00000008 /* clkrst_flag_hss1_sctrl_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_MESSAGEBUS_BYPASS_SHIFT                      4
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_MESSAGEBUS_BYPASS_MASK                       0x00000010 /* clkrst_flag_dp_messagebus_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_SCTRL_BYPASS_SHIFT                           5
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_SCTRL_BYPASS_MASK                            0x00000020 /* clkrst_flag_dp_sctrl_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_TRNG_BYPASS_SHIFT                            6
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_TRNG_BYPASS_MASK                             0x00000040 /* clkrst_flag_dp_trng_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_ESM_HDCP22_BYPASS_SHIFT                      7
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DP_ESM_HDCP22_BYPASS_MASK                       0x00000080 /* clkrst_flag_dp_esm_hdcp22_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DW_DPC_BYPASS_SHIFT                             8
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_DW_DPC_BYPASS_MASK                              0x00000100 /* clkrst_flag_dw_dpc_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_EUSB_APB_BYPASS_SHIFT                       9
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_EUSB_APB_BYPASS_MASK                        0x00000200 /* clkrst_flag_usb_eusb_apb_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_SRAM_BYPASS_SHIFT                  10
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_SRAM_BYPASS_MASK                   0x00000400 /* clkrst_flag_usb_combophy_sram_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_TCA_BYPASS_SHIFT                   11
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_TCA_BYPASS_MASK                    0x00000800 /* clkrst_flag_usb_combophy_tca_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB1_BYPASS_SHIFT                  12
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB1_BYPASS_MASK                   0x00001000 /* clkrst_flag_usb_combophy_apb1_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB0_BYPASS_SHIFT                  13
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_COMBOPHY_APB0_BYPASS_MASK                   0x00002000 /* clkrst_flag_usb_combophy_apb0_bypass, RW, 1 bit */
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_SCTRL_APB_BYPASS_SHIFT                      14
#define HSS1_CRG_HSS1CTRL3_CLKRST_FLAG_USB_SCTRL_APB_BYPASS_MASK                       0x00004000 /* clkrst_flag_usb_sctrl_apb_bypass, RW, 1 bit */

#define HSS1_CRG_AUTOFSCTRL0                       0x0150
#define HSS1_CRG_AUTOFSCTRL0_USB_IDLE_STATE_CFG_BYPASS_SHIFT                           0
#define HSS1_CRG_AUTOFSCTRL0_USB_IDLE_STATE_CFG_BYPASS_MASK                            0x00000001 /* usb_idle_state_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_UFS_HIBERNATE_STATE_CFG_BYPASS_SHIFT                      1
#define HSS1_CRG_AUTOFSCTRL0_UFS_HIBERNATE_STATE_CFG_BYPASS_MASK                       0x00000002 /* ufs_hibernate_state_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_DPTX_IDLE_CFG_BYPASS_SHIFT                                2
#define HSS1_CRG_AUTOFSCTRL0_DPTX_IDLE_CFG_BYPASS_MASK                                 0x00000004 /* dptx_idle_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_USB_CFG_BYPASS_SHIFT                   3
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_USB_CFG_BYPASS_MASK                    0x00000008 /* idle_flag_perfstat_usb_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_UFS_CFG_BYPASS_SHIFT                   4
#define HSS1_CRG_AUTOFSCTRL0_IDLE_FLAG_PERFSTAT_UFS_CFG_BYPASS_MASK                    0x00000010 /* idle_flag_perfstat_ufs_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT 5
#define HSS1_CRG_AUTOFSCTRL0_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_CFG_BYPASS_MASK  0x00000020 /* sys0_hss1_cfg_nsp_32_tgt_no_pending_trans_cfg_bypass, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL0_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_SHIFT           6
#define HSS1_CRG_AUTOFSCTRL0_HSS1_NOC_PORT_NO_PENDING_TRANS_CFG_BYPASS_MASK            0x007fffc0 /* hss1_noc_port_no_pending_trans_cfg_bypass, RW, 17 bit */

#define HSS1_CRG_AUTOFSCTRL1                       0x0154
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_IN_HSS1_NOC_CFG_SHIFT                            0
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_IN_HSS1_NOC_CFG_MASK                             0x000003ff /* debounce_in_hss1_noc_cfg, RW, 10 bit */
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_HSS1_NOC_CFG_SHIFT                           10
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_OUT_HSS1_NOC_CFG_MASK                            0x000ffc00 /* debounce_out_hss1_noc_cfg, RW, 10 bit */
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_HSS1_NOC_CFG_SHIFT                        20
#define HSS1_CRG_AUTOFSCTRL1_DEBOUNCE_BYPASS_HSS1_NOC_CFG_MASK                         0x00100000 /* debounce_bypass_hss1_noc_cfg, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_HSS1_NOC_CFG_SHIFT                           21
#define HSS1_CRG_AUTOFSCTRL1_DIV_AUTO_CLK_HSS1_NOC_CFG_MASK                            0x07e00000 /* div_auto_clk_hss1_noc_cfg, RW, 6 bit */
#define HSS1_CRG_AUTOFSCTRL1_AUTOFS_EN_HSS1_NOC_CFG_SHIFT                              31
#define HSS1_CRG_AUTOFSCTRL1_AUTOFS_EN_HSS1_NOC_CFG_MASK                               0x80000000 /* autofs_en_hss1_noc_cfg, RW, 1 bit */
#define HSS1_CRG_AUTOFSCTRL2                       0x0158
#define HSS1_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_HSS1_NOC_CFG_SHIFT                          0
#define HSS1_CRG_AUTOFSCTRL2_AUTOFS_BYPASS_HSS1_NOC_CFG_MASK                           0x0000ffff /* autofs_bypass_hss1_noc_cfg, BMRW, 16 bit */

#define HSS1_CRG_PLL_LOCK_STATE                    0x0200
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL0_SHIFT                           0
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL0_MASK                            0x00000001 /* pll_lock_state_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL0_SHIFT                                 1
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL0_MASK                                  0x00000002 /* pll_lock_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL1_SHIFT                           2
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL1_MASK                            0x00000004 /* pll_lock_state_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL1_SHIFT                                 3
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL1_MASK                                  0x00000008 /* pll_lock_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL2_SHIFT                           4
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL2_MASK                            0x00000010 /* pll_lock_state_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL2_SHIFT                                 5
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL2_MASK                                  0x00000020 /* pll_lock_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL3_SHIFT                           6
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DP_PLL3_MASK                            0x00000040 /* pll_lock_state_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL3_SHIFT                                 7
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DP_PLL3_MASK                                  0x00000080 /* pll_lock_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL0_SHIFT                          8
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL0_MASK                           0x00000100 /* pll_lock_state_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL0_SHIFT                                9
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL0_MASK                                 0x00000200 /* pll_lock_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL1_SHIFT                          10
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_STATE_DSI_PLL1_MASK                           0x00000400 /* pll_lock_state_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL1_SHIFT                                11
#define HSS1_CRG_PLL_LOCK_STATE_PLL_LOCK_DSI_PLL1_MASK                                 0x00000800 /* pll_lock_dsi_pll1, RO, 1 bit */

#define HSS1_CRG_INTR_MASK_DSI_PLL1                0x0210
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_VOTE_EN_ERR_DSI_PLL1_SHIFT               0
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_VOTE_EN_ERR_DSI_PLL1_MASK                0x00000001 /* intr_mask_vote_en_err_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_UNLOCK_DSI_PLL1_SHIFT                1
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_UNLOCK_DSI_PLL1_MASK                 0x00000002 /* intr_mask_pll_unlock_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_INI_ERR_DSI_PLL1_SHIFT               2
#define HSS1_CRG_INTR_MASK_DSI_PLL1_INTR_MASK_PLL_INI_ERR_DSI_PLL1_MASK                0x00000004 /* intr_mask_pll_ini_err_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DSI_PLL0                0x0220
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_VOTE_EN_ERR_DSI_PLL0_SHIFT               0
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_VOTE_EN_ERR_DSI_PLL0_MASK                0x00000001 /* intr_mask_vote_en_err_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_UNLOCK_DSI_PLL0_SHIFT                1
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_UNLOCK_DSI_PLL0_MASK                 0x00000002 /* intr_mask_pll_unlock_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_INI_ERR_DSI_PLL0_SHIFT               2
#define HSS1_CRG_INTR_MASK_DSI_PLL0_INTR_MASK_PLL_INI_ERR_DSI_PLL0_MASK                0x00000004 /* intr_mask_pll_ini_err_dsi_pll0, RW, 1 bit */

#define HSS1_CRG_INTR_MASK_DP_PLL3                 0x0230
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_VOTE_EN_ERR_DP_PLL3_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_VOTE_EN_ERR_DP_PLL3_MASK                  0x00000001 /* intr_mask_vote_en_err_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_UNLOCK_DP_PLL3_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_UNLOCK_DP_PLL3_MASK                   0x00000002 /* intr_mask_pll_unlock_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_INI_ERR_DP_PLL3_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL3_INTR_MASK_PLL_INI_ERR_DP_PLL3_MASK                  0x00000004 /* intr_mask_pll_ini_err_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL2                 0x0240
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_VOTE_EN_ERR_DP_PLL2_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_VOTE_EN_ERR_DP_PLL2_MASK                  0x00000001 /* intr_mask_vote_en_err_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_UNLOCK_DP_PLL2_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_UNLOCK_DP_PLL2_MASK                   0x00000002 /* intr_mask_pll_unlock_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_INI_ERR_DP_PLL2_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL2_INTR_MASK_PLL_INI_ERR_DP_PLL2_MASK                  0x00000004 /* intr_mask_pll_ini_err_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL1                 0x0250
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_VOTE_EN_ERR_DP_PLL1_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_VOTE_EN_ERR_DP_PLL1_MASK                  0x00000001 /* intr_mask_vote_en_err_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_UNLOCK_DP_PLL1_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_UNLOCK_DP_PLL1_MASK                   0x00000002 /* intr_mask_pll_unlock_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_INI_ERR_DP_PLL1_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL1_INTR_MASK_PLL_INI_ERR_DP_PLL1_MASK                  0x00000004 /* intr_mask_pll_ini_err_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL0                 0x0260
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_VOTE_EN_ERR_DP_PLL0_SHIFT                 0
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_VOTE_EN_ERR_DP_PLL0_MASK                  0x00000001 /* intr_mask_vote_en_err_dp_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_UNLOCK_DP_PLL0_SHIFT                  1
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_UNLOCK_DP_PLL0_MASK                   0x00000002 /* intr_mask_pll_unlock_dp_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_INI_ERR_DP_PLL0_SHIFT                 2
#define HSS1_CRG_INTR_MASK_DP_PLL0_INTR_MASK_PLL_INI_ERR_DP_PLL0_MASK                  0x00000004 /* intr_mask_pll_ini_err_dp_pll0, RW, 1 bit */

#define HSS1_CRG_INTR_CLEAR_DSI_PLL1               0x0270
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL1_SHIFT             0
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL1_MASK              0x00000001 /* intr_clear_vote_en_err_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_UNLOCK_DSI_PLL1_SHIFT              1
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_UNLOCK_DSI_PLL1_MASK               0x00000002 /* intr_clear_pll_unlock_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_INI_ERR_DSI_PLL1_SHIFT             2
#define HSS1_CRG_INTR_CLEAR_DSI_PLL1_INTR_CLEAR_PLL_INI_ERR_DSI_PLL1_MASK              0x00000004 /* intr_clear_pll_ini_err_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0               0x0280
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL0_SHIFT             0
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_VOTE_EN_ERR_DSI_PLL0_MASK              0x00000001 /* intr_clear_vote_en_err_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_UNLOCK_DSI_PLL0_SHIFT              1
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_UNLOCK_DSI_PLL0_MASK               0x00000002 /* intr_clear_pll_unlock_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_INI_ERR_DSI_PLL0_SHIFT             2
#define HSS1_CRG_INTR_CLEAR_DSI_PLL0_INTR_CLEAR_PLL_INI_ERR_DSI_PLL0_MASK              0x00000004 /* intr_clear_pll_ini_err_dsi_pll0, RW, 1 bit */

#define HSS1_CRG_INTR_CLEAR_DP_PLL3                0x0290
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_VOTE_EN_ERR_DP_PLL3_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_VOTE_EN_ERR_DP_PLL3_MASK                0x00000001 /* intr_clear_vote_en_err_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_UNLOCK_DP_PLL3_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_UNLOCK_DP_PLL3_MASK                 0x00000002 /* intr_clear_pll_unlock_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_INI_ERR_DP_PLL3_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL3_INTR_CLEAR_PLL_INI_ERR_DP_PLL3_MASK                0x00000004 /* intr_clear_pll_ini_err_dp_pll3, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL2                0x02a0
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_VOTE_EN_ERR_DP_PLL2_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_VOTE_EN_ERR_DP_PLL2_MASK                0x00000001 /* intr_clear_vote_en_err_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_UNLOCK_DP_PLL2_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_UNLOCK_DP_PLL2_MASK                 0x00000002 /* intr_clear_pll_unlock_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_INI_ERR_DP_PLL2_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL2_INTR_CLEAR_PLL_INI_ERR_DP_PLL2_MASK                0x00000004 /* intr_clear_pll_ini_err_dp_pll2, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL1                0x02b0
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_VOTE_EN_ERR_DP_PLL1_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_VOTE_EN_ERR_DP_PLL1_MASK                0x00000001 /* intr_clear_vote_en_err_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_UNLOCK_DP_PLL1_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_UNLOCK_DP_PLL1_MASK                 0x00000002 /* intr_clear_pll_unlock_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_INI_ERR_DP_PLL1_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL1_INTR_CLEAR_PLL_INI_ERR_DP_PLL1_MASK                0x00000004 /* intr_clear_pll_ini_err_dp_pll1, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL0                0x02c0
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_VOTE_EN_ERR_DP_PLL0_SHIFT               0
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_VOTE_EN_ERR_DP_PLL0_MASK                0x00000001 /* intr_clear_vote_en_err_dp_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_UNLOCK_DP_PLL0_SHIFT                1
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_UNLOCK_DP_PLL0_MASK                 0x00000002 /* intr_clear_pll_unlock_dp_pll0, RW, 1 bit */
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_INI_ERR_DP_PLL0_SHIFT               2
#define HSS1_CRG_INTR_CLEAR_DP_PLL0_INTR_CLEAR_PLL_INI_ERR_DP_PLL0_MASK                0x00000004 /* intr_clear_pll_ini_err_dp_pll0, RW, 1 bit */

#define HSS1_CRG_INTR_STATUS_DSI_PLL1              0x02d0
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_DSI_PLL1_SHIFT           0
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_DSI_PLL1_MASK            0x00000001 /* intr_vote_en_err_status_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_DSI_PLL1_SHIFT            1
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_DSI_PLL1_MASK             0x00000002 /* intr_pll_unlock_status_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_DSI_PLL1_SHIFT           2
#define HSS1_CRG_INTR_STATUS_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_DSI_PLL1_MASK            0x00000004 /* intr_pll_ini_err_status_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DSI_PLL0              0x02e0
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_DSI_PLL0_SHIFT           0
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_DSI_PLL0_MASK            0x00000001 /* intr_vote_en_err_status_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_DSI_PLL0_SHIFT            1
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_DSI_PLL0_MASK             0x00000002 /* intr_pll_unlock_status_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_DSI_PLL0_SHIFT           2
#define HSS1_CRG_INTR_STATUS_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_DSI_PLL0_MASK            0x00000004 /* intr_pll_ini_err_status_dsi_pll0, RO, 1 bit */

#define HSS1_CRG_INTR_STATUS_DP_PLL3               0x02f0
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_DP_PLL3_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_DP_PLL3_MASK              0x00000001 /* intr_vote_en_err_status_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_UNLOCK_STATUS_DP_PLL3_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_UNLOCK_STATUS_DP_PLL3_MASK               0x00000002 /* intr_pll_unlock_status_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_INI_ERR_STATUS_DP_PLL3_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL3_INTR_PLL_INI_ERR_STATUS_DP_PLL3_MASK              0x00000004 /* intr_pll_ini_err_status_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL2               0x0300
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_DP_PLL2_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_DP_PLL2_MASK              0x00000001 /* intr_vote_en_err_status_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_UNLOCK_STATUS_DP_PLL2_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_UNLOCK_STATUS_DP_PLL2_MASK               0x00000002 /* intr_pll_unlock_status_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_INI_ERR_STATUS_DP_PLL2_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL2_INTR_PLL_INI_ERR_STATUS_DP_PLL2_MASK              0x00000004 /* intr_pll_ini_err_status_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL1               0x0310
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_DP_PLL1_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_DP_PLL1_MASK              0x00000001 /* intr_vote_en_err_status_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_UNLOCK_STATUS_DP_PLL1_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_UNLOCK_STATUS_DP_PLL1_MASK               0x00000002 /* intr_pll_unlock_status_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_INI_ERR_STATUS_DP_PLL1_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL1_INTR_PLL_INI_ERR_STATUS_DP_PLL1_MASK              0x00000004 /* intr_pll_ini_err_status_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL0               0x0320
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_DP_PLL0_SHIFT             0
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_DP_PLL0_MASK              0x00000001 /* intr_vote_en_err_status_dp_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_UNLOCK_STATUS_DP_PLL0_SHIFT              1
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_UNLOCK_STATUS_DP_PLL0_MASK               0x00000002 /* intr_pll_unlock_status_dp_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_INI_ERR_STATUS_DP_PLL0_SHIFT             2
#define HSS1_CRG_INTR_STATUS_DP_PLL0_INTR_PLL_INI_ERR_STATUS_DP_PLL0_MASK              0x00000004 /* intr_pll_ini_err_status_dp_pll0, RO, 1 bit */

#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1         0x0330
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL1_SHIFT  0
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL1_MASK   0x00000001 /* intr_vote_en_err_status_msk_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL1_SHIFT   1
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL1_MASK    0x00000002 /* intr_pll_unlock_status_msk_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL1_SHIFT  2
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL1_MASK   0x00000004 /* intr_pll_ini_err_status_msk_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0         0x0340
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL0_SHIFT  0
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DSI_PLL0_MASK   0x00000001 /* intr_vote_en_err_status_msk_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL0_SHIFT   1
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DSI_PLL0_MASK    0x00000002 /* intr_pll_unlock_status_msk_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL0_SHIFT  2
#define HSS1_CRG_INTR_STATUS_MASK_DSI_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DSI_PLL0_MASK   0x00000004 /* intr_pll_ini_err_status_msk_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3          0x0350
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL3_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL3_MASK     0x00000001 /* intr_vote_en_err_status_msk_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL3_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL3_MASK      0x00000002 /* intr_pll_unlock_status_msk_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL3_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL3_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL3_MASK     0x00000004 /* intr_pll_ini_err_status_msk_dp_pll3, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2          0x0360
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL2_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL2_MASK     0x00000001 /* intr_vote_en_err_status_msk_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL2_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL2_MASK      0x00000002 /* intr_pll_unlock_status_msk_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL2_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL2_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL2_MASK     0x00000004 /* intr_pll_ini_err_status_msk_dp_pll2, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1          0x0370
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL1_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL1_MASK     0x00000001 /* intr_vote_en_err_status_msk_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL1_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL1_MASK      0x00000002 /* intr_pll_unlock_status_msk_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL1_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL1_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL1_MASK     0x00000004 /* intr_pll_ini_err_status_msk_dp_pll1, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0          0x0380
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL0_SHIFT    0
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_VOTE_EN_ERR_STATUS_MSK_DP_PLL0_MASK     0x00000001 /* intr_vote_en_err_status_msk_dp_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL0_SHIFT     1
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_UNLOCK_STATUS_MSK_DP_PLL0_MASK      0x00000002 /* intr_pll_unlock_status_msk_dp_pll0, RO, 1 bit */
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL0_SHIFT    2
#define HSS1_CRG_INTR_STATUS_MASK_DP_PLL0_INTR_PLL_INI_ERR_STATUS_MSK_DP_PLL0_MASK     0x00000004 /* intr_pll_ini_err_status_msk_dp_pll0, RO, 1 bit */

#define HSS1_CRG_CLKGT2_SET                        0x3000
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_ESM_APB2_SHIFT                                0 /* gt_pclk_dptx_esm_apb2, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_TRNG_APB3_SHIFT                               1 /* gt_pclk_dptx_trng_apb3, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                           2 /* gt_pclk_dptx_trng_abrg_slv, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_ACLK_DPTX_ESM_SHIFT                                     3 /* gt_aclk_dptx_esm, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL0_LOGIC_SHIFT                                 4 /* gt_clk_dp_pll0_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL1_LOGIC_SHIFT                                 5 /* gt_clk_dp_pll1_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL2_LOGIC_SHIFT                                 6 /* gt_clk_dp_pll2_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DP_PLL3_LOGIC_SHIFT                                 7 /* gt_clk_dp_pll3_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DSI_PLL0_LOGIC_SHIFT                                8 /* gt_clk_dsi_pll0_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DSI_PLL1_LOGIC_SHIFT                                9 /* gt_clk_dsi_pll1_logic, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_SET_GT_CLK_DSI_SYS_SHIFT                                       10 /* gt_clk_dsi_sys, W1S, 1 bit */
#define HSS1_CRG_CLKGT2_CLR                        0x3004
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_ESM_APB2_SHIFT                                0 /* gt_pclk_dptx_esm_apb2, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_TRNG_APB3_SHIFT                               1 /* gt_pclk_dptx_trng_apb3, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                           2 /* gt_pclk_dptx_trng_abrg_slv, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_ACLK_DPTX_ESM_SHIFT                                     3 /* gt_aclk_dptx_esm, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL0_LOGIC_SHIFT                                 4 /* gt_clk_dp_pll0_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL1_LOGIC_SHIFT                                 5 /* gt_clk_dp_pll1_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL2_LOGIC_SHIFT                                 6 /* gt_clk_dp_pll2_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DP_PLL3_LOGIC_SHIFT                                 7 /* gt_clk_dp_pll3_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DSI_PLL0_LOGIC_SHIFT                                8 /* gt_clk_dsi_pll0_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DSI_PLL1_LOGIC_SHIFT                                9 /* gt_clk_dsi_pll1_logic, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_CLR_GT_CLK_DSI_SYS_SHIFT                                       10 /* gt_clk_dsi_sys, W1C, 1 bit */
#define HSS1_CRG_CLKGT2_READ                       0x3008
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_ESM_APB2_SHIFT                               0
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_ESM_APB2_MASK                                0x00000001 /* gt_pclk_dptx_esm_apb2, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_APB3_SHIFT                              1
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_APB3_MASK                               0x00000002 /* gt_pclk_dptx_trng_apb3, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                          2
#define HSS1_CRG_CLKGT2_READ_GT_PCLK_DPTX_TRNG_ABRG_SLV_MASK                           0x00000004 /* gt_pclk_dptx_trng_abrg_slv, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_ACLK_DPTX_ESM_SHIFT                                    3
#define HSS1_CRG_CLKGT2_READ_GT_ACLK_DPTX_ESM_MASK                                     0x00000008 /* gt_aclk_dptx_esm, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL0_LOGIC_SHIFT                                4
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL0_LOGIC_MASK                                 0x00000010 /* gt_clk_dp_pll0_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL1_LOGIC_SHIFT                                5
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL1_LOGIC_MASK                                 0x00000020 /* gt_clk_dp_pll1_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL2_LOGIC_SHIFT                                6
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL2_LOGIC_MASK                                 0x00000040 /* gt_clk_dp_pll2_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL3_LOGIC_SHIFT                                7
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DP_PLL3_LOGIC_MASK                                 0x00000080 /* gt_clk_dp_pll3_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL0_LOGIC_SHIFT                               8
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL0_LOGIC_MASK                                0x00000100 /* gt_clk_dsi_pll0_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL1_LOGIC_SHIFT                               9
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_PLL1_LOGIC_MASK                                0x00000200 /* gt_clk_dsi_pll1_logic, RO, 1 bit */
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_SYS_SHIFT                                      10
#define HSS1_CRG_CLKGT2_READ_GT_CLK_DSI_SYS_MASK                                       0x00000400 /* gt_clk_dsi_sys, RO, 1 bit */

#define HSS1_CRG_CLKST2                            0x300c
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_ESM_APB2_SHIFT                                    0
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_ESM_APB2_MASK                                     0x00000001 /* st_pclk_dptx_esm_apb2, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_APB3_SHIFT                                   1
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_APB3_MASK                                    0x00000002 /* st_pclk_dptx_trng_apb3, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_ABRG_SLV_SHIFT                               2
#define HSS1_CRG_CLKST2_ST_PCLK_DPTX_TRNG_ABRG_SLV_MASK                                0x00000004 /* st_pclk_dptx_trng_abrg_slv, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_ACLK_DPTX_ESM_SHIFT                                         3
#define HSS1_CRG_CLKST2_ST_ACLK_DPTX_ESM_MASK                                          0x00000008 /* st_aclk_dptx_esm, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL0_LOGIC_SHIFT                                     4
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL0_LOGIC_MASK                                      0x00000010 /* st_clk_dp_pll0_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL1_LOGIC_SHIFT                                     5
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL1_LOGIC_MASK                                      0x00000020 /* st_clk_dp_pll1_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL2_LOGIC_SHIFT                                     6
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL2_LOGIC_MASK                                      0x00000040 /* st_clk_dp_pll2_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL3_LOGIC_SHIFT                                     7
#define HSS1_CRG_CLKST2_ST_CLK_DP_PLL3_LOGIC_MASK                                      0x00000080 /* st_clk_dp_pll3_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL0_LOGIC_SHIFT                                    8
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL0_LOGIC_MASK                                     0x00000100 /* st_clk_dsi_pll0_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL1_LOGIC_SHIFT                                    9
#define HSS1_CRG_CLKST2_ST_CLK_DSI_PLL1_LOGIC_MASK                                     0x00000200 /* st_clk_dsi_pll1_logic, RO, 1 bit */
#define HSS1_CRG_CLKST2_ST_CLK_DSI_SYS_SHIFT                                           10
#define HSS1_CRG_CLKST2_ST_CLK_DSI_SYS_MASK                                            0x00000400 /* st_clk_dsi_sys, RO, 1 bit */

#define HSS1_CRG_RST1_SET                          0x3020
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                 0 /* ip_rst_dp_pll0_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                 1 /* ip_rst_dp_pll1_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                 2 /* ip_rst_dp_pll2_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_SET_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                 3 /* ip_rst_dp_pll3_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_SET_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                                4 /* ip_rst_dsi_pll0_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_SET_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                                5 /* ip_rst_dsi_pll1_logic_n, W1S, 1 bit */
#define HSS1_CRG_RST1_CLR                          0x3024
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                 0 /* ip_rst_dp_pll0_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                 1 /* ip_rst_dp_pll1_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                 2 /* ip_rst_dp_pll2_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_CLR_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                 3 /* ip_rst_dp_pll3_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_CLR_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                                4 /* ip_rst_dsi_pll0_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_CLR_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                                5 /* ip_rst_dsi_pll1_logic_n, W1C, 1 bit */
#define HSS1_CRG_RST1_READ                         0x3028
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL0_LOGIC_N_SHIFT                                0
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL0_LOGIC_N_MASK                                 0x00000001 /* ip_rst_dp_pll0_logic_n, RO, 1 bit */
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL1_LOGIC_N_SHIFT                                1
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL1_LOGIC_N_MASK                                 0x00000002 /* ip_rst_dp_pll1_logic_n, RO, 1 bit */
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL2_LOGIC_N_SHIFT                                2
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL2_LOGIC_N_MASK                                 0x00000004 /* ip_rst_dp_pll2_logic_n, RO, 1 bit */
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL3_LOGIC_N_SHIFT                                3
#define HSS1_CRG_RST1_READ_IP_RST_DP_PLL3_LOGIC_N_MASK                                 0x00000008 /* ip_rst_dp_pll3_logic_n, RO, 1 bit */
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL0_LOGIC_N_SHIFT                               4
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL0_LOGIC_N_MASK                                0x00000010 /* ip_rst_dsi_pll0_logic_n, RO, 1 bit */
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL1_LOGIC_N_SHIFT                               5
#define HSS1_CRG_RST1_READ_IP_RST_DSI_PLL1_LOGIC_N_MASK                                0x00000020 /* ip_rst_dsi_pll1_logic_n, RO, 1 bit */

#define HSS1_CRG_CLKDIV3                           0x3030
#define HSS1_CRG_CLKDIV3_DIV_ACLK_DPTX_ESM_SHIFT                                       0
#define HSS1_CRG_CLKDIV3_DIV_ACLK_DPTX_ESM_MASK                                        0x0000003f /* div_aclk_dptx_esm, BMRW, 6 bit */
#define HSS1_CRG_CLKDIV3_SC_GT_ACLK_DPTX_ESM_SHIFT                                     6
#define HSS1_CRG_CLKDIV3_SC_GT_ACLK_DPTX_ESM_MASK                                      0x00000040 /* sc_gt_aclk_dptx_esm, BMRW, 1 bit */

#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0              0x3100
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_BYPASS_DP_PLL0_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_BYPASS_DP_PLL0_MASK                      0x00000001 /* pll_fsm_bypass_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_LOCK_TIMEOUT_DP_PLL0_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_LOCK_TIMEOUT_DP_PLL0_MASK                    0x000000fe /* pll_lock_timeout_dp_pll0, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_RETRY_TIMES_CFG_DP_PLL0_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_RETRY_TIMES_CFG_DP_PLL0_MASK                 0x00000700 /* pll_retry_times_cfg_dp_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_EN_DP_PLL0_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_FSM_EN_DP_PLL0_MASK                          0x00000800 /* pll_fsm_en_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_CFG_RSV0_DP_PLL0_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL0_PLL_CFG_RSV0_DP_PLL0_MASK                        0xfffff000 /* pll_cfg_rsv0_dp_pll0, RW, 20 bit */

#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0            0x3110
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_EN_DP_PLL0_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_EN_DP_PLL0_MASK                 0x00000001 /* pll_press_test_en_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_TIMES_DP_PLL0_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_PRESS_TEST_TIMES_DP_PLL0_MASK              0x01fffffe /* pll_press_test_times_dp_pll0, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_CFG_RSV1_DP_PLL0_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL0_PLL_CFG_RSV1_DP_PLL0_MASK                      0xfe000000 /* pll_cfg_rsv1_dp_pll0, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0          0x3120
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_ERR_BOOT_CNT_DP_PLL0_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_ERR_BOOT_CNT_DP_PLL0_MASK                    0x00ffffff /* err_boot_cnt_dp_pll0, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_PRESS_TEST_END_DP_PLL0_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL0_PRESS_TEST_END_DP_PLL0_MASK                  0x01000000 /* press_test_end_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0             0x3130
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_HW_VOTE_MASK_DP_PLL0_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_HW_VOTE_MASK_DP_PLL0_MASK                   0x000000ff /* pll_hw_vote_mask_dp_pll0, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_SFT_VOTE_MASK_DP_PLL0_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_SFT_VOTE_MASK_DP_PLL0_MASK                  0x0000ff00 /* pll_sft_vote_mask_dp_pll0, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_CFG_RSV2_DP_PLL0_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL0_PLL_CFG_RSV2_DP_PLL0_MASK                       0xffff0000 /* pll_cfg_rsv2_dp_pll0, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0               0x3140
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0_PLL_VOTE_EN_DP_PLL0_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL0_PLL_VOTE_EN_DP_PLL0_MASK                          0x000000ff /* pll_vote_en_dp_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0           0x3150
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0_PLL_VOTE_BYPASS_DP_PLL0_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL0_PLL_VOTE_BYPASS_DP_PLL0_MASK                  0x000000ff /* pll_vote_bypass_dp_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0               0x3160
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0_PLL_VOTE_GT_DP_PLL0_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL0_PLL_VOTE_GT_DP_PLL0_MASK                          0x000000ff /* pll_vote_gt_dp_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0                 0x3170
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_EN_DP_PLL0_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_EN_DP_PLL0_MASK                                 0x00000001 /* pll_en_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_BYPASS_DP_PLL0_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_BYPASS_DP_PLL0_MASK                             0x00000002 /* pll_bypass_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_REFDIV_DP_PLL0_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_REFDIV_DP_PLL0_MASK                             0x000000fc /* pll_refdiv_dp_pll0, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_FBDIV_DP_PLL0_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_FBDIV_DP_PLL0_MASK                              0x0003ff00 /* pll_fbdiv_dp_pll0, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_POSTDIV_DP_PLL0_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_POSTDIV_DP_PLL0_MASK                            0x001c0000 /* pll_postdiv_dp_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_VALID_DP_PLL0_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_VALID_DP_PLL0_MASK                          0x00200000 /* pll_cfg_valid_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_GT_DP_PLL0_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_GT_DP_PLL0_MASK                                 0x00400000 /* pll_gt_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_RSV3_DP_PLL0_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL0_PLL_CFG_RSV3_DP_PLL0_MASK                           0xff800000 /* pll_cfg_rsv3_dp_pll0, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL0                 0x3180
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_FRAC_DP_PLL0_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_FRAC_DP_PLL0_MASK                               0x00ffffff /* pll_frac_dp_pll0, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DSMEN_DP_PLL0_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DSMEN_DP_PLL0_MASK                              0x01000000 /* pll_dsmen_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DACEN_DP_PLL0_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_DACEN_DP_PLL0_MASK                              0x02000000 /* pll_dacen_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_CFG_RSV4_DP_PLL0_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL0_PLL_CFG_RSV4_DP_PLL0_MASK                           0xfc000000 /* pll_cfg_rsv4_dp_pll0, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0                 0x3190
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALBYP_DP_PLL0_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALBYP_DP_PLL0_MASK                       0x00000001 /* pll_offsetcalbyp_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALCNT_DP_PLL0_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALCNT_DP_PLL0_MASK                       0x0000000e /* pll_offsetcalcnt_dp_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALEN_DP_PLL0_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALEN_DP_PLL0_MASK                        0x00000010 /* pll_offsetcalen_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALIN_DP_PLL0_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETCALIN_DP_PLL0_MASK                        0x0001ffe0 /* pll_offsetcalin_dp_pll0, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETFASTCAL_DP_PLL0_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_OFFSETFASTCAL_DP_PLL0_MASK                      0x00020000 /* pll_offsetfastcal_dp_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_CFG_RSV5_DP_PLL0_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL0_PLL_CFG_RSV5_DP_PLL0_MASK                           0xfffc0000 /* pll_cfg_rsv5_dp_pll0, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0           0x31a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_EN_STATE_DP_PLL0_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_EN_STATE_DP_PLL0_MASK                     0x00000001 /* pll_en_state_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALOUT_DP_PLL0_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALOUT_DP_PLL0_MASK                     0x00001ffe /* offsetcalout_dp_pll0, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALLOCK_DP_PLL0_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_OFFSETCALLOCK_DP_PLL0_MASK                    0x00002000 /* offsetcallock_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_FSM_CUR_STATE_DP_PLL0_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_FSM_CUR_STATE_DP_PLL0_MASK                0x0003c000 /* pll_fsm_cur_state_dp_pll0, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_RETRY_TIMES_CNT_DP_PLL0_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_PLL_RETRY_TIMES_CNT_DP_PLL0_MASK              0x001c0000 /* pll_retry_times_cnt_dp_pll0, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_ST_CLK_PLL_DP_PLL0_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL0_ST_CLK_PLL_DP_PLL0_MASK                       0x00200000 /* st_clk_pll_dp_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1              0x3200
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_BYPASS_DP_PLL1_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_BYPASS_DP_PLL1_MASK                      0x00000001 /* pll_fsm_bypass_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_LOCK_TIMEOUT_DP_PLL1_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_LOCK_TIMEOUT_DP_PLL1_MASK                    0x000000fe /* pll_lock_timeout_dp_pll1, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_RETRY_TIMES_CFG_DP_PLL1_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_RETRY_TIMES_CFG_DP_PLL1_MASK                 0x00000700 /* pll_retry_times_cfg_dp_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_EN_DP_PLL1_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_FSM_EN_DP_PLL1_MASK                          0x00000800 /* pll_fsm_en_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_CFG_RSV0_DP_PLL1_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL1_PLL_CFG_RSV0_DP_PLL1_MASK                        0xfffff000 /* pll_cfg_rsv0_dp_pll1, RW, 20 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1            0x3210
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_EN_DP_PLL1_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_EN_DP_PLL1_MASK                 0x00000001 /* pll_press_test_en_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_TIMES_DP_PLL1_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_PRESS_TEST_TIMES_DP_PLL1_MASK              0x01fffffe /* pll_press_test_times_dp_pll1, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_CFG_RSV1_DP_PLL1_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL1_PLL_CFG_RSV1_DP_PLL1_MASK                      0xfe000000 /* pll_cfg_rsv1_dp_pll1, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1          0x3220
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_ERR_BOOT_CNT_DP_PLL1_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_ERR_BOOT_CNT_DP_PLL1_MASK                    0x00ffffff /* err_boot_cnt_dp_pll1, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_PRESS_TEST_END_DP_PLL1_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL1_PRESS_TEST_END_DP_PLL1_MASK                  0x01000000 /* press_test_end_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1             0x3230
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_HW_VOTE_MASK_DP_PLL1_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_HW_VOTE_MASK_DP_PLL1_MASK                   0x000000ff /* pll_hw_vote_mask_dp_pll1, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_SFT_VOTE_MASK_DP_PLL1_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_SFT_VOTE_MASK_DP_PLL1_MASK                  0x0000ff00 /* pll_sft_vote_mask_dp_pll1, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_CFG_RSV2_DP_PLL1_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL1_PLL_CFG_RSV2_DP_PLL1_MASK                       0xffff0000 /* pll_cfg_rsv2_dp_pll1, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1               0x3240
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1_PLL_VOTE_EN_DP_PLL1_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL1_PLL_VOTE_EN_DP_PLL1_MASK                          0x000000ff /* pll_vote_en_dp_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1           0x3250
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1_PLL_VOTE_BYPASS_DP_PLL1_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL1_PLL_VOTE_BYPASS_DP_PLL1_MASK                  0x000000ff /* pll_vote_bypass_dp_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1               0x3260
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1_PLL_VOTE_GT_DP_PLL1_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL1_PLL_VOTE_GT_DP_PLL1_MASK                          0x000000ff /* pll_vote_gt_dp_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1                 0x3270
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_EN_DP_PLL1_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_EN_DP_PLL1_MASK                                 0x00000001 /* pll_en_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_BYPASS_DP_PLL1_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_BYPASS_DP_PLL1_MASK                             0x00000002 /* pll_bypass_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_REFDIV_DP_PLL1_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_REFDIV_DP_PLL1_MASK                             0x000000fc /* pll_refdiv_dp_pll1, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_FBDIV_DP_PLL1_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_FBDIV_DP_PLL1_MASK                              0x0003ff00 /* pll_fbdiv_dp_pll1, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_POSTDIV_DP_PLL1_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_POSTDIV_DP_PLL1_MASK                            0x001c0000 /* pll_postdiv_dp_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_VALID_DP_PLL1_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_VALID_DP_PLL1_MASK                          0x00200000 /* pll_cfg_valid_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_GT_DP_PLL1_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_GT_DP_PLL1_MASK                                 0x00400000 /* pll_gt_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_RSV3_DP_PLL1_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL1_PLL_CFG_RSV3_DP_PLL1_MASK                           0xff800000 /* pll_cfg_rsv3_dp_pll1, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL1                 0x3280
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_FRAC_DP_PLL1_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_FRAC_DP_PLL1_MASK                               0x00ffffff /* pll_frac_dp_pll1, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DSMEN_DP_PLL1_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DSMEN_DP_PLL1_MASK                              0x01000000 /* pll_dsmen_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DACEN_DP_PLL1_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_DACEN_DP_PLL1_MASK                              0x02000000 /* pll_dacen_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_CFG_RSV4_DP_PLL1_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL1_PLL_CFG_RSV4_DP_PLL1_MASK                           0xfc000000 /* pll_cfg_rsv4_dp_pll1, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1                 0x3290
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALBYP_DP_PLL1_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALBYP_DP_PLL1_MASK                       0x00000001 /* pll_offsetcalbyp_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALCNT_DP_PLL1_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALCNT_DP_PLL1_MASK                       0x0000000e /* pll_offsetcalcnt_dp_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALEN_DP_PLL1_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALEN_DP_PLL1_MASK                        0x00000010 /* pll_offsetcalen_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALIN_DP_PLL1_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETCALIN_DP_PLL1_MASK                        0x0001ffe0 /* pll_offsetcalin_dp_pll1, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETFASTCAL_DP_PLL1_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_OFFSETFASTCAL_DP_PLL1_MASK                      0x00020000 /* pll_offsetfastcal_dp_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_CFG_RSV5_DP_PLL1_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL1_PLL_CFG_RSV5_DP_PLL1_MASK                           0xfffc0000 /* pll_cfg_rsv5_dp_pll1, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1           0x32a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_EN_STATE_DP_PLL1_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_EN_STATE_DP_PLL1_MASK                     0x00000001 /* pll_en_state_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALOUT_DP_PLL1_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALOUT_DP_PLL1_MASK                     0x00001ffe /* offsetcalout_dp_pll1, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALLOCK_DP_PLL1_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_OFFSETCALLOCK_DP_PLL1_MASK                    0x00002000 /* offsetcallock_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_FSM_CUR_STATE_DP_PLL1_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_FSM_CUR_STATE_DP_PLL1_MASK                0x0003c000 /* pll_fsm_cur_state_dp_pll1, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_RETRY_TIMES_CNT_DP_PLL1_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_PLL_RETRY_TIMES_CNT_DP_PLL1_MASK              0x001c0000 /* pll_retry_times_cnt_dp_pll1, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_ST_CLK_PLL_DP_PLL1_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL1_ST_CLK_PLL_DP_PLL1_MASK                       0x00200000 /* st_clk_pll_dp_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2              0x3300
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_BYPASS_DP_PLL2_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_BYPASS_DP_PLL2_MASK                      0x00000001 /* pll_fsm_bypass_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_LOCK_TIMEOUT_DP_PLL2_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_LOCK_TIMEOUT_DP_PLL2_MASK                    0x000000fe /* pll_lock_timeout_dp_pll2, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_RETRY_TIMES_CFG_DP_PLL2_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_RETRY_TIMES_CFG_DP_PLL2_MASK                 0x00000700 /* pll_retry_times_cfg_dp_pll2, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_EN_DP_PLL2_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_FSM_EN_DP_PLL2_MASK                          0x00000800 /* pll_fsm_en_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_CFG_RSV0_DP_PLL2_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL2_PLL_CFG_RSV0_DP_PLL2_MASK                        0xfffff000 /* pll_cfg_rsv0_dp_pll2, RW, 20 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2            0x3310
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_EN_DP_PLL2_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_EN_DP_PLL2_MASK                 0x00000001 /* pll_press_test_en_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_TIMES_DP_PLL2_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_PRESS_TEST_TIMES_DP_PLL2_MASK              0x01fffffe /* pll_press_test_times_dp_pll2, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_CFG_RSV1_DP_PLL2_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL2_PLL_CFG_RSV1_DP_PLL2_MASK                      0xfe000000 /* pll_cfg_rsv1_dp_pll2, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2          0x3320
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_ERR_BOOT_CNT_DP_PLL2_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_ERR_BOOT_CNT_DP_PLL2_MASK                    0x00ffffff /* err_boot_cnt_dp_pll2, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_PRESS_TEST_END_DP_PLL2_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL2_PRESS_TEST_END_DP_PLL2_MASK                  0x01000000 /* press_test_end_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2             0x3330
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_HW_VOTE_MASK_DP_PLL2_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_HW_VOTE_MASK_DP_PLL2_MASK                   0x000000ff /* pll_hw_vote_mask_dp_pll2, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_SFT_VOTE_MASK_DP_PLL2_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_SFT_VOTE_MASK_DP_PLL2_MASK                  0x0000ff00 /* pll_sft_vote_mask_dp_pll2, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_CFG_RSV2_DP_PLL2_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL2_PLL_CFG_RSV2_DP_PLL2_MASK                       0xffff0000 /* pll_cfg_rsv2_dp_pll2, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2               0x3340
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2_PLL_VOTE_EN_DP_PLL2_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL2_PLL_VOTE_EN_DP_PLL2_MASK                          0x000000ff /* pll_vote_en_dp_pll2, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2           0x3350
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2_PLL_VOTE_BYPASS_DP_PLL2_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL2_PLL_VOTE_BYPASS_DP_PLL2_MASK                  0x000000ff /* pll_vote_bypass_dp_pll2, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2               0x3360
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2_PLL_VOTE_GT_DP_PLL2_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL2_PLL_VOTE_GT_DP_PLL2_MASK                          0x000000ff /* pll_vote_gt_dp_pll2, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2                 0x3370
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_EN_DP_PLL2_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_EN_DP_PLL2_MASK                                 0x00000001 /* pll_en_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_BYPASS_DP_PLL2_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_BYPASS_DP_PLL2_MASK                             0x00000002 /* pll_bypass_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_REFDIV_DP_PLL2_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_REFDIV_DP_PLL2_MASK                             0x000000fc /* pll_refdiv_dp_pll2, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_FBDIV_DP_PLL2_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_FBDIV_DP_PLL2_MASK                              0x0003ff00 /* pll_fbdiv_dp_pll2, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_POSTDIV_DP_PLL2_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_POSTDIV_DP_PLL2_MASK                            0x001c0000 /* pll_postdiv_dp_pll2, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_VALID_DP_PLL2_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_VALID_DP_PLL2_MASK                          0x00200000 /* pll_cfg_valid_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_GT_DP_PLL2_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_GT_DP_PLL2_MASK                                 0x00400000 /* pll_gt_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_RSV3_DP_PLL2_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL2_PLL_CFG_RSV3_DP_PLL2_MASK                           0xff800000 /* pll_cfg_rsv3_dp_pll2, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL2                 0x3380
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_FRAC_DP_PLL2_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_FRAC_DP_PLL2_MASK                               0x00ffffff /* pll_frac_dp_pll2, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DSMEN_DP_PLL2_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DSMEN_DP_PLL2_MASK                              0x01000000 /* pll_dsmen_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DACEN_DP_PLL2_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_DACEN_DP_PLL2_MASK                              0x02000000 /* pll_dacen_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_CFG_RSV4_DP_PLL2_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL2_PLL_CFG_RSV4_DP_PLL2_MASK                           0xfc000000 /* pll_cfg_rsv4_dp_pll2, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2                 0x3390
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALBYP_DP_PLL2_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALBYP_DP_PLL2_MASK                       0x00000001 /* pll_offsetcalbyp_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALCNT_DP_PLL2_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALCNT_DP_PLL2_MASK                       0x0000000e /* pll_offsetcalcnt_dp_pll2, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALEN_DP_PLL2_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALEN_DP_PLL2_MASK                        0x00000010 /* pll_offsetcalen_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALIN_DP_PLL2_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETCALIN_DP_PLL2_MASK                        0x0001ffe0 /* pll_offsetcalin_dp_pll2, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETFASTCAL_DP_PLL2_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_OFFSETFASTCAL_DP_PLL2_MASK                      0x00020000 /* pll_offsetfastcal_dp_pll2, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_CFG_RSV5_DP_PLL2_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL2_PLL_CFG_RSV5_DP_PLL2_MASK                           0xfffc0000 /* pll_cfg_rsv5_dp_pll2, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2           0x33a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_EN_STATE_DP_PLL2_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_EN_STATE_DP_PLL2_MASK                     0x00000001 /* pll_en_state_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALOUT_DP_PLL2_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALOUT_DP_PLL2_MASK                     0x00001ffe /* offsetcalout_dp_pll2, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALLOCK_DP_PLL2_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_OFFSETCALLOCK_DP_PLL2_MASK                    0x00002000 /* offsetcallock_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_FSM_CUR_STATE_DP_PLL2_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_FSM_CUR_STATE_DP_PLL2_MASK                0x0003c000 /* pll_fsm_cur_state_dp_pll2, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_RETRY_TIMES_CNT_DP_PLL2_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_PLL_RETRY_TIMES_CNT_DP_PLL2_MASK              0x001c0000 /* pll_retry_times_cnt_dp_pll2, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_ST_CLK_PLL_DP_PLL2_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL2_ST_CLK_PLL_DP_PLL2_MASK                       0x00200000 /* st_clk_pll_dp_pll2, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3              0x3400
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_BYPASS_DP_PLL3_SHIFT                     0
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_BYPASS_DP_PLL3_MASK                      0x00000001 /* pll_fsm_bypass_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_LOCK_TIMEOUT_DP_PLL3_SHIFT                   1
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_LOCK_TIMEOUT_DP_PLL3_MASK                    0x000000fe /* pll_lock_timeout_dp_pll3, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_RETRY_TIMES_CFG_DP_PLL3_SHIFT                8
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_RETRY_TIMES_CFG_DP_PLL3_MASK                 0x00000700 /* pll_retry_times_cfg_dp_pll3, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_EN_DP_PLL3_SHIFT                         11
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_FSM_EN_DP_PLL3_MASK                          0x00000800 /* pll_fsm_en_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_CFG_RSV0_DP_PLL3_SHIFT                       12
#define HSS1_CRG_PLL_VOTE_CFG_DP_PLL3_PLL_CFG_RSV0_DP_PLL3_MASK                        0xfffff000 /* pll_cfg_rsv0_dp_pll3, RW, 20 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3            0x3410
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_EN_DP_PLL3_SHIFT                0
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_EN_DP_PLL3_MASK                 0x00000001 /* pll_press_test_en_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_TIMES_DP_PLL3_SHIFT             1
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_PRESS_TEST_TIMES_DP_PLL3_MASK              0x01fffffe /* pll_press_test_times_dp_pll3, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_CFG_RSV1_DP_PLL3_SHIFT                     25
#define HSS1_CRG_PLL_PRESS_TEST_DP_PLL3_PLL_CFG_RSV1_DP_PLL3_MASK                      0xfe000000 /* pll_cfg_rsv1_dp_pll3, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3          0x3420
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_ERR_BOOT_CNT_DP_PLL3_SHIFT                   0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_ERR_BOOT_CNT_DP_PLL3_MASK                    0x00ffffff /* err_boot_cnt_dp_pll3, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_PRESS_TEST_END_DP_PLL3_SHIFT                 24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DP_PLL3_PRESS_TEST_END_DP_PLL3_MASK                  0x01000000 /* press_test_end_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3             0x3430
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_HW_VOTE_MASK_DP_PLL3_SHIFT                  0
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_HW_VOTE_MASK_DP_PLL3_MASK                   0x000000ff /* pll_hw_vote_mask_dp_pll3, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_SFT_VOTE_MASK_DP_PLL3_SHIFT                 8
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_SFT_VOTE_MASK_DP_PLL3_MASK                  0x0000ff00 /* pll_sft_vote_mask_dp_pll3, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_CFG_RSV2_DP_PLL3_SHIFT                      16
#define HSS1_CRG_PLL_VOTE_MASK_DP_PLL3_PLL_CFG_RSV2_DP_PLL3_MASK                       0xffff0000 /* pll_cfg_rsv2_dp_pll3, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3               0x3440
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3_PLL_VOTE_EN_DP_PLL3_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_EN_DP_PLL3_PLL_VOTE_EN_DP_PLL3_MASK                          0x000000ff /* pll_vote_en_dp_pll3, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3           0x3450
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3_PLL_VOTE_BYPASS_DP_PLL3_SHIFT                 0
#define HSS1_CRG_PLL_VOTE_BYPASS_DP_PLL3_PLL_VOTE_BYPASS_DP_PLL3_MASK                  0x000000ff /* pll_vote_bypass_dp_pll3, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3               0x3460
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3_PLL_VOTE_GT_DP_PLL3_SHIFT                         0
#define HSS1_CRG_PLL_VOTE_GT_DP_PLL3_PLL_VOTE_GT_DP_PLL3_MASK                          0x000000ff /* pll_vote_gt_dp_pll3, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3                 0x3470
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_EN_DP_PLL3_SHIFT                                0
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_EN_DP_PLL3_MASK                                 0x00000001 /* pll_en_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_BYPASS_DP_PLL3_SHIFT                            1
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_BYPASS_DP_PLL3_MASK                             0x00000002 /* pll_bypass_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_REFDIV_DP_PLL3_SHIFT                            2
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_REFDIV_DP_PLL3_MASK                             0x000000fc /* pll_refdiv_dp_pll3, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_FBDIV_DP_PLL3_SHIFT                             8
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_FBDIV_DP_PLL3_MASK                              0x0003ff00 /* pll_fbdiv_dp_pll3, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_POSTDIV_DP_PLL3_SHIFT                           18
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_POSTDIV_DP_PLL3_MASK                            0x001c0000 /* pll_postdiv_dp_pll3, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_VALID_DP_PLL3_SHIFT                         21
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_VALID_DP_PLL3_MASK                          0x00200000 /* pll_cfg_valid_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_GT_DP_PLL3_SHIFT                                22
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_GT_DP_PLL3_MASK                                 0x00400000 /* pll_gt_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_RSV3_DP_PLL3_SHIFT                          23
#define HSS1_CRG_PLL_CTRL0_DP_PLL3_PLL_CFG_RSV3_DP_PLL3_MASK                           0xff800000 /* pll_cfg_rsv3_dp_pll3, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL3                 0x3480
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_FRAC_DP_PLL3_SHIFT                              0
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_FRAC_DP_PLL3_MASK                               0x00ffffff /* pll_frac_dp_pll3, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DSMEN_DP_PLL3_SHIFT                             24
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DSMEN_DP_PLL3_MASK                              0x01000000 /* pll_dsmen_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DACEN_DP_PLL3_SHIFT                             25
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_DACEN_DP_PLL3_MASK                              0x02000000 /* pll_dacen_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_CFG_RSV4_DP_PLL3_SHIFT                          26
#define HSS1_CRG_PLL_CTRL1_DP_PLL3_PLL_CFG_RSV4_DP_PLL3_MASK                           0xfc000000 /* pll_cfg_rsv4_dp_pll3, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3                 0x3490
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALBYP_DP_PLL3_SHIFT                      0
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALBYP_DP_PLL3_MASK                       0x00000001 /* pll_offsetcalbyp_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALCNT_DP_PLL3_SHIFT                      1
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALCNT_DP_PLL3_MASK                       0x0000000e /* pll_offsetcalcnt_dp_pll3, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALEN_DP_PLL3_SHIFT                       4
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALEN_DP_PLL3_MASK                        0x00000010 /* pll_offsetcalen_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALIN_DP_PLL3_SHIFT                       5
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETCALIN_DP_PLL3_MASK                        0x0001ffe0 /* pll_offsetcalin_dp_pll3, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETFASTCAL_DP_PLL3_SHIFT                     17
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_OFFSETFASTCAL_DP_PLL3_MASK                      0x00020000 /* pll_offsetfastcal_dp_pll3, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_CFG_RSV5_DP_PLL3_SHIFT                          18
#define HSS1_CRG_PLL_DEBUG_DP_PLL3_PLL_CFG_RSV5_DP_PLL3_MASK                           0xfffc0000 /* pll_cfg_rsv5_dp_pll3, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3           0x34a0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_EN_STATE_DP_PLL3_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_EN_STATE_DP_PLL3_MASK                     0x00000001 /* pll_en_state_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALOUT_DP_PLL3_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALOUT_DP_PLL3_MASK                     0x00001ffe /* offsetcalout_dp_pll3, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALLOCK_DP_PLL3_SHIFT                   13
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_OFFSETCALLOCK_DP_PLL3_MASK                    0x00002000 /* offsetcallock_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_FSM_CUR_STATE_DP_PLL3_SHIFT               14
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_FSM_CUR_STATE_DP_PLL3_MASK                0x0003c000 /* pll_fsm_cur_state_dp_pll3, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_RETRY_TIMES_CNT_DP_PLL3_SHIFT             18
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_PLL_RETRY_TIMES_CNT_DP_PLL3_MASK              0x001c0000 /* pll_retry_times_cnt_dp_pll3, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_ST_CLK_PLL_DP_PLL3_SHIFT                      21
#define HSS1_CRG_PLL_DEBUG_STATE_DP_PLL3_ST_CLK_PLL_DP_PLL3_MASK                       0x00200000 /* st_clk_pll_dp_pll3, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0             0x3500
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_BYPASS_DSI_PLL0_SHIFT                   0
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_BYPASS_DSI_PLL0_MASK                    0x00000001 /* pll_fsm_bypass_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_LOCK_TIMEOUT_DSI_PLL0_SHIFT                 1
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_LOCK_TIMEOUT_DSI_PLL0_MASK                  0x000000fe /* pll_lock_timeout_dsi_pll0, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_RETRY_TIMES_CFG_DSI_PLL0_SHIFT              8
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_RETRY_TIMES_CFG_DSI_PLL0_MASK               0x00000700 /* pll_retry_times_cfg_dsi_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_EN_DSI_PLL0_SHIFT                       11
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_FSM_EN_DSI_PLL0_MASK                        0x00000800 /* pll_fsm_en_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_CFG_RSV0_DSI_PLL0_SHIFT                     12
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL0_PLL_CFG_RSV0_DSI_PLL0_MASK                      0xfffff000 /* pll_cfg_rsv0_dsi_pll0, RW, 20 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0           0x3510
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_EN_DSI_PLL0_SHIFT              0
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_EN_DSI_PLL0_MASK               0x00000001 /* pll_press_test_en_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_TIMES_DSI_PLL0_SHIFT           1
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_PRESS_TEST_TIMES_DSI_PLL0_MASK            0x01fffffe /* pll_press_test_times_dsi_pll0, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_CFG_RSV1_DSI_PLL0_SHIFT                   25
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL0_PLL_CFG_RSV1_DSI_PLL0_MASK                    0xfe000000 /* pll_cfg_rsv1_dsi_pll0, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0         0x3520
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_ERR_BOOT_CNT_DSI_PLL0_SHIFT                 0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_ERR_BOOT_CNT_DSI_PLL0_MASK                  0x00ffffff /* err_boot_cnt_dsi_pll0, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_PRESS_TEST_END_DSI_PLL0_SHIFT               24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL0_PRESS_TEST_END_DSI_PLL0_MASK                0x01000000 /* press_test_end_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0            0x3530
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_HW_VOTE_MASK_DSI_PLL0_SHIFT                0
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_HW_VOTE_MASK_DSI_PLL0_MASK                 0x000000ff /* pll_hw_vote_mask_dsi_pll0, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_SFT_VOTE_MASK_DSI_PLL0_SHIFT               8
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_SFT_VOTE_MASK_DSI_PLL0_MASK                0x0000ff00 /* pll_sft_vote_mask_dsi_pll0, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_CFG_RSV2_DSI_PLL0_SHIFT                    16
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL0_PLL_CFG_RSV2_DSI_PLL0_MASK                     0xffff0000 /* pll_cfg_rsv2_dsi_pll0, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0              0x3540
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0_PLL_VOTE_EN_DSI_PLL0_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL0_PLL_VOTE_EN_DSI_PLL0_MASK                        0x000000ff /* pll_vote_en_dsi_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0          0x3550
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0_PLL_VOTE_BYPASS_DSI_PLL0_SHIFT               0
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL0_PLL_VOTE_BYPASS_DSI_PLL0_MASK                0x000000ff /* pll_vote_bypass_dsi_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0              0x3560
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0_PLL_VOTE_GT_DSI_PLL0_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL0_PLL_VOTE_GT_DSI_PLL0_MASK                        0x000000ff /* pll_vote_gt_dsi_pll0, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0                0x3570
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_EN_DSI_PLL0_SHIFT                              0
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_EN_DSI_PLL0_MASK                               0x00000001 /* pll_en_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_BYPASS_DSI_PLL0_SHIFT                          1
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_BYPASS_DSI_PLL0_MASK                           0x00000002 /* pll_bypass_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_REFDIV_DSI_PLL0_SHIFT                          2
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_REFDIV_DSI_PLL0_MASK                           0x000000fc /* pll_refdiv_dsi_pll0, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_FBDIV_DSI_PLL0_SHIFT                           8
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_FBDIV_DSI_PLL0_MASK                            0x0003ff00 /* pll_fbdiv_dsi_pll0, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_POSTDIV_DSI_PLL0_SHIFT                         18
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_POSTDIV_DSI_PLL0_MASK                          0x001c0000 /* pll_postdiv_dsi_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_VALID_DSI_PLL0_SHIFT                       21
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_VALID_DSI_PLL0_MASK                        0x00200000 /* pll_cfg_valid_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_GT_DSI_PLL0_SHIFT                              22
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_GT_DSI_PLL0_MASK                               0x00400000 /* pll_gt_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_RSV3_DSI_PLL0_SHIFT                        23
#define HSS1_CRG_PLL_CTRL0_DSI_PLL0_PLL_CFG_RSV3_DSI_PLL0_MASK                         0xff800000 /* pll_cfg_rsv3_dsi_pll0, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0                0x3580
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_FRAC_DSI_PLL0_SHIFT                            0
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_FRAC_DSI_PLL0_MASK                             0x00ffffff /* pll_frac_dsi_pll0, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DSMEN_DSI_PLL0_SHIFT                           24
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DSMEN_DSI_PLL0_MASK                            0x01000000 /* pll_dsmen_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DACEN_DSI_PLL0_SHIFT                           25
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_DACEN_DSI_PLL0_MASK                            0x02000000 /* pll_dacen_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_CFG_RSV4_DSI_PLL0_SHIFT                        26
#define HSS1_CRG_PLL_CTRL1_DSI_PLL0_PLL_CFG_RSV4_DSI_PLL0_MASK                         0xfc000000 /* pll_cfg_rsv4_dsi_pll0, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0                0x3590
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALBYP_DSI_PLL0_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALBYP_DSI_PLL0_MASK                     0x00000001 /* pll_offsetcalbyp_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALCNT_DSI_PLL0_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALCNT_DSI_PLL0_MASK                     0x0000000e /* pll_offsetcalcnt_dsi_pll0, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALEN_DSI_PLL0_SHIFT                     4
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALEN_DSI_PLL0_MASK                      0x00000010 /* pll_offsetcalen_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALIN_DSI_PLL0_SHIFT                     5
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETCALIN_DSI_PLL0_MASK                      0x0001ffe0 /* pll_offsetcalin_dsi_pll0, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETFASTCAL_DSI_PLL0_SHIFT                   17
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_OFFSETFASTCAL_DSI_PLL0_MASK                    0x00020000 /* pll_offsetfastcal_dsi_pll0, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_CFG_RSV5_DSI_PLL0_SHIFT                        18
#define HSS1_CRG_PLL_DEBUG_DSI_PLL0_PLL_CFG_RSV5_DSI_PLL0_MASK                         0xfffc0000 /* pll_cfg_rsv5_dsi_pll0, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0          0x35a0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_EN_STATE_DSI_PLL0_SHIFT                  0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_EN_STATE_DSI_PLL0_MASK                   0x00000001 /* pll_en_state_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALOUT_DSI_PLL0_SHIFT                  1
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALOUT_DSI_PLL0_MASK                   0x00001ffe /* offsetcalout_dsi_pll0, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALLOCK_DSI_PLL0_SHIFT                 13
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_OFFSETCALLOCK_DSI_PLL0_MASK                  0x00002000 /* offsetcallock_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_FSM_CUR_STATE_DSI_PLL0_SHIFT             14
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_FSM_CUR_STATE_DSI_PLL0_MASK              0x0003c000 /* pll_fsm_cur_state_dsi_pll0, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_RETRY_TIMES_CNT_DSI_PLL0_SHIFT           18
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_PLL_RETRY_TIMES_CNT_DSI_PLL0_MASK            0x001c0000 /* pll_retry_times_cnt_dsi_pll0, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_ST_CLK_PLL_DSI_PLL0_SHIFT                    21
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL0_ST_CLK_PLL_DSI_PLL0_MASK                     0x00200000 /* st_clk_pll_dsi_pll0, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1             0x3600
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_BYPASS_DSI_PLL1_SHIFT                   0
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_BYPASS_DSI_PLL1_MASK                    0x00000001 /* pll_fsm_bypass_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_LOCK_TIMEOUT_DSI_PLL1_SHIFT                 1
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_LOCK_TIMEOUT_DSI_PLL1_MASK                  0x000000fe /* pll_lock_timeout_dsi_pll1, RW, 7 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_RETRY_TIMES_CFG_DSI_PLL1_SHIFT              8
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_RETRY_TIMES_CFG_DSI_PLL1_MASK               0x00000700 /* pll_retry_times_cfg_dsi_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_EN_DSI_PLL1_SHIFT                       11
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_FSM_EN_DSI_PLL1_MASK                        0x00000800 /* pll_fsm_en_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_CFG_RSV0_DSI_PLL1_SHIFT                     12
#define HSS1_CRG_PLL_VOTE_CFG_DSI_PLL1_PLL_CFG_RSV0_DSI_PLL1_MASK                      0xfffff000 /* pll_cfg_rsv0_dsi_pll1, RW, 20 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1           0x3610
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_EN_DSI_PLL1_SHIFT              0
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_EN_DSI_PLL1_MASK               0x00000001 /* pll_press_test_en_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_TIMES_DSI_PLL1_SHIFT           1
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_PRESS_TEST_TIMES_DSI_PLL1_MASK            0x01fffffe /* pll_press_test_times_dsi_pll1, RW, 24 bit */
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_CFG_RSV1_DSI_PLL1_SHIFT                   25
#define HSS1_CRG_PLL_PRESS_TEST_DSI_PLL1_PLL_CFG_RSV1_DSI_PLL1_MASK                    0xfe000000 /* pll_cfg_rsv1_dsi_pll1, RW, 7 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1         0x3620
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_ERR_BOOT_CNT_DSI_PLL1_SHIFT                 0
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_ERR_BOOT_CNT_DSI_PLL1_MASK                  0x00ffffff /* err_boot_cnt_dsi_pll1, RO, 24 bit */
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_PRESS_TEST_END_DSI_PLL1_SHIFT               24
#define HSS1_CRG_PLL_ERR_BOOT_CNT_DSI_PLL1_PRESS_TEST_END_DSI_PLL1_MASK                0x01000000 /* press_test_end_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1            0x3630
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_HW_VOTE_MASK_DSI_PLL1_SHIFT                0
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_HW_VOTE_MASK_DSI_PLL1_MASK                 0x000000ff /* pll_hw_vote_mask_dsi_pll1, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_SFT_VOTE_MASK_DSI_PLL1_SHIFT               8
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_SFT_VOTE_MASK_DSI_PLL1_MASK                0x0000ff00 /* pll_sft_vote_mask_dsi_pll1, RW, 8 bit */
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_CFG_RSV2_DSI_PLL1_SHIFT                    16
#define HSS1_CRG_PLL_VOTE_MASK_DSI_PLL1_PLL_CFG_RSV2_DSI_PLL1_MASK                     0xffff0000 /* pll_cfg_rsv2_dsi_pll1, RW, 16 bit */
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1              0x3640
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1_PLL_VOTE_EN_DSI_PLL1_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_EN_DSI_PLL1_PLL_VOTE_EN_DSI_PLL1_MASK                        0x000000ff /* pll_vote_en_dsi_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1          0x3650
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1_PLL_VOTE_BYPASS_DSI_PLL1_SHIFT               0
#define HSS1_CRG_PLL_VOTE_BYPASS_DSI_PLL1_PLL_VOTE_BYPASS_DSI_PLL1_MASK                0x000000ff /* pll_vote_bypass_dsi_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1              0x3660
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1_PLL_VOTE_GT_DSI_PLL1_SHIFT                       0
#define HSS1_CRG_PLL_VOTE_GT_DSI_PLL1_PLL_VOTE_GT_DSI_PLL1_MASK                        0x000000ff /* pll_vote_gt_dsi_pll1, BMRW, 8 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1                0x3670
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_EN_DSI_PLL1_SHIFT                              0
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_EN_DSI_PLL1_MASK                               0x00000001 /* pll_en_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_BYPASS_DSI_PLL1_SHIFT                          1
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_BYPASS_DSI_PLL1_MASK                           0x00000002 /* pll_bypass_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_REFDIV_DSI_PLL1_SHIFT                          2
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_REFDIV_DSI_PLL1_MASK                           0x000000fc /* pll_refdiv_dsi_pll1, RW, 6 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_FBDIV_DSI_PLL1_SHIFT                           8
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_FBDIV_DSI_PLL1_MASK                            0x0003ff00 /* pll_fbdiv_dsi_pll1, RW, 10 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_POSTDIV_DSI_PLL1_SHIFT                         18
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_POSTDIV_DSI_PLL1_MASK                          0x001c0000 /* pll_postdiv_dsi_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_VALID_DSI_PLL1_SHIFT                       21
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_VALID_DSI_PLL1_MASK                        0x00200000 /* pll_cfg_valid_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_GT_DSI_PLL1_SHIFT                              22
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_GT_DSI_PLL1_MASK                               0x00400000 /* pll_gt_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_RSV3_DSI_PLL1_SHIFT                        23
#define HSS1_CRG_PLL_CTRL0_DSI_PLL1_PLL_CFG_RSV3_DSI_PLL1_MASK                         0xff800000 /* pll_cfg_rsv3_dsi_pll1, RW, 9 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1                0x3680
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_FRAC_DSI_PLL1_SHIFT                            0
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_FRAC_DSI_PLL1_MASK                             0x00ffffff /* pll_frac_dsi_pll1, RW, 24 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DSMEN_DSI_PLL1_SHIFT                           24
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DSMEN_DSI_PLL1_MASK                            0x01000000 /* pll_dsmen_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DACEN_DSI_PLL1_SHIFT                           25
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_DACEN_DSI_PLL1_MASK                            0x02000000 /* pll_dacen_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_CFG_RSV4_DSI_PLL1_SHIFT                        26
#define HSS1_CRG_PLL_CTRL1_DSI_PLL1_PLL_CFG_RSV4_DSI_PLL1_MASK                         0xfc000000 /* pll_cfg_rsv4_dsi_pll1, RW, 6 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1                0x3690
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALBYP_DSI_PLL1_SHIFT                    0
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALBYP_DSI_PLL1_MASK                     0x00000001 /* pll_offsetcalbyp_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALCNT_DSI_PLL1_SHIFT                    1
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALCNT_DSI_PLL1_MASK                     0x0000000e /* pll_offsetcalcnt_dsi_pll1, RW, 3 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALEN_DSI_PLL1_SHIFT                     4
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALEN_DSI_PLL1_MASK                      0x00000010 /* pll_offsetcalen_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALIN_DSI_PLL1_SHIFT                     5
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETCALIN_DSI_PLL1_MASK                      0x0001ffe0 /* pll_offsetcalin_dsi_pll1, RW, 12 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETFASTCAL_DSI_PLL1_SHIFT                   17
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_OFFSETFASTCAL_DSI_PLL1_MASK                    0x00020000 /* pll_offsetfastcal_dsi_pll1, RW, 1 bit */
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_CFG_RSV5_DSI_PLL1_SHIFT                        18
#define HSS1_CRG_PLL_DEBUG_DSI_PLL1_PLL_CFG_RSV5_DSI_PLL1_MASK                         0xfffc0000 /* pll_cfg_rsv5_dsi_pll1, RW, 14 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1          0x36a0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_EN_STATE_DSI_PLL1_SHIFT                  0
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_EN_STATE_DSI_PLL1_MASK                   0x00000001 /* pll_en_state_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALOUT_DSI_PLL1_SHIFT                  1
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALOUT_DSI_PLL1_MASK                   0x00001ffe /* offsetcalout_dsi_pll1, RO, 12 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALLOCK_DSI_PLL1_SHIFT                 13
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_OFFSETCALLOCK_DSI_PLL1_MASK                  0x00002000 /* offsetcallock_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_FSM_CUR_STATE_DSI_PLL1_SHIFT             14
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_FSM_CUR_STATE_DSI_PLL1_MASK              0x0003c000 /* pll_fsm_cur_state_dsi_pll1, RO, 4 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_RETRY_TIMES_CNT_DSI_PLL1_SHIFT           18
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_PLL_RETRY_TIMES_CNT_DSI_PLL1_MASK            0x001c0000 /* pll_retry_times_cnt_dsi_pll1, RO, 3 bit */
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_ST_CLK_PLL_DSI_PLL1_SHIFT                    21
#define HSS1_CRG_PLL_DEBUG_STATE_DSI_PLL1_ST_CLK_PLL_DSI_PLL1_MASK                     0x00200000 /* st_clk_pll_dsi_pll1, RO, 1 bit */
#define HSS1_CRG_VERSION                           0x3ffc


/**
  * @union       hss1_crg_clkgt0_set_t
  * @address     0x0000
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1; /* NA, Reserved */
        unsigned int gt_clk_hss1_noc_ufs             :  1; /* W1S, reset: 0x1, clk_hss1_noc_ufs时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_clk_hss1_noc_usb             :  1; /* W1S, reset: 0x1, clk_hss1_noc_usb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_clk_hss1_noc_esm             :  1; /* W1S, reset: 0x1, clk_hss1_noc_esm时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_clk_ufs_core                 :  1; /* W1S, reset: 0x1, clk_ufs_core时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_pclk_ufs_apb                 :  1; /* W1S, reset: 0x1, pclk_ufs_apb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_clk_ufs_mphy_cfg             :  1; /* W1S, reset: 0x1, clk_ufs_mphy_cfg时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_pclk_ufs_perf_stat           :  1; /* W1S, reset: 0x0, ufs_perf_stat配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_hss1_sctrl              :  1; /* W1S, reset: 0x1, pclk_hss1_sctrl时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 set */
        unsigned int gt_pclk_usb_combophy_sram       :  1; /* W1S, reset: 0x0, pclk_usb_combophy_sram时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_combophy_apb0       :  1; /* W1S, reset: 0x0, pclk_usb_combophy_apb0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_combophy_apb1       :  1; /* W1S, reset: 0x0, pclk_usb_combophy_apb1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_combophy_tca        :  1; /* W1S, reset: 0x0, pclk_usb_combophy_tca时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_eusb_abrg_slv           :  1; /* W1S, reset: 0x0, pclk_eusb_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1; /* W1S, reset: 0x0, pclk_usb_subsys_sctrl_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_eusb_apb            :  1; /* W1S, reset: 0x0, pclk_usb_eusb_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_usb_bus_early            :  1; /* W1S, reset: 0x0, clk_usb_bus_early时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_usb_combophy_fw          :  1; /* W1S, reset: 0x0, clk_usb_combophy_fw时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_usb_ref_alt              :  1; /* W1S, reset: 0x0, usb_ref_alt时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_usb_eusb_ref             :  1; /* W1S, reset: 0x0, usb_eusb_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_usb_controller_ref       :  1; /* W1S, reset: 0x0, usb_controller_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usb_perf_stat           :  1; /* W1S, reset: 0x0, usb_perfstat apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_usbctrl_tpc             :  1; /* W1S, reset: 0x0, usbctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_dptx_controller_apb0    :  1; /* W1S, reset: 0x0, dptx_controller_apb0配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1; /* W1S, reset: 0x0, dptx_sctrl_apb1配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_dptx_messagebus         :  1; /* W1S, reset: 0x0, pclk_dptx_messagebus时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dptx_controller_aux16mhz :  1; /* W1S, reset: 0x0, clk_dptx_controller_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1; /* W1S, reset: 0x0, clk_dptx_esm_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int reserved_1                      :  4; /* NA, reserved */
    } reg;
} hss1_crg_clkgt0_set_t;
/**
  * @union       hss1_crg_clkgt0_clr_t
  * @address     0x0004
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1; /* NA, Reserved */
        unsigned int gt_clk_hss1_noc_ufs             :  1; /* W1C, reset: 0x1, clk_hss1_noc_ufs时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_clk_hss1_noc_usb             :  1; /* W1C, reset: 0x1, clk_hss1_noc_usb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_clk_hss1_noc_esm             :  1; /* W1C, reset: 0x1, clk_hss1_noc_esm时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_clk_ufs_core                 :  1; /* W1C, reset: 0x1, clk_ufs_core时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_pclk_ufs_apb                 :  1; /* W1C, reset: 0x1, pclk_ufs_apb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_clk_ufs_mphy_cfg             :  1; /* W1C, reset: 0x1, clk_ufs_mphy_cfg时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_pclk_ufs_perf_stat           :  1; /* W1C, reset: 0x0, ufs_perf_stat配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_hss1_sctrl              :  1; /* W1C, reset: 0x1, pclk_hss1_sctrl时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), write 1 clear */
        unsigned int gt_pclk_usb_combophy_sram       :  1; /* W1C, reset: 0x0, pclk_usb_combophy_sram时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_combophy_apb0       :  1; /* W1C, reset: 0x0, pclk_usb_combophy_apb0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_combophy_apb1       :  1; /* W1C, reset: 0x0, pclk_usb_combophy_apb1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_combophy_tca        :  1; /* W1C, reset: 0x0, pclk_usb_combophy_tca时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_eusb_abrg_slv           :  1; /* W1C, reset: 0x0, pclk_eusb_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1; /* W1C, reset: 0x0, pclk_usb_subsys_sctrl_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_eusb_apb            :  1; /* W1C, reset: 0x0, pclk_usb_eusb_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_usb_bus_early            :  1; /* W1C, reset: 0x0, clk_usb_bus_early时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_usb_combophy_fw          :  1; /* W1C, reset: 0x0, clk_usb_combophy_fw时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_usb_ref_alt              :  1; /* W1C, reset: 0x0, usb_ref_alt时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_usb_eusb_ref             :  1; /* W1C, reset: 0x0, usb_eusb_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_usb_controller_ref       :  1; /* W1C, reset: 0x0, usb_controller_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usb_perf_stat           :  1; /* W1C, reset: 0x0, usb_perfstat apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_usbctrl_tpc             :  1; /* W1C, reset: 0x0, usbctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_dptx_controller_apb0    :  1; /* W1C, reset: 0x0, dptx_controller_apb0配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1; /* W1C, reset: 0x0, dptx_sctrl_apb1配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_dptx_messagebus         :  1; /* W1C, reset: 0x0, pclk_dptx_messagebus时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dptx_controller_aux16mhz :  1; /* W1C, reset: 0x0, clk_dptx_controller_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1; /* W1C, reset: 0x0, clk_dptx_esm_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int reserved_1                      :  4; /* NA, reserved */
    } reg;
} hss1_crg_clkgt0_clr_t;
/**
  * @union       hss1_crg_clkgt0_read_t
  * @address     0x0008
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1; /* NA, Reserved */
        unsigned int gt_clk_hss1_noc_ufs             :  1; /* RO, reset: 0x1, clk_hss1_noc_ufs时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_clk_hss1_noc_usb             :  1; /* RO, reset: 0x1, clk_hss1_noc_usb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_clk_hss1_noc_esm             :  1; /* RO, reset: 0x1, clk_hss1_noc_esm时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_clk_ufs_core                 :  1; /* RO, reset: 0x1, clk_ufs_core时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_pclk_ufs_apb                 :  1; /* RO, reset: 0x1, pclk_ufs_apb时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_clk_ufs_mphy_cfg             :  1; /* RO, reset: 0x1, clk_ufs_mphy_cfg时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_pclk_ufs_perf_stat           :  1; /* RO, reset: 0x0, ufs_perf_stat配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_hss1_sctrl              :  1; /* RO, reset: 0x1, pclk_hss1_sctrl时钟门控使能:\n1'b0:关钟\n1'b1:开钟(default), read addr */
        unsigned int gt_pclk_usb_combophy_sram       :  1; /* RO, reset: 0x0, pclk_usb_combophy_sram时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_combophy_apb0       :  1; /* RO, reset: 0x0, pclk_usb_combophy_apb0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_combophy_apb1       :  1; /* RO, reset: 0x0, pclk_usb_combophy_apb1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_combophy_tca        :  1; /* RO, reset: 0x0, pclk_usb_combophy_tca时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_eusb_abrg_slv           :  1; /* RO, reset: 0x0, pclk_eusb_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_subsys_sctrl_apb    :  1; /* RO, reset: 0x0, pclk_usb_subsys_sctrl_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_eusb_apb            :  1; /* RO, reset: 0x0, pclk_usb_eusb_apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_usb_bus_early            :  1; /* RO, reset: 0x0, clk_usb_bus_early时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_usb_combophy_fw          :  1; /* RO, reset: 0x0, clk_usb_combophy_fw时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_usb_ref_alt              :  1; /* RO, reset: 0x0, usb_ref_alt时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_usb_eusb_ref             :  1; /* RO, reset: 0x0, usb_eusb_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_usb_controller_ref       :  1; /* RO, reset: 0x0, usb_controller_ref时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usb_perf_stat           :  1; /* RO, reset: 0x0, usb_perfstat apb时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_usbctrl_tpc             :  1; /* RO, reset: 0x0, usbctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_dptx_controller_apb0    :  1; /* RO, reset: 0x0, dptx_controller_apb0配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_dptx_sctrl_apb1         :  1; /* RO, reset: 0x0, dptx_sctrl_apb1配置时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_dptx_messagebus         :  1; /* RO, reset: 0x0, pclk_dptx_messagebus时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dptx_controller_aux16mhz :  1; /* RO, reset: 0x0, clk_dptx_controller_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dptx_esm_aux16mhz        :  1; /* RO, reset: 0x0, clk_dptx_esm_aux16mhz时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int reserved_1                      :  4; /* NA, reserved */
    } reg;
} hss1_crg_clkgt0_read_t;
/**
  * @union       hss1_crg_clkst0_t
  * @address     0x000c
  * @brief       gate state
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                      :  1; /* NA, Reserved */
        unsigned int st_clk_hss1_noc_ufs             :  1; /* RO, reset: 0x1, clk_hss1_noc_ufs时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_clk_hss1_noc_usb             :  1; /* RO, reset: 0x1, clk_hss1_noc_usb时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_clk_hss1_noc_esm             :  1; /* RO, reset: 0x1, clk_hss1_noc_esm时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_clk_ufs_core                 :  1; /* RO, reset: 0x1, clk_ufs_core时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_pclk_ufs_apb                 :  1; /* RO, reset: 0x1, pclk_ufs_apb时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_clk_ufs_mphy_cfg             :  1; /* RO, reset: 0x1, clk_ufs_mphy_cfg时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_pclk_ufs_perf_stat           :  1; /* RO, reset: 0x0, ufs_perf_stat配置时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_hss1_sctrl              :  1; /* RO, reset: 0x1, pclk_hss1_sctrl时钟门控状态上报:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int st_pclk_usb_combophy_sram       :  1; /* RO, reset: 0x0, pclk_usb_combophy_sram时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_combophy_apb0       :  1; /* RO, reset: 0x0, pclk_usb_combophy_apb0时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_combophy_apb1       :  1; /* RO, reset: 0x0, pclk_usb_combophy_apb1时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_combophy_tca        :  1; /* RO, reset: 0x0, pclk_usb_combophy_tca时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_eusb_abrg_slv           :  1; /* RO, reset: 0x0, pclk_eusb_abrg_slv时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_subsys_sctrl_apb    :  1; /* RO, reset: 0x0, pclk_usb_subsys_sctrl_apb时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_eusb_apb            :  1; /* RO, reset: 0x0, pclk_usb_eusb_apb时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_usb_bus_early            :  1; /* RO, reset: 0x0, clk_usb_bus_early时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_usb_combophy_fw          :  1; /* RO, reset: 0x0, clk_usb_combophy_fw时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_usb_ref_alt              :  1; /* RO, reset: 0x0, usb_ref_alt时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_usb_eusb_ref             :  1; /* RO, reset: 0x0, usb_eusb_ref时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_usb_controller_ref       :  1; /* RO, reset: 0x0, usb_controller_ref时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usb_perf_stat           :  1; /* RO, reset: 0x0, usb_perfstat apb时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_usbctrl_tpc             :  1; /* RO, reset: 0x0, usbctrl_tpc时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_dptx_controller_apb0    :  1; /* RO, reset: 0x0, dptx_controller_apb0配置时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_dptx_sctrl_apb1         :  1; /* RO, reset: 0x0, dptx_sctrl_apb1配置时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_dptx_messagebus         :  1; /* RO, reset: 0x0, pclk_dptx_messagebus时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dptx_controller_aux16mhz :  1; /* RO, reset: 0x0, clk_dptx_controller_aux16mhz时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dptx_esm_aux16mhz        :  1; /* RO, reset: 0x0, clk_dptx_esm_aux16mhz时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int reserved_1                      :  4; /* NA, reserved */
    } reg;
} hss1_crg_clkst0_t;
/**
  * @union       hss1_crg_clkgt1_set_t
  * @address     0x0010
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1; /* W1S, reset: 0x0, clk_hss12dpu_dp_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1; /* W1S, reset: 0x0, clk_hss12dpu_dp_ip1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1; /* W1S, reset: 0x0, clk_hss12dpu_dp_ipi2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1; /* W1S, reset: 0x0, clk_hss12dpu_dp_ipi3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1; /* W1S, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1; /* W1S, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_ref_cdphy         :  1; /* W1S, reset: 0x0, clk_ref_cdphy时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_ufsctrl_tpc      :  1; /* W1S, reset: 0x0, pclk_ufsctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_ufs_ela           :  1; /* W1S, reset: 0x0, clk_ufs_ela时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} hss1_crg_clkgt1_set_t;
/**
  * @union       hss1_crg_clkgt1_clr_t
  * @address     0x0014
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1; /* W1C, reset: 0x0, clk_hss12dpu_dp_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1; /* W1C, reset: 0x0, clk_hss12dpu_dp_ip1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1; /* W1C, reset: 0x0, clk_hss12dpu_dp_ipi2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1; /* W1C, reset: 0x0, clk_hss12dpu_dp_ipi3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1; /* W1C, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1; /* W1C, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_ref_cdphy         :  1; /* W1C, reset: 0x0, clk_ref_cdphy时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_ufsctrl_tpc      :  1; /* W1C, reset: 0x0, pclk_ufsctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_ufs_ela           :  1; /* W1C, reset: 0x0, clk_ufs_ela时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} hss1_crg_clkgt1_clr_t;
/**
  * @union       hss1_crg_clkgt1_read_t
  * @address     0x0018
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_hss12dpu_dp_ipi0  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_hss12dpu_dp_ipi1  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ip1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_hss12dpu_dp_ipi2  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_hss12dpu_dp_ipi3  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_hss12dpu_dsi_ipi0 :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_hss12dpu_dsi_ipi1 :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_ref_cdphy         :  1; /* RO, reset: 0x0, clk_ref_cdphy时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_ufsctrl_tpc      :  1; /* RO, reset: 0x0, pclk_ufsctrl_tpc时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_ufs_ela           :  1; /* RO, reset: 0x0, clk_ufs_ela时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} hss1_crg_clkgt1_read_t;
/**
  * @union       hss1_crg_clkst1_t
  * @address     0x001c
  * @brief       GATE STATE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_hss12dpu_dp_ipi0  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi0时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_hss12dpu_dp_ipi1  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ip1时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_hss12dpu_dp_ipi2  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi2时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_hss12dpu_dp_ipi3  :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi3时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_hss12dpu_dsi_ipi0 :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_hss12dpu_dsi_ipi1 :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_ref_cdphy         :  1; /* RO, reset: 0x0, clk_ref_cdphy时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_ufsctrl_tpc      :  1; /* RO, reset: 0x0, pclk_ufsctrl_tpc时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_ufs_ela           :  1; /* RO, reset: 0x0, clk_ufs_ela时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} hss1_crg_clkst1_t;
/**
  * @union       hss1_crg_rst0_set_t
  * @address     0x0020
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1; /* W1S, reset: 0x1, reset_hss1_sctrl_n软复位:\n1'b0:复位\n1'b1:解复位(default), write 1 set */
        unsigned int ip_rst_usb_glb_n               :  1; /* W1S, reset: 0x0, reset_usb_glb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_combophy_sram_n    :  1; /* W1S, reset: 0x0, preset_usb_combophy_sram_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_combophy_apb0_n    :  1; /* W1S, reset: 0x0, preset_usb_combophy_apb0_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_combophy_apb1_n    :  1; /* W1S, reset: 0x0, preset_usb_combophy_apb1_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_combophy_tca_n     :  1; /* W1S, reset: 0x0, preset_usb_combophy_tca_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_eusb_apb_n         :  1; /* W1S, reset: 0x0, preset_usb_eusb_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1; /* W1S, reset: 0x0, preset_usb_subsys_sctrl_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dptx_vcc_n              :  1; /* W1S, reset: 0x0, reset_dptx_vcc_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_dptx_sctrl_n           :  1; /* W1S, reset: 0x0, preset_dptx_sctrl_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_prst_dptx_trng_n            :  1; /* W1S, reset: 0x0, preset_dptx_trng_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_ufs_ela_n               :  1; /* W1S, reset: 0x0, reset_ufs_ela_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int reserved_0                     : 20; /* NA, reserved */
    } reg;
} hss1_crg_rst0_set_t;
/**
  * @union       hss1_crg_rst0_clr_t
  * @address     0x0024
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1; /* W1C, reset: 0x1, reset_hss1_sctrl_n软复位:\n1'b0:复位\n1'b1:解复位(default), write 1 clear */
        unsigned int ip_rst_usb_glb_n               :  1; /* W1C, reset: 0x0, reset_usb_glb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_combophy_sram_n    :  1; /* W1C, reset: 0x0, preset_usb_combophy_sram_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_combophy_apb0_n    :  1; /* W1C, reset: 0x0, preset_usb_combophy_apb0_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_combophy_apb1_n    :  1; /* W1C, reset: 0x0, preset_usb_combophy_apb1_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_combophy_tca_n     :  1; /* W1C, reset: 0x0, preset_usb_combophy_tca_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_eusb_apb_n         :  1; /* W1C, reset: 0x0, preset_usb_eusb_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1; /* W1C, reset: 0x0, preset_usb_subsys_sctrl_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dptx_vcc_n              :  1; /* W1C, reset: 0x0, reset_dptx_vcc_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_dptx_sctrl_n           :  1; /* W1C, reset: 0x0, preset_dptx_sctrl_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_prst_dptx_trng_n            :  1; /* W1C, reset: 0x0, preset_dptx_trng_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_ufs_ela_n               :  1; /* W1C, reset: 0x0, reset_ufs_ela_n软复位:\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int reserved_0                     : 20; /* NA, reserved */
    } reg;
} hss1_crg_rst0_clr_t;
/**
  * @union       hss1_crg_rst0_read_t
  * @address     0x0028
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_hss1_sctrl_n            :  1; /* RO, reset: 0x1, reset_hss1_sctrl_n软复位:\n1'b0:复位\n1'b1:解复位(default), read addr */
        unsigned int ip_rst_usb_glb_n               :  1; /* RO, reset: 0x0, reset_usb_glb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_combophy_sram_n    :  1; /* RO, reset: 0x0, preset_usb_combophy_sram_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_combophy_apb0_n    :  1; /* RO, reset: 0x0, preset_usb_combophy_apb0_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_combophy_apb1_n    :  1; /* RO, reset: 0x0, preset_usb_combophy_apb1_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_combophy_tca_n     :  1; /* RO, reset: 0x0, preset_usb_combophy_tca_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_eusb_apb_n         :  1; /* RO, reset: 0x0, preset_usb_eusb_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_usb_subsys_sctrl_apb_n :  1; /* RO, reset: 0x0, preset_usb_subsys_sctrl_apb_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dptx_vcc_n              :  1; /* RO, reset: 0x0, reset_dptx_vcc_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_dptx_sctrl_n           :  1; /* RO, reset: 0x0, preset_dptx_sctrl_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_prst_dptx_trng_n            :  1; /* RO, reset: 0x0, preset_dptx_trng_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_ufs_ela_n               :  1; /* RO, reset: 0x0, reset_ufs_ela_n软复位:\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int reserved_0                     : 20; /* NA, reserved */
    } reg;
} hss1_crg_rst0_read_t;
/**
  * @union       hss1_crg_clkdiv0_t
  * @address     0x0030
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss1_noc_cfg :  6; /* BMRW, reset: 0x03, clk_hss1_noc_cfg div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int reserved_0           : 10; /* NA, Reserved */
        unsigned int _bm_                 : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv0_t;
/**
  * @union       hss1_crg_clkdiv1_t
  * @address     0x0040
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_ufs_mphy_cfg    :  6; /* BMRW, reset: 0x07, clk_ufs_mphy_cfg div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_ufs_core        :  6; /* BMRW, reset: 0x01, clk_ufs_core div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_ufs_mphy_cfg  :  1; /* BMRW, reset: 0x1, clk_ufs_mphy_cfg div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_clk_ufs_core      :  1; /* BMRW, reset: 0x1, clk_ufs_core div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_pclk_usb_eusb_apb :  1; /* BMRW, reset: 0x1, pclk_usb_eusb_apb div前门控：\n1'b0:门控关闭\n1'b1:门控打开 */
        unsigned int reserved_0              :  1; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv1_t;
/**
  * @union       hss1_crg_clkdiv2_t
  * @address     0x0050
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_usb_bus_early              :  6; /* BMRW, reset: 0x02, clk_usb_bus_early div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_dptx_controller_aux16mhz   :  6; /* BMRW, reset: 0x31, clk_dptx_controller_aux16mhz div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_usb_bus_early            :  1; /* BMRW, reset: 0x1, clk_usb_bus_early div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_clk_dptx_controller_aux16mhz :  1; /* BMRW, reset: 0x1, clk_dptx_controller_aux16mhz div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int reserved_0                         :  2; /* NA, Reserved */
        unsigned int _bm_                               : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv2_t;
/**
  * @union       hss1_crg_clkdiv4_t
  * @address     0x0070
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dp_ipi0   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dp_ipi0 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_hss12dpu_dp_ipi1   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dp_ipi1 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_hss12dpu_dp_ipi0 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dp_ipi0 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_clk_hss12dpu_dp_ipi1 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dp_ipi1 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int reserved_0                 :  2; /* NA, Reserved */
        unsigned int _bm_                       : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv4_t;
/**
  * @union       hss1_crg_clkdiv5_t
  * @address     0x0080
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dp_ipi2   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dp_ipi2 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_hss12dpu_dp_ipi3   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dp_ipi3 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_hss12dpu_dp_ipi2 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dp_ipi2 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_clk_hss12dpu_dp_ipi3 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dp_ipi3 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int reserved_0                 :  2; /* NA, Reserved */
        unsigned int _bm_                       : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv5_t;
/**
  * @union       hss1_crg_clkdiv6_t
  * @address     0x0090
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_hss12dpu_dsi_ipi0   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dsi_ipi0 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_hss12dpu_dsi_ipi1   :  6; /* BMRW, reset: 0x00, clk_hss12dpu_dsi_ipi1 div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_hss12dpu_dsi_ipi0 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dsi_ipi0 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int sc_gt_clk_hss12dpu_dsi_ipi1 :  1; /* BMRW, reset: 0x1, clk_hss12dpu_dsi_ipi1 div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int reserved_0                  :  2; /* NA, Reserved */
        unsigned int _bm_                        : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv6_t;
/**
  * @union       hss1_crg_clkdiv7_t
  * @address     0x00a0
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dp_pll0_test   :  6; /* BMRW, reset: 0x01, clk_dp_pll0_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_dp_pll1_test   :  6; /* BMRW, reset: 0x01, clk_dp_pll1_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_dp_pll0_test :  1; /* BMRW, reset: 0x0, clk_dp_pll0_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int sc_gt_clk_dp_pll1_test :  1; /* BMRW, reset: 0x0, clk_dp_pll1_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int reserved_0             :  2; /* NA, Reserved */
        unsigned int _bm_                   : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv7_t;
/**
  * @union       hss1_crg_clkdiv8_t
  * @address     0x00b0
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dp_pll2_test   :  6; /* BMRW, reset: 0x01, clk_dp_pll2_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_dp_pll3_test   :  6; /* BMRW, reset: 0x01, clk_dp_pll3_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_dp_pll2_test :  1; /* BMRW, reset: 0x0, clk_dp_pll2_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int sc_gt_clk_dp_pll3_test :  1; /* BMRW, reset: 0x0, clk_dp_pll3_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int reserved_0             :  2; /* NA, Reserved */
        unsigned int _bm_                   : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv8_t;
/**
  * @union       hss1_crg_clkdiv9_t
  * @address     0x00c0
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll0_test   :  6; /* BMRW, reset: 0x01, clk_dsi_pll0_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int div_clk_dsi_pll1_test   :  6; /* BMRW, reset: 0x01, clk_dsi_pll1_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_dsi_pll0_test :  1; /* BMRW, reset: 0x0, clk_dsi_pll0_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int sc_gt_clk_dsi_pll1_test :  1; /* BMRW, reset: 0x0, clk_dsi_pll1_testdiv前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int reserved_0              :  2; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv9_t;
/**
  * @union       hss1_crg_clkdiv10_t
  * @address     0x00d0
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_sys   :  6; /* BMRW, reset: 0x01, clk_dsi_pll0_test div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_clk_dsi_sys :  1; /* BMRW, reset: 0x1, clk_dsi_pll0_test div前门控：\n1'b0:门控关闭(default)\n1'b1:门控打开 */
        unsigned int reserved_0        :  9; /* NA, Reserved */
        unsigned int _bm_              : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv10_t;
/**
  * @union       hss1_crg_clkst3_t
  * @address     0x00e0
  * @brief       div done
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_hss1_noc_cfg             :  1; /* RO, reset: 0x0, clk_hss1_noc_cfg时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int reserved_0                            :  1; /* NA, Reserved */
        unsigned int div_done_clk_ufs_core                 :  1; /* RO, reset: 0x0, clk_ufs_core时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_ufs_mphy_cfg             :  1; /* RO, reset: 0x0, clk_ufs_mphy_cfg时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_usb_bus_early            :  1; /* RO, reset: 0x0, clk_usb_bus_early时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_dptx_controller_aux16mhz :  1; /* RO, reset: 0x0, clk_dptx_controller_aux16mhz时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_aclk_dptx_esm                :  1; /* RO, reset: 0x0, aclk_dptx_esm时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dp_ipi0         :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi0时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dp_ipi1         :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi1时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dp_ipi2         :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi2时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dp_ipi3         :  1; /* RO, reset: 0x0, clk_hss12dpu_dp_ipi3时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dsi_ipi0        :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int div_done_clk_hss12dpu_dsi_ipi1        :  1; /* RO, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int sc_st_clk_ufs_core                    :  1; /* RO, reset: 0x1, clk_ufs_core时钟前门控状态上报：\n1'b0：门控关闭\n1'b1：门控打开 (default) */
        unsigned int div_done_clk_dsi_sys                  :  1; /* RO, reset: 0x0, clk_dsi_sys时钟分频器分频状态上报：\n1'b0：分频未完成 (default)\n1'b1：分频完成 */
        unsigned int reserved_1                            : 17; /* NA, reserved */
    } reg;
} hss1_crg_clkst3_t;
/**
  * @union       hss1_crg_hss1ctrl0_t
  * @address     0x0100
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_hss12dpu_dsi_ipi0 :  1; /* BMRW, reset: 0x0, clk_hss12dpu_dsi_ipi0时钟MUX切换：\n0：clk_dsi_cdphy0_gpclk(default)\n1：clk_hss12dpu_dsi_ipi0_div */
        unsigned int sel_clk_hss12dpu_dsi_ipi1 :  1; /* BMRW, reset: 0x0, clk_hss12dpu_dsi_ipi1时钟MUX切换：\n0：clk_dsi_cdphy1_gpclk(default)\n1：clk_hss12dpu_dsi_ipi1_div */
        unsigned int reserved_0                : 14; /* NA, Reserved */
        unsigned int _bm_                      : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_hss1ctrl0_t;
/**
  * @union       hss1_crg_hss1ctrl1_t
  * @address     0x0110
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sel_clk_hss1_pll_test :  1; /* BMRW, reset: 0x0, clk_hss1_pll_test时钟MUX切换：\n0:clk_dp_pll_test(default)\n1:clk_dsi_pll_test */
        unsigned int sel_clk_dsi_pll_test  :  1; /* BMRW, reset: 0x0, clk_dsi_pll_test时钟MUX切换：\n0:clk_dsi_pll0_test(default)\n1:clk_dsi_pll1_test */
        unsigned int sel_clk_dp_pll_test   :  2; /* BMRW, reset: 0x0, clk_dp_pll_test时钟MUX切换：\n0:clk_dp_pll0_test(default)\n1:clk_dp_pll1_test\n2:clk_dp_pll2_test\n3:clk_dp_pll3_test */
        unsigned int reserved_0            : 12; /* NA, Reserved */
        unsigned int _bm_                  : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_hss1ctrl1_t;
/**
  * @union       hss1_crg_hss1ctrl2_t
  * @address     0x0120
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int req_clk_usb_bus_early_bypass      :  1; /* RW, reset: 0x1, clk_usb_bus_early时钟自动门控bypass信号：\n0：自动门控功能开启\n1：自动门控功能bypass(default) */
        unsigned int req_clk_usb_combophy_fw_bypass    :  1; /* RW, reset: 0x1, clk_usb_combophy_fw时钟自动门控bypass信号：\n0：自动门控功能开启\n1：自动门控功能bypass(default) */
        unsigned int req_clk_usb_ref_alt_bypass        :  1; /* RW, reset: 0x1, clk_usb_ref_alt时钟自动门控bypass信号：\n0：自动门控功能开启\n1：自动门控功能bypass(default) */
        unsigned int req_clk_usb_eusb_ref_bypass       :  1; /* RW, reset: 0x1, clk_usb_eusb_ref时钟自动门控bypass信号：\n0：自动门控功能开启\n1：自动门控功能bypass(default) */
        unsigned int req_clk_usb_controller_ref_bypass :  1; /* RW, reset: 0x1, clk_usb_controller_ref时钟自动门控bypass信号：\n0：自动门控功能开启\n1：自动门控功能bypass(default) */
        unsigned int reserved_0                        : 27; /* NA, reserved */
    } reg;
} hss1_crg_hss1ctrl2_t;
/**
  * @union       hss1_crg_hss1stat0_t
  * @address     0x0130
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int usb_idle_state             :  1; /* RO, reset: 0x1, usb idle state:\n0:busy\n1:idle(default) */
        unsigned int ufs_hibernate_state        :  1; /* RO, reset: 0x0, ufs idle state:\n0:busy(default)\n1:idle */
        unsigned int dptx_idle                  :  1; /* RO, reset: 0x1, dptx idle state:\n0:busy\n1:idle(default) */
        unsigned int idle_flag_perfstat_usb     :  1; /* RO, reset: 0x1, perfstat_usb idle state:\n0:busy\n1:idle(default) */
        unsigned int idle_flag_perfstat_ufs     :  1; /* RO, reset: 0x1, perfstat_ufs idle state:\n0:busy\n1:idle(default) */
        unsigned int req_clk_usb_bus_early      :  1; /* RO, reset: 0x1, clk_usb_bus_early时钟请求信号:\n1'b0:开钟(default)\n1'b1:关钟 */
        unsigned int req_clk_usb_combophy_fw    :  1; /* RO, reset: 0x0, clk_usb_combophy_fw时钟请求信号:\n1'b0:开钟(default)\n1'b1:关钟 */
        unsigned int req_clk_usb_ref_alt        :  1; /* RO, reset: 0x0, clk_usb_ref_alt时钟请求信号:\n1'b0:开钟(default)\n1'b1:关钟 */
        unsigned int req_clk_usb_eusb_ref       :  1; /* RO, reset: 0x1, clk_usb_eusb_ref时钟请求信号:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int req_clk_usb_controller_ref :  1; /* RO, reset: 0x1, clk_usb_controller_ref时钟请求信号:\n1'b0:关钟\n1'b1:开钟(default) */
        unsigned int reserved_0                 : 22; /* NA, reserved */
    } reg;
} hss1_crg_hss1stat0_t;
/**
  * @union       hss1_crg_hss1ctrl3_t
  * @address     0x0140
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_usb_tpc_bypass           :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_ufs_tpc_bypass           :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_ufs_subsys_bypass        :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_hss1_sctrl_bypass        :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_dp_messagebus_bypass     :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_dp_sctrl_bypass          :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_dp_trng_bypass           :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_dp_esm_hdcp22_bypass     :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_dw_dpc_bypass            :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_eusb_apb_bypass      :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_combophy_sram_bypass :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_combophy_tca_bypass  :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_combophy_apb1_bypass :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_combophy_apb0_bypass :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int clkrst_flag_usb_sctrl_apb_bypass     :  1; /* RW, reset: 0x0, 防挂死bypass：\n0：IP防挂死生效；(default)\n1：IP防挂死bypass */
        unsigned int reserved_0                           : 17; /* NA, reserved */
    } reg;
} hss1_crg_hss1ctrl3_t;
/**
  * @union       hss1_crg_autofsctrl0_t
  * @address     0x0150
  * @brief       AUTOFSCTRL0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int usb_idle_state_cfg_bypass                            :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int ufs_hibernate_state_cfg_bypass                       :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int dptx_idle_cfg_bypass                                 :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int idle_flag_perfstat_usb_cfg_bypass                    :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int idle_flag_perfstat_ufs_cfg_bypass                    :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int sys0_hss1_cfg_nsp_32_tgt_no_pending_trans_cfg_bypass :  1; /* RW, reset: 0x0, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int hss1_noc_port_no_pending_trans_cfg_bypass            : 17; /* RW, reset: 0x00000, clk_hss1_noc_cfg自动降频监控信号bypass：\n0：该信号参与自动降频投票；\n1：该信号不参与自动降频投票 */
        unsigned int reserved_0                                           :  9; /* NA, reserved */
    } reg;
} hss1_crg_autofsctrl0_t;
/**
  * @union       hss1_crg_autofsctrl1_t
  * @address     0x0154
  * @brief       AUTOFSCTRL1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int debounce_in_hss1_noc_cfg     : 10; /* RW, reset: 0x01f, 自动降频debounce in时间 */
        unsigned int debounce_out_hss1_noc_cfg    : 10; /* RW, reset: 0x00f, 自动降频debounce out时间 */
        unsigned int debounce_bypass_hss1_noc_cfg :  1; /* RW, reset: 0x0, debounce bypass：\n0：debounce ；\n1：debounce bypass */
        unsigned int div_auto_clk_hss1_noc_cfg    :  6; /* RW, reset: 0x3f, 自动降频分频系数配置值0~63：\n0：1分频\n1：1分频\n2：2分频\n…\n63:64分频 */
        unsigned int reserved_0                   :  4; /* NA, Reserved */
        unsigned int autofs_en_hss1_noc_cfg       :  1; /* RW, reset: 0x0, 自动降频使能信号：\n0：自动降频功能关闭；\n1：自动降频功能打开 */
    } reg;
} hss1_crg_autofsctrl1_t;
/**
  * @union       hss1_crg_autofsctrl2_t
  * @address     0x0158
  * @brief       AUTOFSCTRL2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int autofs_bypass_hss1_noc_cfg : 16; /* BMRW, reset: 0x0000, hss1_noc_cfg自动降频bypass投票，任意1bit为1时，不进入自动降频 */
        unsigned int _bm_                       : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_autofsctrl2_t;
/**
  * @union       hss1_crg_pll_lock_state_t
  * @address     0x0200
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_lock_state_dp_pll0  :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dp_pll0        :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int pll_lock_state_dp_pll1  :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dp_pll1        :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int pll_lock_state_dp_pll2  :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dp_pll2        :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int pll_lock_state_dp_pll3  :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dp_pll3        :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int pll_lock_state_dsi_pll0 :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dsi_pll0       :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int pll_lock_state_dsi_pll1 :  1; /* RO, reset: 0x0, PLL状态机送出来的LOCK指示 */
        unsigned int pll_lock_dsi_pll1       :  1; /* RO, reset: 0x0, PLL直接送出来的LOCK指示 */
        unsigned int reserved_0              : 20; /* NA, reserved */
    } reg;
} hss1_crg_pll_lock_state_t;
/**
  * @union       hss1_crg_intr_mask_dsi_pll1_t
  * @address     0x0210
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dsi_pll1 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dsi_pll1  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dsi_pll1 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dsi_pll1_t;
/**
  * @union       hss1_crg_intr_mask_dsi_pll0_t
  * @address     0x0220
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dsi_pll0 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dsi_pll0  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dsi_pll0 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dsi_pll0_t;
/**
  * @union       hss1_crg_intr_mask_dp_pll3_t
  * @address     0x0230
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll3 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dp_pll3  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dp_pll3 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dp_pll3_t;
/**
  * @union       hss1_crg_intr_mask_dp_pll2_t
  * @address     0x0240
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll2 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dp_pll2  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dp_pll2 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dp_pll2_t;
/**
  * @union       hss1_crg_intr_mask_dp_pll1_t
  * @address     0x0250
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll1 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dp_pll1  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dp_pll1 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dp_pll1_t;
/**
  * @union       hss1_crg_intr_mask_dp_pll0_t
  * @address     0x0260
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_mask_vote_en_err_dp_pll0 :  1; /* RW, reset: 0x1, pll投票请求时间过短中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_unlock_dp_pll0  :  1; /* RW, reset: 0x1, pll lock错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int intr_mask_pll_ini_err_dp_pll0 :  1; /* RW, reset: 0x1, pll启动错误中断mask\n0：不屏蔽该中断\n1：屏蔽该中断(default) */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_mask_dp_pll0_t;
/**
  * @union       hss1_crg_intr_clear_dsi_pll1_t
  * @address     0x0270
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dsi_pll1 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dsi_pll1  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dsi_pll1 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dsi_pll1_t;
/**
  * @union       hss1_crg_intr_clear_dsi_pll0_t
  * @address     0x0280
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dsi_pll0 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dsi_pll0  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dsi_pll0 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dsi_pll0_t;
/**
  * @union       hss1_crg_intr_clear_dp_pll3_t
  * @address     0x0290
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll3 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dp_pll3  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dp_pll3 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dp_pll3_t;
/**
  * @union       hss1_crg_intr_clear_dp_pll2_t
  * @address     0x02a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll2 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dp_pll2  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dp_pll2 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dp_pll2_t;
/**
  * @union       hss1_crg_intr_clear_dp_pll1_t
  * @address     0x02b0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll1 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dp_pll1  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dp_pll1 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dp_pll1_t;
/**
  * @union       hss1_crg_intr_clear_dp_pll0_t
  * @address     0x02c0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clear_vote_en_err_dp_pll0 :  1; /* RW, reset: 0x0, pll投票请求时间过短中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_unlock_dp_pll0  :  1; /* RW, reset: 0x0, pll lock错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int intr_clear_pll_ini_err_dp_pll0 :  1; /* RW, reset: 0x0, pll启动错误中断清除\n0：不清除(default)\n3：清除该中断 */
        unsigned int reserved_0                     : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_clear_dp_pll0_t;
/**
  * @union       hss1_crg_intr_status_dsi_pll1_t
  * @address     0x02d0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dsi_pll1 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dsi_pll1  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dsi_pll1 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                       : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dsi_pll1_t;
/**
  * @union       hss1_crg_intr_status_dsi_pll0_t
  * @address     0x02e0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dsi_pll0 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dsi_pll0  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dsi_pll0 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                       : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dsi_pll0_t;
/**
  * @union       hss1_crg_intr_status_dp_pll3_t
  * @address     0x02f0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll3 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dp_pll3  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dp_pll3 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dp_pll3_t;
/**
  * @union       hss1_crg_intr_status_dp_pll2_t
  * @address     0x0300
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll2 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dp_pll2  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dp_pll2 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dp_pll2_t;
/**
  * @union       hss1_crg_intr_status_dp_pll1_t
  * @address     0x0310
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll1 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dp_pll1  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dp_pll1 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dp_pll1_t;
/**
  * @union       hss1_crg_intr_status_dp_pll0_t
  * @address     0x0320
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_dp_pll0 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk前） */
        unsigned int intr_pll_unlock_status_dp_pll0  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk前） */
        unsigned int intr_pll_ini_err_status_dp_pll0 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk前） */
        unsigned int reserved_0                      : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_dp_pll0_t;
/**
  * @union       hss1_crg_intr_status_mask_dsi_pll1_t
  * @address     0x0330
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dsi_pll1 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dsi_pll1  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dsi_pll1 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                           : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dsi_pll1_t;
/**
  * @union       hss1_crg_intr_status_mask_dsi_pll0_t
  * @address     0x0340
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dsi_pll0 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dsi_pll0  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dsi_pll0 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                           : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dsi_pll0_t;
/**
  * @union       hss1_crg_intr_status_mask_dp_pll3_t
  * @address     0x0350
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll3 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dp_pll3  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dp_pll3 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                          : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dp_pll3_t;
/**
  * @union       hss1_crg_intr_status_mask_dp_pll2_t
  * @address     0x0360
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll2 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dp_pll2  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dp_pll2 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                          : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dp_pll2_t;
/**
  * @union       hss1_crg_intr_status_mask_dp_pll1_t
  * @address     0x0370
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll1 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dp_pll1  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dp_pll1 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                          : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dp_pll1_t;
/**
  * @union       hss1_crg_intr_status_mask_dp_pll0_t
  * @address     0x0380
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vote_en_err_status_msk_dp_pll0 :  1; /* RO, reset: 0x0, pll 投票请求时间过短中断状态寄存器（msk后） */
        unsigned int intr_pll_unlock_status_msk_dp_pll0  :  1; /* RO, reset: 0x0, pll lock错误中断寄存器（msk后） */
        unsigned int intr_pll_ini_err_status_msk_dp_pll0 :  1; /* RO, reset: 0x0, pll 启动错误中断寄存器（msk后） */
        unsigned int reserved_0                          : 29; /* NA, reserved */
    } reg;
} hss1_crg_intr_status_mask_dp_pll0_t;
/**
  * @union       hss1_crg_clkgt2_set_t
  * @address     0x3000
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1; /* W1S, reset: 0x0, pclk_dptx_esm_apb2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_dptx_trng_apb3     :  1; /* W1S, reset: 0x0, pclk_dptx_trng_apb3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1; /* W1S, reset: 0x0, pclk_dptx_trng_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_aclk_dptx_esm           :  1; /* W1S, reset: 0x0, aclk_dptx_esm时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dp_pll0_logic       :  1; /* W1S, reset: 0x0, clk_dp_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dp_pll1_logic       :  1; /* W1S, reset: 0x0, clk_dp_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dp_pll2_logic       :  1; /* W1S, reset: 0x0, clk_dp_pll2_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dp_pll3_logic       :  1; /* W1S, reset: 0x0, clk_dp_pll3_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dsi_pll0_logic      :  1; /* W1S, reset: 0x0, clk_dsi_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dsi_pll1_logic      :  1; /* W1S, reset: 0x0, clk_dsi_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int gt_clk_dsi_sys             :  1; /* W1S, reset: 0x0, clk_dsi_sys时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 set */
        unsigned int reserved_0                 : 21; /* NA, reserved */
    } reg;
} hss1_crg_clkgt2_set_t;
/**
  * @union       hss1_crg_clkgt2_clr_t
  * @address     0x3004
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1; /* W1C, reset: 0x0, pclk_dptx_esm_apb2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_dptx_trng_apb3     :  1; /* W1C, reset: 0x0, pclk_dptx_trng_apb3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1; /* W1C, reset: 0x0, pclk_dptx_trng_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_aclk_dptx_esm           :  1; /* W1C, reset: 0x0, aclk_dptx_esm时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dp_pll0_logic       :  1; /* W1C, reset: 0x0, clk_dp_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dp_pll1_logic       :  1; /* W1C, reset: 0x0, clk_dp_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dp_pll2_logic       :  1; /* W1C, reset: 0x0, clk_dp_pll2_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dp_pll3_logic       :  1; /* W1C, reset: 0x0, clk_dp_pll3_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dsi_pll0_logic      :  1; /* W1C, reset: 0x0, clk_dsi_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dsi_pll1_logic      :  1; /* W1C, reset: 0x0, clk_dsi_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int gt_clk_dsi_sys             :  1; /* W1C, reset: 0x0, clk_dsi_sys时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, write 1 clear */
        unsigned int reserved_0                 : 21; /* NA, reserved */
    } reg;
} hss1_crg_clkgt2_clr_t;
/**
  * @union       hss1_crg_clkgt2_read_t
  * @address     0x3008
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_pclk_dptx_esm_apb2      :  1; /* RO, reset: 0x0, pclk_dptx_esm_apb2时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_dptx_trng_apb3     :  1; /* RO, reset: 0x0, pclk_dptx_trng_apb3时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_pclk_dptx_trng_abrg_slv :  1; /* RO, reset: 0x0, pclk_dptx_trng_abrg_slv时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_aclk_dptx_esm           :  1; /* RO, reset: 0x0, aclk_dptx_esm时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dp_pll0_logic       :  1; /* RO, reset: 0x0, clk_dp_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dp_pll1_logic       :  1; /* RO, reset: 0x0, clk_dp_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dp_pll2_logic       :  1; /* RO, reset: 0x0, clk_dp_pll2_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dp_pll3_logic       :  1; /* RO, reset: 0x0, clk_dp_pll3_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dsi_pll0_logic      :  1; /* RO, reset: 0x0, clk_dsi_pll0_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dsi_pll1_logic      :  1; /* RO, reset: 0x0, clk_dsi_pll1_logic时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int gt_clk_dsi_sys             :  1; /* RO, reset: 0x0, clk_dsi_sys时钟门控使能:\n1'b0:关钟(default)\n1'b1:开钟, read addr */
        unsigned int reserved_0                 : 21; /* NA, reserved */
    } reg;
} hss1_crg_clkgt2_read_t;
/**
  * @union       hss1_crg_clkst2_t
  * @address     0x300c
  * @brief       gate state
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_pclk_dptx_esm_apb2      :  1; /* RO, reset: 0x0, pclk_dptx_esm_apb2时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_dptx_trng_apb3     :  1; /* RO, reset: 0x0, pclk_dptx_trng_apb3时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_pclk_dptx_trng_abrg_slv :  1; /* RO, reset: 0x0, pclk_dptx_trng_abrg_slv时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_aclk_dptx_esm           :  1; /* RO, reset: 0x0, aclk_dptx_esm时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dp_pll0_logic       :  1; /* RO, reset: 0x0, clk_dp_pll0_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dp_pll1_logic       :  1; /* RO, reset: 0x0, clk_dp_pll1_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dp_pll2_logic       :  1; /* RO, reset: 0x0, clk_dp_pll2_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dp_pll3_logic       :  1; /* RO, reset: 0x0, clk_dp_pll3_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dsi_pll0_logic      :  1; /* RO, reset: 0x0, clk_dsi_pll0_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dsi_pll1_logic      :  1; /* RO, reset: 0x0, clk_dsi_pll1_logic时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int st_clk_dsi_sys             :  1; /* RO, reset: 0x0, clk_dsi_sys时钟门控状态上报:\n1'b0:关钟(default)\n1'b1:开钟 */
        unsigned int reserved_0                 : 21; /* NA, reserved */
    } reg;
} hss1_crg_clkst2_t;
/**
  * @union       hss1_crg_rst1_set_t
  * @address     0x3020
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1; /* W1S, reset: 0x0, reset_dp_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dp_pll1_logic_n  :  1; /* W1S, reset: 0x0, reset_dp_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dp_pll2_logic_n  :  1; /* W1S, reset: 0x0, reset_dp_pll2_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dp_pll3_logic_n  :  1; /* W1S, reset: 0x0, reset_dp_pll3_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dsi_pll0_logic_n :  1; /* W1S, reset: 0x0, reset_dsi_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int ip_rst_dsi_pll1_logic_n :  1; /* W1S, reset: 0x0, reset_dsi_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 set */
        unsigned int reserved_0              : 26; /* NA, reserved */
    } reg;
} hss1_crg_rst1_set_t;
/**
  * @union       hss1_crg_rst1_clr_t
  * @address     0x3024
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1; /* W1C, reset: 0x0, reset_dp_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dp_pll1_logic_n  :  1; /* W1C, reset: 0x0, reset_dp_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dp_pll2_logic_n  :  1; /* W1C, reset: 0x0, reset_dp_pll2_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dp_pll3_logic_n  :  1; /* W1C, reset: 0x0, reset_dp_pll3_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dsi_pll0_logic_n :  1; /* W1C, reset: 0x0, reset_dsi_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int ip_rst_dsi_pll1_logic_n :  1; /* W1C, reset: 0x0, reset_dsi_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, write 1 clear */
        unsigned int reserved_0              : 26; /* NA, reserved */
    } reg;
} hss1_crg_rst1_clr_t;
/**
  * @union       hss1_crg_rst1_read_t
  * @address     0x3028
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dp_pll0_logic_n  :  1; /* RO, reset: 0x0, reset_dp_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dp_pll1_logic_n  :  1; /* RO, reset: 0x0, reset_dp_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dp_pll2_logic_n  :  1; /* RO, reset: 0x0, reset_dp_pll2_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dp_pll3_logic_n  :  1; /* RO, reset: 0x0, reset_dp_pll3_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dsi_pll0_logic_n :  1; /* RO, reset: 0x0, reset_dsi_pll0_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int ip_rst_dsi_pll1_logic_n :  1; /* RO, reset: 0x0, reset_dsi_pll1_logic_n软复位：\n1'b0:复位(default)\n1'b1:解复位, read addr */
        unsigned int reserved_0              : 26; /* NA, reserved */
    } reg;
} hss1_crg_rst1_read_t;
/**
  * @union       hss1_crg_clkdiv3_t
  * @address     0x3030
  * @brief       div ration config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_aclk_dptx_esm   :  6; /* BMRW, reset: 0x03, aclk_dptx_esm div ratio:\n0:1分频\n1:2分频\n…\n63:64分频 */
        unsigned int sc_gt_aclk_dptx_esm :  1; /* BMRW, reset: 0x1, aclk_dptx_esm div前门控：\n1'b0:门控关闭\n1'b1:门控打开(default) */
        unsigned int reserved_0          :  9; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_clkdiv3_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dp_pll0_t
  * @address     0x3100
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll0      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dp_pll0    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dp_pll0 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dp_pll0          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dp_pll0        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll0_t;
/**
  * @union       hss1_crg_pll_press_test_dp_pll0_t
  * @address     0x3110
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll0    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dp_pll0 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dp_pll0         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dp_pll0_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dp_pll0_t
  * @address     0x3120
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll0   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dp_pll0 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0             :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll0_t;
/**
  * @union       hss1_crg_pll_vote_mask_dp_pll0_t
  * @address     0x3130
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll0  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dp_pll0 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dp_pll0      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dp_pll0_t;
/**
  * @union       hss1_crg_pll_vote_en_dp_pll0_t
  * @address     0x3140
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll0 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dp_pll0_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dp_pll0_t
  * @address     0x3150
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll0 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0              :  8; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll0_t;
/**
  * @union       hss1_crg_pll_vote_gt_dp_pll0_t
  * @address     0x3160
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll0 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dp_pll0_t;
/**
  * @union       hss1_crg_pll_ctrl0_dp_pll0_t
  * @address     0x3170
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll0        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dp_pll0    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dp_pll0    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dp_pll0     : 10; /* RW, reset: 0x00a, pll整数倍频系数 */
        unsigned int pll_postdiv_dp_pll0   :  3; /* RW, reset: 0x0, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dp_pll0 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dp_pll0        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dp_pll0  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dp_pll0_t;
/**
  * @union       hss1_crg_pll_ctrl1_dp_pll0_t
  * @address     0x3180
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll0     : 24; /* RW, reset: 0x6aaaaa, pll 整数倍频系数 */
        unsigned int pll_dsmen_dp_pll0    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dp_pll0    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dp_pll0 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dp_pll0_t;
/**
  * @union       hss1_crg_pll_debug_dp_pll0_t
  * @address     0x3190
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll0  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dp_pll0  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dp_pll0   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dp_pll0   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dp_pll0 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dp_pll0      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dp_pll0_t;
/**
  * @union       hss1_crg_pll_debug_state_dp_pll0_t
  * @address     0x31a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll0        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dp_pll0        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dp_pll0       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dp_pll0   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dp_pll0 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dp_pll0          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                  : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dp_pll0_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dp_pll1_t
  * @address     0x3200
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll1      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dp_pll1    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dp_pll1 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dp_pll1          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dp_pll1        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll1_t;
/**
  * @union       hss1_crg_pll_press_test_dp_pll1_t
  * @address     0x3210
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll1    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dp_pll1 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dp_pll1         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dp_pll1_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dp_pll1_t
  * @address     0x3220
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll1   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dp_pll1 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0             :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll1_t;
/**
  * @union       hss1_crg_pll_vote_mask_dp_pll1_t
  * @address     0x3230
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll1  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dp_pll1 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dp_pll1      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dp_pll1_t;
/**
  * @union       hss1_crg_pll_vote_en_dp_pll1_t
  * @address     0x3240
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll1 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dp_pll1_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dp_pll1_t
  * @address     0x3250
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll1 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0              :  8; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll1_t;
/**
  * @union       hss1_crg_pll_vote_gt_dp_pll1_t
  * @address     0x3260
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll1 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dp_pll1_t;
/**
  * @union       hss1_crg_pll_ctrl0_dp_pll1_t
  * @address     0x3270
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll1        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dp_pll1    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dp_pll1    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dp_pll1     : 10; /* RW, reset: 0x00a, pll整数倍频系数 */
        unsigned int pll_postdiv_dp_pll1   :  3; /* RW, reset: 0x0, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dp_pll1 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dp_pll1        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dp_pll1  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dp_pll1_t;
/**
  * @union       hss1_crg_pll_ctrl1_dp_pll1_t
  * @address     0x3280
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll1     : 24; /* RW, reset: 0x6aaaaa, pll 整数倍频系数 */
        unsigned int pll_dsmen_dp_pll1    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dp_pll1    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dp_pll1 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dp_pll1_t;
/**
  * @union       hss1_crg_pll_debug_dp_pll1_t
  * @address     0x3290
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll1  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dp_pll1  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dp_pll1   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dp_pll1   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dp_pll1 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dp_pll1      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dp_pll1_t;
/**
  * @union       hss1_crg_pll_debug_state_dp_pll1_t
  * @address     0x32a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll1        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dp_pll1        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dp_pll1       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dp_pll1   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dp_pll1 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dp_pll1          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                  : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dp_pll1_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dp_pll2_t
  * @address     0x3300
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll2      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dp_pll2    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dp_pll2 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dp_pll2          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dp_pll2        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll2_t;
/**
  * @union       hss1_crg_pll_press_test_dp_pll2_t
  * @address     0x3310
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll2    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dp_pll2 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dp_pll2         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dp_pll2_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dp_pll2_t
  * @address     0x3320
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll2   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dp_pll2 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0             :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll2_t;
/**
  * @union       hss1_crg_pll_vote_mask_dp_pll2_t
  * @address     0x3330
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll2  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dp_pll2 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dp_pll2      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dp_pll2_t;
/**
  * @union       hss1_crg_pll_vote_en_dp_pll2_t
  * @address     0x3340
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll2 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dp_pll2_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dp_pll2_t
  * @address     0x3350
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll2 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0              :  8; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll2_t;
/**
  * @union       hss1_crg_pll_vote_gt_dp_pll2_t
  * @address     0x3360
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll2 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dp_pll2_t;
/**
  * @union       hss1_crg_pll_ctrl0_dp_pll2_t
  * @address     0x3370
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll2        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dp_pll2    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dp_pll2    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dp_pll2     : 10; /* RW, reset: 0x00a, pll整数倍频系数 */
        unsigned int pll_postdiv_dp_pll2   :  3; /* RW, reset: 0x0, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dp_pll2 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dp_pll2        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dp_pll2  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dp_pll2_t;
/**
  * @union       hss1_crg_pll_ctrl1_dp_pll2_t
  * @address     0x3380
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll2     : 24; /* RW, reset: 0x6aaaaa, pll 整数倍频系数 */
        unsigned int pll_dsmen_dp_pll2    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dp_pll2    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dp_pll2 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dp_pll2_t;
/**
  * @union       hss1_crg_pll_debug_dp_pll2_t
  * @address     0x3390
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll2  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dp_pll2  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dp_pll2   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dp_pll2   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dp_pll2 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dp_pll2      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dp_pll2_t;
/**
  * @union       hss1_crg_pll_debug_state_dp_pll2_t
  * @address     0x33a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll2        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dp_pll2        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dp_pll2       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dp_pll2   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dp_pll2 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dp_pll2          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                  : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dp_pll2_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dp_pll3_t
  * @address     0x3400
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dp_pll3      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dp_pll3    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dp_pll3 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dp_pll3          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dp_pll3        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dp_pll3_t;
/**
  * @union       hss1_crg_pll_press_test_dp_pll3_t
  * @address     0x3410
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dp_pll3    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dp_pll3 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dp_pll3         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dp_pll3_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dp_pll3_t
  * @address     0x3420
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dp_pll3   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dp_pll3 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0             :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dp_pll3_t;
/**
  * @union       hss1_crg_pll_vote_mask_dp_pll3_t
  * @address     0x3430
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dp_pll3  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dp_pll3 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dp_pll3      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dp_pll3_t;
/**
  * @union       hss1_crg_pll_vote_en_dp_pll3_t
  * @address     0x3440
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dp_pll3 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dp_pll3_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dp_pll3_t
  * @address     0x3450
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dp_pll3 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0              :  8; /* NA, Reserved */
        unsigned int _bm_                    : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dp_pll3_t;
/**
  * @union       hss1_crg_pll_vote_gt_dp_pll3_t
  * @address     0x3460
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dp_pll3 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0          :  8; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dp_pll3_t;
/**
  * @union       hss1_crg_pll_ctrl0_dp_pll3_t
  * @address     0x3470
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dp_pll3        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dp_pll3    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dp_pll3    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dp_pll3     : 10; /* RW, reset: 0x00a, pll整数倍频系数 */
        unsigned int pll_postdiv_dp_pll3   :  3; /* RW, reset: 0x0, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dp_pll3 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dp_pll3        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dp_pll3  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dp_pll3_t;
/**
  * @union       hss1_crg_pll_ctrl1_dp_pll3_t
  * @address     0x3480
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dp_pll3     : 24; /* RW, reset: 0x6aaaaa, pll 整数倍频系数 */
        unsigned int pll_dsmen_dp_pll3    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dp_pll3    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dp_pll3 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dp_pll3_t;
/**
  * @union       hss1_crg_pll_debug_dp_pll3_t
  * @address     0x3490
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dp_pll3  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dp_pll3  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dp_pll3   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dp_pll3   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dp_pll3 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dp_pll3      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dp_pll3_t;
/**
  * @union       hss1_crg_pll_debug_state_dp_pll3_t
  * @address     0x34a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dp_pll3        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dp_pll3        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dp_pll3       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dp_pll3   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dp_pll3 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dp_pll3          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                  : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dp_pll3_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dsi_pll0_t
  * @address     0x3500
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dsi_pll0      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dsi_pll0    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dsi_pll0 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dsi_pll0          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dsi_pll0        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_press_test_dsi_pll0_t
  * @address     0x3510
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dsi_pll0    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dsi_pll0 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dsi_pll0         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dsi_pll0_t
  * @address     0x3520
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dsi_pll0   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dsi_pll0 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0              :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_vote_mask_dsi_pll0_t
  * @address     0x3530
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dsi_pll0  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dsi_pll0 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dsi_pll0      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_vote_en_dsi_pll0_t
  * @address     0x3540
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dsi_pll0 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0           :  8; /* NA, Reserved */
        unsigned int _bm_                 : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dsi_pll0_t
  * @address     0x3550
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dsi_pll0 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0               :  8; /* NA, Reserved */
        unsigned int _bm_                     : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_vote_gt_dsi_pll0_t
  * @address     0x3560
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dsi_pll0 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0           :  8; /* NA, Reserved */
        unsigned int _bm_                 : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_ctrl0_dsi_pll0_t
  * @address     0x3570
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dsi_pll0        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dsi_pll0    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dsi_pll0    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dsi_pll0     : 10; /* RW, reset: 0x00e, pll整数倍频系数 */
        unsigned int pll_postdiv_dsi_pll0   :  3; /* RW, reset: 0x1, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dsi_pll0 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dsi_pll0        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dsi_pll0  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_ctrl1_dsi_pll0_t
  * @address     0x3580
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dsi_pll0     : 24; /* RW, reset: 0x100000, pll 整数倍频系数 */
        unsigned int pll_dsmen_dsi_pll0    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dsi_pll0    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dsi_pll0 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_debug_dsi_pll0_t
  * @address     0x3590
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dsi_pll0  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dsi_pll0  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dsi_pll0   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dsi_pll0   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dsi_pll0 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dsi_pll0      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_debug_state_dsi_pll0_t
  * @address     0x35a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dsi_pll0        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dsi_pll0        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dsi_pll0       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dsi_pll0   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dsi_pll0 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dsi_pll0          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                   : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dsi_pll0_t;
/**
  * @union       hss1_crg_pll_vote_cfg_dsi_pll1_t
  * @address     0x3600
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_fsm_bypass_dsi_pll1      :  1; /* RW, reset: 0x1, 启动状态机bypass控制。\n0：使能启动状态机进行pll初始化；\n1：软件方式对pll初始化 */
        unsigned int pll_lock_timeout_dsi_pll1    :  7; /* RW, reset: 0x3c, pll开启到lock等待时间 */
        unsigned int pll_retry_times_cfg_dsi_pll1 :  3; /* RW, reset: 0x5, pll retry次数 */
        unsigned int pll_fsm_en_dsi_pll1          :  1; /* RW, reset: 0x0, pll启动状态机使能信号:\n1'b0:不使能PLL启动状态机\n1'b1:使能PLL启动状态机; */
        unsigned int pll_cfg_rsv0_dsi_pll1        : 20; /* RW, reset: 0x00000, 预留 */
    } reg;
} hss1_crg_pll_vote_cfg_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_press_test_dsi_pll1_t
  * @address     0x3610
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_press_test_en_dsi_pll1    :  1; /* RW, reset: 0x0, pll自动压测使能 */
        unsigned int pll_press_test_times_dsi_pll1 : 24; /* RW, reset: 0x989680, pll自动压测次数 */
        unsigned int pll_cfg_rsv1_dsi_pll1         :  7; /* RW, reset: 0x00,  */
    } reg;
} hss1_crg_pll_press_test_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_err_boot_cnt_dsi_pll1_t
  * @address     0x3620
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int err_boot_cnt_dsi_pll1   : 24; /* RO, reset: 0x000000, pll 自动压测启动错误次数 */
        unsigned int press_test_end_dsi_pll1 :  1; /* RO, reset: 0x0, 自动压测完成信号 */
        unsigned int reserved_0              :  7; /* NA, reserved */
    } reg;
} hss1_crg_pll_err_boot_cnt_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_vote_mask_dsi_pll1_t
  * @address     0x3630
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_hw_vote_mask_dsi_pll1  :  8; /* RW, reset: 0x00, 硬件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_sft_vote_mask_dsi_pll1 :  8; /* RW, reset: 0x00, 软件投票源mask\n0：mask该投票源\n1：mask不生效 */
        unsigned int pll_cfg_rsv2_dsi_pll1      : 16; /* RW, reset: 0x0000,  */
    } reg;
} hss1_crg_pll_vote_mask_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_vote_en_dsi_pll1_t
  * @address     0x3640
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_en_dsi_pll1 :  8; /* BMRW, reset: 0x00, 软件投票请求 */
        unsigned int reserved_0           :  8; /* NA, Reserved */
        unsigned int _bm_                 : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_en_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_vote_bypass_dsi_pll1_t
  * @address     0x3650
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_bypass_dsi_pll1 :  8; /* BMRW, reset: 0xff, 软件投票的bypass */
        unsigned int reserved_0               :  8; /* NA, Reserved */
        unsigned int _bm_                     : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_bypass_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_vote_gt_dsi_pll1_t
  * @address     0x3660
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_vote_gt_dsi_pll1 :  8; /* BMRW, reset: 0xff, 软件投票的pll门控使能 */
        unsigned int reserved_0           :  8; /* NA, Reserved */
        unsigned int _bm_                 : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} hss1_crg_pll_vote_gt_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_ctrl0_dsi_pll1_t
  * @address     0x3670
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_dsi_pll1        :  1; /* RW, reset: 0x0, 软件控制pll_en */
        unsigned int pll_bypass_dsi_pll1    :  1; /* RW, reset: 0x1, 软件控制pll bypass */
        unsigned int pll_refdiv_dsi_pll1    :  6; /* RW, reset: 0x02, pll前置分频系数。配置值为1~63\n1: 1分频\n2：2分频\n…\n63: 63分频 */
        unsigned int pll_fbdiv_dsi_pll1     : 10; /* RW, reset: 0x00e, pll整数倍频系数 */
        unsigned int pll_postdiv_dsi_pll1   :  3; /* RW, reset: 0x1, 后置分频。配置值为0~7。\n0：1分频\n1：2分频\n…\n7：8分频 */
        unsigned int pll_cfg_valid_dsi_pll1 :  1; /* RW, reset: 0x1, 软件配置有效信号 */
        unsigned int pll_gt_dsi_pll1        :  1; /* RW, reset: 0x1, 软件控制pll gt */
        unsigned int pll_cfg_rsv3_dsi_pll1  :  9; /* RW, reset: 0x000, 预留 */
    } reg;
} hss1_crg_pll_ctrl0_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_ctrl1_dsi_pll1_t
  * @address     0x3680
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_frac_dsi_pll1     : 24; /* RW, reset: 0x100000, pll 整数倍频系数 */
        unsigned int pll_dsmen_dsi_pll1    :  1; /* RW, reset: 0x1, delta-sigma调制使能。小数模式下打开为1 */
        unsigned int pll_dacen_dsi_pll1    :  1; /* RW, reset: 0x1, 在FRAC模式下启动分数噪声消除（整数模式无功能）\n0：关闭噪声消除功能（debug模式使用）\n1：打开噪声消除功能。 */
        unsigned int pll_cfg_rsv4_dsi_pll1 :  6; /* RW, reset: 0x00, 预留 */
    } reg;
} hss1_crg_pll_ctrl1_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_debug_dsi_pll1_t
  * @address     0x3690
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_offsetcalbyp_dsi_pll1  :  1; /* RW, reset: 0x1, 偏移校准bypass信号 */
        unsigned int pll_offsetcalcnt_dsi_pll1  :  3; /* RW, reset: 0x2, 每次偏移校准后等待pfd的周期数。\n0：32 cycles\n1：64 cycles\n2：128 cycles\n3：256 cycles\n…\n7:4096 cycles */
        unsigned int pll_offsetcalen_dsi_pll1   :  1; /* RW, reset: 0x0, 偏移校准使能 */
        unsigned int pll_offsetcalin_dsi_pll1   : 12; /* RW, reset: 0x000, 偏移校准输入校准信息 */
        unsigned int pll_offsetfastcal_dsi_pll1 :  1; /* RW, reset: 0x0, 偏移校准快速校准模式 */
        unsigned int pll_cfg_rsv5_dsi_pll1      : 14; /* RW, reset: 0x0000, 预留 */
    } reg;
} hss1_crg_pll_debug_dsi_pll1_t;
/**
  * @union       hss1_crg_pll_debug_state_dsi_pll1_t
  * @address     0x36a0
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pll_en_state_dsi_pll1        :  1; /* RO, reset: 0x0, pll en 状态 */
        unsigned int offsetcalout_dsi_pll1        : 12; /* RO, reset: 0x000, 偏移校准输出 */
        unsigned int offsetcallock_dsi_pll1       :  1; /* RO, reset: 0x0, 偏移校准lock信号 */
        unsigned int pll_fsm_cur_state_dsi_pll1   :  4; /* RO, reset: 0x0, PLL启动状态机状态\n4'b0000:ST_IDLE\n4'b0001:ST_DISGT\n4'b0010:ST_EN\n4'b0011:ST_DISBYPASS\n4'b0100:ST_GT\n4'b1000:ST_LOCK\n4'b1001:SST_DISGT\n4'b1010:SST_BYPASS\n4'b1011:SST_DISEN\n4'b1100:SST_GT */
        unsigned int pll_retry_times_cnt_dsi_pll1 :  3; /* RO, reset: 0x0, pll实际retry次数 */
        unsigned int st_clk_pll_dsi_pll1          :  1; /* RO, reset: 0x1, pll 门控状态\n0：关闭\n1：打开 */
        unsigned int reserved_0                   : 10; /* NA, reserved */
    } reg;
} hss1_crg_pll_debug_state_dsi_pll1_t;
/**
  * @union       hss1_crg_version_t
  * @address     0x3ffc
  * @brief
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_crg_version : 32; /* RW, reset: 0x00491125, IP_version */
    } reg;
} hss1_crg_version_t;


#endif /* __HSS1_CRG_REGIF_H__ */
