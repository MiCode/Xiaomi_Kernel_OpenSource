/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.

Description: head file for trng
 */

#ifndef trng_REGIF_H
#define trng_REGIF_H

#define TRNG_VERSION                     0x0000
#define TRNG_FRO_ENABLE                  0x0004
#define TRNG_FRO_TESTIN                  0x0008
#define TRNG_FRO_SELECT                  0x000c
#define TRNG_FRO_SELECT_FRO_SELECT_SHIFT                          0
#define TRNG_FRO_SELECT_FRO_SELECT_MASK                           0x0000001f
#define TRNG_FRO_OUT_ENABLE              0x0010
#define TRNG_FRO_OUT_ENABLE_FRO_OUT_ENABLE_SHIFT                  0
#define TRNG_FRO_OUT_ENABLE_FRO_OUT_ENABLE_MASK                   0x00000001
#define TRNG_FRO_DIV_VALUE               0x0014
#define TRNG_FRO_DIV_VALUE_FRO_DIV_VALUE_SHIFT                    0
#define TRNG_FRO_DIV_VALUE_FRO_DIV_VALUE_MASK                     0x000000ff
#define TRNG_FIFO_STATUE                 0x0018
#define TRNG_FIFO_STATUE_FIFO_EMPTY_FLAG_SHIFT                    0
#define TRNG_FIFO_STATUE_FIFO_EMPTY_FLAG_MASK                     0x00000001
#define TRNG_FIFO_STATUE_FIFO_AE_SHIFT                            1
#define TRNG_FIFO_STATUE_FIFO_AE_MASK                             0x00000002
#define TRNG_FIFO_STATUE_FIFO_FULL_FLAG_SHIFT                     2
#define TRNG_FIFO_STATUE_FIFO_FULL_FLAG_MASK                      0x00000004
#define TRNG_FIFO_STATUE_FIFO_AF_SHIFT                            3
#define TRNG_FIFO_STATUE_FIFO_AF_MASK                             0x00000008
#define TRNG_FIFO_STATUE_FIFO_ERR_STATUS_SHIFT                    4
#define TRNG_FIFO_STATUE_FIFO_ERR_STATUS_MASK                     0x00000030
#define TRNG_FIFO_STATUE_FIFO_WATER_LINE_SHIFT                    6
#define TRNG_FIFO_STATUE_FIFO_WATER_LINE_MASK                     0x00003fc0
#define TRNG_FIFO_STATUE_FIFO_CLEAR_SHIFT                         14
#define TRNG_FIFO_STATUE_FIFO_CLEAR_MASK                          0x00004000
#define TRNG_FIFO_OUTMODE_SEL            0x001c
#define TRNG_FIFO_OUTMODE_SEL_FIFO_OUTMODE_SEL_SHIFT              0
#define TRNG_FIFO_OUTMODE_SEL_FIFO_OUTMODE_SEL_MASK               0x00000003
#define TRNG_SOFT_FIFO_REN               0x0020
#define TRNG_SOFT_FIFO_REN_SOFT_FIFO_REN_SHIFT                    0
#define TRNG_FIFO_RDATA2SOFT             0x0024
#define TRNG_PRE_BYPASS                  0x0028
#define TRNG_PRE_BYPASS_PRE_BYPASS_SHIFT                          0
#define TRNG_PRE_BYPASS_PRE_BYPASS_MASK                           0x00000001
#define TRNG_HASH_CYCLE_NUM              0x002c
#define TRNG_HASH_CYCLE_NUM_HASH_CYCLE_NUM_SHIFT                  0
#define TRNG_HASH_CYCLE_NUM_HASH_CYCLE_NUM_MASK                   0x0000000f
#define TRNG_HT_START                    0x0100
#define TRNG_HT_START_HT_START_SHIFT                              0
#define TRNG_HT_EN_CONTROL               0x0104
#define TRNG_HT_EN_CONTROL_REPCNT_EN_SHIFT                        0
#define TRNG_HT_EN_CONTROL_REPCNT_EN_MASK                         0x00000001
#define TRNG_HT_EN_CONTROL_ADAPT_PROP_EN_SHIFT                    1
#define TRNG_HT_EN_CONTROL_ADAPT_PROP_EN_MASK                     0x00000002
#define TRNG_HT_EN_CONTROL_INVALID_EN_SHIFT                       2
#define TRNG_HT_EN_CONTROL_INVALID_EN_MASK                        0x00000004
#define TRNG_HT_EN_CONTROL_MONOBIT_EN_SHIFT                       3
#define TRNG_HT_EN_CONTROL_MONOBIT_EN_MASK                        0x00000008
#define TRNG_HT_EN_CONTROL_RUNS_EN_SHIFT                          4
#define TRNG_HT_EN_CONTROL_RUNS_EN_MASK                           0x00000010
#define TRNG_HT_EN_CONTROL_POKER_M4_EN_SHIFT                      5
#define TRNG_HT_EN_CONTROL_POKER_M4_EN_MASK                       0x00000020
#define TRNG_HT_EN_CONTROL_POST_KAT_EN_SHIFT                      6
#define TRNG_HT_EN_CONTROL_POST_KAT_EN_MASK                       0x00000040
#define TRNG_HT_EN_CONTROL_PRE_KAT_EN_SHIFT                       7
#define TRNG_HT_EN_CONTROL_PRE_KAT_EN_MASK                        0x00000080
#define TRNG_HT_THRESHOLD0               0x0114
#define TRNG_HT_THRESHOLD0_REPT_CUTOFF_SHIFT                      0
#define TRNG_HT_THRESHOLD0_REPT_CUTOFF_MASK                       0x000003ff
#define TRNG_HT_THRESHOLD0_ADAPT_CUTOFF_SHIFT                     10
#define TRNG_HT_THRESHOLD0_ADAPT_CUTOFF_MASK                      0x000ffc00
#define TRNG_HT_THRESHOLD1               0x0118
#define TRNG_HT_THRESHOLD1_MONOBIT_LOWBOUND_SHIFT                 0
#define TRNG_HT_THRESHOLD1_MONOBIT_LOWBOUND_MASK                  0x00007fff
#define TRNG_HT_THRESHOLD1_MONOBIT_UPPERBOUND_SHIFT               15
#define TRNG_HT_THRESHOLD1_MONOBIT_UPPERBOUND_MASK                0x3fff8000
#define TRNG_HT_THRESHOLD2               0x011c
#define TRNG_HT_THRESHOLD2_RUNS_LOWBOUND_SHIFT                    0
#define TRNG_HT_THRESHOLD2_RUNS_LOWBOUND_MASK                     0x0000ffff
#define TRNG_HT_THRESHOLD2_RUNS_UPPERBOUND_SHIFT                  16
#define TRNG_HT_THRESHOLD2_RUNS_UPPERBOUND_MASK                   0xffff0000
#define TRNG_HT_THRESHOLD3               0x0120
#define TRNG_HT_THRESHOLD3_POKER_UPPERBOUND_SHIFT                 0
#define TRNG_HT_THRESHOLD3_POKER_UPPERBOUND_MASK                  0x03ffffff
#define TRNG_DBG_STCONT_FLAG             0x0124
#define TRNG_DBG_STCONT_FLAG_DBG_STCONT_FLAG_SHIFT                0
#define TRNG_DBG_STCONT_FLAG_DBG_STCONT_FLAG_MASK                 0x00000001
#define TRNG_INTR_CLR                    0x0128
#define TRNG_INTR_CLR_INTR_CLR_SHIFT                              0
#define TRNG_INTR_MASK                   0x012c
#define TRNG_INTR_MASK_INTR_MASK_SHIFT                            0
#define TRNG_INTR_MASK_INTR_MASK_MASK                             0x00000fff
#define TRNG_INTR_ORI_STATUS             0x0130
#define TRNG_INTR_ORI_STATUS_INTR_ORI_STATUS_SHIFT                0
#define TRNG_INTR_ORI_STATUS_INTR_ORI_STATUS_MASK                 0x00000fff
#define TRNG_INTR_MASKED_STATUS          0x0134
#define TRNG_INTR_MASKED_STATUS_INTR_MASKED_STATUS_SHIFT          0
#define TRNG_INTR_MASKED_STATUS_INTR_MASKED_STATUS_MASK           0x00000fff
#define TRNG_INIT                        0x0138
#define TRNG_INIT_INIT_SHIFT                                      0
#define TRNG_INIT_INIT_MASK                                       0x00000001
#define TRNG_DRBG_BYPASS                 0x0204
#define TRNG_DRBG_BYPASS_DRBG_BYPASS_SHIFT                        0
#define TRNG_DRBG_BYPASS_DRBG_BYPASS_MASK                         0x00000001
#define TRNG_PERSONAL_STR0               0x0208
#define TRNG_PERSONAL_STR1               0x020c
#define TRNG_PERSONAL_STR2               0x0210
#define TRNG_PERSONAL_STR3               0x0214
#define TRNG_PERSONAL_STR4               0x0218
#define TRNG_PERSONAL_STR5               0x021c
#define TRNG_PERSONAL_STR6               0x0220
#define TRNG_PERSONAL_STR7               0x0224
#define TRNG_PERSONAL_STR8               0x0228
#define TRNG_PERSONAL_STR9               0x022c
#define TRNG_PERSONAL_STR10              0x0230
#define TRNG_PERSONAL_STR11              0x0234
#define TRNG_ADDITIONAL_DATA0            0x0238
#define TRNG_ADDITIONAL_DATA1            0x023c
#define TRNG_ADDITIONAL_DATA2            0x0240
#define TRNG_ADDITIONAL_DATA3            0x0244
#define TRNG_ADDITIONAL_DATA4            0x0248
#define TRNG_ADDITIONAL_DATA5            0x024c
#define TRNG_ADDITIONAL_DATA6            0x0250
#define TRNG_ADDITIONAL_DATA7            0x0254
#define TRNG_ADDITIONAL_DATA8            0x0258
#define TRNG_ADDITIONAL_DATA9            0x025c
#define TRNG_ADDITIONAL_DATA10           0x0260
#define TRNG_ADDITIONAL_DATA11           0x0264
#define TRNG_RESEED_COUNTER              0x0268
#define TRNG_RESEED_COUNTER_RESEED_COUNTER_SHIFT                  0
#define TRNG_RESEED_COUNTER_RESEED_COUNTER_MASK                   0x0001ffff
#define TRNG_UNINIT_REQ                  0x026c
#define TRNG_UNINIT_REQ_UNINIT_REQ_SHIFT                          0
#define TRNG_UNINIT_REQ_UNINIT_REQ_MASK                           0x00000001
#define TRNG_UNINIT_FLAG                 0x0270
#define TRNG_UNINIT_FLAG_UNINIT_FLAG_SHIFT                        0
#define TRNG_UNINIT_FLAG_UNINIT_FLAG_MASK                         0x00000001
#define TRNG_CONT_RESEED_EN              0x0274
#define TRNG_CONT_RESEED_EN_CONT_RESEED_EN_SHIFT                  0
#define TRNG_CONT_RESEED_EN_CONT_RESEED_EN_MASK                   0x00000001
#define TRNG_IPV_AES_NUM                 0x0278
#define TRNG_IPV_AES_NUM_IPV_AES_NUM_SHIFT                        0
#define TRNG_IPV_AES_NUM_IPV_AES_NUM_MASK                         0x0000001f
#define TRNG_LFSR_DATA                   0x027c
#define TRNG_SOFT_DIST_ACK               0x0284
#define TRNG_SOFT_DIST_ACK_SOFT_DIST_ACK_SHIFT                    0
#define TRNG_SOFT_DIST_READY             0x0288
#define TRNG_SOFT_DIST_READY_SOFT_DIST_READY_SHIFT                0
#define TRNG_SOFT_DIST_READY_SOFT_DIST_READY_MASK                 0x00000001
#define TRNG_SOFT_DIST_DATA0             0x028c
#define TRNG_SOFT_DIST_DATA1             0x0290
#define TRNG_SOFT_DIST_DATA2             0x0294
#define TRNG_SOFT_DIST_DATA3             0x0298
#define TRNG_TEST_SEL                    0x029c
#define TRNG_TEST_SEL_TEST_SEL_SHIFT                              0
#define TRNG_TEST_SEL_TEST_SEL_MASK                               0x00000007
#define TRNG_DEBUG0                      0x02a0
#define TRNG_DEBUG1                      0x02a4
#define TRNG_DEBUG2                      0x02a8
#define TRNG_DEBUG3                      0x02ac
#define TRNG_DEBUG4                      0x02b0
#define TRNG_REGFILE_CGBYPASS            0x02b4
#define TRNG_REGFILE_CGBYPASS_REGFILE_CGBYPASS_SHIFT              0
#define TRNG_REGFILE_CGBYPASS_REGFILE_CGBYPASS_MASK               0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_version : 32;
    } reg;
} trng_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fro_enable : 32;
    } reg;
} trng_fro_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fro_testin : 32;
    } reg;
} trng_fro_testin_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fro_select :  5;
        unsigned int reserved_0      : 27;
    } reg;
} trng_fro_select_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fro_out_enable :  1;
        unsigned int reserved_0          : 31;
    } reg;
} trng_fro_out_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fro_div_value :  8;
        unsigned int reserved_0         : 24;
    } reg;
} trng_fro_div_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fifo_empty_flag :  1;
        unsigned int trng_fifo_ae         :  1;
        unsigned int trng_fifo_full_flag  :  1;
        unsigned int trng_fifo_af         :  1;
        unsigned int trng_fifo_err_status :  2;
        unsigned int trng_fifo_water_line :  8;
        unsigned int trng_fifo_clear      :  1;
        unsigned int reserved_0           : 17;
    } reg;
} trng_fifo_statue_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fifo_outmode_sel :  2;
        unsigned int reserved_0            : 30;
    } reg;
} trng_fifo_outmode_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_fifo_ren :  1;
        unsigned int reserved_0         : 31;
    } reg;
} trng_soft_fifo_ren_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_fifo_rdata2soft : 32;
    } reg;
} trng_fifo_rdata2soft_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_pre_bypass :  1;
        unsigned int reserved_0      : 31;
    } reg;
} trng_pre_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_hash_cycle_num :  4;
        unsigned int reserved_0          : 28;
    } reg;
} trng_hash_cycle_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_ht_start :  1;
        unsigned int reserved_0    : 31;
    } reg;
} trng_ht_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_repcnt_en     :  1;
        unsigned int trng_adapt_prop_en :  1;
        unsigned int trng_invalid_en    :  1;
        unsigned int trng_monobit_en    :  1;
        unsigned int trng_runs_en       :  1;
        unsigned int trng_poker_m4_en   :  1;
        unsigned int trng_post_kat_en   :  1;
        unsigned int trng_pre_kat_en    :  1;
        unsigned int reserved_0         : 24;
    } reg;
} trng_ht_en_control_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_rept_cutoff  : 10;
        unsigned int trng_adapt_cutoff : 10;
        unsigned int reserved_0        : 12;
    } reg;
} trng_ht_threshold0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_monobit_lowbound   : 15;
        unsigned int trng_monobit_upperbound : 15;
        unsigned int reserved_0              :  2;
    } reg;
} trng_ht_threshold1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_runs_lowbound   : 16;
        unsigned int trng_runs_upperbound : 16;
    } reg;
} trng_ht_threshold2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_poker_upperbound : 26;
        unsigned int reserved_0            :  6;
    } reg;
} trng_ht_threshold3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_dbg_stcont_flag :  1;
        unsigned int reserved_0           : 31;
    } reg;
} trng_dbg_stcont_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_intr_clr : 12;
        unsigned int reserved_0    : 20;
    } reg;
} trng_intr_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_intr_mask : 12;
        unsigned int reserved_0     : 20;
    } reg;
} trng_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_intr_ori_status : 12;
        unsigned int reserved_0           : 20;
    } reg;
} trng_intr_ori_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_intr_masked_status : 12;
        unsigned int reserved_0              : 20;
    } reg;
} trng_intr_masked_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_init  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} trng_init_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_drbg_bypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} trng_drbg_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str0 : 32;
    } reg;
} trng_personal_str0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str1 : 32;
    } reg;
} trng_personal_str1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str2 : 32;
    } reg;
} trng_personal_str2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str3 : 32;
    } reg;
} trng_personal_str3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str4 : 32;
    } reg;
} trng_personal_str4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str5 : 32;
    } reg;
} trng_personal_str5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str6 : 32;
    } reg;
} trng_personal_str6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str7 : 32;
    } reg;
} trng_personal_str7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str8 : 32;
    } reg;
} trng_personal_str8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str9 : 32;
    } reg;
} trng_personal_str9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str10 : 32;
    } reg;
} trng_personal_str10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_personal_str11 : 32;
    } reg;
} trng_personal_str11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data0 : 32;
    } reg;
} trng_additional_data0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data1 : 32;
    } reg;
} trng_additional_data1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data2 : 32;
    } reg;
} trng_additional_data2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data3 : 32;
    } reg;
} trng_additional_data3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data4 : 32;
    } reg;
} trng_additional_data4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data5 : 32;
    } reg;
} trng_additional_data5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data6 : 32;
    } reg;
} trng_additional_data6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data7 : 32;
    } reg;
} trng_additional_data7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data8 : 32;
    } reg;
} trng_additional_data8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data9 : 32;
    } reg;
} trng_additional_data9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data10 : 32;
    } reg;
} trng_additional_data10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_additional_data11 : 32;
    } reg;
} trng_additional_data11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_reseed_counter : 17;
        unsigned int reserved_0          : 15;
    } reg;
} trng_reseed_counter_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_uninit_req :  1;
        unsigned int reserved_0      : 31;
    } reg;
} trng_uninit_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_uninit_flag :  1;
        unsigned int reserved_0       : 31;
    } reg;
} trng_uninit_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_cont_reseed_en :  1;
        unsigned int reserved_0          : 31;
    } reg;
} trng_cont_reseed_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_ipv_aes_num :  5;
        unsigned int reserved_0       : 27;
    } reg;
} trng_ipv_aes_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_lfsr_data : 32;
    } reg;
} trng_lfsr_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_ack :  1;
        unsigned int reserved_0         : 31;
    } reg;
} trng_soft_dist_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_ready :  1;
        unsigned int reserved_0           : 31;
    } reg;
} trng_soft_dist_ready_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_data0 : 32;
    } reg;
} trng_soft_dist_data0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_data1 : 32;
    } reg;
} trng_soft_dist_data1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_data2 : 32;
    } reg;
} trng_soft_dist_data2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_soft_dist_data3 : 32;
    } reg;
} trng_soft_dist_data3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_test_sel :  3;
        unsigned int reserved_0    : 29;
    } reg;
} trng_test_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_debug0 : 32;
    } reg;
} trng_debug0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_debug1 : 32;
    } reg;
} trng_debug1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_debug2 : 32;
    } reg;
} trng_debug2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_debug3 : 32;
    } reg;
} trng_debug3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trng_debug4 : 32;
    } reg;
} trng_debug4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int regfile_cgbypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} trng_regfile_cgbypass_t;

#endif
