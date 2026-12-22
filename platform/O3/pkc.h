/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.

Description: head file for pkc
 */

#ifndef pkc_REGIF_H
#define pkc_REGIF_H

#define PKC_VERSION                   0x0000
#define PKC_STATUS                    0x0004
#define PKC_STATUS_BUSY_SHIFT                                      0
#define PKC_STATUS_BUSY_MASK                                       0x00000001
#define PKC_STATUS_RANDOM_READY_SHIFT                              1
#define PKC_STATUS_RANDOM_READY_MASK                               0x00000002
#define PKC_INIT                      0x0008
#define PKC_INIT_INIT_SHIFT                                        0
#define PKC_FUNCTION                  0x000c
#define PKC_FUNCTION_START_SHIFT                                   0
#define PKC_INS_CTRL_EN               0x0010
#define PKC_INS_CTRL_EN_INS_CMD0_EN_SHIFT                          0
#define PKC_INS_CTRL_EN_INS_CMD0_EN_MASK                           0x00000001
#define PKC_INS_CTRL_EN_INS_CMD1_EN_SHIFT                          1
#define PKC_INS_CTRL_EN_INS_CMD1_EN_MASK                           0x00000002
#define PKC_INS_CTRL_EN_INS_CMD2_EN_SHIFT                          2
#define PKC_INS_CTRL_EN_INS_CMD2_EN_MASK                           0x00000004
#define PKC_INS_CTRL_EN_INS_STREAM_EN_SHIFT                        3
#define PKC_INS_CTRL_EN_INS_STREAM_EN_MASK                         0x00000008
#define PKC_INS_CMD0                  0x0014
#define PKC_INS_CMD1                  0x0018
#define PKC_INS_CMD2                  0x001c
#define PKC_INS_STREAM_CFG            0x0020
#define PKC_INS_STREAM_CFG_INS_STREAM_START_ADDR_SHIFT             0
#define PKC_INS_STREAM_CFG_INS_STREAM_START_ADDR_MASK              0x000000ff
#define PKC_INS_STREAM_CFG_INS_STREAM_LEN_SHIFT                    8
#define PKC_INS_STREAM_CFG_INS_STREAM_LEN_MASK                     0x0000ff00
#define PKC_OP_LENGTH                 0x0024
#define PKC_OP_LENGTH_OP_LENGTH_SHIFT                              0
#define PKC_OP_LENGTH_OP_LENGTH_MASK                               0x0000003f
#define PKC_PRECALCU_ND_0             0x0028
#define PKC_PRECALCU_ND_1             0x002c
#define PKC_PRECALCU_ND_2             0x0030
#define PKC_PRECALCU_ND_3             0x0034
#define PKC_MODEXP_EXP_DATA           0x0038
#define PKC_INT_RAW_STATUS            0x003c
#define PKC_INT_RAW_STATUS_FUNCTION_INTR_RAW_STATUS_SHIFT          0
#define PKC_INT_RAW_STATUS_FUNCTION_INTR_RAW_STATUS_MASK           0x00000001
#define PKC_INT_RAW_STATUS_EXCEPTION_INTR_RAW_STATUS_SHIFT         1
#define PKC_INT_RAW_STATUS_EXCEPTION_INTR_RAW_STATUS_MASK          0x00000002
#define PKC_INT_STATUS                0x0040
#define PKC_INT_STATUS_FUNCTION_INTR_MASKED_STATUS_SHIFT           0
#define PKC_INT_STATUS_FUNCTION_INTR_MASKED_STATUS_MASK            0x00000001
#define PKC_INT_STATUS_EXCEPTION_INTR_MASKED_STATUS_SHIFT          1
#define PKC_INT_STATUS_EXCEPTION_INTR_MASKED_STATUS_MASK           0x00000002
#define PKC_INT_MASK                  0x0044
#define PKC_INT_MASK_FUNCTION_INTR_MASK_SHIFT                      0
#define PKC_INT_MASK_FUNCTION_INTR_MASK_MASK                       0x00000001
#define PKC_INT_MASK_EXCEPTION_INTR_MASK_SHIFT                     1
#define PKC_INT_MASK_EXCEPTION_INTR_MASK_MASK                      0x00000002
#define PKC_INT_CLR                   0x0048
#define PKC_INT_CLR_FUNCTION_INTR_CLEAR_SHIFT                      0
#define PKC_INT_CLR_EXCEPTION_INTR_CLEAR_SHIFT                     1
#define PKC_DEBUG_ERROR_STATUS        0x004c
#define PKC_DEBUG_ERROR_STATUS_RANDOM_TIMEOUT_ERR_SHIFT            0
#define PKC_DEBUG_ERROR_STATUS_RANDOM_TIMEOUT_ERR_MASK             0x00000001
#define PKC_DEBUG_ERROR_STATUS_ILLEGAL_INST_ERR_SHIFT              1
#define PKC_DEBUG_ERROR_STATUS_ILLEGAL_INST_ERR_MASK               0x00000002
#define PKC_DEBUG_ERROR_STATUS_DATA_RAM_OVERFLOW_ERR_SHIFT         2
#define PKC_DEBUG_ERROR_STATUS_DATA_RAM_OVERFLOW_ERR_MASK          0x00000004
#define PKC_DEBUG_ERROR_STATUS_INS_RAM_OVERFLOW_ERR_SHIFT          3
#define PKC_DEBUG_ERROR_STATUS_INS_RAM_OVERFLOW_ERR_MASK           0x00000008
#define PKC_DEBUG_ERROR_STATUS_INS_STREAM_LEN_ZERO_ERR_SHIFT       4
#define PKC_DEBUG_ERROR_STATUS_INS_STREAM_LEN_ZERO_ERR_MASK        0x00000010
#define PKC_DEBUG_ERROR_STATUS_CTRL_EN_ZERO_ERR_SHIFT              5
#define PKC_DEBUG_ERROR_STATUS_CTRL_EN_ZERO_ERR_MASK               0x00000020
#define PKC_DEBUG_ERROR_STATUS_MODADD_LEN_ERR_SHIFT                6
#define PKC_DEBUG_ERROR_STATUS_MODADD_LEN_ERR_MASK                 0x00000040
#define PKC_DEBUG_ERROR_STATUS_MODSUB_LEN_ERR_SHIFT                7
#define PKC_DEBUG_ERROR_STATUS_MODSUB_LEN_ERR_MASK                 0x00000080
#define PKC_DEBUG_ERROR_STATUS_MODMUL_LEN_ERR_SHIFT                8
#define PKC_DEBUG_ERROR_STATUS_MODMUL_LEN_ERR_MASK                 0x00000100
#define PKC_DEBUG_ERROR_CLR           0x0050
#define PKC_DEBUG_ERROR_CLR_RANDOM_TIMEOUT_ERR_CLEAR_SHIFT         0
#define PKC_DEBUG_ERROR_CLR_ILLEGAL_INST_ERR_CLEAR_SHIFT           1
#define PKC_DEBUG_ERROR_CLR_DATA_RAM_OVERFLOW_ERR_CLEAR_SHIFT      2
#define PKC_DEBUG_ERROR_CLR_INS_RAM_OVERFLOW_ERR_CLEAR_SHIFT       3
#define PKC_DEBUG_ERROR_CLR_INS_STREAM_LEN_ZERO_ERR_CLEAR_SHIFT    4
#define PKC_DEBUG_ERROR_CLR_CTRL_EN_ZERO_ERR_CLEAR_SHIFT           5
#define PKC_DEBUG_ERROR_CLR_MODADD_LEN_ERR_CLEAR_SHIFT             6
#define PKC_DEBUG_ERROR_CLR_MODSUB_LEN_ERR_CLEAR_SHIFT             7
#define PKC_DEBUG_ERROR_CLR_MODMUL_LEN_ERR_CLEAR_SHIFT             8
#define PKC_DEBUG_INFO                0x0054
#define PKC_DEBUG_INFO_VALID_INS_EXEC_CNT_SHIFT                    0
#define PKC_DEBUG_INFO_VALID_INS_EXEC_CNT_MASK                     0x000000ff
#define PKC_TEST_SEL                  0x0058
#define PKC_TEST_SEL_TP_ELA_GROUP_SEL_SHIFT                        0
#define PKC_TEST_SEL_TP_ELA_GROUP_SEL_MASK                         0x0000000f
#define PKC_DEBUG1                    0x005c
#define PKC_DEBUG1_DEBUG_RANDOM_READY_SHIFT                        0
#define PKC_DEBUG1_DEBUG_RANDOM_READY_MASK                         0x00000001
#define PKC_DEBUG1_DEBUG_BUSY_SHIFT                                1
#define PKC_DEBUG1_DEBUG_BUSY_MASK                                 0x00000002
#define PKC_DEBUG1_DEBUG_STREAM_EN_SHIFT                           2
#define PKC_DEBUG1_DEBUG_STREAM_EN_MASK                            0x00000004
#define PKC_DEBUG1_DEBUG_CMD_EN_SHIFT                              3
#define PKC_DEBUG1_DEBUG_CMD_EN_MASK                               0x00000008
#define PKC_DEBUG1_DEBUG_INS_EXEC_CNT_SHIFT                        4
#define PKC_DEBUG1_DEBUG_INS_EXEC_CNT_MASK                         0x00000ff0
#define PKC_DEBUG1_DEBUG_VALID_INS_EXEC_CNT_SHIFT                  12
#define PKC_DEBUG1_DEBUG_VALID_INS_EXEC_CNT_MASK                   0x000ff000
#define PKC_DEBUG1_DEBUG_INS_STREAM_START_ADDR_SHIFT               20
#define PKC_DEBUG1_DEBUG_INS_STREAM_START_ADDR_MASK                0x0ff00000
#define PKC_DEBUG2                    0x0060
#define PKC_DEBUG2_DEBUG_OP_SEL_SHIFT                              0
#define PKC_DEBUG2_DEBUG_OP_SEL_MASK                               0x00000003
#define PKC_DEBUG2_DEBUG_MODEXP_IS_SAFE_SHIFT                      2
#define PKC_DEBUG2_DEBUG_MODEXP_IS_SAFE_MASK                       0x00000004
#define PKC_DEBUG2_DEBUG_RANDOM_TIMEOUT_ERR_SHIFT                  3
#define PKC_DEBUG2_DEBUG_RANDOM_TIMEOUT_ERR_MASK                   0x00000008
#define PKC_DEBUG2_DEBUG_ILLEGAL_INST_ERR_SHIFT                    4
#define PKC_DEBUG2_DEBUG_ILLEGAL_INST_ERR_MASK                     0x00000010
#define PKC_DEBUG2_DEBUG_DATA_RAM_OVERFLOW_ERR_SHIFT               5
#define PKC_DEBUG2_DEBUG_DATA_RAM_OVERFLOW_ERR_MASK                0x00000020
#define PKC_DEBUG2_DEBUG_INS_RAM_OVERFLOW_ERR_SHIFT                6
#define PKC_DEBUG2_DEBUG_INS_RAM_OVERFLOW_ERR_MASK                 0x00000040
#define PKC_DEBUG2_DEBUG_INS_STREAM_LEN_ZERO_ERR_SHIFT             7
#define PKC_DEBUG2_DEBUG_INS_STREAM_LEN_ZERO_ERR_MASK              0x00000080
#define PKC_DEBUG2_DEBUG_CTRL_EN_ZERO_ERR_SHIFT                    8
#define PKC_DEBUG2_DEBUG_CTRL_EN_ZERO_ERR_MASK                     0x00000100
#define PKC_DEBUG2_DEBUG_MODADD_LEN_ERR_SHIFT                      9
#define PKC_DEBUG2_DEBUG_MODADD_LEN_ERR_MASK                       0x00000200
#define PKC_DEBUG2_DEBUG_MODSUB_LEN_ERR_SHIFT                      10
#define PKC_DEBUG2_DEBUG_MODSUB_LEN_ERR_MASK                       0x00000400
#define PKC_DEBUG2_DEBUG_MODMUL_LEN_ERR_SHIFT                      11
#define PKC_DEBUG2_DEBUG_MODMUL_LEN_ERR_MASK                       0x00000800
#define PKC_DEBUG2_DEBUG_INTR_FUNCTION_SHIFT                       12
#define PKC_DEBUG2_DEBUG_INTR_FUNCTION_MASK                        0x00001000
#define PKC_DEBUG2_DEBUG_MODAAS_BUSY_SHIFT                         13
#define PKC_DEBUG2_DEBUG_MODAAS_BUSY_MASK                          0x00002000
#define PKC_DEBUG2_DEBUG_MODAAS_MODE_SHIFT                         14
#define PKC_DEBUG2_DEBUG_MODAAS_MODE_MASK                          0x0000c000
#define PKC_DEBUG2_DEBUG_MODMUL_BUSY_SHIFT                         16
#define PKC_DEBUG2_DEBUG_MODMUL_BUSY_MASK                          0x00010000
#define PKC_DEBUG2_DEBUG_MODEXP_BUSY_SHIFT                         17
#define PKC_DEBUG2_DEBUG_MODEXP_BUSY_MASK                          0x00020000
#define PKC_REGFILE_CGBYPASS          0x0064
#define PKC_REGFILE_CGBYPASS_REGFILE_CGBYPASS_SHIFT                0
#define PKC_REGFILE_CGBYPASS_REGFILE_CGBYPASS_MASK                 0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int pkc_version : 32;
    } reg;
} pkc_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pkc_busy     :  1;
        unsigned int random_ready :  1;
        unsigned int reserved_0   : 30;
    } reg;
} pkc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pkc_init   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} pkc_init_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pkc_start  :  1;
        unsigned int reserved_0 : 31;
    } reg;
} pkc_function_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ins_cmd0_en   :  1;
        unsigned int ins_cmd1_en   :  1;
        unsigned int ins_cmd2_en   :  1;
        unsigned int ins_stream_en :  1;
        unsigned int reserved_0    : 28;
    } reg;
} pkc_ins_ctrl_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ins_cmd0   : 32;
    } reg;
} pkc_ins_cmd0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ins_cmd1   : 32;
    } reg;
} pkc_ins_cmd1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ins_cmd2   : 32;
    } reg;
} pkc_ins_cmd2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ins_stream_start_addr :  8;
        unsigned int ins_stream_len        :  8;
        unsigned int reserved_0            : 16;
    } reg;
} pkc_ins_stream_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_length  :  6;
        unsigned int reserved_0 : 26;
    } reg;
} pkc_op_length_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int modmul_precalcu_nd_0 : 32;
    } reg;
} pkc_precalcu_nd_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int modmul_precalcu_nd_1 : 32;
    } reg;
} pkc_precalcu_nd_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int modmul_precalcu_nd_2 : 32;
    } reg;
} pkc_precalcu_nd_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int modmul_precalcu_nd_3 : 32;
    } reg;
} pkc_precalcu_nd_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int modexp_e_data : 32;
    } reg;
} pkc_modexp_exp_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int function_intr_raw_status  :  1;
        unsigned int exception_intr_raw_status :  1;
        unsigned int reserved_0                : 30;
    } reg;
} pkc_int_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int function_intr_masked_status  :  1;
        unsigned int exception_intr_masked_status :  1;
        unsigned int reserved_0                   : 30;
    } reg;
} pkc_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int function_intr_mask  :  1;
        unsigned int exception_intr_mask :  1;
        unsigned int reserved_0          : 30;
    } reg;
} pkc_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int function_intr_clear  :  1;
        unsigned int exception_intr_clear :  1;
        unsigned int reserved_0           : 30;
    } reg;
} pkc_int_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int random_timeout_err      :  1;
        unsigned int illegal_inst_err        :  1;
        unsigned int data_ram_overflow_err   :  1;
        unsigned int ins_ram_overflow_err    :  1;
        unsigned int ins_stream_len_zero_err :  1;
        unsigned int ctrl_en_zero_err        :  1;
        unsigned int modadd_len_err          :  1;
        unsigned int modsub_len_err          :  1;
        unsigned int modmul_len_err          :  1;
        unsigned int reserved_0              : 23;
    } reg;
} pkc_debug_error_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int random_timeout_err_clear      :  1;
        unsigned int illegal_inst_err_clear        :  1;
        unsigned int data_ram_overflow_err_clear   :  1;
        unsigned int ins_ram_overflow_err_clear    :  1;
        unsigned int ins_stream_len_zero_err_clear :  1;
        unsigned int ctrl_en_zero_err_clear        :  1;
        unsigned int modadd_len_err_clear          :  1;
        unsigned int modsub_len_err_clear          :  1;
        unsigned int modmul_len_err_clear          :  1;
        unsigned int reserved_0                    : 23;
    } reg;
} pkc_debug_error_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int valid_ins_exec_cnt :  8;
        unsigned int reserved_0         : 24;
    } reg;
} pkc_debug_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tp_ela_group_sel :  4;
        unsigned int reserved_0       : 28;
    } reg;
} pkc_test_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_random_ready          :  1;
        unsigned int debug_pkc_busy              :  1;
        unsigned int debug_stream_en             :  1;
        unsigned int debug_cmd_en                :  1;
        unsigned int debug_ins_exec_cnt          :  8;
        unsigned int debug_valid_ins_exec_cnt    :  8;
        unsigned int debug_ins_stream_start_addr :  8;
        unsigned int reserved_0                  :  4;
    } reg;
} pkc_debug1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_op_sel                  :  2;
        unsigned int debug_modexp_is_safe          :  1;
        unsigned int debug_random_timeout_err      :  1;
        unsigned int debug_illegal_inst_err        :  1;
        unsigned int debug_data_ram_overflow_err   :  1;
        unsigned int debug_ins_ram_overflow_err    :  1;
        unsigned int debug_ins_stream_len_zero_err :  1;
        unsigned int debug_ctrl_en_zero_err        :  1;
        unsigned int debug_modadd_len_err          :  1;
        unsigned int debug_modsub_len_err          :  1;
        unsigned int debug_modmul_len_err          :  1;
        unsigned int debug_intr_function           :  1;
        unsigned int debug_modaas_busy             :  1;
        unsigned int debug_modaas_mode             :  2;
        unsigned int debug_modmul_busy             :  1;
        unsigned int debug_modexp_busy             :  1;
        unsigned int reserved_0                    : 14;
    } reg;
} pkc_debug2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int regfile_cgbypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pkc_regfile_cgbypass_t;

#endif
