/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for tpc
 *
 */

#ifndef __TPC_REGIF_H__
#define __TPC_REGIF_H__

#define TPC_VERSION        0x0000
#define TPC_CFG_0          0x0004
#define TPC_CFG_0_DYN_CKG_BYPASS_SHIFT            0
#define TPC_CFG_0_DYN_CKG_BYPASS_MASK             0x00000001
#define TPC_CFG_0_BW_COUNTER_EN_SHIFT             1
#define TPC_CFG_0_BW_COUNTER_EN_MASK              0x00000002
#define TPC_CFG_0_BWC_STATIC_R_EN_SHIFT           2
#define TPC_CFG_0_BWC_STATIC_R_EN_MASK            0x00000004
#define TPC_CFG_0_BWC_STATIC_W_EN_SHIFT           3
#define TPC_CFG_0_BWC_STATIC_W_EN_MASK            0x00000008
#define TPC_CFG_0_BWC_DYN_R_EN_SHIFT              4
#define TPC_CFG_0_BWC_DYN_R_EN_MASK               0x00000010
#define TPC_CFG_0_BWC_DYN_W_EN_SHIFT              5
#define TPC_CFG_0_BWC_DYN_W_EN_MASK               0x00000020
#define TPC_CFG_0_COUNT_OUTSTANDING_R_EN_SHIFT    6
#define TPC_CFG_0_COUNT_OUTSTANDING_R_EN_MASK     0x00000040
#define TPC_CFG_0_COUNT_OUTSTANDING_W_EN_SHIFT    7
#define TPC_CFG_0_COUNT_OUTSTANDING_W_EN_MASK     0x00000080
#define TPC_CFG_0_DBG_EN_SHIFT                    8
#define TPC_CFG_0_DBG_EN_MASK                     0x00000100
#define TPC_CFG_0_COUNT_AR_MAX_SHIFT              9
#define TPC_CFG_0_COUNT_AR_MAX_MASK               0x0000fe00
#define TPC_CFG_0_COUNT_AW_MAX_SHIFT              16
#define TPC_CFG_0_COUNT_AW_MAX_MASK               0x007f0000
#define TPC_CFG_0_SCALE_SHIFT                     23
#define TPC_CFG_0_SCALE_MASK                      0x03800000
#define TPC_CFG_0_BYPASS_EN_SHIFT                 26
#define TPC_CFG_0_BYPASS_EN_MASK                  0x04000000
#define TPC_CFG_0_RSERVED0_SHIFT                  27
#define TPC_CFG_0_RSERVED0_MASK                   0xf8000000
#define TPC_CFG_1          0x0008
#define TPC_CFG_1_BWC_DYN_QOS0_W_TARGET_SHIFT     0
#define TPC_CFG_1_BWC_DYN_QOS0_W_TARGET_MASK      0x0000000f
#define TPC_CFG_1_BWC_DYN_QOS1_W_TARGET_SHIFT     4
#define TPC_CFG_1_BWC_DYN_QOS1_W_TARGET_MASK      0x000000f0
#define TPC_CFG_1_BWC_DYN_QOS2_W_TARGET_SHIFT     8
#define TPC_CFG_1_BWC_DYN_QOS2_W_TARGET_MASK      0x00000f00
#define TPC_CFG_1_BWC_DYN_QOS3_W_TARGET_SHIFT     12
#define TPC_CFG_1_BWC_DYN_QOS3_W_TARGET_MASK      0x0000f000
#define TPC_CFG_1_BWC_DYN_QOS4_W_TARGET_SHIFT     16
#define TPC_CFG_1_BWC_DYN_QOS4_W_TARGET_MASK      0x000f0000
#define TPC_CFG_1_BWC_DYN_QOS5_W_TARGET_SHIFT     20
#define TPC_CFG_1_BWC_DYN_QOS5_W_TARGET_MASK      0x00f00000
#define TPC_CFG_1_BWC_DYN_QOS6_W_TARGET_SHIFT     24
#define TPC_CFG_1_BWC_DYN_QOS6_W_TARGET_MASK      0x0f000000
#define TPC_CFG_1_BWC_DYN_QOS7_W_TARGET_SHIFT     28
#define TPC_CFG_1_BWC_DYN_QOS7_W_TARGET_MASK      0xf0000000
#define TPC_CFG_3          0x0010
#define TPC_CFG_3_BWC_DYN_QOS0_R_TARGET_SHIFT     0
#define TPC_CFG_3_BWC_DYN_QOS0_R_TARGET_MASK      0x0000000f
#define TPC_CFG_3_BWC_DYN_QOS1_R_TARGET_SHIFT     4
#define TPC_CFG_3_BWC_DYN_QOS1_R_TARGET_MASK      0x000000f0
#define TPC_CFG_3_BWC_DYN_QOS2_R_TARGET_SHIFT     8
#define TPC_CFG_3_BWC_DYN_QOS2_R_TARGET_MASK      0x00000f00
#define TPC_CFG_3_BWC_DYN_QOS3_R_TARGET_SHIFT     12
#define TPC_CFG_3_BWC_DYN_QOS3_R_TARGET_MASK      0x0000f000
#define TPC_CFG_3_BWC_DYN_QOS4_R_TARGET_SHIFT     16
#define TPC_CFG_3_BWC_DYN_QOS4_R_TARGET_MASK      0x000f0000
#define TPC_CFG_3_BWC_DYN_QOS5_R_TARGET_SHIFT     20
#define TPC_CFG_3_BWC_DYN_QOS5_R_TARGET_MASK      0x00f00000
#define TPC_CFG_3_BWC_DYN_QOS6_R_TARGET_SHIFT     24
#define TPC_CFG_3_BWC_DYN_QOS6_R_TARGET_MASK      0x0f000000
#define TPC_CFG_3_BWC_DYN_QOS7_R_TARGET_SHIFT     28
#define TPC_CFG_3_BWC_DYN_QOS7_R_TARGET_MASK      0xf0000000
#define TPC_CFG_5          0x0018
#define TPC_CFG_5_BWC_STATIC_R_TARGET_SHIFT       0
#define TPC_CFG_5_BWC_STATIC_R_TARGET_MASK        0x000003ff
#define TPC_CFG_5_BWC_STATIC_W_TARGET_SHIFT       10
#define TPC_CFG_5_BWC_STATIC_W_TARGET_MASK        0x000ffc00
#define TPC_CFG_5_RSERVED1_SHIFT                  20
#define TPC_CFG_5_RSERVED1_MASK                   0xfff00000
#define TPC_CFG_6          0x001c
#define TPC_CFG_6_BWC_R_SAT_SHIFT                 0
#define TPC_CFG_6_BWC_R_SAT_MASK                  0x0000ffff
#define TPC_CFG_6_BWC_W_SAT_SHIFT                 16
#define TPC_CFG_6_BWC_W_SAT_MASK                  0xffff0000
#define TPC_CFG_7          0x0020
#define TPC_CFG_7_QOS_0_W_SHIFT                   0
#define TPC_CFG_7_QOS_0_W_MASK                    0x0000000f
#define TPC_CFG_7_QOS_1_W_SHIFT                   4
#define TPC_CFG_7_QOS_1_W_MASK                    0x000000f0
#define TPC_CFG_7_QOS_2_W_SHIFT                   8
#define TPC_CFG_7_QOS_2_W_MASK                    0x00000f00
#define TPC_CFG_7_QOS_3_W_SHIFT                   12
#define TPC_CFG_7_QOS_3_W_MASK                    0x0000f000
#define TPC_CFG_7_QOS_4_W_SHIFT                   16
#define TPC_CFG_7_QOS_4_W_MASK                    0x000f0000
#define TPC_CFG_7_QOS_5_W_SHIFT                   20
#define TPC_CFG_7_QOS_5_W_MASK                    0x00f00000
#define TPC_CFG_7_QOS_6_W_SHIFT                   24
#define TPC_CFG_7_QOS_6_W_MASK                    0x0f000000
#define TPC_CFG_7_QOS_7_W_SHIFT                   28
#define TPC_CFG_7_QOS_7_W_MASK                    0xf0000000
#define TPC_CFG_8          0x0024
#define TPC_CFG_8_QOS_8_W_SHIFT                   0
#define TPC_CFG_8_QOS_8_W_MASK                    0x0000000f
#define TPC_CFG_8_QOS_9_W_SHIFT                   4
#define TPC_CFG_8_QOS_9_W_MASK                    0x000000f0
#define TPC_CFG_8_QOS_10_W_SHIFT                  8
#define TPC_CFG_8_QOS_10_W_MASK                   0x00000f00
#define TPC_CFG_8_QOS_11_W_SHIFT                  12
#define TPC_CFG_8_QOS_11_W_MASK                   0x0000f000
#define TPC_CFG_8_QOS_12_W_SHIFT                  16
#define TPC_CFG_8_QOS_12_W_MASK                   0x000f0000
#define TPC_CFG_8_QOS_13_W_SHIFT                  20
#define TPC_CFG_8_QOS_13_W_MASK                   0x00f00000
#define TPC_CFG_8_QOS_14_W_SHIFT                  24
#define TPC_CFG_8_QOS_14_W_MASK                   0x0f000000
#define TPC_CFG_8_QOS_15_W_SHIFT                  28
#define TPC_CFG_8_QOS_15_W_MASK                   0xf0000000
#define TPC_CFG_2          0x0028
#define TPC_CFG_2_QOS_0_R_SHIFT                   0
#define TPC_CFG_2_QOS_0_R_MASK                    0x0000000f
#define TPC_CFG_2_QOS_1_R_SHIFT                   4
#define TPC_CFG_2_QOS_1_R_MASK                    0x000000f0
#define TPC_CFG_2_QOS_2_R_SHIFT                   8
#define TPC_CFG_2_QOS_2_R_MASK                    0x00000f00
#define TPC_CFG_2_QOS_3_R_SHIFT                   12
#define TPC_CFG_2_QOS_3_R_MASK                    0x0000f000
#define TPC_CFG_2_QOS_4_R_SHIFT                   16
#define TPC_CFG_2_QOS_4_R_MASK                    0x000f0000
#define TPC_CFG_2_QOS_5_R_SHIFT                   20
#define TPC_CFG_2_QOS_5_R_MASK                    0x00f00000
#define TPC_CFG_2_QOS_6_R_SHIFT                   24
#define TPC_CFG_2_QOS_6_R_MASK                    0x0f000000
#define TPC_CFG_2_QOS_7_R_SHIFT                   28
#define TPC_CFG_2_QOS_7_R_MASK                    0xf0000000
#define TPC_CFG_4          0x002c
#define TPC_CFG_4_QOS_8_R_SHIFT                   0
#define TPC_CFG_4_QOS_8_R_MASK                    0x0000000f
#define TPC_CFG_4_QOS_9_R_SHIFT                   4
#define TPC_CFG_4_QOS_9_R_MASK                    0x000000f0
#define TPC_CFG_4_QOS_10_R_SHIFT                  8
#define TPC_CFG_4_QOS_10_R_MASK                   0x00000f00
#define TPC_CFG_4_QOS_11_R_SHIFT                  12
#define TPC_CFG_4_QOS_11_R_MASK                   0x0000f000
#define TPC_CFG_4_QOS_12_R_SHIFT                  16
#define TPC_CFG_4_QOS_12_R_MASK                   0x000f0000
#define TPC_CFG_4_QOS_13_R_SHIFT                  20
#define TPC_CFG_4_QOS_13_R_MASK                   0x00f00000
#define TPC_CFG_4_QOS_14_R_SHIFT                  24
#define TPC_CFG_4_QOS_14_R_MASK                   0x0f000000
#define TPC_CFG_4_QOS_15_R_SHIFT                  28
#define TPC_CFG_4_QOS_15_R_MASK                   0xf0000000
#define TPC_STATUS_0       0x0030
#define TPC_STATUS_1       0x0034
#define TPC_STATUS_2       0x0038
#define TPC_STATUS_3       0x003c
#define TPC_STATUS_3_ACTIVE_AR_SHIFT              0
#define TPC_STATUS_3_ACTIVE_AR_MASK               0x00000001
#define TPC_STATUS_3_ACTIVE_AW_SHIFT              1
#define TPC_STATUS_3_ACTIVE_AW_MASK               0x00000002
#define TPC_STATUS_3_STA_OST_AR_BLOCK_SHIFT       2
#define TPC_STATUS_3_STA_OST_AR_BLOCK_MASK        0x00000004
#define TPC_STATUS_3_STA_OST_AW_BLOCK_SHIFT       3
#define TPC_STATUS_3_STA_OST_AW_BLOCK_MASK        0x00000008
#define TPC_STATUS_3_STA_BW_AR_BLOCK_SHIFT        4
#define TPC_STATUS_3_STA_BW_AR_BLOCK_MASK         0x00000010
#define TPC_STATUS_3_STA_BW_AW_BLOCK_SHIFT        5
#define TPC_STATUS_3_STA_BW_AW_BLOCK_MASK         0x00000020
#define TPC_STATUS_3_DYN_AR_BLOCK_SHIFT           6
#define TPC_STATUS_3_DYN_AR_BLOCK_MASK            0x00000040
#define TPC_STATUS_3_DYN_AW_BLOCK_SHIFT           7
#define TPC_STATUS_3_DYN_AW_BLOCK_MASK            0x00000080
#define TPC_STATUS_3_IS_BYPASS_SHIFT              8
#define TPC_STATUS_3_IS_BYPASS_MASK               0x00000100
#define TPC_STATUS_3_ARQOS_SHIFT                  10
#define TPC_STATUS_3_ARQOS_MASK                   0x00003c00
#define TPC_STATUS_3_AWQOS_SHIFT                  14
#define TPC_STATUS_3_AWQOS_MASK                   0x0003c000
#define TPC_STATUS_3_SYS_URG_LVL_SHIFT            18
#define TPC_STATUS_3_SYS_URG_LVL_MASK             0x01fc0000
#define TPC_STATUS_3_RSERVED2_SHIFT               25
#define TPC_STATUS_3_RSERVED2_MASK                0xfe000000
#define TPC_DBG_0          0x0040
#define TPC_DBG_1          0x0044
#define TPC_DBG_2          0x0048
#define TPC_DBG_3          0x004c
#define TPC_DBG_4          0x0050
#define TPC_DBG_5          0x0054
#define TPC_DBG_6          0x0058
#define TPC_DBG_7          0x005c
#define TPC_DBG_8          0x0060
#define TPC_DBG_9          0x0064
#define TPC_DBG_10         0x0068
#define TPC_DBG_11         0x006c
#define TPC_DBG_12         0x0070
#define TPC_DBG_13         0x0074
#define TPC_DBG_14         0x0078
#define TPC_DBG_15         0x007c
#define TPC_DBG_17         0x0084
#define TPC_DBG_18         0x0088
#define TPC_DBG_19         0x008c
#define TPC_DBG_20         0x0090
#define TPC_DBG_21         0x0094
#define TPC_DBG_22         0x0098
#define TPC_DBG_23         0x009c
#define TPC_ASYNC_CFG      0x00a0
#define TPC_ASYNC_CFG_READ_CFG_EN_SHIFT           0
#define TPC_ASYNC_CFG_READ_CFG_EN_MASK            0x00000001
#define TPC_ASYNC_CFG_READ_CFG_DONE_SHIFT         1
#define TPC_ASYNC_CFG_READ_CFG_DONE_MASK          0x00000002
#define TPC_ASYNC_CFG_WRITE_CFG_EN_SHIFT          2
#define TPC_ASYNC_CFG_WRITE_CFG_EN_MASK           0x00000004
#define TPC_ASYNC_CFG_WRITE_CFG_DONE_SHIFT        3
#define TPC_ASYNC_CFG_WRITE_CFG_DONE_MASK         0x00000008
#define TPC_DV             0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} tpc_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dyn_ckg_bypass             :  1;
        unsigned int tpc_bw_counter_en          :  1;
        unsigned int tpc_bwc_static_r_en        :  1;
        unsigned int tpc_bwc_static_w_en        :  1;
        unsigned int tpc_bwc_dyn_r_en           :  1;
        unsigned int tpc_bwc_dyn_w_en           :  1;
        unsigned int tpc_count_outstanding_r_en :  1;
        unsigned int tpc_count_outstanding_w_en :  1;
        unsigned int tpc_dbg_en                 :  1;
        unsigned int tpc_count_ar_max           :  7;
        unsigned int tpc_count_aw_max           :  7;
        unsigned int scale                      :  3;
        unsigned int tpc_bypass_en              :  1;
        unsigned int rserved0                   :  5;
    } reg;
} tpc_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_dyn_qos0_w_target :  4;
        unsigned int tpc_bwc_dyn_qos1_w_target :  4;
        unsigned int tpc_bwc_dyn_qos2_w_target :  4;
        unsigned int tpc_bwc_dyn_qos3_w_target :  4;
        unsigned int tpc_bwc_dyn_qos4_w_target :  4;
        unsigned int tpc_bwc_dyn_qos5_w_target :  4;
        unsigned int tpc_bwc_dyn_qos6_w_target :  4;
        unsigned int tpc_bwc_dyn_qos7_w_target :  4;
    } reg;
} tpc_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_dyn_qos0_r_target :  4;
        unsigned int tpc_bwc_dyn_qos1_r_target :  4;
        unsigned int tpc_bwc_dyn_qos2_r_target :  4;
        unsigned int tpc_bwc_dyn_qos3_r_target :  4;
        unsigned int tpc_bwc_dyn_qos4_r_target :  4;
        unsigned int tpc_bwc_dyn_qos5_r_target :  4;
        unsigned int tpc_bwc_dyn_qos6_r_target :  4;
        unsigned int tpc_bwc_dyn_qos7_r_target :  4;
    } reg;
} tpc_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_static_r_target : 10;
        unsigned int tpc_bwc_static_w_target : 10;
        unsigned int rserved1                : 12;
    } reg;
} tpc_cfg_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_r_sat : 16;
        unsigned int tpc_bwc_w_sat : 16;
    } reg;
} tpc_cfg_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_0_w :  4;
        unsigned int tpc_qos_1_w :  4;
        unsigned int tpc_qos_2_w :  4;
        unsigned int tpc_qos_3_w :  4;
        unsigned int tpc_qos_4_w :  4;
        unsigned int tpc_qos_5_w :  4;
        unsigned int tpc_qos_6_w :  4;
        unsigned int tpc_qos_7_w :  4;
    } reg;
} tpc_cfg_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_8_w  :  4;
        unsigned int tpc_qos_9_w  :  4;
        unsigned int tpc_qos_10_w :  4;
        unsigned int tpc_qos_11_w :  4;
        unsigned int tpc_qos_12_w :  4;
        unsigned int tpc_qos_13_w :  4;
        unsigned int tpc_qos_14_w :  4;
        unsigned int tpc_qos_15_w :  4;
    } reg;
} tpc_cfg_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_0_r :  4;
        unsigned int tpc_qos_1_r :  4;
        unsigned int tpc_qos_2_r :  4;
        unsigned int tpc_qos_3_r :  4;
        unsigned int tpc_qos_4_r :  4;
        unsigned int tpc_qos_5_r :  4;
        unsigned int tpc_qos_6_r :  4;
        unsigned int tpc_qos_7_r :  4;
    } reg;
} tpc_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_8_r  :  4;
        unsigned int tpc_qos_9_r  :  4;
        unsigned int tpc_qos_10_r :  4;
        unsigned int tpc_qos_11_r :  4;
        unsigned int tpc_qos_12_r :  4;
        unsigned int tpc_qos_13_r :  4;
        unsigned int tpc_qos_14_r :  4;
        unsigned int tpc_qos_15_r :  4;
    } reg;
} tpc_cfg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_w_byte_counter_all : 32;
    } reg;
} tpc_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_r_byte_counter_all : 32;
    } reg;
} tpc_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_cycle_counter_all : 32;
    } reg;
} tpc_status_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int active_ar        :  1;
        unsigned int active_aw        :  1;
        unsigned int sta_ost_ar_block :  1;
        unsigned int sta_ost_aw_block :  1;
        unsigned int sta_bw_ar_block  :  1;
        unsigned int sta_bw_aw_block  :  1;
        unsigned int dyn_ar_block     :  1;
        unsigned int dyn_aw_block     :  1;
        unsigned int is_bypass        :  1;
        unsigned int reserved_0       :  1;
        unsigned int arqos            :  4;
        unsigned int awqos            :  4;
        unsigned int sys_urg_lvl      :  7;
        unsigned int rserved2         :  7;
    } reg;
} tpc_status_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos0   : 32;
    } reg;
} tpc_dbg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos1   : 32;
    } reg;
} tpc_dbg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos2   : 32;
    } reg;
} tpc_dbg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos3   : 32;
    } reg;
} tpc_dbg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos4   : 32;
    } reg;
} tpc_dbg_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos5   : 32;
    } reg;
} tpc_dbg_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos6   : 32;
    } reg;
} tpc_dbg_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos7   : 32;
    } reg;
} tpc_dbg_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos8   : 32;
    } reg;
} tpc_dbg_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos9   : 32;
    } reg;
} tpc_dbg_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos10  : 32;
    } reg;
} tpc_dbg_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos11  : 32;
    } reg;
} tpc_dbg_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos12  : 32;
    } reg;
} tpc_dbg_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos13  : 32;
    } reg;
} tpc_dbg_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos14  : 32;
    } reg;
} tpc_dbg_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos15  : 32;
    } reg;
} tpc_dbg_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg1 : 32;
    } reg;
} tpc_dbg_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg2 : 32;
    } reg;
} tpc_dbg_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg3 : 32;
    } reg;
} tpc_dbg_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg4 : 32;
    } reg;
} tpc_dbg_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg5 : 32;
    } reg;
} tpc_dbg_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg6 : 32;
    } reg;
} tpc_dbg_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg7 : 32;
    } reg;
} tpc_dbg_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int read_cfg_en    :  1;
        unsigned int read_cfg_done  :  1;
        unsigned int write_cfg_en   :  1;
        unsigned int write_cfg_done :  1;
        unsigned int reserved_0     : 28;
    } reg;
} tpc_async_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_dv_end : 32;
    } reg;
} tpc_dv_t;

#endif
