/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for auxadc_ctrl
 *
 */

#ifndef __AUXADC_CTRL_REGIF_H__
#define __AUXADC_CTRL_REGIF_H__

#define AUXADC_CTRL_AUXADC_START_REG                      0x0400
#define AUXADC_CTRL_AUXADC_START_REG_SW_AUXADC_START_SHIFT                       0
#define AUXADC_CTRL_SETUP_REG                             0x0401
#define AUXADC_CTRL_SETUP_REG_SW_AUXADC_CHANNEL_SEL_SHIFT                        0
#define AUXADC_CTRL_SETUP_REG_SW_AUXADC_CHANNEL_SEL_MASK                         0x0000001f
#define AUXADC_CTRL_SETUP_REG_SW_MODE_SHIFT                                      5
#define AUXADC_CTRL_SETUP_REG_SW_MODE_MASK                                       0x00000020
#define AUXADC_CTRL_SETUP_REG_SW_AUXADC_EN_SHIFT                                 6
#define AUXADC_CTRL_SETUP_REG_SW_AUXADC_EN_MASK                                  0x00000040
#define AUXADC_CTRL_AUXADC_TIME_SETUP_REG                 0x0402
#define AUXADC_CTRL_AUXADC_TIME_SETUP_REG_SW_AUXADC_START_WAIT_SHIFT             0
#define AUXADC_CTRL_AUXADC_TIME_SETUP_REG_SW_AUXADC_START_WAIT_MASK              0x00000003
#define AUXADC_CTRL_AUXADC_TRANS_DATAL_REG                0x0403
#define AUXADC_CTRL_AUXADC_TRANS_DATAH_REG                0x0404
#define AUXADC_CTRL_AUXADC_TRANS_DATAH_REG_AUXADC_TRANS_DATA_11_8_SHIFT          0
#define AUXADC_CTRL_AUXADC_TRANS_DATAH_REG_AUXADC_TRANS_DATA_11_8_MASK           0x0000000f
#define AUXADC_CTRL_AUXADC_CHOP_DATA1L_REG                0x0405
#define AUXADC_CTRL_AUXADC_CHOP_DATA1H_REG                0x0406
#define AUXADC_CTRL_AUXADC_CHOP_DATA1H_REG_AUXADC_CHOP_DATA1_11_8_SHIFT          0
#define AUXADC_CTRL_AUXADC_CHOP_DATA1H_REG_AUXADC_CHOP_DATA1_11_8_MASK           0x0000000f
#define AUXADC_CTRL_AUXADC_CHOP_DATA2L_REG                0x0407
#define AUXADC_CTRL_AUXADC_CHOP_DATA2H_REG                0x0408
#define AUXADC_CTRL_AUXADC_CHOP_DATA2H_REG_AUXADC_CHOP_DATA2_11_8_SHIFT          0
#define AUXADC_CTRL_AUXADC_CHOP_DATA2H_REG_AUXADC_CHOP_DATA2_11_8_MASK           0x0000000f
#define AUXADC_CTRL_AUXADC_CAL_DATAL_REG                  0x0409
#define AUXADC_CTRL_AUXADC_CAL_DATAH_REG                  0x040a
#define AUXADC_CTRL_AUXADC_CAL_DATAH_REG_AUXADC_CAL_DATA_11_8_SHIFT              0
#define AUXADC_CTRL_AUXADC_CAL_DATAH_REG_AUXADC_CAL_DATA_11_8_MASK               0x0000000f
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG                 0x040b
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_TRANS_DONE_SHIFT                0
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_TRANS_DONE_MASK                 0x00000001
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_TRANS_VLD_SHIFT                        1
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_TRANS_VLD_MASK                         0x00000002
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_CAL_VLD_SHIFT                          2
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_CAL_VLD_MASK                           0x00000004
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_TIMEOUT_SHIFT                          3
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_SW_LP_AB_SHIFT                         4
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_COUL_SAMPLE_FLAG_SHIFT          5
#define AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_COUL_SAMPLE_FLAG_MASK           0x00000020
#define AUXADC_CTRL_DEBUG1_REG                            0x040c
#define AUXADC_CTRL_DEBUG2_REG                            0x040d
#define AUXADC_CTRL_CAL_SETUP                             0x040e
#define AUXADC_CTRL_CAL_SETUP_SW_AUXADC_CAL_EN_SHIFT                             0
#define AUXADC_CTRL_CAL_SETUP_SW_AUXADC_CAL_EN_MASK                              0x00000001
#define AUXADC_CTRL_INT_INT_RAW                           0x0500
#define AUXADC_CTRL_INT_INT_RAW_AB_INT_RAW_SHIFT                                 0
#define AUXADC_CTRL_INT_INT_RAW_TRANS_INT_RAW_SHIFT                              1
#define AUXADC_CTRL_INT_INT_FORCE                         0x0501
#define AUXADC_CTRL_INT_INT_FORCE_AB_INT_RAW_SHIFT                               0
#define AUXADC_CTRL_INT_INT_FORCE_TRANS_INT_RAW_SHIFT                            1
#define AUXADC_CTRL_INT_INT_MASK                          0x0502
#define AUXADC_CTRL_INT_INT_MASK_AB_INT_MASK_SHIFT                               0
#define AUXADC_CTRL_INT_INT_MASK_AB_INT_MASK_MASK                                0x00000001
#define AUXADC_CTRL_INT_INT_MASK_TRANS_INT_MASK_SHIFT                            1
#define AUXADC_CTRL_INT_INT_MASK_TRANS_INT_MASK_MASK                             0x00000002
#define AUXADC_CTRL_INT_INT_STATUS                        0x0503
#define AUXADC_CTRL_INT_INT_STATUS_AB_INT_STATUS_SHIFT                           0
#define AUXADC_CTRL_INT_INT_STATUS_AB_INT_STATUS_MASK                            0x00000001
#define AUXADC_CTRL_INT_INT_STATUS_TRANS_INT_STATUS_SHIFT                        1
#define AUXADC_CTRL_INT_INT_STATUS_TRANS_INT_STATUS_MASK                         0x00000002

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_auxadc_start :  1;
        unsigned int reserved_0      :  7;
    } reg;
} auxadc_ctrl_auxadc_start_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_auxadc_channel_sel :  5;
        unsigned int sw_auxadc_ctrl_mode   :  1;
        unsigned int sw_auxadc_en          :  1;
        unsigned int reserved_0            :  1;
    } reg;
} auxadc_ctrl_setup_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_auxadc_start_wait :  2;
        unsigned int reserved_0           :  6;
    } reg;
} auxadc_ctrl_auxadc_time_setup_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_trans_data_7_0 :  8;
    } reg;
} auxadc_ctrl_auxadc_trans_datal_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_trans_data_11_8 :  4;
        unsigned int reserved_0             :  4;
    } reg;
} auxadc_ctrl_auxadc_trans_datah_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_chop_data1_7_0 :  8;
    } reg;
} auxadc_ctrl_auxadc_chop_data1l_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_chop_data1_11_8 :  4;
        unsigned int reserved_0             :  4;
    } reg;
} auxadc_ctrl_auxadc_chop_data1h_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_chop_data2_7_0 :  8;
    } reg;
} auxadc_ctrl_auxadc_chop_data2l_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_chop_data2_11_8 :  4;
        unsigned int reserved_0             :  4;
    } reg;
} auxadc_ctrl_auxadc_chop_data2h_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_cal_data_7_0 :  8;
    } reg;
} auxadc_ctrl_auxadc_cal_datal_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_cal_data_11_8 :  4;
        unsigned int reserved_0           :  4;
    } reg;
} auxadc_ctrl_auxadc_cal_datah_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_trans_done       :  1;
        unsigned int auxadc_ctrl_trans_vld   :  1;
        unsigned int auxadc_ctrl_cal_vld     :  1;
        unsigned int auxadc_ctrl_timeout     :  1;
        unsigned int auxadc_ctrl_sw_lp_ab    :  1;
        unsigned int auxadc_coul_sample_flag :  1;
        unsigned int reserved_0              :  2;
    } reg;
} auxadc_ctrl_auxadc_trans_done_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_debug_7_0 :  8;
    } reg;
} auxadc_ctrl_debug1_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_debug_15_8 :  8;
    } reg;
} auxadc_ctrl_debug2_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_auxadc_cal_en :  1;
        unsigned int reserved_0       :  7;
    } reg;
} auxadc_ctrl_cal_setup_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_ab_int_raw    :  1;
        unsigned int auxadc_ctrl_trans_int_raw :  1;
        unsigned int reserved_0                :  6;
    } reg;
} auxadc_ctrl_int_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_ab_int_raw    :  1;
        unsigned int auxadc_ctrl_trans_int_raw :  1;
        unsigned int reserved_0                :  6;
    } reg;
} auxadc_ctrl_int_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_ab_int_mask    :  1;
        unsigned int auxadc_ctrl_trans_int_mask :  1;
        unsigned int reserved_0                 :  6;
    } reg;
} auxadc_ctrl_int_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int auxadc_ctrl_ab_int_status    :  1;
        unsigned int auxadc_ctrl_trans_int_status :  1;
        unsigned int reserved_0                   :  6;
    } reg;
} auxadc_ctrl_int_int_status_t;

#endif
