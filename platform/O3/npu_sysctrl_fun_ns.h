/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_sysctrl_fun_ns
 *
 */

#ifndef __NPU_SYSCTRL_FUN_NS_REGIF_H__
#define __NPU_SYSCTRL_FUN_NS_REGIF_H__

#define NPU_SYSCTRL_FUN_NS_VERSION                                        0x0000
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_NS_VDSP_CTRL                           0x0004
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_NS_VDSP_CTRL_VDSP_RUN_STALL_SHIFT                    1
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_NS_VDSP_CTRL_VDSP_RUN_STALL_MASK                     0x00000002
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_NS_VDSP_CTRL_SYSCTRL_INTR_NPU_NS_VDSP_ACPU_MASK_SHIFT 2
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_NS_VDSP_CTRL_SYSCTRL_INTR_NPU_NS_VDSP_ACPU_MASK_MASK  0x00000004
#define NPU_SYSCTRL_FUN_NS_RSV_0                                          0x0008
#define NPU_SYSCTRL_FUN_NS_OCD                                            0x000c
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_BREAKIN_SHIFT                                       0
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_BREAKIN_MASK                                        0x00000001
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_BREAKOUT_ACK_SHIFT                                  3
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_BREAKOUT_ACK_MASK                                   0x00000008
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_OCD_DEBUG_STALL_SHIFT                               4
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_OCD_DEBUG_STALL_MASK                                0x00000010
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_OCD_HALT_ON_SHIFT                                   5
#define NPU_SYSCTRL_FUN_NS_OCD_VDSP_OCD_HALT_ON_MASK                                    0x00000020
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL                    0x0010
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_ARCACHE_SW_SHIFT         0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_ARCACHE_SW_MASK          0x00000001
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_AWCACHE_SW_SHIFT         1
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_AWCACHE_SW_MASK          0x00000002
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_ARCACHE_SW_SHIFT        2
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_ARCACHE_SW_MASK         0x00000004
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_AWCACHE_SW_SHIFT        3
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_AWCACHE_SW_MASK         0x00000008
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_ARCACHE_SHIFT            4
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_ARCACHE_MASK             0x000000f0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_AWCACHE_SHIFT            8
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_ID_AWCACHE_MASK             0x00000f00
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_ARCACHE_SHIFT           12
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_ARCACHE_MASK            0x0000f000
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_AWCACHE_SHIFT           16
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_CACHE_CTRL_VDSP_DMA_AWCACHE_MASK            0x000f0000
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL                     0x0014
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_ID_ARUSER_SHIFT      0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_ID_ARUSER_MASK       0x0000003f
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_ID_AWUSER_SHIFT      6
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_ID_AWUSER_MASK       0x00000fc0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_DMA_ARUSER_SHIFT     12
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_DMA_ARUSER_MASK      0x0003f000
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_DMA_AWUSER_SHIFT     18
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_AXI_USER_CTRL_SYSCTRL_VDSP_DMA_AWUSER_MASK      0x00fc0000
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL                          0x0018
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_DMA_QOS_CTRL_AW_SHIFT     0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_DMA_QOS_CTRL_AW_MASK      0x0000000f
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_DMA_QOS_CTRL_AR_SHIFT     4
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_DMA_QOS_CTRL_AR_MASK      0x000000f0
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_ID_QOS_CTRL_AW_SHIFT      8
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_ID_QOS_CTRL_AW_MASK       0x00000300
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_ID_QOS_CTRL_AR_SHIFT      10
#define NPU_SYSCTRL_FUN_NS_SYSCTRL_VDSP_QOS_CTRL_SYSCTRL_VDSP_ID_QOS_CTRL_AR_MASK       0x00000c00
#define NPU_SYSCTRL_FUN_NS_NPU_MEM_CFG_REG_0                              0x001c
#define NPU_SYSCTRL_FUN_NS_NPU_MEM_CFG_REG_1                              0x0020
#define NPU_SYSCTRL_FUN_NS_NPU_MEM_CFG_REG_2                              0x0024
#define NPU_SYSCTRL_FUN_NS_PERF_STAT_CFG                                  0x0028
#define NPU_SYSCTRL_FUN_NS_PERF_STAT_CFG_ICFG_CKG_BYPASS_SHIFT                          0
#define NPU_SYSCTRL_FUN_NS_PERF_STAT_CFG_ICFG_CKG_BYPASS_MASK                           0x00000001
#define NPU_SYSCTRL_FUN_NS_PERF_STAT_CFG_PERF_GAT_BYPASS_SHIFT                          1
#define NPU_SYSCTRL_FUN_NS_PERF_STAT_CFG_PERF_GAT_BYPASS_MASK                           0x00000002
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG                                0x002c
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_EN_SHIFT                            0
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_EN_MASK                             0x00000001
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_CLEAR_SHIFT                            1
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_CLEAR_MASK                             0x00000002
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_CLK_GT_SHIFT                           2
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_CLK_GT_MASK                            0x00000004
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_SEL_SHIFT                           3
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_SEL_MASK                            0x000003f8
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_TIMER_SEL_SHIFT                        10
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_TIMER_SEL_MASK                         0x00000c00
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_DBG_DIV_SHIFT                       12
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_DBG_DIV_MASK                        0x0003f000
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_CLK_DIV_SHIFT                       18
#define NPU_SYSCTRL_FUN_NS_BELL_PROCMC_CFG_PROCM_RO_CLK_DIV_MASK                        0x00040000
#define NPU_SYSCTRL_FUN_NS_SUBSYS_MISC_CTRL                               0x0030
#define NPU_SYSCTRL_FUN_NS_SUBSYS_MISC_CTRL_VDSP_MUX_SEL_SHIFT                          0
#define NPU_SYSCTRL_FUN_NS_SUBSYS_MISC_CTRL_VDSP_MUX_SEL_MASK                           0x00000001
#define NPU_SYSCTRL_FUN_NS_SUBSYS_MISC_CTRL_SYSCTRL_M85_ADDR_SEL_SHIFT                  1
#define NPU_SYSCTRL_FUN_NS_SUBSYS_MISC_CTRL_SYSCTRL_M85_ADDR_SEL_MASK                   0x0000000e
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE                            0x0034
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M0_SHIFT           0
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M0_MASK            0x00000007
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M1_SHIFT           3
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M1_MASK            0x00000038
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M2_SHIFT           6
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M2_MASK            0x000001c0
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M3_SHIFT           9
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_ICFG_IDLE_DLY_CUP2AXI_M3_MASK            0x00000e00
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M0_SHIFT                12
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M0_MASK                 0x00001000
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M1_SHIFT                13
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M1_MASK                 0x00002000
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M2_SHIFT                14
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M2_MASK                 0x00004000
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M3_SHIFT                15
#define NPU_SYSCTRL_FUN_NS_SMMU_CUP_AXI_BRIDGE_PBHA_SEL_AXI2CUP_M3_MASK                 0x00008000
#define NPU_SYSCTRL_FUN_NS_RSV_1                                          0x0038
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS                                  0x003c
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_VM_IPC_GT_BYPASS_SHIFT                    0
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_VM_IPC_GT_BYPASS_MASK                     0x00000001
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_NS_IPC_GT_BYPASS_SHIFT                    1
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_NS_IPC_GT_BYPASS_MASK                     0x00000002
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_S_IPC_GT_BYPASS_SHIFT                     2
#define NPU_SYSCTRL_FUN_NS_IPC_GT_BYPASS_IPCM_S_IPC_GT_BYPASS_MASK                      0x00000004
#define NPU_SYSCTRL_FUN_NS_WDT_CTRL                                       0x0040
#define NPU_SYSCTRL_FUN_NS_WDT_CTRL_WDT_1_SPEED_UP_SHIFT                                0
#define NPU_SYSCTRL_FUN_NS_WDT_CTRL_WDT_1_SPEED_UP_MASK                                 0x00000001
#define NPU_SYSCTRL_FUN_NS_WDT_CTRL_WDT_1_PAUSE_SHIFT                                   1
#define NPU_SYSCTRL_FUN_NS_WDT_CTRL_WDT_1_PAUSE_MASK                                    0x00000002
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG                                  0x0044
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_BELL_DDR_PARTID_W_SHIFT                        0
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_BELL_DDR_PARTID_W_MASK                         0x0000000f
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_BELL_SLC_PARTID_W_SHIFT                        4
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_BELL_SLC_PARTID_W_MASK                         0x000000f0
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_CP_DDR_PARTID_W_SHIFT                          8
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_CP_DDR_PARTID_W_MASK                           0x00000f00
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_CP_SLC_PARTID_W_SHIFT                          12
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_CP_SLC_PARTID_W_MASK                           0x0000f000
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_M85_DDR_PARTID_W_SHIFT                         16
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_M85_DDR_PARTID_W_MASK                          0x000f0000
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_M85_SLC_PARTID_W_SHIFT                         20
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_M85_SLC_PARTID_W_MASK                          0x00f00000
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_VDSP_SLC_PARTID_W_SHIFT                        24
#define NPU_SYSCTRL_FUN_NS_PART_ID_W_CFG_VDSP_SLC_PARTID_W_MASK                         0x0f000000
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG                                  0x0048
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_BELL_DDR_PARTID_R_SHIFT                        0
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_BELL_DDR_PARTID_R_MASK                         0x0000000f
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_BELL_SLC_PARTID_R_SHIFT                        4
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_BELL_SLC_PARTID_R_MASK                         0x000000f0
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_CP_DDR_PARTID_R_SHIFT                          8
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_CP_DDR_PARTID_R_MASK                           0x00000f00
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_CP_SLC_PARTID_R_SHIFT                          12
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_CP_SLC_PARTID_R_MASK                           0x0000f000
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_M85_DDR_PARTID_R_SHIFT                         16
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_M85_DDR_PARTID_R_MASK                          0x000f0000
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_M85_SLC_PARTID_R_SHIFT                         20
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_M85_SLC_PARTID_R_MASK                          0x00f00000
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_VDSP_SLC_PARTID_R_SHIFT                        24
#define NPU_SYSCTRL_FUN_NS_PART_ID_R_CFG_VDSP_SLC_PARTID_R_MASK                         0x0f000000
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL                             0x004c
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_BELL_VA_BYPASS_SEL_SHIFT                  0
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_BELL_VA_BYPASS_SEL_MASK                   0x00000001
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_CP_VA_BYPASS_SEL_SHIFT                    1
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_CP_VA_BYPASS_SEL_MASK                     0x00000002
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_CP_PBHA_SW_EN_SEL_SHIFT                   2
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_CP_PBHA_SW_EN_SEL_MASK                    0x00000004
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_M85_VA_BYPASS_SEL_SHIFT                   3
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_M85_VA_BYPASS_SEL_MASK                    0x00000008
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_M85_PBHA_SW_EN_SEL_SHIFT                  4
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_M85_PBHA_SW_EN_SEL_MASK                   0x00000010
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_VDSP_PBHA_SW_EN_SEL_SHIFT                 5
#define NPU_SYSCTRL_FUN_NS_PBHA_VA_BYPASS_SEL_VDSP_PBHA_SW_EN_SEL_MASK                  0x00000020
#define NPU_SYSCTRL_FUN_NS_CUB_WRAP_CTRL                                  0x0050
#define NPU_SYSCTRL_FUN_NS_CUB_WRAP_CTRL_CKG_BYP_PD_PC_PDS_SHIFT                        0
#define NPU_SYSCTRL_FUN_NS_CUB_WRAP_CTRL_CKG_BYP_PD_PC_PDS_MASK                         0x00000001
#define NPU_SYSCTRL_FUN_NS_NPU_SUBSYS_ECO_NONSEC_RD_RSV                   0x0054
#define NPU_SYSCTRL_FUN_NS_NPU_SUBSYS_ECO_NONSEC_WR_RSV                   0x0058

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_sysctrl_fun_ns_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                         :  1;
        unsigned int vdsp_run_stall                     :  1;
        unsigned int sysctrl_intr_npu_ns_vdsp_acpu_mask :  1;
        unsigned int reserved_1                         : 29;
    } reg;
} npu_sysctrl_fun_ns_sysctrl_ns_vdsp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} npu_sysctrl_fun_ns_rsv_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_breakin         :  1;
        unsigned int reserved_0           :  2;
        unsigned int vdsp_breakout_ack    :  1;
        unsigned int vdsp_ocd_debug_stall :  1;
        unsigned int vdsp_ocd_halt_on     :  1;
        unsigned int reserved_1           : 26;
    } reg;
} npu_sysctrl_fun_ns_ocd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_id_arcache_sw  :  1;
        unsigned int vdsp_id_awcache_sw  :  1;
        unsigned int vdsp_dma_arcache_sw :  1;
        unsigned int vdsp_dma_awcache_sw :  1;
        unsigned int vdsp_id_arcache     :  4;
        unsigned int vdsp_id_awcache     :  4;
        unsigned int vdsp_dma_arcache    :  4;
        unsigned int vdsp_dma_awcache    :  4;
        unsigned int reserved_0          : 12;
    } reg;
} npu_sysctrl_fun_ns_sysctrl_vdsp_axi_cache_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_vdsp_id_aruser  :  6;
        unsigned int sysctrl_vdsp_id_awuser  :  6;
        unsigned int sysctrl_vdsp_dma_aruser :  6;
        unsigned int sysctrl_vdsp_dma_awuser :  6;
        unsigned int reserved_0              :  8;
    } reg;
} npu_sysctrl_fun_ns_sysctrl_vdsp_axi_user_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysctrl_vdsp_dma_qos_ctrl_aw :  4;
        unsigned int sysctrl_vdsp_dma_qos_ctrl_ar :  4;
        unsigned int sysctrl_vdsp_id_qos_ctrl_aw  :  2;
        unsigned int sysctrl_vdsp_id_qos_ctrl_ar  :  2;
        unsigned int reserved_0                   : 20;
    } reg;
} npu_sysctrl_fun_ns_sysctrl_vdsp_qos_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_l : 32;
    } reg;
} npu_sysctrl_fun_ns_npu_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_m : 32;
    } reg;
} npu_sysctrl_fun_ns_npu_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_h : 32;
    } reg;
} npu_sysctrl_fun_ns_npu_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icfg_ckg_bypass :  1;
        unsigned int perf_gat_bypass :  1;
        unsigned int reserved_0      : 30;
    } reg;
} npu_sysctrl_fun_ns_perf_stat_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_en      :  1;
        unsigned int procm_clear      :  1;
        unsigned int procm_clk_gt     :  1;
        unsigned int procm_ro_sel     :  7;
        unsigned int procm_timer_sel  :  2;
        unsigned int procm_ro_dbg_div :  6;
        unsigned int procm_ro_clk_div :  1;
        unsigned int reserved_0       : 13;
    } reg;
} npu_sysctrl_fun_ns_bell_procmc_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdsp_mux_sel         :  1;
        unsigned int sysctrl_m85_addr_sel :  3;
        unsigned int reserved_0           : 28;
    } reg;
} npu_sysctrl_fun_ns_subsys_misc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int icfg_idle_dly_cup2axi_m0 :  3;
        unsigned int icfg_idle_dly_cup2axi_m1 :  3;
        unsigned int icfg_idle_dly_cup2axi_m2 :  3;
        unsigned int icfg_idle_dly_cup2axi_m3 :  3;
        unsigned int pbha_sel_axi2cup_m0      :  1;
        unsigned int pbha_sel_axi2cup_m1      :  1;
        unsigned int pbha_sel_axi2cup_m2      :  1;
        unsigned int pbha_sel_axi2cup_m3      :  1;
        unsigned int reserved_0               : 16;
    } reg;
} npu_sysctrl_fun_ns_smmu_cup_axi_bridge_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} npu_sysctrl_fun_ns_rsv_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm_vm_ipc_gt_bypass :  1;
        unsigned int ipcm_ns_ipc_gt_bypass :  1;
        unsigned int ipcm_s_ipc_gt_bypass  :  1;
        unsigned int reserved_0            : 29;
    } reg;
} npu_sysctrl_fun_ns_ipc_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wdt_1_speed_up :  1;
        unsigned int wdt_1_pause    :  1;
        unsigned int reserved_0     : 30;
    } reg;
} npu_sysctrl_fun_ns_wdt_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bell_ddr_partid_w :  4;
        unsigned int bell_slc_partid_w :  4;
        unsigned int cp_ddr_partid_w   :  4;
        unsigned int cp_slc_partid_w   :  4;
        unsigned int m85_ddr_partid_w  :  4;
        unsigned int m85_slc_partid_w  :  4;
        unsigned int vdsp_slc_partid_w :  4;
        unsigned int reserved_0        :  4;
    } reg;
} npu_sysctrl_fun_ns_part_id_w_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bell_ddr_partid_r :  4;
        unsigned int bell_slc_partid_r :  4;
        unsigned int cp_ddr_partid_r   :  4;
        unsigned int cp_slc_partid_r   :  4;
        unsigned int m85_ddr_partid_r  :  4;
        unsigned int m85_slc_partid_r  :  4;
        unsigned int vdsp_slc_partid_r :  4;
        unsigned int reserved_0        :  4;
    } reg;
} npu_sysctrl_fun_ns_part_id_r_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bell_va_bypass_sel  :  1;
        unsigned int cp_va_bypass_sel    :  1;
        unsigned int cp_pbha_sw_en_sel   :  1;
        unsigned int m85_va_bypass_sel   :  1;
        unsigned int m85_pbha_sw_en_sel  :  1;
        unsigned int vdsp_pbha_sw_en_sel :  1;
        unsigned int reserved_0          : 26;
    } reg;
} npu_sysctrl_fun_ns_pbha_va_bypass_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_byp_pd_pc_pds :  1;
        unsigned int reserved_0        : 31;
    } reg;
} npu_sysctrl_fun_ns_cub_wrap_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subsys_nonsec_rd : 32;
    } reg;
} npu_sysctrl_fun_ns_npu_subsys_eco_nonsec_rd_rsv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int subsys_nonsec_wr : 32;
    } reg;
} npu_sysctrl_fun_ns_npu_subsys_eco_nonsec_wr_rsv_t;

#endif
