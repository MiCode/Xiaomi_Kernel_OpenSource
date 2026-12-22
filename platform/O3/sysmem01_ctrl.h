/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for sysmem01_ctrl
 *
 */

#ifndef __SYSMEM01_CTRL_REGIF_H__
#define __SYSMEM01_CTRL_REGIF_H__

#define SYSMEM01_CTRL_NO_PENDING_STATUS                     0x0000
#define SYSMEM01_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_0_SHIFT              0
#define SYSMEM01_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_0_MASK               0x00000001
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_0_SHIFT           1
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_0_MASK            0x00000002
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_0_SHIFT           2
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_0_MASK            0x00000004
#define SYSMEM01_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_1_SHIFT              3
#define SYSMEM01_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_1_MASK               0x00000008
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_1_SHIFT           4
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_1_MASK            0x00000010
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_1_SHIFT           5
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_1_MASK            0x00000020
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_0_SHIFT     6
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_0_MASK      0x00000040
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_1_SHIFT     7
#define SYSMEM01_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_1_MASK      0x00000080
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS                     0x0020
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT0_UHA0_WRAP_SHIFT    0
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT0_UHA0_WRAP_MASK     0x00000001
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA0_WRAP_SHIFT         1
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA0_WRAP_MASK          0x00000002
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA0_WRAP_SHIFT         2
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA0_WRAP_MASK          0x00000004
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_0_SHIFT               3
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_0_MASK                0x00000008
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_0_SHIFT              4
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_0_MASK               0x00000010
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_USA_0_SHIFT                   5
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_USA_0_MASK                    0x00000020
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU0_WRAP_SHIFT       6
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU0_WRAP_MASK        0x00000040
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT1_UHA1_WRAP_SHIFT    7
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT1_UHA1_WRAP_MASK     0x00000080
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA1_WRAP_SHIFT         8
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA1_WRAP_MASK          0x00000100
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA1_WRAP_SHIFT         9
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA1_WRAP_MASK          0x00000200
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_1_SHIFT               10
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_1_MASK                0x00000400
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_1_SHIFT              11
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_1_MASK               0x00000800
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_USA_1_SHIFT                   12
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_USA_1_MASK                    0x00001000
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU1_WRAP_SHIFT       13
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU1_WRAP_MASK        0x00002000
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_SCANDUMP_SHIFT                16
#define SYSMEM01_CTRL_INTR_UB_IP_STATUS_INTR_SCANDUMP_MASK                 0x00010000
#define SYSMEM01_CTRL_INT_UB_STATUS                         0x0040
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_SHIFT                    0
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK                     0x00000001
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_ACPU_SHIFT               1
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_ACPU_MASK                0x00000002
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_SH_SHIFT                 2
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_SH_MASK                  0x00000004
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_LPCORE_SHIFT             3
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_LPCORE_MASK              0x00000008
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_ACPU_SHIFT          8
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_ACPU_MASK           0x00000100
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_SH_SHIFT            9
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_SH_MASK             0x00000200
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_LPCORE_SHIFT        10
#define SYSMEM01_CTRL_INT_UB_STATUS_INTR_SYSMEM01_MASK_LPCORE_MASK         0x00000400
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG                 0x0050
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_ICFG_CKG_BYPASS_0_SHIFT        0
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_ICFG_CKG_BYPASS_0_MASK         0x00000001
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_PERF_GATE_BYPASS_0_SHIFT       1
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_PERF_GATE_BYPASS_0_MASK        0x00000002
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_ICFG_CKG_BYPASS_1_SHIFT        2
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_ICFG_CKG_BYPASS_1_MASK         0x00000004
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_PERF_GATE_BYPASS_1_SHIFT       3
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_CFG_PERF_GATE_BYPASS_1_MASK        0x00000008
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_STATUS              0x0054
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_0_SHIFT  0
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_0_MASK   0x00000001
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_1_SHIFT  1
#define SYSMEM01_CTRL_SYSMEM01_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_1_MASK   0x00000002
#define SYSMEM01_CTRL_INTR_UB_PTRACE                        0x0060
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_ACPU_SHIFT            0
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_ACPU_MASK             0x00000001
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_ACPU_SHIFT            1
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_ACPU_MASK             0x00000002
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_LPMCU_SHIFT           2
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_LPMCU_MASK            0x00000004
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_LPMCU_SHIFT           3
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_LPMCU_MASK            0x00000008
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_MSK_ACPU_SHIFT        4
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_MSK_ACPU_MASK         0x00000010
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_MSK_ACPU_SHIFT        5
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_MSK_ACPU_MASK         0x00000020
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_MSK_LPMCU_SHIFT       6
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_MSK_LPMCU_MASK        0x00000040
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_MSK_LPMCU_SHIFT       7
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_MSK_LPMCU_MASK        0x00000080
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_MSK_ACPU_SHIFT           8
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_MSK_ACPU_MASK            0x00000100
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_MSK_ACPU_SHIFT           9
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_MSK_ACPU_MASK            0x00000200
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_MSK_LPMCU_SHIFT          10
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_MSK_LPMCU_MASK           0x00000400
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_MSK_LPMCU_SHIFT          11
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_MSK_LPMCU_MASK           0x00000800
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_SHIFT                 12
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE0_MASK                  0x00001000
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_SHIFT                 13
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE1_MASK                  0x00002000
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_SHIFT                    14
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA0_MASK                     0x00004000
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_SHIFT                    15
#define SYSMEM01_CTRL_INTR_UB_PTRACE_INTR_TM_USA1_MASK                     0x00008000
#define SYSMEM01_CTRL_PD_PC_STATUS                          0x0064
#define SYSMEM01_CTRL_PD_PC_STATUS_PWR_DFX_SHIFT                           0
#define SYSMEM01_CTRL_PD_PC_STATUS_PWR_DFX_MASK                            0x00000007
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_CKG_BYP_SHIFT                     4
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_CKG_BYP_MASK                      0x00000010
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_CKG_STAT_SHIFT                    5
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_CKG_STAT_MASK                     0x00000020
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_PD_IDLE_SHIFT                     6
#define SYSMEM01_CTRL_PD_PC_STATUS_PD_PC_PD_IDLE_MASK                      0x00000040
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_CLR                  0x2000
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_CLR_NSFW_SYSMEM0_PERROR_CLEAR_SHIFT 0
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR                      0x2004
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_NSFW_SYSMEM0_PERROR_ERROR_SHIFT     0
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_NSFW_SYSMEM0_PERROR_ERROR_MASK      0x00000001
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_MID                  0x2008
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_MID_NSFW_SYSMEM0_PERROR_MID_SHIFT   0
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_MID_NSFW_SYSMEM0_PERROR_MID_MASK    0x000000ff
#define SYSMEM01_CTRL_SYSMEM0_NSFW_ERR_ADDR                 0x200c
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_CLR                  0x2010
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_CLR_NSFW_SYSMEM1_PERROR_CLEAR_SHIFT 0
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR                      0x2014
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_NSFW_SYSMEM1_PERROR_ERROR_SHIFT     0
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_NSFW_SYSMEM1_PERROR_ERROR_MASK      0x00000001
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_MID                  0x2018
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_MID_NSFW_SYSMEM1_PERROR_MID_SHIFT   0
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_MID_NSFW_SYSMEM1_PERROR_MID_MASK    0x000000ff
#define SYSMEM01_CTRL_SYSMEM1_NSFW_ERR_ADDR                 0x201c
#define SYSMEM01_CTRL_SYSMEM01_RAM_CTRL_BUS_0               0x2060
#define SYSMEM01_CTRL_SYSMEM01_RAM_CTRL_BUS_1               0x2064
#define SYSMEM01_CTRL_SYSMEM01_RAM_CTRL_BUS_2               0x2068
#define SYSMEM01_CTRL_THE_ENDING_REG                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_0          :  1;
        unsigned int usa_rd_nopending_0       :  1;
        unsigned int usa_wr_nopending_0       :  1;
        unsigned int uha_nopending_1          :  1;
        unsigned int usa_rd_nopending_1       :  1;
        unsigned int usa_wr_nopending_1       :  1;
        unsigned int usa_dmc_ost_drain_done_0 :  1;
        unsigned int usa_dmc_ost_drain_done_1 :  1;
        unsigned int reserved_0               : 24;
    } reg;
} sysmem01_ctrl_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_srt0_uha0_wrap :  1;
        unsigned int intr_ub_aa_uha0_wrap      :  1;
        unsigned int intr_ub_aa_usa0_wrap      :  1;
        unsigned int intr_uha_err_0            :  1;
        unsigned int intr_uha_func_0           :  1;
        unsigned int intr_usa_0                :  1;
        unsigned int intr_ub_aa_m_cpu0_wrap    :  1;
        unsigned int intr_ub_aa_srt1_uha1_wrap :  1;
        unsigned int intr_ub_aa_uha1_wrap      :  1;
        unsigned int intr_ub_aa_usa1_wrap      :  1;
        unsigned int intr_uha_err_1            :  1;
        unsigned int intr_uha_func_1           :  1;
        unsigned int intr_usa_1                :  1;
        unsigned int intr_ub_aa_m_cpu1_wrap    :  1;
        unsigned int reserved_0                :  2;
        unsigned int intr_scandump             :  1;
        unsigned int reserved_1                : 15;
    } reg;
} sysmem01_ctrl_intr_ub_ip_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sysmem01             :  1;
        unsigned int intr_sysmem01_acpu        :  1;
        unsigned int intr_sysmem01_sh          :  1;
        unsigned int intr_sysmem01_lpcore      :  1;
        unsigned int reserved_0                :  4;
        unsigned int intr_sysmem01_mask_acpu   :  1;
        unsigned int intr_sysmem01_mask_sh     :  1;
        unsigned int intr_sysmem01_mask_lpcore :  1;
        unsigned int reserved_1                : 21;
    } reg;
} sysmem01_ctrl_int_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icfg_ckg_bypass_0  :  1;
        unsigned int perf_gate_bypass_0 :  1;
        unsigned int icfg_ckg_bypass_1  :  1;
        unsigned int perf_gate_bypass_1 :  1;
        unsigned int reserved_0         : 28;
    } reg;
} sysmem01_ctrl_sysmem01_cub_perf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_0 :  1;
        unsigned int idle_flag_perfstat_1 :  1;
        unsigned int reserved_0           : 30;
    } reg;
} sysmem01_ctrl_sysmem01_cub_perf_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_ptrace0_acpu      :  1;
        unsigned int intr_ub_ptrace1_acpu      :  1;
        unsigned int intr_ub_ptrace0_lpmcu     :  1;
        unsigned int intr_ub_ptrace1_lpmcu     :  1;
        unsigned int intr_ub_ptrace0_msk_acpu  :  1;
        unsigned int intr_ub_ptrace1_msk_acpu  :  1;
        unsigned int intr_ub_ptrace0_msk_lpmcu :  1;
        unsigned int intr_ub_ptrace1_msk_lpmcu :  1;
        unsigned int intr_tm_usa0_msk_acpu     :  1;
        unsigned int intr_tm_usa1_msk_acpu     :  1;
        unsigned int intr_tm_usa0_msk_lpmcu    :  1;
        unsigned int intr_tm_usa1_msk_lpmcu    :  1;
        unsigned int intr_ub_ptrace0           :  1;
        unsigned int intr_ub_ptrace1           :  1;
        unsigned int intr_tm_usa0              :  1;
        unsigned int intr_tm_usa1              :  1;
        unsigned int reserved_0                : 16;
    } reg;
} sysmem01_ctrl_intr_ub_ptrace_t;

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
} sysmem01_ctrl_pd_pc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem0_perror_clear :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem01_ctrl_sysmem0_nsfw_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem0_perror_error :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem01_ctrl_sysmem0_nsfw_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem0_perror_mid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} sysmem01_ctrl_sysmem0_nsfw_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem0_perror_addr : 32;
    } reg;
} sysmem01_ctrl_sysmem0_nsfw_err_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem1_perror_clear :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem01_ctrl_sysmem1_nsfw_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem1_perror_error :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem01_ctrl_sysmem1_nsfw_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem1_perror_mid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} sysmem01_ctrl_sysmem1_nsfw_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem1_perror_addr : 32;
    } reg;
} sysmem01_ctrl_sysmem1_nsfw_err_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_0 : 32;
    } reg;
} sysmem01_ctrl_sysmem01_ram_ctrl_bus_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_1 : 32;
    } reg;
} sysmem01_ctrl_sysmem01_ram_ctrl_bus_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_2 : 32;
    } reg;
} sysmem01_ctrl_sysmem01_ram_ctrl_bus_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} sysmem01_ctrl_the_ending_reg_t;

#endif
