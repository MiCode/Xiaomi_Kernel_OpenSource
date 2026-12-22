/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for media2_subchip_crg
 *
 */

#ifndef __MEDIA2_SUBCHIP_CRG_REGIF_H__
#define __MEDIA2_SUBCHIP_CRG_REGIF_H__

#define M2SC_CLKGT0_SET                     0x1000
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC5_SHIFT                        0
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC4_SHIFT                        1
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC3_SHIFT                        2
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC2_SHIFT                        3
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC1_SHIFT                        4
#define M2SC_CLKGT0_SET_GT_CLK_MEDIA2_GPC0_SHIFT                        5
#define M2SC_CLKGT0_SET_GT_PCLK_CFGBUS_MEDIA2_CRG_SHIFT                 6
#define M2SC_CLKGT0_SET_GT_PCLK_CRG_MEDIA2_SHIFT                        7
#define M2SC_CLKGT0_CLR                     0x1004
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC5_SHIFT                        0
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC4_SHIFT                        1
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC3_SHIFT                        2
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC2_SHIFT                        3
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC1_SHIFT                        4
#define M2SC_CLKGT0_CLR_GT_CLK_MEDIA2_GPC0_SHIFT                        5
#define M2SC_CLKGT0_CLR_GT_PCLK_CFGBUS_MEDIA2_CRG_SHIFT                 6
#define M2SC_CLKGT0_CLR_GT_PCLK_CRG_MEDIA2_SHIFT                        7
#define M2SC_CLKGT0_READ                    0x1008
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC5_SHIFT                       0
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC5_MASK                        0x00000001
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC4_SHIFT                       1
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC4_MASK                        0x00000002
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC3_SHIFT                       2
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC3_MASK                        0x00000004
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC2_SHIFT                       3
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC2_MASK                        0x00000008
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC1_SHIFT                       4
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC1_MASK                        0x00000010
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC0_SHIFT                       5
#define M2SC_CLKGT0_READ_GT_CLK_MEDIA2_GPC0_MASK                        0x00000020
#define M2SC_CLKGT0_READ_GT_PCLK_CFGBUS_MEDIA2_CRG_SHIFT                6
#define M2SC_CLKGT0_READ_GT_PCLK_CFGBUS_MEDIA2_CRG_MASK                 0x00000040
#define M2SC_CLKGT0_READ_GT_PCLK_CRG_MEDIA2_SHIFT                       7
#define M2SC_CLKGT0_READ_GT_PCLK_CRG_MEDIA2_MASK                        0x00000080
#define M2SC_CLKST0                         0x100c
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC5_SHIFT                            0
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC5_MASK                             0x00000001
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC4_SHIFT                            1
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC4_MASK                             0x00000002
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC3_SHIFT                            2
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC3_MASK                             0x00000004
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC2_SHIFT                            3
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC2_MASK                             0x00000008
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC1_SHIFT                            4
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC1_MASK                             0x00000010
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC0_SHIFT                            5
#define M2SC_CLKST0_ST_CLK_MEDIA2_GPC0_MASK                             0x00000020
#define M2SC_CLKST0_ST_PCLK_CFGBUS_MEDIA2_CRG_SHIFT                     6
#define M2SC_CLKST0_ST_PCLK_CFGBUS_MEDIA2_CRG_MASK                      0x00000040
#define M2SC_CLKST0_ST_PCLK_CRG_MEDIA2_SHIFT                            7
#define M2SC_CLKST0_ST_PCLK_CRG_MEDIA2_MASK                             0x00000080
#define M2SC_RST0_SET                       0x1040
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC5_N_SHIFT                        0
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC4_N_SHIFT                        1
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC3_N_SHIFT                        2
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC2_N_SHIFT                        3
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC1_N_SHIFT                        4
#define M2SC_RST0_SET_IP_RST_MEDIA2_GPC0_N_SHIFT                        5
#define M2SC_RST0_CLR                       0x1044
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC5_N_SHIFT                        0
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC4_N_SHIFT                        1
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC3_N_SHIFT                        2
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC2_N_SHIFT                        3
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC1_N_SHIFT                        4
#define M2SC_RST0_CLR_IP_RST_MEDIA2_GPC0_N_SHIFT                        5
#define M2SC_RST0_READ                      0x1048
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC5_N_SHIFT                       0
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC5_N_MASK                        0x00000001
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC4_N_SHIFT                       1
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC4_N_MASK                        0x00000002
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC3_N_SHIFT                       2
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC3_N_MASK                        0x00000004
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC2_N_SHIFT                       3
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC2_N_MASK                        0x00000008
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC1_N_SHIFT                       4
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC1_N_MASK                        0x00000010
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC0_N_SHIFT                       5
#define M2SC_RST0_READ_IP_RST_MEDIA2_GPC0_N_MASK                        0x00000020
#define M2SC_CLKDIV0                        0x1080
#define M2SC_CLKDIV0_DIV_CLK_MEDIA2_GPC_SHIFT                           0
#define M2SC_CLKDIV0_DIV_CLK_MEDIA2_GPC_MASK                            0x0000003f
#define M2SC_CLKDIV0_SC_GT_CLK_MEDIA2_GPC_SHIFT                         6
#define M2SC_CLKDIV0_SC_GT_CLK_MEDIA2_GPC_MASK                          0x00000040
#define M2SC_CLKDIV0_SC_GT_CLK_GPLL_MEDIA2_SHIFT                        7
#define M2SC_CLKDIV0_SC_GT_CLK_GPLL_MEDIA2_MASK                         0x00000080
#define M2SC_CLKDIV0_SC_GT_CLK_PLL3_MEDIA2_SHIFT                        8
#define M2SC_CLKDIV0_SC_GT_CLK_PLL3_MEDIA2_MASK                         0x00000100
#define M2SC_CLKDIV0_SC_GT_CLK_PLL2_MEDIA2_SHIFT                        9
#define M2SC_CLKDIV0_SC_GT_CLK_PLL2_MEDIA2_MASK                         0x00000200
#define M2SC_CLKDIV0_SC_GT_CLK_PLL1_MEDIA2_SHIFT                        10
#define M2SC_CLKDIV0_SC_GT_CLK_PLL1_MEDIA2_MASK                         0x00000400
#define M2SC_CLKDIV0_SC_GT_CLK_PLL0_MEDIA2_SHIFT                        11
#define M2SC_CLKDIV0_SC_GT_CLK_PLL0_MEDIA2_MASK                         0x00000800
#define M2SC_CLKST1                         0x1090
#define M2SC_CLKST1_DIV_DONE_CLK_MEDIA2_GPC_SHIFT                       0
#define M2SC_CLKST1_DIV_DONE_CLK_MEDIA2_GPC_MASK                        0x00000001
#define M2SC_CLKRST_BYPASS                  0x1094
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_MEDIA2_CRG_BYPASS_SHIFT          0
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_MEDIA2_CRG_BYPASS_MASK           0x00000001
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_MEDIA2_CRTL_BYPASS_SHIFT         1
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_MEDIA2_CRTL_BYPASS_MASK          0x00000002
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_DJTAG_ISP_BYPASS_SHIFT           2
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_DJTAG_ISP_BYPASS_MASK            0x00000004
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_DJTAG_MEDIA2_BYPASS_SHIFT        3
#define M2SC_CLKRST_BYPASS_CLKRST_FLAG_DJTAG_MEDIA2_BYPASS_MASK         0x00000008
#define M2SC_MEDIA2_SUBCHIP_CRG_VERSION     0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_media2_gpc5        :  1;
        unsigned int gt_clk_media2_gpc4        :  1;
        unsigned int gt_clk_media2_gpc3        :  1;
        unsigned int gt_clk_media2_gpc2        :  1;
        unsigned int gt_clk_media2_gpc1        :  1;
        unsigned int gt_clk_media2_gpc0        :  1;
        unsigned int gt_pclk_cfgbus_media2_crg :  1;
        unsigned int gt_pclk_crg_media2        :  1;
        unsigned int reserved_0                : 24;
    } reg;
} m2sc_clkgt0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_media2_gpc5        :  1;
        unsigned int gt_clk_media2_gpc4        :  1;
        unsigned int gt_clk_media2_gpc3        :  1;
        unsigned int gt_clk_media2_gpc2        :  1;
        unsigned int gt_clk_media2_gpc1        :  1;
        unsigned int gt_clk_media2_gpc0        :  1;
        unsigned int gt_pclk_cfgbus_media2_crg :  1;
        unsigned int gt_pclk_crg_media2        :  1;
        unsigned int reserved_0                : 24;
    } reg;
} m2sc_clkgt0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gt_clk_media2_gpc5        :  1;
        unsigned int gt_clk_media2_gpc4        :  1;
        unsigned int gt_clk_media2_gpc3        :  1;
        unsigned int gt_clk_media2_gpc2        :  1;
        unsigned int gt_clk_media2_gpc1        :  1;
        unsigned int gt_clk_media2_gpc0        :  1;
        unsigned int gt_pclk_cfgbus_media2_crg :  1;
        unsigned int gt_pclk_crg_media2        :  1;
        unsigned int reserved_0                : 24;
    } reg;
} m2sc_clkgt0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_clk_media2_gpc5        :  1;
        unsigned int st_clk_media2_gpc4        :  1;
        unsigned int st_clk_media2_gpc3        :  1;
        unsigned int st_clk_media2_gpc2        :  1;
        unsigned int st_clk_media2_gpc1        :  1;
        unsigned int st_clk_media2_gpc0        :  1;
        unsigned int st_pclk_cfgbus_media2_crg :  1;
        unsigned int st_pclk_crg_media2        :  1;
        unsigned int reserved_0                : 24;
    } reg;
} m2sc_clkst0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_media2_gpc5_n :  1;
        unsigned int ip_rst_media2_gpc4_n :  1;
        unsigned int ip_rst_media2_gpc3_n :  1;
        unsigned int ip_rst_media2_gpc2_n :  1;
        unsigned int ip_rst_media2_gpc1_n :  1;
        unsigned int ip_rst_media2_gpc0_n :  1;
        unsigned int reserved_0           : 26;
    } reg;
} m2sc_rst0_set_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_media2_gpc5_n :  1;
        unsigned int ip_rst_media2_gpc4_n :  1;
        unsigned int ip_rst_media2_gpc3_n :  1;
        unsigned int ip_rst_media2_gpc2_n :  1;
        unsigned int ip_rst_media2_gpc1_n :  1;
        unsigned int ip_rst_media2_gpc0_n :  1;
        unsigned int reserved_0           : 26;
    } reg;
} m2sc_rst0_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_rst_media2_gpc5_n :  1;
        unsigned int ip_rst_media2_gpc4_n :  1;
        unsigned int ip_rst_media2_gpc3_n :  1;
        unsigned int ip_rst_media2_gpc2_n :  1;
        unsigned int ip_rst_media2_gpc1_n :  1;
        unsigned int ip_rst_media2_gpc0_n :  1;
        unsigned int reserved_0           : 26;
    } reg;
} m2sc_rst0_read_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_clk_media2_gpc    :  6;
        unsigned int sc_gt_clk_media2_gpc  :  1;
        unsigned int sc_gt_clk_gpll_media2 :  1;
        unsigned int sc_gt_clk_pll3_media2 :  1;
        unsigned int sc_gt_clk_pll2_media2 :  1;
        unsigned int sc_gt_clk_pll1_media2 :  1;
        unsigned int sc_gt_clk_pll0_media2 :  1;
        unsigned int reserved_0            :  4;
        unsigned int _bm_                  : 16;
    } reg;
} m2sc_clkdiv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int div_done_clk_media2_gpc :  1;
        unsigned int reserved_0              : 31;
    } reg;
} m2sc_clkst1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_media2_crg_bypass   :  1;
        unsigned int clkrst_flag_media2_crtl_bypass  :  1;
        unsigned int clkrst_flag_djtag_isp_bypass    :  1;
        unsigned int clkrst_flag_djtag_media2_bypass :  1;
        unsigned int reserved_0                      : 12;
        unsigned int _bm_                            : 16;
    } reg;
} m2sc_clkrst_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int media2_subchip_crg_version : 32;
    } reg;
} m2sc_media2_subchip_crg_version_t;

#endif
