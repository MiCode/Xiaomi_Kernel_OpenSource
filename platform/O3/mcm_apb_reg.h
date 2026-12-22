/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for mcm_apb_reg
 *
 */

#ifndef __MCM_APB_REG_REGIF_H__
#define __MCM_APB_REG_REGIF_H__

#define MCM_APB_REG_MCM_ALLOC_CNT_P0                    0x0000
#define MCM_APB_REG_MCM_ALLOC_CNT_P0_MCM_ALLOCATED_CNT_P0_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P0_MCM_ALLOCATED_CNT_P0_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P1                    0x0004
#define MCM_APB_REG_MCM_ALLOC_CNT_P1_MCM_ALLOCATED_CNT_P1_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P1_MCM_ALLOCATED_CNT_P1_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P2                    0x0008
#define MCM_APB_REG_MCM_ALLOC_CNT_P2_MCM_ALLOCATED_CNT_P2_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P2_MCM_ALLOCATED_CNT_P2_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P3                    0x000c
#define MCM_APB_REG_MCM_ALLOC_CNT_P3_MCM_ALLOCATED_CNT_P3_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P3_MCM_ALLOCATED_CNT_P3_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P4                    0x0010
#define MCM_APB_REG_MCM_ALLOC_CNT_P4_MCM_ALLOCATED_CNT_P4_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P4_MCM_ALLOCATED_CNT_P4_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P5                    0x0014
#define MCM_APB_REG_MCM_ALLOC_CNT_P5_MCM_ALLOCATED_CNT_P5_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P5_MCM_ALLOCATED_CNT_P5_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P6                    0x0018
#define MCM_APB_REG_MCM_ALLOC_CNT_P6_MCM_ALLOCATED_CNT_P6_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P6_MCM_ALLOCATED_CNT_P6_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P7                    0x001c
#define MCM_APB_REG_MCM_ALLOC_CNT_P7_MCM_ALLOCATED_CNT_P7_SHIFT                 0
#define MCM_APB_REG_MCM_ALLOC_CNT_P7_MCM_ALLOCATED_CNT_P7_MASK                  0x0001ffff
#define MCM_APB_REG_MCM_MON_AVG_ALLOC_CNT_0             0x0020
#define MCM_APB_REG_MCM_MON_AVG_ALLOC_CNT_1             0x0024
#define MCM_APB_REG_MCM_MON_AVG_ALLOC_CNT_2             0x0028
#define MCM_APB_REG_MCM_MON_AVG_ALLOC_CNT_3             0x002c
#define MCM_APB_REG_MCM_MON_AVG_ALLOC_CNT_4             0x0030
#define MCM_APB_REG_MCM_MON_CFG_APB                     0x0034
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP0_PARTID_SHIFT               0
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP0_PARTID_MASK                0x00000007
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP0_ENABLE_SHIFT               3
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP0_ENABLE_MASK                0x00000008
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP1_PARTID_SHIFT               4
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP1_PARTID_MASK                0x00000070
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP1_ENABLE_SHIFT               7
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP1_ENABLE_MASK                0x00000080
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP2_PARTID_SHIFT               8
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP2_PARTID_MASK                0x00000700
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP2_ENABLE_SHIFT               11
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP2_ENABLE_MASK                0x00000800
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP3_PARTID_SHIFT               12
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP3_PARTID_MASK                0x00007000
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP3_ENABLE_SHIFT               15
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP3_ENABLE_MASK                0x00008000
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP4_PARTID_SHIFT               16
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP4_PARTID_MASK                0x00070000
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP4_ENABLE_SHIFT               19
#define MCM_APB_REG_MCM_MON_CFG_APB_MCM_MON_APB_GRP4_ENABLE_MASK                0x00080000
#define MCM_APB_REG_MCM_FULLRET_CTRL_BYPASS             0x0038
#define MCM_APB_REG_MCM_FULLRET_CTRL_BYPASS_MCM_FULLRET_CTRL_BYPASS_SHIFT       0
#define MCM_APB_REG_MCM_FULLRET_CTRL_BYPASS_MCM_FULLRET_CTRL_BYPASS_MASK        0x00000003
#define MCM_APB_REG_MCM_ALLOC_CNT_P0_WR                 0x0040
#define MCM_APB_REG_MCM_ALLOC_CNT_P0_WR_MCM_ALLOCATED_CNT_P0_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P0_WR_MCM_ALLOCATED_CNT_P0_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P1_WR                 0x0044
#define MCM_APB_REG_MCM_ALLOC_CNT_P1_WR_MCM_ALLOCATED_CNT_P1_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P1_WR_MCM_ALLOCATED_CNT_P1_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P2_WR                 0x0048
#define MCM_APB_REG_MCM_ALLOC_CNT_P2_WR_MCM_ALLOCATED_CNT_P2_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P2_WR_MCM_ALLOCATED_CNT_P2_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P3_WR                 0x004c
#define MCM_APB_REG_MCM_ALLOC_CNT_P3_WR_MCM_ALLOCATED_CNT_P3_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P3_WR_MCM_ALLOCATED_CNT_P3_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P4_WR                 0x0050
#define MCM_APB_REG_MCM_ALLOC_CNT_P4_WR_MCM_ALLOCATED_CNT_P4_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P4_WR_MCM_ALLOCATED_CNT_P4_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P5_WR                 0x0054
#define MCM_APB_REG_MCM_ALLOC_CNT_P5_WR_MCM_ALLOCATED_CNT_P5_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P5_WR_MCM_ALLOCATED_CNT_P5_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P6_WR                 0x0058
#define MCM_APB_REG_MCM_ALLOC_CNT_P6_WR_MCM_ALLOCATED_CNT_P6_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P6_WR_MCM_ALLOCATED_CNT_P6_WR_MASK            0x0001ffff
#define MCM_APB_REG_MCM_ALLOC_CNT_P7_WR                 0x005c
#define MCM_APB_REG_MCM_ALLOC_CNT_P7_WR_MCM_ALLOCATED_CNT_P7_WR_SHIFT           0
#define MCM_APB_REG_MCM_ALLOC_CNT_P7_WR_MCM_ALLOCATED_CNT_P7_WR_MASK            0x0001ffff
#define MCM_APB_REG_PMU_PARTID_FILTER                   0x0060
#define MCM_APB_REG_PMU_PARTID_FILTER_RF_PMU_PARTID_FILTER_SHIFT                0
#define MCM_APB_REG_PMU_PARTID_FILTER_RF_PMU_PARTID_FILTER_MASK                 0x00ffffff
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT                 0x0064
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_LOWER_SHIFT                  0
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_LOWER_MASK                   0x0000003f
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_UPPER_SHIFT                  8
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_UPPER_MASK                   0x00003f00
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_DYN_RSVBUF_MODE_SHIFT               16
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_DYN_RSVBUF_MODE_MASK                0x00030000
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_PCRDGNT_HQ_FRIST_AGGR_SHIFT         28
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_PCRDGNT_HQ_FRIST_AGGR_MASK          0x10000000
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_PCRDGNT_HQ_FRIST_EN_SHIFT           29
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_PCRDGNT_HQ_FRIST_EN_MASK            0x20000000
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_DYN_RSVBUF_EN_SHIFT                 30
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_DYN_RSVBUF_EN_MASK                  0x40000000
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_EN_SHIFT                     31
#define MCM_APB_REG_MCM_CFG0_HQ_LOADLAT_CFG_RSVBUF_EN_MASK                      0x80000000
#define MCM_APB_REG_MCM_CFG1_HQ_LOADLAT                 0x0068
#define MCM_APB_REG_MCM_CFG1_HQ_LOADLAT_CFG_HIGH_QOS_VEC_SHIFT                  0
#define MCM_APB_REG_MCM_CFG1_HQ_LOADLAT_CFG_HIGH_QOS_VEC_MASK                   0x0000ffff
#define MCM_APB_REG_MCM_CFG_EVT_CFG                     0x006c
#define MCM_APB_REG_MCM_CFG_EVT_CFG_MCM_REG_ACC_CLR_SHIFT                       0
#define MCM_APB_REG_MCM_CFG_EVT_CFG_MCM_REG_ACC_EN_SHIFT                        30
#define MCM_APB_REG_MCM_CFG_EVT_CFG_MCM_REG_ACC_EN_MASK                         0xc0000000
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0                0x0070
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_NUM_RSVBUF0_SHIFT              0
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_NUM_RSVBUF0_MASK               0x0000003f
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_INT_RETRY_HQ_CNT0_SHIFT        6
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_INT_RETRY_HQ_CNT0_MASK         0x00007fc0
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_INT_RETRY_CNT0_SHIFT           15
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_INT_RETRY_CNT0_MASK            0x00ff8000
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_TXNID_CNT0_SHIFT               24
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_0_MCM_REG_TXNID_CNT0_MASK                0x7f000000
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1                0x0074
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_NUM_RSVBUF1_SHIFT              0
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_NUM_RSVBUF1_MASK               0x0000003f
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_INT_RETRY_HQ_CNT1_SHIFT        6
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_INT_RETRY_HQ_CNT1_MASK         0x00007fc0
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_INT_RETRY_CNT1_SHIFT           15
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_INT_RETRY_CNT1_MASK            0x00ff8000
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_TXNID_CNT1_SHIFT               24
#define MCM_APB_REG_MCM_EVT_HQ_LOADLAT_1_MCM_REG_TXNID_CNT1_MASK                0x7f000000
#define MCM_APB_REG_MCM_EVT_ACC_LOADLAT_HQ_0            0x0078
#define MCM_APB_REG_MCM_EVT_ACC_LOADLAT_0               0x007c
#define MCM_APB_REG_MCM_EVT_ACC_LOADLAT_HQ_1            0x0080
#define MCM_APB_REG_MCM_EVT_ACC_LOADLAT_1               0x0084

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p0 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p1 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p2 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p3 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p4 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p5 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p6 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p7 : 17;
        unsigned int reserved_0           : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_avg_alloc_cnt_0 : 32;
    } reg;
} mcm_apb_reg_mcm_mon_avg_alloc_cnt_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_avg_alloc_cnt_1 : 32;
    } reg;
} mcm_apb_reg_mcm_mon_avg_alloc_cnt_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_avg_alloc_cnt_2 : 32;
    } reg;
} mcm_apb_reg_mcm_mon_avg_alloc_cnt_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_avg_alloc_cnt_3 : 32;
    } reg;
} mcm_apb_reg_mcm_mon_avg_alloc_cnt_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_avg_alloc_cnt_4 : 32;
    } reg;
} mcm_apb_reg_mcm_mon_avg_alloc_cnt_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_mon_apb_grp0_partid :  3;
        unsigned int mcm_mon_apb_grp0_enable :  1;
        unsigned int mcm_mon_apb_grp1_partid :  3;
        unsigned int mcm_mon_apb_grp1_enable :  1;
        unsigned int mcm_mon_apb_grp2_partid :  3;
        unsigned int mcm_mon_apb_grp2_enable :  1;
        unsigned int mcm_mon_apb_grp3_partid :  3;
        unsigned int mcm_mon_apb_grp3_enable :  1;
        unsigned int mcm_mon_apb_grp4_partid :  3;
        unsigned int mcm_mon_apb_grp4_enable :  1;
        unsigned int reserved_0              : 12;
    } reg;
} mcm_apb_reg_mcm_mon_cfg_apb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_fullret_ctrl_bypass :  2;
        unsigned int reserved_0              : 30;
    } reg;
} mcm_apb_reg_mcm_fullret_ctrl_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p0_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p0_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p1_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p1_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p2_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p2_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p3_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p3_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p4_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p4_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p5_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p5_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p6_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p6_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_allocated_cnt_p7_wr : 17;
        unsigned int reserved_0              : 15;
    } reg;
} mcm_apb_reg_mcm_alloc_cnt_p7_wr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_pmu_partid_filter : 24;
        unsigned int reserved_0           :  8;
    } reg;
} mcm_apb_reg_pmu_partid_filter_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_rsvbuf_lower          :  6;
        unsigned int reserved_0                :  2;
        unsigned int cfg_rsvbuf_upper          :  6;
        unsigned int reserved_1                :  2;
        unsigned int cfg_dyn_rsvbuf_mode       :  2;
        unsigned int reserved_2                : 10;
        unsigned int cfg_pcrdgnt_hq_frist_aggr :  1;
        unsigned int cfg_pcrdgnt_hq_frist_en   :  1;
        unsigned int cfg_dyn_rsvbuf_en         :  1;
        unsigned int cfg_rsvbuf_en             :  1;
    } reg;
} mcm_apb_reg_mcm_cfg0_hq_loadlat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_high_qos_vec : 16;
        unsigned int reserved_0       : 16;
    } reg;
} mcm_apb_reg_mcm_cfg1_hq_loadlat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_acc_clr :  1;
        unsigned int reserved_0      : 29;
        unsigned int mcm_reg_acc_en  :  2;
    } reg;
} mcm_apb_reg_mcm_cfg_evt_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_num_rsvbuf0       :  6;
        unsigned int mcm_reg_int_retry_hq_cnt0 :  9;
        unsigned int mcm_reg_int_retry_cnt0    :  9;
        unsigned int mcm_reg_txnid_cnt0        :  7;
        unsigned int reserved_0                :  1;
    } reg;
} mcm_apb_reg_mcm_evt_hq_loadlat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_num_rsvbuf1       :  6;
        unsigned int mcm_reg_int_retry_hq_cnt1 :  9;
        unsigned int mcm_reg_int_retry_cnt1    :  9;
        unsigned int mcm_reg_txnid_cnt1        :  7;
        unsigned int reserved_0                :  1;
    } reg;
} mcm_apb_reg_mcm_evt_hq_loadlat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_acc_int_retry_hq_cnt0 : 32;
    } reg;
} mcm_apb_reg_mcm_evt_acc_loadlat_hq_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_acc_int_retry_cnt0 : 32;
    } reg;
} mcm_apb_reg_mcm_evt_acc_loadlat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_acc_int_retry_hq_cnt1 : 32;
    } reg;
} mcm_apb_reg_mcm_evt_acc_loadlat_hq_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mcm_reg_acc_int_retry_cnt1 : 32;
    } reg;
} mcm_apb_reg_mcm_evt_acc_loadlat_1_t;

#endif
