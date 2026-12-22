/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dptx_sctrl
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 48KiB
 * GenerateDate : 2024-12-09 21:28:11
 * author/date  : 2024.2.28/Lixiaojie3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPTX_SCTRL_REGIF_H__
#define __DPTX_SCTRL_REGIF_H__

#define DPTX_SCTRL_EXT_SDP_TX0_CFG0                                0x0000
#define CFG_EXT_SDP_TX0_INT_ENABLE_SHIFT                           0
#define CFG_EXT_SDP_TX0_INT_ENABLE_MASK                            0x00000001 /* cfg_ext_sdp_tx0_int_enable, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_CFG1                                0x0004
#define CFG_EXT_SDP_TX0_ENABLE1_SHIFT                              0
#define CFG_EXT_SDP_TX0_ENABLE1_MASK                               0x00000001 /* cfg_ext_sdp_tx0_enable1, RW, 1 bit */
#define CFG_EXT_SDP_TX0_ENABLE2_SHIFT                              1
#define CFG_EXT_SDP_TX0_ENABLE2_MASK                               0x00000002 /* cfg_ext_sdp_tx0_enable2, RW, 1 bit */
#define CFG_EXT_SDP_TX0_ENABLE3_SHIFT                              2
#define CFG_EXT_SDP_TX0_ENABLE3_MASK                               0x00000004 /* cfg_ext_sdp_tx0_enable3, RW, 1 bit */
#define CFG_EXT_SDP_TX0_ENABLE4_SHIFT                              3
#define CFG_EXT_SDP_TX0_ENABLE4_MASK                               0x00000008 /* cfg_ext_sdp_tx0_enable4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_CFG2                                0x0008
#define CFG_EXT_SDP_TX0_LINE_NUM3_SHIFT                            0
#define CFG_EXT_SDP_TX0_LINE_NUM3_MASK                             0x0000ffff /* cfg_ext_sdp_tx0_line_num3, RW, 16 bit */
#define CFG_EXT_SDP_TX0_LINE_NUM4_SHIFT                            16
#define CFG_EXT_SDP_TX0_LINE_NUM4_MASK                             0xffff0000 /* cfg_ext_sdp_tx0_line_num4, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_CFG3                                0x000c
#define CFG_EXT_SDP_TX0_LINE_NUM1_SHIFT                            0
#define CFG_EXT_SDP_TX0_LINE_NUM1_MASK                             0x0000ffff /* cfg_ext_sdp_tx0_line_num1, RW, 16 bit */
#define CFG_EXT_SDP_TX0_LINE_NUM2_SHIFT                            16
#define CFG_EXT_SDP_TX0_LINE_NUM2_MASK                             0xffff0000 /* cfg_ext_sdp_tx0_line_num2, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_CFG4                                0x0010
#define CFG_EXT_SDP_TX0_LEN1_SHIFT                                 0
#define CFG_EXT_SDP_TX0_LEN1_MASK                                  0x00000003 /* cfg_ext_sdp_tx0_len1, RW, 2 bit */
#define CFG_EXT_SDP_TX0_LEN2_SHIFT                                 2
#define CFG_EXT_SDP_TX0_LEN2_MASK                                  0x0000000c /* cfg_ext_sdp_tx0_len2, RW, 2 bit */
#define CFG_EXT_SDP_TX0_LEN3_SHIFT                                 4
#define CFG_EXT_SDP_TX0_LEN3_MASK                                  0x00000030 /* cfg_ext_sdp_tx0_len3, RW, 2 bit */
#define CFG_EXT_SDP_TX0_LEN4_SHIFT                                 6
#define CFG_EXT_SDP_TX0_LEN4_MASK                                  0x000000c0 /* cfg_ext_sdp_tx0_len4, RW, 2 bit */
#define CFG_EXT_SDP_TX0_HORIZONTAL1_SHIFT                          8
#define CFG_EXT_SDP_TX0_HORIZONTAL1_MASK                           0x00000100 /* cfg_ext_sdp_tx0_horizontal1, RW, 1 bit */
#define CFG_EXT_SDP_TX0_HORIZONTAL2_SHIFT                          9
#define CFG_EXT_SDP_TX0_HORIZONTAL2_MASK                           0x00000200 /* cfg_ext_sdp_tx0_horizontal2, RW, 1 bit */
#define CFG_EXT_SDP_TX0_HORIZONTAL3_SHIFT                          10
#define CFG_EXT_SDP_TX0_HORIZONTAL3_MASK                           0x00000400 /* cfg_ext_sdp_tx0_horizontal3, RW, 1 bit */
#define CFG_EXT_SDP_TX0_HORIZONTAL4_SHIFT                          11
#define CFG_EXT_SDP_TX0_HORIZONTAL4_MASK                           0x00000800 /* cfg_ext_sdp_tx0_horizontal4, RW, 1 bit */

#define DPTX_SCTRL_DP_MUX_SEL_CFG                                  0x0014
#define DPTX_PHY_RST_MUX_SEL_SHIFT                                 0
#define DPTX_PHY_RST_MUX_SEL_MASK                                  0x00000001 /* cfg_dptx_phy_rst_mux_sel, RW, 1 bit */
#define DPTX_IPI0_MUX_SEL_SHIFT                                    1
#define DPTX_IPI0_MUX_SEL_MASK                                     0x00000002 /* cfg_dptx_ipi0_mux_sel, RW, 1 bit */
#define DPTX_IPI1_MUX_SEL_SHIFT                                    2
#define DPTX_IPI1_MUX_SEL_MASK                                     0x00000004 /* cfg_dptx_ipi1_mux_sel, RW, 1 bit */
#define DPTX_IPI2_MUX_SEL_SHIFT                                    3
#define DPTX_IPI2_MUX_SEL_MASK                                     0x00000008 /* cfg_dptx_ipi2_mux_sel, RW, 1 bit */
#define DPTX_IPI3_MUX_SEL_SHIFT                                    4
#define DPTX_IPI3_MUX_SEL_MASK                                     0x00000010 /* cfg_dptx_ipi3_mux_sel, RW, 1 bit */
#define DPTX_PHY_LANE0_RST_MUX_SEL_SHIFT                           5
#define DPTX_PHY_LANE0_RST_MUX_SEL_MASK                            0x00000020 /* cfg_dptx_phy_lane0_rst_mux_sel, RW, 1 bit */
#define DPTX_PHY_LANE1_RST_MUX_SEL_SHIFT                           6
#define DPTX_PHY_LANE1_RST_MUX_SEL_MASK                            0x00000040 /* cfg_dptx_phy_lane1_rst_mux_sel, RW, 1 bit */
#define DPTX_PHY_LANE2_RST_MUX_SEL_SHIFT                           7
#define DPTX_PHY_LANE2_RST_MUX_SEL_MASK                            0x00000080 /* cfg_dptx_phy_lane2_rst_mux_sel, RW, 1 bit */
#define DPTX_PHY_LANE3_RST_MUX_SEL_SHIFT                           8
#define DPTX_PHY_LANE3_RST_MUX_SEL_MASK                            0x00000100 /* cfg_dptx_phy_lane3_rst_mux_sel, RW, 1 bit */
#define DPTX_TESTPIN_MUX_SEL_SHIFT                                 9
#define DPTX_TESTPIN_MUX_SEL_MASK                                  0x00000600 /* cfg_dptx_testpin_mux_sel, RW, 2 bit */

#define DPTX_SCTRL_COMBO_PHY_OBSERVE                               0x0018
#define DPTX_PHY_LANE0_PHYSTATUS_SHIFT                             0
#define DPTX_PHY_LANE0_PHYSTATUS_MASK                              0x00000001 /* dptx_phy_lane0_phystatus, RO, 1 bit */
#define DPTX_PHY_LANE1_PHYSTATUS_SHIFT                             1
#define DPTX_PHY_LANE1_PHYSTATUS_MASK                              0x00000002 /* dptx_phy_lane1_phystatus, RO, 1 bit */
#define DPTX_PHY_LANE2_PHYSTATUS_SHIFT                             2
#define DPTX_PHY_LANE2_PHYSTATUS_MASK                              0x00000004 /* dptx_phy_lane2_phystatus, RO, 1 bit */
#define DPTX_PHY_LANE3_PHYSTATUS_SHIFT                             3
#define DPTX_PHY_LANE3_PHYSTATUS_MASK                              0x00000008 /* dptx_phy_lane3_phystatus, RO, 1 bit */
#define DPTX_PHY_LANE0_PHYSTATUS_ASYNC_SHIFT                       4
#define DPTX_PHY_LANE0_PHYSTATUS_ASYNC_MASK                        0x00000010 /* dptx_phy_lane0_phystatus_async, RO, 1 bit */
#define DPTX_PHY_LANE1_PHYSTATUS_ASYNC_SHIFT                       5
#define DPTX_PHY_LANE1_PHYSTATUS_ASYNC_MASK                        0x00000020 /* dptx_phy_lane1_phystatus_async, RO, 1 bit */
#define DPTX_PHY_LANE2_PHYSTATUS_ASYNC_SHIFT                       6
#define DPTX_PHY_LANE2_PHYSTATUS_ASYNC_MASK                        0x00000040 /* dptx_phy_lane2_phystatus_async, RO, 1 bit */
#define DPTX_PHY_LANE3_PHYSTATUS_ASYNC_SHIFT                       7
#define DPTX_PHY_LANE3_PHYSTATUS_ASYNC_MASK                        0x00000080 /* dptx_phy_lane3_phystatus_async, RO, 1 bit */
#define RESET_DPTX_ORIGIN_PHY_N_SHIFT                              8
#define RESET_DPTX_ORIGIN_PHY_N_MASK                               0x00000100 /* reset_dptx_origin_phy_n, RO, 1 bit */
#define DPTX_PHY_WIDTH_SHIFT                                       9
#define DPTX_PHY_WIDTH_MASK                                        0x00000600 /* dptx_phy_width, RO, 2 bit */
#define RESET_DPTX_ORIGIN_PHY_LANE0_N_SHIFT                        11
#define RESET_DPTX_ORIGIN_PHY_LANE0_N_MASK                         0x00000800 /* reset_dptx_origin_phy_lane0_n, RO, 1 bit */
#define RESET_DPTX_ORIGIN_PHY_LANE1_N_SHIFT                        12
#define RESET_DPTX_ORIGIN_PHY_LANE1_N_MASK                         0x00001000 /* reset_dptx_origin_phy_lane1_n, RO, 1 bit */
#define RESET_DPTX_ORIGIN_PHY_LANE2_N_SHIFT                        13
#define RESET_DPTX_ORIGIN_PHY_LANE2_N_MASK                         0x00002000 /* reset_dptx_origin_phy_lane2_n, RO, 1 bit */
#define RESET_DPTX_ORIGIN_PHY_LANE3_N_SHIFT                        14
#define RESET_DPTX_ORIGIN_PHY_LANE3_N_MASK                         0x00004000 /* reset_dptx_origin_phy_lane3_n, RO, 1 bit */
#define RESET_DPTX_DFT_PHY_N_SHIFT                                 15
#define RESET_DPTX_DFT_PHY_N_MASK                                  0x00008000 /* reset_dptx_dft_phy_n, RO, 1 bit */
#define RESET_DPTX_DFT_PHY_LANE0_N_SHIFT                           16
#define RESET_DPTX_DFT_PHY_LANE0_N_MASK                            0x00010000 /* reset_dptx_dft_phy_lane0_n, RO, 1 bit */
#define RESET_DPTX_DFT_PHY_LANE1_N_SHIFT                           17
#define RESET_DPTX_DFT_PHY_LANE1_N_MASK                            0x00020000 /* reset_dptx_dft_phy_lane1_n, RO, 1 bit */
#define RESET_DPTX_DFT_PHY_LANE2_N_SHIFT                           18
#define RESET_DPTX_DFT_PHY_LANE2_N_MASK                            0x00040000 /* reset_dptx_dft_phy_lane2_n, RO, 1 bit */
#define RESET_DPTX_DFT_PHY_LANE3_N_SHIFT                           19
#define RESET_DPTX_DFT_PHY_LANE3_N_MASK                            0x00080000 /* reset_dptx_dft_phy_lane3_n, RO, 1 bit */
#define MUX_AUX_DP_OE_SHIFT                                        20
#define MUX_AUX_DP_OE_MASK                                         0x00100000 /* mux_aux_dp_oe, RO, 1 bit */
#define MUX_AUX_DP_DREN_SHIFT                                      21
#define MUX_AUX_DP_DREN_MASK                                       0x00200000 /* mux_aux_dp_dren, RO, 1 bit */
#define DPALT_DISABLE_MID_SHIFT                                    22
#define DPALT_DISABLE_MID_MASK                                     0x00400000 /* dpalt_disable_mid, RO, 1 bit */
#define DPALT_DP4_SHIFT                                            23
#define DPALT_DP4_MASK                                             0x00800000 /* dpalt_dp4, RO, 1 bit */
#define PIPE_LANE0_PCLKCHANGEOK_SHIFT                              24
#define PIPE_LANE0_PCLKCHANGEOK_MASK                               0x01000000 /* pipe_lane0_pclkchangeok, RO, 1 bit */
#define PIPE_LANE1_PCLKCHANGEOK_SHIFT                              25
#define PIPE_LANE1_PCLKCHANGEOK_MASK                               0x02000000 /* pipe_lane1_pclkchangeok, RO, 1 bit */
#define PIPE_LANE0_MAXPCLKACK_SHIFT                                26
#define PIPE_LANE0_MAXPCLKACK_MASK                                 0x0c000000 /* pipe_lane0_maxpclkack, RO, 2 bit */
#define PIPE_LANE1_MAXPCLKACK_SHIFT                                28
#define PIPE_LANE1_MAXPCLKACK_MASK                                 0x30000000 /* pipe_lane1_maxpclkack, RO, 2 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_ERR                                 0x001c
#define EXT_SDP_TX0_APB_ERR1_SHIFT                                 0
#define EXT_SDP_TX0_APB_ERR1_MASK                                  0x00000001 /* ext_sdp_tx0_apb_err1, HSRW, 1 bit */
#define EXT_SDP_TX0_APB_ERR2_SHIFT                                 1
#define EXT_SDP_TX0_APB_ERR2_MASK                                  0x00000002 /* ext_sdp_tx0_apb_err2, HSRW, 1 bit */
#define EXT_SDP_TX0_APB_ERR3_SHIFT                                 2
#define EXT_SDP_TX0_APB_ERR3_MASK                                  0x00000004 /* ext_sdp_tx0_apb_err3, HSRW, 1 bit */
#define EXT_SDP_TX0_APB_ERR4_SHIFT                                 3
#define EXT_SDP_TX0_APB_ERR4_MASK                                  0x00000008 /* ext_sdp_tx0_apb_err4, HSRW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX0_CFG5                                0x0020

#define DPTX_SCTRL_EXT_SDP_TX0_CFG6                                0x0024

#define DPTX_SCTRL_EXT_SDP_TX0_CFG7                                0x0028

#define DPTX_SCTRL_EXT_SDP_TX0_CFG8                                0x002c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG9                                0x0030

#define DPTX_SCTRL_EXT_SDP_TX0_CFG10                               0x0034

#define DPTX_SCTRL_EXT_SDP_TX0_CFG11                               0x0038

#define DPTX_SCTRL_EXT_SDP_TX0_CFG12                               0x003c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG13                               0x0040

#define DPTX_SCTRL_EXT_SDP_TX0_CFG14                               0x0044

#define DPTX_SCTRL_EXT_SDP_TX0_CFG15                               0x0048

#define DPTX_SCTRL_EXT_SDP_TX0_CFG16                               0x004c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG17                               0x0050

#define DPTX_SCTRL_EXT_SDP_TX0_CFG18                               0x0054

#define DPTX_SCTRL_EXT_SDP_TX0_CFG19                               0x0058

#define DPTX_SCTRL_EXT_SDP_TX0_CFG20                               0x005c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG21                               0x0060

#define DPTX_SCTRL_EXT_SDP_TX0_CFG22                               0x0064

#define DPTX_SCTRL_EXT_SDP_TX0_CFG23                               0x0068

#define DPTX_SCTRL_EXT_SDP_TX0_CFG24                               0x006c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG25                               0x0070

#define DPTX_SCTRL_EXT_SDP_TX0_CFG26                               0x0074

#define DPTX_SCTRL_EXT_SDP_TX0_CFG27                               0x0078

#define DPTX_SCTRL_EXT_SDP_TX0_CFG28                               0x007c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG29                               0x0080

#define DPTX_SCTRL_EXT_SDP_TX0_CFG30                               0x0084

#define DPTX_SCTRL_EXT_SDP_TX0_CFG31                               0x0088

#define DPTX_SCTRL_EXT_SDP_TX0_CFG32                               0x008c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG33                               0x0090

#define DPTX_SCTRL_EXT_SDP_TX0_CFG34                               0x0094

#define DPTX_SCTRL_EXT_SDP_TX0_CFG35                               0x0098

#define DPTX_SCTRL_EXT_SDP_TX0_CFG36                               0x009c

#define DPTX_SCTRL_EXT_SDP_TX0_CFG37                               0x00a0

#define DPTX_SCTRL_EXT_SDP_TX0_CFG38                               0x00a4

#define DPTX_SCTRL_EXT_SDP_TX0_CFG39                               0x00a8

#define DPTX_SCTRL_EXT_SDP_TX0_CFG40                               0x00ac

#define DPTX_SCTRL_PHY_CLK_SEL_CFG                                 0x00b0
#define CFG_DPTX_PHY_CLK_SEL_SHIFT                                 0
#define CFG_DPTX_PHY_CLK_SEL_MASK                                  0x00000001 /* cfg_dptx_phy_clk_sel, RW, 1 bit */

#define DPTX_SCTRL_MEM_CTRL_CFG0                                   0x00b4

#define DPTX_SCTRL_MEM_CTRL_CFG1                                   0x00b8

#define DPTX_SCTRL_MEM_CTRL_CFG2                                   0x00bc

#define DPTX_SCTRL_DPTX_DEBUG0                                     0x00c0

#define DPTX_SCTRL_DPTX_DEBUG1                                     0x00c4

#define DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_SET                    0x00c8
#define IP_RST_DPTX_EXT_SDP_TX0_N_SHIFT                            0 /* ip_rst_dptx_ext_sdp_tx0_n, W1S, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX1_N_SHIFT                            1 /* ip_rst_dptx_ext_sdp_tx1_n, W1S, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX2_N_SHIFT                            2 /* ip_rst_dptx_ext_sdp_tx2_n, W1S, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX3_N_SHIFT                            3 /* ip_rst_dptx_ext_sdp_tx3_n, W1S, 1 bit */
#define IP_RST_DPTX_VG0_N_SHIFT                                    4 /* ip_rst_dptx_vg0_n, W1S, 1 bit */
#define IP_RST_DPTX_VG1_N_SHIFT                                    5 /* ip_rst_dptx_vg1_n, W1S, 1 bit */
#define IP_RST_DPTX_VG2_N_SHIFT                                    6 /* ip_rst_dptx_vg2_n, W1S, 1 bit */
#define IP_RST_DPTX_VG3_N_SHIFT                                    7 /* ip_rst_dptx_vg3_n, W1S, 1 bit */
#define IP_RST_DPTX_PHY_LANE0_N_SHIFT                              8 /* ip_rst_dptx_phy_lane0_n, W1S, 1 bit */
#define IP_RST_DPTX_PHY_LANE1_N_SHIFT                              9 /* ip_rst_dptx_phy_lane1_n, W1S, 1 bit */
#define IP_RST_DPTX_PHY_LANE2_N_SHIFT                              10 /* ip_rst_dptx_phy_lane2_n, W1S, 1 bit */
#define IP_RST_DPTX_PHY_LANE3_N_SHIFT                              11 /* ip_rst_dptx_phy_lane3_n, W1S, 1 bit */
#define IP_RST_DPTX_PHY_N_SHIFT                                    12 /* ip_rst_dptx_phy_n, W1S, 1 bit */
#define IP_RST_DPTX_CONTROLLER_N_SHIFT                             13 /* ip_rst_dptx_controller_n, W1S, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_CLR                    0x00cc
#define IP_RST_DPTX_EXT_SDP_TX0_N_SHIFT                            0 /* ip_rst_dptx_ext_sdp_tx0_n, W1C, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX1_N_SHIFT                            1 /* ip_rst_dptx_ext_sdp_tx1_n, W1C, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX2_N_SHIFT                            2 /* ip_rst_dptx_ext_sdp_tx2_n, W1C, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX3_N_SHIFT                            3 /* ip_rst_dptx_ext_sdp_tx3_n, W1C, 1 bit */
#define IP_RST_DPTX_VG0_N_SHIFT                                    4 /* ip_rst_dptx_vg0_n, W1C, 1 bit */
#define IP_RST_DPTX_VG1_N_SHIFT                                    5 /* ip_rst_dptx_vg1_n, W1C, 1 bit */
#define IP_RST_DPTX_VG2_N_SHIFT                                    6 /* ip_rst_dptx_vg2_n, W1C, 1 bit */
#define IP_RST_DPTX_VG3_N_SHIFT                                    7 /* ip_rst_dptx_vg3_n, W1C, 1 bit */
#define IP_RST_DPTX_PHY_LANE0_N_SHIFT                              8 /* ip_rst_dptx_phy_lane0_n, W1C, 1 bit */
#define IP_RST_DPTX_PHY_LANE1_N_SHIFT                              9 /* ip_rst_dptx_phy_lane1_n, W1C, 1 bit */
#define IP_RST_DPTX_PHY_LANE2_N_SHIFT                              10 /* ip_rst_dptx_phy_lane2_n, W1C, 1 bit */
#define IP_RST_DPTX_PHY_LANE3_N_SHIFT                              11 /* ip_rst_dptx_phy_lane3_n, W1C, 1 bit */
#define IP_RST_DPTX_PHY_N_SHIFT                                    12 /* ip_rst_dptx_phy_n, W1C, 1 bit */
#define IP_RST_DPTX_CONTROLLER_N_SHIFT                             13 /* ip_rst_dptx_controller_n, W1C, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX_VG_SOFT_RESET_READ                   0x00d0
#define IP_RST_DPTX_EXT_SDP_TX0_N_SHIFT                            0
#define IP_RST_DPTX_EXT_SDP_TX0_N_MASK                             0x00000001 /* ip_rst_dptx_ext_sdp_tx0_n, RO, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX1_N_SHIFT                            1
#define IP_RST_DPTX_EXT_SDP_TX1_N_MASK                             0x00000002 /* ip_rst_dptx_ext_sdp_tx1_n, RO, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX2_N_SHIFT                            2
#define IP_RST_DPTX_EXT_SDP_TX2_N_MASK                             0x00000004 /* ip_rst_dptx_ext_sdp_tx2_n, RO, 1 bit */
#define IP_RST_DPTX_EXT_SDP_TX3_N_SHIFT                            3
#define IP_RST_DPTX_EXT_SDP_TX3_N_MASK                             0x00000008 /* ip_rst_dptx_ext_sdp_tx3_n, RO, 1 bit */
#define IP_RST_DPTX_VG0_N_SHIFT                                    4
#define IP_RST_DPTX_VG0_N_MASK                                     0x00000010 /* ip_rst_dptx_vg0_n, RO, 1 bit */
#define IP_RST_DPTX_VG1_N_SHIFT                                    5
#define IP_RST_DPTX_VG1_N_MASK                                     0x00000020 /* ip_rst_dptx_vg1_n, RO, 1 bit */
#define IP_RST_DPTX_VG2_N_SHIFT                                    6
#define IP_RST_DPTX_VG2_N_MASK                                     0x00000040 /* ip_rst_dptx_vg2_n, RO, 1 bit */
#define IP_RST_DPTX_VG3_N_SHIFT                                    7
#define IP_RST_DPTX_VG3_N_MASK                                     0x00000080 /* ip_rst_dptx_vg3_n, RO, 1 bit */
#define IP_RST_DPTX_PHY_LANE0_N_SHIFT                              8
#define IP_RST_DPTX_PHY_LANE0_N_MASK                               0x00000100 /* ip_rst_dptx_phy_lane0_n, RO, 1 bit */
#define IP_RST_DPTX_PHY_LANE1_N_SHIFT                              9
#define IP_RST_DPTX_PHY_LANE1_N_MASK                               0x00000200 /* ip_rst_dptx_phy_lane1_n, RO, 1 bit */
#define IP_RST_DPTX_PHY_LANE2_N_SHIFT                              10
#define IP_RST_DPTX_PHY_LANE2_N_MASK                               0x00000400 /* ip_rst_dptx_phy_lane2_n, RO, 1 bit */
#define IP_RST_DPTX_PHY_LANE3_N_SHIFT                              11
#define IP_RST_DPTX_PHY_LANE3_N_MASK                               0x00000800 /* ip_rst_dptx_phy_lane3_n, RO, 1 bit */
#define IP_RST_DPTX_PHY_N_SHIFT                                    12
#define IP_RST_DPTX_PHY_N_MASK                                     0x00001000 /* ip_rst_dptx_phy_n, RO, 1 bit */
#define IP_RST_DPTX_CONTROLLER_N_SHIFT                             13
#define IP_RST_DPTX_CONTROLLER_N_MASK                              0x00002000 /* ip_rst_dptx_controller_n, RO, 1 bit */

#define DPTX_SCTRL_CLK_GATE_EN_SET                                 0x00d4
#define GT_CLK_DPTX_EXT_SDP_TX0_SHIFT                              0 /* gt_clk_dptx_ext_sdp_tx0, W1S, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX1_SHIFT                              1 /* gt_clk_dptx_ext_sdp_tx1, W1S, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX2_SHIFT                              2 /* gt_clk_dptx_ext_sdp_tx2, W1S, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX3_SHIFT                              3 /* gt_clk_dptx_ext_sdp_tx3, W1S, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG0_SHIFT                                4 /* gt_clk_dptx_pixel_vg0, W1S, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG1_SHIFT                                5 /* gt_clk_dptx_pixel_vg1, W1S, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG2_SHIFT                                6 /* gt_clk_dptx_pixel_vg2, W1S, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG3_SHIFT                                7 /* gt_clk_dptx_pixel_vg3, W1S, 1 bit */

#define DPTX_SCTRL_CLK_GATE_EN_CLR                                 0x00d8
#define GT_CLK_DPTX_EXT_SDP_TX0_SHIFT                              0 /* gt_clk_dptx_ext_sdp_tx0, W1C, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX1_SHIFT                              1 /* gt_clk_dptx_ext_sdp_tx1, W1C, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX2_SHIFT                              2 /* gt_clk_dptx_ext_sdp_tx2, W1C, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX3_SHIFT                              3 /* gt_clk_dptx_ext_sdp_tx3, W1C, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG0_SHIFT                                4 /* gt_clk_dptx_pixel_vg0, W1C, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG1_SHIFT                                5 /* gt_clk_dptx_pixel_vg1, W1C, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG2_SHIFT                                6 /* gt_clk_dptx_pixel_vg2, W1C, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG3_SHIFT                                7 /* gt_clk_dptx_pixel_vg3, W1C, 1 bit */

#define DPTX_SCTRL_CLK_GATE_EN_READ                                0x00dc
#define GT_CLK_DPTX_EXT_SDP_TX0_SHIFT                              0
#define GT_CLK_DPTX_EXT_SDP_TX0_MASK                               0x00000001 /* gt_clk_dptx_ext_sdp_tx0, RO, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX1_SHIFT                              1
#define GT_CLK_DPTX_EXT_SDP_TX1_MASK                               0x00000002 /* gt_clk_dptx_ext_sdp_tx1, RO, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX2_SHIFT                              2
#define GT_CLK_DPTX_EXT_SDP_TX2_MASK                               0x00000004 /* gt_clk_dptx_ext_sdp_tx2, RO, 1 bit */
#define GT_CLK_DPTX_EXT_SDP_TX3_SHIFT                              3
#define GT_CLK_DPTX_EXT_SDP_TX3_MASK                               0x00000008 /* gt_clk_dptx_ext_sdp_tx3, RO, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG0_SHIFT                                4
#define GT_CLK_DPTX_PIXEL_VG0_MASK                                 0x00000010 /* gt_clk_dptx_pixel_vg0, RO, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG1_SHIFT                                5
#define GT_CLK_DPTX_PIXEL_VG1_MASK                                 0x00000020 /* gt_clk_dptx_pixel_vg1, RO, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG2_SHIFT                                6
#define GT_CLK_DPTX_PIXEL_VG2_MASK                                 0x00000040 /* gt_clk_dptx_pixel_vg2, RO, 1 bit */
#define GT_CLK_DPTX_PIXEL_VG3_SHIFT                                7
#define GT_CLK_DPTX_PIXEL_VG3_MASK                                 0x00000080 /* gt_clk_dptx_pixel_vg3, RO, 1 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG4                                   0x00e0
#define DPTX_IVG0_ERR_SHIFT                                        0
#define DPTX_IVG0_ERR_MASK                                         0x00000003 /* dptx_ivg0_err, RO, 2 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG5                                   0x00e4
#define DPTX_IVG0_STATE_SHIFT                                      0
#define DPTX_IVG0_STATE_MASK                                       0x0000001f /* dptx_ivg0_state, RO, 5 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG6                                   0x00e8
#define CFG_DPTX_IVG0_EN_SHIFT                                     0
#define CFG_DPTX_IVG0_EN_MASK                                      0x00000001 /* cfg_dptx_ivg0_en, RW, 1 bit */
#define CFG_DPTX_DPMODE_VG0_SHIFT                                  1
#define CFG_DPTX_DPMODE_VG0_MASK                                   0x0000000e /* cfg_dptx_dpmode_vg0, RW, 3 bit */
#define CFG_DPTX_COLOR_DEPTH_VG0_SHIFT                             4
#define CFG_DPTX_COLOR_DEPTH_VG0_MASK                              0x00000030 /* cfg_dptx_color_depth_vg0, RW, 2 bit */
#define CFG_DPTX_INTR_NUM_VG0_SHIFT                                6
#define CFG_DPTX_INTR_NUM_VG0_MASK                                 0x003fffc0 /* cfg_dptx_intr_num_vg0, RW, 16 bit */

#define DPTX_SCTRL_DPTX_AUX_CFG                                    0x00ec
#define DP_AUX_CTRL_SHIFT                                          0
#define DP_AUX_CTRL_MASK                                           0x0000000f /* dp_aux_ctrl, RW, 4 bit */
#define DP_AUX_DP_DN_SWAP_SHIFT                                    4
#define DP_AUX_DP_DN_SWAP_MASK                                     0x00000010 /* dp_aux_dp_dn_swap, RW, 1 bit */
#define CFG_DP_AUX_DREN_SHIFT                                      5
#define CFG_DP_AUX_DREN_MASK                                       0x00000020 /* cfg_dp_aux_dren, RW, 1 bit */
#define DP_AUX_HYS_TUNE_SHIFT                                      6
#define DP_AUX_HYS_TUNE_MASK                                       0x000000c0 /* dp_aux_hys_tune, RW, 2 bit */
#define CFG_DP_AUX_OE_SHIFT                                        8
#define CFG_DP_AUX_OE_MASK                                         0x00000100 /* cfg_dp_aux_oe, RW, 1 bit */
#define DP_AUX_PWDNB_SHIFT                                         9
#define DP_AUX_PWDNB_MASK                                          0x00000200 /* dp_aux_pwdnb, RW, 1 bit */
#define DP_AUX_VOD_TUNE_SHIFT                                      10
#define DP_AUX_VOD_TUNE_MASK                                       0x00000400 /* dp_aux_vod_tune, RW, 1 bit */
#define DP_AUX_OE_SEL_SHIFT                                        11
#define DP_AUX_OE_SEL_MASK                                         0x00000800 /* dp_aux_oe_sel, RW, 1 bit */
#define DP_AUX_DREN_SEL_SHIFT                                      12
#define DP_AUX_DREN_SEL_MASK                                       0x00001000 /* dp_aux_dren_sel, RW, 1 bit */

#define DPTX_SCTRL_DPTX_HPD_CFG                                    0x00f0
#define CFG_DPTX_HPD_SHIFT                                         0
#define CFG_DPTX_HPD_MASK                                          0x00000001 /* cfg_dptx_hpd, RW, 1 bit */

#define DPTX_SCTRL_DPTX_PHY_CFG                                    0x00f4
#define DPALT_DISABLE_ACK_SHIFT                                    0
#define DPALT_DISABLE_ACK_MASK                                     0x00000001 /* dpalt_disable_ack, RW, 1 bit */
#define PIPE_LANE0_PCLKCHANGEACK_SHIFT                             1
#define PIPE_LANE0_PCLKCHANGEACK_MASK                              0x00000002 /* pipe_lane0_pclkchangeack, RW, 1 bit */
#define PIPE_LANE1_PCLKCHANGEACK_SHIFT                             2
#define PIPE_LANE1_PCLKCHANGEACK_MASK                              0x00000004 /* pipe_lane1_pclkchangeack, RW, 1 bit */
#define PIPE_LANE0_MAXPCLKREQ_SHIFT                                3
#define PIPE_LANE0_MAXPCLKREQ_MASK                                 0x00000018 /* pipe_lane0_maxpclkreq, RW, 2 bit */
#define PIPE_LANE1_MAXPCLKREQ_SHIFT                                5
#define PIPE_LANE1_MAXPCLKREQ_MASK                                 0x00000060 /* pipe_lane1_maxpclkreq, RW, 2 bit */
#define DP_PIPE_LANE0_DISABLE_SHIFT                                7
#define DP_PIPE_LANE0_DISABLE_MASK                                 0x00000080 /* dp_pipe_lane0_disable, RW, 1 bit */
#define DP_PIPE_LANE1_DISABLE_SHIFT                                8
#define DP_PIPE_LANE1_DISABLE_MASK                                 0x00000100 /* dp_pipe_lane1_disable, RW, 1 bit */
#define DP_PIPE_TX0_DETECTRX_SHIFT                                 9
#define DP_PIPE_TX0_DETECTRX_MASK                                  0x00000200 /* dp_pipe_tx0_detectrx, RW, 1 bit */
#define DP_PIPE_TX1_DETECTRX_SHIFT                                 10
#define DP_PIPE_TX1_DETECTRX_MASK                                  0x00000400 /* dp_pipe_tx1_detectrx, RW, 1 bit */
#define DP_PIPE_LANE0_MAXPCLK_DIV_RATIO_SHIFT                      11
#define DP_PIPE_LANE0_MAXPCLK_DIV_RATIO_MASK                       0x00007800 /* dp_pipe_lane0_maxpclk_div_ratio, RW, 4 bit */
#define DP_PIPE_LANE1_MAXPCLK_DIV_RATIO_SHIFT                      15
#define DP_PIPE_LANE1_MAXPCLK_DIV_RATIO_MASK                       0x00078000 /* dp_pipe_lane1_maxpclk_div_ratio, RW, 4 bit */

#define DPTX_SCTRL_COMBO_PHY_OBSERVE2                              0x00f8
#define PIPE_LANE0_DATABUSWIDTH_SHIFT                              0
#define PIPE_LANE0_DATABUSWIDTH_MASK                               0x00000003 /* pipe_lane0_databuswidth, RO, 2 bit */
#define PIPE_LANE1_DATABUSWIDTH_SHIFT                              2
#define PIPE_LANE1_DATABUSWIDTH_MASK                               0x0000000c /* pipe_lane1_databuswidth, RO, 2 bit */
#define PHY0_MPLLB_FORCE_ACK_SHIFT                                 4
#define PHY0_MPLLB_FORCE_ACK_MASK                                  0x00000010 /* phy0_mpllb_force_ack, RO, 1 bit */
#define PHY0_MPLLB_STATE_SHIFT                                     5
#define PHY0_MPLLB_STATE_MASK                                      0x00000020 /* phy0_mpllb_state, RO, 1 bit */
#define PHY0_MPLLB_WORD_SYNC_CLK_EN_SHIFT                          6
#define PHY0_MPLLB_WORD_SYNC_CLK_EN_MASK                           0x00000040 /* phy0_mpllb_word_sync_clk_en, RO, 1 bit */
#define DP_PIPE_LANE0_REF_CLK_REQ_N_SHIFT                          7
#define DP_PIPE_LANE0_REF_CLK_REQ_N_MASK                           0x00000080 /* dp_pipe_lane0_ref_clk_req_n, RO, 1 bit */
#define DP_PIPE_LANE1_REF_CLK_REQ_N_SHIFT                          8
#define DP_PIPE_LANE1_REF_CLK_REQ_N_MASK                           0x00000100 /* dp_pipe_lane1_ref_clk_req_n, RO, 1 bit */

#define DPTX_SCTRL_DPTX_PHY_CFG2                                   0x00fc
#define DP_PIPE_LANE0_PROTOCOL_SHIFT                               0
#define DP_PIPE_LANE0_PROTOCOL_MASK                                0x0000000f /* dp_pipe_lane0_protocol, RW, 4 bit */
#define DP_PIPE_LANE1_PROTOCOL_SHIFT                               4
#define DP_PIPE_LANE1_PROTOCOL_MASK                                0x000000f0 /* dp_pipe_lane1_protocol, RW, 4 bit */
#define PHY0_MPLLB_FORCE_EN_SHIFT                                  8
#define PHY0_MPLLB_FORCE_EN_MASK                                   0x00000100 /* phy0_mpllb_force_en, RW, 1 bit */

#define DPTX_SCTRL_IPTEST_AUX_SEL_CFG                              0x0100
#define CFG_IPTEST_AUX_SEL_SHIFT                                   0
#define CFG_IPTEST_AUX_SEL_MASK                                    0x00000001 /* cfg_iptest_aux_sel, RW, 1 bit */

#define DPTX_SCTRL_POWERDOWN_RATE_SYNC_BYPASS_CFG                  0x0104
#define CFG_POWERDOWN_RATE_SYNC_BYPASS_SHIFT                       0
#define CFG_POWERDOWN_RATE_SYNC_BYPASS_MASK                        0x00000001 /* cfg_powerdown_rate_sync_bypass, RW, 1 bit */

#define DPTX_SCTRL_DPTX_CRG_STATE_SIGNAL_OBSERVE                   0x0108
#define ST_CLK_DPTX_LINK_EXT_SDP_TX0_GATE_SHIFT                    0
#define ST_CLK_DPTX_LINK_EXT_SDP_TX0_GATE_MASK                     0x00000001 /* st_clk_dptx_link_ext_sdp_tx0_gate, RO, 1 bit */
#define ST_CLK_DPTX_LINK_EXT_SDP_TX1_GATE_SHIFT                    1
#define ST_CLK_DPTX_LINK_EXT_SDP_TX1_GATE_MASK                     0x00000002 /* st_clk_dptx_link_ext_sdp_tx1_gate, RO, 1 bit */
#define ST_CLK_DPTX_LINK_EXT_SDP_TX2_GATE_SHIFT                    2
#define ST_CLK_DPTX_LINK_EXT_SDP_TX2_GATE_MASK                     0x00000004 /* st_clk_dptx_link_ext_sdp_tx2_gate, RO, 1 bit */
#define ST_CLK_DPTX_LINK_EXT_SDP_TX3_GATE_SHIFT                    3
#define ST_CLK_DPTX_LINK_EXT_SDP_TX3_GATE_MASK                     0x00000008 /* st_clk_dptx_link_ext_sdp_tx3_gate, RO, 1 bit */
#define ST_CLK_DPTX_PIXEL_VG0_GATE_SHIFT                           4
#define ST_CLK_DPTX_PIXEL_VG0_GATE_MASK                            0x00000010 /* st_clk_dptx_pixel_vg0_gate, RO, 1 bit */
#define ST_CLK_DPTX_PIXEL_VG1_GATE_SHIFT                           5
#define ST_CLK_DPTX_PIXEL_VG1_GATE_MASK                            0x00000020 /* st_clk_dptx_pixel_vg1_gate, RO, 1 bit */
#define ST_CLK_DPTX_PIXEL_VG2_GATE_SHIFT                           6
#define ST_CLK_DPTX_PIXEL_VG2_GATE_MASK                            0x00000040 /* st_clk_dptx_pixel_vg2_gate, RO, 1 bit */
#define ST_CLK_DPTX_PIXEL_VG3_GATE_SHIFT                           7
#define ST_CLK_DPTX_PIXEL_VG3_GATE_MASK                            0x00000080 /* st_clk_dptx_pixel_vg3_gate, RO, 1 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG0                                   0x010c
#define CFG_DPTX_HBP_VG0_SHIFT                                     0
#define CFG_DPTX_HBP_VG0_MASK                                      0x0000ffff /* cfg_dptx_hbp_vg0, RW, 16 bit */
#define CFG_DPTX_HSA_VG0_SHIFT                                     16
#define CFG_DPTX_HSA_VG0_MASK                                      0xffff0000 /* cfg_dptx_hsa_vg0, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG1                                   0x0110
#define CFG_DPTX_HFP_VG0_SHIFT                                     0
#define CFG_DPTX_HFP_VG0_MASK                                      0x0000ffff /* cfg_dptx_hfp_vg0, RW, 16 bit */
#define CFG_DPTX_HACT_VG0_SHIFT                                    16
#define CFG_DPTX_HACT_VG0_MASK                                     0xffff0000 /* cfg_dptx_hact_vg0, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG2                                   0x0114
#define CFG_DPTX_VBP_VG0_SHIFT                                     0
#define CFG_DPTX_VBP_VG0_MASK                                      0x0000ffff /* cfg_dptx_vbp_vg0, RW, 16 bit */
#define CFG_DPTX_VSA_VG0_SHIFT                                     16
#define CFG_DPTX_VSA_VG0_MASK                                      0xffff0000 /* cfg_dptx_vsa_vg0, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG0_CFG3                                   0x0118
#define CFG_DPTX_VFP_VG0_SHIFT                                     0
#define CFG_DPTX_VFP_VG0_MASK                                      0x0000ffff /* cfg_dptx_vfp_vg0, RW, 16 bit */
#define CFG_DPTX_VACT_VG0_SHIFT                                    16
#define CFG_DPTX_VACT_VG0_MASK                                     0xffff0000 /* cfg_dptx_vact_vg0, RW, 16 bit */

#define DPTX_SCTRL_DPTX_NONSECURE_INTR_STATUS                      0x011c
#define NONSECURE_INTR_STATUS_SHIFT                                0
#define NONSECURE_INTR_STATUS_MASK                                 0x000003ff /* nonsecure_intr_status, RO, 10 bit */

#define DPTX_SCTRL_DPTX_MESSAGEBUS_PREADY_TIMEOUT                  0x0120

#define DPTX_SCTRL_DPTX_SUBSYS_CLKRST_BYPASS                       0x0124
#define CFG_DPTX_MESSAGEBUS_CLKRST_BYPASS_SHIFT                    0
#define CFG_DPTX_MESSAGEBUS_CLKRST_BYPASS_MASK                     0x00000001 /* cfg_dptx_messagebus_clkrst_bypass, RW, 1 bit */
#define CFG_DPTX_CONTROLLER_CLKRST_BYPASS_SHIFT                    1
#define CFG_DPTX_CONTROLLER_CLKRST_BYPASS_MASK                     0x00000002 /* cfg_dptx_controller_clkrst_bypass, RW, 1 bit */
#define CFG_DP_ESM_CLKRST_BYPASS_SHIFT                             2
#define CFG_DP_ESM_CLKRST_BYPASS_MASK                              0x00000004 /* cfg_dptx_esm_clkrst_bypass, RW, 1 bit */
#define CFG_DP_TRNG_CLKRST_BYPASS_SHIFT                            3
#define CFG_DP_TRNG_CLKRST_BYPASS_MASK                             0x00000008 /* cfg_dptx_trng_clkrst_bypass, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG0                                0x0200
#define CFG_EXT_SDP_TX1_INT_ENABLE_SHIFT                           0
#define CFG_EXT_SDP_TX1_INT_ENABLE_MASK                            0x00000001 /* cfg_ext_sdp_tx1_int_enable, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG1                                0x0204
#define CFG_EXT_SDP_TX1_ENABLE1_SHIFT                              0
#define CFG_EXT_SDP_TX1_ENABLE1_MASK                               0x00000001 /* cfg_ext_sdp_tx1_enable1, RW, 1 bit */
#define CFG_EXT_SDP_TX1_ENABLE2_SHIFT                              1
#define CFG_EXT_SDP_TX1_ENABLE2_MASK                               0x00000002 /* cfg_ext_sdp_tx1_enable2, RW, 1 bit */
#define CFG_EXT_SDP_TX1_ENABLE3_SHIFT                              2
#define CFG_EXT_SDP_TX1_ENABLE3_MASK                               0x00000004 /* cfg_ext_sdp_tx1_enable3, RW, 1 bit */
#define CFG_EXT_SDP_TX1_ENABLE4_SHIFT                              3
#define CFG_EXT_SDP_TX1_ENABLE4_MASK                               0x00000008 /* cfg_ext_sdp_tx1_enable4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG2                                0x0208
#define CFG_EXT_SDP_TX1_LINE_NUM3_SHIFT                            0
#define CFG_EXT_SDP_TX1_LINE_NUM3_MASK                             0x0000ffff /* cfg_ext_sdp_tx1_line_num3, RW, 16 bit */
#define CFG_EXT_SDP_TX1_LINE_NUM4_SHIFT                            16
#define CFG_EXT_SDP_TX1_LINE_NUM4_MASK                             0xffff0000 /* cfg_ext_sdp_tx1_line_num4, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG3                                0x020c
#define CFG_EXT_SDP_TX1_LINE_NUM1_SHIFT                            0
#define CFG_EXT_SDP_TX1_LINE_NUM1_MASK                             0x0000ffff /* cfg_ext_sdp_tx1_line_num1, RW, 16 bit */
#define CFG_EXT_SDP_TX1_LINE_NUM2_SHIFT                            16
#define CFG_EXT_SDP_TX1_LINE_NUM2_MASK                             0xffff0000 /* cfg_ext_sdp_tx1_line_num2, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG4                                0x0210
#define CFG_EXT_SDP_TX1_LEN1_SHIFT                                 0
#define CFG_EXT_SDP_TX1_LEN1_MASK                                  0x00000003 /* cfg_ext_sdp_tx1_len1, RW, 2 bit */
#define CFG_EXT_SDP_TX1_LEN2_SHIFT                                 2
#define CFG_EXT_SDP_TX1_LEN2_MASK                                  0x0000000c /* cfg_ext_sdp_tx1_len2, RW, 2 bit */
#define CFG_EXT_SDP_TX1_LEN3_SHIFT                                 4
#define CFG_EXT_SDP_TX1_LEN3_MASK                                  0x00000030 /* cfg_ext_sdp_tx1_len3, RW, 2 bit */
#define CFG_EXT_SDP_TX1_LEN4_SHIFT                                 6
#define CFG_EXT_SDP_TX1_LEN4_MASK                                  0x000000c0 /* cfg_ext_sdp_tx1_len4, RW, 2 bit */
#define CFG_EXT_SDP_TX1_HORIZONTAL1_SHIFT                          8
#define CFG_EXT_SDP_TX1_HORIZONTAL1_MASK                           0x00000100 /* cfg_ext_sdp_tx1_horizontal1, RW, 1 bit */
#define CFG_EXT_SDP_TX1_HORIZONTAL2_SHIFT                          9
#define CFG_EXT_SDP_TX1_HORIZONTAL2_MASK                           0x00000200 /* cfg_ext_sdp_tx1_horizontal2, RW, 1 bit */
#define CFG_EXT_SDP_TX1_HORIZONTAL3_SHIFT                          10
#define CFG_EXT_SDP_TX1_HORIZONTAL3_MASK                           0x00000400 /* cfg_ext_sdp_tx1_horizontal3, RW, 1 bit */
#define CFG_EXT_SDP_TX1_HORIZONTAL4_SHIFT                          11
#define CFG_EXT_SDP_TX1_HORIZONTAL4_MASK                           0x00000800 /* cfg_ext_sdp_tx1_horizontal4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_ERR                                 0x021c
#define EXT_SDP_TX1_APB_ERR1_SHIFT                                 0
#define EXT_SDP_TX1_APB_ERR1_MASK                                  0x00000001 /* ext_sdp_tx1_apb_err1, HSRW, 1 bit */
#define EXT_SDP_TX1_APB_ERR2_SHIFT                                 1
#define EXT_SDP_TX1_APB_ERR2_MASK                                  0x00000002 /* ext_sdp_tx1_apb_err2, HSRW, 1 bit */
#define EXT_SDP_TX1_APB_ERR3_SHIFT                                 2
#define EXT_SDP_TX1_APB_ERR3_MASK                                  0x00000004 /* ext_sdp_tx1_apb_err3, HSRW, 1 bit */
#define EXT_SDP_TX1_APB_ERR4_SHIFT                                 3
#define EXT_SDP_TX1_APB_ERR4_MASK                                  0x00000008 /* ext_sdp_tx1_apb_err4, HSRW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX1_CFG5                                0x0220

#define DPTX_SCTRL_EXT_SDP_TX1_CFG6                                0x0224

#define DPTX_SCTRL_EXT_SDP_TX1_CFG7                                0x0228

#define DPTX_SCTRL_EXT_SDP_TX1_CFG8                                0x022c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG9                                0x0230

#define DPTX_SCTRL_EXT_SDP_TX1_CFG10                               0x0234

#define DPTX_SCTRL_EXT_SDP_TX1_CFG11                               0x0238

#define DPTX_SCTRL_EXT_SDP_TX1_CFG12                               0x023c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG13                               0x0240

#define DPTX_SCTRL_EXT_SDP_TX1_CFG14                               0x0244

#define DPTX_SCTRL_EXT_SDP_TX1_CFG15                               0x0248

#define DPTX_SCTRL_EXT_SDP_TX1_CFG16                               0x024c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG17                               0x0250

#define DPTX_SCTRL_EXT_SDP_TX1_CFG18                               0x0254

#define DPTX_SCTRL_EXT_SDP_TX1_CFG19                               0x0258

#define DPTX_SCTRL_EXT_SDP_TX1_CFG20                               0x025c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG21                               0x0260

#define DPTX_SCTRL_EXT_SDP_TX1_CFG22                               0x0264

#define DPTX_SCTRL_EXT_SDP_TX1_CFG23                               0x0268

#define DPTX_SCTRL_EXT_SDP_TX1_CFG24                               0x026c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG25                               0x0270

#define DPTX_SCTRL_EXT_SDP_TX1_CFG26                               0x0274

#define DPTX_SCTRL_EXT_SDP_TX1_CFG27                               0x0278

#define DPTX_SCTRL_EXT_SDP_TX1_CFG28                               0x027c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG29                               0x0280

#define DPTX_SCTRL_EXT_SDP_TX1_CFG30                               0x0284

#define DPTX_SCTRL_EXT_SDP_TX1_CFG31                               0x0288

#define DPTX_SCTRL_EXT_SDP_TX1_CFG32                               0x028c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG33                               0x0290

#define DPTX_SCTRL_EXT_SDP_TX1_CFG34                               0x0294

#define DPTX_SCTRL_EXT_SDP_TX1_CFG35                               0x0298

#define DPTX_SCTRL_EXT_SDP_TX1_CFG36                               0x029c

#define DPTX_SCTRL_EXT_SDP_TX1_CFG37                               0x02a0

#define DPTX_SCTRL_EXT_SDP_TX1_CFG38                               0x02a4

#define DPTX_SCTRL_EXT_SDP_TX1_CFG39                               0x02a8

#define DPTX_SCTRL_EXT_SDP_TX1_CFG40                               0x02ac

#define DPTX_SCTRL_DPTX_VG1_CFG4                                   0x02b0
#define DPTX_IVG1_ERR_SHIFT                                        0
#define DPTX_IVG1_ERR_MASK                                         0x00000003 /* dptx_ivg1_err, RO, 2 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG5                                   0x02b4
#define DPTX_IVG1_STATE_SHIFT                                      0
#define DPTX_IVG1_STATE_MASK                                       0x0000001f /* dptx_ivg1_state, RO, 5 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG6                                   0x02b8
#define CFG_DPTX_IVG1_EN_SHIFT                                     0
#define CFG_DPTX_IVG1_EN_MASK                                      0x00000001 /* cfg_dptx_ivg1_en, RW, 1 bit */
#define CFG_DPTX_DPMODE_VG1_SHIFT                                  1
#define CFG_DPTX_DPMODE_VG1_MASK                                   0x0000000e /* cfg_dptx_dpmode_vg1, RW, 3 bit */
#define CFG_DPTX_COLOR_DEPTH_VG1_SHIFT                             4
#define CFG_DPTX_COLOR_DEPTH_VG1_MASK                              0x00000030 /* cfg_dptx_color_depth_vg1, RW, 2 bit */
#define CFG_DPTX_INTR_NUM_VG1_SHIFT                                6
#define CFG_DPTX_INTR_NUM_VG1_MASK                                 0x003fffc0 /* cfg_dptx_intr_num_vg1, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG0                                   0x02bc
#define CFG_DPTX_HBP_VG1_SHIFT                                     0
#define CFG_DPTX_HBP_VG1_MASK                                      0x0000ffff /* cfg_dptx_hbp_vg1, RW, 16 bit */
#define CFG_DPTX_HSA_VG1_SHIFT                                     16
#define CFG_DPTX_HSA_VG1_MASK                                      0xffff0000 /* cfg_dptx_hsa_vg1, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG1                                   0x02c0
#define CFG_DPTX_HFP_VG1_SHIFT                                     0
#define CFG_DPTX_HFP_VG1_MASK                                      0x0000ffff /* cfg_dptx_hfp_vg1, RW, 16 bit */
#define CFG_DPTX_HACT_VG1_SHIFT                                    16
#define CFG_DPTX_HACT_VG1_MASK                                     0xffff0000 /* cfg_dptx_hact_vg1, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG2                                   0x02c4
#define CFG_DPTX_VBP_VG1_SHIFT                                     0
#define CFG_DPTX_VBP_VG1_MASK                                      0x0000ffff /* cfg_dptx_vbp_vg1, RW, 16 bit */
#define CFG_DPTX_VSA_VG1_SHIFT                                     16
#define CFG_DPTX_VSA_VG1_MASK                                      0xffff0000 /* cfg_dptx_vsa_vg1, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG1_CFG3                                   0x02c8
#define CFG_DPTX_VFP_VG1_SHIFT                                     0
#define CFG_DPTX_VFP_VG1_MASK                                      0x0000ffff /* cfg_dptx_vfp_vg1, RW, 16 bit */
#define CFG_DPTX_VACT_VG1_SHIFT                                    16
#define CFG_DPTX_VACT_VG1_MASK                                     0xffff0000 /* cfg_dptx_vact_vg1, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG0                                0x0300
#define CFG_EXT_SDP_TX2_INT_ENABLE_SHIFT                           0
#define CFG_EXT_SDP_TX2_INT_ENABLE_MASK                            0x00000001 /* cfg_ext_sdp_tx2_int_enable, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG1                                0x0304
#define CFG_EXT_SDP_TX2_ENABLE1_SHIFT                              0
#define CFG_EXT_SDP_TX2_ENABLE1_MASK                               0x00000001 /* cfg_ext_sdp_tx2_enable1, RW, 1 bit */
#define CFG_EXT_SDP_TX2_ENABLE2_SHIFT                              1
#define CFG_EXT_SDP_TX2_ENABLE2_MASK                               0x00000002 /* cfg_ext_sdp_tx2_enable2, RW, 1 bit */
#define CFG_EXT_SDP_TX2_ENABLE3_SHIFT                              2
#define CFG_EXT_SDP_TX2_ENABLE3_MASK                               0x00000004 /* cfg_ext_sdp_tx2_enable3, RW, 1 bit */
#define CFG_EXT_SDP_TX2_ENABLE4_SHIFT                              3
#define CFG_EXT_SDP_TX2_ENABLE4_MASK                               0x00000008 /* cfg_ext_sdp_tx2_enable4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG2                                0x0308
#define CFG_EXT_SDP_TX2_LINE_NUM3_SHIFT                            0
#define CFG_EXT_SDP_TX2_LINE_NUM3_MASK                             0x0000ffff /* cfg_ext_sdp_tx2_line_num3, RW, 16 bit */
#define CFG_EXT_SDP_TX2_LINE_NUM4_SHIFT                            16
#define CFG_EXT_SDP_TX2_LINE_NUM4_MASK                             0xffff0000 /* cfg_ext_sdp_tx2_line_num4, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG3                                0x030c
#define CFG_EXT_SDP_TX2_LINE_NUM1_SHIFT                            0
#define CFG_EXT_SDP_TX2_LINE_NUM1_MASK                             0x0000ffff /* cfg_ext_sdp_tx2_line_num1, RW, 16 bit */
#define CFG_EXT_SDP_TX2_LINE_NUM2_SHIFT                            16
#define CFG_EXT_SDP_TX2_LINE_NUM2_MASK                             0xffff0000 /* cfg_ext_sdp_tx2_line_num2, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG4                                0x0310
#define CFG_EXT_SDP_TX2_LEN1_SHIFT                                 0
#define CFG_EXT_SDP_TX2_LEN1_MASK                                  0x00000003 /* cfg_ext_sdp_tx2_len1, RW, 2 bit */
#define CFG_EXT_SDP_TX2_LEN2_SHIFT                                 2
#define CFG_EXT_SDP_TX2_LEN2_MASK                                  0x0000000c /* cfg_ext_sdp_tx2_len2, RW, 2 bit */
#define CFG_EXT_SDP_TX2_LEN3_SHIFT                                 4
#define CFG_EXT_SDP_TX2_LEN3_MASK                                  0x00000030 /* cfg_ext_sdp_tx2_len3, RW, 2 bit */
#define CFG_EXT_SDP_TX2_LEN4_SHIFT                                 6
#define CFG_EXT_SDP_TX2_LEN4_MASK                                  0x000000c0 /* cfg_ext_sdp_tx2_len4, RW, 2 bit */
#define CFG_EXT_SDP_TX2_HORIZONTAL1_SHIFT                          8
#define CFG_EXT_SDP_TX2_HORIZONTAL1_MASK                           0x00000100 /* cfg_ext_sdp_tx2_horizontal1, RW, 1 bit */
#define CFG_EXT_SDP_TX2_HORIZONTAL2_SHIFT                          9
#define CFG_EXT_SDP_TX2_HORIZONTAL2_MASK                           0x00000200 /* cfg_ext_sdp_tx2_horizontal2, RW, 1 bit */
#define CFG_EXT_SDP_TX2_HORIZONTAL3_SHIFT                          10
#define CFG_EXT_SDP_TX2_HORIZONTAL3_MASK                           0x00000400 /* cfg_ext_sdp_tx2_horizontal3, RW, 1 bit */
#define CFG_EXT_SDP_TX2_HORIZONTAL4_SHIFT                          11
#define CFG_EXT_SDP_TX2_HORIZONTAL4_MASK                           0x00000800 /* cfg_ext_sdp_tx2_horizontal4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_ERR                                 0x031c
#define EXT_SDP_TX2_APB_ERR1_SHIFT                                 0
#define EXT_SDP_TX2_APB_ERR1_MASK                                  0x00000001 /* ext_sdp_tx2_apb_err1, HSRW, 1 bit */
#define EXT_SDP_TX2_APB_ERR2_SHIFT                                 1
#define EXT_SDP_TX2_APB_ERR2_MASK                                  0x00000002 /* ext_sdp_tx2_apb_err2, HSRW, 1 bit */
#define EXT_SDP_TX2_APB_ERR3_SHIFT                                 2
#define EXT_SDP_TX2_APB_ERR3_MASK                                  0x00000004 /* ext_sdp_tx2_apb_err3, HSRW, 1 bit */
#define EXT_SDP_TX2_APB_ERR4_SHIFT                                 3
#define EXT_SDP_TX2_APB_ERR4_MASK                                  0x00000008 /* ext_sdp_tx2_apb_err4, HSRW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX2_CFG5                                0x0320

#define DPTX_SCTRL_EXT_SDP_TX2_CFG6                                0x0324

#define DPTX_SCTRL_EXT_SDP_TX2_CFG7                                0x0328

#define DPTX_SCTRL_EXT_SDP_TX2_CFG8                                0x032c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG9                                0x0330

#define DPTX_SCTRL_EXT_SDP_TX2_CFG10                               0x0334

#define DPTX_SCTRL_EXT_SDP_TX2_CFG11                               0x0338

#define DPTX_SCTRL_EXT_SDP_TX2_CFG12                               0x033c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG13                               0x0340

#define DPTX_SCTRL_EXT_SDP_TX2_CFG14                               0x0344

#define DPTX_SCTRL_EXT_SDP_TX2_CFG15                               0x0348

#define DPTX_SCTRL_EXT_SDP_TX2_CFG16                               0x034c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG17                               0x0350

#define DPTX_SCTRL_EXT_SDP_TX2_CFG18                               0x0354

#define DPTX_SCTRL_EXT_SDP_TX2_CFG19                               0x0358

#define DPTX_SCTRL_EXT_SDP_TX2_CFG20                               0x035c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG21                               0x0360

#define DPTX_SCTRL_EXT_SDP_TX2_CFG22                               0x0364

#define DPTX_SCTRL_EXT_SDP_TX2_CFG23                               0x0368

#define DPTX_SCTRL_EXT_SDP_TX2_CFG24                               0x036c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG25                               0x0370

#define DPTX_SCTRL_EXT_SDP_TX2_CFG26                               0x0374

#define DPTX_SCTRL_EXT_SDP_TX2_CFG27                               0x0378

#define DPTX_SCTRL_EXT_SDP_TX2_CFG28                               0x037c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG29                               0x0380

#define DPTX_SCTRL_EXT_SDP_TX2_CFG30                               0x0384

#define DPTX_SCTRL_EXT_SDP_TX2_CFG31                               0x0388

#define DPTX_SCTRL_EXT_SDP_TX2_CFG32                               0x038c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG33                               0x0390

#define DPTX_SCTRL_EXT_SDP_TX2_CFG34                               0x0394

#define DPTX_SCTRL_EXT_SDP_TX2_CFG35                               0x0398

#define DPTX_SCTRL_EXT_SDP_TX2_CFG36                               0x039c

#define DPTX_SCTRL_EXT_SDP_TX2_CFG37                               0x03a0

#define DPTX_SCTRL_EXT_SDP_TX2_CFG38                               0x03a4

#define DPTX_SCTRL_EXT_SDP_TX2_CFG39                               0x03a8

#define DPTX_SCTRL_EXT_SDP_TX2_CFG40                               0x03ac

#define DPTX_SCTRL_DPTX_VG2_CFG4                                   0x03b0
#define DPTX_IVG2_ERR_SHIFT                                        0
#define DPTX_IVG2_ERR_MASK                                         0x00000003 /* dptx_ivg2_err, RO, 2 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG5                                   0x03b4
#define DPTX_IVG2_STATE_SHIFT                                      0
#define DPTX_IVG2_STATE_MASK                                       0x0000001f /* dptx_ivg2_state, RO, 5 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG6                                   0x03b8
#define CFG_DPTX_IVG2_EN_SHIFT                                     0
#define CFG_DPTX_IVG2_EN_MASK                                      0x00000001 /* cfg_dptx_ivg2_en, RW, 1 bit */
#define CFG_DPTX_DPMODE_VG2_SHIFT                                  1
#define CFG_DPTX_DPMODE_VG2_MASK                                   0x0000000e /* cfg_dptx_dpmode_vg2, RW, 3 bit */
#define CFG_DPTX_COLOR_DEPTH_VG2_SHIFT                             4
#define CFG_DPTX_COLOR_DEPTH_VG2_MASK                              0x00000030 /* cfg_dptx_color_depth_vg2, RW, 2 bit */
#define CFG_DPTX_INTR_NUM_VG2_SHIFT                                6
#define CFG_DPTX_INTR_NUM_VG2_MASK                                 0x003fffc0 /* cfg_dptx_intr_num_vg2, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG0                                   0x03bc
#define CFG_DPTX_HBP_VG2_SHIFT                                     0
#define CFG_DPTX_HBP_VG2_MASK                                      0x0000ffff /* cfg_dptx_hbp_vg2, RW, 16 bit */
#define CFG_DPTX_HSA_VG2_SHIFT                                     16
#define CFG_DPTX_HSA_VG2_MASK                                      0xffff0000 /* cfg_dptx_hsa_vg2, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG1                                   0x03c0
#define CFG_DPTX_HFP_VG2_SHIFT                                     0
#define CFG_DPTX_HFP_VG2_MASK                                      0x0000ffff /* cfg_dptx_hfp_vg2, RW, 16 bit */
#define CFG_DPTX_HACT_VG2_SHIFT                                    16
#define CFG_DPTX_HACT_VG2_MASK                                     0xffff0000 /* cfg_dptx_hact_vg2, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG2                                   0x03c4
#define CFG_DPTX_VBP_VG2_SHIFT                                     0
#define CFG_DPTX_VBP_VG2_MASK                                      0x0000ffff /* cfg_dptx_vbp_vg2, RW, 16 bit */
#define CFG_DPTX_VSA_VG2_SHIFT                                     16
#define CFG_DPTX_VSA_VG2_MASK                                      0xffff0000 /* cfg_dptx_vsa_vg2, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG2_CFG3                                   0x03c8
#define CFG_DPTX_VFP_VG2_SHIFT                                     0
#define CFG_DPTX_VFP_VG2_MASK                                      0x0000ffff /* cfg_dptx_vfp_vg2, RW, 16 bit */
#define CFG_DPTX_VACT_VG2_SHIFT                                    16
#define CFG_DPTX_VACT_VG2_MASK                                     0xffff0000 /* cfg_dptx_vact_vg2, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG0                                0x0400
#define CFG_EXT_SDP_TX3_INT_ENABLE_SHIFT                           0
#define CFG_EXT_SDP_TX3_INT_ENABLE_MASK                            0x00000001 /* cfg_ext_sdp_tx3_int_enable, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG1                                0x0404
#define CFG_EXT_SDP_TX3_ENABLE1_SHIFT                              0
#define CFG_EXT_SDP_TX3_ENABLE1_MASK                               0x00000001 /* cfg_ext_sdp_tx3_enable1, RW, 1 bit */
#define CFG_EXT_SDP_TX3_ENABLE2_SHIFT                              1
#define CFG_EXT_SDP_TX3_ENABLE2_MASK                               0x00000002 /* cfg_ext_sdp_tx3_enable2, RW, 1 bit */
#define CFG_EXT_SDP_TX3_ENABLE3_SHIFT                              2
#define CFG_EXT_SDP_TX3_ENABLE3_MASK                               0x00000004 /* cfg_ext_sdp_tx3_enable3, RW, 1 bit */
#define CFG_EXT_SDP_TX3_ENABLE4_SHIFT                              3
#define CFG_EXT_SDP_TX3_ENABLE4_MASK                               0x00000008 /* cfg_ext_sdp_tx3_enable4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG2                                0x0408
#define CFG_EXT_SDP_TX3_LINE_NUM3_SHIFT                            0
#define CFG_EXT_SDP_TX3_LINE_NUM3_MASK                             0x0000ffff /* cfg_ext_sdp_tx3_line_num3, RW, 16 bit */
#define CFG_EXT_SDP_TX3_LINE_NUM4_SHIFT                            16
#define CFG_EXT_SDP_TX3_LINE_NUM4_MASK                             0xffff0000 /* cfg_ext_sdp_tx3_line_num4, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG3                                0x040c
#define CFG_EXT_SDP_TX3_LINE_NUM1_SHIFT                            0
#define CFG_EXT_SDP_TX3_LINE_NUM1_MASK                             0x0000ffff /* cfg_ext_sdp_tx3_line_num1, RW, 16 bit */
#define CFG_EXT_SDP_TX3_LINE_NUM2_SHIFT                            16
#define CFG_EXT_SDP_TX3_LINE_NUM2_MASK                             0xffff0000 /* cfg_ext_sdp_tx3_line_num2, RW, 16 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG4                                0x0410
#define CFG_EXT_SDP_TX3_LEN1_SHIFT                                 0
#define CFG_EXT_SDP_TX3_LEN1_MASK                                  0x00000003 /* cfg_ext_sdp_tx3_len1, RW, 2 bit */
#define CFG_EXT_SDP_TX3_LEN2_SHIFT                                 2
#define CFG_EXT_SDP_TX3_LEN2_MASK                                  0x0000000c /* cfg_ext_sdp_tx3_len2, RW, 2 bit */
#define CFG_EXT_SDP_TX3_LEN3_SHIFT                                 4
#define CFG_EXT_SDP_TX3_LEN3_MASK                                  0x00000030 /* cfg_ext_sdp_tx3_len3, RW, 2 bit */
#define CFG_EXT_SDP_TX3_LEN4_SHIFT                                 6
#define CFG_EXT_SDP_TX3_LEN4_MASK                                  0x000000c0 /* cfg_ext_sdp_tx3_len4, RW, 2 bit */
#define CFG_EXT_SDP_TX3_HORIZONTAL1_SHIFT                          8
#define CFG_EXT_SDP_TX3_HORIZONTAL1_MASK                           0x00000100 /* cfg_ext_sdp_tx3_horizontal1, RW, 1 bit */
#define CFG_EXT_SDP_TX3_HORIZONTAL2_SHIFT                          9
#define CFG_EXT_SDP_TX3_HORIZONTAL2_MASK                           0x00000200 /* cfg_ext_sdp_tx3_horizontal2, RW, 1 bit */
#define CFG_EXT_SDP_TX3_HORIZONTAL3_SHIFT                          10
#define CFG_EXT_SDP_TX3_HORIZONTAL3_MASK                           0x00000400 /* cfg_ext_sdp_tx3_horizontal3, RW, 1 bit */
#define CFG_EXT_SDP_TX3_HORIZONTAL4_SHIFT                          11
#define CFG_EXT_SDP_TX3_HORIZONTAL4_MASK                           0x00000800 /* cfg_ext_sdp_tx3_horizontal4, RW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_ERR                                 0x041c
#define EXT_SDP_TX3_APB_ERR1_SHIFT                                 0
#define EXT_SDP_TX3_APB_ERR1_MASK                                  0x00000001 /* ext_sdp_tx3_apb_err1, HSRW, 1 bit */
#define EXT_SDP_TX3_APB_ERR2_SHIFT                                 1
#define EXT_SDP_TX3_APB_ERR2_MASK                                  0x00000002 /* ext_sdp_tx3_apb_err2, HSRW, 1 bit */
#define EXT_SDP_TX3_APB_ERR3_SHIFT                                 2
#define EXT_SDP_TX3_APB_ERR3_MASK                                  0x00000004 /* ext_sdp_tx3_apb_err3, HSRW, 1 bit */
#define EXT_SDP_TX3_APB_ERR4_SHIFT                                 3
#define EXT_SDP_TX3_APB_ERR4_MASK                                  0x00000008 /* ext_sdp_tx3_apb_err4, HSRW, 1 bit */

#define DPTX_SCTRL_EXT_SDP_TX3_CFG5                                0x0420

#define DPTX_SCTRL_EXT_SDP_TX3_CFG6                                0x0424

#define DPTX_SCTRL_EXT_SDP_TX3_CFG7                                0x0428

#define DPTX_SCTRL_EXT_SDP_TX3_CFG8                                0x042c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG9                                0x0430

#define DPTX_SCTRL_EXT_SDP_TX3_CFG10                               0x0434

#define DPTX_SCTRL_EXT_SDP_TX3_CFG11                               0x0438

#define DPTX_SCTRL_EXT_SDP_TX3_CFG12                               0x043c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG13                               0x0440

#define DPTX_SCTRL_EXT_SDP_TX3_CFG14                               0x0444

#define DPTX_SCTRL_EXT_SDP_TX3_CFG15                               0x0448

#define DPTX_SCTRL_EXT_SDP_TX3_CFG16                               0x044c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG17                               0x0450

#define DPTX_SCTRL_EXT_SDP_TX3_CFG18                               0x0454

#define DPTX_SCTRL_EXT_SDP_TX3_CFG19                               0x0458

#define DPTX_SCTRL_EXT_SDP_TX3_CFG20                               0x045c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG21                               0x0460

#define DPTX_SCTRL_EXT_SDP_TX3_CFG22                               0x0464

#define DPTX_SCTRL_EXT_SDP_TX3_CFG23                               0x0468

#define DPTX_SCTRL_EXT_SDP_TX3_CFG24                               0x046c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG25                               0x0470

#define DPTX_SCTRL_EXT_SDP_TX3_CFG26                               0x0474

#define DPTX_SCTRL_EXT_SDP_TX3_CFG27                               0x0478

#define DPTX_SCTRL_EXT_SDP_TX3_CFG28                               0x047c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG29                               0x0480

#define DPTX_SCTRL_EXT_SDP_TX3_CFG30                               0x0484

#define DPTX_SCTRL_EXT_SDP_TX3_CFG31                               0x0488

#define DPTX_SCTRL_EXT_SDP_TX3_CFG32                               0x048c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG33                               0x0490

#define DPTX_SCTRL_EXT_SDP_TX3_CFG34                               0x0494

#define DPTX_SCTRL_EXT_SDP_TX3_CFG35                               0x0498

#define DPTX_SCTRL_EXT_SDP_TX3_CFG36                               0x049c

#define DPTX_SCTRL_EXT_SDP_TX3_CFG37                               0x04a0

#define DPTX_SCTRL_EXT_SDP_TX3_CFG38                               0x04a4

#define DPTX_SCTRL_EXT_SDP_TX3_CFG39                               0x04a8

#define DPTX_SCTRL_EXT_SDP_TX3_CFG40                               0x04ac

#define DPTX_SCTRL_DPTX_VG3_CFG4                                   0x04b0
#define DPTX_IVG3_ERR_SHIFT                                        0
#define DPTX_IVG3_ERR_MASK                                         0x00000003 /* dptx_ivg3_err, RO, 2 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG5                                   0x04b4
#define DPTX_IVG3_STATE_SHIFT                                      0
#define DPTX_IVG3_STATE_MASK                                       0x0000001f /* dptx_ivg3_state, RO, 5 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG6                                   0x04b8
#define CFG_DPTX_IVG3_EN_SHIFT                                     0
#define CFG_DPTX_IVG3_EN_MASK                                      0x00000001 /* cfg_dptx_ivg3_en, RW, 1 bit */
#define CFG_DPTX_DPMODE_VG3_SHIFT                                  1
#define CFG_DPTX_DPMODE_VG3_MASK                                   0x0000000e /* cfg_dptx_dpmode_vg3, RW, 3 bit */
#define CFG_DPTX_COLOR_DEPTH_VG3_SHIFT                             4
#define CFG_DPTX_COLOR_DEPTH_VG3_MASK                              0x00000030 /* cfg_dptx_color_depth_vg3, RW, 2 bit */
#define CFG_DPTX_INTR_NUM_VG3_SHIFT                                6
#define CFG_DPTX_INTR_NUM_VG3_MASK                                 0x003fffc0 /* cfg_dptx_intr_num_vg3, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG0                                   0x04bc
#define CFG_DPTX_HBP_VG3_SHIFT                                     0
#define CFG_DPTX_HBP_VG3_MASK                                      0x0000ffff /* cfg_dptx_hbp_vg3, RW, 16 bit */
#define CFG_DPTX_HSA_VG3_SHIFT                                     16
#define CFG_DPTX_HSA_VG3_MASK                                      0xffff0000 /* cfg_dptx_hsa_vg3, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG1                                   0x04c0
#define CFG_DPTX_HFP_VG3_SHIFT                                     0
#define CFG_DPTX_HFP_VG3_MASK                                      0x0000ffff /* cfg_dptx_hfp_vg3, RW, 16 bit */
#define CFG_DPTX_HACT_VG3_SHIFT                                    16
#define CFG_DPTX_HACT_VG3_MASK                                     0xffff0000 /* cfg_dptx_hact_vg3, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG2                                   0x04c4
#define CFG_DPTX_VBP_VG3_SHIFT                                     0
#define CFG_DPTX_VBP_VG3_MASK                                      0x0000ffff /* cfg_dptx_vbp_vg3, RW, 16 bit */
#define CFG_DPTX_VSA_VG3_SHIFT                                     16
#define CFG_DPTX_VSA_VG3_MASK                                      0xffff0000 /* cfg_dptx_vsa_vg3, RW, 16 bit */

#define DPTX_SCTRL_DPTX_VG3_CFG3                                   0x04c8
#define CFG_DPTX_VFP_VG3_SHIFT                                     0
#define CFG_DPTX_VFP_VG3_MASK                                      0x0000ffff /* cfg_dptx_vfp_vg3, RW, 16 bit */
#define CFG_DPTX_VACT_VG3_SHIFT                                    16
#define CFG_DPTX_VACT_VG3_MASK                                     0xffff0000 /* cfg_dptx_vact_vg3, RW, 16 bit */
#define DPTX_SCTRL_EXT_SDP_TX0_INTR_INT_RAW                        0x0500 /* ext_sdp_tx0_int_raw, W1C, 1 bit */
#define DPTX_SCTRL_EXT_SDP_TX0_INTR_INT_FORCE                      0x0504 /* ext_sdp_tx0_int_raw, W1S, 1 bit */
#define DPTX_SCTRL_EXT_SDP_TX0_INTR_INT_MASK                       0x0508 /* ext_sdp_tx0_int_mask, RW, 1 bit */
#define DPTX_SCTRL_EXT_SDP_TX0_INTR_INT_STATUS                     0x050c /* ext_sdp_tx0_int_status, RO, 1 bit */
#define EXT_SDP_TX0_INT_RAW_SHIFT                                  0
#define EXT_SDP_TX0_INT_RAW_MASK                                   0x00000001

#define DPTX_SCTRL_EXT_SDP_TX1_INTR_INT_RAW                        0x0510
#define DPTX_SCTRL_EXT_SDP_TX1_INTR_INT_FORCE                      0x0514
#define DPTX_SCTRL_EXT_SDP_TX1_INTR_INT_MASK                       0x0518
#define DPTX_SCTRL_EXT_SDP_TX1_INTR_INT_STATUS                     0x051c
#define EXT_SDP_TX1_INT_RAW_SHIFT                                  0 /* ext_sdp_tx1_int_raw, W1C, 1 bit */
#define EXT_SDP_TX1_INT_RAW_MASK                                   0x00000001

#define DPTX_SCTRL_EXT_SDP_TX2_INTR_INT_RAW                        0x0520
#define DPTX_SCTRL_EXT_SDP_TX2_INTR_INT_FORCE                      0x0524
#define DPTX_SCTRL_EXT_SDP_TX2_INTR_INT_MASK                       0x0528
#define DPTX_SCTRL_EXT_SDP_TX2_INTR_INT_STATUS                     0x052c
#define EXT_SDP_TX2_INT_RAW_SHIFT                                  0 /* ext_sdp_tx2_int_raw, W1C, 1 bit */
#define EXT_SDP_TX2_INT_RAW_MASK                                   0x00000001

#define DPTX_SCTRL_EXT_SDP_TX3_INTR_INT_RAW                        0x0530
#define DPTX_SCTRL_EXT_SDP_TX3_INTR_INT_FORCE                      0x0534
#define DPTX_SCTRL_EXT_SDP_TX3_INTR_INT_MASK                       0x0538
#define DPTX_SCTRL_EXT_SDP_TX3_INTR_INT_STATUS                     0x053c
#define EXT_SDP_TX3_INT_RAW_SHIFT                                  0 /* ext_sdp_tx3_int_raw, W1C, 1 bit */
#define EXT_SDP_TX3_INT_RAW_MASK                                   0x00000001

#define DPTX_SCTRL_VG0_INTR_INT_RAW                                0x0540
#define DPTX_SCTRL_VG0_INTR_INT_FORCE                              0x0544
#define DPTX_SCTRL_VG0_INTR_INT_MASK                               0x0548
#define DPTX_SCTRL_VG0_INTR_INT_STATUS                             0x054c
#define INTR_VG0_HSYNC_RAW_SHIFT                                   0 /* intr_vg0_hsync_raw, W1C, 1 bit */
#define INTR_VG0_HSYNC_RAW_MASK                                    0x00000001

#define DPTX_SCTRL_VG1_INTR_INT_RAW                                0x0550
#define DPTX_SCTRL_VG1_INTR_INT_FORCE                              0x0554
#define DPTX_SCTRL_VG1_INTR_INT_MASK                               0x0558
#define DPTX_SCTRL_VG1_INTR_INT_STATUS                             0x055c
#define INTR_VG1_HSYNC_RAW_SHIFT                                   0 /* intr_vg1_hsync_raw, W1C, 1 bit */
#define INTR_VG1_HSYNC_RAW_MASK                                    0x00000001

#define DPTX_SCTRL_VG2_INTR_INT_RAW                                0x0560
#define DPTX_SCTRL_VG2_INTR_INT_FORCE                              0x0564
#define DPTX_SCTRL_VG2_INTR_INT_MASK                               0x0568
#define DPTX_SCTRL_VG2_INTR_INT_STATUS                             0x056c
#define INTR_VG2_HSYNC_RAW_SHIFT                                   0 /* intr_vg2_hsync_raw, W1C, 1 bit */
#define INTR_VG2_HSYNC_RAW_MASK                                    0x00000001

#define DPTX_SCTRL_VG3_INTR_INT_RAW                                0x0570
#define DPTX_SCTRL_VG3_INTR_INT_FORCE                              0x0574
#define DPTX_SCTRL_VG3_INTR_INT_MASK                               0x0578
#define DPTX_SCTRL_VG3_INTR_INT_STATUS                             0x057c
#define INTR_VG3_HSYNC_RAW_SHIFT                                   0 /* intr_vg3_hsync_raw, W1C, 1 bit */
#define INTR_VG3_HSYNC_RAW_MASK                                    0x00000001

#define DPTX_SCTRL_DPALTDISABLE_INTR_INT_RAW                       0x0580
#define DPTX_SCTRL_DPALTDISABLE_INTR_INT_FORCE                     0x0584
#define DPTX_SCTRL_DPALTDISABLE_INTR_INT_MASK                      0x0588
#define DPTX_SCTRL_DPALTDISABLE_INTR_INT_STATUS                    0x058c
#define DPALT_DISABLE_PULSE_RAW_SHIFT                              0 /* dpalt_disable_pulse_raw, W1C, 1 bit */
#define DPALT_DISABLE_PULSE_RAW_MASK                               0

#define DPTX_SCTRL_DPTX_PHY_BUSY_CFG                               0x0600
#define DPTX_PHY_BUSY_CFG_SHIFT                                    0
#define DPTX_PHY_BUSY_CFG_MASK                                     0x00000001 /* dptx_phy_busy_cfg, RW, 1 bit */

#define DPTX_SCTRL_DPTX_PIPE_LANE_LINK_NUM_CFG                     0x0604
#define CFG_DPTX_PIPE_LANE0_LINK_NUM_SHIFT                         0
#define CFG_DPTX_PIPE_LANE0_LINK_NUM_MASK                          0x0000000f /* cfg_dptx_pipe_lane0_link_num, RW, 4 bit */
#define CFG_DPTX_PIPE_LANE1_LINK_NUM_SHIFT                         4
#define CFG_DPTX_PIPE_LANE1_LINK_NUM_MASK                          0x000000f0 /* cfg_dptx_pipe_lane1_link_num, RW, 4 bit */

#define DPTX_SCTRL_DPTX_MESSAGEBUS_RDATA_IDLE_CFG                  0x0608
#define CFG_DPTX_MESSAGEBUS_LANE0_RDATA_IDLE_SHIFT                 0
#define CFG_DPTX_MESSAGEBUS_LANE0_RDATA_IDLE_MASK                  0x00000001 /* cfg_dptx_messagebus_lane0_rdata_idle, RW, 1 bit */
#define CFG_DPTX_MESSAGEBUS_LANE1_RDATA_IDLE_SHIFT                 1
#define CFG_DPTX_MESSAGEBUS_LANE1_RDATA_IDLE_MASK                  0x00000002 /* cfg_dptx_messagebus_lane1_rdata_idle, RW, 1 bit */

#define DPTX_SCTRL_DPTX_SECURE_INTR_STATUS                         0x2000
#define SECURE_INTR_STATUS_SHIFT                                   0
#define SECURE_INTR_STATUS_MASK                                    0x00000007 /* secure_intr_status, RO, 3 bit */

#define DPTX_SCTRL_DPTX_ESM_DEBUG_TRIGGER                          0x2004
#define CFG_AES0_DEBUG_TRIGGER_SHIFT                               0 /* cfg_aes0_debug_trigger, W1P, 1 bit */

#define DPTX_SCTRL_DPTX_ESM_DEBUG_DATA                             0x2008

#define DPTX_SCTRL_DPTX_ESM_KPF_CFG0                               0x200c

#define DPTX_SCTRL_DPTX_ESM_KPF_CFG1                               0x2010

#define DPTX_SCTRL_DPTX_ESM_KPF_CFG2                               0x2014

#define DPTX_SCTRL_DPTX_ESM_KPF_CFG3                               0x2018

#define DPTX_SCTRL_DPTX_TRNG_RANDOM_OBSERVE                        0x201c
#define SKP_NONCE_VLD_SHIFT                                        0
#define SKP_NONCE_VLD_MASK                                         0x00000001 /* skp_nonce_vld, RO, 1 bit */

#define DPTX_SCTRL_DPTX_ESM_DIAG_OBSERVE                           0x2020

#define DPTX_SCTRL_DPTX_ESM_DIAG_UPD_CFG                           0x2024
#define DPTX_DIAG_OUT_UPD_SHIFT                                    0
#define DPTX_DIAG_OUT_UPD_MASK                                     0x00000001 /* dptx_diag_out_upd, HSRW, 1 bit */

#define DPTX_SCTRL_DPTX_TRNG_ZEROIZE_CFG                           0x2028
#define CFG_TRNG_CTL_ZEROIZE_SHIFT                                 0
#define CFG_TRNG_CTL_ZEROIZE_MASK                                  0x00000001 /* cfg_trng_ctl_zeroize, RW, 1 bit */

#define DPTX_SCTRL_DPTX_TRNG_OBSERVE                               0x202c
#define TRNG_CTL_SECURE_MODE_SHIFT                                 0
#define TRNG_CTL_SECURE_MODE_MASK                                  0x00000001 /* trng_ctl_secure_mode, RO, 1 bit */
#define TRNG_CTL_NONCE_MODE_SHIFT                                  1
#define TRNG_CTL_NONCE_MODE_MASK                                   0x00000002 /* trng_ctl_nonce_mode, RO, 1 bit */
#define TRNG_CTL_ALARM_SHIFT                                       2
#define TRNG_CTL_ALARM_MASK                                        0x00000004 /* trng_ctl_alarm, RO, 1 bit */

#define DPTX_SCTRL_DPTX_AXI_ADDRESS_HIGH                           0x2030
#define CFG_AXI_WADDR_HIGH_SHIFT                                   0
#define CFG_AXI_WADDR_HIGH_MASK                                    0x0000007f /* cfg_axi_waddr_high, RW, 6 bit */
#define CFG_AXI_RADDR_HIGH_SHIFT                                   6
#define CFG_AXI_RADDR_HIGH_MASK                                    0x00003f80 /* cfg_axi_raddr_high, RW, 6 bit */

#define DPTX_SCTRL_DPTX_ENCRYPTION_MODE_CFG                        0x2034
#define CFG_DPTX_ENCRYPTION_MODE_SHIFT                             0
#define CFG_DPTX_ENCRYPTION_MODE_MASK                              0x00000001 /* cfg_dptx_encryption_mode, RW, 1 bit */

#define DPTX_SCTRL_DPTX_ESM_AUX_TIMEOUT_OBSERVE                    0x2038
#define DPTX_ESM_AUX_TIMEOUT_SHIFT                                 0
#define DPTX_ESM_AUX_TIMEOUT_MASK                                  0x00000001 /* dptx_esm_aux_timeout, HSRW, 1 bit */

#define DPTX_SCTRL_DPTX_IDLE_CONFIG                                0x203c
#define DPTX_IDLE_SHIFT                                            0
#define DPTX_IDLE_MASK                                             0x00000001 /* dptx_idle, RW, 1 bit */

#define DPTX_SCTRL_DPTX_ESM_AXI_QOS_CONFIG                         0x2040
#define CFG_ESM_AXI_ARQOS_SHIFT                                    0
#define CFG_ESM_AXI_ARQOS_MASK                                     0x0000000f /* cfg_esm_axi_arqos, RW, 4 bit */
#define CFG_ESM_AXI_AWQOS_SHIFT                                    4
#define CFG_ESM_AXI_AWQOS_MASK                                     0x000000f0 /* cfg_esm_axi_awqos, RW, 4 bit */

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_STATE_OBSERVE0                 0x2044

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_STATE_OBSERVE1                 0x2048

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_STATE_OBSERVE2                 0x204c

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_SUBSTATE_OBSERVE0              0x2050

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_SUBSTATE_OBSERVE1              0x2054

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_SUBSTATE_OBSERVE2              0x2058

#define DPTX_SCTRL_DPTX_HDCP13_AUTH_STATE_OBSERVE_ENABLE           0x205c
#define DPTX_HDCP13_AUTH_SUBSTATE_ENABLE_SHIFT                     0
#define DPTX_HDCP13_AUTH_SUBSTATE_ENABLE_MASK                      0x00000001 /* dptx_hdcp13_auth_substate_enable, RW, 1 bit */
#define DPTX_HDCP13_AUTH_STATE_ENABLE_SHIFT                        1
#define DPTX_HDCP13_AUTH_STATE_ENABLE_MASK                         0x00000002 /* dptx_hdcp13_auth_state_enable, RW, 1 bit */

#define DPTX_SCTRL_DPTX_ESM_SID_CONFIG                             0x3bfc
#define SID_SEC_DP_ESM_SHIFT                                       0
#define SID_SEC_DP_ESM_MASK                                        0x000000ff /* sid_sec_dp_esm, RW, 8 bit */

#define DPTX_SCTRL_DPTX_ESM_SSID_CONFIG                            0x7bfc
#define SSID_SEC_DP_ESM_SHIFT                                      0
#define SSID_SEC_DP_ESM_MASK                                       0x000000ff /* ssid_sec_dp_esm, RW, 8 bit */
#define SSIDV_SEC_DP_ESM_SHIFT                                     8
#define SSIDV_SEC_DP_ESM_MASK                                      0x00000100 /* ssidv_sec_dp_esm, RW, 1 bit */
#define DPTX_SCTRL_VERSION_TAIL                                    0xbffc



/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg0_t
  * @address     0x0000
  * @brief       ext sdp tx0 int enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_int_enable :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg0_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg1_t
  * @address     0x0004
  * @brief       ext sdp tx0 enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_enable1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_enable2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_enable3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_enable4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg1_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg2_t
  * @address     0x0008
  * @brief       ext sdp3 tx0 and ext sdp4 tx0 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_line_num3 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx0_line_num4 : 16; /* RW, reset: 0x0000, cfg ext sdp3 and sdp4 tx0 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg2_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg3_t
  * @address     0x000c
  * @brief       ext sdp1 tx0 and ext sdp2 tx0 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_line_num1 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx0_line_num2 : 16; /* RW, reset: 0x0000, cfg ext sdp1 and sdp2 tx0 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg4_t
  * @address     0x0010
  * @brief       ext sdp tx0 length and tx0 time cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_len1        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx0_len2        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx0_len3        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx0_len4        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx0_horizontal1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_horizontal2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_horizontal3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx0_horizontal4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                  : 20; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg4_t;
/**
  * @union       dptx_sctrl_dp_mux_sel_cfg_t
  * @address     0x0014
  * @brief       dp subsys mux cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_phy_rst_mux_sel       :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_ipi0_mux_sel          :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_ipi1_mux_sel          :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_ipi2_mux_sel          :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_ipi3_mux_sel          :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_phy_lane0_rst_mux_sel :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_phy_lane1_rst_mux_sel :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_phy_lane2_rst_mux_sel :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_phy_lane3_rst_mux_sel :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dptx_testpin_mux_sel       :  2; /* RW, reset: 0x0,  */
        unsigned int reserved_0                     : 21; /* NA, reserved */
    } reg;
} dptx_sctrl_dp_mux_sel_cfg_t;
/**
  * @union       dptx_sctrl_combo_phy_observe_t
  * @address     0x0018
  * @brief       combo phy signals observation
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_phy_lane0_phystatus       :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane1_phystatus       :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane2_phystatus       :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane3_phystatus       :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane0_phystatus_async :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane1_phystatus_async :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane2_phystatus_async :  1; /* RO, reset: 0x1,  */
        unsigned int dptx_phy_lane3_phystatus_async :  1; /* RO, reset: 0x1,  */
        unsigned int reset_dptx_origin_phy_n        :  1; /* RO, reset: 0x0,  */
        unsigned int dptx_phy_width                 :  2; /* RO, reset: 0x1,  */
        unsigned int reset_dptx_origin_phy_lane0_n  :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_origin_phy_lane1_n  :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_origin_phy_lane2_n  :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_origin_phy_lane3_n  :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_dft_phy_n           :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_dft_phy_lane0_n     :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_dft_phy_lane1_n     :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_dft_phy_lane2_n     :  1; /* RO, reset: 0x0,  */
        unsigned int reset_dptx_dft_phy_lane3_n     :  1; /* RO, reset: 0x0,  */
        unsigned int mux_aux_dp_oe                  :  1; /* RO, reset: 0x0,  */
        unsigned int mux_aux_dp_dren                :  1; /* RO, reset: 0x0,  */
        unsigned int dpalt_disable_mid              :  1; /* RO, reset: 0x0,  */
        unsigned int dpalt_dp4                      :  1; /* RO, reset: 0x0,  */
        unsigned int pipe_lane0_pclkchangeok        :  1; /* RO, reset: 0x0,  */
        unsigned int pipe_lane1_pclkchangeok        :  1; /* RO, reset: 0x0,  */
        unsigned int pipe_lane0_maxpclkack          :  2; /* RO, reset: 0x0,  */
        unsigned int pipe_lane1_maxpclkack          :  2; /* RO, reset: 0x0,  */
        unsigned int reserved_0                     :  2; /* NA, reserved */
    } reg;
} dptx_sctrl_combo_phy_observe_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_err_t
  * @address     0x001c
  * @brief       ext sdp tx0 error
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx0_apb_err1 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx0_apb_err2 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx0_apb_err3 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx0_apb_err4 :  1; /* HSRW, reset: 0x0, sdp1-4 error indication:\n1:ext sdp is error\n0:ext sdp is correct */
        unsigned int reserved_0           : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_err_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg5_t
  * @address     0x0020
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_287_256 : 32; /* RW, reset: 0x00000000, ext sdp2 tx0 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg5_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg6_t
  * @address     0x0024
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg6_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg7_t
  * @address     0x0028
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg7_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg8_t
  * @address     0x002c
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg8_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg9_t
  * @address     0x0030
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg9_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg10_t
  * @address     0x0034
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg10_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg11_t
  * @address     0x0038
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg11_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg12_t
  * @address     0x003c
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg12_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg13_t
  * @address     0x0040
  * @brief       ext sdp2 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data2_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg13_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg14_t
  * @address     0x0044
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_287_256 : 32; /* RW, reset: 0x00000000, ext sdp3 tx0 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg14_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg15_t
  * @address     0x0048
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg15_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg16_t
  * @address     0x004c
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg16_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg17_t
  * @address     0x0050
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg17_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg18_t
  * @address     0x0054
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg18_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg19_t
  * @address     0x0058
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg19_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg20_t
  * @address     0x005c
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg20_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg21_t
  * @address     0x0060
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg21_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg22_t
  * @address     0x0064
  * @brief       ext sdp3 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data3_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg22_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg23_t
  * @address     0x0068
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_287_256 : 32; /* RW, reset: 0x00000000, ext sdp4 tx0 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg23_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg24_t
  * @address     0x006c
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg24_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg25_t
  * @address     0x0070
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg25_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg26_t
  * @address     0x0074
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg26_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg27_t
  * @address     0x0078
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg27_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg28_t
  * @address     0x007c
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg28_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg29_t
  * @address     0x0080
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg29_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg30_t
  * @address     0x0084
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg30_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg31_t
  * @address     0x0088
  * @brief       ext sdp4 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data4_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg31_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg32_t
  * @address     0x008c
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_287_256 : 32; /* RW, reset: 0x00000000, ext sdp1 tx0 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg32_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg33_t
  * @address     0x0090
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg33_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg34_t
  * @address     0x0094
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg34_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg35_t
  * @address     0x0098
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg35_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg36_t
  * @address     0x009c
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg36_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg37_t
  * @address     0x00a0
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg37_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg38_t
  * @address     0x00a4
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg38_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg39_t
  * @address     0x00a8
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg39_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_cfg40_t
  * @address     0x00ac
  * @brief       ext sdp1 tx0 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx0_data1_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx0_cfg40_t;
/**
  * @union       dptx_sctrl_phy_clk_sel_cfg_t
  * @address     0x00b0
  * @brief       combo phy clk sel cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_phy_clk_sel :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_phy_clk_sel_cfg_t;
/**
  * @union       dptx_sctrl_mem_ctrl_cfg0_t
  * @address     0x00b4
  * @brief       mem bus ctrl cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ram_ctrl_bus95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_mem_ctrl_cfg0_t;
/**
  * @union       dptx_sctrl_mem_ctrl_cfg1_t
  * @address     0x00b8
  * @brief       mem bus ctrl cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ram_ctrl_bus63_32 : 32; /* RW, reset: 0x002ac2a1,  */
    } reg;
} dptx_sctrl_mem_ctrl_cfg1_t;
/**
  * @union       dptx_sctrl_mem_ctrl_cfg2_t
  * @address     0x00bc
  * @brief       mem bus ctrl cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ram_ctrl_bus31_0 : 32; /* RW, reset: 0x55856158,  */
    } reg;
} dptx_sctrl_mem_ctrl_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_debug0_t
  * @address     0x00c0
  * @brief       dptx debug observe
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_debug63_32 : 32; /* RO, reset: 0x00000000, dp controller debug2 observe */
    } reg;
} dptx_sctrl_dptx_debug0_t;
/**
  * @union       dptx_sctrl_dptx_debug1_t
  * @address     0x00c4
  * @brief       dptx debug observe
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_debug31_0 : 32; /* RO, reset: 0x00000000, dp controller debug1 observe */
    } reg;
} dptx_sctrl_dptx_debug1_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx_vg_soft_reset_set_t
  * @address     0x00c8
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dptx_ext_sdp_tx0_n :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_ext_sdp_tx1_n :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_ext_sdp_tx2_n :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_ext_sdp_tx3_n :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_vg0_n         :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_vg1_n         :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_vg2_n         :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_vg3_n         :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_phy_lane0_n   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_phy_lane1_n   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_phy_lane2_n   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_phy_lane3_n   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_phy_n         :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int ip_rst_dptx_controller_n  :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int reserved_0                : 18; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx_vg_soft_reset_set_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx_vg_soft_reset_clr_t
  * @address     0x00cc
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dptx_ext_sdp_tx0_n :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_ext_sdp_tx1_n :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_ext_sdp_tx2_n :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_ext_sdp_tx3_n :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_vg0_n         :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_vg1_n         :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_vg2_n         :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_vg3_n         :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_phy_lane0_n   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_phy_lane1_n   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_phy_lane2_n   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_phy_lane3_n   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_phy_n         :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int ip_rst_dptx_controller_n  :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int reserved_0                : 18; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx_vg_soft_reset_clr_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx_vg_soft_reset_read_t
  * @address     0x00d0
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_dptx_ext_sdp_tx0_n :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_ext_sdp_tx1_n :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_ext_sdp_tx2_n :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_ext_sdp_tx3_n :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_vg0_n         :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_vg1_n         :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_vg2_n         :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_vg3_n         :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_phy_lane0_n   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_phy_lane1_n   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_phy_lane2_n   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_phy_lane3_n   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_phy_n         :  1; /* RO, reset: 0x0, , read addr */
        unsigned int ip_rst_dptx_controller_n  :  1; /* RO, reset: 0x0, , read addr */
        unsigned int reserved_0                : 18; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx_vg_soft_reset_read_t;
/**
  * @union       dptx_sctrl_clk_gate_en_set_t
  * @address     0x00d4
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dptx_ext_sdp_tx0 :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_ext_sdp_tx1 :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_ext_sdp_tx2 :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_ext_sdp_tx3 :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_pixel_vg0   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_pixel_vg1   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_pixel_vg2   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int gt_clk_dptx_pixel_vg3   :  1; /* W1S, reset: 0x0, , write 1 set */
        unsigned int reserved_0              : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_clk_gate_en_set_t;
/**
  * @union       dptx_sctrl_clk_gate_en_clr_t
  * @address     0x00d8
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dptx_ext_sdp_tx0 :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_ext_sdp_tx1 :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_ext_sdp_tx2 :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_ext_sdp_tx3 :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_pixel_vg0   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_pixel_vg1   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_pixel_vg2   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int gt_clk_dptx_pixel_vg3   :  1; /* W1C, reset: 0x0, , write 1 clear */
        unsigned int reserved_0              : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_clk_gate_en_clr_t;
/**
  * @union       dptx_sctrl_clk_gate_en_read_t
  * @address     0x00dc
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dptx_ext_sdp_tx0 :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_ext_sdp_tx1 :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_ext_sdp_tx2 :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_ext_sdp_tx3 :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_pixel_vg0   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_pixel_vg1   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_pixel_vg2   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int gt_clk_dptx_pixel_vg3   :  1; /* RO, reset: 0x0, , read addr */
        unsigned int reserved_0              : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_clk_gate_en_read_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg4_t
  * @address     0x00e0
  * @brief       dptx vg0 config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg0_err :  2; /* RO, reset: 0x0, [0]:timing_err\n[1]:mode_err */
        unsigned int reserved_0    : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg0_cfg4_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg5_t
  * @address     0x00e4
  * @brief       dptx vg0 config5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg0_state :  5; /* RO, reset: 0x01, vg0 state:\n[0]:idle\n[1]:vid_vsa\n[2]:vid_vbp\n[3]:vid_vact\n[4]:vid_vfp */
        unsigned int reserved_0      : 27; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg0_cfg5_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg6_t
  * @address     0x00e8
  * @brief       dptx vg0 config6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ivg0_en         :  1; /* RW, reset: 0x0, set for vg enable */
        unsigned int cfg_dptx_dpmode_vg0      :  3; /* RW, reset: 0x0, set for dptx vg0 display mode\n3’h000:horizontal color bars\n3’h001:pure red images\n3’h010:pure green images\n3’h011:pure blue images\n3’h100:checkerboard */
        unsigned int cfg_dptx_color_depth_vg0 :  2; /* RW, reset: 0x0, set for vg0 color depth:\n2’h00:RGB-6bits\n2’h01:RGB-8bits\n2’h10:RGB-10bits\n2’h11:reserved */
        unsigned int cfg_dptx_intr_num_vg0    : 16; /* RW, reset: 0x0000, set for dptx vg0 interruput line number */
        unsigned int reserved_0               : 10; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg0_cfg6_t;
/**
  * @union       dptx_sctrl_dptx_aux_cfg_t
  * @address     0x00ec
  * @brief       aux channel cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dp_aux_ctrl       :  4; /* RW, reset: 0x0,  */
        unsigned int dp_aux_dp_dn_swap :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_dp_aux_dren   :  1; /* RW, reset: 0x0,  */
        unsigned int dp_aux_hys_tune   :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_dp_aux_oe     :  1; /* RW, reset: 0x0,  */
        unsigned int dp_aux_pwdnb      :  1; /* RW, reset: 0x0,  */
        unsigned int dp_aux_vod_tune   :  1; /* RW, reset: 0x0,  */
        unsigned int dp_aux_oe_sel     :  1; /* RW, reset: 0x0,  */
        unsigned int dp_aux_dren_sel   :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0        : 19; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_aux_cfg_t;
/**
  * @union       dptx_sctrl_dptx_hpd_cfg_t
  * @address     0x00f0
  * @brief       dptx hpd config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hpd :  1; /* RW, reset: 0x0, hpd signal */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_hpd_cfg_t;
/**
  * @union       dptx_sctrl_dptx_phy_cfg_t
  * @address     0x00f4
  * @brief       dptx phy cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpalt_disable_ack               :  1; /* RW, reset: 0x0,  */
        unsigned int pipe_lane0_pclkchangeack        :  1; /* RW, reset: 0x0,  */
        unsigned int pipe_lane1_pclkchangeack        :  1; /* RW, reset: 0x0,  */
        unsigned int pipe_lane0_maxpclkreq           :  2; /* RW, reset: 0x1,  */
        unsigned int pipe_lane1_maxpclkreq           :  2; /* RW, reset: 0x1,  */
        unsigned int dp_pipe_lane0_disable           :  1; /* RW, reset: 0x0,  */
        unsigned int dp_pipe_lane1_disable           :  1; /* RW, reset: 0x0,  */
        unsigned int dp_pipe_tx0_detectrx            :  1; /* RW, reset: 0x0,  */
        unsigned int dp_pipe_tx1_detectrx            :  1; /* RW, reset: 0x0,  */
        unsigned int dp_pipe_lane0_maxpclk_div_ratio :  4; /* RW, reset: 0x0,  */
        unsigned int dp_pipe_lane1_maxpclk_div_ratio :  4; /* RW, reset: 0x0,  */
        unsigned int reserved_0                      : 13; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_phy_cfg_t;
/**
  * @union       dptx_sctrl_combo_phy_observe2_t
  * @address     0x00f8
  * @brief       combo phy signals observation2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pipe_lane0_databuswidth     :  2; /* RO, reset: 0x0,  */
        unsigned int pipe_lane1_databuswidth     :  2; /* RO, reset: 0x0,  */
        unsigned int phy0_mpllb_force_ack        :  1; /* RO, reset: 0x0,  */
        unsigned int phy0_mpllb_state            :  1; /* RO, reset: 0x0,  */
        unsigned int phy0_mpllb_word_sync_clk_en :  1; /* RO, reset: 0x0,  */
        unsigned int dp_pipe_lane0_ref_clk_req_n :  1; /* RO, reset: 0x1,  */
        unsigned int dp_pipe_lane1_ref_clk_req_n :  1; /* RO, reset: 0x1,  */
        unsigned int reserved_0                  : 23; /* NA, reserved */
    } reg;
} dptx_sctrl_combo_phy_observe2_t;
/**
  * @union       dptx_sctrl_dptx_phy_cfg2_t
  * @address     0x00fc
  * @brief       dptx phy cfg2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dp_pipe_lane0_protocol :  4; /* RW, reset: 0x3,  */
        unsigned int dp_pipe_lane1_protocol :  4; /* RW, reset: 0x3,  */
        unsigned int phy0_mpllb_force_en    :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0             : 23; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_phy_cfg2_t;
/**
  * @union       dptx_sctrl_iptest_aux_sel_cfg_t
  * @address     0x0100
  * @brief       iptest_aux_sel_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_iptest_aux_sel :  1; /* RW, reset: 0x0, iptest select signal :0 :dptx  1:platform */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_iptest_aux_sel_cfg_t;
/**
  * @union       dptx_sctrl_powerdown_rate_sync_bypass_cfg_t
  * @address     0x0104
  * @brief       powerdown_rate_sync_bypass
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_powerdown_rate_sync_bypass :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                     : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_powerdown_rate_sync_bypass_cfg_t;
/**
  * @union       dptx_sctrl_dptx_crg_state_signal_observe_t
  * @address     0x0108
  * @brief       dptx crg_state_signal
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dptx_link_ext_sdp_tx0_gate :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_link_ext_sdp_tx1_gate :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_link_ext_sdp_tx2_gate :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_link_ext_sdp_tx3_gate :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_pixel_vg0_gate        :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_pixel_vg1_gate        :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_pixel_vg2_gate        :  1; /* RO, reset: 0x1,  */
        unsigned int st_clk_dptx_pixel_vg3_gate        :  1; /* RO, reset: 0x1,  */
        unsigned int reserved_0                        : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_crg_state_signal_observe_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg0_t
  * @address     0x010c
  * @brief       dptx vg0 config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hbp_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 hbp timing parameters */
        unsigned int cfg_dptx_hsa_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 hsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg0_cfg0_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg1_t
  * @address     0x0110
  * @brief       dptx vg0 config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hfp_vg0  : 16; /* RW, reset: 0x0000, set for dptx vg0 hfp timing parameters */
        unsigned int cfg_dptx_hact_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 hact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg0_cfg1_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg2_t
  * @address     0x0114
  * @brief       dptx vg0 config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vbp_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 vbp timing parameters */
        unsigned int cfg_dptx_vsa_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 vsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg0_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_vg0_cfg3_t
  * @address     0x0118
  * @brief       dptx vg0 config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vfp_vg0  : 16; /* RW, reset: 0x0000, set for dptx vg0 vfp timing parameters */
        unsigned int cfg_dptx_vact_vg0 : 16; /* RW, reset: 0x0000, set for dptx vg0 vact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg0_cfg3_t;
/**
  * @union       dptx_sctrl_dptx_nonsecure_intr_status_t
  * @address     0x011c
  * @brief       dptx_nonsecure_intr_status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nonsecure_intr_status : 10; /* RO, reset: 0x000, [0]: dptx_controller_int; [4:1]:vg0/1/2/3_int ;[1]:vg0_int;[5]:ext_sdp_tx0_int; [8:5]:ext_sdp_tx0/1/2/3_int ;[9] dpaltdisable_int */
        unsigned int reserved_0            : 22; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_nonsecure_intr_status_t;
/**
  * @union       dptx_sctrl_dptx_messagebus_pready_timeout_t
  * @address     0x0120
  * @brief       dptx_messagebus_pready_timeout_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_messagebus_pready_timeout : 32; /* RW, reset: 0x00000400, dptx messagebus pready timeout,max value:0x800 */
    } reg;
} dptx_sctrl_dptx_messagebus_pready_timeout_t;
/**
  * @union       dptx_sctrl_dptx_subsys_clkrst_bypass_t
  * @address     0x0124
  * @brief       dptx_subsys_clkrst_flag_bypass_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_messagebus_clkrst_bypass :  1; /* RW, reset: 0x0, configure the messagebus (clk reset) dlock flag bypass */
        unsigned int cfg_dptx_controller_clkrst_bypass :  1; /* RW, reset: 0x0, configure the dptx controller (clk reset) dlock flag bypass */
        unsigned int cfg_dp_esm_clkrst_bypass          :  1; /* RW, reset: 0x0, configure the dp esm (clk reset) dlock flag bypass */
        unsigned int cfg_dp_trng_clkrst_bypass         :  1; /* RW, reset: 0x0, configure the dp trng (clk reset) dlock flag bypass */
        unsigned int reserved_0                        : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_subsys_clkrst_bypass_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg0_t
  * @address     0x0200
  * @brief       ext sdp tx1 int enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_int_enable :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg0_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg1_t
  * @address     0x0204
  * @brief       ext sdp tx1 enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_enable1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_enable2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_enable3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_enable4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg1_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg2_t
  * @address     0x0208
  * @brief       ext sdp3 tx1 and ext sdp4 tx1 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_line_num3 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx1_line_num4 : 16; /* RW, reset: 0x0000, cfg ext sdp3 and sdp4 tx1 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg2_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg3_t
  * @address     0x020c
  * @brief       ext sdp1 tx1 and ext sdp2 tx1 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_line_num1 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx1_line_num2 : 16; /* RW, reset: 0x0000, cfg ext sdp1 and sdp2 tx1 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg4_t
  * @address     0x0210
  * @brief       ext sdp tx1 length and tx1 time cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_len1        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx1_len2        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx1_len3        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx1_len4        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx1_horizontal1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_horizontal2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_horizontal3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx1_horizontal4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                  : 20; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg4_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_err_t
  * @address     0x021c
  * @brief       ext sdp tx1 error
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx1_apb_err1 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx1_apb_err2 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx1_apb_err3 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx1_apb_err4 :  1; /* HSRW, reset: 0x0, sdp1-4 error indication:\n1:ext sdp is error\n0:ext sdp is correct */
        unsigned int reserved_0           : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_err_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg5_t
  * @address     0x0220
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_287_256 : 32; /* RW, reset: 0x00000000, ext sdp2 tx1 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg5_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg6_t
  * @address     0x0224
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg6_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg7_t
  * @address     0x0228
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg7_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg8_t
  * @address     0x022c
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg8_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg9_t
  * @address     0x0230
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg9_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg10_t
  * @address     0x0234
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg10_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg11_t
  * @address     0x0238
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg11_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg12_t
  * @address     0x023c
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg12_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg13_t
  * @address     0x0240
  * @brief       ext sdp2 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data2_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg13_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg14_t
  * @address     0x0244
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_287_256 : 32; /* RW, reset: 0x00000000, ext sdp3 tx1 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg14_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg15_t
  * @address     0x0248
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg15_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg16_t
  * @address     0x024c
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg16_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg17_t
  * @address     0x0250
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg17_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg18_t
  * @address     0x0254
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg18_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg19_t
  * @address     0x0258
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg19_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg20_t
  * @address     0x025c
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg20_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg21_t
  * @address     0x0260
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg21_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg22_t
  * @address     0x0264
  * @brief       ext sdp3 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data3_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg22_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg23_t
  * @address     0x0268
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_287_256 : 32; /* RW, reset: 0x00000000, ext sdp4 tx1 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg23_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg24_t
  * @address     0x026c
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg24_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg25_t
  * @address     0x0270
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg25_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg26_t
  * @address     0x0274
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg26_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg27_t
  * @address     0x0278
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg27_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg28_t
  * @address     0x027c
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg28_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg29_t
  * @address     0x0280
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg29_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg30_t
  * @address     0x0284
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg30_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg31_t
  * @address     0x0288
  * @brief       ext sdp4 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data4_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg31_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg32_t
  * @address     0x028c
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_287_256 : 32; /* RW, reset: 0x00000000, ext sdp1 tx1 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg32_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg33_t
  * @address     0x0290
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg33_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg34_t
  * @address     0x0294
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg34_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg35_t
  * @address     0x0298
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg35_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg36_t
  * @address     0x029c
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg36_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg37_t
  * @address     0x02a0
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg37_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg38_t
  * @address     0x02a4
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg38_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg39_t
  * @address     0x02a8
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg39_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_cfg40_t
  * @address     0x02ac
  * @brief       ext sdp1 tx1 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx1_data1_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx1_cfg40_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg4_t
  * @address     0x02b0
  * @brief       dptx vg1 config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg1_err :  2; /* RO, reset: 0x0, [0]:timing_err\n[1]:mode_err */
        unsigned int reserved_0    : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg1_cfg4_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg5_t
  * @address     0x02b4
  * @brief       dptx vg1 config5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg1_state :  5; /* RO, reset: 0x01, vg1 state:\n[0]:idle\n[1]:vid_vsa\n[2]:vid_vbp\n[3]:vid_vact\n[4]:vid_vfp */
        unsigned int reserved_0      : 27; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg1_cfg5_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg6_t
  * @address     0x02b8
  * @brief       dptx vg1 config6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ivg1_en         :  1; /* RW, reset: 0x0, set for vg enable */
        unsigned int cfg_dptx_dpmode_vg1      :  3; /* RW, reset: 0x0, set for dptx vg0 display mode\n3’h000:horizontal color bars\n3’h001:pure red images\n3’h010:pure green images\n3’h011:pure blue images\n3’h100:checkerboard */
        unsigned int cfg_dptx_color_depth_vg1 :  2; /* RW, reset: 0x0, set for vg1 color depth:\n2’h00:RGB-6bits\n2’h01:RGB-8bits\n2’h10:RGB-10bits\n2’h11:reserved */
        unsigned int cfg_dptx_intr_num_vg1    : 16; /* RW, reset: 0x0000, set for dptx vg1 interruput line number */
        unsigned int reserved_0               : 10; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg1_cfg6_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg0_t
  * @address     0x02bc
  * @brief       dptx vg1 config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hbp_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 hbp timing parameters */
        unsigned int cfg_dptx_hsa_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 hsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg1_cfg0_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg1_t
  * @address     0x02c0
  * @brief       dptx vg1 config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hfp_vg1  : 16; /* RW, reset: 0x0000, set for dptx vg1 hfp timing parameters */
        unsigned int cfg_dptx_hact_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 hact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg1_cfg1_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg2_t
  * @address     0x02c4
  * @brief       dptx vg1 config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vbp_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 vbp timing parameters */
        unsigned int cfg_dptx_vsa_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 vsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg1_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_vg1_cfg3_t
  * @address     0x02c8
  * @brief       dptx vg1 config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vfp_vg1  : 16; /* RW, reset: 0x0000, set for dptx vg1 vfp timing parameters */
        unsigned int cfg_dptx_vact_vg1 : 16; /* RW, reset: 0x0000, set for dptx vg1 vact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg1_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg0_t
  * @address     0x0300
  * @brief       ext sdp tx2 int enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_int_enable :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg0_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg1_t
  * @address     0x0304
  * @brief       ext sdp tx2 enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_enable1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_enable2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_enable3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_enable4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg1_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg2_t
  * @address     0x0308
  * @brief       ext sdp3 tx2 and ext sdp4 tx2 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_line_num3 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx2_line_num4 : 16; /* RW, reset: 0x0000, cfg ext sdp3 and sdp4 tx2 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg2_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg3_t
  * @address     0x030c
  * @brief       ext sdp1 tx2 and ext sdp2 tx2 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_line_num1 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx2_line_num2 : 16; /* RW, reset: 0x0000, cfg ext sdp1 and sdp2 tx2 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg4_t
  * @address     0x0310
  * @brief       ext sdp tx2 length and tx2 time cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_len1        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx2_len2        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx2_len3        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx2_len4        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx2_horizontal1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_horizontal2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_horizontal3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx2_horizontal4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                  : 20; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg4_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_err_t
  * @address     0x031c
  * @brief       ext sdp tx2 error
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx2_apb_err1 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx2_apb_err2 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx2_apb_err3 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx2_apb_err4 :  1; /* HSRW, reset: 0x0, sdp1-4 error indication:\n1:ext sdp is error\n0:ext sdp is correct */
        unsigned int reserved_0           : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_err_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg5_t
  * @address     0x0320
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_287_256 : 32; /* RW, reset: 0x00000000, ext sdp2 tx2 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg5_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg6_t
  * @address     0x0324
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg6_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg7_t
  * @address     0x0328
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg7_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg8_t
  * @address     0x032c
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg8_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg9_t
  * @address     0x0330
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg9_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg10_t
  * @address     0x0334
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg10_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg11_t
  * @address     0x0338
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg11_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg12_t
  * @address     0x033c
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg12_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg13_t
  * @address     0x0340
  * @brief       ext sdp2 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data2_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg13_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg14_t
  * @address     0x0344
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_287_256 : 32; /* RW, reset: 0x00000000, ext sdp3 tx2 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg14_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg15_t
  * @address     0x0348
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg15_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg16_t
  * @address     0x034c
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg16_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg17_t
  * @address     0x0350
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg17_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg18_t
  * @address     0x0354
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg18_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg19_t
  * @address     0x0358
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg19_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg20_t
  * @address     0x035c
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg20_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg21_t
  * @address     0x0360
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg21_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg22_t
  * @address     0x0364
  * @brief       ext sdp3 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data3_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg22_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg23_t
  * @address     0x0368
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_287_256 : 32; /* RW, reset: 0x00000000, ext sdp4 tx2 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg23_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg24_t
  * @address     0x036c
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg24_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg25_t
  * @address     0x0370
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg25_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg26_t
  * @address     0x0374
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg26_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg27_t
  * @address     0x0378
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg27_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg28_t
  * @address     0x037c
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg28_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg29_t
  * @address     0x0380
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg29_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg30_t
  * @address     0x0384
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg30_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg31_t
  * @address     0x0388
  * @brief       ext sdp4 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data4_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg31_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg32_t
  * @address     0x038c
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_287_256 : 32; /* RW, reset: 0x00000000, ext sdp1 tx2 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg32_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg33_t
  * @address     0x0390
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg33_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg34_t
  * @address     0x0394
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg34_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg35_t
  * @address     0x0398
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg35_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg36_t
  * @address     0x039c
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg36_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg37_t
  * @address     0x03a0
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg37_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg38_t
  * @address     0x03a4
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg38_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg39_t
  * @address     0x03a8
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg39_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_cfg40_t
  * @address     0x03ac
  * @brief       ext sdp1 tx2 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx2_data1_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx2_cfg40_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg4_t
  * @address     0x03b0
  * @brief       dptx vg2 config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg2_err :  2; /* RO, reset: 0x0, [0]:timing_err\n[1]:mode_err */
        unsigned int reserved_0    : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg2_cfg4_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg5_t
  * @address     0x03b4
  * @brief       dptx vg2 config5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg2_state :  5; /* RO, reset: 0x01, vg2 state:\n[0]:idle\n[1]:vid_vsa\n[2]:vid_vbp\n[3]:vid_vact\n[4]:vid_vfp */
        unsigned int reserved_0      : 27; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg2_cfg5_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg6_t
  * @address     0x03b8
  * @brief       dptx vg2 config6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ivg2_en         :  1; /* RW, reset: 0x0, set for vg enable */
        unsigned int cfg_dptx_dpmode_vg2      :  3; /* RW, reset: 0x0, set for dptx vg0 display mode\n3’h000:horizontal color bars\n3’h001:pure red images\n3’h010:pure green images\n3’h011:pure blue images\n3’h100:checkerboard */
        unsigned int cfg_dptx_color_depth_vg2 :  2; /* RW, reset: 0x0, set for vg2 color depth:\n2’h00:RGB-6bits\n2’h01:RGB-8bits\n2’h10:RGB-10bits\n2’h11:reserved */
        unsigned int cfg_dptx_intr_num_vg2    : 16; /* RW, reset: 0x0000, set for dptx vg2 interruput line number */
        unsigned int reserved_0               : 10; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg2_cfg6_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg0_t
  * @address     0x03bc
  * @brief       dptx vg2 config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hbp_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 hbp timing parameters */
        unsigned int cfg_dptx_hsa_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 hsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg2_cfg0_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg1_t
  * @address     0x03c0
  * @brief       dptx vg2 config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hfp_vg2  : 16; /* RW, reset: 0x0000, set for dptx vg2 hfp timing parameters */
        unsigned int cfg_dptx_hact_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 hact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg2_cfg1_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg2_t
  * @address     0x03c4
  * @brief       dptx vg2 config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vbp_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 vbp timing parameters */
        unsigned int cfg_dptx_vsa_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 vsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg2_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_vg2_cfg3_t
  * @address     0x03c8
  * @brief       dptx vg2 config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vfp_vg2  : 16; /* RW, reset: 0x0000, set for dptx vg2 vfp timing parameters */
        unsigned int cfg_dptx_vact_vg2 : 16; /* RW, reset: 0x0000, set for dptx vg2 vact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg2_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg0_t
  * @address     0x0400
  * @brief       ext sdp tx3 int enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_int_enable :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg0_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg1_t
  * @address     0x0404
  * @brief       ext sdp tx3 enable cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_enable1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_enable2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_enable3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_enable4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0              : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg1_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg2_t
  * @address     0x0408
  * @brief       ext sdp3 tx3 and ext sdp4 tx3 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_line_num3 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx3_line_num4 : 16; /* RW, reset: 0x0000, cfg ext sdp3 and sdp4 tx3 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg2_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg3_t
  * @address     0x040c
  * @brief       ext sdp1 tx3 and ext sdp2 tx3 line number cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_line_num1 : 16; /* RW, reset: 0x0000,  */
        unsigned int cfg_ext_sdp_tx3_line_num2 : 16; /* RW, reset: 0x0000, cfg ext sdp1 and sdp2 tx3 line number */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg4_t
  * @address     0x0410
  * @brief       ext sdp tx3 length and tx3 time cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_len1        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx3_len2        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx3_len3        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx3_len4        :  2; /* RW, reset: 0x1,  */
        unsigned int cfg_ext_sdp_tx3_horizontal1 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_horizontal2 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_horizontal3 :  1; /* RW, reset: 0x0,  */
        unsigned int cfg_ext_sdp_tx3_horizontal4 :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0                  : 20; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg4_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_err_t
  * @address     0x041c
  * @brief       ext sdp tx3 error
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx3_apb_err1 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx3_apb_err2 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx3_apb_err3 :  1; /* HSRW, reset: 0x0,  */
        unsigned int ext_sdp_tx3_apb_err4 :  1; /* HSRW, reset: 0x0, sdp1-4 error indication:\n1:ext sdp is error\n0:ext sdp is correct */
        unsigned int reserved_0           : 28; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_err_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg5_t
  * @address     0x0420
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_287_256 : 32; /* RW, reset: 0x00000000, ext sdp2 tx3 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg5_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg6_t
  * @address     0x0424
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg6_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg7_t
  * @address     0x0428
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg7_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg8_t
  * @address     0x042c
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg8_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg9_t
  * @address     0x0430
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg9_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg10_t
  * @address     0x0434
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg10_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg11_t
  * @address     0x0438
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg11_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg12_t
  * @address     0x043c
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg12_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg13_t
  * @address     0x0440
  * @brief       ext sdp2 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data2_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg13_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg14_t
  * @address     0x0444
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_287_256 : 32; /* RW, reset: 0x00000000, ext sdp3 tx3 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg14_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg15_t
  * @address     0x0448
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg15_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg16_t
  * @address     0x044c
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg16_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg17_t
  * @address     0x0450
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg17_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg18_t
  * @address     0x0454
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg18_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg19_t
  * @address     0x0458
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg19_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg20_t
  * @address     0x045c
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg20_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg21_t
  * @address     0x0460
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg21_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg22_t
  * @address     0x0464
  * @brief       ext sdp3 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data3_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg22_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg23_t
  * @address     0x0468
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_287_256 : 32; /* RW, reset: 0x00000000, ext sdp4 tx3 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg23_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg24_t
  * @address     0x046c
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg24_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg25_t
  * @address     0x0470
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg25_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg26_t
  * @address     0x0474
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg26_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg27_t
  * @address     0x0478
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg27_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg28_t
  * @address     0x047c
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg28_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg29_t
  * @address     0x0480
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg29_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg30_t
  * @address     0x0484
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg30_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg31_t
  * @address     0x0488
  * @brief       ext sdp4 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data4_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg31_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg32_t
  * @address     0x048c
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_287_256 : 32; /* RW, reset: 0x00000000, ext sdp1 tx3 data config */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg32_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg33_t
  * @address     0x0490
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_255_224 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg33_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg34_t
  * @address     0x0494
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_223_192 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg34_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg35_t
  * @address     0x0498
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_191_160 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg35_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg36_t
  * @address     0x049c
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_159_128 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg36_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg37_t
  * @address     0x04a0
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_127_96 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg37_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg38_t
  * @address     0x04a4
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_95_64 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg38_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg39_t
  * @address     0x04a8
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_63_32 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg39_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_cfg40_t
  * @address     0x04ac
  * @brief       ext sdp1 tx3 data cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ext_sdp_tx3_data1_31_0 : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dptx_sctrl_ext_sdp_tx3_cfg40_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg4_t
  * @address     0x04b0
  * @brief       dptx vg3 config4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg3_err :  2; /* RO, reset: 0x0, [0]:timing_err\n[1]:mode_err */
        unsigned int reserved_0    : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg3_cfg4_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg5_t
  * @address     0x04b4
  * @brief       dptx vg3 config5
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_ivg3_state :  5; /* RO, reset: 0x01, vg3 state:\n[0]:idle\n[1]:vid_vsa\n[2]:vid_vbp\n[3]:vid_vact\n[4]:vid_vfp */
        unsigned int reserved_0      : 27; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg3_cfg5_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg6_t
  * @address     0x04b8
  * @brief       dptx vg3 config6
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_ivg3_en         :  1; /* RW, reset: 0x0, set for vg enable */
        unsigned int cfg_dptx_dpmode_vg3      :  3; /* RW, reset: 0x0, set for dptx vg0 display mode\n3’h000:horizontal color bars\n3’h001:pure red images\n3’h010:pure green images\n3’h011:pure blue images\n3’h100:checkerboard */
        unsigned int cfg_dptx_color_depth_vg3 :  2; /* RW, reset: 0x0, set for vg3 color depth:\n2’h00:RGB-6bits\n2’h01:RGB-8bits\n2’h10:RGB-10bits\n2’h11:reserved */
        unsigned int cfg_dptx_intr_num_vg3    : 16; /* RW, reset: 0x0000, set for dptx vg3 interruput line number */
        unsigned int reserved_0               : 10; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_vg3_cfg6_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg0_t
  * @address     0x04bc
  * @brief       dptx vg3 config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hbp_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 hbp timing parameters */
        unsigned int cfg_dptx_hsa_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 hsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg3_cfg0_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg1_t
  * @address     0x04c0
  * @brief       dptx vg3 config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_hfp_vg3  : 16; /* RW, reset: 0x0000, set for dptx vg3 hfp timing parameters */
        unsigned int cfg_dptx_hact_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 hact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg3_cfg1_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg2_t
  * @address     0x04c4
  * @brief       dptx vg3 config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vbp_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 vbp timing parameters */
        unsigned int cfg_dptx_vsa_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 vsa timing parameters */
    } reg;
} dptx_sctrl_dptx_vg3_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_vg3_cfg3_t
  * @address     0x04c8
  * @brief       dptx vg3 config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_vfp_vg3  : 16; /* RW, reset: 0x0000, set for dptx vg3 vfp timing parameters */
        unsigned int cfg_dptx_vact_vg3 : 16; /* RW, reset: 0x0000, set for dptx vg3 vact timing parameters */
    } reg;
} dptx_sctrl_dptx_vg3_cfg3_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_intr_int_raw_t
  * @address     0x0500
  * @brief       ext sdp tx0 apb int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx0_int_raw :  1; /* W1C, reset: 0x0, ext sdp tx0 apb int raw, default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_intr_int_raw_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_intr_int_force_t
  * @address     0x0504
  * @brief       ext sdp tx0 apb int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx0_int_raw :  1; /* W1S, reset: 0x0, ext sdp tx0 apb int force, write 1 set, debug use */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_intr_int_force_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_intr_int_mask_t
  * @address     0x0508
  * @brief       ext sdp tx0 apb int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx0_int_mask :  1; /* RW, reset: 0x1, ext sdp tx0 apb int mask, default 1, int off */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_intr_int_mask_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx0_intr_int_status_t
  * @address     0x050c
  * @brief       ext sdp tx0 apb int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx0_int_status :  1; /* RO, reset: 0x0, ext sdp tx0 apb int stauts default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx0_intr_int_status_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_intr_int_raw_t
  * @address     0x0510
  * @brief       ext sdp tx1 apb int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx1_int_raw :  1; /* W1C, reset: 0x0, ext sdp tx1 apb int raw, default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_intr_int_raw_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_intr_int_force_t
  * @address     0x0514
  * @brief       ext sdp tx1 apb int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx1_int_raw :  1; /* W1S, reset: 0x0, ext sdp tx1 apb int force, write 1 set, debug use */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_intr_int_force_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_intr_int_mask_t
  * @address     0x0518
  * @brief       ext sdp tx1 apb int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx1_int_mask :  1; /* RW, reset: 0x1, ext sdp tx1 apb int mask, default 1, int off */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_intr_int_mask_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx1_intr_int_status_t
  * @address     0x051c
  * @brief       ext sdp tx1 apb int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx1_int_status :  1; /* RO, reset: 0x0, ext sdp tx1 apb int stauts default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx1_intr_int_status_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_intr_int_raw_t
  * @address     0x0520
  * @brief       ext sdp tx2 apb int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx2_int_raw :  1; /* W1C, reset: 0x0, ext sdp tx2 apb int raw, default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_intr_int_raw_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_intr_int_force_t
  * @address     0x0524
  * @brief       ext sdp tx2 apb int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx2_int_raw :  1; /* W1S, reset: 0x0, ext sdp tx2 apb int force, write 1 set, debug use */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_intr_int_force_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_intr_int_mask_t
  * @address     0x0528
  * @brief       ext sdp tx2 apb int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx2_int_mask :  1; /* RW, reset: 0x1, ext sdp tx2 apb int mask, default 1, int off */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_intr_int_mask_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx2_intr_int_status_t
  * @address     0x052c
  * @brief       ext sdp tx2 apb int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx2_int_status :  1; /* RO, reset: 0x0, ext sdp tx2 apb int stauts default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx2_intr_int_status_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_intr_int_raw_t
  * @address     0x0530
  * @brief       ext sdp tx3 apb int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx3_int_raw :  1; /* W1C, reset: 0x0, ext sdp tx3 apb int raw, default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_intr_int_raw_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_intr_int_force_t
  * @address     0x0534
  * @brief       ext sdp tx3 apb int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx3_int_raw :  1; /* W1S, reset: 0x0, ext sdp tx3 apb int force, write 1 set, debug use */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_intr_int_force_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_intr_int_mask_t
  * @address     0x0538
  * @brief       ext sdp tx3 apb int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx3_int_mask :  1; /* RW, reset: 0x1, ext sdp tx3 apb int mask, default 1, int off */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_intr_int_mask_t;
/**
  * @union       dptx_sctrl_ext_sdp_tx3_intr_int_status_t
  * @address     0x053c
  * @brief       ext sdp tx3 apb int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ext_sdp_tx3_int_status :  1; /* RO, reset: 0x0, ext sdp tx3 apb int stauts default 0 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_ext_sdp_tx3_intr_int_status_t;
/**
  * @union       dptx_sctrl_vg0_intr_int_raw_t
  * @address     0x0540
  * @brief       vg0 int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg0_hsync_raw :  1; /* W1C, reset: 0x0, intr vg0 hsync raw, default 0 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg0_intr_int_raw_t;
/**
  * @union       dptx_sctrl_vg0_intr_int_force_t
  * @address     0x0544
  * @brief       vg0 int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg0_hsync_raw :  1; /* W1S, reset: 0x0, intr vg0 hsync force, write 1 set, debug use */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg0_intr_int_force_t;
/**
  * @union       dptx_sctrl_vg0_intr_int_mask_t
  * @address     0x0548
  * @brief       vg0 int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg0_hsync_mask :  1; /* RW, reset: 0x1, intr vg0 hsync mask, default 1, int off */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg0_intr_int_mask_t;
/**
  * @union       dptx_sctrl_vg0_intr_int_status_t
  * @address     0x054c
  * @brief       vg0 int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg0_hsync_status :  1; /* RO, reset: 0x0, intr vg0 hsync stauts default 0 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg0_intr_int_status_t;
/**
  * @union       dptx_sctrl_vg1_intr_int_raw_t
  * @address     0x0550
  * @brief       vg1 int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg1_hsync_raw :  1; /* W1C, reset: 0x0, intr vg1 hsync raw, default 0 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg1_intr_int_raw_t;
/**
  * @union       dptx_sctrl_vg1_intr_int_force_t
  * @address     0x0554
  * @brief       vg1 int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg1_hsync_raw :  1; /* W1S, reset: 0x0, intr vg1 hsync force, write 1 set, debug use */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg1_intr_int_force_t;
/**
  * @union       dptx_sctrl_vg1_intr_int_mask_t
  * @address     0x0558
  * @brief       vg1 int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg1_hsync_mask :  1; /* RW, reset: 0x1, intr vg1 hsync mask, default 1, int off */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg1_intr_int_mask_t;
/**
  * @union       dptx_sctrl_vg1_intr_int_status_t
  * @address     0x055c
  * @brief       vg1 int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg1_hsync_status :  1; /* RO, reset: 0x0, intr vg1 hsync stauts default 0 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg1_intr_int_status_t;
/**
  * @union       dptx_sctrl_vg2_intr_int_raw_t
  * @address     0x0560
  * @brief       vg2 int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg2_hsync_raw :  1; /* W1C, reset: 0x0, intr vg2 hsync raw, default 0 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg2_intr_int_raw_t;
/**
  * @union       dptx_sctrl_vg2_intr_int_force_t
  * @address     0x0564
  * @brief       vg2 int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg2_hsync_raw :  1; /* W1S, reset: 0x0, intr vg2 hsync force, write 1 set, debug use */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg2_intr_int_force_t;
/**
  * @union       dptx_sctrl_vg2_intr_int_mask_t
  * @address     0x0568
  * @brief       vg2 int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg2_hsync_mask :  1; /* RW, reset: 0x1, intr vg2 hsync mask, default 1, int off */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg2_intr_int_mask_t;
/**
  * @union       dptx_sctrl_vg2_intr_int_status_t
  * @address     0x056c
  * @brief       vg2 int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg2_hsync_status :  1; /* RO, reset: 0x0, intr vg2 hsync stauts default 0 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg2_intr_int_status_t;
/**
  * @union       dptx_sctrl_vg3_intr_int_raw_t
  * @address     0x0570
  * @brief       vg3 int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg3_hsync_raw :  1; /* W1C, reset: 0x0, intr vg3 hsync raw, default 0 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg3_intr_int_raw_t;
/**
  * @union       dptx_sctrl_vg3_intr_int_force_t
  * @address     0x0574
  * @brief       vg3 int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg3_hsync_raw :  1; /* W1S, reset: 0x0, intr vg3 hsync force, write 1 set, debug use */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg3_intr_int_force_t;
/**
  * @union       dptx_sctrl_vg3_intr_int_mask_t
  * @address     0x0578
  * @brief       vg3 int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg3_hsync_mask :  1; /* RW, reset: 0x1, intr vg3 hsync mask, default 1, int off */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg3_intr_int_mask_t;
/**
  * @union       dptx_sctrl_vg3_intr_int_status_t
  * @address     0x057c
  * @brief       vg3 int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int intr_vg3_hsync_status :  1; /* RO, reset: 0x0, intr vg3 hsync stauts default 0 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_vg3_intr_int_status_t;
/**
  * @union       dptx_sctrl_dpaltdisable_intr_int_raw_t
  * @address     0x0580
  * @brief       dpaltdisable int RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpalt_disable_pulse_raw :  1; /* W1C, reset: 0x0, dpalt disable pulse raw, default 0 */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dpaltdisable_intr_int_raw_t;
/**
  * @union       dptx_sctrl_dpaltdisable_intr_int_force_t
  * @address     0x0584
  * @brief       dpaltdisable int RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpalt_disable_pulse_raw :  1; /* W1S, reset: 0x0, dpalt disable pulse force, write 1 set, debug use */
        unsigned int reserved_0              : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dpaltdisable_intr_int_force_t;
/**
  * @union       dptx_sctrl_dpaltdisable_intr_int_mask_t
  * @address     0x0588
  * @brief       dpaltdisable int RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpalt_disable_pulse_mask :  1; /* RW, reset: 0x1, dpalt disable pulse mask, default 1, int off */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dpaltdisable_intr_int_mask_t;
/**
  * @union       dptx_sctrl_dpaltdisable_intr_int_status_t
  * @address     0x058c
  * @brief       dpaltdisable int RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dpalt_disable_pulse_status :  1; /* RO, reset: 0x0, dpalt disable pulse stauts default 0 */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dpaltdisable_intr_int_status_t;
/**
  * @union       dptx_sctrl_dptx_phy_busy_cfg_t
  * @address     0x0600
  * @brief       dptx phy busy cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_phy_busy_cfg :  1; /* RW, reset: 0x1, phy busy cfg when dpc reset */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_phy_busy_cfg_t;
/**
  * @union       dptx_sctrl_dptx_pipe_lane_link_num_cfg_t
  * @address     0x0604
  * @brief       dptx pipe laneX link num cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_pipe_lane0_link_num :  4; /* RW, reset: 0x3, combo mode:4’b0001 ,DP mode:4’b0011 */
        unsigned int cfg_dptx_pipe_lane1_link_num :  4; /* RW, reset: 0x3, combo mode:4’b0001 ,DP mode:4’b0011 */
        unsigned int reserved_0                   : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_pipe_lane_link_num_cfg_t;
/**
  * @union       dptx_sctrl_dptx_messagebus_rdata_idle_cfg_t
  * @address     0x0608
  * @brief       dptx messagebus rdata idle cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_messagebus_lane0_rdata_idle :  1; /* RW, reset: 0x0, force the state machine to jump from rdate to idle */
        unsigned int cfg_dptx_messagebus_lane1_rdata_idle :  1; /* RW, reset: 0x0, force the state machine to jump from rdate to idle */
        unsigned int reserved_0                           : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_messagebus_rdata_idle_cfg_t;
/**
  * @union       dptx_sctrl_dptx_secure_intr_status_t
  * @address     0x2000
  * @brief       dptx_secure_intr_status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secure_intr_status :  3; /* RO, reset: 0x0, [0]:trng_edu_int ; [1]:trng_int  ;[2]: esm_int */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_secure_intr_status_t;
/**
  * @union       dptx_sctrl_dptx_esm_debug_trigger_t
  * @address     0x2004
  * @brief       dptx_esm_debug_trigger
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_aes0_debug_trigger :  1; /* W1P, reset: 0x0,  */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_debug_trigger_t;
/**
  * @union       dptx_sctrl_dptx_esm_debug_data_t
  * @address     0x2008
  * @brief       dptx_esm_debug_data
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_aes0_debug_data : 32; /* RW, reset: 0x00000000, dptx esm data for debug */
    } reg;
} dptx_sctrl_dptx_esm_debug_data_t;
/**
  * @union       dptx_sctrl_dptx_esm_kpf_cfg0_t
  * @address     0x200c
  * @brief       esm kpf config0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_kpf127_96 : 32; /* WO, reset: 0x00000000, set for dptx esm platform key[127:96] */
    } reg;
} dptx_sctrl_dptx_esm_kpf_cfg0_t;
/**
  * @union       dptx_sctrl_dptx_esm_kpf_cfg1_t
  * @address     0x2010
  * @brief       esm kpf config1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_kpf95_64 : 32; /* WO, reset: 0x00000000, set for dptx esm platform key[95:64] */
    } reg;
} dptx_sctrl_dptx_esm_kpf_cfg1_t;
/**
  * @union       dptx_sctrl_dptx_esm_kpf_cfg2_t
  * @address     0x2014
  * @brief       esm kpf config2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_kpf63_32 : 32; /* WO, reset: 0x00000000, set for dptx esm platform key[63:32] */
    } reg;
} dptx_sctrl_dptx_esm_kpf_cfg2_t;
/**
  * @union       dptx_sctrl_dptx_esm_kpf_cfg3_t
  * @address     0x2018
  * @brief       esm kpf config3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_kpf31_0 : 32; /* WO, reset: 0x00000000, set for dptx esm platform key[31:0] */
    } reg;
} dptx_sctrl_dptx_esm_kpf_cfg3_t;
/**
  * @union       dptx_sctrl_dptx_trng_random_observe_t
  * @address     0x201c
  * @brief       trng random observe
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int skp_nonce_vld :  1; /* RO, reset: 0x0,  */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_trng_random_observe_t;
/**
  * @union       dptx_sctrl_dptx_esm_diag_observe_t
  * @address     0x2020
  * @brief       esm diagnostic bus signal
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_esm_diag_out : 32; /* RO, reset: 0x00000000, esm hpi diagnostic bus.contains internal diagnostic information\nSee esm databook p90 */
    } reg;
} dptx_sctrl_dptx_esm_diag_observe_t;
/**
  * @union       dptx_sctrl_dptx_esm_diag_upd_cfg_t
  * @address     0x2024
  * @brief       esm diagnostic bus update signal
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_diag_out_upd :  1; /* HSRW, reset: 0x0,  */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_diag_upd_cfg_t;
/**
  * @union       dptx_sctrl_dptx_trng_zeroize_cfg_t
  * @address     0x2028
  * @brief       trng zeroize config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_trng_ctl_zeroize :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_trng_zeroize_cfg_t;
/**
  * @union       dptx_sctrl_dptx_trng_observe_t
  * @address     0x202c
  * @brief       trng mode observe
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int trng_ctl_secure_mode :  1; /* RO, reset: 0x1, trng mission mode indicator */
        unsigned int trng_ctl_nonce_mode  :  1; /* RO, reset: 0x0, trng nonce mode indicator.0:self-seeding 1: nonce seeding mode */
        unsigned int trng_ctl_alarm       :  1; /* RO, reset: 0x0, trng health test alarm signal */
        unsigned int reserved_0           : 29; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_trng_observe_t;
/**
  * @union       dptx_sctrl_dptx_axi_address_high_t
  * @address     0x2030
  * @brief       axi_address_high
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_axi_waddr_high :  7; /* RW, reset: 0x00,  */
        unsigned int cfg_axi_raddr_high :  7; /* RW, reset: 0x00,  */
        unsigned int reserved_0         : 18; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_axi_address_high_t;
/**
  * @union       dptx_sctrl_dptx_encryption_mode_cfg_t
  * @address     0x2034
  * @brief       dptx encryption mode config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dptx_encryption_mode :  1; /* RW, reset: 0x1,  */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_encryption_mode_cfg_t;
/**
  * @union       dptx_sctrl_dptx_esm_aux_timeout_observe_t
  * @address     0x2038
  * @brief       dptx esm aux timeout observe
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_esm_aux_timeout :  1; /* HSRW, reset: 0x0,  */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_aux_timeout_observe_t;
/**
  * @union       dptx_sctrl_dptx_idle_config_t
  * @address     0x203c
  * @brief       dptx_idle_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_idle  :  1; /* RW, reset: 0x1,  */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_idle_config_t;
/**
  * @union       dptx_sctrl_dptx_esm_axi_qos_config_t
  * @address     0x2040
  * @brief       dptx_esm_axi_qos_config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_esm_axi_arqos :  4; /* RW, reset: 0x3,  */
        unsigned int cfg_esm_axi_awqos :  4; /* RW, reset: 0x2,  */
        unsigned int reserved_0        : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_axi_qos_config_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_state_observe0_t
  * @address     0x2044
  * @brief       dptx hdcp13 auth state observe0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_state_observe0 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_state_observe0 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_state_observe0_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_state_observe1_t
  * @address     0x2048
  * @brief       dptx hdcp13 auth state observe1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_state_observe1 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_state_observe1 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_state_observe1_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_state_observe2_t
  * @address     0x204c
  * @brief       dptx hdcp13 auth state observe2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_state_observe2 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_state_observe2 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_state_observe2_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_substate_observe0_t
  * @address     0x2050
  * @brief       dptx hdcp13 auth substate observe0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_substate_observe0 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_substate_observe0 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_substate_observe0_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_substate_observe1_t
  * @address     0x2054
  * @brief       dptx hdcp13 auth substate observe1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_substate_observe1 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_substate_observe1 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_substate_observe1_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_substate_observe2_t
  * @address     0x2058
  * @brief       dptx hdcp13 auth substate observe2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_substate_observe2 : 32; /* RO, reset: 0x00000000, dptx_hdcp13_auth_substate_observe2 */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_substate_observe2_t;
/**
  * @union       dptx_sctrl_dptx_hdcp13_auth_state_observe_enable_t
  * @address     0x205c
  * @brief       dptx hdcp13 auth state observe enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dptx_hdcp13_auth_substate_enable :  1; /* RW, reset: 0x1, dptx_hdcp13_auth_substate_enable */
        unsigned int dptx_hdcp13_auth_state_enable    :  1; /* RW, reset: 0x1, dptx_hdcp13_auth_state_enable */
        unsigned int reserved_0                       : 30; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_hdcp13_auth_state_observe_enable_t;
/**
  * @union       dptx_sctrl_dptx_esm_sid_config_t
  * @address     0x3bfc
  * @brief       dptx esm sid config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sid_sec_dp_esm :  8; /* RW, reset: 0x00,  */
        unsigned int reserved_0     : 24; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_sid_config_t;
/**
  * @union       dptx_sctrl_dptx_esm_ssid_config_t
  * @address     0x7bfc
  * @brief       dptx esm ssid config
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ssid_sec_dp_esm  :  8; /* RW, reset: 0x00,  */
        unsigned int ssidv_sec_dp_esm :  1; /* RW, reset: 0x0,  */
        unsigned int reserved_0       : 23; /* NA, reserved */
    } reg;
} dptx_sctrl_dptx_esm_ssid_config_t;
/**
  * @union       dptx_sctrl_version_tail_t
  * @address     0xbffc
  * @brief       version tail
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int version_tail : 32; /* RW, reset: 0x00031024, Tag:20241024,RTL0P5TRIAL02 */
    } reg;
} dptx_sctrl_version_tail_t;


#endif /* __DPTX_SCTRL_REGIF_H__ */
