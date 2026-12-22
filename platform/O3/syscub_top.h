/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for syscub_top
 *
 */

#ifndef __SYSCUB_TOP_REGIF_H__
#define __SYSCUB_TOP_REGIF_H__

#define SYSCUB_TOP_PAXC_NO_PENDING_STATUS           0x0000
#define SYSCUB_TOP_PAXC_NO_PENDING_STATUS_PAXC_SYS_NO_PENDING_SHIFT    0
#define SYSCUB_TOP_PAXC_NO_PENDING_STATUS_PAXC_SYS_NO_PENDING_MASK     0x00000001
#define SYSCUB_TOP_UB_NO_PENDING_STATUS             0x0010
#define SYSCUB_TOP_UB_NO_PENDING_STATUS_UB_NO_PENDING_SHIFT            0
#define SYSCUB_TOP_UB_NO_PENDING_STATUS_UB_NO_PENDING_MASK             0x00000001
#define SYSCUB_TOP_INTR_PAXC_STATUS                 0x0020
#define SYSCUB_TOP_INTR_PAXC_STATUS_INTR_ERR_PAXC_SYS_SHIFT            0
#define SYSCUB_TOP_INTR_PAXC_STATUS_INTR_ERR_PAXC_SYS_MASK             0x00000001
#define SYSCUB_TOP_INTR_PAXC_STATUS_INTR_STS_PAXC_SYS_SHIFT            1
#define SYSCUB_TOP_INTR_PAXC_STATUS_INTR_STS_PAXC_SYS_MASK             0x00000002
#define SYSCUB_TOP_INTR_AA_STATUS                   0x0030
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB0_M_WRAP_SHIFT 0
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB0_M_WRAP_MASK  0x00000001
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB1_M_WRAP_SHIFT 1
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB1_M_WRAP_MASK  0x00000002
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB0_WRAP_SHIFT  2
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB0_WRAP_MASK   0x00000004
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB1_WRAP_SHIFT  3
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M2NUB_SYSCUB1_WRAP_MASK   0x00000008
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS0_WRAP_SHIFT     4
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS0_WRAP_MASK      0x00000010
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS1_WRAP_SHIFT     5
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS1_WRAP_MASK      0x00000020
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS2_WRAP_SHIFT     6
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS2_WRAP_MASK      0x00000040
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS3_WRAP_SHIFT     7
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_GPU2SYS3_WRAP_MASK      0x00000080
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU0_MR_WRAP_SHIFT        8
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU0_MR_WRAP_MASK         0x00000100
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU1_MR_WRAP_SHIFT        9
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU1_MR_WRAP_MASK         0x00000200
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU2_MR_WRAP_SHIFT        10
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU2_MR_WRAP_MASK         0x00000400
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU3_MR_WRAP_SHIFT        11
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_NPU3_MR_WRAP_MASK         0x00000800
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SYS_M_WRAP_SHIFT          12
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SYS_M_WRAP_MASK           0x00001000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SYS_S_WRAP_SHIFT          13
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SYS_S_WRAP_MASK           0x00002000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB0_S_WRAP_SHIFT 14
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB0_S_WRAP_MASK  0x00004000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB1_S_WRAP_SHIFT 15
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M1CUB_SYSCUB1_S_WRAP_MASK  0x00008000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS0_WRAP_SHIFT     16
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS0_WRAP_MASK      0x00010000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS1_WRAP_SHIFT     17
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS1_WRAP_MASK      0x00020000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS2_WRAP_SHIFT     18
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS2_WRAP_MASK      0x00040000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS3_WRAP_SHIFT     19
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_S_GPU2SYS3_WRAP_MASK      0x00080000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT10_UHA_WRAP_SHIFT      20
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT10_UHA_WRAP_MASK       0x00100000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT10_USA_WRAP_SHIFT      21
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT10_USA_WRAP_MASK       0x00200000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT11_UHA_WRAP_SHIFT      22
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT11_UHA_WRAP_MASK       0x00400000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT11_USA_WRAP_SHIFT      23
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT11_USA_WRAP_MASK       0x00800000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT12_UHA_WRAP_SHIFT      24
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT12_UHA_WRAP_MASK       0x01000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT12_USA_WRAP_SHIFT      25
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT12_USA_WRAP_MASK       0x02000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT13_UHA_WRAP_SHIFT      26
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT13_UHA_WRAP_MASK       0x04000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT13_USA_WRAP_SHIFT      27
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_SRT13_USA_WRAP_MASK       0x08000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT12_UHA_WRAP_SHIFT    28
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT12_UHA_WRAP_MASK     0x10000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT12_USA_WRAP_SHIFT    29
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT12_USA_WRAP_MASK     0x20000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT13_UHA_WRAP_SHIFT    30
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT13_UHA_WRAP_MASK     0x40000000
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT13_USA_WRAP_SHIFT    31
#define SYSCUB_TOP_INTR_AA_STATUS_INTR_UB_AA_M_SRT13_USA_WRAP_MASK     0x80000000
#define SYSCUB_TOP_INT_UB_STATUS                    0x0040
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_RAW_SHIFT                     0
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_RAW_MASK                      0x00000001
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_ACPU_SHIFT                    1
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_ACPU_MASK                     0x00000002
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_SH_SHIFT                      2
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_SH_MASK                       0x00000004
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_LPCORE_SHIFT                  3
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_LPCORE_MASK                   0x00000008
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_ACPU_SHIFT               8
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_ACPU_MASK                0x00000100
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_SH_SHIFT                 9
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_SH_MASK                  0x00000200
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_LPCORE_SHIFT             10
#define SYSCUB_TOP_INT_UB_STATUS_INTR_UB_MASK_LPCORE_MASK              0x00000400
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_ACPU_SHIFT              16
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_ACPU_MASK               0x00010000
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_SHIFT            17
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_LPCORE_MASK             0x00020000
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_SHIFT         18
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_MASK_ACPU_MASK          0x00040000
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_SHIFT       19
#define SYSCUB_TOP_INT_UB_STATUS_INTR_STS_PAXC_MASK_LPCORE_MASK        0x00080000
#define SYSCUB_TOP_PAXC_PCT_IDLE_STATUS             0x0050
#define SYSCUB_TOP_PAXC_PCT_IDLE_STATUS_PAXC_SYS_TPAC_PCT_RD_IDLE_SHIFT 0
#define SYSCUB_TOP_PAXC_PCT_IDLE_STATUS_PAXC_SYS_TPAC_PCT_RD_IDLE_MASK  0x00000001
#define SYSCUB_TOP_PAXC_PCT_IDLE_STATUS_PAXC_SYS_TPAC_PCT_WR_IDLE_SHIFT 1
#define SYSCUB_TOP_PAXC_PCT_IDLE_STATUS_PAXC_SYS_TPAC_PCT_WR_IDLE_MASK  0x00000002
#define SYSCUB_TOP_PD_PC_STATUS                     0x0060
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PWR_DFX_SHIFT                   0
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PWR_DFX_MASK                    0x00000007
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PWR_DFX_SHIFT                   4
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PWR_DFX_MASK                    0x00000070
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PWR_DFX_SHIFT                    8
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PWR_DFX_MASK                     0x00000700
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PWR_DFX_SHIFT                    12
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PWR_DFX_MASK                     0x00007000
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_CKG_BYP_SHIFT             16
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_CKG_BYP_MASK              0x00010000
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_CKG_STAT_SHIFT            17
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_CKG_STAT_MASK             0x00020000
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_PD_IDLE_SHIFT             18
#define SYSCUB_TOP_PD_PC_STATUS_SYSCUB_PD_PC_PD_IDLE_MASK              0x00040000
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_CKG_BYP_SHIFT             20
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_CKG_BYP_MASK              0x00100000
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_CKG_STAT_SHIFT            21
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_CKG_STAT_MASK             0x00200000
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_PD_IDLE_SHIFT             22
#define SYSCUB_TOP_PD_PC_STATUS_GPUCUB_PD_PC_PD_IDLE_MASK              0x00400000
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_CKG_BYP_SHIFT              24
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_CKG_BYP_MASK               0x01000000
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_CKG_STAT_SHIFT             25
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_CKG_STAT_MASK              0x02000000
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_PD_IDLE_SHIFT              26
#define SYSCUB_TOP_PD_PC_STATUS_M1CUB_PD_PC_PD_IDLE_MASK               0x04000000
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_CKG_BYP_SHIFT              28
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_CKG_BYP_MASK               0x10000000
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_CKG_STAT_SHIFT             29
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_CKG_STAT_MASK              0x20000000
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_PD_IDLE_SHIFT              30
#define SYSCUB_TOP_PD_PC_STATUS_M2CUB_PD_PC_PD_IDLE_MASK               0x40000000
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF                0x0070
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_PERF_GATE_BYPASS_0_SHIFT          0
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_PERF_GATE_BYPASS_0_MASK           0x00000001
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_IDLE_FLAG_PERFSTAT_0_SHIFT        1
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_IDLE_FLAG_PERFSTAT_0_MASK         0x00000002
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_PERF_GATE_BYPASS_6_SHIFT          2
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_PERF_GATE_BYPASS_6_MASK           0x00000004
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_IDLE_FLAG_PERFSTAT_6_SHIFT        3
#define SYSCUB_TOP_SYS2MAIN_AXI_PERF_IDLE_FLAG_PERFSTAT_6_MASK         0x00000008
#define SYSCUB_TOP_NSFW_STAT_0                      0x2070
#define SYSCUB_TOP_NSFW_STAT_1                      0x2074
#define SYSCUB_TOP_NSFW_STAT_1_NFSW_PERROR_MID_SHIFT                   0
#define SYSCUB_TOP_NSFW_STAT_1_NFSW_PERROR_MID_MASK                    0x000000ff
#define SYSCUB_TOP_NSFW_STAT_1_NFSW_PERROR_ERROR_SHIFT                 8
#define SYSCUB_TOP_NSFW_STAT_1_NFSW_PERROR_ERROR_MASK                  0x00000100
#define SYSCUB_TOP_NSFW_CTRL                        0x2078
#define SYSCUB_TOP_NSFW_CTRL_NSFW_CLEAR_SHIFT                          0
#define SYSCUB_TOP_THE_ENDING_REG                   0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_sys_no_pending :  1;
        unsigned int reserved_0          : 31;
    } reg;
} syscub_top_paxc_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_no_pending :  1;
        unsigned int reserved_0    : 31;
    } reg;
} syscub_top_ub_no_pending_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_paxc_sys :  1;
        unsigned int intr_sts_paxc_sys :  1;
        unsigned int reserved_0        : 30;
    } reg;
} syscub_top_intr_paxc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ub_aa_m1cub_syscub0_m_wrap :  1;
        unsigned int intr_ub_aa_m1cub_syscub1_m_wrap :  1;
        unsigned int intr_ub_aa_m2nub_syscub0_wrap   :  1;
        unsigned int intr_ub_aa_m2nub_syscub1_wrap   :  1;
        unsigned int intr_ub_aa_m_gpu2sys0_wrap      :  1;
        unsigned int intr_ub_aa_m_gpu2sys1_wrap      :  1;
        unsigned int intr_ub_aa_m_gpu2sys2_wrap      :  1;
        unsigned int intr_ub_aa_m_gpu2sys3_wrap      :  1;
        unsigned int intr_ub_aa_npu0_mr_wrap         :  1;
        unsigned int intr_ub_aa_npu1_mr_wrap         :  1;
        unsigned int intr_ub_aa_npu2_mr_wrap         :  1;
        unsigned int intr_ub_aa_npu3_mr_wrap         :  1;
        unsigned int intr_ub_aa_sys_m_wrap           :  1;
        unsigned int intr_ub_aa_sys_s_wrap           :  1;
        unsigned int intr_ub_aa_m1cub_syscub0_s_wrap :  1;
        unsigned int intr_ub_aa_m1cub_syscub1_s_wrap :  1;
        unsigned int intr_ub_aa_s_gpu2sys0_wrap      :  1;
        unsigned int intr_ub_aa_s_gpu2sys1_wrap      :  1;
        unsigned int intr_ub_aa_s_gpu2sys2_wrap      :  1;
        unsigned int intr_ub_aa_s_gpu2sys3_wrap      :  1;
        unsigned int intr_ub_aa_srt10_uha_wrap       :  1;
        unsigned int intr_ub_aa_srt10_usa_wrap       :  1;
        unsigned int intr_ub_aa_srt11_uha_wrap       :  1;
        unsigned int intr_ub_aa_srt11_usa_wrap       :  1;
        unsigned int intr_ub_aa_srt12_uha_wrap       :  1;
        unsigned int intr_ub_aa_srt12_usa_wrap       :  1;
        unsigned int intr_ub_aa_srt13_uha_wrap       :  1;
        unsigned int intr_ub_aa_srt13_usa_wrap       :  1;
        unsigned int intr_ub_aa_m_srt12_uha_wrap     :  1;
        unsigned int intr_ub_aa_m_srt12_usa_wrap     :  1;
        unsigned int intr_ub_aa_m_srt13_uha_wrap     :  1;
        unsigned int intr_ub_aa_m_srt13_usa_wrap     :  1;
    } reg;
} syscub_top_intr_aa_status_t;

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
} syscub_top_int_ub_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_sys_tpac_pct_rd_idle :  1;
        unsigned int paxc_sys_tpac_pct_wr_idle :  1;
        unsigned int reserved_0                : 30;
    } reg;
} syscub_top_paxc_pct_idle_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_pwr_dfx        :  3;
        unsigned int reserved_0            :  1;
        unsigned int gpucub_pwr_dfx        :  3;
        unsigned int reserved_1            :  1;
        unsigned int m1cub_pwr_dfx         :  3;
        unsigned int reserved_2            :  1;
        unsigned int m2cub_pwr_dfx         :  3;
        unsigned int reserved_3            :  1;
        unsigned int syscub_pd_pc_ckg_byp  :  1;
        unsigned int syscub_pd_pc_ckg_stat :  1;
        unsigned int syscub_pd_pc_pd_idle  :  1;
        unsigned int reserved_4            :  1;
        unsigned int gpucub_pd_pc_ckg_byp  :  1;
        unsigned int gpucub_pd_pc_ckg_stat :  1;
        unsigned int gpucub_pd_pc_pd_idle  :  1;
        unsigned int reserved_5            :  1;
        unsigned int m1cub_pd_pc_ckg_byp   :  1;
        unsigned int m1cub_pd_pc_ckg_stat  :  1;
        unsigned int m1cub_pd_pc_pd_idle   :  1;
        unsigned int reserved_6            :  1;
        unsigned int m2cub_pd_pc_ckg_byp   :  1;
        unsigned int m2cub_pd_pc_ckg_stat  :  1;
        unsigned int m2cub_pd_pc_pd_idle   :  1;
        unsigned int reserved_7            :  1;
    } reg;
} syscub_top_pd_pc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_gate_bypass_0   :  1;
        unsigned int idle_flag_perfstat_0 :  1;
        unsigned int perf_gate_bypass_6   :  1;
        unsigned int idle_flag_perfstat_6 :  1;
        unsigned int reserved_0           : 28;
    } reg;
} syscub_top_sys2main_axi_perf_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nfsw_perror_addr : 32;
    } reg;
} syscub_top_nsfw_stat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nfsw_perror_mid   :  8;
        unsigned int nfsw_perror_error :  1;
        unsigned int reserved_0        : 23;
    } reg;
} syscub_top_nsfw_stat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_clear :  1;
        unsigned int reserved_0 : 31;
    } reg;
} syscub_top_nsfw_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int the_ending_reg : 32;
    } reg;
} syscub_top_the_ending_reg_t;

#endif
