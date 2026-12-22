/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for dbgao
 *
 */

#ifndef __DBGAO_REGIF_H__
#define __DBGAO_REGIF_H__

#define DBGAO_VERSION_HEAD                 0x0000
#define DBGAO_TESTPIN_SEL                  0x0004
#define DBGAO_TS_SRC_SEL                   0x0008
#define DBGAO_LPCORE_HIGH_ADDR             0x000c
#define DBGAO_IPTEST_DRIVE_0               0x0010
#define DBGAO_IPTEST_DRIVE_0_IPTEST_ASP_SUBSYS_MTCMOS_EN_SHIFT               0
#define DBGAO_IPTEST_DRIVE_0_IPTEST_ASP_SUBSYS_MTCMOS_EN_MASK                0x00000001
#define DBGAO_IPTEST_DRIVE_0_IPTEST_SH_SUBSYS_MTCMOS_EN_SHIFT                1
#define DBGAO_IPTEST_DRIVE_0_IPTEST_SH_SUBSYS_MTCMOS_EN_MASK                 0x00000002
#define DBGAO_IPTEST_DRIVE_0_IPTEST_XRSE_SUBSYS_MTCMOS_EN_SHIFT              2
#define DBGAO_IPTEST_DRIVE_0_IPTEST_XRSE_SUBSYS_MTCMOS_EN_MASK               0x00000004
#define DBGAO_IPTEST_DRIVE_0_IPTEST_LP32KPLL_EN_SHIFT                        3
#define DBGAO_IPTEST_DRIVE_0_IPTEST_LP32KPLL_EN_MASK                         0x00000008
#define DBGAO_IPTEST_DRIVE_0_IPTEST_LPPLL_EN_SHIFT                           4
#define DBGAO_IPTEST_DRIVE_0_IPTEST_LPPLL_EN_MASK                            0x00000010
#define DBGAO_IPTEST_RESPONSE_0            0x0014
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_ASP_SUBSYS_MTCMOS_ACK_SHIFT           0
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_ASP_SUBSYS_MTCMOS_ACK_MASK            0x00000001
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_SH_SUBSYS_MTCMOS_ACK_SHIFT            1
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_SH_SUBSYS_MTCMOS_ACK_MASK             0x00000002
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_XRSE_SUBSYS_MTCMOS_ACK_SHIFT          2
#define DBGAO_IPTEST_RESPONSE_0_IPTEST_XRSE_SUBSYS_MTCMOS_ACK_MASK           0x00000004
#define DBGAO_TESTPIN_GROUP_0              0x0018
#define DBGAO_TESTPIN_GROUP_0_RESET_DEBUG_AO_APB_N_SHIFT                     0
#define DBGAO_TESTPIN_GROUP_0_RESET_DEBUG_AO_APB_N_MASK                      0x00000001
#define DBGAO_TESTPIN_GROUP_0_RESET_LPIS2PERI_DBG_APB_ABRG_MST_N_SHIFT       1
#define DBGAO_TESTPIN_GROUP_0_RESET_LPIS2PERI_DBG_APB_ABRG_MST_N_MASK        0x00000002
#define DBGAO_TESTPIN_GROUP_0_RESET_PERI2LPIS_DBG_APB_ABRG_SLV_N_SHIFT       2
#define DBGAO_TESTPIN_GROUP_0_RESET_PERI2LPIS_DBG_APB_ABRG_SLV_N_MASK        0x00000004
#define DBGAO_TESTPIN_GROUP_0_RESET_DEBUG_AO_ATB_N_SHIFT                     3
#define DBGAO_TESTPIN_GROUP_0_RESET_DEBUG_AO_ATB_N_MASK                      0x00000008
#define DBGAO_TESTPIN_GROUP_0_RESET_LPIS2PERI_ATB_ABRG_MST_N_SHIFT           4
#define DBGAO_TESTPIN_GROUP_0_RESET_LPIS2PERI_ATB_ABRG_MST_N_MASK            0x00000010
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2LPISBUS_DJTAG_ABRG_MST_N_SHIFT       5
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2LPISBUS_DJTAG_ABRG_MST_N_MASK        0x00000020
#define DBGAO_TESTPIN_GROUP_0_RESET_LPISBUS2DBG_ATB_ABRG_SLV_N_SHIFT         6
#define DBGAO_TESTPIN_GROUP_0_RESET_LPISBUS2DBG_ATB_ABRG_SLV_N_MASK          0x00000040
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2LPISDCDR_DJTAG_ABRG_MST_N_SHIFT      7
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2LPISDCDR_DJTAG_ABRG_MST_N_MASK       0x00000080
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2MFWDCDR_DJTAG_ABRG_MST_N_SHIFT       8
#define DBGAO_TESTPIN_GROUP_0_RESET_DBG2MFWDCDR_DJTAG_ABRG_MST_N_MASK        0x00000100
#define DBGAO_TESTPIN_GROUP_0_CLKRST_FLAG_XRSE_DEBUG_AUTH_SHIFT              9
#define DBGAO_TESTPIN_GROUP_0_CLKRST_FLAG_XRSE_DEBUG_AUTH_MASK               0x00000200
#define DBGAO_TESTPIN_GROUP_0_CLKRST_FLAG_DEBUG_SYS_AO_SHIFT                 10
#define DBGAO_TESTPIN_GROUP_0_CLKRST_FLAG_DEBUG_SYS_AO_MASK                  0x00000400
#define DBGAO_TESTPIN_GROUP_0_PTEST_MODE_LATCH_SHIFT                         11
#define DBGAO_TESTPIN_GROUP_0_PTEST_MODE_LATCH_MASK                          0x00000800
#define DBGAO_TESTPIN_GROUP_0_PTEST_MODE_INTERNAL_SHIFT                      12
#define DBGAO_TESTPIN_GROUP_0_PTEST_MODE_INTERNAL_MASK                       0x00001000
#define DBGAO_TESTPIN_GROUP_0_IPTEST_MODE_LATCH_SHIFT                        13
#define DBGAO_TESTPIN_GROUP_0_IPTEST_MODE_LATCH_MASK                         0x00002000
#define DBGAO_TESTPIN_GROUP_0_IPTEST_MODE_SHIFT                              14
#define DBGAO_TESTPIN_GROUP_0_IPTEST_MODE_MASK                               0x00004000
#define DBGAO_TESTPIN_GROUP_0_DFT_SECURITY_SHIFT                             15
#define DBGAO_TESTPIN_GROUP_0_DFT_SECURITY_MASK                              0x00008000
#define DBGAO_TESTPIN_GROUP_0_SYS_EFUSE_DJTAG_SHM_DIS_SHIFT                  16
#define DBGAO_TESTPIN_GROUP_0_SYS_EFUSE_DJTAG_SHM_DIS_MASK                   0x00010000
#define DBGAO_TESTPIN_GROUP_0_CORE_DEBUG_AP_SPIDEN_SHIFT                     17
#define DBGAO_TESTPIN_GROUP_0_CORE_DEBUG_AP_SPIDEN_MASK                      0x00020000
#define DBGAO_TESTPIN_GROUP_0_DJTAG_AP_SPIDEN_SHIFT                          18
#define DBGAO_TESTPIN_GROUP_0_DJTAG_AP_SPIDEN_MASK                           0x00040000
#define DBGAO_TESTPIN_GROUP_0_IPTEST_SECURITY_SHIFT                          19
#define DBGAO_TESTPIN_GROUP_0_IPTEST_SECURITY_MASK                           0x00080000
#define DBGAO_TESTPIN_GROUP_0_LPIS_NOC_SPNIDEN_SHIFT                         20
#define DBGAO_TESTPIN_GROUP_0_LPIS_NOC_SPNIDEN_MASK                          0x00100000
#define DBGAO_TESTPIN_GROUP_1              0x001c
#define DBGAO_TESTPIN_GROUP_1_JTAGACTIVE_SHIFT                               0
#define DBGAO_TESTPIN_GROUP_1_JTAGACTIVE_MASK                                0x00000001
#define DBGAO_TESTPIN_GROUP_1_SWACTIVE_SHIFT                                 1
#define DBGAO_TESTPIN_GROUP_1_SWACTIVE_MASK                                  0x00000002
#define DBGAO_TESTPIN_GROUP_1_DORMANTSTATE_SHIFT                             2
#define DBGAO_TESTPIN_GROUP_1_DORMANTSTATE_MASK                              0x00000004
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_0_SHIFT                           3
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_0_MASK                            0x00000008
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_1_SHIFT                           4
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_1_MASK                            0x00000010
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_2_SHIFT                           5
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_2_MASK                            0x00000020
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_3_SHIFT                           6
#define DBGAO_TESTPIN_GROUP_1_DP_JTAGSTATE_3_MASK                            0x00000040
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_0_SHIFT                                 7
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_0_MASK                                  0x00000080
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_1_SHIFT                                 8
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_1_MASK                                  0x00000100
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_2_SHIFT                                 9
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_2_MASK                                  0x00000200
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_3_SHIFT                                 10
#define DBGAO_TESTPIN_GROUP_1_JTAGIR_3_MASK                                  0x00000400
#define DBGAO_TESTPIN_GROUP_1_SWD_MODE_SHIFT                                 11
#define DBGAO_TESTPIN_GROUP_1_SWD_MODE_MASK                                  0x00000800
#define DBGAO_TESTPIN_GROUP_1_DP_ABORT_WIDEN_SHIFT                           12
#define DBGAO_TESTPIN_GROUP_1_DP_ABORT_WIDEN_MASK                            0x00001000
#define DBGAO_MRC_RAM_STATUS_0             0x0020
#define DBGAO_MRC_RAM_STATUS_1             0x0024
#define DBGAO_MRC_RAM_STATUS_2             0x0028
#define DBGAO_MRC_RAM_STATUS_3             0x002c
#define DBGAO_MRC_BYPASS                   0x0030
#define DBGAO_MRC_BYPASS_MRC_BYPASS_SHIFT                                    0
#define DBGAO_MRC_BYPASS_MRC_BYPASS_MASK                                     0x00000001
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0      0x0034
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_DSU_MRC_PARA_FLAG_SHIFT                0
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_DSU_MRC_PARA_FLAG_MASK                 0x0001ffff
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_MEDIA1_MRC_PARA_FLAG_SHIFT             17
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_MEDIA1_MRC_PARA_FLAG_MASK              0x007e0000
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_MEDIA2_MRC_PARA_FLAG_SHIFT             23
#define DBGAO_MRC_PARA_FLAG_SIGNALS_0_MEDIA2_MRC_PARA_FLAG_MASK              0x00800000
#define DBGAO_MRC_PARA_FLAG_SIGNALS_1      0x0038
#define DBGAO_MRC_PARA_FLAG_SIGNALS_2      0x003c
#define DBGAO_MRC_PARA_FLAG_SIGNALS_2_GPU_MRC_PARA_FLAG_1_SHIFT              0
#define DBGAO_MRC_PARA_FLAG_SIGNALS_2_GPU_MRC_PARA_FLAG_1_MASK               0x03ffffff
#define DBGAO_MRC_ACK_0                    0x0040
#define DBGAO_MRC_ACK_1                    0x0044
#define DBGAO_MRC_ACK_2                    0x0048
#define DBGAO_MRC_ACK_3                    0x004c
#define DBGAO_MRC_ACK_4                    0x0050
#define DBGAO_MRC_ACK_4_DSU_PCSM_MRB_ACK_SHIFT                               0
#define DBGAO_MRC_ACK_4_DSU_PCSM_MRB_ACK_MASK                                0x0001ffff
#define DBGAO_MRC_ACK_4_MEDIA1_MRB_ACK_SHIFT                                 17
#define DBGAO_MRC_ACK_4_MEDIA1_MRB_ACK_MASK                                  0x00fe0000
#define DBGAO_MRC_ACK_4_MEDIA2_MRB_ACK_SHIFT                                 24
#define DBGAO_MRC_ACK_4_MEDIA2_MRB_ACK_MASK                                  0x3f000000
#define DBGAO_MRC_ACK_4_GPU_SUBCHIP_MRB_ACK_SHIFT                            30
#define DBGAO_MRC_ACK_4_GPU_SUBCHIP_MRB_ACK_MASK                             0x40000000
#define DBGAO_MRC_ACK_4_PERI_MEM_MRB_ACK_SHIFT                               31
#define DBGAO_MRC_ACK_4_PERI_MEM_MRB_ACK_MASK                                0x80000000
#define DBGAO_MRC_ACK_5                    0x0054
#define DBGAO_MRC_ACK_6                    0x0058
#define DBGAO_MRC_ACK_6_GPU_MRB_ACK_1_SHIFT                                  0
#define DBGAO_MRC_ACK_6_GPU_MRB_ACK_1_MASK                                   0x03ffffff
#define DBGAO_MRC_ACK_6_NPU_MRB_ACK_SHIFT                                    26
#define DBGAO_MRC_ACK_6_NPU_MRB_ACK_MASK                                     0x3c000000
#define DBGAO_MRC_ACK_6_SELECTBUFFER_SHIFT                                   30
#define DBGAO_MRC_ACK_6_SELECTBUFFER_MASK                                    0x40000000
#define DBGAO_MRC_ACK_6_MEMREPAIR_DONE_SHIFT                                 31
#define DBGAO_MRC_ACK_6_MEMREPAIR_DONE_MASK                                  0x80000000
#define DBGAO_2_BISR                       0x005c
#define DBGAO_2_BISR_2_BISR_WRAP_SHIFT                                       0
#define DBGAO_2_BISR_2_BISR_WRAP_MASK                                        0x0000001f
#define DBGAO_VERSION_TAIL                 0x0060

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} dbgao_version_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_sel : 32;
    } reg;
} dbgao_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ts_src_sel : 32;
    } reg;
} dbgao_ts_src_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpcore_high_addr : 32;
    } reg;
} dbgao_lpcore_high_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int iptest_asp_subsys_mtcmos_en  :  1;
        unsigned int iptest_sh_subsys_mtcmos_en   :  1;
        unsigned int iptest_xrse_subsys_mtcmos_en :  1;
        unsigned int iptest_lp32kpll_en           :  1;
        unsigned int iptest_lppll_en              :  1;
        unsigned int reserved_0                   : 27;
    } reg;
} dbgao_iptest_drive_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int iptest_asp_subsys_mtcmos_ack  :  1;
        unsigned int iptest_sh_subsys_mtcmos_ack   :  1;
        unsigned int iptest_xrse_subsys_mtcmos_ack :  1;
        unsigned int reserved_0                    : 29;
    } reg;
} dbgao_iptest_response_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reset_debug_ao_apb_n                :  1;
        unsigned int reset_lpis2peri_dbg_apb_abrg_mst_n  :  1;
        unsigned int reset_peri2lpis_dbg_apb_abrg_slv_n  :  1;
        unsigned int reset_debug_ao_atb_n                :  1;
        unsigned int reset_lpis2peri_atb_abrg_mst_n      :  1;
        unsigned int reset_dbg2lpisbus_djtag_abrg_mst_n  :  1;
        unsigned int reset_lpisbus2dbg_atb_abrg_slv_n    :  1;
        unsigned int reset_dbg2lpisdcdr_djtag_abrg_mst_n :  1;
        unsigned int reset_dbg2mfwdcdr_djtag_abrg_mst_n  :  1;
        unsigned int clkrst_flag_xrse_debug_auth         :  1;
        unsigned int clkrst_flag_debug_sys_ao            :  1;
        unsigned int ptest_mode_latch                    :  1;
        unsigned int ptest_mode_internal                 :  1;
        unsigned int iptest_mode_latch                   :  1;
        unsigned int iptest_mode                         :  1;
        unsigned int dft_security                        :  1;
        unsigned int sys_efuse_djtag_shm_dis             :  1;
        unsigned int core_debug_ap_spiden                :  1;
        unsigned int djtag_ap_spiden                     :  1;
        unsigned int iptest_security                     :  1;
        unsigned int lpis_noc_spniden                    :  1;
        unsigned int reserved_0                          : 11;
    } reg;
} dbgao_testpin_group_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int jtagactive     :  1;
        unsigned int swactive       :  1;
        unsigned int dormantstate   :  1;
        unsigned int dp_jtagstate_0 :  1;
        unsigned int dp_jtagstate_1 :  1;
        unsigned int dp_jtagstate_2 :  1;
        unsigned int dp_jtagstate_3 :  1;
        unsigned int jtagir_0       :  1;
        unsigned int jtagir_1       :  1;
        unsigned int jtagir_2       :  1;
        unsigned int jtagir_3       :  1;
        unsigned int swd_mode       :  1;
        unsigned int dp_abort_widen :  1;
        unsigned int reserved_0     : 19;
    } reg;
} dbgao_testpin_group_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ram_status_0 : 32;
    } reg;
} dbgao_mrc_ram_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ram_status_1 : 32;
    } reg;
} dbgao_mrc_ram_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ram_status_2 : 32;
    } reg;
} dbgao_mrc_ram_status_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ram_status_3 : 32;
    } reg;
} dbgao_mrc_ram_status_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_bypass :  1;
        unsigned int reserved_0 : 31;
    } reg;
} dbgao_mrc_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsu_mrc_para_flag    : 17;
        unsigned int media1_mrc_para_flag :  6;
        unsigned int media2_mrc_para_flag :  1;
        unsigned int reserved_0           :  8;
    } reg;
} dbgao_mrc_para_flag_signals_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_mrc_para_flag_0 : 32;
    } reg;
} dbgao_mrc_para_flag_signals_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_mrc_para_flag_1 : 26;
        unsigned int reserved_0          :  6;
    } reg;
} dbgao_mrc_para_flag_signals_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ack_0  : 32;
    } reg;
} dbgao_mrc_ack_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ack_1  : 32;
    } reg;
} dbgao_mrc_ack_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ack_2  : 32;
    } reg;
} dbgao_mrc_ack_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mrc_ack_3  : 32;
    } reg;
} dbgao_mrc_ack_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsu_pcsm_mrb_ack    : 17;
        unsigned int media1_mrb_ack      :  7;
        unsigned int media2_mrb_ack      :  6;
        unsigned int gpu_subchip_mrb_ack :  1;
        unsigned int peri_mem_mrb_ack    :  1;
    } reg;
} dbgao_mrc_ack_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_mrb_ack_0 : 32;
    } reg;
} dbgao_mrc_ack_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_mrb_ack_1  : 26;
        unsigned int npu_mrb_ack    :  4;
        unsigned int selectbuffer   :  1;
        unsigned int memrepair_done :  1;
    } reg;
} dbgao_mrc_ack_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbgao_2_bisr_wrap :  5;
        unsigned int reserved_0        : 27;
    } reg;
} dbgao_2_bisr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tail : 32;
    } reg;
} dbgao_version_tail_t;

#endif
