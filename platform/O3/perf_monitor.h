/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for perf_monitor
 *
 */

#ifndef PERF_MONITOR_REGIF_H
#define PERF_MONITOR_REGIF_H

#define PERF_MONITOR_P_COMMON                            0x0000
#define PERF_MONITOR_P_COMMON_REG_WIN_EN_SHIFT                     0
#define PERF_MONITOR_P_COMMON_REG_WIN_EN_MASK                      0x00000001
#define PERF_MONITOR_P_MODE                              0x0004
#define PERF_MONITOR_P_MODE_REG_MODE_SEL_SHIFT                     0
#define PERF_MONITOR_P_MODE_REG_MODE_SEL_MASK                      0x00000001
#define PERF_MONITOR_P_STOP                              0x0008
#define PERF_MONITOR_P_STOP_REG_CFG_STOP_SHIFT                     0
#define PERF_MONITOR_P_STOP_REG_CFG_STOP_MASK                      0x00000001
#define PERF_MONITOR_P_MASK1                             0x000c
#define PERF_MONITOR_P_MASK2                             0x0010
#define PERF_MONITOR_P_MASK3                             0x0014
#define PERF_MONITOR_P_BASE_ADDR_L                       0x0018
#define PERF_MONITOR_P_BASE_ADDR_H                       0x001c
#define PERF_MONITOR_P_ADDR_SIZE                         0x0020
#define PERF_MONITOR_WIN_LEN                             0x0024
#define PERF_MONITOR_P_WIN_LEN                           0x0028
#define PERF_MONITOR_P_WIN_LEN_REG_WIN_LEN_SHIFT                   0
#define PERF_MONITOR_P_WIN_LEN_REG_WIN_LEN_MASK                    0x0000ffff
#define PERF_MONITOR_P_DEBUG_EN                          0x002c
#define PERF_MONITOR_P_DEBUG_EN_PERF_DEBUG_EN_SHIFT                0
#define PERF_MONITOR_P_DEBUG_EN_PERF_DEBUG_EN_MASK                 0x00000001
#define PERF_MONITOR_P_MID                               0x0030
#define PERF_MONITOR_P_MID_REG_SYS2MAIN_MID_SHIFT                  0
#define PERF_MONITOR_P_MID_REG_SYS2MAIN_MID_MASK                   0x000000ff
#define PERF_MONITOR_P_MID_REG_DDR_MID_SHIFT                       8
#define PERF_MONITOR_P_MID_REG_DDR_MID_MASK                        0x0000ff00
#define PERF_MONITOR_P_FILTER_EN                         0x0034
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_SYS2MAIN_SHIFT      0
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_SYS2MAIN_MASK       0x00000001
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_DDR_SHIFT           1
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_DDR_MASK            0x00000002
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_CPU_SHIFT           2
#define PERF_MONITOR_P_FILTER_EN_FILTER_MID_EN_CPU_MASK            0x00000004
#define PERF_MONITOR_P_FILTER_EN_FILTER_ADDR_EN_DDR_SHIFT          3
#define PERF_MONITOR_P_FILTER_EN_FILTER_ADDR_EN_DDR_MASK           0x00000008
#define PERF_MONITOR_P_FILTER_EN_FILTER_AFBC_EN_GPU_SHIFT          4
#define PERF_MONITOR_P_FILTER_EN_FILTER_AFBC_EN_GPU_MASK           0x00000010
#define PERF_MONITOR_P_TIMEOUT_CFG                       0x0038
#define PERF_MONITOR_P_TIMEOUT_CFG_PD_TIMEOUT_CFG_SHIFT            0
#define PERF_MONITOR_P_TIMEOUT_CFG_PD_TIMEOUT_CFG_MASK             0x0000ffff
#define PERF_MONITOR_P_TIMEOUT_CFG_GATE_TIMEOUT_CFG_SHIFT          16
#define PERF_MONITOR_P_TIMEOUT_CFG_GATE_TIMEOUT_CFG_MASK           0xffff0000
#define PERF_MONITOR_P_FILTER_ADDR_START                 0x0040
#define PERF_MONITOR_P_FILTER_ADDR_END                   0x0044
#define PERF_MONITOR_LOOP_RD_BACK_ADDR_VALID             0x0080
#define PERF_MONITOR_LOOP_RD_BACK_ADDR_VALID_RD_BACK_ADDR_VLD_SHIFT 0
#define PERF_MONITOR_LOOP_RD_BACK_ADDR_VALID_RD_BACK_ADDR_VLD_MASK  0x00000001
#define PERF_MONITOR_LOOP_RD_BACK_ADDR                   0x0084
#define PERF_MONITOR_LOOP_RD_BACK_END_ADDR               0x0088
#define PERF_MONITOR_P_PD_STAT_0                         0x0090
#define PERF_MONITOR_P_PD_STAT_1                         0x0094
#define PERF_MONITOR_P_PD_STAT_2                         0x0098
#define PERF_MONITOR_IRQ_INT_RAW                         0x0100
#define PERF_MONITOR_IRQ_INT_RAW_PERF_DATA_INT_RAW_SHIFT           0
#define PERF_MONITOR_IRQ_INT_RAW_PERF_DATA_ERROR_RAW_SHIFT         1
#define PERF_MONITOR_IRQ_INT_RAW_STAT_PD_FLAG_RAW_SHIFT            2
#define PERF_MONITOR_IRQ_INT_RAW_BRESP_PULSE_RAW_SHIFT             3
#define PERF_MONITOR_IRQ_INT_FORCE                       0x0104
#define PERF_MONITOR_IRQ_INT_FORCE_PERF_DATA_INT_RAW_SHIFT         0
#define PERF_MONITOR_IRQ_INT_FORCE_PERF_DATA_ERROR_RAW_SHIFT       1
#define PERF_MONITOR_IRQ_INT_FORCE_STAT_PD_FLAG_RAW_SHIFT          2
#define PERF_MONITOR_IRQ_INT_FORCE_BRESP_PULSE_RAW_SHIFT           3
#define PERF_MONITOR_IRQ_INT_MASK                        0x0108
#define PERF_MONITOR_IRQ_INT_MASK_PERF_DATA_INT_MASK_SHIFT         0
#define PERF_MONITOR_IRQ_INT_MASK_PERF_DATA_INT_MASK_MASK          0x00000001
#define PERF_MONITOR_IRQ_INT_MASK_PERF_DATA_ERROR_MASK_SHIFT       1
#define PERF_MONITOR_IRQ_INT_MASK_PERF_DATA_ERROR_MASK_MASK        0x00000002
#define PERF_MONITOR_IRQ_INT_MASK_STAT_PD_FLAG_MASK_SHIFT          2
#define PERF_MONITOR_IRQ_INT_MASK_STAT_PD_FLAG_MASK_MASK           0x00000004
#define PERF_MONITOR_IRQ_INT_MASK_BRESP_PULSE_MASK_SHIFT           3
#define PERF_MONITOR_IRQ_INT_MASK_BRESP_PULSE_MASK_MASK            0x00000008
#define PERF_MONITOR_IRQ_INT_STATUS                      0x010c
#define PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_INT_STATUS_SHIFT     0
#define PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_INT_STATUS_MASK      0x00000001
#define PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_ERROR_STATUS_SHIFT   1
#define PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_ERROR_STATUS_MASK    0x00000002
#define PERF_MONITOR_IRQ_INT_STATUS_STAT_PD_FLAG_STATUS_SHIFT      2
#define PERF_MONITOR_IRQ_INT_STATUS_STAT_PD_FLAG_STATUS_MASK       0x00000004
#define PERF_MONITOR_IRQ_INT_STATUS_BRESP_PULSE_STATUS_SHIFT       3
#define PERF_MONITOR_IRQ_INT_STATUS_BRESP_PULSE_STATUS_MASK        0x00000008
#define PERF_MONITOR_VERSION_TAIL                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_win_en :  1;
        unsigned int reserved_0 : 31;
    } reg;
} perf_monitor_p_common_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_mode_sel :  1;
        unsigned int reserved_0   : 31;
    } reg;
} perf_monitor_p_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_cfg_stop :  1;
        unsigned int reserved_0   : 31;
    } reg;
} perf_monitor_p_stop_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_chn_mask1 : 32;
    } reg;
} perf_monitor_p_mask1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_chn_mask2 : 32;
    } reg;
} perf_monitor_p_mask2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_chn_mask3 : 32;
    } reg;
} perf_monitor_p_mask3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_base_addr_l : 32;
    } reg;
} perf_monitor_p_base_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_base_addr_h : 32;
    } reg;
} perf_monitor_p_base_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_addr_size : 32;
    } reg;
} perf_monitor_p_addr_size_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_win_loop_num : 32;
    } reg;
} perf_monitor_win_len_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_win_len : 16;
        unsigned int reserved_0  : 16;
    } reg;
} perf_monitor_p_win_len_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_debug_en :  1;
        unsigned int reserved_0    : 31;
    } reg;
} perf_monitor_p_debug_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_sys2main_mid :  8;
        unsigned int reg_ddr_mid      :  8;
        unsigned int reserved_0       : 16;
    } reg;
} perf_monitor_p_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int filter_mid_en_sys2main :  1;
        unsigned int filter_mid_en_ddr      :  1;
        unsigned int filter_mid_en_cpu      :  1;
        unsigned int filter_addr_en_ddr     :  1;
        unsigned int filter_afbc_en_gpu     :  1;
        unsigned int reserved_0             : 11;
        unsigned int _bm_                   : 16;
    } reg;
} perf_monitor_p_filter_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_timeout_cfg   : 16;
        unsigned int gate_timeout_cfg : 16;
    } reg;
} perf_monitor_p_timeout_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_start_addr : 32;
    } reg;
} perf_monitor_p_filter_addr_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_end_addr : 32;
    } reg;
} perf_monitor_p_filter_addr_end_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_back_addr_vld :  1;
        unsigned int reserved_0       : 31;
    } reg;
} perf_monitor_loop_rd_back_addr_valid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_back_addr : 32;
    } reg;
} perf_monitor_loop_rd_back_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rd_back_end_addr : 32;
    } reg;
} perf_monitor_loop_rd_back_end_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_stat_0  : 32;
    } reg;
} perf_monitor_p_pd_stat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_stat_1  : 32;
    } reg;
} perf_monitor_p_pd_stat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_stat_2  : 32;
    } reg;
} perf_monitor_p_pd_stat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_data_int_raw   :  1;
        unsigned int perf_data_error_raw :  1;
        unsigned int stat_pd_flag_raw    :  1;
        unsigned int bresp_pulse_raw     :  1;
        unsigned int reserved_0          : 28;
    } reg;
} perf_monitor_irq_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_data_int_raw   :  1;
        unsigned int perf_data_error_raw :  1;
        unsigned int stat_pd_flag_raw    :  1;
        unsigned int bresp_pulse_raw     :  1;
        unsigned int reserved_0          : 28;
    } reg;
} perf_monitor_irq_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_data_int_mask   :  1;
        unsigned int perf_data_error_mask :  1;
        unsigned int stat_pd_flag_mask    :  1;
        unsigned int bresp_pulse_mask     :  1;
        unsigned int reserved_0           : 28;
    } reg;
} perf_monitor_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_data_int_status   :  1;
        unsigned int perf_data_error_status :  1;
        unsigned int stat_pd_flag_status    :  1;
        unsigned int bresp_pulse_status     :  1;
        unsigned int reserved_0             : 28;
    } reg;
} perf_monitor_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tail : 32;
    } reg;
} perf_monitor_version_tail_t;

#endif
