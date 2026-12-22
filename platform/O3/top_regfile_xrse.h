/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for top_regfile_xrse
 *
 */

#ifndef __TOP_REGFILE_XRSE_REGIF_H__
#define __TOP_REGFILE_XRSE_REGIF_H__

#define TOP_REGFILE_XRSE_E100_VERSION                          0x0000
#define TOP_REGFILE_XRSE_CFGITCMEN0                            0x0004
#define TOP_REGFILE_XRSE_CFGITCMEN0_CFGITCMEN0_SHIFT                             0
#define TOP_REGFILE_XRSE_CFGITCMEN0_CFGITCMEN0_MASK                              0x00000001
#define TOP_REGFILE_XRSE_CFGITCMBASEADDR0                      0x0008
#define TOP_REGFILE_XRSE_CFGITCMBASEADDR0_CFGITCMBASEADDR0_SHIFT                 0
#define TOP_REGFILE_XRSE_CFGITCMBASEADDR0_CFGITCMBASEADDR0_MASK                  0x03ffffff
#define TOP_REGFILE_XRSE_CFGDTCMBASEADDR0                      0x000c
#define TOP_REGFILE_XRSE_CFGDTCMBASEADDR0_CFGDTCMBASEADDR0_SHIFT                 0
#define TOP_REGFILE_XRSE_CFGDTCMBASEADDR0_CFGDTCMBASEADDR0_MASK                  0x03ffffff
#define TOP_REGFILE_XRSE_CFGMM                                 0x0034
#define TOP_REGFILE_XRSE_CFGMM_BROADCASTATOMICM_SHIFT                            0
#define TOP_REGFILE_XRSE_CFGMM_BROADCASTATOMICM_MASK                             0x00000001
#define TOP_REGFILE_XRSE_CFGMM_CFGMMPOISON_SHIFT                                 1
#define TOP_REGFILE_XRSE_CFGMM_CFGMMPOISON_MASK                                  0x00000002
#define TOP_REGFILE_XRSE_CFGEND                                0x0038
#define TOP_REGFILE_XRSE_CFGEND_CFGEND_SHIFT                                     0
#define TOP_REGFILE_XRSE_CFGEND_CFGEND_MASK                                      0x00000001
#define TOP_REGFILE_XRSE_CFGLLPPIMP                            0x0044
#define TOP_REGFILE_XRSE_CFGLLPPIMP_CFGLLPPIMP_SHIFT                             0
#define TOP_REGFILE_XRSE_CFGLLPPIMP_CFGLLPPIMP_MASK                              0x00000001
#define TOP_REGFILE_XRSE_CFGLLPPBASEADDR                       0x0048
#define TOP_REGFILE_XRSE_CFGLLPPBASEADDR_CFGLLPPBASEADDR_SHIFT                   0
#define TOP_REGFILE_XRSE_CFGLLPPBASEADDR_CFGLLPPBASEADDR_MASK                    0x00001fff
#define TOP_REGFILE_XRSE_CFGACELSTCMBASEADDR                   0x004c
#define TOP_REGFILE_XRSE_CFGACELSTCMBASEADDR_CFGACELSTCMBASEADDR_SHIFT           0
#define TOP_REGFILE_XRSE_CFGACELSTCMBASEADDR_CFGACELSTCMBASEADDR_MASK            0x0000ffff
#define TOP_REGFILE_XRSE_CFGL2EVAIMP                           0x0050
#define TOP_REGFILE_XRSE_CFGL2EVAIMP_CFGL2EVAIMP_SHIFT                           0
#define TOP_REGFILE_XRSE_CFGL2EVAIMP_CFGL2EVAIMP_MASK                            0x00000001
#define TOP_REGFILE_XRSE_CFGMPIDRAFF                           0x0058
#define TOP_REGFILE_XRSE_CFGMPIDRAFF_CFGMPIDRAFF2_SHIFT                          0
#define TOP_REGFILE_XRSE_CFGMPIDRAFF_CFGMPIDRAFF2_MASK                           0x000000ff
#define TOP_REGFILE_XRSE_CFGMPIDRAFF_CFGMPIDRAFF3_SHIFT                          8
#define TOP_REGFILE_XRSE_CFGMPIDRAFF_CFGMPIDRAFF3_MASK                           0x0000ff00
#define TOP_REGFILE_XRSE_CICDISABLE                            0x005c
#define TOP_REGFILE_XRSE_CICDISABLE_CICDISABLE_SHIFT                             0
#define TOP_REGFILE_XRSE_CICDISABLE_CICDISABLE_MASK                              0x00000001
#define TOP_REGFILE_XRSE_CPUHALT                               0x0060
#define TOP_REGFILE_XRSE_CPUHALT_CPUHALT0_SHIFT                                  0
#define TOP_REGFILE_XRSE_CPUHALT_CPUHALT0_MASK                                   0x00000001
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL                      0x0064
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QDENY_SHIFT                    0
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QDENY_MASK                     0x00000001
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QACCEPTN_SHIFT                 1
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QACCEPTN_MASK                  0x00000002
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QREQN_SHIFT                    2
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QREQN_MASK                     0x00000004
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QACTIVE_SHIFT                  3
#define TOP_REGFILE_XRSE_CLK_CPU_QCHANNEL_CLK_CPU_QACTIVE_MASK                   0x00000008
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL                  0x0068
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QDENY_SHIFT            0
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QDENY_MASK             0x00000001
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACCEPTN_SHIFT         1
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACCEPTN_MASK          0x00000002
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QREQN_SHIFT            2
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QREQN_MASK             0x00000004
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACTIVE_SHIFT          3
#define TOP_REGFILE_XRSE_CLK_DBG_CPU_QCHANNEL_CLK_DBG_CPU_QACTIVE_MASK           0x00000008
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL                      0x006c
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QDENY_SHIFT                    0
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QDENY_MASK                     0x00000001
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QACCEPTN_SHIFT                 1
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QACCEPTN_MASK                  0x00000002
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QREQN_SHIFT                    2
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QREQN_MASK                     0x00000004
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QACTIVE_SHIFT                  3
#define TOP_REGFILE_XRSE_CLK_ATB_QCHANNEL_CLK_ATB_QACTIVE_MASK                   0x00000008
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL                      0x0070
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QDENY_SHIFT                    0
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QDENY_MASK                     0x00000001
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QACCEPTN_SHIFT                 1
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QACCEPTN_MASK                  0x00000002
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QREQN_SHIFT                    2
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QREQN_MASK                     0x00000004
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QACTIVE_SHIFT                  3
#define TOP_REGFILE_XRSE_CLK_DBG_QCHANNEL_CLK_DBG_QACTIVE_MASK                   0x00000008
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL                      0x0074
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QDENY_SHIFT                    0
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QDENY_MASK                     0x00000001
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QACCEPTN_SHIFT                 1
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QACCEPTN_MASK                  0x00000002
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QREQN_SHIFT                    2
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QREQN_MASK                     0x00000004
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QACTIVE_SHIFT                  3
#define TOP_REGFILE_XRSE_CLK_CIC_QCHANNEL_CLK_CIC_QACTIVE_MASK                   0x00000008
#define TOP_REGFILE_XRSE_PWR_QCHANNEL                          0x0078
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQDENY_SHIFT                             0
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQDENY_MASK                              0x00000001
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQACCEPTN_SHIFT                          1
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQACCEPTN_MASK                           0x00000002
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQREQN_SHIFT                             2
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQREQN_MASK                              0x00000004
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQACTIVE_SHIFT                           3
#define TOP_REGFILE_XRSE_PWR_QCHANNEL_PWRQACTIVE_MASK                            0x00000008
#define TOP_REGFILE_XRSE_COREINSTR                             0x007c
#define TOP_REGFILE_XRSE_COREINSTR_COREINSTRRUN_SHIFT                            0
#define TOP_REGFILE_XRSE_COREINSTR_COREINSTRRUN_MASK                             0x00000001
#define TOP_REGFILE_XRSE_COREINSTR_COREINSTRRET_SHIFT                            1
#define TOP_REGFILE_XRSE_COREINSTR_COREINSTRRET_MASK                             0x00000002
#define TOP_REGFILE_XRSE_CORE0PPUHWSTAT                        0x0080
#define TOP_REGFILE_XRSE_CORE0PPUHWSTAT_CORE0PPUHWSTAT_SHIFT                     0
#define TOP_REGFILE_XRSE_CORE0PPUHWSTAT_CORE0PPUHWSTAT_MASK                      0x000007ff
#define TOP_REGFILE_XRSE_CLUSTERPPUHWSTAT                      0x0084
#define TOP_REGFILE_XRSE_CLUSTERPPUHWSTAT_CLUSTERPPUHWSTAT_SHIFT                 0
#define TOP_REGFILE_XRSE_CLUSTERPPUHWSTAT_CLUSTERPPUHWSTAT_MASK                  0x0007ffff
#define TOP_REGFILE_XRSE_DBGACK                                0x0088
#define TOP_REGFILE_XRSE_DBGACK_DBGACK_SHIFT                                     0
#define TOP_REGFILE_XRSE_DBGACK_DBGACK_MASK                                      0x00000001
#define TOP_REGFILE_XRSE_WFI                                   0x008c
#define TOP_REGFILE_XRSE_WFI_WFI_SHIFT                                           0
#define TOP_REGFILE_XRSE_WFI_WFI_MASK                                            0x00000001
#define TOP_REGFILE_XRSE_WFE                                   0x0090
#define TOP_REGFILE_XRSE_WFE_WFE_SHIFT                                           0
#define TOP_REGFILE_XRSE_WFE_WFE_MASK                                            0x00000001
#define TOP_REGFILE_XRSE_ROM_LOCK_OR                           0x0094
#define TOP_REGFILE_XRSE_ROM_LOCK_OR_ROM_LOCK_OR_SHIFT                           0
#define TOP_REGFILE_XRSE_ROM_LOCK_OR_ROM_LOCK_OR_MASK                            0x00000001
#define TOP_REGFILE_XRSE_INIT_ITCM_ADDR                        0x0098
#define TOP_REGFILE_XRSE_ROM_LOCK                              0x009c
#define TOP_REGFILE_XRSE_ROM_LOCK_ROM_LOCK_SHIFT                                 0
#define TOP_REGFILE_XRSE_ROM_LOCK_ROM_LOCK_MASK                                  0x00000001
#define TOP_REGFILE_XRSE_ROM_LOCK_DELAY                        0x00a0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_ADDR_0                   0x00a4
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_ADDR_1                   0x00a8
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_RAW                      0x00ac
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_RAW_ROM_LOCK_ERR_RAW_SHIFT                 0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_RAW_ROM_LOCK_ERR_RAW_MASK                  0x00000001
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_CLR                      0x00b0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_CLR_ROM_LOCK_ERR_CLR_SHIFT                 0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_MASK                     0x00b4
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_MASK_ROM_LOCK_ERR_MASK_SHIFT               0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_MASK_ROM_LOCK_ERR_MASK_MASK                0x00000001
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_STAT                     0x00b8
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_STAT_ROM_LOCK_ERR_STAT_SHIFT               0
#define TOP_REGFILE_XRSE_ROM_LOCK_ERR_STAT_ROM_LOCK_ERR_STAT_MASK                0x00000001
#define TOP_REGFILE_XRSE_RAM_INIT                              0x00bc
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_EN_SHIFT                              0
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_EN_MASK                               0x00000001
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_SEL_SHIFT                             1
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_SEL_MASK                              0x00000002
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_DONE_SHIFT                            2
#define TOP_REGFILE_XRSE_RAM_INIT_RAM_INIT_DONE_MASK                             0x00000004
#define TOP_REGFILE_XRSE_CFG_L2DB                              0x00c0
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_SURPLUS_WATERMASK_SHIFT               0
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_SURPLUS_WATERMASK_MASK                0x0000000f
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_SO_WATERMASK_SHIFT                    4
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_SO_WATERMASK_MASK                     0x000000f0
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_MT_WATERMASK_SHIFT                    8
#define TOP_REGFILE_XRSE_CFG_L2DB_CFG_L2DB_MT_WATERMASK_MASK                     0x00000f00
#define TOP_REGFILE_XRSE_E100_RMW_RAS_BYPASS                   0x00c4
#define TOP_REGFILE_XRSE_E100_RMW_RAS_BYPASS_E100_RMW_RAS_BYPASS_SHIFT           0
#define TOP_REGFILE_XRSE_E100_RMW_RAS_BYPASS_E100_RMW_RAS_BYPASS_MASK            0x00000001
#define TOP_REGFILE_XRSE_FPGA_TEST                             0x00c8
#define TOP_REGFILE_XRSE_CLUSTER_RESERVE_I_H                   0x00cc
#define TOP_REGFILE_XRSE_CLUSTER_RESERVE_I_L                   0x00d0
#define TOP_REGFILE_XRSE_CLUSTER_RESERVE_O_H                   0x00d4
#define TOP_REGFILE_XRSE_CLUSTER_RESERVE_O_L                   0x00d8
#define TOP_REGFILE_XRSE_CORE_IDLE_CTL_STS                     0x1000
#define TOP_REGFILE_XRSE_CORE_IDLE_CTL_STS_CORE_IDLE_CTL_STS_SHIFT               0
#define TOP_REGFILE_XRSE_CORE_IDLE_CTL_STS_CORE_IDLE_CTL_STS_MASK                0x000007ff
#define TOP_REGFILE_XRSE_CLUSTER_CPMIDLE_STS                   0x1004
#define TOP_REGFILE_XRSE_CLUSTER_CPMIDLE_STS_CLUSTER_CPMIDLE_STS_SHIFT           0
#define TOP_REGFILE_XRSE_CLUSTER_CPMIDLE_STS_CLUSTER_CPMIDLE_STS_MASK            0x000fffff
#define TOP_REGFILE_XRSE_CORE_CPMIDLE_STS                      0x1008
#define TOP_REGFILE_XRSE_CORE_CPMIDLE_STS_CORE_CPMIDLE_STS_SHIFT                 0
#define TOP_REGFILE_XRSE_CORE_CPMIDLE_STS_CORE_CPMIDLE_STS_MASK                  0x000003ff
#define TOP_REGFILE_XRSE_CORE_DEV_PCHN_STS                     0x100c
#define TOP_REGFILE_XRSE_CORE_DEV_PCHN_STS_CORE_DEV_PCHN_STS_SHIFT               0
#define TOP_REGFILE_XRSE_CORE_DEV_PCHN_STS_CORE_DEV_PCHN_STS_MASK                0x0003ffff
#define TOP_REGFILE_XRSE_CLUSTER_DEV_PCHN_STS                  0x1010
#define TOP_REGFILE_XRSE_CLUSTER_DEV_PCHN_STS_CLUSTER_DEV_PCHN_STS_SHIFT         0
#define TOP_REGFILE_XRSE_CLUSTER_DEV_PCHN_STS_CLUSTER_DEV_PCHN_STS_MASK          0x07ffffff
#define TOP_REGFILE_XRSE_CORE_PCSM_PCHN_STS                    0x1014
#define TOP_REGFILE_XRSE_CORE_PCSM_PCHN_STS_CORE_PCSM_PCHN_STS_SHIFT             0
#define TOP_REGFILE_XRSE_CORE_PCSM_PCHN_STS_CORE_PCSM_PCHN_STS_MASK              0x0000003f
#define TOP_REGFILE_XRSE_CLUSTER_PCSM_PCHN_STS                 0x1018
#define TOP_REGFILE_XRSE_CLUSTER_PCSM_PCHN_STS_CLUSTER_PCSM_PCHN_STS_SHIFT       0
#define TOP_REGFILE_XRSE_CLUSTER_PCSM_PCHN_STS_CLUSTER_PCSM_PCHN_STS_MASK        0x000000ff
#define TOP_REGFILE_XRSE_L2_DFX_BUS0                           0x101c
#define TOP_REGFILE_XRSE_L2_DFX_BUS1                           0x1020
#define TOP_REGFILE_XRSE_L2_DFX_BUS2                           0x1024
#define TOP_REGFILE_XRSE_L2_DFX_BUS3                           0x1028
#define TOP_REGFILE_XRSE_L2_DFX_BUS4                           0x102c
#define TOP_REGFILE_XRSE_L2_DFX_BUS5                           0x1030
#define TOP_REGFILE_XRSE_DPU_DFX_SEL                           0x1100
#define TOP_REGFILE_XRSE_DPU_DFX_SEL_DPU_DFX_SEL_SHIFT                           0
#define TOP_REGFILE_XRSE_DPU_DFX_SEL_DPU_DFX_SEL_MASK                            0x00000003
#define TOP_REGFILE_XRSE_DPU_DFX_REG0                          0x1104
#define TOP_REGFILE_XRSE_DPU_DFX_REG1                          0x1108
#define TOP_REGFILE_XRSE_DPU_DFX_REG2                          0x110c
#define TOP_REGFILE_XRSE_DPU_DFX_REG3                          0x1110
#define TOP_REGFILE_XRSE_DPU_DFX_REG4                          0x1114
#define TOP_REGFILE_XRSE_DPU_DFX_REG5                          0x1118
#define TOP_REGFILE_XRSE_DPU_DFX_REG6                          0x111c
#define TOP_REGFILE_XRSE_DPU_DFX_REG7                          0x1120
#define TOP_REGFILE_XRSE_DPU_DFX_REG8                          0x1124
#define TOP_REGFILE_XRSE_DPU_DFX_REG9                          0x1128
#define TOP_REGFILE_XRSE_DPU_DFX_REG10                         0x112c
#define TOP_REGFILE_XRSE_DPU_DFX_REG11                         0x1130
#define TOP_REGFILE_XRSE_DPU_DFX_REG12                         0x1134
#define TOP_REGFILE_XRSE_DPU_DFX_REG13                         0x1138
#define TOP_REGFILE_XRSE_DPU_DFX_REG14                         0x113c
#define TOP_REGFILE_XRSE_DPU_DFX_REG15                         0x1140
#define TOP_REGFILE_XRSE_DPU_DFX_REG16                         0x1144
#define TOP_REGFILE_XRSE_DPU_DFX_REG17                         0x1148
#define TOP_REGFILE_XRSE_DPU_DFX_REG18                         0x114c
#define TOP_REGFILE_XRSE_DPU_DFX_REG19                         0x1150
#define TOP_REGFILE_XRSE_DPU_DFX_REG20                         0x1154
#define TOP_REGFILE_XRSE_DPU_DFX_REG21                         0x1158
#define TOP_REGFILE_XRSE_DPU_DFX_REG22                         0x115c
#define TOP_REGFILE_XRSE_DPU_DFX_REG23                         0x1160
#define TOP_REGFILE_XRSE_DPU_DFX_REG24                         0x1164
#define TOP_REGFILE_XRSE_DPU_DFX_REG25                         0x1168
#define TOP_REGFILE_XRSE_DPU_DFX_REG26                         0x116c
#define TOP_REGFILE_XRSE_DPU_DFX_REG27                         0x1170
#define TOP_REGFILE_XRSE_DPU_DFX_REG28                         0x1174
#define TOP_REGFILE_XRSE_DPU_DFX_REG29                         0x1178
#define TOP_REGFILE_XRSE_DPU_DFX_REG30                         0x117c
#define TOP_REGFILE_XRSE_DPU_DFX_REG31                         0x1180
#define TOP_REGFILE_XRSE_IFU_PIPELINE_STATE                    0x1184
#define TOP_REGFILE_XRSE_IFU_PIPELINE_STATE_IFU_PIPELINE_STATE_SHIFT             0
#define TOP_REGFILE_XRSE_IFU_PIPELINE_STATE_IFU_PIPELINE_STATE_MASK              0x00000fff
#define TOP_REGFILE_XRSE_IFU_DATA_SOURCE                       0x1188
#define TOP_REGFILE_XRSE_IFU_DATA_SOURCE_IFU_DATA_SOURCE_SHIFT                   0
#define TOP_REGFILE_XRSE_IFU_DATA_SOURCE_IFU_DATA_SOURCE_MASK                    0x00000007
#define TOP_REGFILE_XRSE_IFU_VA_IF0_L                          0x118c
#define TOP_REGFILE_XRSE_IFU_VA_IF0_H                          0x1190
#define TOP_REGFILE_XRSE_IFU_VA_IF1_L                          0x1194
#define TOP_REGFILE_XRSE_IFU_VA_IF1_H                          0x1198
#define TOP_REGFILE_XRSE_IFU_VA_IF2_L                          0x119c
#define TOP_REGFILE_XRSE_IFU_VA_IF2_H                          0x11a0
#define TOP_REGFILE_XRSE_LSM_DFX_REG0_LSU                      0x11a4
#define TOP_REGFILE_XRSE_LSM_DFX_REG0_LSU_LSM_DFX_REG0_LSU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG0_LSU_LSM_DFX_REG0_LSU_MASK                  0x7fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG1_LSU                      0x11a8
#define TOP_REGFILE_XRSE_LSM_DFX_REG1_LSU_LSM_DFX_REG1_LSU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG1_LSU_LSM_DFX_REG1_LSU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG2_LSU                      0x11ac
#define TOP_REGFILE_XRSE_LSM_DFX_REG2_LSU_LSM_DFX_REG2_LSU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG2_LSU_LSM_DFX_REG2_LSU_MASK                  0x7fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG3_STU                      0x11b0
#define TOP_REGFILE_XRSE_LSM_DFX_REG3_STU_LSM_DFX_REG3_STU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG3_STU_LSM_DFX_REG3_STU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG4_STU                      0x11b4
#define TOP_REGFILE_XRSE_LSM_DFX_REG4_STU_LSM_DFX_REG4_STU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG4_STU_LSM_DFX_REG4_STU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG5_STU                      0x11b8
#define TOP_REGFILE_XRSE_LSM_DFX_REG5_STU_LSM_DFX_REG5_STU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG5_STU_LSM_DFX_REG5_STU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG6_STU                      0x11bc
#define TOP_REGFILE_XRSE_LSM_DFX_REG7_DCU                      0x11c0
#define TOP_REGFILE_XRSE_LSM_DFX_REG7_DCU_LSM_DFX_REG7_DCU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG7_DCU_LSM_DFX_REG7_DCU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG8_DCU                      0x11c4
#define TOP_REGFILE_XRSE_LSM_DFX_REG8_DCU_LSM_DFX_REG8_DCU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG8_DCU_LSM_DFX_REG8_DCU_MASK                  0x1fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG9_DCU                      0x11c8
#define TOP_REGFILE_XRSE_LSM_DFX_REG9_DCU_LSM_DFX_REG9_DCU_SHIFT                 0
#define TOP_REGFILE_XRSE_LSM_DFX_REG9_DCU_LSM_DFX_REG9_DCU_MASK                  0x3fffffff
#define TOP_REGFILE_XRSE_LSM_DFX_REG10_DCU                     0x11cc
#define TOP_REGFILE_XRSE_LSM_DFX_REG10_DCU_LSM_DFX_REG10_DCU_SHIFT               0
#define TOP_REGFILE_XRSE_LSM_DFX_REG10_DCU_LSM_DFX_REG10_DCU_MASK                0x007fffff
#define TOP_REGFILE_XRSE_MPU_DFX_GRP0                          0x11d0
#define TOP_REGFILE_XRSE_MPU_DFX_GRP0_MPU_DFX_GRP0_SHIFT                         0
#define TOP_REGFILE_XRSE_MPU_DFX_GRP0_MPU_DFX_GRP0_MASK                          0x0000ffff
#define TOP_REGFILE_XRSE_MPU_DFX_GRP1                          0x11d4
#define TOP_REGFILE_XRSE_MPU_DFX_GRP2                          0x11d8
#define TOP_REGFILE_XRSE_MPU_DFX_GRP3                          0x11dc
#define TOP_REGFILE_XRSE_MPU_DFX_GRP4                          0x11e0
#define TOP_REGFILE_XRSE_MPU_DFX_GRP4_MPU_DFX_GRP4_SHIFT                         28
#define TOP_REGFILE_XRSE_MPU_DFX_GRP4_MPU_DFX_GRP4_MASK                          0x30000000
#define TOP_REGFILE_XRSE_COUNT_EN                              0x2000
#define TOP_REGFILE_XRSE_COUNT_EN_COUNT_EN_SHIFT                                 0
#define TOP_REGFILE_XRSE_COUNT_EN_COUNT_EN_MASK                                  0x00000001
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT0                       0x2004
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT1                       0x2008
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT2                       0x200c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT3                       0x2010
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT4                       0x2014
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT5                       0x2018
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT6                       0x201c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT7                       0x2020
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT8                       0x2024
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT9                       0x2028
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT10                      0x202c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT11                      0x2030
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT12                      0x2034
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT13                      0x2038
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT14                      0x203c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT15                      0x2040
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT16                      0x2044
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT17                      0x2048
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT18                      0x204c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT19                      0x2050
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT20                      0x2054
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT21                      0x2058
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT22                      0x205c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT23                      0x2060
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT24                      0x2064
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT25                      0x2068
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT26                      0x206c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT27                      0x2070
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT28                      0x2074
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT29                      0x2078
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT30                      0x207c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT31                      0x2080
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT32                      0x2084
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT33                      0x2088
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT34                      0x208c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT35                      0x2090
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT36                      0x2094
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT37                      0x2098
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT38                      0x209c
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT39                      0x20a0
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT40                      0x20a4
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT41                      0x20a8
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT42                      0x20ac
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT43                      0x20b0
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT44                      0x20b4
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT45                      0x20b8
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT46                      0x20bc
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT47                      0x20c0
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT48                      0x20c4
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT49                      0x20c8
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT50                      0x20cc
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT51                      0x20d0
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT52                      0x20d4
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT53                      0x20d8
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT54                      0x20dc
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT55                      0x20e0
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT56                      0x20e4
#define TOP_REGFILE_XRSE_FPGA_MON_EVENT57                      0x20e8

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 :  4;
        unsigned int rov_0      : 25;
        unsigned int rov_1      :  3;
    } reg;
} top_regfile_xrse_e100_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgitcmen0 :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} top_regfile_xrse_cfgitcmen0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgitcmbaseaddr0 : 26;
        unsigned int reserved_0       :  6;
    } reg;
} top_regfile_xrse_cfgitcmbaseaddr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgdtcmbaseaddr0 : 26;
        unsigned int reserved_0       :  6;
    } reg;
} top_regfile_xrse_cfgdtcmbaseaddr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcastatomicm :  1;
        unsigned int cfgmmpoison      :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} top_regfile_xrse_cfgmm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgend     :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} top_regfile_xrse_cfgend_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgllppimp :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} top_regfile_xrse_cfgllppimp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgllppbaseaddr : 13;
        unsigned int reserved_0      : 19;
    } reg;
} top_regfile_xrse_cfgllppbaseaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgacelstcmbaseaddr : 16;
        unsigned int reserved_0          : 16;
    } reg;
} top_regfile_xrse_cfgacelstcmbaseaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgl2evaimp :  1;
        unsigned int reserved_0  : 15;
        unsigned int _bm_        : 16;
    } reg;
} top_regfile_xrse_cfgl2evaimp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfgmpidraff2 :  8;
        unsigned int cfgmpidraff3 :  8;
        unsigned int reserved_0   : 16;
    } reg;
} top_regfile_xrse_cfgmpidraff_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cicdisable :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} top_regfile_xrse_cicdisable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpuhalt0   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_cpuhalt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_cpu_qdeny    :  1;
        unsigned int clk_cpu_qacceptn :  1;
        unsigned int clk_cpu_qreqn    :  1;
        unsigned int clk_cpu_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} top_regfile_xrse_clk_cpu_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_cpu_qdeny    :  1;
        unsigned int clk_dbg_cpu_qacceptn :  1;
        unsigned int clk_dbg_cpu_qreqn    :  1;
        unsigned int clk_dbg_cpu_qactive  :  1;
        unsigned int reserved_0           : 28;
    } reg;
} top_regfile_xrse_clk_dbg_cpu_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_atb_qdeny    :  1;
        unsigned int clk_atb_qacceptn :  1;
        unsigned int clk_atb_qreqn    :  1;
        unsigned int clk_atb_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} top_regfile_xrse_clk_atb_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_dbg_qdeny    :  1;
        unsigned int clk_dbg_qacceptn :  1;
        unsigned int clk_dbg_qreqn    :  1;
        unsigned int clk_dbg_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} top_regfile_xrse_clk_dbg_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clk_cic_qdeny    :  1;
        unsigned int clk_cic_qacceptn :  1;
        unsigned int clk_cic_qreqn    :  1;
        unsigned int clk_cic_qactive  :  1;
        unsigned int reserved_0       : 28;
    } reg;
} top_regfile_xrse_clk_cic_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwrqdeny    :  1;
        unsigned int pwrqacceptn :  1;
        unsigned int pwrqreqn    :  1;
        unsigned int pwrqactive  :  1;
        unsigned int reserved_0  : 28;
    } reg;
} top_regfile_xrse_pwr_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int coreinstrrun :  1;
        unsigned int coreinstrret :  1;
        unsigned int reserved_0   : 30;
    } reg;
} top_regfile_xrse_coreinstr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core0ppuhwstat : 11;
        unsigned int reserved_0     : 21;
    } reg;
} top_regfile_xrse_core0ppuhwstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clusterppuhwstat : 19;
        unsigned int reserved_0       : 13;
    } reg;
} top_regfile_xrse_clusterppuhwstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbgack     :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_dbgack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wfi        :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_wfi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wfe        :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_wfe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_or :  1;
        unsigned int reserved_0  : 31;
    } reg;
} top_regfile_xrse_rom_lock_or_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int init_itcm_addr : 32;
    } reg;
} top_regfile_xrse_init_itcm_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_rom_lock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_delay : 32;
    } reg;
} top_regfile_xrse_rom_lock_delay_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_addr_0 : 32;
    } reg;
} top_regfile_xrse_rom_lock_err_addr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_addr_1 : 32;
    } reg;
} top_regfile_xrse_rom_lock_err_addr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_raw :  1;
        unsigned int reserved_0       : 31;
    } reg;
} top_regfile_xrse_rom_lock_err_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_clr :  1;
        unsigned int reserved_0       : 31;
    } reg;
} top_regfile_xrse_rom_lock_err_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_mask :  1;
        unsigned int reserved_0        : 31;
    } reg;
} top_regfile_xrse_rom_lock_err_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rom_lock_err_stat :  1;
        unsigned int reserved_0        : 31;
    } reg;
} top_regfile_xrse_rom_lock_err_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_init_en   :  1;
        unsigned int ram_init_sel  :  1;
        unsigned int ram_init_done :  1;
        unsigned int reserved_0    : 13;
        unsigned int _bm_          : 16;
    } reg;
} top_regfile_xrse_ram_init_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_l2db_surplus_watermask :  4;
        unsigned int cfg_l2db_so_watermask      :  4;
        unsigned int cfg_l2db_mt_watermask      :  4;
        unsigned int reserved_0                 :  4;
        unsigned int _bm_                       : 16;
    } reg;
} top_regfile_xrse_cfg_l2db_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int e100_rmw_ras_bypass :  1;
        unsigned int reserved_0          : 31;
    } reg;
} top_regfile_xrse_e100_rmw_ras_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fpga_test  : 32;
    } reg;
} top_regfile_xrse_fpga_test_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_reserve_i_h : 32;
    } reg;
} top_regfile_xrse_cluster_reserve_i_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_reserve_i_l : 32;
    } reg;
} top_regfile_xrse_cluster_reserve_i_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_reserve_o_h : 32;
    } reg;
} top_regfile_xrse_cluster_reserve_o_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_reserve_o_l : 32;
    } reg;
} top_regfile_xrse_cluster_reserve_o_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_idle_ctl_sts : 11;
        unsigned int reserved_0        : 21;
    } reg;
} top_regfile_xrse_core_idle_ctl_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_cpmidle_sts : 20;
        unsigned int reserved_0          : 12;
    } reg;
} top_regfile_xrse_cluster_cpmidle_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_cpmidle_sts : 10;
        unsigned int reserved_0       : 22;
    } reg;
} top_regfile_xrse_core_cpmidle_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_dev_pchn_sts : 18;
        unsigned int reserved_0        : 14;
    } reg;
} top_regfile_xrse_core_dev_pchn_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_dev_pchn_sts : 27;
        unsigned int reserved_0           :  5;
    } reg;
} top_regfile_xrse_cluster_dev_pchn_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int core_pcsm_pchn_sts :  6;
        unsigned int reserved_0         : 26;
    } reg;
} top_regfile_xrse_core_pcsm_pchn_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cluster_pcsm_pchn_sts :  8;
        unsigned int reserved_0            : 24;
    } reg;
} top_regfile_xrse_cluster_pcsm_pchn_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus0 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus1 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus2 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus3 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus4 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l2_dfx_bus5 : 32;
    } reg;
} top_regfile_xrse_l2_dfx_bus5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_sel :  2;
        unsigned int reserved_0  : 30;
    } reg;
} top_regfile_xrse_dpu_dfx_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg0 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg1 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg2 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg3 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg4 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg5 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg6 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg7 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg8 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg9 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg10 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg11 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg12 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg13 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg14 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg15 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg16 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg17 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg18 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg19 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg20 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg21 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg22 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg23 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg24 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg25 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg26 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg27 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg28 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg29 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg30 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dfx_reg31 : 32;
    } reg;
} top_regfile_xrse_dpu_dfx_reg31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ifu_pipeline_state : 12;
        unsigned int reserved_0         : 20;
    } reg;
} top_regfile_xrse_ifu_pipeline_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ifu_data_source :  3;
        unsigned int reserved_0      : 29;
    } reg;
} top_regfile_xrse_ifu_data_source_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if0_l   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if0_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if0_h   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if0_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if1_l   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if1_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if1_h   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if1_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if2_l   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if2_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int va_if2_h   : 32;
    } reg;
} top_regfile_xrse_ifu_va_if2_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg0_lsu : 31;
        unsigned int reserved_0       :  1;
    } reg;
} top_regfile_xrse_lsm_dfx_reg0_lsu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg1_lsu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg1_lsu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg2_lsu : 31;
        unsigned int reserved_0       :  1;
    } reg;
} top_regfile_xrse_lsm_dfx_reg2_lsu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg3_stu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg3_stu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg4_stu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg4_stu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg5_stu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg5_stu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg6_stu : 32;
    } reg;
} top_regfile_xrse_lsm_dfx_reg6_stu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg7_dcu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg7_dcu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg8_dcu : 29;
        unsigned int reserved_0       :  3;
    } reg;
} top_regfile_xrse_lsm_dfx_reg8_dcu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg9_dcu : 30;
        unsigned int reserved_0       :  2;
    } reg;
} top_regfile_xrse_lsm_dfx_reg9_dcu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lsm_dfx_reg10_dcu : 23;
        unsigned int reserved_0        :  9;
    } reg;
} top_regfile_xrse_lsm_dfx_reg10_dcu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mpu_dfx_grp0 : 16;
        unsigned int reserved_0   : 16;
    } reg;
} top_regfile_xrse_mpu_dfx_grp0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mpu_dfx_grp1 : 32;
    } reg;
} top_regfile_xrse_mpu_dfx_grp1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mpu_dfx_grp2 : 32;
    } reg;
} top_regfile_xrse_mpu_dfx_grp2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mpu_dfx_grp3 : 32;
    } reg;
} top_regfile_xrse_mpu_dfx_grp3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0   : 28;
        unsigned int mpu_dfx_grp4 :  2;
        unsigned int reserved_1   :  2;
    } reg;
} top_regfile_xrse_mpu_dfx_grp4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int count_en   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} top_regfile_xrse_count_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_l1d_cache_refill_rd_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_l1d_cache_refill_rd_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_l1d_cache_refill_wr_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_l1d_cache_refill_wr_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_l1d_cache_rd_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_l1d_cache_rd_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_l1d_cache_wr_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_l1d_cache_wr_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1d_tlb_refill_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int l1d_tlb_refill_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld_align_lat_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ld_align_lat_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_cycle_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_cycle_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_inst_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_inst_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_f_lat_bd_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_f_lat_bd_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_pred_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_pred_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_mispred_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_mispred_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if3_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if3_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if3_lat_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if3_lat_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if4_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if4_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if4_lat_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_if4_lat_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_dpu_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_dpu_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_dpu_lat_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_force_dpu_lat_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_i0_jump_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_i0_jump_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_i0_jump_lat_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_i0_jump_lat_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_miss_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_miss_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_hit_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_hit_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_biu_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_biu_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_biu_lat_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_l1i_biu_lat_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_align_lat_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_align_lat_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_stb_full_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mm_stb_full_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_stb_full_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llram_stb_full_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llpp_stb_full_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int llpp_stb_full_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tcms_stb_full_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tcms_stb_full_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int barrier_stb_full_event_num_l : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int barrier_stb_full_event_num_h : 32;
    } reg;
} top_regfile_xrse_fpga_mon_event57_t;

#endif
