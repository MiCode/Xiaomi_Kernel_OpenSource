/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dsi_top_sctrl
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 8KiB
 * GenerateDate : 2025-01-13 15:37:44
 * author/date  : 2024.2.28/Lixiaojie3
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DSI_TOP_SCTRL_REGIF_H__
#define __DSI_TOP_SCTRL_REGIF_H__

#define DSI_TOP_SCTRL_DSI0_SRESET_SET                      0x0000
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_DSI0_SCTRL_N_SHIFT                 0 /* ip_prst_dsi0_sctrl_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_DSI0_CTRL_N_SHIFT                  1 /* ip_prst_dsi0_ctrl_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_PHY0_N_SHIFT                       2 /* ip_prst_phy0_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_PHY0_N_SHIFT                        3 /* ip_rst_phy0_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_PHY0_SHUTDOWN_N_SHIFT               4 /* ip_rst_phy0_shutdown_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_DSI0_VG_N_SHIFT                     5 /* ip_rst_dsi0_vg_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_DSI0_OHSYNC_N_SHIFT                 6 /* ip_rst_dsi0_ohsync_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR                      0x0004
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_DSI0_SCTRL_N_SHIFT                 0 /* ip_prst_dsi0_sctrl_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_DSI0_CTRL_N_SHIFT                  1 /* ip_prst_dsi0_ctrl_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_PHY0_N_SHIFT                       2 /* ip_prst_phy0_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_PHY0_N_SHIFT                        3 /* ip_rst_phy0_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_PHY0_SHUTDOWN_N_SHIFT               4 /* ip_rst_phy0_shutdown_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_DSI0_VG_N_SHIFT                     5 /* ip_rst_dsi0_vg_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_DSI0_OHSYNC_N_SHIFT                 6 /* ip_rst_dsi0_ohsync_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ                     0x0008
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_SCTRL_N_SHIFT                0
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_SCTRL_N_MASK                 0x00000001 /* ip_prst_dsi0_sctrl_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_CTRL_N_SHIFT                 1
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_CTRL_N_MASK                  0x00000002 /* ip_prst_dsi0_ctrl_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_PHY0_N_SHIFT                      2
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_PHY0_N_MASK                       0x00000004 /* ip_prst_phy0_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_N_SHIFT                       3
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_N_MASK                        0x00000008 /* ip_rst_phy0_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_SHUTDOWN_N_SHIFT              4
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_SHUTDOWN_N_MASK               0x00000010 /* ip_rst_phy0_shutdown_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_VG_N_SHIFT                    5
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_VG_N_MASK                     0x00000020 /* ip_rst_dsi0_vg_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_OHSYNC_N_SHIFT                6
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_OHSYNC_N_MASK                 0x00000040 /* ip_rst_dsi0_ohsync_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET                      0x0010
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_DSI1_SCTRL_N_SHIFT                 0 /* ip_prst_dsi1_sctrl_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_DSI1_CTRL_N_SHIFT                  1 /* ip_prst_dsi1_ctrl_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_PHY1_N_SHIFT                       2 /* ip_prst_phy1_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_PHY1_N_SHIFT                        3 /* ip_rst_phy1_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_PHY1_SHUTDOWN_N_SHIFT               4 /* ip_rst_phy1_shutdown_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_DSI1_VG_N_SHIFT                     5 /* ip_rst_dsi1_vg_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_DSI1_OHSYNC_N_SHIFT                 6 /* ip_rst_dsi1_ohsync_n, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR                      0x0014
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_DSI1_SCTRL_N_SHIFT                 0 /* ip_prst_dsi1_sctrl_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_DSI1_CTRL_N_SHIFT                  1 /* ip_prst_dsi1_ctrl_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_PHY1_N_SHIFT                       2 /* ip_prst_phy1_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_PHY1_N_SHIFT                        3 /* ip_rst_phy1_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_PHY1_SHUTDOWN_N_SHIFT               4 /* ip_rst_phy1_shutdown_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_DSI1_VG_N_SHIFT                     5 /* ip_rst_dsi1_vg_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_DSI1_OHSYNC_N_SHIFT                 6 /* ip_rst_dsi1_ohsync_n, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ                     0x0018
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_SCTRL_N_SHIFT                0
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_SCTRL_N_MASK                 0x00000001 /* ip_prst_dsi1_sctrl_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_CTRL_N_SHIFT                 1
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_CTRL_N_MASK                  0x00000002 /* ip_prst_dsi1_ctrl_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_PHY1_N_SHIFT                      2
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_PHY1_N_MASK                       0x00000004 /* ip_prst_phy1_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_N_SHIFT                       3
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_N_MASK                        0x00000008 /* ip_rst_phy1_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_SHUTDOWN_N_SHIFT              4
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_SHUTDOWN_N_MASK               0x00000010 /* ip_rst_phy1_shutdown_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_VG_N_SHIFT                    5
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_VG_N_MASK                     0x00000020 /* ip_rst_dsi1_vg_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_OHSYNC_N_SHIFT                6
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_OHSYNC_N_MASK                 0x00000040 /* ip_rst_dsi1_ohsync_n, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET                     0x0020
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_VG_IPI0_SHIFT                  0 /* gt_clk_dsi_vg_ipi0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_CTRL0_SHIFT                   1 /* gt_pclk_dsi_ctrl0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_PHY0_SHIFT                    2 /* gt_pclk_dsi_phy0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_SCTRL0_SHIFT                  3 /* gt_pclk_dsi_sctrl0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_SYS_CTRL0_SHIFT                4 /* gt_clk_dsi_sys_ctrl0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_PHY0_CFG_SHIFT                     5 /* gt_clk_phy0_cfg, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_CTRL_IPI0_SHIFT                6 /* gt_clk_dsi_ctrl_ipi0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_CTRL0_HSTX_SHIFT               7 /* gt_clk_dsi_ctrl0_hstx, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_PLL0_GPCLK_SHIFT               8 /* gt_clk_dsi_pll0_gpclk, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_OHSYNC_IPI0_SHIFT              9 /* gt_clk_dsi_ohsync_ipi0, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR                     0x0024
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_VG_IPI0_SHIFT                  0 /* gt_clk_dsi_vg_ipi0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_CTRL0_SHIFT                   1 /* gt_pclk_dsi_ctrl0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_PHY0_SHIFT                    2 /* gt_pclk_dsi_phy0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_SCTRL0_SHIFT                  3 /* gt_pclk_dsi_sctrl0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_SYS_CTRL0_SHIFT                4 /* gt_clk_dsi_sys_ctrl0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_PHY0_CFG_SHIFT                     5 /* gt_clk_phy0_cfg, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_CTRL_IPI0_SHIFT                6 /* gt_clk_dsi_ctrl_ipi0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_CTRL0_HSTX_SHIFT               7 /* gt_clk_dsi_ctrl0_hstx, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_PLL0_GPCLK_SHIFT               8 /* gt_clk_dsi_pll0_gpclk, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_OHSYNC_IPI0_SHIFT              9 /* gt_clk_dsi_ohsync_ipi0, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ                    0x0028
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_VG_IPI0_SHIFT                 0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_VG_IPI0_MASK                  0x00000001 /* gt_clk_dsi_vg_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_CTRL0_SHIFT                  1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_CTRL0_MASK                   0x00000002 /* gt_pclk_dsi_ctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_PHY0_SHIFT                   2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_PHY0_MASK                    0x00000004 /* gt_pclk_dsi_phy0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_SCTRL0_SHIFT                 3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_SCTRL0_MASK                  0x00000008 /* gt_pclk_dsi_sctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL0_SHIFT               4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL0_MASK                0x00000010 /* gt_clk_dsi_sys_ctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_PHY0_CFG_SHIFT                    5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_PHY0_CFG_MASK                     0x00000020 /* gt_clk_phy0_cfg, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI0_SHIFT               6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI0_MASK                0x00000040 /* gt_clk_dsi_ctrl_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL0_HSTX_SHIFT              7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL0_HSTX_MASK               0x00000080 /* gt_clk_dsi_ctrl0_hstx, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_PLL0_GPCLK_SHIFT              8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_PLL0_GPCLK_MASK               0x00000100 /* gt_clk_dsi_pll0_gpclk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI0_SHIFT             9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI0_MASK              0x00000200 /* gt_clk_dsi_ohsync_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET                     0x0030
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_VG_IPI1_SHIFT                  0 /* gt_clk_dsi_vg_ipi1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_CTRL1_SHIFT                   1 /* gt_pclk_dsi_ctrl1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_PHY1_SHIFT                    2 /* gt_pclk_dsi_phy1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_SCTRL1_SHIFT                  3 /* gt_pclk_dsi_sctrl1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_SYS_CTRL1_SHIFT                4 /* gt_clk_dsi_sys_ctrl1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_PHY1_CFG_SHIFT                     5 /* gt_clk_phy1_cfg, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_CTRL_IPI1_SHIFT                6 /* gt_clk_dsi_ctrl_ipi1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_CTRL1_HSTX_SHIFT               7 /* gt_clk_dsi_ctrl1_hstx, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_PLL1_GPCLK_SHIFT               8 /* gt_clk_dsi_pll1_gpclk, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_OHSYNC_IPI1_SHIFT              9 /* gt_clk_dsi_ohsync_ipi1, W1S, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR                     0x0034
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_VG_IPI1_SHIFT                  0 /* gt_clk_dsi_vg_ipi1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_CTRL1_SHIFT                   1 /* gt_pclk_dsi_ctrl1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_PHY1_SHIFT                    2 /* gt_pclk_dsi_phy1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_SCTRL1_SHIFT                  3 /* gt_pclk_dsi_sctrl1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_SYS_CTRL1_SHIFT                4 /* gt_clk_dsi_sys_ctrl1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_PHY1_CFG_SHIFT                     5 /* gt_clk_phy1_cfg, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_CTRL_IPI1_SHIFT                6 /* gt_clk_dsi_ctrl_ipi1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_CTRL1_HSTX_SHIFT               7 /* gt_clk_dsi_ctrl1_hstx, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_PLL1_GPCLK_SHIFT               8 /* gt_clk_dsi_pll1_gpclk, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_OHSYNC_IPI1_SHIFT              9 /* gt_clk_dsi_ohsync_ipi1, W1C, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ                    0x0038
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_VG_IPI1_SHIFT                 0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_VG_IPI1_MASK                  0x00000001 /* gt_clk_dsi_vg_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_CTRL1_SHIFT                  1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_CTRL1_MASK                   0x00000002 /* gt_pclk_dsi_ctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_PHY1_SHIFT                   2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_PHY1_MASK                    0x00000004 /* gt_pclk_dsi_phy1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_SCTRL1_SHIFT                 3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_SCTRL1_MASK                  0x00000008 /* gt_pclk_dsi_sctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL1_SHIFT               4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL1_MASK                0x00000010 /* gt_clk_dsi_sys_ctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_PHY1_CFG_SHIFT                    5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_PHY1_CFG_MASK                     0x00000020 /* gt_clk_phy1_cfg, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI1_SHIFT               6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI1_MASK                0x00000040 /* gt_clk_dsi_ctrl_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL1_HSTX_SHIFT              7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL1_HSTX_MASK               0x00000080 /* gt_clk_dsi_ctrl1_hstx, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_PLL1_GPCLK_SHIFT              8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_PLL1_GPCLK_MASK               0x00000100 /* gt_clk_dsi_pll1_gpclk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI1_SHIFT             9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI1_MASK              0x00000200 /* gt_clk_dsi_ohsync_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST                      0x0040
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_VG_IPI0_SHIFT                   0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_VG_IPI0_MASK                    0x00000001 /* st_clk_dsi_vg_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_CTRL0_SHIFT                    1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_CTRL0_MASK                     0x00000002 /* st_pclk_dsi_ctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_PHY0_SHIFT                     2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_PHY0_MASK                      0x00000004 /* st_pclk_dsi_phy0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_SCTRL0_SHIFT                   3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_SCTRL0_MASK                    0x00000008 /* st_pclk_dsi_sctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL0_SHIFT                 4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL0_MASK                  0x00000010 /* st_clk_dsi_sys_ctrl0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_PHY0_CFG_SHIFT                      5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_PHY0_CFG_MASK                       0x00000020 /* st_clk_phy0_cfg, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI0_SHIFT                 6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI0_MASK                  0x00000040 /* st_clk_dsi_ctrl_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL0_HSTX_SHIFT                7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL0_HSTX_MASK                 0x00000080 /* st_clk_dsi_ctrl0_hstx, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_PLL0_GPCLK_SHIFT                8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_PLL0_GPCLK_MASK                 0x00000100 /* st_clk_dsi_pll0_gpclk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI0_SHIFT               9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI0_MASK                0x00000200 /* st_clk_dsi_ohsync_ipi0, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST                      0x0044
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_VG_IPI1_SHIFT                   0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_VG_IPI1_MASK                    0x00000001 /* st_clk_dsi_vg_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_CTRL1_SHIFT                    1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_CTRL1_MASK                     0x00000002 /* st_pclk_dsi_ctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_PHY1_SHIFT                     2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_PHY1_MASK                      0x00000004 /* st_pclk_dsi_phy1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_SCTRL1_SHIFT                   3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_SCTRL1_MASK                    0x00000008 /* st_pclk_dsi_sctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL1_SHIFT                 4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL1_MASK                  0x00000010 /* st_clk_dsi_sys_ctrl1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_PHY1_CFG_SHIFT                      5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_PHY1_CFG_MASK                       0x00000020 /* st_clk_phy1_cfg, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI1_SHIFT                 6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI1_MASK                  0x00000040 /* st_clk_dsi_ctrl_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL1_HSTX_SHIFT                7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL1_HSTX_MASK                 0x00000080 /* st_clk_dsi_ctrl1_hstx, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_PLL1_GPCLK_SHIFT                8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_PLL1_GPCLK_MASK                 0x00000100 /* st_clk_dsi_pll1_gpclk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI1_SHIFT               9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI1_MASK                0x00000200 /* st_clk_dsi_ohsync_ipi1, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS              0x0050
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL0_BYPASS_SHIFT 0
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL0_BYPASS_MASK  0x00000001 /* clkrst_flag_dsi_sctrl0_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY0_BYPASS_SHIFT  1
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY0_BYPASS_MASK   0x00000002 /* clkrst_flag_dsi_phy0_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL0_BYPASS_SHIFT 2
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL0_BYPASS_MASK  0x00000004 /* clkrst_flag_dsi_ctrl0_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS              0x0054
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL1_BYPASS_SHIFT 0
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL1_BYPASS_MASK  0x00000001 /* clkrst_flag_dsi_sctrl1_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY1_BYPASS_SHIFT  1
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY1_BYPASS_MASK   0x00000002 /* clkrst_flag_dsi_phy1_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL1_BYPASS_SHIFT 2
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL1_BYPASS_MASK  0x00000004 /* clkrst_flag_dsi_ctrl1_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK                 0x0060
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL0_GPCLK_SHIFT          0
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL0_GPCLK_MASK           0x000000ff /* div_clk_dsi_pll0_gpclk, BMRW, 8 bit */
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK                 0x0064
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL1_GPCLK_SHIFT          0
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL1_GPCLK_MASK           0x000000ff /* div_clk_dsi_pll1_gpclk, BMRW, 8 bit */
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG                 0x0068
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG_DIV_CLK_DSI_SYS_CFG_SHIFT             0
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG_DIV_CLK_DSI_SYS_CFG_MASK              0x0000003f /* div_clk_dsi_sys_cfg, BMRW, 6 bit */
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS                  0x006c
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS_DIV_DONE_CLK_DSI_SYS_CFG_SHIFT         0
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS_DIV_DONE_CLK_DSI_SYS_CFG_MASK          0x00000001 /* div_done_clk_dsi_sys_cfg, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL                  0x0070
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_IPI_CLK_BYPASS_SHIFT      0
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_IPI_CLK_BYPASS_MASK       0x00000001 /* gt_auto_dsi0_ipi_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_SYS_CLK_BYPASS_SHIFT      1
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_SYS_CLK_BYPASS_MASK       0x00000002 /* gt_auto_dsi0_sys_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_HSTX_CLK_BYPASS_SHIFT     2
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_HSTX_CLK_BYPASS_MASK      0x00000004 /* gt_auto_dsi0_hstx_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_CFG_FORCE_DSI0_SYS_CLK_ENABLE_SHIFT    3
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_CFG_FORCE_DSI0_SYS_CLK_ENABLE_MASK     0x00000008 /* cfg_force_dsi0_sys_clk_enable, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL                  0x0074
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_IPI_CLK_BYPASS_SHIFT      0
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_IPI_CLK_BYPASS_MASK       0x00000001 /* gt_auto_dsi1_ipi_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_SYS_CLK_BYPASS_SHIFT      1
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_SYS_CLK_BYPASS_MASK       0x00000002 /* gt_auto_dsi1_sys_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_HSTX_CLK_BYPASS_SHIFT     2
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_HSTX_CLK_BYPASS_MASK      0x00000004 /* gt_auto_dsi1_hstx_clk_bypass, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_CFG_FORCE_DSI1_SYS_CLK_ENABLE_SHIFT    3
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_CFG_FORCE_DSI1_SYS_CLK_ENABLE_MASK     0x00000008 /* cfg_force_dsi1_sys_clk_enable, RW, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST                    0x0078
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_IPI_CLK_SHIFT               0
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_IPI_CLK_MASK                0x00000001 /* st_auto_dsi0_ipi_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_SYS_CLK_SHIFT               1
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_SYS_CLK_MASK                0x00000002 /* st_auto_dsi0_sys_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_HSTX_CLK_SHIFT              2
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_HSTX_CLK_MASK               0x00000004 /* st_auto_dsi0_hstx_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST                    0x007c
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_IPI_CLK_SHIFT               0
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_IPI_CLK_MASK                0x00000001 /* st_auto_dsi1_ipi_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_SYS_CLK_SHIFT               1
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_SYS_CLK_MASK                0x00000002 /* st_auto_dsi1_sys_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_HSTX_CLK_SHIFT              2
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_HSTX_CLK_MASK               0x00000004 /* st_auto_dsi1_hstx_clk, RO, 1 bit */
#define DSI_TOP_SCTRL_DSI_MEM_CTRL0                        0x0080
#define DSI_TOP_SCTRL_DSI_MEM_CTRL1                        0x0084
#define DSI_TOP_SCTRL_DSI_MEM_CTRL2                        0x0088
#define DSI_TOP_SCTRL_TESTPIN_SEL                          0x0100
#define DSI_TOP_SCTRL_TESTPIN_SEL_CFG_DSI_TESTPIN_SEL_SHIFT                      0
#define DSI_TOP_SCTRL_TESTPIN_SEL_CFG_DSI_TESTPIN_SEL_MASK                       0x00000001 /* cfg_dsi_testpin_sel, RW, 1 bit */
#define DSI_TOP_SCTRL_IPTEST_SEL                           0x0104
#define DSI_TOP_SCTRL_IPTEST_SEL_CFG_DSI_IPTEST_SEL_SHIFT                        0
#define DSI_TOP_SCTRL_IPTEST_SEL_CFG_DSI_IPTEST_SEL_MASK                         0x00000001 /* cfg_dsi_iptest_sel, RW, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_0                  0x1000
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_0_CFG_DSI_WRAP0_NSFW_CLEAR_SHIFT         0 /* cfg_dsi_wrap0_nsfw_clear, W1T, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1                  0x1004
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_FAIL_PMID_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_FAIL_PMID_MASK          0x000000ff /* dsi_wrap0_nsfw_fail_pmid, RO, 8 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_PERROR_SHIFT            8
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_PERROR_MASK             0x00000100 /* dsi_wrap0_nsfw_perror, RO, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_2                  0x1008
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_0                  0x1010
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_0_CFG_DSI_WRAP1_NSFW_CLEAR_SHIFT         0 /* cfg_dsi_wrap1_nsfw_clear, W1T, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1                  0x1014
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_FAIL_PMID_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_FAIL_PMID_MASK          0x000000ff /* dsi_wrap1_nsfw_fail_pmid, RO, 8 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_PERROR_SHIFT            8
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_PERROR_MASK             0x00000100 /* dsi_wrap1_nsfw_perror, RO, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_2                  0x1018
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_0                    0x1020
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_0_CFG_DSI_TOP_NSFW_CLEAR_SHIFT             0 /* cfg_dsi_top_nsfw_clear, W1T, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1                    0x1024
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_FAIL_PMID_SHIFT             0
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_FAIL_PMID_MASK              0x000000ff /* dsi_top_nsfw_fail_pmid, RO, 8 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_PERROR_SHIFT                8
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_PERROR_MASK                 0x00000100 /* dsi_top_nsfw_perror, RO, 1 bit */
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_2                    0x1028
#define DSI_TOP_SCTRL_VERSION_TAIL                         0x1ffc



/**
  * @union       dsi_top_sctrl_dsi0_sreset_set_t
  * @address     0x0000
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1; /* W1S, reset: 0x0, preset of dsi0 sctrl(Active State: low), write 1 set */
        unsigned int ip_prst_dsi0_ctrl_n    :  1; /* W1S, reset: 0x0, preset of dsi0 ctrl(Active State: low), write 1 set */
        unsigned int ip_prst_phy0_n         :  1; /* W1S, reset: 0x0, preset of dsi0 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_phy0_n          :  1; /* W1S, reset: 0x0, reset of dsi0 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_phy0_shutdown_n :  1; /* W1S, reset: 0x0, shutdown_n of dsi0 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_dsi0_vg_n       :  1; /* W1S, reset: 0x0, reset of dsi0 vg(Active State: low), write 1 set */
        unsigned int ip_rst_dsi0_ohsync_n   :  1; /* W1S, reset: 0x0, reset of dsi0 ohsync(Active State: low), write 1 set */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_sreset_set_t;
/**
  * @union       dsi_top_sctrl_dsi0_sreset_clr_t
  * @address     0x0004
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1; /* W1C, reset: 0x0, preset of dsi0 sctrl(Active State: low), write 1 clear */
        unsigned int ip_prst_dsi0_ctrl_n    :  1; /* W1C, reset: 0x0, preset of dsi0 ctrl(Active State: low), write 1 clear */
        unsigned int ip_prst_phy0_n         :  1; /* W1C, reset: 0x0, preset of dsi0 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_phy0_n          :  1; /* W1C, reset: 0x0, reset of dsi0 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_phy0_shutdown_n :  1; /* W1C, reset: 0x0, shutdown_n of dsi0 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_dsi0_vg_n       :  1; /* W1C, reset: 0x0, reset of dsi0 vg(Active State: low), write 1 clear */
        unsigned int ip_rst_dsi0_ohsync_n   :  1; /* W1C, reset: 0x0, reset of dsi0 ohsync(Active State: low), write 1 clear */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_sreset_clr_t;
/**
  * @union       dsi_top_sctrl_dsi0_sreset_read_t
  * @address     0x0008
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1; /* RO, reset: 0x0, preset of dsi0 sctrl(Active State: low), read addr */
        unsigned int ip_prst_dsi0_ctrl_n    :  1; /* RO, reset: 0x0, preset of dsi0 ctrl(Active State: low), read addr */
        unsigned int ip_prst_phy0_n         :  1; /* RO, reset: 0x0, preset of dsi0 cdphy(Active State: low), read addr */
        unsigned int ip_rst_phy0_n          :  1; /* RO, reset: 0x0, reset of dsi0 cdphy(Active State: low), read addr */
        unsigned int ip_rst_phy0_shutdown_n :  1; /* RO, reset: 0x0, shutdown_n of dsi0 cdphy(Active State: low), read addr */
        unsigned int ip_rst_dsi0_vg_n       :  1; /* RO, reset: 0x0, reset of dsi0 vg(Active State: low), read addr */
        unsigned int ip_rst_dsi0_ohsync_n   :  1; /* RO, reset: 0x0, reset of dsi0 ohsync(Active State: low), read addr */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_sreset_read_t;
/**
  * @union       dsi_top_sctrl_dsi1_sreset_set_t
  * @address     0x0010
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1; /* W1S, reset: 0x0, preset of dsi1 sctrl(Active State: low), write 1 set */
        unsigned int ip_prst_dsi1_ctrl_n    :  1; /* W1S, reset: 0x0, preset of dsi1 ctrl(Active State: low), write 1 set */
        unsigned int ip_prst_phy1_n         :  1; /* W1S, reset: 0x0, preset of dsi1 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_phy1_n          :  1; /* W1S, reset: 0x0, reset of dsi1 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_phy1_shutdown_n :  1; /* W1S, reset: 0x0, shutdown_n of dsi1 cdphy(Active State: low), write 1 set */
        unsigned int ip_rst_dsi1_vg_n       :  1; /* W1S, reset: 0x0, reset of dsi1 vg(Active State: low), write 1 set */
        unsigned int ip_rst_dsi1_ohsync_n   :  1; /* W1S, reset: 0x0, reset of dsi1 ohsync(Active State: low), write 1 set */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_sreset_set_t;
/**
  * @union       dsi_top_sctrl_dsi1_sreset_clr_t
  * @address     0x0014
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1; /* W1C, reset: 0x0, preset of dsi1 sctrl(Active State: low), write 1 clear */
        unsigned int ip_prst_dsi1_ctrl_n    :  1; /* W1C, reset: 0x0, preset of dsi1 ctrl(Active State: low), write 1 clear */
        unsigned int ip_prst_phy1_n         :  1; /* W1C, reset: 0x0, preset of dsi1 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_phy1_n          :  1; /* W1C, reset: 0x0, reset of dsi1 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_phy1_shutdown_n :  1; /* W1C, reset: 0x0, shutdown_n of dsi1 cdphy(Active State: low), write 1 clear */
        unsigned int ip_rst_dsi1_vg_n       :  1; /* W1C, reset: 0x0, reset of dsi1 vg(Active State: low), write 1 clear */
        unsigned int ip_rst_dsi1_ohsync_n   :  1; /* W1C, reset: 0x0, reset of dsi1 ohsync(Active State: low), write 1 clear */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_sreset_clr_t;
/**
  * @union       dsi_top_sctrl_dsi1_sreset_read_t
  * @address     0x0018
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1; /* RO, reset: 0x0, preset of dsi1 sctrl(Active State: low), read addr */
        unsigned int ip_prst_dsi1_ctrl_n    :  1; /* RO, reset: 0x0, preset of dsi1 ctrl(Active State: low), read addr */
        unsigned int ip_prst_phy1_n         :  1; /* RO, reset: 0x0, preset of dsi1 cdphy(Active State: low), read addr */
        unsigned int ip_rst_phy1_n          :  1; /* RO, reset: 0x0, reset of dsi1 cdphy(Active State: low), read addr */
        unsigned int ip_rst_phy1_shutdown_n :  1; /* RO, reset: 0x0, shutdown_n of dsi1 cdphy(Active State: low), read addr */
        unsigned int ip_rst_dsi1_vg_n       :  1; /* RO, reset: 0x0, reset of dsi1 vg(Active State: low), read addr */
        unsigned int ip_rst_dsi1_ohsync_n   :  1; /* RO, reset: 0x0, reset of dsi1 ohsync(Active State: low), read addr */
        unsigned int reserved_0             : 25; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_sreset_read_t;
/**
  * @union       dsi_top_sctrl_dsi0_clkgate_set_t
  * @address     0x0020
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1; /* W1S, reset: 0x0, clk_dsi_vg_ipi0 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_ctrl0      :  1; /* W1S, reset: 0x0, pclk_dsi_ctrl0 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_phy0       :  1; /* W1S, reset: 0x0, pclk_dsi_phy0 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_sctrl0     :  1; /* W1S, reset: 0x0, pclk_dsi_sctrl0 gate enable(Active State: High), write 1 set */
        unsigned int gt_clk_dsi_sys_ctrl0   :  1; /* W1S, reset: 0x0, clk_dsi_sys_ctrl0 gate en(Active State: High), write 1 set */
        unsigned int gt_clk_phy0_cfg        :  1; /* W1S, reset: 0x0, clk_phy0_cfg gate en(Active State: High), write 1 set */
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1; /* W1S, reset: 0x0, clk_dsi_ctrl_ipi0 enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1; /* W1S, reset: 0x0, clk_dsi_ctrl0_hstx enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_pll0_gpclk  :  1; /* W1S, reset: 0x0, pll0_gpclk enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1; /* W1S, reset: 0x0, clk_dsi_ohsync_ipi0 gate enable(Active State: High), write 1 set */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_clkgate_set_t;
/**
  * @union       dsi_top_sctrl_dsi0_clkgate_clr_t
  * @address     0x0024
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1; /* W1C, reset: 0x0, clk_dsi_vg_ipi0 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_ctrl0      :  1; /* W1C, reset: 0x0, pclk_dsi_ctrl0 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_phy0       :  1; /* W1C, reset: 0x0, pclk_dsi_phy0 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_sctrl0     :  1; /* W1C, reset: 0x0, pclk_dsi_sctrl0 gate enable(Active State: High), write 1 clear */
        unsigned int gt_clk_dsi_sys_ctrl0   :  1; /* W1C, reset: 0x0, clk_dsi_sys_ctrl0 gate en(Active State: High), write 1 clear */
        unsigned int gt_clk_phy0_cfg        :  1; /* W1C, reset: 0x0, clk_phy0_cfg gate en(Active State: High), write 1 clear */
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1; /* W1C, reset: 0x0, clk_dsi_ctrl_ipi0 enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1; /* W1C, reset: 0x0, clk_dsi_ctrl0_hstx enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_pll0_gpclk  :  1; /* W1C, reset: 0x0, pll0_gpclk enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1; /* W1C, reset: 0x0, clk_dsi_ohsync_ipi0 gate enable(Active State: High), write 1 clear */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_clkgate_clr_t;
/**
  * @union       dsi_top_sctrl_dsi0_clkgate_read_t
  * @address     0x0028
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1; /* RO, reset: 0x0, clk_dsi_vg_ipi0 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_ctrl0      :  1; /* RO, reset: 0x0, pclk_dsi_ctrl0 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_phy0       :  1; /* RO, reset: 0x0, pclk_dsi_phy0 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_sctrl0     :  1; /* RO, reset: 0x0, pclk_dsi_sctrl0 gate enable(Active State: High), read addr */
        unsigned int gt_clk_dsi_sys_ctrl0   :  1; /* RO, reset: 0x0, clk_dsi_sys_ctrl0 gate en(Active State: High), read addr */
        unsigned int gt_clk_phy0_cfg        :  1; /* RO, reset: 0x0, clk_phy0_cfg gate en(Active State: High), read addr */
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1; /* RO, reset: 0x0, clk_dsi_ctrl_ipi0 enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1; /* RO, reset: 0x0, clk_dsi_ctrl0_hstx enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_pll0_gpclk  :  1; /* RO, reset: 0x0, pll0_gpclk enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1; /* RO, reset: 0x0, clk_dsi_ohsync_ipi0 gate enable(Active State: High), read addr */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_clkgate_read_t;
/**
  * @union       dsi_top_sctrl_dsi1_clkgate_set_t
  * @address     0x0030
  * @brief       SCR set register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1; /* W1S, reset: 0x0, clk_dsi_vg_ipi1 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_ctrl1      :  1; /* W1S, reset: 0x0, pclk_dsi_ctrl1 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_phy1       :  1; /* W1S, reset: 0x0, pclk_dsi_phy1 gate enable(Active State: High), write 1 set */
        unsigned int gt_pclk_dsi_sctrl1     :  1; /* W1S, reset: 0x0, pclk_dsi_sctrl1 gate enable(Active State: High), write 1 set */
        unsigned int gt_clk_dsi_sys_ctrl1   :  1; /* W1S, reset: 0x0, clk_dsi_sys_ctrl1 gate en(Active State: High), write 1 set */
        unsigned int gt_clk_phy1_cfg        :  1; /* W1S, reset: 0x0, clk_phy1_cfg gate en(Active State: High), write 1 set */
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1; /* W1S, reset: 0x0, clk_dsi_ctrl_ipi1 enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1; /* W1S, reset: 0x0, clk_dsi_ctrl1_hstx enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_pll1_gpclk  :  1; /* W1S, reset: 0x0, pll1_gpclk enable(Active State: high), write 1 set */
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1; /* W1S, reset: 0x0, clk_dsi_ohsync_ipi1 gate enable(Active State: High), write 1 set */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_clkgate_set_t;
/**
  * @union       dsi_top_sctrl_dsi1_clkgate_clr_t
  * @address     0x0034
  * @brief       SCR clear register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1; /* W1C, reset: 0x0, clk_dsi_vg_ipi1 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_ctrl1      :  1; /* W1C, reset: 0x0, pclk_dsi_ctrl1 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_phy1       :  1; /* W1C, reset: 0x0, pclk_dsi_phy1 gate enable(Active State: High), write 1 clear */
        unsigned int gt_pclk_dsi_sctrl1     :  1; /* W1C, reset: 0x0, pclk_dsi_sctrl1 gate enable(Active State: High), write 1 clear */
        unsigned int gt_clk_dsi_sys_ctrl1   :  1; /* W1C, reset: 0x0, clk_dsi_sys_ctrl1 gate en(Active State: High), write 1 clear */
        unsigned int gt_clk_phy1_cfg        :  1; /* W1C, reset: 0x0, clk_phy1_cfg gate en(Active State: High), write 1 clear */
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1; /* W1C, reset: 0x0, clk_dsi_ctrl_ipi1 enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1; /* W1C, reset: 0x0, clk_dsi_ctrl1_hstx enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_pll1_gpclk  :  1; /* W1C, reset: 0x0, pll1_gpclk enable(Active State: high), write 1 clear */
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1; /* W1C, reset: 0x0, clk_dsi_ohsync_ipi1 gate enable(Active State: High), write 1 clear */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_clkgate_clr_t;
/**
  * @union       dsi_top_sctrl_dsi1_clkgate_read_t
  * @address     0x0038
  * @brief       SCR read register
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1; /* RO, reset: 0x0, clk_dsi_vg_ipi1 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_ctrl1      :  1; /* RO, reset: 0x0, pclk_dsi_ctrl1 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_phy1       :  1; /* RO, reset: 0x0, pclk_dsi_phy1 gate enable(Active State: High), read addr */
        unsigned int gt_pclk_dsi_sctrl1     :  1; /* RO, reset: 0x0, pclk_dsi_sctrl1 gate enable(Active State: High), read addr */
        unsigned int gt_clk_dsi_sys_ctrl1   :  1; /* RO, reset: 0x0, clk_dsi_sys_ctrl1 gate en(Active State: High), read addr */
        unsigned int gt_clk_phy1_cfg        :  1; /* RO, reset: 0x0, clk_phy1_cfg gate en(Active State: High), read addr */
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1; /* RO, reset: 0x0, clk_dsi_ctrl_ipi1 enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1; /* RO, reset: 0x0, clk_dsi_ctrl1_hstx enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_pll1_gpclk  :  1; /* RO, reset: 0x0, pll1_gpclk enable(Active State: high), read addr */
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1; /* RO, reset: 0x0, clk_dsi_ohsync_ipi1 gate enable(Active State: High), read addr */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_clkgate_read_t;
/**
  * @union       dsi_top_sctrl_dsi0_clkgate_st_t
  * @address     0x0040
  * @brief       dsi0_clkgate_st
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dsi_vg_ipi0     :  1; /* RO, reset: 0x0, clk_dsi_vg_ipi0 gate state */
        unsigned int st_pclk_dsi_ctrl0      :  1; /* RO, reset: 0x0, pclk_dsi_ctrl0 gate state */
        unsigned int st_pclk_dsi_phy0       :  1; /* RO, reset: 0x0, pclk_dsi_phy0 gate state */
        unsigned int st_pclk_dsi_sctrl0     :  1; /* RO, reset: 0x0, pclk_dsi_sctrl0 gate state */
        unsigned int st_clk_dsi_sys_ctrl0   :  1; /* RO, reset: 0x0, clk_dsi_sys_ctrl0 gate state */
        unsigned int st_clk_phy0_cfg        :  1; /* RO, reset: 0x0, clk_phy0_cfg gate state */
        unsigned int st_clk_dsi_ctrl_ipi0   :  1; /* RO, reset: 0x0, clk_dsi_ctrl_ipi0 gate state */
        unsigned int st_clk_dsi_ctrl0_hstx  :  1; /* RO, reset: 0x0, clk_dsi_ctrl0_hstx gate state */
        unsigned int st_clk_dsi_pll0_gpclk  :  1; /* RO, reset: 0x0, pll0_gpclk gate state */
        unsigned int st_clk_dsi_ohsync_ipi0 :  1; /* RO, reset: 0x0, clk_dsi_ohsync_ipi0 gate state */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_clkgate_st_t;
/**
  * @union       dsi_top_sctrl_dsi1_clkgate_st_t
  * @address     0x0044
  * @brief       dsi1_clkgate_st
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dsi_vg_ipi1     :  1; /* RO, reset: 0x0, clk_dsi_vg_ipi1 gate state */
        unsigned int st_pclk_dsi_ctrl1      :  1; /* RO, reset: 0x0, pclk_dsi_ctrl1 gate state */
        unsigned int st_pclk_dsi_phy1       :  1; /* RO, reset: 0x0, pclk_dsi_phy1 gate state */
        unsigned int st_pclk_dsi_sctrl1     :  1; /* RO, reset: 0x0, pclk_dsi_sctrl1 gate state */
        unsigned int st_clk_dsi_sys_ctrl1   :  1; /* RO, reset: 0x0, clk_dsi_sys_ctrl1 gate state */
        unsigned int st_clk_phy1_cfg        :  1; /* RO, reset: 0x0, clk_phy1_cfg gate state */
        unsigned int st_clk_dsi_ctrl_ipi1   :  1; /* RO, reset: 0x0, clk_dsi_ctrl_ipi1 gate state */
        unsigned int st_clk_dsi_ctrl1_hstx  :  1; /* RO, reset: 0x0, clk_dsi_ctrl1_hstx gate state */
        unsigned int st_clk_dsi_pll1_gpclk  :  1; /* RO, reset: 0x0, pll1_gpclk gate state */
        unsigned int st_clk_dsi_ohsync_ipi1 :  1; /* RO, reset: 0x0, clk_dsi_ohsync_ipi1 gate state */
        unsigned int reserved_0             : 22; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_clkgate_st_t;
/**
  * @union       dsi_top_sctrl_dsi0_clkrst_flag_bypass_t
  * @address     0x0050
  * @brief       DSI0_clkrst_flag_bypass
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_dsi_sctrl0_bypass :  1; /* RW, reset: 0x0, dsi crg模块中dsi_sctrl0_clkrst_flag的bypass控制 */
        unsigned int clkrst_flag_dsi_phy0_bypass   :  1; /* RW, reset: 0x0, dsi crg模块中dsi_phy0_clkrst_flag的bypass控制 */
        unsigned int clkrst_flag_dsi_ctrl0_bypass  :  1; /* RW, reset: 0x0, dsi crg模块中dsi_ctrl0_clkrst_flag的bypass控制 */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_clkrst_flag_bypass_t;
/**
  * @union       dsi_top_sctrl_dsi1_clkrst_flag_bypass_t
  * @address     0x0054
  * @brief       DSI1_clkrst_flag_bypass
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_dsi_sctrl1_bypass :  1; /* RW, reset: 0x0, dsi crg模块中dsi_sctrl1_clkrst_flag的bypass控制 */
        unsigned int clkrst_flag_dsi_phy1_bypass   :  1; /* RW, reset: 0x0, dsi crg模块中dsi_phy1_clkrst_flag的bypass控制 */
        unsigned int clkrst_flag_dsi_ctrl1_bypass  :  1; /* RW, reset: 0x0, dsi crg模块中dsi_ctrl1_clkrst_flag的bypass控制 */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_clkrst_flag_bypass_t;
/**
  * @union       dsi_top_sctrl_dsi0_div_ratio_gpclk_t
  * @address     0x0060
  * @brief       DSI0_DIV_RATIO_GPCLK
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll0_gpclk :  8; /* BMRW, reset: 0x3f, The div factor when select gpclk clk from cdphy0 pll; */
        unsigned int reserved_0             :  8; /* NA, Reserved */
        unsigned int _bm_                   : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} dsi_top_sctrl_dsi0_div_ratio_gpclk_t;
/**
  * @union       dsi_top_sctrl_dsi1_div_ratio_gpclk_t
  * @address     0x0064
  * @brief       DSI1_DIV_RATIO_GPCLK
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll1_gpclk :  8; /* BMRW, reset: 0x3f, The div factor when select gpclk clk from cdphy1 pll; */
        unsigned int reserved_0             :  8; /* NA, Reserved */
        unsigned int _bm_                   : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} dsi_top_sctrl_dsi1_div_ratio_gpclk_t;
/**
  * @union       dsi_top_sctrl_dsi_div_ratio_syscfg_t
  * @address     0x0068
  * @brief       DSI_DIV_RATIO_SYSCFG
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_sys_cfg :  6; /* BMRW, reset: 0x04, dsi crg中clk_dsi_sys时钟分频的分频比控制，默认5分频 */
        unsigned int reserved_0          : 10; /* NA, Reserved */
        unsigned int _bm_                : 16; /* BM, reset: 0x0000, wdata[31:16] mask low 16 wdata. \n1: allow overrite  \n0: wdata invalid, keep old value */
    } reg;
} dsi_top_sctrl_dsi_div_ratio_syscfg_t;
/**
  * @union       dsi_top_sctrl_dsi_div_done_status_t
  * @address     0x006c
  * @brief       crg_div_done_status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_dsi_sys_cfg :  1; /* RO, reset: 0x1, Dsi crg中对clk_dsi_sys时钟分频结束的状态信号 */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi_div_done_status_t;
/**
  * @union       dsi_top_sctrl_dsi0_auto_gate_ctrl_t
  * @address     0x0070
  * @brief       DSI0_AUTO_GATE_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_dsi0_ipi_clk_bypass   :  1; /* RW, reset: 0x1, set dsi0_ipi clk gate enable */
        unsigned int gt_auto_dsi0_sys_clk_bypass   :  1; /* RW, reset: 0x1, set dsi0_sys clk gate enable */
        unsigned int gt_auto_dsi0_hstx_clk_bypass  :  1; /* RW, reset: 0x1, set dsi0_hstx clk gate enable */
        unsigned int cfg_force_dsi0_sys_clk_enable :  1; /* RW, reset: 0x1, force dsi0_sys clk gate enable */
        unsigned int reserved_0                    : 28; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_auto_gate_ctrl_t;
/**
  * @union       dsi_top_sctrl_dsi1_auto_gate_ctrl_t
  * @address     0x0074
  * @brief       DSI1_AUTO_GATE_CTRL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_dsi1_ipi_clk_bypass   :  1; /* RW, reset: 0x1, set dsi1_ipi clk gate enable */
        unsigned int gt_auto_dsi1_sys_clk_bypass   :  1; /* RW, reset: 0x1, set dsi1_sys clk gate enable */
        unsigned int gt_auto_dsi1_hstx_clk_bypass  :  1; /* RW, reset: 0x1, set dsi1_hstx clk gate enable */
        unsigned int cfg_force_dsi1_sys_clk_enable :  1; /* RW, reset: 0x1, force dsi1_sys clk gate enable */
        unsigned int reserved_0                    : 28; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_auto_gate_ctrl_t;
/**
  * @union       dsi_top_sctrl_dsi0_auto_gate_st_t
  * @address     0x0078
  * @brief       DSI0_AUTO_GATE_STATE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_auto_dsi0_ipi_clk  :  1; /* RO, reset: 0x1, dsi0_ipi clk auto gate state */
        unsigned int st_auto_dsi0_sys_clk  :  1; /* RO, reset: 0x1, dsi0_sys clk auto gate state */
        unsigned int st_auto_dsi0_hstx_clk :  1; /* RO, reset: 0x1, dsi0_hstx clk auto gate state */
        unsigned int reserved_0            : 29; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi0_auto_gate_st_t;
/**
  * @union       dsi_top_sctrl_dsi1_auto_gate_st_t
  * @address     0x007c
  * @brief       DSI1_AUTO_GATE_STATE
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int st_auto_dsi1_ipi_clk  :  1; /* RO, reset: 0x1, dsi1_ipi clk auto gate state */
        unsigned int st_auto_dsi1_sys_clk  :  1; /* RO, reset: 0x1, dsi1_sys clk auto gate state */
        unsigned int st_auto_dsi1_hstx_clk :  1; /* RO, reset: 0x1, dsi1_hstx clk auto gate state */
        unsigned int reserved_0            : 29; /* NA, reserved */
    } reg;
} dsi_top_sctrl_dsi1_auto_gate_st_t;
/**
  * @union       dsi_top_sctrl_dsi_mem_ctrl0_t
  * @address     0x0080
  * @brief       mem ctrl bus
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus0 : 32; /* RW, reset: 0x55856158, mem_ctrl_bus defult value[31:0] */
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl0_t;
/**
  * @union       dsi_top_sctrl_dsi_mem_ctrl1_t
  * @address     0x0084
  * @brief       mem ctrl bus
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus1 : 32; /* RW, reset: 0x002ac2a1, mem_ctrl_bus defult value[63:32] */
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl1_t;
/**
  * @union       dsi_top_sctrl_dsi_mem_ctrl2_t
  * @address     0x0088
  * @brief       mem ctrl bus
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus2 : 32; /* RW, reset: 0x00000000, mem_ctrl_bus defult value[95:64] */
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl2_t;
/**
  * @union       dsi_top_sctrl_testpin_sel_t
  * @address     0x0100
  * @brief       debug test pin sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_testpin_sel :  1; /* RW, reset: 0x0, test pin sel:\n0:dsi0 test pin selected;\n1:dsi1 test pin selected; */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_testpin_sel_t;
/**
  * @union       dsi_top_sctrl_iptest_sel_t
  * @address     0x0104
  * @brief       IPTEST sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_iptest_sel :  1; /* RW, reset: 0x0, iptest sel:\n0:dsi0 iptest selected;\n1:dsi1 iptest selected; */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_iptest_sel_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap0_0_t
  * @address     0x1000
  * @brief       dsi_wrap0 nsfw control0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_wrap0_nsfw_clear :  1; /* W1T, reset: 0x0, dsi wrap0 nsfw clear control */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_0_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap0_1_t
  * @address     0x1004
  * @brief       dsi_wrap0 nsfw control1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap0_nsfw_fail_pmid :  8; /* RO, reset: 0x00, dsi wrap0 nsfw perror fail pmid */
        unsigned int dsi_wrap0_nsfw_perror    :  1; /* RO, reset: 0x0, dsi wrap0 nsfw perror */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_1_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap0_2_t
  * @address     0x1008
  * @brief       dsi_wrap0 nsfw control2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap0_nsfw_fail_paddr : 32; /* RO, reset: 0x00000000, dsi wrap0 nsfw perror fail paddr */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_2_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap1_0_t
  * @address     0x1010
  * @brief       dsi_wrap1 nsfw control0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_wrap1_nsfw_clear :  1; /* W1T, reset: 0x0, dsi wrap1 nsfw clear control */
        unsigned int reserved_0               : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_0_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap1_1_t
  * @address     0x1014
  * @brief       dsi_wrap1 nsfw control1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap1_nsfw_fail_pmid :  8; /* RO, reset: 0x00, dsi wrap1 nsfw perror fail pmid */
        unsigned int dsi_wrap1_nsfw_perror    :  1; /* RO, reset: 0x0, dsi wrap1 nsfw perror */
        unsigned int reserved_0               : 23; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_1_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_wrap1_2_t
  * @address     0x1018
  * @brief       dsi_wrap1 nsfw control2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap1_nsfw_fail_paddr : 32; /* RO, reset: 0x00000000, dsi wrap1 nsfw perror fail paddr */
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_2_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_top_0_t
  * @address     0x1020
  * @brief       dsi_top nsfw control0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_top_nsfw_clear :  1; /* W1T, reset: 0x0, dsi top nsfw clear control */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_top_0_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_top_1_t
  * @address     0x1024
  * @brief       dsi_top nsfw control1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_top_nsfw_fail_pmid :  8; /* RO, reset: 0x00, dsi_top nsfw perror fail pmid */
        unsigned int dsi_top_nsfw_perror    :  1; /* RO, reset: 0x0, dsi_top nsfw perror */
        unsigned int reserved_0             : 23; /* NA, reserved */
    } reg;
} dsi_top_sctrl_ns_firewall_top_1_t;
/**
  * @union       dsi_top_sctrl_ns_firewall_top_2_t
  * @address     0x1028
  * @brief       dsi_top nsfw control2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_top_nsfw_fail_paddr : 32; /* RO, reset: 0x00000000, dsi_top nsfw perror fail paddr */
    } reg;
} dsi_top_sctrl_ns_firewall_top_2_t;
/**
  * @union       dsi_top_sctrl_version_tail_t
  * @address     0x1ffc
  * @brief       VERSION_TAIL
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_subsys_top_sctrl_rsv_reg : 32; /* RW, reset: 0x5a5a5a5a,  */
    } reg;
} dsi_top_sctrl_version_tail_t;


#endif /* __DSI_TOP_SCTRL_REGIF_H__ */
