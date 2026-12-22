/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cpu_cub_s
 *
 */

#ifndef __CPU_CUB_S_REGIF_H__
#define __CPU_CUB_S_REGIF_H__

#define CPU_CUB_S_PAXC_NO_PENDING_STATUS          0x0000
#define CPU_CUB_S_UB_NO_PENDING_STATUS            0x0010
#define CPU_CUB_S_UB_NO_PENDING_STATUS_UB_NO_PENDING_SHIFT   0
#define CPU_CUB_S_UB_NO_PENDING_STATUS_UB_NO_PENDING_MASK    0x00000001
#define CPU_CUB_S_INTR_PAXC_STATUS                0x0020
#define CPU_CUB_S_INTR_AA_STATUS                  0x0030
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU0_WRAP_SHIFT 0
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU0_WRAP_MASK  0x00000001
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU1_WRAP_SHIFT 1
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU1_WRAP_MASK  0x00000002
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU2_WRAP_SHIFT 2
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU2_WRAP_MASK  0x00000004
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU3_WRAP_SHIFT 3
#define CPU_CUB_S_INTR_AA_STATUS_INTR_UB_AA_S_CPU3_WRAP_MASK  0x00000008
#define CPU_CUB_S_INT_UB_STATUS                   0x0040
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_RAW_SHIFT            0
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_RAW_MASK             0x00000001
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_ACPU_SHIFT           1
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_ACPU_MASK            0x00000002
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_SH_SHIFT             2
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_SH_MASK              0x00000004
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_LPCORE_SHIFT         3
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_LPCORE_MASK          0x00000008
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_ACPU_SHIFT      8
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_ACPU_MASK       0x00000100
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_SH_SHIFT        9
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_SH_MASK         0x00000200
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_LPCORE_SHIFT    10
#define CPU_CUB_S_INT_UB_STATUS_INTR_UB_MASK_LPCORE_MASK     0x00000400
#define CPU_CUB_S_PD_PC_STATUS                    0x0050
#define CPU_CUB_S_PD_PC_STATUS_PWR_DFX_SHIFT                 0
#define CPU_CUB_S_PD_PC_STATUS_PWR_DFX_MASK                  0x00000007
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_CKG_BYP_SHIFT           4
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_CKG_BYP_MASK            0x00000010
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_CKG_STAT_SHIFT          5
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_CKG_STAT_MASK           0x00000020
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_PD_IDLE_SHIFT           6
#define CPU_CUB_S_PD_PC_STATUS_PD_PC_PD_IDLE_MASK            0x00000040
#define CPU_CUB_S_THE_ENDING_REG                  0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} cpu_cub_s_paxc_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_no_pending :  1;
        unsigned int reserved_0    : 31;
    } reg;
} cpu_cub_s_ub_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} cpu_cub_s_intr_paxc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_s_cpu0_wrap :  1;
        unsigned int intr_ub_aa_s_cpu1_wrap :  1;
        unsigned int intr_ub_aa_s_cpu2_wrap :  1;
        unsigned int intr_ub_aa_s_cpu3_wrap :  1;
        unsigned int reserved_0             : 28;
    } reg;
} cpu_cub_s_intr_aa_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_raw         :  1;
        unsigned int intr_ub_acpu        :  1;
        unsigned int intr_ub_sh          :  1;
        unsigned int intr_ub_lpcore      :  1;
        unsigned int reserved_0          :  4;
        unsigned int intr_ub_mask_acpu   :  1;
        unsigned int intr_ub_mask_sh     :  1;
        unsigned int intr_ub_mask_lpcore :  1;
        unsigned int reserved_1          : 21;
    } reg;
} cpu_cub_s_int_ub_status_t;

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
} cpu_cub_s_pd_pc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} cpu_cub_s_the_ending_reg_t;

#endif
