/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cpu_nn_reg
 *
 */

#ifndef __CPU_NN_REG_REGIF_H__
#define __CPU_NN_REG_REGIF_H__

#define CPU_NN_REG_VERSION                       0x0000
#define CPU_NN_REG_NN_CTRL                       0x0004
#define CPU_NN_REG_NN_CTRL_RF_NN_ENABLE_SHIFT                       0
#define CPU_NN_REG_NN_CTRL_RF_NN_ENABLE_MASK                        0x00000001
#define CPU_NN_REG_NN_CTRL_RF_NN_CLR_SHIFT                          1
#define CPU_NN_REG_NN_CTRL_RF_NN_CLR_MASK                           0x00000002
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_SHIFT                      2
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_MASK                       0x00000004
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_REQ_SHIFT                  3
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_REQ_MASK                   0x00000008
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_DONE_SHIFT                 4
#define CPU_NN_REG_NN_CTRL_RF_SW_INIT_WT_DONE_MASK                  0x00000010
#define CPU_NN_REG_NN_CTRL_RF_NN_MODE_SHIFT                         5
#define CPU_NN_REG_NN_CTRL_RF_NN_MODE_MASK                          0x00000020
#define CPU_NN_REG_NN_CTRL_RF_RES_MEM_CLR_SHIFT                     6
#define CPU_NN_REG_NN_CTRL_RF_RES_MEM_CLR_MASK                      0x00000040
#define CPU_NN_REG_NN_CTRL_RF_RES_OVERIDE_OPEN_SHIFT                7
#define CPU_NN_REG_NN_CTRL_RF_RES_OVERIDE_OPEN_MASK                 0x00000080
#define CPU_NN_REG_NN_SIZE                       0x0008
#define CPU_NN_REG_NN_SIZE_RF_INPUT_SIZE_SHIFT                      0
#define CPU_NN_REG_NN_SIZE_RF_INPUT_SIZE_MASK                       0x0000001f
#define CPU_NN_REG_NN_SIZE_RF_OUTPUT_SIZE_SHIFT                     8
#define CPU_NN_REG_NN_SIZE_RF_OUTPUT_SIZE_MASK                      0x00001f00
#define CPU_NN_REG_NN_SIZE_RF_HIDEN_LAYERX_SIZE_SHIFT               16
#define CPU_NN_REG_NN_SIZE_RF_HIDEN_LAYERX_SIZE_MASK                0xffff0000
#define CPU_NN_REG_NN_LAYER_NUM                  0x000c
#define CPU_NN_REG_NN_LAYER_NUM_RF_HIDEN_LAYER_NUM_SHIFT            0
#define CPU_NN_REG_NN_LAYER_NUM_RF_HIDEN_LAYER_NUM_MASK             0x00000007
#define CPU_NN_REG_NN_SAMPLE_WINDOW              0x0010
#define CPU_NN_REG_NN_BIAS_ADDR_OFFSET           0x0014
#define CPU_NN_REG_NN_BIAS_ADDR_OFFSET_RF_BIAS_OFFSET_SHIFT         0
#define CPU_NN_REG_NN_BIAS_ADDR_OFFSET_RF_BIAS_OFFSET_MASK          0x000003ff
#define CPU_NN_REG_NN_LAYER03_IN_ZP              0x0018
#define CPU_NN_REG_NN_LAYER47_IN_ZP              0x001c
#define CPU_NN_REG_NN_LAYER03_OUT_ZP             0x0020
#define CPU_NN_REG_NN_LAYER47_OUT_ZP             0x0024
#define CPU_NN_REG_NN_LAYER03_QA_MULT            0x0028
#define CPU_NN_REG_NN_LAYER47_QA_MULT            0x002c
#define CPU_NN_REG_NN_LAYER03_QA_SHIFT           0x0030
#define CPU_NN_REG_NN_LAYER47_QA_SHIFT           0x0034
#define CPU_NN_REG_NN_MISC_CTRL                  0x0038
#define CPU_NN_REG_NN_MISC_CTRL_RF_NN_CONST_SHNUM_SHIFT             0
#define CPU_NN_REG_NN_MISC_CTRL_RF_NN_CONST_SHNUM_MASK              0x00000007
#define CPU_NN_REG_NN_CTRL_STATUS                0x0200
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_FSM_CUR_ST_SHIFT             0
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_FSM_CUR_ST_MASK              0x0000000f
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYER_SHIFT            4
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYER_MASK             0x00000070
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYERIN_SHIFT          7
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYERIN_MASK           0x00003f80
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYEROUT_SHIFT         14
#define CPU_NN_REG_NN_CTRL_STATUS_CTRL_COUNT_LAYEROUT_MASK          0x001fc000
#define CPU_NN_REG_NN_DEBUG_STATUS               0x0204
#define CPU_NN_REG_NN_DEBUG_STATUS_PREPROC_FSM_CUR_ST_SHIFT         0
#define CPU_NN_REG_NN_DEBUG_STATUS_PREPROC_FSM_CUR_ST_MASK          0x00000003
#define CPU_NN_REG_NN_DEBUG_STATUS_PREPROC_COUNT_EVENT_SHIFT        2
#define CPU_NN_REG_NN_DEBUG_STATUS_PREPROC_COUNT_EVENT_MASK         0x0000003c
#define CPU_NN_REG_NN_DEBUG_STATUS_RES_MEM_FULL_SHIFT               6
#define CPU_NN_REG_NN_DEBUG_STATUS_RES_MEM_FULL_MASK                0x00000040
#define CPU_NN_REG_NN_DEBUG_STATUS_COUNT_RES_SHIFT                  7
#define CPU_NN_REG_NN_DEBUG_STATUS_COUNT_RES_MASK                   0x00000380
#define CPU_NN_REG_NN_PMU_CNT0                   0x0208
#define CPU_NN_REG_NN_PMU_CNT1                   0x020c
#define CPU_NN_REG_NN_PMU_CNT2                   0x0210
#define CPU_NN_REG_NN_PMU_CNT3                   0x0214
#define CPU_NN_REG_NN_PMU_CNT4                   0x0218
#define CPU_NN_REG_NN_PMU_CNT5                   0x021c
#define CPU_NN_REG_NN_PMU_CNT6                   0x0220
#define CPU_NN_REG_NN_PMU_CNT7                   0x0224
#define CPU_NN_REG_NN_PMU_CNT8                   0x0228
#define CPU_NN_REG_NN_PMU_CNT9                   0x022c
#define CPU_NN_REG_NN_PMU_CNT10                  0x0230
#define CPU_NN_REG_NN_PMU_CNT11                  0x0234
#define CPU_NN_REG_NN_PMU_CNT12                  0x0238
#define CPU_NN_REG_NN_PMU_CNT13                  0x023c
#define CPU_NN_REG_NN_PMU_CNT14                  0x0240
#define CPU_NN_REG_NN_PMU_CNT15                  0x0244
#define CPU_NN_REG_NN_INTR1_INT_RAW              0x0400
#define CPU_NN_REG_NN_INTR1_INT_RAW_RES_DONE_PULSE_RAW_SHIFT        0
#define CPU_NN_REG_NN_INTR1_INT_RAW_DIV_ZERO_PULSE_RAW_SHIFT        1
#define CPU_NN_REG_NN_INTR1_INT_RAW_CAL_PULSE_RAW_SHIFT             2
#define CPU_NN_REG_NN_INTR1_INT_FORCE            0x0404
#define CPU_NN_REG_NN_INTR1_INT_FORCE_RES_DONE_PULSE_RAW_SHIFT      0
#define CPU_NN_REG_NN_INTR1_INT_FORCE_DIV_ZERO_PULSE_RAW_SHIFT      1
#define CPU_NN_REG_NN_INTR1_INT_FORCE_CAL_PULSE_RAW_SHIFT           2
#define CPU_NN_REG_NN_INTR1_INT_MASK             0x0408
#define CPU_NN_REG_NN_INTR1_INT_MASK_RES_DONE_PULSE_MASK_SHIFT      0
#define CPU_NN_REG_NN_INTR1_INT_MASK_RES_DONE_PULSE_MASK_MASK       0x00000001
#define CPU_NN_REG_NN_INTR1_INT_MASK_DIV_ZERO_PULSE_MASK_SHIFT      1
#define CPU_NN_REG_NN_INTR1_INT_MASK_DIV_ZERO_PULSE_MASK_MASK       0x00000002
#define CPU_NN_REG_NN_INTR1_INT_MASK_CAL_PULSE_MASK_SHIFT           2
#define CPU_NN_REG_NN_INTR1_INT_MASK_CAL_PULSE_MASK_MASK            0x00000004
#define CPU_NN_REG_NN_INTR1_INT_STATUS           0x040c
#define CPU_NN_REG_NN_INTR1_INT_STATUS_RES_DONE_PULSE_STATUS_SHIFT  0
#define CPU_NN_REG_NN_INTR1_INT_STATUS_RES_DONE_PULSE_STATUS_MASK   0x00000001
#define CPU_NN_REG_NN_INTR1_INT_STATUS_DIV_ZERO_PULSE_STATUS_SHIFT  1
#define CPU_NN_REG_NN_INTR1_INT_STATUS_DIV_ZERO_PULSE_STATUS_MASK   0x00000002
#define CPU_NN_REG_NN_INTR1_INT_STATUS_CAL_PULSE_STATUS_SHIFT       2
#define CPU_NN_REG_NN_INTR1_INT_STATUS_CAL_PULSE_STATUS_MASK        0x00000004

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} cpu_nn_reg_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_nn_enable        :  1;
        unsigned int rf_nn_clr           :  1;
        unsigned int rf_sw_init_wt       :  1;
        unsigned int rf_sw_init_wt_req   :  1;
        unsigned int rf_sw_init_wt_done  :  1;
        unsigned int rf_nn_mode          :  1;
        unsigned int rf_res_mem_clr      :  1;
        unsigned int rf_res_overide_open :  1;
        unsigned int reserved_0          :  8;
        unsigned int _bm_                : 16;
    } reg;
} cpu_nn_reg_nn_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_input_size        :  5;
        unsigned int reserved_0           :  3;
        unsigned int rf_output_size       :  5;
        unsigned int reserved_1           :  3;
        unsigned int rf_hiden_layerx_size : 16;
    } reg;
} cpu_nn_reg_nn_size_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_hiden_layer_num :  3;
        unsigned int reserved_0         : 29;
    } reg;
} cpu_nn_reg_nn_layer_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_sample_window : 32;
    } reg;
} cpu_nn_reg_nn_sample_window_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_bias_offset : 10;
        unsigned int reserved_0     : 22;
    } reg;
} cpu_nn_reg_nn_bias_addr_offset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer03_inzp : 32;
    } reg;
} cpu_nn_reg_nn_layer03_in_zp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer47_inzp : 32;
    } reg;
} cpu_nn_reg_nn_layer47_in_zp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer03_outzp : 32;
    } reg;
} cpu_nn_reg_nn_layer03_out_zp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer47_outzp : 32;
    } reg;
} cpu_nn_reg_nn_layer47_out_zp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer03_qa_multiplier : 32;
    } reg;
} cpu_nn_reg_nn_layer03_qa_mult_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer47_qa_multiplier : 32;
    } reg;
} cpu_nn_reg_nn_layer47_qa_mult_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer03_qa_shift_num : 32;
    } reg;
} cpu_nn_reg_nn_layer03_qa_shift_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_layer47_qa_shift_num : 32;
    } reg;
} cpu_nn_reg_nn_layer47_qa_shift_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rf_nn_const_shnum :  3;
        unsigned int reserved_0        : 29;
    } reg;
} cpu_nn_reg_nn_misc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctrl_fsm_cur_st     :  4;
        unsigned int ctrl_count_layer    :  3;
        unsigned int ctrl_count_layerin  :  7;
        unsigned int ctrl_count_layerout :  7;
        unsigned int reserved_0          : 11;
    } reg;
} cpu_nn_reg_nn_ctrl_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int preproc_fsm_cur_st  :  2;
        unsigned int preproc_count_event :  4;
        unsigned int res_mem_full        :  1;
        unsigned int count_res           :  3;
        unsigned int reserved_0          : 22;
    } reg;
} cpu_nn_reg_nn_debug_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt0 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt1 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt2 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt3 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt4 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt5 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt6 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt7 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt8 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt9 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt10 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt11 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt12 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt13 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt14 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nn_dbg_pmu_cnt15 : 32;
    } reg;
} cpu_nn_reg_nn_pmu_cnt15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int res_done_pulse_raw :  1;
        unsigned int div_zero_pulse_raw :  1;
        unsigned int cal_pulse_raw      :  1;
        unsigned int reserved_0         : 29;
    } reg;
} cpu_nn_reg_nn_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int res_done_pulse_raw :  1;
        unsigned int div_zero_pulse_raw :  1;
        unsigned int cal_pulse_raw      :  1;
        unsigned int reserved_0         : 29;
    } reg;
} cpu_nn_reg_nn_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int res_done_pulse_mask :  1;
        unsigned int div_zero_pulse_mask :  1;
        unsigned int cal_pulse_mask      :  1;
        unsigned int reserved_0          : 29;
    } reg;
} cpu_nn_reg_nn_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int res_done_pulse_status :  1;
        unsigned int div_zero_pulse_status :  1;
        unsigned int cal_pulse_status      :  1;
        unsigned int reserved_0            : 29;
    } reg;
} cpu_nn_reg_nn_intr1_int_status_t;

#endif
