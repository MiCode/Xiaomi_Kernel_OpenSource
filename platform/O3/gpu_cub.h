/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for gpu_cub
 *
 */

#ifndef __GPU_CUB_REGIF_H__
#define __GPU_CUB_REGIF_H__

#define GPU_CUB_PAXC_NO_PENDING_STATUS        0x0000
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU0_NO_PENDING_SHIFT       0
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU0_NO_PENDING_MASK        0x00000001
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU1_NO_PENDING_SHIFT       1
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU1_NO_PENDING_MASK        0x00000002
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU2_NO_PENDING_SHIFT       2
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU2_NO_PENDING_MASK        0x00000004
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU3_NO_PENDING_SHIFT       3
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU3_NO_PENDING_MASK        0x00000008
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU_TCU_NO_PENDING_SHIFT    4
#define GPU_CUB_PAXC_NO_PENDING_STATUS_PAXC_GPU_TCU_NO_PENDING_MASK     0x00000010
#define GPU_CUB_UB_NO_PENDING_STATUS          0x0010
#define GPU_CUB_UB_NO_PENDING_STATUS_UB_NO_PENDING_SHIFT                0
#define GPU_CUB_UB_NO_PENDING_STATUS_UB_NO_PENDING_MASK                 0x00000001
#define GPU_CUB_INTR_PAXC_STATUS              0x0020
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU0_SHIFT               0
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU0_MASK                0x00000001
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU1_SHIFT               1
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU1_MASK                0x00000002
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU2_SHIFT               2
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU2_MASK                0x00000004
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU3_SHIFT               3
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU3_MASK                0x00000008
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU_TCU_SHIFT            4
#define GPU_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_GPU_TCU_MASK             0x00000010
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU0_SHIFT               5
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU0_MASK                0x00000020
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU1_SHIFT               6
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU1_MASK                0x00000040
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU2_SHIFT               7
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU2_MASK                0x00000080
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU3_SHIFT               8
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPU3_MASK                0x00000100
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPUTCU_SHIFT             9
#define GPU_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_GPUTCU_MASK              0x00000200
#define GPU_CUB_INTR_AA_STATUS                0x0030
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU0_WRAP_SHIFT               0
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU0_WRAP_MASK                0x00000001
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU1_WRAP_SHIFT               1
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU1_WRAP_MASK                0x00000002
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU2_WRAP_SHIFT               2
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU2_WRAP_MASK                0x00000004
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU3_WRAP_SHIFT               3
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU3_WRAP_MASK                0x00000008
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU_TCU_WRAP_SHIFT            4
#define GPU_CUB_INTR_AA_STATUS_INTR_UB_AA_GPU_TCU_WRAP_MASK             0x00000010
#define GPU_CUB_INT_UB_STATUS                 0x0040
#define GPU_CUB_INT_UB_STATUS_INTR_UB_RAW_SHIFT                         0
#define GPU_CUB_INT_UB_STATUS_INTR_UB_RAW_MASK                          0x00000001
#define GPU_CUB_INT_UB_STATUS_INTR_UB_ACPU_SHIFT                        1
#define GPU_CUB_INT_UB_STATUS_INTR_UB_ACPU_MASK                         0x00000002
#define GPU_CUB_INT_UB_STATUS_INTR_UB_SH_SHIFT                          2
#define GPU_CUB_INT_UB_STATUS_INTR_UB_SH_MASK                           0x00000004
#define GPU_CUB_INT_UB_STATUS_INTR_UB_LPCORE_SHIFT                      3
#define GPU_CUB_INT_UB_STATUS_INTR_UB_LPCORE_MASK                       0x00000008
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_ACPU_SHIFT                   8
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_ACPU_MASK                    0x00000100
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_SH_SHIFT                     9
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_SH_MASK                      0x00000200
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_LPCORE_SHIFT                 10
#define GPU_CUB_INT_UB_STATUS_INTR_UB_MASK_LPCORE_MASK                  0x00000400
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_ACPU_SHIFT                  16
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_ACPU_MASK                   0x00010000
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_SHIFT                17
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_MASK                 0x00020000
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_SHIFT             18
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_MASK              0x00040000
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_SHIFT           19
#define GPU_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_MASK            0x00080000
#define GPU_CUB_PAXC_PCT_IDLE_STATUS          0x0050
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU0_TPAC_PCT_RD_IDLE_SHIFT   0
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU0_TPAC_PCT_RD_IDLE_MASK    0x00000001
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU0_TPAC_PCT_WR_IDLE_SHIFT   1
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU0_TPAC_PCT_WR_IDLE_MASK    0x00000002
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU1_TPAC_PCT_RD_IDLE_SHIFT   2
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU1_TPAC_PCT_RD_IDLE_MASK    0x00000004
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU1_TPAC_PCT_WR_IDLE_SHIFT   3
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU1_TPAC_PCT_WR_IDLE_MASK    0x00000008
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU2_TPAC_PCT_RD_IDLE_SHIFT   4
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU2_TPAC_PCT_RD_IDLE_MASK    0x00000010
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU2_TPAC_PCT_WR_IDLE_SHIFT   5
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU2_TPAC_PCT_WR_IDLE_MASK    0x00000020
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU3_TPAC_PCT_RD_IDLE_SHIFT   6
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU3_TPAC_PCT_RD_IDLE_MASK    0x00000040
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU3_TPAC_PCT_WR_IDLE_SHIFT   7
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU3_TPAC_PCT_WR_IDLE_MASK    0x00000080
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU_TCU_TPAC_PCT_RD_IDLE_SHIFT 8
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU_TCU_TPAC_PCT_RD_IDLE_MASK  0x00000100
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU_TCU_TPAC_PCT_WR_IDLE_SHIFT 9
#define GPU_CUB_PAXC_PCT_IDLE_STATUS_PAXC_GPU_TCU_TPAC_PCT_WR_IDLE_MASK  0x00000200
#define GPU_CUB_PSEL_CLK_CFG_BYPASS           0x0100
#define GPU_CUB_PSEL_CLK_CFG_BYPASS_PSEL_CLK_CFG_BYPASS_SHIFT           0
#define GPU_CUB_PSEL_CLK_CFG_BYPASS_PSEL_CLK_CFG_BYPASS_MASK            0x00000001
#define GPU_CUB_THE_ENDING_REG                0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_gpu0_no_pending    :  1;
        unsigned int paxc_gpu1_no_pending    :  1;
        unsigned int paxc_gpu2_no_pending    :  1;
        unsigned int paxc_gpu3_no_pending    :  1;
        unsigned int paxc_gpu_tcu_no_pending :  1;
        unsigned int reserved_0              : 27;
    } reg;
} gpu_cub_paxc_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_no_pending :  1;
        unsigned int reserved_0    : 31;
    } reg;
} gpu_cub_ub_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_paxc_gpu0    :  1;
        unsigned int intr_err_paxc_gpu1    :  1;
        unsigned int intr_err_paxc_gpu2    :  1;
        unsigned int intr_err_paxc_gpu3    :  1;
        unsigned int intr_err_paxc_gpu_tcu :  1;
        unsigned int intr_sts_paxc_gpu0    :  1;
        unsigned int intr_sts_paxc_gpu1    :  1;
        unsigned int intr_sts_paxc_gpu2    :  1;
        unsigned int intr_sts_paxc_gpu3    :  1;
        unsigned int intr_sts_paxc_gputcu  :  1;
        unsigned int reserved_0            : 22;
    } reg;
} gpu_cub_intr_paxc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_gpu0_wrap    :  1;
        unsigned int intr_ub_aa_gpu1_wrap    :  1;
        unsigned int intr_ub_aa_gpu2_wrap    :  1;
        unsigned int intr_ub_aa_gpu3_wrap    :  1;
        unsigned int intr_ub_aa_gpu_tcu_wrap :  1;
        unsigned int reserved_0              : 27;
    } reg;
} gpu_cub_intr_aa_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_raw               :  1;
        unsigned int intr_ub_acpu              :  1;
        unsigned int intr_ub_sh                :  1;
        unsigned int intr_ub_lpcore            :  1;
        unsigned int reserved_0                :  4;
        unsigned int intr_ub_mask_acpu         :  1;
        unsigned int intr_ub_mask_sh           :  1;
        unsigned int intr_ub_mask_lpcore       :  1;
        unsigned int reserved_1                :  5;
        unsigned int intr_sts_paxc_acpu        :  1;
        unsigned int intr_sts_paxc_lpcore      :  1;
        unsigned int intr_sts_paxc_mask_acpu   :  1;
        unsigned int intr_sts_paxc_mask_lpcore :  1;
        unsigned int reserved_2                : 12;
    } reg;
} gpu_cub_int_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_gpu0_tpac_pct_rd_idle    :  1;
        unsigned int paxc_gpu0_tpac_pct_wr_idle    :  1;
        unsigned int paxc_gpu1_tpac_pct_rd_idle    :  1;
        unsigned int paxc_gpu1_tpac_pct_wr_idle    :  1;
        unsigned int paxc_gpu2_tpac_pct_rd_idle    :  1;
        unsigned int paxc_gpu2_tpac_pct_wr_idle    :  1;
        unsigned int paxc_gpu3_tpac_pct_rd_idle    :  1;
        unsigned int paxc_gpu3_tpac_pct_wr_idle    :  1;
        unsigned int paxc_gpu_tcu_tpac_pct_rd_idle :  1;
        unsigned int paxc_gpu_tcu_tpac_pct_wr_idle :  1;
        unsigned int reserved_0                    : 22;
    } reg;
} gpu_cub_paxc_pct_idle_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int psel_clk_cfg_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} gpu_cub_psel_clk_cfg_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} gpu_cub_the_ending_reg_t;

#endif
