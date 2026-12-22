/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for deoc_gpu
 *
 */

#ifndef __DEOC_GPU_REGIF_H__
#define __DEOC_GPU_REGIF_H__

#define DEOC_GPU_DEOC_EN                                    0x1000
#define DEOC_GPU_DEOC_EN_DEOC_EN_SHIFT                                                0
#define DEOC_GPU_DEOC_EN_DEOC_EN_MASK                                                 0x00000001
#define DEOC_GPU_DEOC_EN_GPU_JUDGE_EN_SHIFT                                           1
#define DEOC_GPU_DEOC_EN_GPU_JUDGE_EN_MASK                                            0x00000002
#define DEOC_GPU_DEOC_EN_DEOC_PWR_SFT_REQ_SHIFT                                       2
#define DEOC_GPU_DEOC_EN_DEOC_PWR_SFT_REQ_MASK                                        0x00000004
#define DEOC_GPU_DEOC_AUTO_GATE                             0x1004
#define DEOC_GPU_DEOC_AUTO_GATE_BYPASS_AUTO_GATE_SHIFT                                0
#define DEOC_GPU_DEOC_AUTO_GATE_BYPASS_AUTO_GATE_MASK                                 0x00000001
#define DEOC_GPU_DEOC_AUTO_GATE_AUTOGT_DEOC_SHIFT                                     1
#define DEOC_GPU_DEOC_AUTO_GATE_AUTOGT_DEOC_MASK                                      0x00000002
#define DEOC_GPU_SAMP_CFG                                   0x1008
#define DEOC_GPU_SAMP_CFG_SAMP_TIME_CFG_SHIFT                                         0
#define DEOC_GPU_SAMP_CFG_SAMP_TIME_CFG_MASK                                          0x000000ff
#define DEOC_GPU_SAMP_CFG_APB_TIMEOUT_CFG_SHIFT                                       8
#define DEOC_GPU_SAMP_CFG_APB_TIMEOUT_CFG_MASK                                        0x0000ff00
#define DEOC_GPU_SAMP_CFG_WAIT_SAMP_DONE_CFG_SHIFT                                    16
#define DEOC_GPU_SAMP_CFG_WAIT_SAMP_DONE_CFG_MASK                                     0x03ff0000
#define DEOC_GPU_INITIAL_PROFILE                            0x1010
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_PROFILE_VOL_EN_SHIFT                         0
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_PROFILE_VOL_EN_MASK                          0x00000001
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_GPU_CORE_PROFILE_SHIFT                       1
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_GPU_CORE_PROFILE_MASK                        0x0000003e
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_GPU_TOP_PROFILE_SHIFT                        6
#define DEOC_GPU_INITIAL_PROFILE_INITIAL_GPU_TOP_PROFILE_MASK                         0x000007c0
#define DEOC_GPU_INITIAL_VOLTAGE                            0x1014
#define DEOC_GPU_INITIAL_VOLTAGE_INITIAL_GPU_CORE_VOL_SHIFT                           0
#define DEOC_GPU_INITIAL_VOLTAGE_INITIAL_GPU_CORE_VOL_MASK                            0x000000ff
#define DEOC_GPU_INITIAL_VOLTAGE_INITIAL_GPU_TOP_VOL_SHIFT                            8
#define DEOC_GPU_INITIAL_VOLTAGE_INITIAL_GPU_TOP_VOL_MASK                             0x0000ff00
#define DEOC_GPU_ADDR_CFG                                   0x1018
#define DEOC_GPU_LOWEST_PROFILE_CFG                         0x101c
#define DEOC_GPU_LOWEST_PROFILE_CFG_GPU_CORE_LOWEST_PROFILE_CFG_SHIFT                 0
#define DEOC_GPU_LOWEST_PROFILE_CFG_GPU_CORE_LOWEST_PROFILE_CFG_MASK                  0x0000001f
#define DEOC_GPU_LOWEST_PROFILE_CFG_GPU_TOP_LOWEST_PROFILE_CFG_SHIFT                  5
#define DEOC_GPU_LOWEST_PROFILE_CFG_GPU_TOP_LOWEST_PROFILE_CFG_MASK                   0x000003e0
#define DEOC_GPU_GPUC_UP_THD_CFG0                           0x1020
#define DEOC_GPU_GPUC_DN_THD_CFG0                           0x1024
#define DEOC_GPU_GPUT_UP_THD_CFG0                           0x1028
#define DEOC_GPU_GPUT_DN_THD_CFG0                           0x102c
#define DEOC_GPU_PROFILE_CFG0                               0x1030
#define DEOC_GPU_PROFILE_CFG0_GPU_CORE_PROFILE_UP_CFG0_SHIFT                          0
#define DEOC_GPU_PROFILE_CFG0_GPU_CORE_PROFILE_UP_CFG0_MASK                           0x0000001f
#define DEOC_GPU_PROFILE_CFG0_GPU_CORE_PROFILE_DN_CFG0_SHIFT                          5
#define DEOC_GPU_PROFILE_CFG0_GPU_CORE_PROFILE_DN_CFG0_MASK                           0x000003e0
#define DEOC_GPU_PROFILE_CFG0_GPU_TOP_PROFILE_UP_CFG0_SHIFT                           10
#define DEOC_GPU_PROFILE_CFG0_GPU_TOP_PROFILE_UP_CFG0_MASK                            0x00007c00
#define DEOC_GPU_PROFILE_CFG0_GPU_TOP_PROFILE_DN_CFG0_SHIFT                           15
#define DEOC_GPU_PROFILE_CFG0_GPU_TOP_PROFILE_DN_CFG0_MASK                            0x000f8000
#define DEOC_GPU_COUNTER_SEL_CFG                            0x1034
#define DEOC_GPU_COUNTER_SEL_CFG_GPU_CORE_COUNTER_SEL_SHIFT                           0
#define DEOC_GPU_COUNTER_SEL_CFG_GPU_CORE_COUNTER_SEL_MASK                            0x0000007f
#define DEOC_GPU_COUNTER_SEL_CFG_GPU_TOP_COUNTER_SEL_SHIFT                            7
#define DEOC_GPU_COUNTER_SEL_CFG_GPU_TOP_COUNTER_SEL_MASK                             0x00003f80
#define DEOC_GPU_DPP_OT_TRSH                                0x103c
#define DEOC_GPU_DPP_OT_TRSH_SCFG_OT_TRSH_SHIFT                                       0
#define DEOC_GPU_DPP_OT_TRSH_SCFG_OT_TRSH_MASK                                        0x000000ff
#define DEOC_GPU_RTS_SEL_CFG0                               0x1040
#define DEOC_GPU_RTS_SEL_CFG0_RTS_SEL_CFG0_SHIFT                                      0
#define DEOC_GPU_RTS_SEL_CFG0_RTS_SEL_CFG0_MASK                                       0x0000003f
#define DEOC_GPU_RTS_SEL_CFG0_RTS_SEL_CFG1_SHIFT                                      6
#define DEOC_GPU_RTS_SEL_CFG0_RTS_SEL_CFG1_MASK                                       0x00000fc0
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_RAW                 0x1044
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_RAW_APB_TIMEOUT_TRIG0_RAW_SHIFT               0
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_RAW_DPP_REQ_TIMEOUT_TRIG0_RAW_SHIFT           1
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_RAW_PSLVERR_TRIG0_RAW_SHIFT                   2
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_FORCE               0x1048
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_FORCE_APB_TIMEOUT_TRIG0_RAW_SHIFT             0
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_FORCE_DPP_REQ_TIMEOUT_TRIG0_RAW_SHIFT         1
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_FORCE_PSLVERR_TRIG0_RAW_SHIFT                 2
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK                0x104c
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_APB_TIMEOUT_TRIG0_MASK_SHIFT             0
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_APB_TIMEOUT_TRIG0_MASK_MASK              0x00000001
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_DPP_REQ_TIMEOUT_TRIG0_MASK_SHIFT         1
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_DPP_REQ_TIMEOUT_TRIG0_MASK_MASK          0x00000002
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_PSLVERR_TRIG0_MASK_SHIFT                 2
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_MASK_PSLVERR_TRIG0_MASK_MASK                  0x00000004
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS              0x1050
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_APB_TIMEOUT_TRIG0_STATUS_SHIFT         0
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_APB_TIMEOUT_TRIG0_STATUS_MASK          0x00000001
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_DPP_REQ_TIMEOUT_TRIG0_STATUS_SHIFT     1
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_DPP_REQ_TIMEOUT_TRIG0_STATUS_MASK      0x00000002
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_PSLVERR_TRIG0_STATUS_SHIFT             2
#define DEOC_GPU_INTR_GPU_DEOC_ACPU_INT_STATUS_PSLVERR_TRIG0_STATUS_MASK              0x00000004
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_RAW            0x1054
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_RAW_APB_TIMEOUT_TRIG1_RAW_SHIFT          0
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_RAW_DPP_REQ_TIMEOUT_TRIG1_RAW_SHIFT      1
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_RAW_PSLVERR_TRIG1_RAW_SHIFT              2
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_FORCE          0x1058
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_FORCE_APB_TIMEOUT_TRIG1_RAW_SHIFT        0
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_FORCE_DPP_REQ_TIMEOUT_TRIG1_RAW_SHIFT    1
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_FORCE_PSLVERR_TRIG1_RAW_SHIFT            2
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK           0x105c
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_APB_TIMEOUT_TRIG1_MASK_SHIFT        0
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_APB_TIMEOUT_TRIG1_MASK_MASK         0x00000001
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_DPP_REQ_TIMEOUT_TRIG1_MASK_SHIFT    1
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_DPP_REQ_TIMEOUT_TRIG1_MASK_MASK     0x00000002
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_PSLVERR_TRIG1_MASK_SHIFT            2
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_MASK_PSLVERR_TRIG1_MASK_MASK             0x00000004
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS         0x1060
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_APB_TIMEOUT_TRIG1_STATUS_SHIFT    0
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_APB_TIMEOUT_TRIG1_STATUS_MASK     0x00000001
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_DPP_REQ_TIMEOUT_TRIG1_STATUS_SHIFT 1
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_DPP_REQ_TIMEOUT_TRIG1_STATUS_MASK  0x00000002
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_PSLVERR_TRIG1_STATUS_SHIFT        2
#define DEOC_GPU_INTR_GPU_DEOC_XCTRL_CPU_INT_STATUS_PSLVERR_TRIG1_STATUS_MASK         0x00000004
#define DEOC_GPU_TRIG_CFG0                                  0x1064
#define DEOC_GPU_TRIG_CFG1                                  0x1068
#define DEOC_GPU_DEOC_CTRL_FSM_STATE                        0x10f0
#define DEOC_GPU_DEOC_CTRL_FSM_STATE_CUR_CTRL_STATE_SHIFT                             0
#define DEOC_GPU_DEOC_CTRL_FSM_STATE_CUR_CTRL_STATE_MASK                              0x0000003f
#define DEOC_GPU_DEOC_CTRL_FSM_STATE_NXT_CTRL_STATE_SHIFT                             6
#define DEOC_GPU_DEOC_CTRL_FSM_STATE_NXT_CTRL_STATE_MASK                              0x00000fc0
#define DEOC_GPU_DEOC_APB_FSM_STATE                         0x10f8
#define DEOC_GPU_DEOC_APB_FSM_STATE_CUR_APB_STATE_SHIFT                               0
#define DEOC_GPU_DEOC_APB_FSM_STATE_CUR_APB_STATE_MASK                                0x00000007
#define DEOC_GPU_DEOC_APB_FSM_STATE_NXT_APB_STATE_SHIFT                               3
#define DEOC_GPU_DEOC_APB_FSM_STATE_NXT_APB_STATE_MASK                                0x00000038
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE                     0x1104
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_STATE_GPU_CORE_SHIFT                      0
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_STATE_GPU_CORE_MASK                       0x00000007
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_STATE_GPU_CORE_SHIFT                      3
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_STATE_GPU_CORE_MASK                       0x00000038
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_STATE_GPU_TOP_SHIFT                       6
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_STATE_GPU_TOP_MASK                        0x000001c0
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_STATE_GPU_TOP_SHIFT                       9
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_STATE_GPU_TOP_MASK                        0x00000e00
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_PROFILE_STATE_SHIFT                       12
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_CUR_PROFILE_STATE_MASK                        0x00007000
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_PROFILE_STATE_SHIFT                       15
#define DEOC_GPU_DEOC_PROFILE_FSM_STATE_NXT_PROFILE_STATE_MASK                        0x00038000
#define DEOC_GPU_DEBUG_INFO0                                0x1108
#define DEOC_GPU_DEBUG_INFO0_DBG_DPP_SAMP_REQ_SHIFT                                   0
#define DEOC_GPU_DEBUG_INFO0_DBG_DPP_SAMP_REQ_MASK                                    0x00000001
#define DEOC_GPU_DEBUG_INFO1                                0x110c
#define DEOC_GPU_DEBUG_INFO1_DBG_FIRST_SAMP_SHIFT                                     1
#define DEOC_GPU_DEBUG_INFO1_DBG_FIRST_SAMP_MASK                                      0x00000002
#define DEOC_GPU_DEBUG_INFO2                                0x1110
#define DEOC_GPU_INTF_DEBUG_INFO0                           0x1114
#define DEOC_GPU_INTF_DEBUG_INFO0_DEOC_PWR_REQ_SHIFT                                  0
#define DEOC_GPU_INTF_DEBUG_INFO0_DEOC_PWR_REQ_MASK                                   0x00000001
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_EN_VLD_SHIFT                                   1
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_EN_VLD_MASK                                    0x00000002
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_RTS_ID_SHIFT                                   2
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_RTS_ID_MASK                                    0x000000fc
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_DATA_SHIFT                                     8
#define DEOC_GPU_INTF_DEBUG_INFO0_TEMP_DATA_MASK                                      0x0001ff00
#define DEOC_GPU_INTF_DEBUG_INFO1                           0x1118
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_DATA_SHIFT                                    0
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_DATA_MASK                                     0x000003ff
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_DVLD_SHIFT                                    10
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_DVLD_MASK                                     0x00000c00
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_ACK_SHIFT                                     12
#define DEOC_GPU_INTF_DEBUG_INFO1_PDVFS_ACK_MASK                                      0x00003000
#define DEOC_GPU_INTF_DEBUG_INFO2                           0x111c
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_DATA_SHIFT                                     0
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_DATA_MASK                                      0x000003ff
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_DVLD_SHIFT                                     10
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_DVLD_MASK                                      0x00000c00
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_ACK_SHIFT                                      12
#define DEOC_GPU_INTF_DEBUG_INFO2_DEOC_ACK_MASK                                       0x00003000
#define DEOC_GPU_INTF_DEBUG_INFO3                           0x1120
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_DATA_IN_SHIFT                                   0
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_DATA_IN_MASK                                    0x0000ffff
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_DATA_DVLD_SHIFT                                 16
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_DATA_DVLD_MASK                                  0x00030000
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_PER_ACK_SHIFT                                   18
#define DEOC_GPU_INTF_DEBUG_INFO3_VOL_PER_ACK_MASK                                    0x000c0000
#define DEOC_GPU_INTF_DEBUG_INFO3_ERROR_FLAG_IN_SHIFT                                 20
#define DEOC_GPU_INTF_DEBUG_INFO3_ERROR_FLAG_IN_MASK                                  0x00f00000
#define DEOC_GPU_US_CFG                                     0x1124
#define DEOC_GPU_US_CFG_US_CFG_SHIFT                                                  0
#define DEOC_GPU_US_CFG_US_CFG_MASK                                                   0x000003ff
#define DEOC_GPU_DEOC_RSV0                                  0x1200
#define DEOC_GPU_DEOC_RSV1                                  0x1204
#define DEOC_GPU_VERSION                                    0x3ffc

#define EVENT_BASE_0   0x106c
#define EVENT_BASE_1   0x1070
#define EVENT_BASE_2   0x1074
#define EVENT_BASE_3   0x1078
#define EVENT_BASE_4   0x107c
#define EVENT_BASE_5   0x1080
#define EVENT_BASE_6   0x1084
#define EVENT_BASE_7   0x1088
#define EVENT_BASE_8   0x108c
#define EVENT_BASE_9   0x1090
#define EVENT_BASE_10  0x1094
#define EVENT_BASE_11  0x1098
#define EVENT_BASE_12  0x109c
#define EVENT_BASE_13  0x10a0
#define EVENT_BASE_14  0x10a4
#define EVENT_BASE_15  0x10a8
#define EVENT_BASE_16  0x10ac
#define EVENT_BASE_17  0x10b0
#define EVENT_BASE_18  0x10b4
#define EVENT_BASE_19  0x10b8
#define EVENT_BASE_20  0x10bc
#define EVENT_BASE_21  0x10c0
#define EVENT_BASE_22  0x10c4
#define EVENT_BASE_23  0x10c8
#define EVENT_BASE_24  0x10cc
#define EVENT_BASE_25  0x10d0
#define EVENT_BASE_26  0x10d4
#define EVENT_BASE_27  0x10d8
#define EVENT_BASE_28  0x10dc
#define EVENT_BASE_29  0x10e0
#define EVENT_BASE_30  0x10e4
#define EVENT_BASE_31  0x10e8

#define DEOC_GPU_EVENT_4(base)          base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_en          :  1;
        unsigned int gpu_judge_en     :  1;
        unsigned int deoc_pwr_sft_req :  1;
        unsigned int reserved_0       : 29;
    } reg;
} deoc_gpu_deoc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_auto_gate :  1;
        unsigned int autogt_deoc      :  1;
        unsigned int reserved_0       : 30;
    } reg;
} deoc_gpu_deoc_auto_gate_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int samp_time_cfg      :  8;
        unsigned int apb_timeout_cfg    :  8;
        unsigned int wait_samp_done_cfg : 10;
        unsigned int reserved_0         :  6;
    } reg;
} deoc_gpu_samp_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int initial_profile_vol_en   :  1;
        unsigned int initial_gpu_core_profile :  5;
        unsigned int initial_gpu_top_profile  :  5;
        unsigned int reserved_0               : 21;
    } reg;
} deoc_gpu_initial_profile_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int initial_gpu_core_vol :  8;
        unsigned int initial_gpu_top_vol  :  8;
        unsigned int reserved_0           : 16;
    } reg;
} deoc_gpu_initial_voltage_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int init_addr_cfg0 : 32;
    } reg;
} deoc_gpu_addr_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_core_lowest_profile_cfg :  5;
        unsigned int gpu_top_lowest_profile_cfg  :  5;
        unsigned int reserved_0                  : 22;
    } reg;
} deoc_gpu_lowest_profile_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_core_up_thd_cfg0 : 32;
    } reg;
} deoc_gpu_gpuc_up_thd_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_core_dn_thd_cfg0 : 32;
    } reg;
} deoc_gpu_gpuc_dn_thd_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_top_up_thd_cfg0 : 32;
    } reg;
} deoc_gpu_gput_up_thd_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_top_dn_thd_cfg0 : 32;
    } reg;
} deoc_gpu_gput_dn_thd_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_core_profile_up_cfg0 :  5;
        unsigned int gpu_core_profile_dn_cfg0 :  5;
        unsigned int gpu_top_profile_up_cfg0  :  5;
        unsigned int gpu_top_profile_dn_cfg0  :  5;
        unsigned int reserved_0               : 12;
    } reg;
} deoc_gpu_profile_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_core_counter_sel :  7;
        unsigned int gpu_top_counter_sel  :  7;
        unsigned int reserved_0           : 18;
    } reg;
} deoc_gpu_counter_sel_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_ot_trsh :  8;
        unsigned int reserved_0   : 24;
    } reg;
} deoc_gpu_dpp_ot_trsh_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rts_sel_cfg0 :  6;
        unsigned int rts_sel_cfg1 :  6;
        unsigned int reserved_0   : 20;
    } reg;
} deoc_gpu_rts_sel_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig0_raw     :  1;
        unsigned int dpp_req_timeout_trig0_raw :  1;
        unsigned int pslverr_trig0_raw         :  1;
        unsigned int reserved_0                : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_acpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig0_raw     :  1;
        unsigned int dpp_req_timeout_trig0_raw :  1;
        unsigned int pslverr_trig0_raw         :  1;
        unsigned int reserved_0                : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_acpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig0_mask     :  1;
        unsigned int dpp_req_timeout_trig0_mask :  1;
        unsigned int pslverr_trig0_mask         :  1;
        unsigned int reserved_0                 : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_acpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig0_status     :  1;
        unsigned int dpp_req_timeout_trig0_status :  1;
        unsigned int pslverr_trig0_status         :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_acpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig1_raw     :  1;
        unsigned int dpp_req_timeout_trig1_raw :  1;
        unsigned int pslverr_trig1_raw         :  1;
        unsigned int reserved_0                : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_xctrl_cpu_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig1_raw     :  1;
        unsigned int dpp_req_timeout_trig1_raw :  1;
        unsigned int pslverr_trig1_raw         :  1;
        unsigned int reserved_0                : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_xctrl_cpu_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig1_mask     :  1;
        unsigned int dpp_req_timeout_trig1_mask :  1;
        unsigned int pslverr_trig1_mask         :  1;
        unsigned int reserved_0                 : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_xctrl_cpu_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apb_timeout_trig1_status     :  1;
        unsigned int dpp_req_timeout_trig1_status :  1;
        unsigned int pslverr_trig1_status         :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} deoc_gpu_intr_gpu_deoc_xctrl_cpu_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trig_addr_cfg : 32;
    } reg;
} deoc_gpu_trig_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trig_data_cfg : 32;
    } reg;
} deoc_gpu_trig_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_ctrl_state :  6;
        unsigned int nxt_ctrl_state :  6;
        unsigned int reserved_0     : 20;
    } reg;
} deoc_gpu_deoc_ctrl_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_apb_state :  3;
        unsigned int nxt_apb_state :  3;
        unsigned int reserved_0    : 26;
    } reg;
} deoc_gpu_deoc_apb_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cur_state_gpu_core :  3;
        unsigned int nxt_state_gpu_core :  3;
        unsigned int cur_state_gpu_top  :  3;
        unsigned int nxt_state_gpu_top  :  3;
        unsigned int cur_profile_state  :  3;
        unsigned int nxt_profile_state  :  3;
        unsigned int reserved_0         : 14;
    } reg;
} deoc_gpu_deoc_profile_fsm_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_dpp_samp_req :  1;
        unsigned int reserved_0       : 31;
    } reg;
} deoc_gpu_debug_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0     :  1;
        unsigned int dbg_first_samp :  1;
        unsigned int reserved_1     : 30;
    } reg;
} deoc_gpu_debug_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_apb_err_addr : 32;
    } reg;
} deoc_gpu_debug_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_pwr_req :  1;
        unsigned int temp_en_vld  :  1;
        unsigned int temp_rts_id  :  6;
        unsigned int temp_data    :  9;
        unsigned int reserved_0   : 15;
    } reg;
} deoc_gpu_intf_debug_info0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pdvfs_data : 10;
        unsigned int pdvfs_dvld :  2;
        unsigned int pdvfs_ack  :  2;
        unsigned int reserved_0 : 18;
    } reg;
} deoc_gpu_intf_debug_info1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_data  : 10;
        unsigned int deoc_dvld  :  2;
        unsigned int deoc_ack   :  2;
        unsigned int reserved_0 : 18;
    } reg;
} deoc_gpu_intf_debug_info2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vol_data_in   : 16;
        unsigned int vol_data_dvld :  2;
        unsigned int vol_per_ack   :  2;
        unsigned int error_flag_in :  4;
        unsigned int reserved_0    :  8;
    } reg;
} deoc_gpu_intf_debug_info3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int us_cfg     : 10;
        unsigned int reserved_0 : 22;
    } reg;
} deoc_gpu_us_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_rsv0  : 32;
    } reg;
} deoc_gpu_deoc_rsv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_rsv1  : 32;
    } reg;
} deoc_gpu_deoc_rsv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_version : 32;
    } reg;
} deoc_gpu_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int event_delta_ro : 32;
    } reg;
} deoc_gpu_event_t;

#endif
