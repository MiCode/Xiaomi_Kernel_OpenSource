/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for m2_cub
 *
 */

#ifndef __M2_CUB_REGIF_H__
#define __M2_CUB_REGIF_H__

#define M2_CUB_PAXC_NO_PENDING_STATUS       0x0000
#define M2_CUB_PAXC_NO_PENDING_STATUS_PAXC_M2_0_NO_PENDING_SHIFT       0
#define M2_CUB_PAXC_NO_PENDING_STATUS_PAXC_M2_0_NO_PENDING_MASK        0x00000001
#define M2_CUB_PAXC_NO_PENDING_STATUS_PAXC_M2_1_NO_PENDING_SHIFT       1
#define M2_CUB_PAXC_NO_PENDING_STATUS_PAXC_M2_1_NO_PENDING_MASK        0x00000002
#define M2_CUB_UB_NO_PENDING_STATUS         0x0010
#define M2_CUB_UB_NO_PENDING_STATUS_UB_NO_PENDING_SHIFT                0
#define M2_CUB_UB_NO_PENDING_STATUS_UB_NO_PENDING_MASK                 0x00000001
#define M2_CUB_INTR_PAXC_STATUS             0x0020
#define M2_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_M2_0_SHIFT               0
#define M2_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_M2_0_MASK                0x00000001
#define M2_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_M2_1_SHIFT               1
#define M2_CUB_INTR_PAXC_STATUS_INTR_ERR_PAXC_M2_1_MASK                0x00000002
#define M2_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_M2_0_SHIFT               2
#define M2_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_M2_0_MASK                0x00000004
#define M2_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_M2_1_SHIFT               3
#define M2_CUB_INTR_PAXC_STATUS_INTR_STS_PAXC_M2_1_MASK                0x00000008
#define M2_CUB_INTR_AA_STATUS               0x0030
#define M2_CUB_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB0_ASYNC_WRAP_SHIFT 0
#define M2_CUB_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB0_ASYNC_WRAP_MASK  0x00000001
#define M2_CUB_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB1_ASYNC_WRAP_SHIFT 1
#define M2_CUB_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB1_ASYNC_WRAP_MASK  0x00000002
#define M2_CUB_INT_UB_STATUS                0x0040
#define M2_CUB_INT_UB_STATUS_INTR_UB_RAW_SHIFT                         0
#define M2_CUB_INT_UB_STATUS_INTR_UB_RAW_MASK                          0x00000001
#define M2_CUB_INT_UB_STATUS_INTR_UB_ACPU_SHIFT                        1
#define M2_CUB_INT_UB_STATUS_INTR_UB_ACPU_MASK                         0x00000002
#define M2_CUB_INT_UB_STATUS_INTR_UB_SH_SHIFT                          2
#define M2_CUB_INT_UB_STATUS_INTR_UB_SH_MASK                           0x00000004
#define M2_CUB_INT_UB_STATUS_INTR_UB_LPCORE_SHIFT                      3
#define M2_CUB_INT_UB_STATUS_INTR_UB_LPCORE_MASK                       0x00000008
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_ACPU_SHIFT                   8
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_ACPU_MASK                    0x00000100
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_SH_SHIFT                     9
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_SH_MASK                      0x00000200
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_LPCORE_SHIFT                 10
#define M2_CUB_INT_UB_STATUS_INTR_UB_MASK_LPCORE_MASK                  0x00000400
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_ACPU_SHIFT                  16
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_ACPU_MASK                   0x00010000
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_SHIFT                17
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_MASK                 0x00020000
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_SHIFT             18
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_MASK              0x00040000
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_SHIFT           19
#define M2_CUB_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_MASK            0x00080000
#define M2_CUB_PAXC_PCT_IDLE_STATUS         0x0050
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_0_TPAC_PCT_RD_IDLE_SHIFT   0
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_0_TPAC_PCT_RD_IDLE_MASK    0x00000001
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_0_TPAC_PCT_WR_IDLE_SHIFT   1
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_0_TPAC_PCT_WR_IDLE_MASK    0x00000002
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_1_TPAC_PCT_RD_IDLE_SHIFT   2
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_1_TPAC_PCT_RD_IDLE_MASK    0x00000004
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_1_TPAC_PCT_WR_IDLE_SHIFT   3
#define M2_CUB_PAXC_PCT_IDLE_STATUS_PAXC_M2_1_TPAC_PCT_WR_IDLE_MASK    0x00000008
#define M2_CUB_PD_PC_STATUS                 0x0060
#define M2_CUB_PD_PC_STATUS_PWR_DFX_SHIFT                              0
#define M2_CUB_PD_PC_STATUS_PWR_DFX_MASK                               0x00000007
#define M2_CUB_PD_PC_STATUS_PD_PC_CKG_BYP_SHIFT                        4
#define M2_CUB_PD_PC_STATUS_PD_PC_CKG_BYP_MASK                         0x00000010
#define M2_CUB_PD_PC_STATUS_PD_PC_CKG_STAT_SHIFT                       5
#define M2_CUB_PD_PC_STATUS_PD_PC_CKG_STAT_MASK                        0x00000020
#define M2_CUB_PD_PC_STATUS_PD_PC_PD_IDLE_SHIFT                        6
#define M2_CUB_PD_PC_STATUS_PD_PC_PD_IDLE_MASK                         0x00000040
#define M2_CUB_PSEL_CLK_CFG_BYPASS          0x0100
#define M2_CUB_PSEL_CLK_CFG_BYPASS_PSEL_CLK_CFG_BYPASS_SHIFT           0
#define M2_CUB_PSEL_CLK_CFG_BYPASS_PSEL_CLK_CFG_BYPASS_MASK            0x00000001
#define M2_CUB_THE_ENDING_REG               0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_m2_0_no_pending :  1;
        unsigned int paxc_m2_1_no_pending :  1;
        unsigned int reserved_0           : 30;
    } reg;
} m2_cub_paxc_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_no_pending :  1;
        unsigned int reserved_0    : 31;
    } reg;
} m2_cub_ub_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_paxc_m2_0 :  1;
        unsigned int intr_err_paxc_m2_1 :  1;
        unsigned int intr_sts_paxc_m2_0 :  1;
        unsigned int intr_sts_paxc_m2_1 :  1;
        unsigned int reserved_0         : 28;
    } reg;
} m2_cub_intr_paxc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_m2nub_syscub0_async_wrap :  1;
        unsigned int intr_ub_aa_m2nub_syscub1_async_wrap :  1;
        unsigned int reserved_0                          : 30;
    } reg;
} m2_cub_intr_aa_status_t;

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
} m2_cub_int_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_m2_0_tpac_pct_rd_idle :  1;
        unsigned int paxc_m2_0_tpac_pct_wr_idle :  1;
        unsigned int paxc_m2_1_tpac_pct_rd_idle :  1;
        unsigned int paxc_m2_1_tpac_pct_wr_idle :  1;
        unsigned int reserved_0                 : 28;
    } reg;
} m2_cub_paxc_pct_idle_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwr_dfx        :  3;
        unsigned int reserved_0     :  1;
        unsigned int pd_pc_ckg_byp  :  1;
        unsigned int pd_pc_ckg_stat :  1;
        unsigned int pd_pc_pd_idle  :  1;
        unsigned int reserved_1     : 25;
    } reg;
} m2_cub_pd_pc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int psel_clk_cfg_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} m2_cub_psel_clk_cfg_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} m2_cub_the_ending_reg_t;

#endif
