/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_tpc
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 2KiB
 * GenerateDate : 2024-12-19 19:27:02
 * author/date  : 2024.9.3/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_TPC_REGIF_H__
#define __DPU_TPC_REGIF_H__

#define DPU_TPC_TPC_VERSION        0x0000
#define DPU_TPC_CFG_0              0x0004
#define DPU_TPC_CFG_0_DYN_CKG_BYPASS_SHIFT            0
#define DPU_TPC_CFG_0_DYN_CKG_BYPASS_MASK             0x00000001 /* dyn_ckg_bypass, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_BW_COUNTER_EN_SHIFT         1
#define DPU_TPC_CFG_0_TPC_BW_COUNTER_EN_MASK          0x00000002 /* tpc_bw_counter_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_BWC_STATIC_R_EN_SHIFT       2
#define DPU_TPC_CFG_0_TPC_BWC_STATIC_R_EN_MASK        0x00000004 /* tpc_bwc_static_r_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_BWC_STATIC_W_EN_SHIFT       3
#define DPU_TPC_CFG_0_TPC_BWC_STATIC_W_EN_MASK        0x00000008 /* tpc_bwc_static_w_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_BWC_DYN_R_EN_SHIFT          4
#define DPU_TPC_CFG_0_TPC_BWC_DYN_R_EN_MASK           0x00000010 /* tpc_bwc_dyn_r_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_BWC_DYN_W_EN_SHIFT          5
#define DPU_TPC_CFG_0_TPC_BWC_DYN_W_EN_MASK           0x00000020 /* tpc_bwc_dyn_w_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_COUNT_OUTSTANDING_R_EN_SHIFT 6
#define DPU_TPC_CFG_0_TPC_COUNT_OUTSTANDING_R_EN_MASK  0x00000040 /* tpc_count_outstanding_r_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_COUNT_OUTSTANDING_W_EN_SHIFT 7
#define DPU_TPC_CFG_0_TPC_COUNT_OUTSTANDING_W_EN_MASK  0x00000080 /* tpc_count_outstanding_w_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_DBG_EN_SHIFT                8
#define DPU_TPC_CFG_0_TPC_DBG_EN_MASK                 0x00000100 /* tpc_dbg_en, RW, 1 bit */
#define DPU_TPC_CFG_0_TPC_COUNT_AR_MAX_SHIFT          9
#define DPU_TPC_CFG_0_TPC_COUNT_AR_MAX_MASK           0x0000fe00 /* tpc_count_ar_max, RW, 7 bit */
#define DPU_TPC_CFG_0_TPC_COUNT_AW_MAX_SHIFT          16
#define DPU_TPC_CFG_0_TPC_COUNT_AW_MAX_MASK           0x007f0000 /* tpc_count_aw_max, RW, 7 bit */
#define DPU_TPC_CFG_0_SCALE_SHIFT                     23
#define DPU_TPC_CFG_0_SCALE_MASK                      0x03800000 /* scale, RW, 3 bit */
#define DPU_TPC_CFG_0_TPC_CFG_SYNC_EN_SHIFT           26
#define DPU_TPC_CFG_0_TPC_CFG_SYNC_EN_MASK            0x04000000 /* tpc_cfg_sync_en, RW, 1 bit */
#define DPU_TPC_CFG_1              0x0008
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS0_W_TARGET_SHIFT 0
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS0_W_TARGET_MASK  0x0000000f /* tpc_bwc_dyn_qos0_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS1_W_TARGET_SHIFT 4
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS1_W_TARGET_MASK  0x000000f0 /* tpc_bwc_dyn_qos1_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS2_W_TARGET_SHIFT 8
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS2_W_TARGET_MASK  0x00000f00 /* tpc_bwc_dyn_qos2_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS3_W_TARGET_SHIFT 12
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS3_W_TARGET_MASK  0x0000f000 /* tpc_bwc_dyn_qos3_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS4_W_TARGET_SHIFT 16
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS4_W_TARGET_MASK  0x000f0000 /* tpc_bwc_dyn_qos4_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS5_W_TARGET_SHIFT 20
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS5_W_TARGET_MASK  0x00f00000 /* tpc_bwc_dyn_qos5_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS6_W_TARGET_SHIFT 24
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS6_W_TARGET_MASK  0x0f000000 /* tpc_bwc_dyn_qos6_w_target, RW, 4 bit */
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS7_W_TARGET_SHIFT 28
#define DPU_TPC_CFG_1_TPC_BWC_DYN_QOS7_W_TARGET_MASK  0xf0000000 /* tpc_bwc_dyn_qos7_w_target, RW, 4 bit */
#define DPU_TPC_CFG_3              0x0010
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS0_R_TARGET_SHIFT 0
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS0_R_TARGET_MASK  0x0000000f /* tpc_bwc_dyn_qos0_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS1_R_TARGET_SHIFT 4
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS1_R_TARGET_MASK  0x000000f0 /* tpc_bwc_dyn_qos1_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS2_R_TARGET_SHIFT 8
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS2_R_TARGET_MASK  0x00000f00 /* tpc_bwc_dyn_qos2_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS3_R_TARGET_SHIFT 12
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS3_R_TARGET_MASK  0x0000f000 /* tpc_bwc_dyn_qos3_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS4_R_TARGET_SHIFT 16
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS4_R_TARGET_MASK  0x000f0000 /* tpc_bwc_dyn_qos4_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS5_R_TARGET_SHIFT 20
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS5_R_TARGET_MASK  0x00f00000 /* tpc_bwc_dyn_qos5_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS6_R_TARGET_SHIFT 24
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS6_R_TARGET_MASK  0x0f000000 /* tpc_bwc_dyn_qos6_r_target, RW, 4 bit */
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS7_R_TARGET_SHIFT 28
#define DPU_TPC_CFG_3_TPC_BWC_DYN_QOS7_R_TARGET_MASK  0xf0000000 /* tpc_bwc_dyn_qos7_r_target, RW, 4 bit */
#define DPU_TPC_CFG_5              0x0018
#define DPU_TPC_CFG_5_TPC_BWC_STATIC_R_TARGET_SHIFT   0
#define DPU_TPC_CFG_5_TPC_BWC_STATIC_R_TARGET_MASK    0x000003ff /* tpc_bwc_static_r_target, RW, 10 bit */
#define DPU_TPC_CFG_5_TPC_BWC_STATIC_W_TARGET_SHIFT   10
#define DPU_TPC_CFG_5_TPC_BWC_STATIC_W_TARGET_MASK    0x000ffc00 /* tpc_bwc_static_w_target, RW, 10 bit */
#define DPU_TPC_CFG_6              0x001c
#define DPU_TPC_CFG_6_TPC_BWC_R_SAT_SHIFT             0
#define DPU_TPC_CFG_6_TPC_BWC_R_SAT_MASK              0x0000ffff /* tpc_bwc_r_sat, RW, 16 bit */
#define DPU_TPC_CFG_6_TPC_BWC_W_SAT_SHIFT             16
#define DPU_TPC_CFG_6_TPC_BWC_W_SAT_MASK              0xffff0000 /* tpc_bwc_w_sat, RW, 16 bit */
#define DPU_TPC_CFG_7              0x0020
#define DPU_TPC_CFG_7_TPC_QOS_0_W_SHIFT               0
#define DPU_TPC_CFG_7_TPC_QOS_0_W_MASK                0x0000000f /* tpc_qos_0_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_1_W_SHIFT               4
#define DPU_TPC_CFG_7_TPC_QOS_1_W_MASK                0x000000f0 /* tpc_qos_1_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_2_W_SHIFT               8
#define DPU_TPC_CFG_7_TPC_QOS_2_W_MASK                0x00000f00 /* tpc_qos_2_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_3_W_SHIFT               12
#define DPU_TPC_CFG_7_TPC_QOS_3_W_MASK                0x0000f000 /* tpc_qos_3_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_4_W_SHIFT               16
#define DPU_TPC_CFG_7_TPC_QOS_4_W_MASK                0x000f0000 /* tpc_qos_4_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_5_W_SHIFT               20
#define DPU_TPC_CFG_7_TPC_QOS_5_W_MASK                0x00f00000 /* tpc_qos_5_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_6_W_SHIFT               24
#define DPU_TPC_CFG_7_TPC_QOS_6_W_MASK                0x0f000000 /* tpc_qos_6_w, RW, 4 bit */
#define DPU_TPC_CFG_7_TPC_QOS_7_W_SHIFT               28
#define DPU_TPC_CFG_7_TPC_QOS_7_W_MASK                0xf0000000 /* tpc_qos_7_w, RW, 4 bit */
#define DPU_TPC_CFG_8              0x0024
#define DPU_TPC_CFG_8_TPC_QOS_8_W_SHIFT               0
#define DPU_TPC_CFG_8_TPC_QOS_8_W_MASK                0x0000000f /* tpc_qos_8_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_9_W_SHIFT               4
#define DPU_TPC_CFG_8_TPC_QOS_9_W_MASK                0x000000f0 /* tpc_qos_9_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_10_W_SHIFT              8
#define DPU_TPC_CFG_8_TPC_QOS_10_W_MASK               0x00000f00 /* tpc_qos_10_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_11_W_SHIFT              12
#define DPU_TPC_CFG_8_TPC_QOS_11_W_MASK               0x0000f000 /* tpc_qos_11_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_12_W_SHIFT              16
#define DPU_TPC_CFG_8_TPC_QOS_12_W_MASK               0x000f0000 /* tpc_qos_12_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_13_W_SHIFT              20
#define DPU_TPC_CFG_8_TPC_QOS_13_W_MASK               0x00f00000 /* tpc_qos_13_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_14_W_SHIFT              24
#define DPU_TPC_CFG_8_TPC_QOS_14_W_MASK               0x0f000000 /* tpc_qos_14_w, RW, 4 bit */
#define DPU_TPC_CFG_8_TPC_QOS_15_W_SHIFT              28
#define DPU_TPC_CFG_8_TPC_QOS_15_W_MASK               0xf0000000 /* tpc_qos_15_w, RW, 4 bit */
#define DPU_TPC_CFG_2              0x0028
#define DPU_TPC_CFG_2_TPC_QOS_0_R_SHIFT               0
#define DPU_TPC_CFG_2_TPC_QOS_0_R_MASK                0x0000000f /* tpc_qos_0_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_1_R_SHIFT               4
#define DPU_TPC_CFG_2_TPC_QOS_1_R_MASK                0x000000f0 /* tpc_qos_1_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_2_R_SHIFT               8
#define DPU_TPC_CFG_2_TPC_QOS_2_R_MASK                0x00000f00 /* tpc_qos_2_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_3_R_SHIFT               12
#define DPU_TPC_CFG_2_TPC_QOS_3_R_MASK                0x0000f000 /* tpc_qos_3_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_4_R_SHIFT               16
#define DPU_TPC_CFG_2_TPC_QOS_4_R_MASK                0x000f0000 /* tpc_qos_4_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_5_R_SHIFT               20
#define DPU_TPC_CFG_2_TPC_QOS_5_R_MASK                0x00f00000 /* tpc_qos_5_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_6_R_SHIFT               24
#define DPU_TPC_CFG_2_TPC_QOS_6_R_MASK                0x0f000000 /* tpc_qos_6_r, RW, 4 bit */
#define DPU_TPC_CFG_2_TPC_QOS_7_R_SHIFT               28
#define DPU_TPC_CFG_2_TPC_QOS_7_R_MASK                0xf0000000 /* tpc_qos_7_r, RW, 4 bit */
#define DPU_TPC_CFG_4              0x002c
#define DPU_TPC_CFG_4_TPC_QOS_8_R_SHIFT               0
#define DPU_TPC_CFG_4_TPC_QOS_8_R_MASK                0x0000000f /* tpc_qos_8_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_9_R_SHIFT               4
#define DPU_TPC_CFG_4_TPC_QOS_9_R_MASK                0x000000f0 /* tpc_qos_9_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_10_R_SHIFT              8
#define DPU_TPC_CFG_4_TPC_QOS_10_R_MASK               0x00000f00 /* tpc_qos_10_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_11_R_SHIFT              12
#define DPU_TPC_CFG_4_TPC_QOS_11_R_MASK               0x0000f000 /* tpc_qos_11_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_12_R_SHIFT              16
#define DPU_TPC_CFG_4_TPC_QOS_12_R_MASK               0x000f0000 /* tpc_qos_12_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_13_R_SHIFT              20
#define DPU_TPC_CFG_4_TPC_QOS_13_R_MASK               0x00f00000 /* tpc_qos_13_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_14_R_SHIFT              24
#define DPU_TPC_CFG_4_TPC_QOS_14_R_MASK               0x0f000000 /* tpc_qos_14_r, RW, 4 bit */
#define DPU_TPC_CFG_4_TPC_QOS_15_R_SHIFT              28
#define DPU_TPC_CFG_4_TPC_QOS_15_R_MASK               0xf0000000 /* tpc_qos_15_r, RW, 4 bit */
#define DPU_TPC_STATUS_0           0x0030
#define DPU_TPC_STATUS_1           0x0034
#define DPU_TPC_STATUS_2           0x0038
#define DPU_TPC_STATUS_3           0x003c
#define DPU_TPC_STATUS_3_ACTIVE_AR_SHIFT              0
#define DPU_TPC_STATUS_3_ACTIVE_AR_MASK               0x00000001 /* active_ar, RO, 1 bit */
#define DPU_TPC_STATUS_3_ACTIVE_AW_SHIFT              1
#define DPU_TPC_STATUS_3_ACTIVE_AW_MASK               0x00000002 /* active_aw, RO, 1 bit */
#define DPU_TPC_STATUS_3_STA_OST_AR_BLOCK_SHIFT       2
#define DPU_TPC_STATUS_3_STA_OST_AR_BLOCK_MASK        0x00000004 /* sta_ost_ar_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_STA_OST_AW_BLOCK_SHIFT       3
#define DPU_TPC_STATUS_3_STA_OST_AW_BLOCK_MASK        0x00000008 /* sta_ost_aw_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_STA_BW_AR_BLOCK_SHIFT        4
#define DPU_TPC_STATUS_3_STA_BW_AR_BLOCK_MASK         0x00000010 /* sta_bw_ar_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_STA_BW_AW_BLOCK_SHIFT        5
#define DPU_TPC_STATUS_3_STA_BW_AW_BLOCK_MASK         0x00000020 /* sta_bw_aw_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_DYN_AR_BLOCK_SHIFT           6
#define DPU_TPC_STATUS_3_DYN_AR_BLOCK_MASK            0x00000040 /* dyn_ar_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_DYN_AW_BLOCK_SHIFT           7
#define DPU_TPC_STATUS_3_DYN_AW_BLOCK_MASK            0x00000080 /* dyn_aw_block, RO, 1 bit */
#define DPU_TPC_STATUS_3_IS_BYPASS_SHIFT              8
#define DPU_TPC_STATUS_3_IS_BYPASS_MASK               0x00000100 /* is_bypass, RO, 1 bit */
#define DPU_TPC_STATUS_3_ARQOS_SHIFT                  10
#define DPU_TPC_STATUS_3_ARQOS_MASK                   0x00003c00 /* arqos, RO, 4 bit */
#define DPU_TPC_STATUS_3_AWQOS_SHIFT                  14
#define DPU_TPC_STATUS_3_AWQOS_MASK                   0x0003c000 /* awqos, RO, 4 bit */
#define DPU_TPC_STATUS_3_SYS_URG_LVL_SHIFT            18
#define DPU_TPC_STATUS_3_SYS_URG_LVL_MASK             0x01fc0000 /* sys_urg_lvl, RO, 7 bit */
#define DPU_TPC_DBG_0              0x0040
#define DPU_TPC_DBG_1              0x0044
#define DPU_TPC_DBG_2              0x0048
#define DPU_TPC_DBG_3              0x004c
#define DPU_TPC_DBG_4              0x0050
#define DPU_TPC_DBG_5              0x0054
#define DPU_TPC_DBG_6              0x0058
#define DPU_TPC_DBG_7              0x005c
#define DPU_TPC_DBG_8              0x0060
#define DPU_TPC_DBG_9              0x0064
#define DPU_TPC_DBG_10             0x0068
#define DPU_TPC_DBG_11             0x006c
#define DPU_TPC_DBG_12             0x0070
#define DPU_TPC_DBG_13             0x0074
#define DPU_TPC_DBG_14             0x0078
#define DPU_TPC_DBG_15             0x007c
#define DPU_TPC_DBG_17             0x0084
#define DPU_TPC_DBG_18             0x0088
#define DPU_TPC_DBG_19             0x008c
#define DPU_TPC_DBG_20             0x0090
#define DPU_TPC_DBG_21             0x0094
#define DPU_TPC_DBG_22             0x0098
#define DPU_TPC_DBG_23             0x009c



/**
  * @union       dpu_tpc_tpc_version_t
  * @address     0x0000
  * @brief       CRP soft reset
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32; /* ROV, reset: 0x00240926, ROV:\nread only value \n常为硬件版本号 */
    } reg;
} dpu_tpc_tpc_version_t;
/**
  * @union       dpu_tpc_cfg_0_t
  * @address     0x0004
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dyn_ckg_bypass             :  1; /* RW, reset: 0x1, 动态时钟门控屏蔽。0：允许动态门控；1：禁用动态门控 */
        unsigned int tpc_bw_counter_en          :  1; /* RW, reset: 0x0, TPC流量统计开关，高有效 */
        unsigned int tpc_bwc_static_r_en        :  1; /* RW, reset: 0x0, TPC静态读带宽流控开关，高有效 */
        unsigned int tpc_bwc_static_w_en        :  1; /* RW, reset: 0x0, TPC静态写带宽流控开关，高有效 */
        unsigned int tpc_bwc_dyn_r_en           :  1; /* RW, reset: 0x0, TPC动态读带宽流控开关，高有效 */
        unsigned int tpc_bwc_dyn_w_en           :  1; /* RW, reset: 0x0, TPC动态写带宽流控开关，高有效 */
        unsigned int tpc_count_outstanding_r_en :  1; /* RW, reset: 0x0, TPC 静态outstanding读流控功能开关，高有效 */
        unsigned int tpc_count_outstanding_w_en :  1; /* RW, reset: 0x0, TPC 静态outstanding写流控功能开关，高有效 */
        unsigned int tpc_dbg_en                 :  1; /* RW, reset: 0x0, tpc debug开关，高有效 */
        unsigned int tpc_count_ar_max           :  7; /* RW, reset: 0x00, 读outstanding限流阈值 */
        unsigned int tpc_count_aw_max           :  7; /* RW, reset: 0x00, 写outstanding限流阈值 */
        unsigned int scale                      :  3; /* RW, reset: 0x0, 仅用于带宽模式，用于调整非传输状态下的带宽余量更新周期：每2^scale个cycle更新一次，每次回升tgt*2^scale的带宽余量。 */
        unsigned int tpc_cfg_sync_en            :  1; /* RW, reset: 0x0, TPC配置开关，0表示tpc正常工作状态，1表示tpc正在修改配置，此时对于axi的命令全部透传。\n修改tpc配置的流程为：\n1、将此位置1，\n2、读取is_bypass寄存器值为1，确认此时tpc处于透传状态\n3、修改tpc配置值\n4、修改本bit为0，tpc会自动进行同步，并根据新配置进行工作 */
        unsigned int reserved_0                 :  5; /* NA, reserved */
    } reg;
} dpu_tpc_cfg_0_t;
/**
  * @union       dpu_tpc_cfg_1_t
  * @address     0x0008
  * @brief       TPC_CRG configure register \n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_dyn_qos0_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl0写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos1_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl1写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos2_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl2写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos3_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl3写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos4_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl4写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos5_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl5写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos6_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg_lvl6写操作调控目标 */
        unsigned int tpc_bwc_dyn_qos7_w_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl7写操作调控目标 */
    } reg;
} dpu_tpc_cfg_1_t;
/**
  * @union       dpu_tpc_cfg_3_t
  * @address     0x0010
  * @brief       TPC_CRG configure register \n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_dyn_qos0_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl0读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos1_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl1读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos2_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl2读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos3_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl3读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos4_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl4读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos5_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl5读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos6_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl6读操作调控目标 */
        unsigned int tpc_bwc_dyn_qos7_r_target :  4; /* RW, reset: 0x0, TPC动态限流urg-lvl7读操作调控目标 */
    } reg;
} dpu_tpc_cfg_3_t;
/**
  * @union       dpu_tpc_cfg_5_t
  * @address     0x0018
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_static_r_target : 10; /* RW, reset: 0x000, TPC静态限流读操作调控目标 */
        unsigned int tpc_bwc_static_w_target : 10; /* RW, reset: 0x000, TPC静态限流写操作调控目标 */
        unsigned int reserved_0              : 12; /* NA, reserved */
    } reg;
} dpu_tpc_cfg_5_t;
/**
  * @union       dpu_tpc_cfg_6_t
  * @address     0x001c
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_bwc_r_sat : 16; /* RW, reset: 0x0000, TPC静态或动态限流读操作饱和容限 */
        unsigned int tpc_bwc_w_sat : 16; /* RW, reset: 0x0000, TPC静态或动态限流写操作饱和容限 */
    } reg;
} dpu_tpc_cfg_6_t;
/**
  * @union       dpu_tpc_cfg_7_t
  * @address     0x0020
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_0_w :  4; /* RW, reset: 0x0, TPC qos0映射值，写 */
        unsigned int tpc_qos_1_w :  4; /* RW, reset: 0x0, TPC qos1映射值，写 */
        unsigned int tpc_qos_2_w :  4; /* RW, reset: 0x0, TPC qos2映射值，写 */
        unsigned int tpc_qos_3_w :  4; /* RW, reset: 0x0, TPC qos3映射值，写 */
        unsigned int tpc_qos_4_w :  4; /* RW, reset: 0x0, TPC qos4映射值，写 */
        unsigned int tpc_qos_5_w :  4; /* RW, reset: 0x0, TPC qos5映射值，写 */
        unsigned int tpc_qos_6_w :  4; /* RW, reset: 0x0, TPC qos6映射值，写 */
        unsigned int tpc_qos_7_w :  4; /* RW, reset: 0x0, TPC qos7映射值，写 */
    } reg;
} dpu_tpc_cfg_7_t;
/**
  * @union       dpu_tpc_cfg_8_t
  * @address     0x0024
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_8_w  :  4; /* RW, reset: 0x0, TPC qos8映射值，写 */
        unsigned int tpc_qos_9_w  :  4; /* RW, reset: 0x0, TPC qos9映射值，写 */
        unsigned int tpc_qos_10_w :  4; /* RW, reset: 0x0, TPC qos10映射值，写 */
        unsigned int tpc_qos_11_w :  4; /* RW, reset: 0x0, TPC qos11映射值，写 */
        unsigned int tpc_qos_12_w :  4; /* RW, reset: 0x0, TPC qos12映射值，写 */
        unsigned int tpc_qos_13_w :  4; /* RW, reset: 0x0, TPC qos13映射值，写 */
        unsigned int tpc_qos_14_w :  4; /* RW, reset: 0x0, TPC qos14映射值，写 */
        unsigned int tpc_qos_15_w :  4; /* RW, reset: 0x0, TPC qos15映射值，写 */
    } reg;
} dpu_tpc_cfg_8_t;
/**
  * @union       dpu_tpc_cfg_2_t
  * @address     0x0028
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_0_r :  4; /* RW, reset: 0x0, TPC qos0映射值，读 */
        unsigned int tpc_qos_1_r :  4; /* RW, reset: 0x0, TPC qos1映射值，读 */
        unsigned int tpc_qos_2_r :  4; /* RW, reset: 0x0, TPC qos2映射值，读 */
        unsigned int tpc_qos_3_r :  4; /* RW, reset: 0x0, TPC qos3映射值，读 */
        unsigned int tpc_qos_4_r :  4; /* RW, reset: 0x0, TPC qos4映射值，读 */
        unsigned int tpc_qos_5_r :  4; /* RW, reset: 0x0, TPC qos5映射值，读 */
        unsigned int tpc_qos_6_r :  4; /* RW, reset: 0x0, TPC qos6映射值，读 */
        unsigned int tpc_qos_7_r :  4; /* RW, reset: 0x0, TPC qos7映射值，读 */
    } reg;
} dpu_tpc_cfg_2_t;
/**
  * @union       dpu_tpc_cfg_4_t
  * @address     0x002c
  * @brief       TPC_CRG configure register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_qos_8_r  :  4; /* RW, reset: 0x0, TPC qos8映射值，读 */
        unsigned int tpc_qos_9_r  :  4; /* RW, reset: 0x0, TPC qos9映射值，读 */
        unsigned int tpc_qos_10_r :  4; /* RW, reset: 0x0, TPC qos10映射值，读 */
        unsigned int tpc_qos_11_r :  4; /* RW, reset: 0x0, TPC qos11映射值，读 */
        unsigned int tpc_qos_12_r :  4; /* RW, reset: 0x0, TPC qos12映射值，读 */
        unsigned int tpc_qos_13_r :  4; /* RW, reset: 0x0, TPC qos13映射值，读 */
        unsigned int tpc_qos_14_r :  4; /* RW, reset: 0x0, TPC qos14映射值，读 */
        unsigned int tpc_qos_15_r :  4; /* RW, reset: 0x0, TPC qos15映射值，读 */
    } reg;
} dpu_tpc_cfg_4_t;
/**
  * @union       dpu_tpc_status_0_t
  * @address     0x0030
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_w_byte_counter_all : 32; /* RO, reset: 0x00000000, TPC写byte数据量统计值，仅用于dpu统计，tpc_bw_counter_en为1时才会统计 */
    } reg;
} dpu_tpc_status_0_t;
/**
  * @union       dpu_tpc_status_1_t
  * @address     0x0034
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_r_byte_counter_all : 32; /* RO, reset: 0x00000000, TPC读byte数据量统计值，仅用于dpu统计，tpc_bw_counter_en为1时才会统计 */
    } reg;
} dpu_tpc_status_1_t;
/**
  * @union       dpu_tpc_status_2_t
  * @address     0x0038
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_cycle_counter_all : 32; /* RO, reset: 0x00000000, TPC cycle统计值，仅用于dpu统计，tpc_bw_counter_en为1时才会统计 */
    } reg;
} dpu_tpc_status_2_t;
/**
  * @union       dpu_tpc_status_3_t
  * @address     0x003c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int active_ar        :  1; /* RO, reset: 0x0, 上游存在有效读命令，可在挂死时读取 */
        unsigned int active_aw        :  1; /* RO, reset: 0x0, 上游存在有效写命令，可在挂死时读取 */
        unsigned int sta_ost_ar_block :  1; /* RO, reset: 0x0, 静态读ost流控生效，可在挂死时读取 */
        unsigned int sta_ost_aw_block :  1; /* RO, reset: 0x0, 静态写ost流控生效，可在挂死时读取 */
        unsigned int sta_bw_ar_block  :  1; /* RO, reset: 0x0, 静态读带宽流控生效，可在挂死时读取 */
        unsigned int sta_bw_aw_block  :  1; /* RO, reset: 0x0, 静态写带宽流控生效，可在挂死时读取 */
        unsigned int dyn_ar_block     :  1; /* RO, reset: 0x0, 动态读流控生效，可在挂死时读取 */
        unsigned int dyn_aw_block     :  1; /* RO, reset: 0x0, 动态写流控生效，可在挂死时读取 */
        unsigned int is_bypass        :  1; /* RO, reset: 0x0, tpc正在配置，此时tpc所有功能都不生效 */
        unsigned int reserved_0       :  1; /* NA, Reserved */
        unsigned int arqos            :  4; /* RO, reset: 0x0, 收到的读qos和push最大值，可在挂死时读取 */
        unsigned int awqos            :  4; /* RO, reset: 0x0, 收到的写qos和push最大值，可在挂死时读取 */
        unsigned int sys_urg_lvl      :  7; /* RO, reset: 0x00, 当前系统的urg-lvl，当不支持动态流控时，不统计此值，默认为0，可在挂死时读取 */
        unsigned int reserved_1       :  7; /* NA, reserved */
    } reg;
} dpu_tpc_status_3_t;
/**
  * @union       dpu_tpc_dbg_0_t
  * @address     0x0040
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos0   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为0命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_0_t;
/**
  * @union       dpu_tpc_dbg_1_t
  * @address     0x0044
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos1   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为1命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_1_t;
/**
  * @union       dpu_tpc_dbg_2_t
  * @address     0x0048
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos2   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为2命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_2_t;
/**
  * @union       dpu_tpc_dbg_3_t
  * @address     0x004c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos3   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为3命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_3_t;
/**
  * @union       dpu_tpc_dbg_4_t
  * @address     0x0050
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos4   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为4命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_4_t;
/**
  * @union       dpu_tpc_dbg_5_t
  * @address     0x0054
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos5   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为5命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_5_t;
/**
  * @union       dpu_tpc_dbg_6_t
  * @address     0x0058
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos6   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为6命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_6_t;
/**
  * @union       dpu_tpc_dbg_7_t
  * @address     0x005c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos7   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为7命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_7_t;
/**
  * @union       dpu_tpc_dbg_8_t
  * @address     0x0060
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos8   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为8命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_8_t;
/**
  * @union       dpu_tpc_dbg_9_t
  * @address     0x0064
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos9   : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为9命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_9_t;
/**
  * @union       dpu_tpc_dbg_10_t
  * @address     0x0068
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos10  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为10命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_10_t;
/**
  * @union       dpu_tpc_dbg_11_t
  * @address     0x006c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos11  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为11命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_11_t;
/**
  * @union       dpu_tpc_dbg_12_t
  * @address     0x0070
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos12  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为12命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_12_t;
/**
  * @union       dpu_tpc_dbg_13_t
  * @address     0x0074
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos13  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为13命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_13_t;
/**
  * @union       dpu_tpc_dbg_14_t
  * @address     0x0078
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos14  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为14命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_14_t;
/**
  * @union       dpu_tpc_dbg_15_t
  * @address     0x007c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_qos15  : 32; /* RO, reset: 0x00000000, tpc下发的qos和push最大为15命令个数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_15_t;
/**
  * @union       dpu_tpc_dbg_17_t
  * @address     0x0084
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg1 : 32; /* RO, reset: 0x00000000, 在urg-lvl1档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_17_t;
/**
  * @union       dpu_tpc_dbg_18_t
  * @address     0x0088
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg2 : 32; /* RO, reset: 0x00000000, 在urg-lvl2档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_18_t;
/**
  * @union       dpu_tpc_dbg_19_t
  * @address     0x008c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg3 : 32; /* RO, reset: 0x00000000, 在urg-lvl3档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_19_t;
/**
  * @union       dpu_tpc_dbg_20_t
  * @address     0x0090
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg4 : 32; /* RO, reset: 0x00000000, 在urg-lvl4档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_20_t;
/**
  * @union       dpu_tpc_dbg_21_t
  * @address     0x0094
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg5 : 32; /* RO, reset: 0x00000000, 在urg-lvl5档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_21_t;
/**
  * @union       dpu_tpc_dbg_22_t
  * @address     0x0098
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg6 : 32; /* RO, reset: 0x00000000, 在urg-lvl6档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_22_t;
/**
  * @union       dpu_tpc_dbg_23_t
  * @address     0x009c
  * @brief       SYS_CRG status register\n_BUNDLE_
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int block_urg7 : 32; /* RO, reset: 0x00000000, 在urg-lvl7档位下，触发tpc流控的周期数，可在tpc_dbg_en从1改为0后读取 */
    } reg;
} dpu_tpc_dbg_23_t;

struct dpu_hw_tpc_status {
  dpu_tpc_status_0_t sts0;
  dpu_tpc_status_1_t sts1;
  dpu_tpc_status_2_t sts2;
  dpu_tpc_status_3_t sts3;
};

struct dpu_hw_tpc_cfg {
  dpu_tpc_cfg_0_t cfg_0;
  dpu_tpc_cfg_2_t cfg_2;
  dpu_tpc_cfg_4_t cfg_4;
  dpu_tpc_cfg_5_t cfg_5;
  dpu_tpc_cfg_6_t cfg_6;
  dpu_tpc_cfg_7_t cfg_7;
  dpu_tpc_cfg_8_t cfg_8;
};

struct dpu_hw_tpc_config {
  dpu_tpc_tpc_version_t common;

  struct dpu_hw_tpc_status status;
  struct dpu_hw_tpc_cfg cfg;

  dpu_tpc_dbg_0_t cmd_qos_debug[16];
  dpu_tpc_dbg_16_t block_urg_debug[8];
};
#endif /* __DPU_TPC_REGIF_H__ */
