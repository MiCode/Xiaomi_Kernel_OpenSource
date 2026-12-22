/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for dsi_top_sctrl
 *
 */

#ifndef __DSI_TOP_SCTRL_REGIF_H__
#define __DSI_TOP_SCTRL_REGIF_H__

#define DSI_TOP_SCTRL_DSI0_SRESET_SET                      0x0000
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_DSI0_SCTRL_N_SHIFT                 0
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_DSI0_CTRL_N_SHIFT                  1
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_PRST_PHY0_N_SHIFT                       2
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_PHY0_N_SHIFT                        3
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_PHY0_SHUTDOWN_N_SHIFT               4
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_DSI0_VG_N_SHIFT                     5
#define DSI_TOP_SCTRL_DSI0_SRESET_SET_IP_RST_DSI0_OHSYNC_N_SHIFT                 6
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR                      0x0004
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_DSI0_SCTRL_N_SHIFT                 0
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_DSI0_CTRL_N_SHIFT                  1
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_PRST_PHY0_N_SHIFT                       2
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_PHY0_N_SHIFT                        3
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_PHY0_SHUTDOWN_N_SHIFT               4
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_DSI0_VG_N_SHIFT                     5
#define DSI_TOP_SCTRL_DSI0_SRESET_CLR_IP_RST_DSI0_OHSYNC_N_SHIFT                 6
#define DSI_TOP_SCTRL_DSI0_SRESET_READ                     0x0008
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_SCTRL_N_SHIFT                0
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_SCTRL_N_MASK                 0x00000001
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_CTRL_N_SHIFT                 1
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_DSI0_CTRL_N_MASK                  0x00000002
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_PHY0_N_SHIFT                      2
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_PRST_PHY0_N_MASK                       0x00000004
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_N_SHIFT                       3
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_N_MASK                        0x00000008
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_SHUTDOWN_N_SHIFT              4
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_PHY0_SHUTDOWN_N_MASK               0x00000010
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_VG_N_SHIFT                    5
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_VG_N_MASK                     0x00000020
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_OHSYNC_N_SHIFT                6
#define DSI_TOP_SCTRL_DSI0_SRESET_READ_IP_RST_DSI0_OHSYNC_N_MASK                 0x00000040
#define DSI_TOP_SCTRL_DSI1_SRESET_SET                      0x0010
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_DSI1_SCTRL_N_SHIFT                 0
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_DSI1_CTRL_N_SHIFT                  1
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_PRST_PHY1_N_SHIFT                       2
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_PHY1_N_SHIFT                        3
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_PHY1_SHUTDOWN_N_SHIFT               4
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_DSI1_VG_N_SHIFT                     5
#define DSI_TOP_SCTRL_DSI1_SRESET_SET_IP_RST_DSI1_OHSYNC_N_SHIFT                 6
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR                      0x0014
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_DSI1_SCTRL_N_SHIFT                 0
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_DSI1_CTRL_N_SHIFT                  1
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_PRST_PHY1_N_SHIFT                       2
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_PHY1_N_SHIFT                        3
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_PHY1_SHUTDOWN_N_SHIFT               4
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_DSI1_VG_N_SHIFT                     5
#define DSI_TOP_SCTRL_DSI1_SRESET_CLR_IP_RST_DSI1_OHSYNC_N_SHIFT                 6
#define DSI_TOP_SCTRL_DSI1_SRESET_READ                     0x0018
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_SCTRL_N_SHIFT                0
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_SCTRL_N_MASK                 0x00000001
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_CTRL_N_SHIFT                 1
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_DSI1_CTRL_N_MASK                  0x00000002
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_PHY1_N_SHIFT                      2
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_PRST_PHY1_N_MASK                       0x00000004
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_N_SHIFT                       3
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_N_MASK                        0x00000008
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_SHUTDOWN_N_SHIFT              4
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_PHY1_SHUTDOWN_N_MASK               0x00000010
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_VG_N_SHIFT                    5
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_VG_N_MASK                     0x00000020
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_OHSYNC_N_SHIFT                6
#define DSI_TOP_SCTRL_DSI1_SRESET_READ_IP_RST_DSI1_OHSYNC_N_MASK                 0x00000040
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET                     0x0020
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_VG_IPI0_SHIFT                  0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_CTRL0_SHIFT                   1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_PHY0_SHIFT                    2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_PCLK_DSI_SCTRL0_SHIFT                  3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_SYS_CTRL0_SHIFT                4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_PHY0_CFG_SHIFT                     5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_CTRL_IPI0_SHIFT                6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_CTRL0_HSTX_SHIFT               7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_PLL0_GPCLK_SHIFT               8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_SET_GT_CLK_DSI_OHSYNC_IPI0_SHIFT              9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR                     0x0024
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_VG_IPI0_SHIFT                  0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_CTRL0_SHIFT                   1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_PHY0_SHIFT                    2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_PCLK_DSI_SCTRL0_SHIFT                  3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_SYS_CTRL0_SHIFT                4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_PHY0_CFG_SHIFT                     5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_CTRL_IPI0_SHIFT                6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_CTRL0_HSTX_SHIFT               7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_PLL0_GPCLK_SHIFT               8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_CLR_GT_CLK_DSI_OHSYNC_IPI0_SHIFT              9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ                    0x0028
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_VG_IPI0_SHIFT                 0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_VG_IPI0_MASK                  0x00000001
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_CTRL0_SHIFT                  1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_CTRL0_MASK                   0x00000002
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_PHY0_SHIFT                   2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_PHY0_MASK                    0x00000004
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_SCTRL0_SHIFT                 3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_PCLK_DSI_SCTRL0_MASK                  0x00000008
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL0_SHIFT               4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL0_MASK                0x00000010
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_PHY0_CFG_SHIFT                    5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_PHY0_CFG_MASK                     0x00000020
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI0_SHIFT               6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI0_MASK                0x00000040
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL0_HSTX_SHIFT              7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_CTRL0_HSTX_MASK               0x00000080
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_PLL0_GPCLK_SHIFT              8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_PLL0_GPCLK_MASK               0x00000100
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI0_SHIFT             9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI0_MASK              0x00000200
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET                     0x0030
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_VG_IPI1_SHIFT                  0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_CTRL1_SHIFT                   1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_PHY1_SHIFT                    2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_PCLK_DSI_SCTRL1_SHIFT                  3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_SYS_CTRL1_SHIFT                4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_PHY1_CFG_SHIFT                     5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_CTRL_IPI1_SHIFT                6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_CTRL1_HSTX_SHIFT               7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_PLL1_GPCLK_SHIFT               8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_SET_GT_CLK_DSI_OHSYNC_IPI1_SHIFT              9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR                     0x0034
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_VG_IPI1_SHIFT                  0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_CTRL1_SHIFT                   1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_PHY1_SHIFT                    2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_PCLK_DSI_SCTRL1_SHIFT                  3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_SYS_CTRL1_SHIFT                4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_PHY1_CFG_SHIFT                     5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_CTRL_IPI1_SHIFT                6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_CTRL1_HSTX_SHIFT               7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_PLL1_GPCLK_SHIFT               8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_CLR_GT_CLK_DSI_OHSYNC_IPI1_SHIFT              9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ                    0x0038
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_VG_IPI1_SHIFT                 0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_VG_IPI1_MASK                  0x00000001
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_CTRL1_SHIFT                  1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_CTRL1_MASK                   0x00000002
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_PHY1_SHIFT                   2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_PHY1_MASK                    0x00000004
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_SCTRL1_SHIFT                 3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_PCLK_DSI_SCTRL1_MASK                  0x00000008
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL1_SHIFT               4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_SYS_CTRL1_MASK                0x00000010
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_PHY1_CFG_SHIFT                    5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_PHY1_CFG_MASK                     0x00000020
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI1_SHIFT               6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL_IPI1_MASK                0x00000040
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL1_HSTX_SHIFT              7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_CTRL1_HSTX_MASK               0x00000080
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_PLL1_GPCLK_SHIFT              8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_PLL1_GPCLK_MASK               0x00000100
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI1_SHIFT             9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_READ_GT_CLK_DSI_OHSYNC_IPI1_MASK              0x00000200
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST                      0x0040
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_VG_IPI0_SHIFT                   0
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_VG_IPI0_MASK                    0x00000001
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_CTRL0_SHIFT                    1
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_CTRL0_MASK                     0x00000002
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_PHY0_SHIFT                     2
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_PHY0_MASK                      0x00000004
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_SCTRL0_SHIFT                   3
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_PCLK_DSI_SCTRL0_MASK                    0x00000008
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL0_SHIFT                 4
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL0_MASK                  0x00000010
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_PHY0_CFG_SHIFT                      5
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_PHY0_CFG_MASK                       0x00000020
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI0_SHIFT                 6
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI0_MASK                  0x00000040
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL0_HSTX_SHIFT                7
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_CTRL0_HSTX_MASK                 0x00000080
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_PLL0_GPCLK_SHIFT                8
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_PLL0_GPCLK_MASK                 0x00000100
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI0_SHIFT               9
#define DSI_TOP_SCTRL_DSI0_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI0_MASK                0x00000200
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST                      0x0044
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_VG_IPI1_SHIFT                   0
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_VG_IPI1_MASK                    0x00000001
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_CTRL1_SHIFT                    1
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_CTRL1_MASK                     0x00000002
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_PHY1_SHIFT                     2
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_PHY1_MASK                      0x00000004
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_SCTRL1_SHIFT                   3
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_PCLK_DSI_SCTRL1_MASK                    0x00000008
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL1_SHIFT                 4
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_SYS_CTRL1_MASK                  0x00000010
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_PHY1_CFG_SHIFT                      5
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_PHY1_CFG_MASK                       0x00000020
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI1_SHIFT                 6
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL_IPI1_MASK                  0x00000040
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL1_HSTX_SHIFT                7
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_CTRL1_HSTX_MASK                 0x00000080
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_PLL1_GPCLK_SHIFT                8
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_PLL1_GPCLK_MASK                 0x00000100
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI1_SHIFT               9
#define DSI_TOP_SCTRL_DSI1_CLKGATE_ST_ST_CLK_DSI_OHSYNC_IPI1_MASK                0x00000200
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS              0x0050
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL0_BYPASS_SHIFT 0
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL0_BYPASS_MASK  0x00000001
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY0_BYPASS_SHIFT  1
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY0_BYPASS_MASK   0x00000002
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL0_BYPASS_SHIFT 2
#define DSI_TOP_SCTRL_DSI0_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL0_BYPASS_MASK  0x00000004
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS              0x0054
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL1_BYPASS_SHIFT 0
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_SCTRL1_BYPASS_MASK  0x00000001
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY1_BYPASS_SHIFT  1
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_PHY1_BYPASS_MASK   0x00000002
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL1_BYPASS_SHIFT 2
#define DSI_TOP_SCTRL_DSI1_CLKRST_FLAG_BYPASS_CLKRST_FLAG_DSI_CTRL1_BYPASS_MASK  0x00000004
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK                 0x0060
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL0_GPCLK_SHIFT          0
#define DSI_TOP_SCTRL_DSI0_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL0_GPCLK_MASK           0x000000ff
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK                 0x0064
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL1_GPCLK_SHIFT          0
#define DSI_TOP_SCTRL_DSI1_DIV_RATIO_GPCLK_DIV_CLK_DSI_PLL1_GPCLK_MASK           0x000000ff
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG                 0x0068
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG_DIV_CLK_DSI_SYS_CFG_SHIFT             0
#define DSI_TOP_SCTRL_DSI_DIV_RATIO_SYSCFG_DIV_CLK_DSI_SYS_CFG_MASK              0x0000003f
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS                  0x006c
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS_DIV_DONE_CLK_DSI_SYS_CFG_SHIFT         0
#define DSI_TOP_SCTRL_DSI_DIV_DONE_STATUS_DIV_DONE_CLK_DSI_SYS_CFG_MASK          0x00000001
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL                  0x0070
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_IPI_CLK_BYPASS_SHIFT      0
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_IPI_CLK_BYPASS_MASK       0x00000001
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_SYS_CLK_BYPASS_SHIFT      1
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_SYS_CLK_BYPASS_MASK       0x00000002
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_HSTX_CLK_BYPASS_SHIFT     2
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_GT_AUTO_DSI0_HSTX_CLK_BYPASS_MASK      0x00000004
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_CFG_FORCE_DSI0_SYS_CLK_ENABLE_SHIFT    3
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_CTRL_CFG_FORCE_DSI0_SYS_CLK_ENABLE_MASK     0x00000008
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL                  0x0074
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_IPI_CLK_BYPASS_SHIFT      0
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_IPI_CLK_BYPASS_MASK       0x00000001
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_SYS_CLK_BYPASS_SHIFT      1
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_SYS_CLK_BYPASS_MASK       0x00000002
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_HSTX_CLK_BYPASS_SHIFT     2
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_GT_AUTO_DSI1_HSTX_CLK_BYPASS_MASK      0x00000004
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_CFG_FORCE_DSI1_SYS_CLK_ENABLE_SHIFT    3
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_CTRL_CFG_FORCE_DSI1_SYS_CLK_ENABLE_MASK     0x00000008
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST                    0x0078
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_IPI_CLK_SHIFT               0
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_IPI_CLK_MASK                0x00000001
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_SYS_CLK_SHIFT               1
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_SYS_CLK_MASK                0x00000002
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_HSTX_CLK_SHIFT              2
#define DSI_TOP_SCTRL_DSI0_AUTO_GATE_ST_ST_AUTO_DSI0_HSTX_CLK_MASK               0x00000004
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST                    0x007c
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_IPI_CLK_SHIFT               0
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_IPI_CLK_MASK                0x00000001
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_SYS_CLK_SHIFT               1
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_SYS_CLK_MASK                0x00000002
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_HSTX_CLK_SHIFT              2
#define DSI_TOP_SCTRL_DSI1_AUTO_GATE_ST_ST_AUTO_DSI1_HSTX_CLK_MASK               0x00000004
#define DSI_TOP_SCTRL_DSI_MEM_CTRL0                        0x0080
#define DSI_TOP_SCTRL_DSI_MEM_CTRL1                        0x0084
#define DSI_TOP_SCTRL_DSI_MEM_CTRL2                        0x0088
#define DSI_TOP_SCTRL_TESTPIN_SEL                          0x0100
#define DSI_TOP_SCTRL_TESTPIN_SEL_CFG_DSI_TESTPIN_SEL_SHIFT                      0
#define DSI_TOP_SCTRL_TESTPIN_SEL_CFG_DSI_TESTPIN_SEL_MASK                       0x00000001
#define DSI_TOP_SCTRL_IPTEST_SEL                           0x0104
#define DSI_TOP_SCTRL_IPTEST_SEL_CFG_DSI_IPTEST_SEL_SHIFT                        0
#define DSI_TOP_SCTRL_IPTEST_SEL_CFG_DSI_IPTEST_SEL_MASK                         0x00000001
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_0                  0x1000
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_0_CFG_DSI_WRAP0_NSFW_CLEAR_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1                  0x1004
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_FAIL_PMID_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_FAIL_PMID_MASK          0x000000ff
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_PERROR_SHIFT            8
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_1_DSI_WRAP0_NSFW_PERROR_MASK             0x00000100
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP0_2                  0x1008
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_0                  0x1010
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_0_CFG_DSI_WRAP1_NSFW_CLEAR_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1                  0x1014
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_FAIL_PMID_SHIFT         0
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_FAIL_PMID_MASK          0x000000ff
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_PERROR_SHIFT            8
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_1_DSI_WRAP1_NSFW_PERROR_MASK             0x00000100
#define DSI_TOP_SCTRL_NS_FIREWALL_WRAP1_2                  0x1018
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_0                    0x1020
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_0_CFG_DSI_TOP_NSFW_CLEAR_SHIFT             0
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1                    0x1024
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_FAIL_PMID_SHIFT             0
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_FAIL_PMID_MASK              0x000000ff
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_PERROR_SHIFT                8
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_1_DSI_TOP_NSFW_PERROR_MASK                 0x00000100
#define DSI_TOP_SCTRL_NS_FIREWALL_TOP_2                    0x1028
#define DSI_TOP_SCTRL_VERSION_TAIL                         0x1ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1;
        unsigned int ip_prst_dsi0_ctrl_n    :  1;
        unsigned int ip_prst_phy0_n         :  1;
        unsigned int ip_rst_phy0_n          :  1;
        unsigned int ip_rst_phy0_shutdown_n :  1;
        unsigned int ip_rst_dsi0_vg_n       :  1;
        unsigned int ip_rst_dsi0_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi0_sreset_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1;
        unsigned int ip_prst_dsi0_ctrl_n    :  1;
        unsigned int ip_prst_phy0_n         :  1;
        unsigned int ip_rst_phy0_n          :  1;
        unsigned int ip_rst_phy0_shutdown_n :  1;
        unsigned int ip_rst_dsi0_vg_n       :  1;
        unsigned int ip_rst_dsi0_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi0_sreset_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi0_sctrl_n   :  1;
        unsigned int ip_prst_dsi0_ctrl_n    :  1;
        unsigned int ip_prst_phy0_n         :  1;
        unsigned int ip_rst_phy0_n          :  1;
        unsigned int ip_rst_phy0_shutdown_n :  1;
        unsigned int ip_rst_dsi0_vg_n       :  1;
        unsigned int ip_rst_dsi0_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi0_sreset_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1;
        unsigned int ip_prst_dsi1_ctrl_n    :  1;
        unsigned int ip_prst_phy1_n         :  1;
        unsigned int ip_rst_phy1_n          :  1;
        unsigned int ip_rst_phy1_shutdown_n :  1;
        unsigned int ip_rst_dsi1_vg_n       :  1;
        unsigned int ip_rst_dsi1_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi1_sreset_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1;
        unsigned int ip_prst_dsi1_ctrl_n    :  1;
        unsigned int ip_prst_phy1_n         :  1;
        unsigned int ip_rst_phy1_n          :  1;
        unsigned int ip_rst_phy1_shutdown_n :  1;
        unsigned int ip_rst_dsi1_vg_n       :  1;
        unsigned int ip_rst_dsi1_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi1_sreset_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_prst_dsi1_sctrl_n   :  1;
        unsigned int ip_prst_dsi1_ctrl_n    :  1;
        unsigned int ip_prst_phy1_n         :  1;
        unsigned int ip_rst_phy1_n          :  1;
        unsigned int ip_rst_phy1_shutdown_n :  1;
        unsigned int ip_rst_dsi1_vg_n       :  1;
        unsigned int ip_rst_dsi1_ohsync_n   :  1;
        unsigned int reserved_0             : 25;
    } reg;
} dsi_top_sctrl_dsi1_sreset_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1;
        unsigned int gt_pclk_dsi_ctrl0      :  1;
        unsigned int gt_pclk_dsi_phy0       :  1;
        unsigned int gt_pclk_dsi_sctrl0     :  1;
        unsigned int gt_clk_dsi_sys_ctrl0   :  1;
        unsigned int gt_clk_phy0_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1;
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1;
        unsigned int gt_clk_dsi_pll0_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi0_clkgate_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1;
        unsigned int gt_pclk_dsi_ctrl0      :  1;
        unsigned int gt_pclk_dsi_phy0       :  1;
        unsigned int gt_pclk_dsi_sctrl0     :  1;
        unsigned int gt_clk_dsi_sys_ctrl0   :  1;
        unsigned int gt_clk_phy0_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1;
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1;
        unsigned int gt_clk_dsi_pll0_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi0_clkgate_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi0     :  1;
        unsigned int gt_pclk_dsi_ctrl0      :  1;
        unsigned int gt_pclk_dsi_phy0       :  1;
        unsigned int gt_pclk_dsi_sctrl0     :  1;
        unsigned int gt_clk_dsi_sys_ctrl0   :  1;
        unsigned int gt_clk_phy0_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi0   :  1;
        unsigned int gt_clk_dsi_ctrl0_hstx  :  1;
        unsigned int gt_clk_dsi_pll0_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi0 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi0_clkgate_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1;
        unsigned int gt_pclk_dsi_ctrl1      :  1;
        unsigned int gt_pclk_dsi_phy1       :  1;
        unsigned int gt_pclk_dsi_sctrl1     :  1;
        unsigned int gt_clk_dsi_sys_ctrl1   :  1;
        unsigned int gt_clk_phy1_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1;
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1;
        unsigned int gt_clk_dsi_pll1_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi1_clkgate_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1;
        unsigned int gt_pclk_dsi_ctrl1      :  1;
        unsigned int gt_pclk_dsi_phy1       :  1;
        unsigned int gt_pclk_dsi_sctrl1     :  1;
        unsigned int gt_clk_dsi_sys_ctrl1   :  1;
        unsigned int gt_clk_phy1_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1;
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1;
        unsigned int gt_clk_dsi_pll1_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi1_clkgate_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_dsi_vg_ipi1     :  1;
        unsigned int gt_pclk_dsi_ctrl1      :  1;
        unsigned int gt_pclk_dsi_phy1       :  1;
        unsigned int gt_pclk_dsi_sctrl1     :  1;
        unsigned int gt_clk_dsi_sys_ctrl1   :  1;
        unsigned int gt_clk_phy1_cfg        :  1;
        unsigned int gt_clk_dsi_ctrl_ipi1   :  1;
        unsigned int gt_clk_dsi_ctrl1_hstx  :  1;
        unsigned int gt_clk_dsi_pll1_gpclk  :  1;
        unsigned int gt_clk_dsi_ohsync_ipi1 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi1_clkgate_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dsi_vg_ipi0     :  1;
        unsigned int st_pclk_dsi_ctrl0      :  1;
        unsigned int st_pclk_dsi_phy0       :  1;
        unsigned int st_pclk_dsi_sctrl0     :  1;
        unsigned int st_clk_dsi_sys_ctrl0   :  1;
        unsigned int st_clk_phy0_cfg        :  1;
        unsigned int st_clk_dsi_ctrl_ipi0   :  1;
        unsigned int st_clk_dsi_ctrl0_hstx  :  1;
        unsigned int st_clk_dsi_pll0_gpclk  :  1;
        unsigned int st_clk_dsi_ohsync_ipi0 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi0_clkgate_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_dsi_vg_ipi1     :  1;
        unsigned int st_pclk_dsi_ctrl1      :  1;
        unsigned int st_pclk_dsi_phy1       :  1;
        unsigned int st_pclk_dsi_sctrl1     :  1;
        unsigned int st_clk_dsi_sys_ctrl1   :  1;
        unsigned int st_clk_phy1_cfg        :  1;
        unsigned int st_clk_dsi_ctrl_ipi1   :  1;
        unsigned int st_clk_dsi_ctrl1_hstx  :  1;
        unsigned int st_clk_dsi_pll1_gpclk  :  1;
        unsigned int st_clk_dsi_ohsync_ipi1 :  1;
        unsigned int reserved_0             : 22;
    } reg;
} dsi_top_sctrl_dsi1_clkgate_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_dsi_sctrl0_bypass :  1;
        unsigned int clkrst_flag_dsi_phy0_bypass   :  1;
        unsigned int clkrst_flag_dsi_ctrl0_bypass  :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} dsi_top_sctrl_dsi0_clkrst_flag_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_dsi_sctrl1_bypass :  1;
        unsigned int clkrst_flag_dsi_phy1_bypass   :  1;
        unsigned int clkrst_flag_dsi_ctrl1_bypass  :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} dsi_top_sctrl_dsi1_clkrst_flag_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll0_gpclk :  8;
        unsigned int reserved_0             :  8;
        unsigned int _bm_                   : 16;
    } reg;
} dsi_top_sctrl_dsi0_div_ratio_gpclk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_pll1_gpclk :  8;
        unsigned int reserved_0             :  8;
        unsigned int _bm_                   : 16;
    } reg;
} dsi_top_sctrl_dsi1_div_ratio_gpclk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_dsi_sys_cfg :  6;
        unsigned int reserved_0          : 10;
        unsigned int _bm_                : 16;
    } reg;
} dsi_top_sctrl_dsi_div_ratio_syscfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_dsi_sys_cfg :  1;
        unsigned int reserved_0               : 31;
    } reg;
} dsi_top_sctrl_dsi_div_done_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_dsi0_ipi_clk_bypass   :  1;
        unsigned int gt_auto_dsi0_sys_clk_bypass   :  1;
        unsigned int gt_auto_dsi0_hstx_clk_bypass  :  1;
        unsigned int cfg_force_dsi0_sys_clk_enable :  1;
        unsigned int reserved_0                    : 28;
    } reg;
} dsi_top_sctrl_dsi0_auto_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_auto_dsi1_ipi_clk_bypass   :  1;
        unsigned int gt_auto_dsi1_sys_clk_bypass   :  1;
        unsigned int gt_auto_dsi1_hstx_clk_bypass  :  1;
        unsigned int cfg_force_dsi1_sys_clk_enable :  1;
        unsigned int reserved_0                    : 28;
    } reg;
} dsi_top_sctrl_dsi1_auto_gate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_auto_dsi0_ipi_clk  :  1;
        unsigned int st_auto_dsi0_sys_clk  :  1;
        unsigned int st_auto_dsi0_hstx_clk :  1;
        unsigned int reserved_0            : 29;
    } reg;
} dsi_top_sctrl_dsi0_auto_gate_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_auto_dsi1_ipi_clk  :  1;
        unsigned int st_auto_dsi1_sys_clk  :  1;
        unsigned int st_auto_dsi1_hstx_clk :  1;
        unsigned int reserved_0            : 29;
    } reg;
} dsi_top_sctrl_dsi1_auto_gate_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus0 : 32;
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus1 : 32;
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_mem_ctrl_bus2 : 32;
    } reg;
} dsi_top_sctrl_dsi_mem_ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_testpin_sel :  1;
        unsigned int reserved_0          : 31;
    } reg;
} dsi_top_sctrl_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_iptest_sel :  1;
        unsigned int reserved_0         : 31;
    } reg;
} dsi_top_sctrl_iptest_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_wrap0_nsfw_clear :  1;
        unsigned int reserved_0               : 31;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap0_nsfw_fail_pmid :  8;
        unsigned int dsi_wrap0_nsfw_perror    :  1;
        unsigned int reserved_0               : 23;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap0_nsfw_fail_paddr : 32;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_wrap1_nsfw_clear :  1;
        unsigned int reserved_0               : 31;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap1_nsfw_fail_pmid :  8;
        unsigned int dsi_wrap1_nsfw_perror    :  1;
        unsigned int reserved_0               : 23;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_wrap1_nsfw_fail_paddr : 32;
    } reg;
} dsi_top_sctrl_ns_firewall_wrap1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_dsi_top_nsfw_clear :  1;
        unsigned int reserved_0             : 31;
    } reg;
} dsi_top_sctrl_ns_firewall_top_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_top_nsfw_fail_pmid :  8;
        unsigned int dsi_top_nsfw_perror    :  1;
        unsigned int reserved_0             : 23;
    } reg;
} dsi_top_sctrl_ns_firewall_top_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_top_nsfw_fail_paddr : 32;
    } reg;
} dsi_top_sctrl_ns_firewall_top_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi_subsys_top_sctrl_rsv_reg : 32;
    } reg;
} dsi_top_sctrl_version_tail_t;

#endif
