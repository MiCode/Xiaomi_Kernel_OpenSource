/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for sysmem23_ctrl
 *
 */

#ifndef __SYSMEM23_CTRL_REGIF_H__
#define __SYSMEM23_CTRL_REGIF_H__

#define SYSMEM23_CTRL_NO_PENDING_STATUS                     0x0000
#define SYSMEM23_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_2_SHIFT              0
#define SYSMEM23_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_2_MASK               0x00000001
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_2_SHIFT           1
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_2_MASK            0x00000002
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_2_SHIFT           2
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_2_MASK            0x00000004
#define SYSMEM23_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_3_SHIFT              3
#define SYSMEM23_CTRL_NO_PENDING_STATUS_UHA_NOPENDING_3_MASK               0x00000008
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_3_SHIFT           4
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_RD_NOPENDING_3_MASK            0x00000010
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_3_SHIFT           5
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_WR_NOPENDING_3_MASK            0x00000020
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_2_SHIFT     6
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_2_MASK      0x00000040
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_3_SHIFT     7
#define SYSMEM23_CTRL_NO_PENDING_STATUS_USA_DMC_OST_DRAIN_DONE_3_MASK      0x00000080
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS                     0x0020
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT2_UHA2_WRAP_SHIFT    0
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT2_UHA2_WRAP_MASK     0x00000001
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA2_WRAP_SHIFT         1
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA2_WRAP_MASK          0x00000002
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA2_WRAP_SHIFT         2
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA2_WRAP_MASK          0x00000004
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_2_SHIFT               3
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_2_MASK                0x00000008
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_2_SHIFT              4
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_2_MASK               0x00000010
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_USA_2_SHIFT                   5
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_USA_2_MASK                    0x00000020
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU2_WRAP_SHIFT       6
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU2_WRAP_MASK        0x00000040
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT3_UHA3_WRAP_SHIFT    7
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_SRT3_UHA3_WRAP_MASK     0x00000080
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA3_WRAP_SHIFT         8
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_UHA3_WRAP_MASK          0x00000100
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA3_WRAP_SHIFT         9
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_USA3_WRAP_MASK          0x00000200
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_3_SHIFT               10
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_ERR_3_MASK                0x00000400
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_3_SHIFT              11
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UHA_FUNC_3_MASK               0x00000800
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_USA_3_SHIFT                   12
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_USA_3_MASK                    0x00001000
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU3_WRAP_SHIFT       13
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_UB_AA_M_CPU3_WRAP_MASK        0x00002000
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_SCANDUMP_SHIFT                16
#define SYSMEM23_CTRL_INTR_UB_IP_STATUS_INTR_SCANDUMP_MASK                 0x00010000
#define SYSMEM23_CTRL_INT_UB_STATUS                         0x0040
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_SHIFT                    0
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK                     0x00000001
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_ACPU_SHIFT               1
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_ACPU_MASK                0x00000002
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_SH_SHIFT                 2
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_SH_MASK                  0x00000004
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_LPCORE_SHIFT             3
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_LPCORE_MASK              0x00000008
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_ACPU_SHIFT          8
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_ACPU_MASK           0x00000100
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_SH_SHIFT            9
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_SH_MASK             0x00000200
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_LPCORE_SHIFT        10
#define SYSMEM23_CTRL_INT_UB_STATUS_INTR_SYSMEM23_MASK_LPCORE_MASK         0x00000400
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG                 0x0050
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_ICFG_CKG_BYPASS_2_SHIFT        0
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_ICFG_CKG_BYPASS_2_MASK         0x00000001
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_PERF_GATE_BYPASS_2_SHIFT       1
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_PERF_GATE_BYPASS_2_MASK        0x00000002
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_ICFG_CKG_BYPASS_3_SHIFT        2
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_ICFG_CKG_BYPASS_3_MASK         0x00000004
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_PERF_GATE_BYPASS_3_SHIFT       3
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_CFG_PERF_GATE_BYPASS_3_MASK        0x00000008
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_STATUS              0x0054
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_2_SHIFT  0
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_2_MASK   0x00000001
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_3_SHIFT  1
#define SYSMEM23_CTRL_SYSMEM23_CUB_PERF_STATUS_IDLE_FLAG_PERFSTAT_3_MASK   0x00000002
#define SYSMEM23_CTRL_INTR_UB_PTRACE                        0x0060
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_ACPU_SHIFT            0
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_ACPU_MASK             0x00000001
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_ACPU_SHIFT            1
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_ACPU_MASK             0x00000002
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_LPMCU_SHIFT           2
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_LPMCU_MASK            0x00000004
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_LPMCU_SHIFT           3
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_LPMCU_MASK            0x00000008
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_MSK_ACPU_SHIFT        4
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_MSK_ACPU_MASK         0x00000010
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_MSK_ACPU_SHIFT        5
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_MSK_ACPU_MASK         0x00000020
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_MSK_LPMCU_SHIFT       6
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_MSK_LPMCU_MASK        0x00000040
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_MSK_LPMCU_SHIFT       7
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_MSK_LPMCU_MASK        0x00000080
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_MSK_ACPU_SHIFT           8
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_MSK_ACPU_MASK            0x00000100
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_MSK_ACPU_SHIFT           9
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_MSK_ACPU_MASK            0x00000200
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_MSK_LPMCU_SHIFT          10
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_MSK_LPMCU_MASK           0x00000400
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_MSK_LPMCU_SHIFT          11
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_MSK_LPMCU_MASK           0x00000800
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_SHIFT                 12
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE2_MASK                  0x00001000
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_SHIFT                 13
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_UB_PTRACE3_MASK                  0x00002000
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_SHIFT                    14
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA2_MASK                     0x00004000
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_SHIFT                    15
#define SYSMEM23_CTRL_INTR_UB_PTRACE_INTR_TM_USA3_MASK                     0x00008000
#define SYSMEM23_CTRL_PD_PC_STATUS                          0x0064
#define SYSMEM23_CTRL_PD_PC_STATUS_PWR_DFX_SHIFT                           0
#define SYSMEM23_CTRL_PD_PC_STATUS_PWR_DFX_MASK                            0x00000007
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_CKG_BYP_SHIFT                     4
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_CKG_BYP_MASK                      0x00000010
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_CKG_STAT_SHIFT                    5
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_CKG_STAT_MASK                     0x00000020
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_PD_IDLE_SHIFT                     6
#define SYSMEM23_CTRL_PD_PC_STATUS_PD_PC_PD_IDLE_MASK                      0x00000040
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_CLR                  0x2000
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_CLR_NSFW_SYSMEM2_PERROR_CLEAR_SHIFT 0
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR                      0x2004
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_NSFW_SYSMEM2_PERROR_ERROR_SHIFT     0
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_NSFW_SYSMEM2_PERROR_ERROR_MASK      0x00000001
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_MID                  0x2008
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_MID_NSFW_SYSMEM2_PERROR_MID_SHIFT   0
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_MID_NSFW_SYSMEM2_PERROR_MID_MASK    0x000000ff
#define SYSMEM23_CTRL_SYSMEM2_NSFW_ERR_ADDR                 0x200c
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_CLR                  0x2010
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_CLR_NSFW_SYSMEM3_PERROR_CLEAR_SHIFT 0
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR                      0x2014
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_NSFW_SYSMEM3_PERROR_ERROR_SHIFT     0
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_NSFW_SYSMEM3_PERROR_ERROR_MASK      0x00000001
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_MID                  0x2018
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_MID_NSFW_SYSMEM3_PERROR_MID_SHIFT   0
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_MID_NSFW_SYSMEM3_PERROR_MID_MASK    0x000000ff
#define SYSMEM23_CTRL_SYSMEM3_NSFW_ERR_ADDR                 0x201c
#define SYSMEM23_CTRL_SYSMEM01_RAM_CTRL_BUS_0               0x2060
#define SYSMEM23_CTRL_SYSMEM01_RAM_CTRL_BUS_1               0x2064
#define SYSMEM23_CTRL_SYSMEM01_RAM_CTRL_BUS_2               0x2068
#define SYSMEM23_CTRL_THE_ENDING_REG                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_2          :  1;
        unsigned int usa_rd_nopending_2       :  1;
        unsigned int usa_wr_nopending_2       :  1;
        unsigned int uha_nopending_3          :  1;
        unsigned int usa_rd_nopending_3       :  1;
        unsigned int usa_wr_nopending_3       :  1;
        unsigned int usa_dmc_ost_drain_done_2 :  1;
        unsigned int usa_dmc_ost_drain_done_3 :  1;
        unsigned int reserved_0               : 24;
    } reg;
} sysmem23_ctrl_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_srt2_uha2_wrap :  1;
        unsigned int intr_ub_aa_uha2_wrap      :  1;
        unsigned int intr_ub_aa_usa2_wrap      :  1;
        unsigned int intr_uha_err_2            :  1;
        unsigned int intr_uha_func_2           :  1;
        unsigned int intr_usa_2                :  1;
        unsigned int intr_ub_aa_m_cpu2_wrap    :  1;
        unsigned int intr_ub_aa_srt3_uha3_wrap :  1;
        unsigned int intr_ub_aa_uha3_wrap      :  1;
        unsigned int intr_ub_aa_usa3_wrap      :  1;
        unsigned int intr_uha_err_3            :  1;
        unsigned int intr_uha_func_3           :  1;
        unsigned int intr_usa_3                :  1;
        unsigned int intr_ub_aa_m_cpu3_wrap    :  1;
        unsigned int reserved_0                :  2;
        unsigned int intr_scandump             :  1;
        unsigned int reserved_1                : 15;
    } reg;
} sysmem23_ctrl_intr_ub_ip_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sysmem23             :  1;
        unsigned int intr_sysmem23_acpu        :  1;
        unsigned int intr_sysmem23_sh          :  1;
        unsigned int intr_sysmem23_lpcore      :  1;
        unsigned int reserved_0                :  4;
        unsigned int intr_sysmem23_mask_acpu   :  1;
        unsigned int intr_sysmem23_mask_sh     :  1;
        unsigned int intr_sysmem23_mask_lpcore :  1;
        unsigned int reserved_1                : 21;
    } reg;
} sysmem23_ctrl_int_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icfg_ckg_bypass_2  :  1;
        unsigned int perf_gate_bypass_2 :  1;
        unsigned int icfg_ckg_bypass_3  :  1;
        unsigned int perf_gate_bypass_3 :  1;
        unsigned int reserved_0         : 28;
    } reg;
} sysmem23_ctrl_sysmem23_cub_perf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_2 :  1;
        unsigned int idle_flag_perfstat_3 :  1;
        unsigned int reserved_0           : 30;
    } reg;
} sysmem23_ctrl_sysmem23_cub_perf_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_ptrace2_acpu      :  1;
        unsigned int intr_ub_ptrace3_acpu      :  1;
        unsigned int intr_ub_ptrace2_lpmcu     :  1;
        unsigned int intr_ub_ptrace3_lpmcu     :  1;
        unsigned int intr_ub_ptrace2_msk_acpu  :  1;
        unsigned int intr_ub_ptrace3_msk_acpu  :  1;
        unsigned int intr_ub_ptrace2_msk_lpmcu :  1;
        unsigned int intr_ub_ptrace3_msk_lpmcu :  1;
        unsigned int intr_tm_usa2_msk_acpu     :  1;
        unsigned int intr_tm_usa3_msk_acpu     :  1;
        unsigned int intr_tm_usa2_msk_lpmcu    :  1;
        unsigned int intr_tm_usa3_msk_lpmcu    :  1;
        unsigned int intr_ub_ptrace2           :  1;
        unsigned int intr_ub_ptrace3           :  1;
        unsigned int intr_tm_usa2              :  1;
        unsigned int intr_tm_usa3              :  1;
        unsigned int reserved_0                : 16;
    } reg;
} sysmem23_ctrl_intr_ub_ptrace_t;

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
} sysmem23_ctrl_pd_pc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem2_perror_clear :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem23_ctrl_sysmem2_nsfw_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem2_perror_error :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem23_ctrl_sysmem2_nsfw_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem2_perror_mid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} sysmem23_ctrl_sysmem2_nsfw_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem2_perror_addr : 32;
    } reg;
} sysmem23_ctrl_sysmem2_nsfw_err_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem3_perror_clear :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem23_ctrl_sysmem3_nsfw_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem3_perror_error :  1;
        unsigned int reserved_0                : 31;
    } reg;
} sysmem23_ctrl_sysmem3_nsfw_err_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem3_perror_mid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} sysmem23_ctrl_sysmem3_nsfw_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_sysmem3_perror_addr : 32;
    } reg;
} sysmem23_ctrl_sysmem3_nsfw_err_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_0 : 32;
    } reg;
} sysmem23_ctrl_sysmem01_ram_ctrl_bus_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_1 : 32;
    } reg;
} sysmem23_ctrl_sysmem01_ram_ctrl_bus_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_ram_ctrl_bus_2 : 32;
    } reg;
} sysmem23_ctrl_sysmem01_ram_ctrl_bus_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} sysmem23_ctrl_the_ending_reg_t;

#endif
