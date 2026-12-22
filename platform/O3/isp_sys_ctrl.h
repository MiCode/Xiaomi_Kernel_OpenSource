/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for isp_sys_ctrl
 *
 */

#ifndef __ISP_SYS_CTRL_REGIF_H__
#define __ISP_SYS_CTRL_REGIF_H__

#define ISP_SYS_CTRL_VERSION                                0x0000
#define ISP_SYS_CTRL_SYS_FUNC_CTRL                          0x0004
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_TEST_SEL_SHIFT                                        0
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_TEST_SEL_MASK                                         0x00000007
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_A2X_PUSH_BYPASS_SHIFT                             8
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_A2X_PUSH_BYPASS_MASK                              0x00000100
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_IDLE_ENABLE_SHIFT                                 16
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_IDLE_ENABLE_MASK                                  0x00010000
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_KEY_CLK_DETECTION_VALID_SHIFT                     20
#define ISP_SYS_CTRL_SYS_FUNC_CTRL_ISP_KEY_CLK_DETECTION_ENABLE_PULSE_SHIFT              24
#define ISP_SYS_CTRL_LP_SYNC_CKG_CTRL                       0x0008
#define ISP_SYS_CTRL_LP_SYNC_CKG_CTRL_ISP_TOP_CKG_BYPASS_SHIFT                           0
#define ISP_SYS_CTRL_LP_SYNC_CKG_CTRL_ISP_TOP_CKG_BYPASS_MASK                            0x00000001
#define ISP_SYS_CTRL_LP_SYNC_CKG_CTRL_PERF_GATE_BYPASS_SHIFT                             1
#define ISP_SYS_CTRL_LP_SYNC_CKG_CTRL_PERF_GATE_BYPASS_MASK                              0x00000002
#define ISP_SYS_CTRL_PARTID                                 0x000c
#define ISP_SYS_CTRL_PARTID_ISP_PARTID_DDR_SHIFT                                         0
#define ISP_SYS_CTRL_PARTID_ISP_PARTID_DDR_MASK                                          0x0000001f
#define ISP_SYS_CTRL_PARTID_ISP_PARTID_SLC_SHIFT                                         8
#define ISP_SYS_CTRL_PARTID_ISP_PARTID_SLC_MASK                                          0x00001f00
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL0                0x0010
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL1                0x0014
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL2                0x0018
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL3                0x001c
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL4                0x0020
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL5                0x0024
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL6                0x0028
#define ISP_SYS_CTRL_SOFTWARE_DEBUG_CONTROL7                0x002c
#define ISP_SYS_CTRL_ISP_URG_LVL_RO                         0x0030
#define ISP_SYS_CTRL_ISP_URG_LVL_RO_ISP_URG_LVL_SHIFT                                    0
#define ISP_SYS_CTRL_ISP_URG_LVL_RO_ISP_URG_LVL_MASK                                     0x0000007f
#define ISP_SYS_CTRL_M_SOFT_RES                             0x0034
#define ISP_SYS_CTRL_DMA_DEBUG_CHANN_SEL                    0x0038
#define ISP_SYS_CTRL_DMA_DEBUG_CHANN_SEL_DEBUG_CH_NUM_I_SHIFT                            0
#define ISP_SYS_CTRL_DMA_DEBUG_CHANN_SEL_DEBUG_CH_NUM_I_MASK                             0x0000000f
#define ISP_SYS_CTRL_DMA_STATUS                             0x003c
#define ISP_SYS_CTRL_DMA_STATUS_DMAC_BUSY_SHIFT                                          0
#define ISP_SYS_CTRL_DMA_STATUS_DMAC_BUSY_MASK                                           0x00000001
#define ISP_SYS_CTRL_DMA_STATUS_SLVIF_BUSY_SHIFT                                         1
#define ISP_SYS_CTRL_DMA_STATUS_SLVIF_BUSY_MASK                                          0x00000002
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_B_CH_IDLE_SHIFT                                     2
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_B_CH_IDLE_MASK                                      0x00000004
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_R_CH_IDLE_SHIFT                                     3
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_R_CH_IDLE_MASK                                      0x00000008
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_RCH_OCLK_LP_REQ_SHIFT                               4
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_RCH_OCLK_LP_REQ_MASK                                0x00000010
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_RCH_LP_REQ_SHIFT                                    5
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_RCH_LP_REQ_MASK                                     0x00000020
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_BCH_OCLK_LP_REQ_SHIFT                               6
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_BCH_OCLK_LP_REQ_MASK                                0x00000040
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_BCH_LP_REQ_SHIFT                                    7
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_BCH_LP_REQ_MASK                                     0x00000080
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_WCH_OCLK_LP_REQ_SHIFT                               8
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_WCH_OCLK_LP_REQ_MASK                                0x00000100
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_WCH_LP_REQ_SHIFT                                    9
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_WCH_LP_REQ_MASK                                     0x00000200
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_AWCH_OCLK_LP_REQ_SHIFT                              10
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_AWCH_OCLK_LP_REQ_MASK                               0x00000400
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_AWCH_LP_REQ_SHIFT                                   11
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_AWCH_LP_REQ_MASK                                    0x00000800
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_ARCH_OCLK_LP_REQ_SHIFT                              12
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_ARCH_OCLK_LP_REQ_MASK                               0x00001000
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_ARCH_LP_REQ_SHIFT                                   13
#define ISP_SYS_CTRL_DMA_STATUS_MXIF_ARCH_LP_REQ_MASK                                    0x00002000
#define ISP_SYS_CTRL_DMA_STATUS_SBIU_LP_REQ_SHIFT                                        14
#define ISP_SYS_CTRL_DMA_STATUS_SBIU_LP_REQ_MASK                                         0x00004000
#define ISP_SYS_CTRL_DMA_STATUS_CH_LP_REQ_SHIFT                                          15
#define ISP_SYS_CTRL_DMA_STATUS_CH_LP_REQ_MASK                                           0x1fff8000
#define ISP_SYS_CTRL_DMA_STATUS_DMAC_LP_REQ_SHIFT                                        29
#define ISP_SYS_CTRL_DMA_STATUS_DMAC_LP_REQ_MASK                                         0x20000000
#define ISP_SYS_CTRL_DMA_CHANN_GRNT_STATUS                  0x0040
#define ISP_SYS_CTRL_DMA_CHANN_GRNT_STATUS_DEBUG_GRANT_INDEX_AW_CH_M1_SHIFT              0
#define ISP_SYS_CTRL_DMA_CHANN_GRNT_STATUS_DEBUG_GRANT_INDEX_AW_CH_M1_MASK               0x0000003f
#define ISP_SYS_CTRL_DMA_CHANN_GRNT_STATUS_DEBUG_GRANT_INDEX_AR_CH_M1_SHIFT              8
#define ISP_SYS_CTRL_DMA_CHANN_GRNT_STATUS_DEBUG_GRANT_INDEX_AR_CH_M1_MASK               0x00003f00
#define ISP_SYS_CTRL_DMA_WR_ARB_REQ_STATUS                  0x0044
#define ISP_SYS_CTRL_DMA_WR_ARB_REQ_STATUS_DEBUG_CH_WR_ARB_REQ_M1_SHIFT                  0
#define ISP_SYS_CTRL_DMA_WR_ARB_REQ_STATUS_DEBUG_CH_WR_ARB_REQ_M1_MASK                   0x00003fff
#define ISP_SYS_CTRL_DMA_RD_ARB_REQ_STATUS                  0x0048
#define ISP_SYS_CTRL_DMA_RD_ARB_REQ_STATUS_DEBUG_CH_RD_ARB_REQ_M1_SHIFT                  0
#define ISP_SYS_CTRL_DMA_RD_ARB_REQ_STATUS_DEBUG_CH_RD_ARB_REQ_M1_MASK                   0x00003fff
#define ISP_SYS_CTRL_DMA_LLI_ARB_REQ_STATUS                 0x004c
#define ISP_SYS_CTRL_DMA_LLI_ARB_REQ_STATUS_DEBUG_CH_LLI_RD_REQ_M1_SHIFT                 0
#define ISP_SYS_CTRL_DMA_LLI_ARB_REQ_STATUS_DEBUG_CH_LLI_RD_REQ_M1_MASK                  0x00003fff
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS               0x0050
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_EN_SHIFT                          0
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_EN_MASK                           0x00003fff
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SUSPENDED_SHIFT                   14
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SUSPENDED_MASK                    0x00004000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_ABORTED_SHIFT                     15
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_ABORTED_MASK                      0x00008000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SHADOWREG_OR_LLI_INVALID_ERR_SHIFT 16
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SHADOWREG_OR_LLI_INVALID_ERR_MASK  0x00010000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_IS_IN_STR_SHIFT               17
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_IS_IN_STR_MASK                0x00020000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_IS_IN_STR_SHIFT               18
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_IS_IN_STR_MASK                0x00040000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_TRANS_REQ_SHIFT               19
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_TRANS_REQ_MASK                0x00080000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_TRANS_REQ_SHIFT               20
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_TRANS_REQ_MASK                0x00100000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DMA_TFR_DONE_SHIFT                21
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DMA_TFR_DONE_MASK                 0x00200000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_TRANS_DONE_SHIFT              22
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_TRANS_DONE_MASK               0x00400000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_TRANS_DONE_SHIFT              23
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_TRANS_DONE_MASK               0x00800000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_BLK_TFR_DONE_SHIFT                24
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_BLK_TFR_DONE_MASK                 0x01000000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_BLK_TFR_DONE_SHIFT            25
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_DST_BLK_TFR_DONE_MASK             0x02000000
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_BLK_TFR_DONE_SHIFT            26
#define ISP_SYS_CTRL_DMA_DEBUG_CHANNEL_STATUS_DEBUG_CH_SRC_BLK_TFR_DONE_MASK             0x04000000
#define ISP_SYS_CTRL_PERF_STATUS                            0x0054
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_17_SHIFT                     0
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_17_MASK                      0x00000001
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_18_SHIFT                     1
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_18_MASK                      0x00000002
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_19_SHIFT                     2
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_19_MASK                      0x00000004
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_20_SHIFT                     3
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_20_MASK                      0x00000008
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_21_SHIFT                     4
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_21_MASK                      0x00000010
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_22_SHIFT                     5
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_22_MASK                      0x00000020
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_23_SHIFT                     6
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_23_MASK                      0x00000040
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_24_SHIFT                     7
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_24_MASK                      0x00000080
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_25_SHIFT                     8
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_25_MASK                      0x00000100
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_27_SHIFT                     9
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_27_MASK                      0x00000200
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_34_SHIFT                     10
#define ISP_SYS_CTRL_PERF_STATUS_IDLE_FLAG_PERFSTAT_ISP_CHN_34_MASK                      0x00000400
#define ISP_SYS_CTRL_PRIVATE_CTRL_STATUS                    0x0058
#define ISP_SYS_CTRL_PRIVATE_CTRL_STATUS_PRIVATE_KEY_CTRL_ISP_SHIFT                      0
#define ISP_SYS_CTRL_PRIVATE_CTRL_STATUS_PRIVATE_KEY_CTRL_ISP_MASK                       0x0000003f
#define ISP_SYS_CTRL_ISP_NOC_STATUS0                        0x005c
#define ISP_SYS_CTRL_ISP_NOC_STATUS0_ISP_NOC_TGT_TIMEOUT_PCTRL_SHIFT                     0
#define ISP_SYS_CTRL_ISP_NOC_STATUS0_ISP_NOC_TGT_TIMEOUT_PCTRL_MASK                      0x00000fff
#define ISP_SYS_CTRL_ISP_NOC_STATUS1                        0x0060
#define ISP_SYS_CTRL_ISP_NOC_STATUS1_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_SHIFT            0
#define ISP_SYS_CTRL_ISP_NOC_STATUS1_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_MASK             0x7fffffff
#define ISP_SYS_CTRL_ISP_NOC_STATUS2                        0x0064
#define ISP_SYS_CTRL_ISP_NOC_STATUS2_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_SHIFT            0
#define ISP_SYS_CTRL_ISP_NOC_STATUS2_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_MASK             0x00001fff
#define ISP_SYS_CTRL_ISP_NOC_STATUS3                        0x0068
#define ISP_SYS_CTRL_ISP_NOC_STATUS3_ISP_NOC_NO_PENDING_TRANS_SHIFT                      0
#define ISP_SYS_CTRL_ISP_NOC_STATUS3_ISP_NOC_NO_PENDING_TRANS_MASK                       0x00000001
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS0                    0x006c
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS0_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_SHIFT             0
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS0_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_MASK              0x0000001f
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS1                    0x0070
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS1_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_SHIFT        0
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS1_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_MASK         0x00000fff
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS2                    0x0074
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS2_ISP_MCU_NOC_NO_PENDING_TRANS_SHIFT              0
#define ISP_SYS_CTRL_ISP_MCU_NOC_STATUS2_ISP_MCU_NOC_NO_PENDING_TRANS_MASK               0x00000001
#define ISP_SYS_CTRL_ISP_AXI_ROUTER_STATUS                  0x0078
#define ISP_SYS_CTRL_ISP_AXI_ROUTER_STATUS_ISP_AXI_ROUTER_BUSY_SHIFT                     0
#define ISP_SYS_CTRL_ISP_AXI_ROUTER_STATUS_ISP_AXI_ROUTER_BUSY_MASK                      0x00000001
#define ISP_SYS_CTRL_ISP_AXI_ROUTER_STATUS_ISP_AXI_ROUTER_SERROR_SHIFT                   1
#define ISP_SYS_CTRL_ISP_AXI_ROUTER_STATUS_ISP_AXI_ROUTER_SERROR_MASK                    0x0000007e
#define ISP_SYS_CTRL_DEBUG_CLK_ISP_NOC_DATA_CNT             0x007c
#define ISP_SYS_CTRL_DEBUG_CLK_ISP_NOC_CFG_CNT              0x0080
#define ISP_SYS_CTRL_DEBUG_CLK_ISP_FUNC1_CNT                0x0084
#define ISP_SYS_CTRL_DEBUG_CLK_ISP_FUNC2_CNT                0x0088
#define ISP_SYS_CTRL_DEBUG_CLK_ISP_FUNC3_CNT                0x008c
#define ISP_SYS_CTRL_REG_SCAN_VERSION                       0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} isp_sys_ctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int test_sel                           :  3;
        unsigned int reserved_0                         :  5;
        unsigned int isp_a2x_push_bypass                :  1;
        unsigned int reserved_1                         :  7;
        unsigned int isp_idle_enable                    :  1;
        unsigned int reserved_2                         :  3;
        unsigned int isp_key_clk_detection_valid        :  1;
        unsigned int reserved_3                         :  3;
        unsigned int isp_key_clk_detection_enable_pulse :  1;
        unsigned int reserved_4                         :  7;
    } reg;
} isp_sys_ctrl_sys_func_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_top_ckg_bypass :  1;
        unsigned int perf_gate_bypass   :  1;
        unsigned int reserved_0         : 30;
    } reg;
} isp_sys_ctrl_lp_sync_ckg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_partid_ddr :  5;
        unsigned int reserved_0     :  3;
        unsigned int isp_partid_slc :  5;
        unsigned int reserved_1     : 19;
    } reg;
} isp_sys_ctrl_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl0   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl1   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl2   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl3   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl4   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl5   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl6   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl7   : 32;
    } reg;
} isp_sys_ctrl_software_debug_control7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_urg_lvl :  7;
        unsigned int reserved_0  : 25;
    } reg;
} isp_sys_ctrl_isp_urg_lvl_ro_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} isp_sys_ctrl_m_soft_res_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_num_i :  4;
        unsigned int reserved_0     : 28;
    } reg;
} isp_sys_ctrl_dma_debug_chann_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmac_busy             :  1;
        unsigned int slvif_busy            :  1;
        unsigned int mxif_b_ch_idle        :  1;
        unsigned int mxif_r_ch_idle        :  1;
        unsigned int mxif_rch_oclk_lp_req  :  1;
        unsigned int mxif_rch_lp_req       :  1;
        unsigned int mxif_bch_oclk_lp_req  :  1;
        unsigned int mxif_bch_lp_req       :  1;
        unsigned int mxif_wch_oclk_lp_req  :  1;
        unsigned int mxif_wch_lp_req       :  1;
        unsigned int mxif_awch_oclk_lp_req :  1;
        unsigned int mxif_awch_lp_req      :  1;
        unsigned int mxif_arch_oclk_lp_req :  1;
        unsigned int mxif_arch_lp_req      :  1;
        unsigned int sbiu_lp_req           :  1;
        unsigned int ch_lp_req             : 14;
        unsigned int dmac_lp_req           :  1;
        unsigned int reserved_0            :  2;
    } reg;
} isp_sys_ctrl_dma_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_grant_index_aw_ch_m1 :  6;
        unsigned int reserved_0                 :  2;
        unsigned int debug_grant_index_ar_ch_m1 :  6;
        unsigned int reserved_1                 : 18;
    } reg;
} isp_sys_ctrl_dma_chann_grnt_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_wr_arb_req_m1 : 14;
        unsigned int reserved_0             : 18;
    } reg;
} isp_sys_ctrl_dma_wr_arb_req_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_rd_arb_req_m1 : 14;
        unsigned int reserved_0             : 18;
    } reg;
} isp_sys_ctrl_dma_rd_arb_req_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_lli_rd_req_m1 : 14;
        unsigned int reserved_0             : 18;
    } reg;
} isp_sys_ctrl_dma_lli_arb_req_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_en                           : 14;
        unsigned int debug_ch_suspended                    :  1;
        unsigned int debug_ch_aborted                      :  1;
        unsigned int debug_ch_shadowreg_or_lli_invalid_err :  1;
        unsigned int debug_ch_dst_is_in_str                :  1;
        unsigned int debug_ch_src_is_in_str                :  1;
        unsigned int debug_ch_dst_trans_req                :  1;
        unsigned int debug_ch_src_trans_req                :  1;
        unsigned int debug_ch_dma_tfr_done                 :  1;
        unsigned int debug_ch_dst_trans_done               :  1;
        unsigned int debug_ch_src_trans_done               :  1;
        unsigned int debug_ch_blk_tfr_done                 :  1;
        unsigned int debug_ch_dst_blk_tfr_done             :  1;
        unsigned int debug_ch_src_blk_tfr_done             :  1;
        unsigned int reserved_0                            :  5;
    } reg;
} isp_sys_ctrl_dma_debug_channel_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_isp_chn_17 :  1;
        unsigned int idle_flag_perfstat_isp_chn_18 :  1;
        unsigned int idle_flag_perfstat_isp_chn_19 :  1;
        unsigned int idle_flag_perfstat_isp_chn_20 :  1;
        unsigned int idle_flag_perfstat_isp_chn_21 :  1;
        unsigned int idle_flag_perfstat_isp_chn_22 :  1;
        unsigned int idle_flag_perfstat_isp_chn_23 :  1;
        unsigned int idle_flag_perfstat_isp_chn_24 :  1;
        unsigned int idle_flag_perfstat_isp_chn_25 :  1;
        unsigned int idle_flag_perfstat_isp_chn_27 :  1;
        unsigned int idle_flag_perfstat_isp_chn_34 :  1;
        unsigned int reserved_0                    : 21;
    } reg;
} isp_sys_ctrl_perf_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int private_key_ctrl_isp :  6;
        unsigned int reserved_0           : 26;
    } reg;
} isp_sys_ctrl_private_ctrl_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_tgt_timeout_pctrl : 12;
        unsigned int reserved_0                : 20;
    } reg;
} isp_sys_ctrl_isp_noc_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_ini_no_pending_trans_pctrl : 31;
        unsigned int reserved_0                         :  1;
    } reg;
} isp_sys_ctrl_isp_noc_status1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_tgt_no_pending_trans_pctrl : 13;
        unsigned int reserved_0                         : 19;
    } reg;
} isp_sys_ctrl_isp_noc_status2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_noc_no_pending_trans :  1;
        unsigned int reserved_0               : 31;
    } reg;
} isp_sys_ctrl_isp_noc_status3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_noc_tgt_timeout_pctrl :  5;
        unsigned int reserved_0                    : 27;
    } reg;
} isp_sys_ctrl_isp_mcu_noc_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_noc_no_pending_trans_pctrl : 12;
        unsigned int reserved_0                         : 20;
    } reg;
} isp_sys_ctrl_isp_mcu_noc_status1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_mcu_noc_no_pending_trans :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} isp_sys_ctrl_isp_mcu_noc_status2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_axi_router_busy   :  1;
        unsigned int isp_axi_router_serror :  6;
        unsigned int reserved_0            : 25;
    } reg;
} isp_sys_ctrl_isp_axi_router_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cycle_num_clk_isp_noc_data : 32;
    } reg;
} isp_sys_ctrl_debug_clk_isp_noc_data_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cycle_num_clk_isp_noc_cfg : 32;
    } reg;
} isp_sys_ctrl_debug_clk_isp_noc_cfg_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cycle_num_clk_isp_func1 : 32;
    } reg;
} isp_sys_ctrl_debug_clk_isp_func1_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cycle_num_clk_isp_func2 : 32;
    } reg;
} isp_sys_ctrl_debug_clk_isp_func2_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cycle_num_clk_isp_func3 : 32;
    } reg;
} isp_sys_ctrl_debug_clk_isp_func3_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_scan_version : 32;
    } reg;
} isp_sys_ctrl_reg_scan_version_t;

#endif
