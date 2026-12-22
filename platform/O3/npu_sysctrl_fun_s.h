/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_sysctrl_fun_s
 *
 */

#ifndef __NPU_SYSCTRL_FUN_S_REGIF_H__
#define __NPU_SYSCTRL_FUN_S_REGIF_H__

#define NPU_SYSCTRL_FUN_S_VERSION                                      0x0000
#define NPU_SYSCTRL_FUN_S_M85_CPUWAIT                                  0x0004
#define NPU_SYSCTRL_FUN_S_M85_CPUWAIT_SYSCTRL_M85_CPUWAIT_SHIFT                         0
#define NPU_SYSCTRL_FUN_S_M85_CPUWAIT_SYSCTRL_M85_CPUWAIT_MASK                          0x00000001
#define NPU_SYSCTRL_FUN_S_M85_INITSVTOR                                0x0008
#define NPU_SYSCTRL_FUN_S_M85_INITSVTOR_SYSCTRL_M85_INITSVTOR_SHIFT                     0
#define NPU_SYSCTRL_FUN_S_M85_INITSVTOR_SYSCTRL_M85_INITSVTOR_MASK                      0x01ffffff
#define NPU_SYSCTRL_FUN_S_M85_CFG_0                                    0x000c
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGMEMALIAS_SHIFT                       0
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGMEMALIAS_MASK                        0x0000001f
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGBIGEND_SHIFT                         5
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGBIGEND_MASK                          0x00000020
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_MPUNSDISABLE_SHIFT                      6
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_MPUNSDISABLE_MASK                       0x00000040
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_MPUSDISABLE_SHIFT                       7
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_MPUSDISABLE_MASK                        0x00000080
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_SAUDISABLE_SHIFT                        8
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_SAUDISABLE_MASK                         0x00000100
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGPACBTI_SHIFT                         9
#define NPU_SYSCTRL_FUN_S_M85_CFG_0_SYSCTRL_M85_CFGPACBTI_MASK                          0x00000200
#define NPU_SYSCTRL_FUN_S_M85_CFG_1                                    0x0010
#define NPU_SYSCTRL_FUN_S_M85_CFG_1_SYSCTRL_M85_CFGSSTCALIB_SHIFT                       0
#define NPU_SYSCTRL_FUN_S_M85_CFG_1_SYSCTRL_M85_CFGSSTCALIB_MASK                        0x03ffffff
#define NPU_SYSCTRL_FUN_S_M85_CFG_2                                    0x0014
#define NPU_SYSCTRL_FUN_S_M85_CFG_2_SYSCTRL_M85_CFGNSSTCALIB_SHIFT                      0
#define NPU_SYSCTRL_FUN_S_M85_CFG_2_SYSCTRL_M85_CFGNSSTCALIB_MASK                       0x03ffffff
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK                                0x0018
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_NPU_M85_LOCKUP_ACPU_MASK_SHIFT     0
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_NPU_M85_LOCKUP_ACPU_MASK_MASK      0x00000001
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_NPU_M85_SYSRESETREQ_ACPU_MASK_SHIFT 1
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_NPU_M85_SYSRESETREQ_ACPU_MASK_MASK  0x00000002
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_M85_SAHBWABORT_ACPU_MASK_SHIFT     2
#define NPU_SYSCTRL_FUN_S_M85_INTR_MASK_SYSCTRL_INTR_M85_SAHBWABORT_ACPU_MASK_MASK      0x00000004
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0                              0x001c
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID0_CFG_TABLE_SHIFT                          0
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID0_CFG_TABLE_MASK                           0x00000007
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL0_SHIFT                         3
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL0_MASK                          0x00000008
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID1_CFG_TABLE_SHIFT                          4
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID1_CFG_TABLE_MASK                           0x00000070
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL1_SHIFT                         7
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL1_MASK                          0x00000080
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID2_CFG_TABLE_SHIFT                          8
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID2_CFG_TABLE_MASK                           0x00000700
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL2_SHIFT                         11
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL2_MASK                          0x00000800
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID3_CFG_TABLE_SHIFT                          12
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_PID3_CFG_TABLE_MASK                           0x00007000
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL3_SHIFT                         15
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG0_IS_DRM_MID_SEL3_MASK                          0x00008000
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1                              0x0020
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID4_CFG_TABLE_SHIFT                          0
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID4_CFG_TABLE_MASK                           0x00000007
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL4_SHIFT                         3
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL4_MASK                          0x00000008
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID5_CFG_TABLE_SHIFT                          4
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID5_CFG_TABLE_MASK                           0x00000070
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL5_SHIFT                         7
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL5_MASK                          0x00000080
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID6_CFG_TABLE_SHIFT                          8
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID6_CFG_TABLE_MASK                           0x00000700
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL6_SHIFT                         11
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL6_MASK                          0x00000800
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID7_CFG_TABLE_SHIFT                          12
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_PID7_CFG_TABLE_MASK                           0x00007000
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL7_SHIFT                         15
#define NPU_SYSCTRL_FUN_S_CU_PID2MID_CFG1_IS_DRM_MID_SEL7_MASK                          0x00008000
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_ADDR_ERROR                  0x0024
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI                             0x0028
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_NS_FIREWALL_CLEAR_SHIFT                      0
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_NS_FIREWALL_PERROR_ERROR_SHIFT               1
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_NS_FIREWALL_PERROR_ERROR_MASK                0x00000002
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_NS_FIREWALL_PERROR_MID_SHIFT                 2
#define NPU_SYSCTRL_FUN_S_NS_FIREWALL_PERI_NS_FIREWALL_PERROR_MID_MASK                  0x000003fc
#define NPU_SYSCTRL_FUN_S_BELL_CTRL                                    0x002c
#define NPU_SYSCTRL_FUN_S_BELL_CTRL_UB_DDR_ITLV_SIZE_SHIFT                              0
#define NPU_SYSCTRL_FUN_S_BELL_CTRL_UB_DDR_ITLV_SIZE_MASK                               0x00000003
#define NPU_SYSCTRL_FUN_S_VDSP_CTRL                                    0x0030
#define NPU_SYSCTRL_FUN_S_VDSP_CTRL_SYSCTRL_INTR_NPU_S_VDSP_ACPU_MASK_SHIFT             0
#define NPU_SYSCTRL_FUN_S_VDSP_CTRL_SYSCTRL_INTR_NPU_S_VDSP_ACPU_MASK_MASK              0x00000001
#define NPU_SYSCTRL_FUN_S_SMMU_BYPASS_CTRL                             0x0034
#define NPU_SYSCTRL_FUN_S_SMMU_BYPASS_CTRL_BELL_SMMU_BYPASS_SEL_SHIFT                   0
#define NPU_SYSCTRL_FUN_S_SMMU_BYPASS_CTRL_BELL_SMMU_BYPASS_SEL_MASK                    0x00000001
#define NPU_SYSCTRL_FUN_S_NPU_SUBSYS_ECO_SEC_RD_RSV                    0x0038
#define NPU_SYSCTRL_FUN_S_NPU_SUBSYS_ECO_SEC_WR_RSV                    0x003c
#define NPU_SYSCTRL_FUN_S_TIMER_PAUSE_CTRL                             0x0040
#define NPU_SYSCTRL_FUN_S_TIMER_PAUSE_CTRL_TIMER_1_PAUSE_SHIFT                          0
#define NPU_SYSCTRL_FUN_S_TIMER_PAUSE_CTRL_TIMER_1_PAUSE_MASK                           0x00000001
#define NPU_SYSCTRL_FUN_S_TIMER_PAUSE_CTRL_TIMER_2_PAUSE_SHIFT                          1
#define NPU_SYSCTRL_FUN_S_TIMER_PAUSE_CTRL_TIMER_2_PAUSE_MASK                           0x00000002
#define NPU_SYSCTRL_FUN_S_WDT_0_CTRL                                   0x0044
#define NPU_SYSCTRL_FUN_S_WDT_0_CTRL_WDT_0_SPEED_UP_SHIFT                               0
#define NPU_SYSCTRL_FUN_S_WDT_0_CTRL_WDT_0_SPEED_UP_MASK                                0x00000001
#define NPU_SYSCTRL_FUN_S_WDT_0_CTRL_WDT_0_PAUSE_SHIFT                                  1
#define NPU_SYSCTRL_FUN_S_WDT_0_CTRL_WDT_0_PAUSE_MASK                                   0x00000002
#define NPU_SYSCTRL_FUN_S_VDSP_RESET_VEC1_SEL                          0x0048
#define NPU_SYSCTRL_FUN_S_VDSP_RESET_VEC1_SEL_VDSP_RESET_VEC1_SEL_SHIFT                 0
#define NPU_SYSCTRL_FUN_S_VDSP_RESET_VEC1_SEL_VDSP_RESET_VEC1_SEL_MASK                  0x00000001
#define NPU_SYSCTRL_FUN_S_SYSCTRL_VDSP_RESET_VEC1                      0x004c

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_sysctrl_fun_s_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_m85_cpuwait :  1;
        unsigned int reserved_0          : 31;
    } reg;
} npu_sysctrl_fun_s_m85_cpuwait_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_m85_initsvtor : 25;
        unsigned int reserved_0            :  7;
    } reg;
} npu_sysctrl_fun_s_m85_initsvtor_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_m85_cfgmemalias  :  5;
        unsigned int sysctrl_m85_cfgbigend    :  1;
        unsigned int sysctrl_m85_mpunsdisable :  1;
        unsigned int sysctrl_m85_mpusdisable  :  1;
        unsigned int sysctrl_m85_saudisable   :  1;
        unsigned int sysctrl_m85_cfgpacbti    :  1;
        unsigned int reserved_0               : 22;
    } reg;
} npu_sysctrl_fun_s_m85_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_m85_cfgsstcalib : 26;
        unsigned int reserved_0              :  6;
    } reg;
} npu_sysctrl_fun_s_m85_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_m85_cfgnsstcalib : 26;
        unsigned int reserved_0               :  6;
    } reg;
} npu_sysctrl_fun_s_m85_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_intr_npu_m85_lockup_acpu_mask      :  1;
        unsigned int sysctrl_intr_npu_m85_sysresetreq_acpu_mask :  1;
        unsigned int sysctrl_intr_m85_sahbwabort_acpu_mask      :  1;
        unsigned int reserved_0                                 : 29;
    } reg;
} npu_sysctrl_fun_s_m85_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pid0_cfg_table  :  3;
        unsigned int is_drm_mid_sel0 :  1;
        unsigned int pid1_cfg_table  :  3;
        unsigned int is_drm_mid_sel1 :  1;
        unsigned int pid2_cfg_table  :  3;
        unsigned int is_drm_mid_sel2 :  1;
        unsigned int pid3_cfg_table  :  3;
        unsigned int is_drm_mid_sel3 :  1;
        unsigned int _bm_            : 16;
    } reg;
} npu_sysctrl_fun_s_cu_pid2mid_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pid4_cfg_table  :  3;
        unsigned int is_drm_mid_sel4 :  1;
        unsigned int pid5_cfg_table  :  3;
        unsigned int is_drm_mid_sel5 :  1;
        unsigned int pid6_cfg_table  :  3;
        unsigned int is_drm_mid_sel6 :  1;
        unsigned int pid7_cfg_table  :  3;
        unsigned int is_drm_mid_sel7 :  1;
        unsigned int _bm_            : 16;
    } reg;
} npu_sysctrl_fun_s_cu_pid2mid_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_firewall_perror_addr : 32;
    } reg;
} npu_sysctrl_fun_s_ns_firewall_peri_addr_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ns_firewall_clear        :  1;
        unsigned int ns_firewall_perror_error :  1;
        unsigned int ns_firewall_perror_mid   :  8;
        unsigned int reserved_0               : 22;
    } reg;
} npu_sysctrl_fun_s_ns_firewall_peri_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_ddr_itlv_size :  2;
        unsigned int reserved_0       : 30;
    } reg;
} npu_sysctrl_fun_s_bell_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_intr_npu_s_vdsp_acpu_mask :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} npu_sysctrl_fun_s_vdsp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bell_smmu_bypass_sel :  1;
        unsigned int reserved_0           : 31;
    } reg;
} npu_sysctrl_fun_s_smmu_bypass_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subsys_sec_rd : 32;
    } reg;
} npu_sysctrl_fun_s_npu_subsys_eco_sec_rd_rsv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subsys_sec_wr : 32;
    } reg;
} npu_sysctrl_fun_s_npu_subsys_eco_sec_wr_rsv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int timer_1_pause :  1;
        unsigned int timer_2_pause :  1;
        unsigned int reserved_0    : 30;
    } reg;
} npu_sysctrl_fun_s_timer_pause_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdt_0_speed_up :  1;
        unsigned int wdt_0_pause    :  1;
        unsigned int reserved_0     : 30;
    } reg;
} npu_sysctrl_fun_s_wdt_0_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_reset_vec1_sel :  1;
        unsigned int reserved_0          : 31;
    } reg;
} npu_sysctrl_fun_s_vdsp_reset_vec1_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_reset_vec1 : 32;
    } reg;
} npu_sysctrl_fun_s_sysctrl_vdsp_reset_vec1_t;

#endif
