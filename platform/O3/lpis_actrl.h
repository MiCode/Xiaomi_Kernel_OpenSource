/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for lpis_actrl
 *
 */
#ifndef __LPIS_ACTRL_REGIF_H__
#define __LPIS_ACTRL_REGIF_H__

#define LPIS_ACTRL_VERSION                                        0x0000
#define LPIS_ACTRL_PRIVATE_KEY_CAM_SW                             0x0004
#define LPIS_ACTRL_PRIVATE_KEY_CAM_SW_PRIVATE_KEY_CAM_SW_SHIFT                                            0
#define LPIS_ACTRL_PRIVATE_KEY_CAM_SW_PRIVATE_KEY_CAM_SW_MASK                                             0x000000ff
#define LPIS_ACTRL_PRIVATE_KEY_MIC_SW                             0x0008
#define LPIS_ACTRL_PRIVATE_KEY_MIC_SW_PRIVATE_KEY_MIC_SW_SHIFT                                            0
#define LPIS_ACTRL_PRIVATE_KEY_MIC_SW_PRIVATE_KEY_MIC_SW_MASK                                             0x001fffff
#define LPIS_ACTRL_LPIS_MEM_CFG_REG_0                             0x1000
#define LPIS_ACTRL_LPIS_MEM_CFG_REG_1                             0x1004
#define LPIS_ACTRL_LPIS_MEM_CFG_REG_2                             0x1008
#define LPIS_ACTRL_LPCTRL_STATE                                   0x1010
#define LPIS_ACTRL_LPCTRL_STATE_LPCTRL_STATE_SHIFT                                                        0
#define LPIS_ACTRL_LPCTRL_STATE_LPCTRL_STATE_MASK                                                         0x0000ffff
#define LPIS_ACTRL_LPCTRL_SOFT_NMI                                0x1014
#define LPIS_ACTRL_LPCTRL_SOFT_NMI_LPCTRL_SOFT_NMI_SHIFT                                                  0
#define LPIS_ACTRL_LPCTRL_SOFT_NMI_LPCTRL_SOFT_NMI_MASK                                                   0x00000001
#define LPIS_ACTRL_SH_SOFT_NMI                                    0x1040
#define LPIS_ACTRL_SH_SOFT_NMI_SH_SOFT_NMI_SHIFT                                                          0
#define LPIS_ACTRL_SH_SOFT_NMI_SH_SOFT_NMI_MASK                                                           0x00000001
#define LPIS_ACTRL_ASP_LP_CTRL                                    0x1080
#define LPIS_ACTRL_ASP_LP_CTRL_SC_ASP_ISO_EN_SHIFT                                                        0
#define LPIS_ACTRL_ASP_LP_CTRL_SC_ASP_ISO_EN_MASK                                                         0x00000001
#define LPIS_ACTRL_ASP_LP_CTRL_SC_ASP_MTCMOS_EN_SHIFT                                                     1
#define LPIS_ACTRL_ASP_LP_CTRL_SC_ASP_MTCMOS_EN_MASK                                                      0x00000002
#define LPIS_ACTRL_ASP_LP_ACK                                     0x1084
#define LPIS_ACTRL_ASP_LP_ACK_ASP_MTCMOS_ACK_SHIFT                                                        0
#define LPIS_ACTRL_ASP_LP_ACK_ASP_MTCMOS_ACK_MASK                                                         0x00000001
#define LPIS_ACTRL_ASP_MEM_CTRL                                   0x1088
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_RET_MEM_DS_SHIFT                                                   0
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_RET_MEM_DS_MASK                                                    0x00000001
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_RET_MEM_SD_SHIFT                                                   1
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_RET_MEM_SD_MASK                                                    0x00000002
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_COM_MEM_DS_SHIFT                                                   2
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_COM_MEM_DS_MASK                                                    0x00000004
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_COM_MEM_SD_SHIFT                                                   3
#define LPIS_ACTRL_ASP_MEM_CTRL_SC_ASP_COM_MEM_SD_MASK                                                    0x00000008
#define LPIS_ACTRL_ASP_MEM_ACK                                    0x108c
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_RET_MEM_DS_ACK_SHIFT                                                   0
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_RET_MEM_DS_ACK_MASK                                                    0x00000001
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_RET_MEM_SD_ACK_SHIFT                                                   1
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_RET_MEM_SD_ACK_MASK                                                    0x00000002
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_COM_MEM_DS_ACK_SHIFT                                                   2
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_COM_MEM_DS_ACK_MASK                                                    0x00000004
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_COM_MEM_SD_ACK_SHIFT                                                   3
#define LPIS_ACTRL_ASP_MEM_ACK_ASP_COM_MEM_SD_ACK_MASK                                                    0x00000008
#define LPIS_ACTRL_ADSP_CORE0_CTRL                                0x1090
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_OCDHALTONRESET_SHIFT                                        0
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_OCDHALTONRESET_MASK                                         0x00000001
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_STATVECTORSEL_SHIFT                                         1
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_STATVECTORSEL_MASK                                          0x00000002
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_RUNSTALL_SHIFT                                              2
#define LPIS_ACTRL_ADSP_CORE0_CTRL_ADSP_CORE0_RUNSTALL_MASK                                               0x00000004
#define LPIS_ACTRL_ADSP_CORE0_RST_VEC                             0x1094
#define LPIS_ACTRL_ADSP_CORE1_CTRL                                0x1098
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_OCDHALTONRESET_SHIFT                                        0
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_OCDHALTONRESET_MASK                                         0x00000001
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_STATVECTORSEL_SHIFT                                         1
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_STATVECTORSEL_MASK                                          0x00000002
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_RUNSTALL_SHIFT                                              2
#define LPIS_ACTRL_ADSP_CORE1_CTRL_ADSP_CORE1_RUNSTALL_MASK                                               0x00000004
#define LPIS_ACTRL_ADSP_CORE1_RST_VEC                             0x109c
#define LPIS_ACTRL_ADSP_CORE_STATUS                               0x10a0
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE0_XOCDMODE_SHIFT                                             0
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE0_XOCDMODE_MASK                                              0x00000001
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE0_PWAITMODE_SHIFT                                            1
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE0_PWAITMODE_MASK                                             0x00000002
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE1_XOCDMODE_SHIFT                                             2
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE1_XOCDMODE_MASK                                              0x00000004
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE1_PWAITMODE_SHIFT                                            3
#define LPIS_ACTRL_ADSP_CORE_STATUS_ADSP_CORE1_PWAITMODE_MASK                                             0x00000008
#define LPIS_ACTRL_ASP_POWER_STATUS                               0x10a4
#define LPIS_ACTRL_ASP_POWER_STATUS_AUDSYS_POWERONOFF_FLOW_DONE_SHIFT                                     0
#define LPIS_ACTRL_ASP_POWER_STATUS_AUDSYS_POWERONOFF_FLOW_DONE_MASK                                      0x000000ff
#define LPIS_ACTRL_ASP_POWER_STATUS_AUDSYS_POWER_STATE_SHIFT                                              8
#define LPIS_ACTRL_ASP_POWER_STATUS_AUDSYS_POWER_STATE_MASK                                               0x0000ff00
#define LPIS_ACTRL_AUDSYS_DVFS_INDEX_STATE                        0x10a8
#define LPIS_ACTRL_AUDSYS_DVFS_INDEX_STATE_AUDSYS_DVFS_INDEX_STATE_SHIFT                                  0
#define LPIS_ACTRL_AUDSYS_DVFS_INDEX_STATE_AUDSYS_DVFS_INDEX_STATE_MASK                                   0x0000ffff
#define LPIS_ACTRL_AUDSYS_POWERON_TIME                            0x10ac
#define LPIS_ACTRL_ACPU2ADSP_INTERRPUT_LOCK                       0x10b0
#define LPIS_ACTRL_AUDSYS_RESERVED1                               0x10b4
#define LPIS_ACTRL_AUDSYS_RESERVED2                               0x10b8
#define LPIS_ACTRL_AUDSYS_RESERVED3                               0x10bc
#define LPIS_ACTRL_AUDSYS_RESERVED4                               0x10c0
#define LPIS_ACTRL_DDR_MEM_ISOLATION                              0x1100
#define LPIS_ACTRL_DDR_MEM_ISOLATION_SC_DDR_MEM_ISO_EN_SHIFT                                              0
#define LPIS_ACTRL_DDR_MEM_ISOLATION_SC_DDR_MEM_ISO_EN_MASK                                               0x00000001
#define LPIS_ACTRL_DDR_RET_MEM_CTRL                               0x1104
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP0_DS_SHIFT                                          0
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP0_DS_MASK                                           0x00000001
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP0_SD_SHIFT                                          1
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP0_SD_MASK                                           0x00000002
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP1_DS_SHIFT                                          2
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP1_DS_MASK                                           0x00000004
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP1_SD_SHIFT                                          3
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP1_SD_MASK                                           0x00000008
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP2_DS_SHIFT                                          4
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP2_DS_MASK                                           0x00000010
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP2_SD_SHIFT                                          5
#define LPIS_ACTRL_DDR_RET_MEM_CTRL_SC_DDR_RET_MEM_GRP2_SD_MASK                                           0x00000020
#define LPIS_ACTRL_DDR_RET_MEM_ACK                                0x1108
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHA_SHIFT                                      0
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHA_MASK                                       0x00000001
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHB_SHIFT                                      1
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHB_MASK                                       0x00000002
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHC_SHIFT                                      2
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHC_MASK                                       0x00000004
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHD_SHIFT                                      3
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_DS_ACK_CHD_MASK                                       0x00000008
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHA_SHIFT                                      4
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHA_MASK                                       0x00000010
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHB_SHIFT                                      5
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHB_MASK                                       0x00000020
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHC_SHIFT                                      6
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHC_MASK                                       0x00000040
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHD_SHIFT                                      7
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP0_SD_ACK_CHD_MASK                                       0x00000080
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHA_SHIFT                                      8
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHA_MASK                                       0x00000100
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHB_SHIFT                                      9
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHB_MASK                                       0x00000200
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHC_SHIFT                                      10
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHC_MASK                                       0x00000400
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHD_SHIFT                                      11
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_DS_ACK_CHD_MASK                                       0x00000800
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHA_SHIFT                                      12
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHA_MASK                                       0x00001000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHB_SHIFT                                      13
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHB_MASK                                       0x00002000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHC_SHIFT                                      14
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHC_MASK                                       0x00004000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHD_SHIFT                                      15
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP1_SD_ACK_CHD_MASK                                       0x00008000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHA_SHIFT                                      16
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHA_MASK                                       0x00010000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHB_SHIFT                                      17
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHB_MASK                                       0x00020000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHC_SHIFT                                      18
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHC_MASK                                       0x00040000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHD_SHIFT                                      19
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_DS_ACK_CHD_MASK                                       0x00080000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHA_SHIFT                                      20
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHA_MASK                                       0x00100000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHB_SHIFT                                      21
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHB_MASK                                       0x00200000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHC_SHIFT                                      22
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHC_MASK                                       0x00400000
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHD_SHIFT                                      23
#define LPIS_ACTRL_DDR_RET_MEM_ACK_DDR_RET_MEM_GRP2_SD_ACK_CHD_MASK                                       0x00800000
#define LPIS_ACTRL_LPIS_PROCM_CTRL                                0x1200
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_CLEAR_SHIFT                                                      0
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_CLEAR_MASK                                                       0x00000001
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_SEL_SHIFT                                                     1
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_SEL_MASK                                                      0x000000fe
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_TIMER_SEL_SHIFT                                                  8
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_TIMER_SEL_MASK                                                   0x00000300
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_EN_SHIFT                                                      10
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_EN_MASK                                                       0x00000400
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_CLK_DIV_SHIFT                                                 11
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_CLK_DIV_MASK                                                  0x00000800
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_DBG_DIV_SHIFT                                                 12
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_RO_DBG_DIV_MASK                                                  0x0003f000
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_CLK_GT_SHIFT                                                     18
#define LPIS_ACTRL_LPIS_PROCM_CTRL_PROCM_CLK_GT_MASK                                                      0x00040000
#define LPIS_ACTRL_LPIS_PROCM_DOUT                                0x1204
#define LPIS_ACTRL_LPIS_PROCM_DOUT_PROCM_DOUT_SHIFT                                                       0
#define LPIS_ACTRL_LPIS_PROCM_DOUT_PROCM_DOUT_MASK                                                        0x01ffffff
#define LPIS_ACTRL_LPIS_HPM_CTRL                                  0x1208
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_EN_SHIFT                                                          0
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_EN_MASK                                                           0x00000001
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_SEL_SHIFT                                                         1
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_SEL_MASK                                                          0x0000001e
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_CLK_DIV_SHIFT                                                     5
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_RO_CLK_DIV_MASK                                                      0x000000e0
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_AGING_EN_SHIFT                                                       8
#define LPIS_ACTRL_LPIS_HPM_CTRL_HPM_AGING_EN_MASK                                                        0x00000100
#define LPIS_ACTRL_LPIS_HPM_DATA                                  0x120c
#define LPIS_ACTRL_LPIS_HPM_DATA_HPM_HPM_DATA_SHIFT                                                       0
#define LPIS_ACTRL_LPIS_HPM_DATA_HPM_HPM_DATA_MASK                                                        0x0000ffff
#define LPIS_ACTRL_LPIS_HPM_DATA_HPM_HPM_DATA_VLD_SHIFT                                                   16
#define LPIS_ACTRL_LPIS_HPM_DATA_HPM_HPM_DATA_VLD_MASK                                                    0x00010000
#define LPIS_ACTRL_LPIS_IPC_GT_BYPASS                             0x1210
#define LPIS_ACTRL_LPIS_IPC_GT_BYPASS_IPC_S_GT_BYPASS_SHIFT                                               0
#define LPIS_ACTRL_LPIS_IPC_GT_BYPASS_IPC_S_GT_BYPASS_MASK                                                0x00000001
#define LPIS_ACTRL_LPIS_IPC_GT_BYPASS_IPC_NS_GT_BYPASS_SHIFT                                              1
#define LPIS_ACTRL_LPIS_IPC_GT_BYPASS_IPC_NS_GT_BYPASS_MASK                                               0x00000002
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG                        0x1220
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_MST_AUTOGATE_BYP_SHIFT                           0
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_MST_AUTOGATE_BYP_MASK                            0x00000001
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_SLV_OST_ZERO_FORCE_SHIFT                         2
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_SLV_OST_ZERO_FORCE_MASK                          0x00000004
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_SLV_AUTOGATE_BYP_SHIFT                           3
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_CFG_LPIS2SYS0_NDB_SLV_AUTOGATE_BYP_MASK                            0x00000008
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST                         0x1224
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_MST_BUSY_SHIFT                                    1
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_MST_BUSY_MASK                                     0x00000002
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_SLV_BUSY_SHIFT                                    2
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_SLV_BUSY_MASK                                     0x00000004
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_MST_DFX_SHIFT                                     3
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_MST_DFX_MASK                                      0x000000f8
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_SLV_DFX_SHIFT                                     8
#define LPIS_ACTRL_LPIS2SYS0_NDB_ASYNC_ST_LPIS2SYS0_NDB_SLV_DFX_MASK                                      0x00001f00
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG                      0x1228
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_MST_AUTOGATE_BYP_SHIFT                       0
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_MST_AUTOGATE_BYP_MASK                        0x00000001
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_SLV_OST_ZERO_FORCE_SHIFT                     2
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_SLV_OST_ZERO_FORCE_MASK                      0x00000004
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_SLV_AUTOGATE_BYP_SHIFT                       3
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_CFG_LPISRT2SYS0_NDB_SLV_AUTOGATE_BYP_MASK                        0x00000008
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST                       0x122c
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_MST_BUSY_SHIFT                                1
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_MST_BUSY_MASK                                 0x00000002
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_SLV_BUSY_SHIFT                                2
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_SLV_BUSY_MASK                                 0x00000004
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_MST_DFX_SHIFT                                 3
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_MST_DFX_MASK                                  0x000000f8
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_SLV_DFX_SHIFT                                 8
#define LPIS_ACTRL_LPISRT2SYS0_NDB_ASYNC_ST_LPISRT2SYS0_NDB_SLV_DFX_MASK                                  0x00001f00
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_L                      0x1230
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_L_INTR_IPC_NS_WAKEUP_MASK_L_SHIFT                              0
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_L_INTR_IPC_NS_WAKEUP_MASK_L_MASK                               0x0000ffff
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_H                      0x1234
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_H_INTR_IPC_NS_WAKEUP_MASK_H_SHIFT                              0
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_H_INTR_IPC_NS_WAKEUP_MASK_H_MASK                               0x0000ffff
#define LPIS_ACTRL_INTR_IPC_NS_WAKEUP_MASK_ST                     0x1238
#define LPIS_ACTRL_I2C28_DEBUG                                    0x1300
#define LPIS_ACTRL_I2C28_DEBUG_I2C28_DEBUG_SHIFT                                                          0
#define LPIS_ACTRL_I2C28_DEBUG_I2C28_DEBUG_MASK                                                           0x003fffff
#define LPIS_ACTRL_I2C29_DEBUG                                    0x1304
#define LPIS_ACTRL_I2C29_DEBUG_I2C29_DEBUG_SHIFT                                                          0
#define LPIS_ACTRL_I2C29_DEBUG_I2C29_DEBUG_MASK                                                           0x003fffff
#define LPIS_ACTRL_UART12_DEBUG                                   0x1310
#define LPIS_ACTRL_LPIS_NOC_PDOM_REQ                              0x1400
#define LPIS_ACTRL_LPIS_NOC_PDOM_REQ_LPIS_NOC_SH_IDLEREQ_SHIFT                                            0
#define LPIS_ACTRL_LPIS_NOC_PDOM_REQ_LPIS_NOC_SH_IDLEREQ_MASK                                             0x00000001
#define LPIS_ACTRL_LPIS_NOC_PDOM_REQ_LPIS_NOC_AUDIO_IDLEREQ_SHIFT                                         1
#define LPIS_ACTRL_LPIS_NOC_PDOM_REQ_LPIS_NOC_AUDIO_IDLEREQ_MASK                                          0x00000002
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK                              0x1404
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_SH_IDLEACK_SHIFT                                            0
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_SH_IDLEACK_MASK                                             0x00000001
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_SH_IDLE_SHIFT                                               1
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_SH_IDLE_MASK                                                0x00000002
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_AUDIO_IDLEACK_SHIFT                                         2
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_AUDIO_IDLEACK_MASK                                          0x00000004
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_AUDIO_IDLE_SHIFT                                            3
#define LPIS_ACTRL_LPIS_NOC_PDOM_ACK_LPIS_NOC_AUDIO_IDLE_MASK                                             0x00000008
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_REQ                            0x1408
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_REQ_SYSCFG_NOC_XCTRLDDR_IDLEREQ_SHIFT                                  0
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_REQ_SYSCFG_NOC_XCTRLDDR_IDLEREQ_MASK                                   0x00000001
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_REQ_SYSCFG_NOC_GPU_IDLEREQ_SHIFT                                       1
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_REQ_SYSCFG_NOC_GPU_IDLEREQ_MASK                                        0x00000002
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK                            0x140c
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_XCTRLDDR_IDLEACK_SHIFT                                  0
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_XCTRLDDR_IDLEACK_MASK                                   0x00000001
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_XCTRLDDR_IDLE_SHIFT                                     1
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_XCTRLDDR_IDLE_MASK                                      0x00000002
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_GPU_IDLEACK_SHIFT                                       2
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_GPU_IDLEACK_MASK                                        0x00000004
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_GPU_IDLE_SHIFT                                          3
#define LPIS_ACTRL_SYSCFG_NOC_PDOM_ACK_SYSCFG_NOC_GPU_IDLE_MASK                                           0x00000008
#define LPIS_ACTRL_SYS0_NOC_PDOM_REQ                              0x1410
#define LPIS_ACTRL_SYS0_NOC_PDOM_REQ_SYS0_NOC_HSS1_IDLEREQ_SHIFT                                          0
#define LPIS_ACTRL_SYS0_NOC_PDOM_REQ_SYS0_NOC_HSS1_IDLEREQ_MASK                                           0x00000001
#define LPIS_ACTRL_SYS0_NOC_PDOM_REQ_SYS0_NOC_XRSE_PREMERGE_IDLEREQ_SHIFT                                 1
#define LPIS_ACTRL_SYS0_NOC_PDOM_REQ_SYS0_NOC_XRSE_PREMERGE_IDLEREQ_MASK                                  0x00000002
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK                              0x1414
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_HSS1_IDLEACK_SHIFT                                          0
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_HSS1_IDLEACK_MASK                                           0x00000001
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_HSS1_IDLE_SHIFT                                             1
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_HSS1_IDLE_MASK                                              0x00000002
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_XRSE_IDLEACK_SHIFT                                          2
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_XRSE_IDLEACK_MASK                                           0x00000004
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_XRSE_IDLE_SHIFT                                             3
#define LPIS_ACTRL_SYS0_NOC_PDOM_ACK_SYS0_NOC_XRSE_IDLE_MASK                                              0x00000008
#define LPIS_ACTRL_SYS1_NOC_PDOM_REQ                              0x1418
#define LPIS_ACTRL_SYS1_NOC_PDOM_REQ_SYS1_NOC_HSS2_IDLEREQ_SHIFT                                          0
#define LPIS_ACTRL_SYS1_NOC_PDOM_REQ_SYS1_NOC_HSS2_IDLEREQ_MASK                                           0x00000001
#define LPIS_ACTRL_SYS1_NOC_PDOM_REQ_SYS1_NOC_SATELLITE_IDLEREQ_SHIFT                                     1
#define LPIS_ACTRL_SYS1_NOC_PDOM_REQ_SYS1_NOC_SATELLITE_IDLEREQ_MASK                                      0x00000002
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK                              0x141c
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_HSS2_IDLEACK_SHIFT                                          0
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_HSS2_IDLEACK_MASK                                           0x00000001
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_HSS2_IDLE_SHIFT                                             1
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_HSS2_IDLE_MASK                                              0x00000002
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_SATELLITE_IDLEACK_SHIFT                                     2
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_SATELLITE_IDLEACK_MASK                                      0x00000004
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_SATELLITE_IDLE_SHIFT                                        3
#define LPIS_ACTRL_SYS1_NOC_PDOM_ACK_SYS1_NOC_SATELLITE_IDLE_MASK                                         0x00000008
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ                           0x1420
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_DEBUGPERI_IDLEREQ_SHIFT                               0
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_DEBUGPERI_IDLEREQ_MASK                                0x00000001
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_CSI_IDLEREQ_SHIFT                                     1
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_CSI_IDLEREQ_MASK                                      0x00000002
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_XCTRLDDR_IDLEREQ_SHIFT                                2
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_XCTRLDDR_IDLEREQ_MASK                                 0x00000004
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_SYSCUB_IDLEREQ_SHIFT                                  3
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_REQ_SYSDATA_NOC_SYSCUB_IDLEREQ_MASK                                   0x00000008
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK                           0x1424
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_DEBUGPERI_IDLEACK_SHIFT                               0
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_DEBUGPERI_IDLEACK_MASK                                0x00000001
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_DEBUGPERI_IDLE_SHIFT                                  1
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_DEBUGPERI_IDLE_MASK                                   0x00000002
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_CSI_IDLEACK_SHIFT                                     2
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_CSI_IDLEACK_MASK                                      0x00000004
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_CSI_IDLE_SHIFT                                        3
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_CSI_IDLE_MASK                                         0x00000008
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_XCTRLDDR_IDLEACK_SHIFT                                4
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_XCTRLDDR_IDLEACK_MASK                                 0x00000010
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_XCTRLDDR_IDLE_SHIFT                                   5
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_XCTRLDDR_IDLE_MASK                                    0x00000020
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_SYSCUB_IDLEACK_SHIFT                                  6
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_SYSCUB_IDLEACK_MASK                                   0x00000040
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_SYSCUB_IDLE_SHIFT                                     7
#define LPIS_ACTRL_SYSDATA_NOC_PDOM_ACK_SYSDATA_NOC_SYSCUB_IDLE_MASK                                      0x00000080
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_REQ                         0x1428
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_REQ_BROADCAST_NOC_DDRCFG_IDLEREQ_SHIFT                              0
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_REQ_BROADCAST_NOC_DDRCFG_IDLEREQ_MASK                               0x00000001
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_REQ_BROADCAST_NOC_XCTRLDDR_IDLEREQ_SHIFT                            1
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_REQ_BROADCAST_NOC_XCTRLDDR_IDLEREQ_MASK                             0x00000002
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK                         0x142c
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_DDRCFG_IDLEACK_SHIFT                              0
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_DDRCFG_IDLEACK_MASK                               0x00000001
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_DDRCFG_IDLE_SHIFT                                 1
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_DDRCFG_IDLE_MASK                                  0x00000002
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_XCTRLDDR_IDLEACK_SHIFT                            2
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_XCTRLDDR_IDLEACK_MASK                             0x00000004
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_XCTRLDDR_IDLE_SHIFT                               3
#define LPIS_ACTRL_BROADCAST_NOC_PDOM_ACK_BROADCAST_NOC_XCTRLDDR_IDLE_MASK                                0x00000008
#define LPIS_ACTRL_DMA_NOC_PDOM_REQ                               0x1430
#define LPIS_ACTRL_DMA_NOC_PDOM_REQ_DMA_NOC_DMASYS_IDLEREQ_SHIFT                                          0
#define LPIS_ACTRL_DMA_NOC_PDOM_REQ_DMA_NOC_DMASYS_IDLEREQ_MASK                                           0x00000001
#define LPIS_ACTRL_DMA_NOC_PDOM_REQ_DMA_NOC_XRDC_IDLEREQ_SHIFT                                            1
#define LPIS_ACTRL_DMA_NOC_PDOM_REQ_DMA_NOC_XRDC_IDLEREQ_MASK                                             0x00000002
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK                               0x1434
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_DMASYS_IDLEACK_SHIFT                                          0
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_DMASYS_IDLEACK_MASK                                           0x00000001
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_DMASYS_IDLE_SHIFT                                             1
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_DMASYS_IDLE_MASK                                              0x00000002
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_XRDC_IDLEACK_SHIFT                                            2
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_XRDC_IDLEACK_MASK                                             0x00000004
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_XRDC_IDLE_SHIFT                                               3
#define LPIS_ACTRL_DMA_NOC_PDOM_ACK_DMA_NOC_XRDC_IDLE_MASK                                                0x00000008
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ                              0x1438
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_ESM_IDLEREQ_SHIFT                                      0
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_ESM_IDLEREQ_MASK                                       0x00000001
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_UFS_IDLEREQ_SHIFT                                      1
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_UFS_IDLEREQ_MASK                                       0x00000002
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_USB_IDLEREQ_SHIFT                                      2
#define LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_USB_IDLEREQ_MASK                                       0x00000004
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE                             0x143c
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_ESM_IDLEACK_SHIFT                                     0
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_ESM_IDLEACK_MASK                                      0x00000001
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_ESM_IDLE_SHIFT                                        1
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_ESM_IDLE_MASK                                         0x00000002
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLEACK_SHIFT                                     2
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLEACK_MASK                                      0x00000004
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLE_SHIFT                                        3
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLE_MASK                                         0x00000008
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLEACK_SHIFT                                     4
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLEACK_MASK                                      0x00000010
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLE_SHIFT                                        5
#define LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLE_MASK                                         0x00000020
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ                              0x1440
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE0_IDLEREQ_SHIFT                                    0
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE0_IDLEREQ_MASK                                     0x00000001
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE1_IDLEREQ_SHIFT                                    1
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE1_IDLEREQ_MASK                                     0x00000002
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE2_IDLEREQ_SHIFT                                    2
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE2_IDLEREQ_MASK                                     0x00000004
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE3_IDLEREQ_SHIFT                                    3
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE3_IDLEREQ_MASK                                     0x00000008
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_SDIO_IDLEREQ_SHIFT                                     4
#define LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_SDIO_IDLEREQ_MASK                                      0x00000010
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE                             0x1444
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE0_IDLEACK_SHIFT                                   0
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE0_IDLEACK_MASK                                    0x00000001
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE0_IDLE_SHIFT                                      1
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE0_IDLE_MASK                                       0x00000002
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE1_IDLEACK_SHIFT                                   2
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE1_IDLEACK_MASK                                    0x00000004
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE1_IDLE_SHIFT                                      3
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE1_IDLE_MASK                                       0x00000008
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE2_IDLEACK_SHIFT                                   4
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE2_IDLEACK_MASK                                    0x00000010
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE2_IDLE_SHIFT                                      5
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE2_IDLE_MASK                                       0x00000020
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE3_IDLEACK_SHIFT                                   6
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE3_IDLEACK_MASK                                    0x00000040
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE3_IDLE_SHIFT                                      7
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE3_IDLE_MASK                                       0x00000080
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLEACK_SHIFT                                    8
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLEACK_MASK                                     0x00000100
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLE_SHIFT                                       9
#define LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLE_MASK                                        0x00000200
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_REQ                          0x1448
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE4_IDLEREQ_SHIFT                                0
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_REQ_HSS2_NOC_PDOM_PCIE4_IDLEREQ_MASK                                 0x00000001
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_REQ_HSS2_NOC_PDOM_XGMAC_IDLEREQ_SHIFT                                1
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_REQ_HSS2_NOC_PDOM_XGMAC_IDLEREQ_MASK                                 0x00000002
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE                         0x144c
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE4_IDLEACK_SHIFT                               0
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE4_IDLEACK_MASK                                0x00000001
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE4_IDLE_SHIFT                                  1
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_PCIE4_IDLE_MASK                                   0x00000002
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_XGMAC_IDLEACK_SHIFT                               2
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_XGMAC_IDLEACK_MASK                                0x00000004
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_XGMAC_IDLE_SHIFT                                  3
#define LPIS_ACTRL_HSS2_SUB_NOC_PDOM_IDLE_HSS2_NOC_PDOM_XGMAC_IDLE_MASK                                   0x00000008
#define LPIS_ACTRL_SENHUB_NOC_PDOM_REQ                            0x1450
#define LPIS_ACTRL_SENHUB_NOC_PDOM_REQ_SENHUB_NOC_PDOM_AITP_IDLEREQ_SHIFT                                 0
#define LPIS_ACTRL_SENHUB_NOC_PDOM_REQ_SENHUB_NOC_PDOM_AITP_IDLEREQ_MASK                                  0x00000001
#define LPIS_ACTRL_SENHUB_NOC_PDOM_IDLE                           0x1454
#define LPIS_ACTRL_SENHUB_NOC_PDOM_IDLE_SENHUB_NOC_PDOM_AITP_IDLEACK_SHIFT                                0
#define LPIS_ACTRL_SENHUB_NOC_PDOM_IDLE_SENHUB_NOC_PDOM_AITP_IDLEACK_MASK                                 0x00000001
#define LPIS_ACTRL_SENHUB_NOC_PDOM_IDLE_SENHUB_NOC_PDOM_AITP_IDLE_SHIFT                                   1
#define LPIS_ACTRL_SENHUB_NOC_PDOM_IDLE_SENHUB_NOC_PDOM_AITP_IDLE_MASK                                    0x00000002
#define LPIS_ACTRL_NOC_TIMEOUT_EN                                 0x1458
#define LPIS_ACTRL_NOC_TIMEOUT_EN_AUDIO_NOC_TIMEOUT_EN_SHIFT                                              0
#define LPIS_ACTRL_NOC_TIMEOUT_EN_AUDIO_NOC_TIMEOUT_EN_MASK                                               0x00000001
#define LPIS_ACTRL_NOC_TIMEOUT_EN_SENHUB_NOC_TIMEOUT_EN_SHIFT                                             1
#define LPIS_ACTRL_NOC_TIMEOUT_EN_SENHUB_NOC_TIMEOUT_EN_MASK                                              0x00000002
#define LPIS_ACTRL_NOC_TIMEOUT_EN_LPIS_NOC_TIMEOUT_EN_SHIFT                                               2
#define LPIS_ACTRL_NOC_TIMEOUT_EN_LPIS_NOC_TIMEOUT_EN_MASK                                                0x00000004
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT                        0x145c
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_DCDR_TIMEOUT_SHIFT                                          0
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_DCDR_TIMEOUT_MASK                                           0x00000001
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_CORE_TIMEOUT_SHIFT                                          1
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_CORE_TIMEOUT_MASK                                           0x00000002
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_LPISCFG_TIMEOUT_SHIFT                                       2
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_LPISCFG_TIMEOUT_MASK                                        0x00000004
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_LPISDATA_TIMEOUT_SHIFT                                      3
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_LPISDATA_TIMEOUT_MASK                                       0x00000008
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_NOC_SERVICE_TIMEOUT_SHIFT                                   4
#define LPIS_ACTRL_SENHUB_NOC_PORT_TIMEOUT_SH_NOC_SERVICE_TIMEOUT_MASK                                    0x00000010
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT                         0x1460
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_DCDR_CFG_TIMEOUT_SHIFT                                    0
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_DCDR_CFG_TIMEOUT_MASK                                     0x00000001
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_HIFI0_CFG_TIMEOUT_SHIFT                                   1
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_HIFI0_CFG_TIMEOUT_MASK                                    0x00000002
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_HIFI1_CFG_TIMEOUT_SHIFT                                   2
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_HIFI1_CFG_TIMEOUT_MASK                                    0x00000004
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_CFG_TIMEOUT_SHIFT                                    3
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_CFG_TIMEOUT_MASK                                     0x00000008
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_DATA_TIMEOUT_SHIFT                                   4
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_DATA_TIMEOUT_MASK                                    0x00000010
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_RT_TIMEOUT_SHIFT                                     5
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_LPIS_RT_TIMEOUT_MASK                                      0x00000020
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_NNE_CFG_TIMEOUT_SHIFT                                     6
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_NNE_CFG_TIMEOUT_MASK                                      0x00000040
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_NOC_SERVICE_TIMEOUT_SHIFT                                 7
#define LPIS_ACTRL_AUDIO_NOC_PORT_TIMEOUT_AUDIO_NOC_SERVICE_TIMEOUT_MASK                                  0x00000080
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT                          0x1464
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_APBWRAP_APB4_32_TGT_TIMEOUT_SHIFT                           0
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_APBWRAP_APB4_32_TGT_TIMEOUT_MASK                            0x00000001
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_AUDIO_CFG_NSP_64_TGT_TIMEOUT_SHIFT                          1
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_AUDIO_CFG_NSP_64_TGT_TIMEOUT_MASK                           0x00000002
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_BROADCAST_NSP_32_TGT_TIMEOUT_SHIFT                          2
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_BROADCAST_NSP_32_TGT_TIMEOUT_MASK                           0x00000004
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_LMSDCDR_APB4_32_TGT_TIMEOUT_SHIFT                           3
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_LMSDCDR_APB4_32_TGT_TIMEOUT_MASK                            0x00000008
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_LPCORE_CFG_AHBLITE_32_TGT_TIMEOUT_SHIFT                     4
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_LPCORE_CFG_AHBLITE_32_TGT_TIMEOUT_MASK                      0x00000010
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_MIDFW_APB4_32_TGT_TIMEOUT_SHIFT                             5
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_MIDFW_APB4_32_TGT_TIMEOUT_MASK                              0x00000020
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_SERVICE_TGT_TIMEOUT_SHIFT                               6
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_SERVICE_TGT_TIMEOUT_MASK                                0x00000040
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SENHUB_CFG_NSP_64_TGT_TIMEOUT_SHIFT                         7
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SENHUB_CFG_NSP_64_TGT_TIMEOUT_MASK                          0x00000080
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_CFG_NSP_64_TGT_TIMEOUT_SHIFT                           8
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_CFG_NSP_64_TGT_TIMEOUT_MASK                            0x00000100
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_DATA_NSP_64_TGT_TIMEOUT_SHIFT                          9
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_DATA_NSP_64_TGT_TIMEOUT_MASK                           0x00000200
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_RT_NSP_64_TGT_TIMEOUT_SHIFT                            10
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_SYS0_RT_NSP_64_TGT_TIMEOUT_MASK                             0x00000400
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE0_SHIFT                                  11
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE0_MASK                                   0x00000800
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE1_SHIFT                                  12
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE1_MASK                                   0x00001000
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE2_SHIFT                                  13
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE2_MASK                                   0x00002000
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE3_SHIFT                                  14
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE3_MASK                                   0x00004000
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE4_SHIFT                                  15
#define LPIS_ACTRL_LPIS_NOC_PORT_TIMEOUT_LPIS_NOC_TIMEOUT_RESERVE4_MASK                                   0x00008000
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS               0x1468
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_DMA_SH_NO_PENDING_TRANS_R_SHIFT                       0
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_DMA_SH_NO_PENDING_TRANS_R_MASK                        0x00000001
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_DMA_SH_NO_PENDING_TRANS_W_SHIFT                       1
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_DMA_SH_NO_PENDING_TRANS_W_MASK                        0x00000002
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_CFG_NO_PENDING_TRANS_R_SHIFT                  2
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_CFG_NO_PENDING_TRANS_R_MASK                   0x00000004
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_CFG_NO_PENDING_TRANS_W_SHIFT                  3
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_CFG_NO_PENDING_TRANS_W_MASK                   0x00000008
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_DATA_NO_PENDING_TRANS_R_SHIFT                 4
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_DATA_NO_PENDING_TRANS_R_MASK                  0x00000010
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_DATA_NO_PENDING_TRANS_W_SHIFT                 5
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_CORE_SH_DATA_NO_PENDING_TRANS_W_MASK                  0x00000020
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_LPIS_SH_CFG_NO_PENDING_TRANS_R_SHIFT                  6
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_LPIS_SH_CFG_NO_PENDING_TRANS_R_MASK                   0x00000040
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_LPIS_SH_CFG_NO_PENDING_TRANS_W_SHIFT                  7
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_LPIS_SH_CFG_NO_PENDING_TRANS_W_MASK                   0x00000080
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_DCDR_NO_PENDING_TRANS_SHIFT                        8
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_DCDR_NO_PENDING_TRANS_MASK                         0x00000100
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_CORE_NO_PENDING_TRANS_SHIFT                        9
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_CORE_NO_PENDING_TRANS_MASK                         0x00000200
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_LPISCFG_NO_PENDING_TRANS_SHIFT                     10
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_LPISCFG_NO_PENDING_TRANS_MASK                      0x00000400
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_LPISDATA_NO_PENDING_TRANS_SHIFT                    11
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_LPISDATA_NO_PENDING_TRANS_MASK                     0x00000800
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT               12
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                0x00001000
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT               13
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_SH_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                0x00002000
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_AITP_SH_CFG_NO_PENDING_TRANS_R_SHIFT                  14
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_AITP_SH_CFG_NO_PENDING_TRANS_R_MASK                   0x00004000
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_AITP_SH_CFG_NO_PENDING_TRANS_W_SHIFT                  15
#define LPIS_ACTRL_SENHUB_NOC_PORT_NO_PENDING_TRANS_AITP_SH_CFG_NO_PENDING_TRANS_W_MASK                   0x00008000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS                0x146c
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_DMA_AUDIO_DATA_NO_PENDING_TRANS_R_SHIFT                0
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_DMA_AUDIO_DATA_NO_PENDING_TRANS_R_MASK                 0x00000001
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_DMA_AUDIO_DATA_NO_PENDING_TRANS_W_SHIFT                1
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_DMA_AUDIO_DATA_NO_PENDING_TRANS_W_MASK                 0x00000002
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI0_AUDIO_DATA_NO_PENDING_TRANS_R_SHIFT              2
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI0_AUDIO_DATA_NO_PENDING_TRANS_R_MASK               0x00000004
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI0_AUDIO_DATA_NO_PENDING_TRANS_W_SHIFT              3
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI0_AUDIO_DATA_NO_PENDING_TRANS_W_MASK               0x00000008
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI1_AUDIO_DATA_NO_PENDING_TRANS_R_SHIFT              4
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI1_AUDIO_DATA_NO_PENDING_TRANS_R_MASK               0x00000010
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI1_AUDIO_DATA_NO_PENDING_TRANS_W_SHIFT              5
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_HIFI1_AUDIO_DATA_NO_PENDING_TRANS_W_MASK               0x00000020
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NO_PENDING_TRANS_R_SHIFT                6
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NO_PENDING_TRANS_R_MASK                 0x00000040
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NO_PENDING_TRANS_W_SHIFT                7
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NO_PENDING_TRANS_W_MASK                 0x00000080
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_NNE_AUDIO_DATA_NO_PENDING_TRANS_R_SHIFT                8
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_NNE_AUDIO_DATA_NO_PENDING_TRANS_R_MASK                 0x00000100
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_NNE_AUDIO_DATA_NO_PENDING_TRANS_W_SHIFT                9
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_NNE_AUDIO_DATA_NO_PENDING_TRANS_W_MASK                 0x00000200
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_DCDR_CFG_NO_PENDING_TRANS_SHIFT                  10
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_DCDR_CFG_NO_PENDING_TRANS_MASK                   0x00000400
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_HIFI0_CFG_NO_PENDING_TRANS_SHIFT                 11
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_HIFI0_CFG_NO_PENDING_TRANS_MASK                  0x00000800
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_HIFI1_CFG_NO_PENDING_TRANS_SHIFT                 12
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_HIFI1_CFG_NO_PENDING_TRANS_MASK                  0x00001000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NO_PENDING_TRANS_SHIFT                  13
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NO_PENDING_TRANS_MASK                   0x00002000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NO_PENDING_TRANS_SHIFT                 14
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NO_PENDING_TRANS_MASK                  0x00004000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_RT_NO_PENDING_TRANS_SHIFT                   15
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_LPIS_RT_NO_PENDING_TRANS_MASK                    0x00008000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NNE_CFG_NO_PENDING_TRANS_SHIFT                   16
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NNE_CFG_NO_PENDING_TRANS_MASK                    0x00010000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT             17
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NOC_SERVICE_NO_PENDING_TRANS_R_MASK              0x00020000
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT             18
#define LPIS_ACTRL_AUDIO_NOC_PORT_NO_PENDING_TRANS_AUDIO_NOC_SERVICE_NO_PENDING_TRANS_W_MASK              0x00040000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS                  0x1470
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT      0
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NSP_64_INI_RD_NO_PENDING_TRANS_MASK       0x00000001
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT      1
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_CFG_NSP_64_INI_WR_NO_PENDING_TRANS_MASK       0x00000002
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT     2
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NSP_64_INI_RD_NO_PENDING_TRANS_MASK      0x00000004
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT     3
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_DATA_NSP_64_INI_WR_NO_PENDING_TRANS_MASK      0x00000008
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_RT_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT       4
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_RT_NSP_64_INI_RD_NO_PENDING_TRANS_MASK        0x00000010
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_RT_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT       5
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_AUDIO_LPIS_RT_NSP_64_INI_WR_NO_PENDING_TRANS_MASK        0x00000020
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DBG_LPIS_APB4_32_INI_RD_NO_PENDING_TRANS_SHIFT           6
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DBG_LPIS_APB4_32_INI_RD_NO_PENDING_TRANS_MASK            0x00000040
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DBG_LPIS_APB4_32_INI_WR_NO_PENDING_TRANS_SHIFT           7
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DBG_LPIS_APB4_32_INI_WR_NO_PENDING_TRANS_MASK            0x00000080
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_SHIFT           8
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_MASK            0x00000100
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_SHIFT           9
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_MASK            0x00000200
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_CFG_AHBLITE_32_INI_RD_NO_PENDING_TRANS_SHIFT 10
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_CFG_AHBLITE_32_INI_RD_NO_PENDING_TRANS_MASK  0x00000400
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_CFG_AHBLITE_32_INI_WR_NO_PENDING_TRANS_SHIFT 11
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_CFG_AHBLITE_32_INI_WR_NO_PENDING_TRANS_MASK  0x00000800
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_DATA_AHBLITE_32_INI_RD_NO_PENDING_TRANS_SHIFT 12
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_DATA_AHBLITE_32_INI_RD_NO_PENDING_TRANS_MASK  0x00001000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_DATA_AHBLITE_32_INI_WR_NO_PENDING_TRANS_SHIFT 13
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_DATA_AHBLITE_32_INI_WR_NO_PENDING_TRANS_MASK  0x00002000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_FT_AHBLITE_32_INI_RD_NO_PENDING_TRANS_SHIFT  14
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_FT_AHBLITE_32_INI_RD_NO_PENDING_TRANS_MASK   0x00004000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_FT_AHBLITE_32_INI_WR_NO_PENDING_TRANS_SHIFT  15
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPCORE_LPIS_FT_AHBLITE_32_INI_WR_NO_PENDING_TRANS_MASK   0x00008000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_CFG_NSP_32_INI_RD_NO_PENDING_TRANS_SHIFT     16
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_CFG_NSP_32_INI_RD_NO_PENDING_TRANS_MASK      0x00010000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_CFG_NSP_32_INI_WR_NO_PENDING_TRANS_SHIFT     17
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_CFG_NSP_32_INI_WR_NO_PENDING_TRANS_MASK      0x00020000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_DATA_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT    18
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_DATA_NSP_64_INI_RD_NO_PENDING_TRANS_MASK     0x00040000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_DATA_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT    19
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SENHUB_LPIS_DATA_NSP_64_INI_WR_NO_PENDING_TRANS_MASK     0x00080000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI0DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_SHIFT       20
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI0DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_MASK        0x00100000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI0DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_SHIFT       21
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI0DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_MASK        0x00200000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI1DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_SHIFT       22
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI1DMA_LPIS_AXI4_32_INI_RD_NO_PENDING_TRANS_MASK        0x00400000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI1DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_SHIFT       23
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SPI1DMA_LPIS_AXI4_32_INI_WR_NO_PENDING_TRANS_MASK        0x00800000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT       24
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_INI_RD_NO_PENDING_TRANS_MASK        0x01000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT       25
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_INI_WR_NO_PENDING_TRANS_MASK        0x02000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE0_SHIFT             26
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE0_MASK              0x04000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE1_SHIFT             27
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE1_MASK              0x08000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE2_SHIFT             28
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE2_MASK              0x10000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE3_SHIFT             29
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE3_MASK              0x20000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE4_SHIFT             30
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE4_MASK              0x40000000
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE5_SHIFT             31
#define LPIS_ACTRL_LPIS_NOC_INI_NO_PENDING_TRANS_LPIS_NOC_INI_NO_PENDING_TRANS_RESERVE5_MASK              0x80000000
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS                  0x1474
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_APBWRAP_APB4_32_TGT_NO_PENDING_TRANS_SHIFT          0
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_APBWRAP_APB4_32_TGT_NO_PENDING_TRANS_MASK           0x00000001
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT         1
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_AUDIO_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK          0x00000002
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_TGT_NO_PENDING_TRANS_SHIFT         2
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_TGT_NO_PENDING_TRANS_MASK          0x00000004
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_LMSDCDR_APB4_32_TGT_NO_PENDING_TRANS_SHIFT          3
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_LMSDCDR_APB4_32_TGT_NO_PENDING_TRANS_MASK           0x00000008
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_LPCORE_CFG_AHBLITE_32_TGT_NO_PENDING_TRANS_SHIFT    4
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_LPCORE_CFG_AHBLITE_32_TGT_NO_PENDING_TRANS_MASK     0x00000010
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_MIDFW_APB4_32_TGT_NO_PENDING_TRANS_SHIFT            5
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_MIDFW_APB4_32_TGT_NO_PENDING_TRANS_MASK             0x00000020
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SENHUB_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT        6
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SENHUB_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK         0x00000040
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT          7
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK           0x00000080
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_TGT_NO_PENDING_TRANS_SHIFT         8
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_TGT_NO_PENDING_TRANS_MASK          0x00000100
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_TGT_NO_PENDING_TRANS_SHIFT           9
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_TGT_NO_PENDING_TRANS_MASK            0x00000200
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT               10
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                0x00000400
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT               11
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                0x00000800
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE2_SHIFT             12
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE2_MASK              0x00001000
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE3_SHIFT             13
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE3_MASK              0x00002000
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE4_SHIFT             14
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE4_MASK              0x00004000
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE5_SHIFT             15
#define LPIS_ACTRL_LPIS_NOC_TGT_NO_PENDING_TRANS_LPIS_NOC_TGT_NO_PENDING_TRANS_RESERVE5_MASK              0x00008000
#define LPIS_ACTRL_BBIP_CTRL                                      0x1500
#define LPIS_ACTRL_BBIP_CTRL_BBIP_EN_SHIFT                                                                0
#define LPIS_ACTRL_BBIP_CTRL_BBIP_EN_MASK                                                                 0x00000001
#define LPIS_ACTRL_BBIP_CTRL_BBIP_IDLE_N_SHIFT                                                            1
#define LPIS_ACTRL_BBIP_CTRL_BBIP_IDLE_N_MASK                                                             0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_NS                          0x1600
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_NS_INTR_TO_LPMCU_70_MASK_EN_SHIFT                                   0
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_NS_INTR_TO_LPMCU_70_MASK_EN_MASK                                    0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_NS_INTR_TO_LPMCU_71_MASK_EN_SHIFT                                   1
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_NS_INTR_TO_LPMCU_71_MASK_EN_MASK                                    0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_NS                   0x1604
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_NS_INTR_TO_LPMCU_70_MASK_STATUS_SHIFT                        0
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_NS_INTR_TO_LPMCU_70_MASK_STATUS_MASK                         0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_NS_INTR_TO_LPMCU_71_MASK_STATUS_SHIFT                        1
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_NS_INTR_TO_LPMCU_71_MASK_STATUS_MASK                         0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_NS                    0x1608
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_NS_INTR_TO_LPMCU_70_RAW_STATUS_SHIFT                          0
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_NS_INTR_TO_LPMCU_70_RAW_STATUS_MASK                           0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_NS_INTR_TO_LPMCU_71_RAW_STATUS_SHIFT                          1
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_NS_INTR_TO_LPMCU_71_RAW_STATUS_MASK                           0x00000002
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_L                 0x160c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_L_INTR_MERGE_TO_LPMCU_180_MASK_EN_L_SHIFT                 0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_L_INTR_MERGE_TO_LPMCU_180_MASK_EN_L_MASK                  0x0000ffff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_H                 0x1610
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_H_INTR_MERGE_TO_LPMCU_180_MASK_EN_H_SHIFT                 0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_H_INTR_MERGE_TO_LPMCU_180_MASK_EN_H_MASK                  0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_STATUS            0x1614
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_STATUS_INTR_MERGE_TO_LPMCU_180_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_MASK_STATUS_INTR_MERGE_TO_LPMCU_180_MASK_STATUS_MASK           0x007fffff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_RAW_STATUS             0x1618
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_RAW_STATUS_INTR_MERGE_TO_LPMCU_180_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_180_RAW_STATUS_INTR_MERGE_TO_LPMCU_180_RAW_STATUS_MASK             0x007fffff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK                   0x161c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK_INTR_MERGE_TO_LPMCU_182_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK_INTR_MERGE_TO_LPMCU_182_MASK_EN_MASK                      0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK_STATUS            0x1620
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK_STATUS_INTR_MERGE_TO_LPMCU_182_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_MASK_STATUS_INTR_MERGE_TO_LPMCU_182_MASK_STATUS_MASK           0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_RAW_STATUS             0x1624
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_RAW_STATUS_INTR_MERGE_TO_LPMCU_182_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_182_RAW_STATUS_INTR_MERGE_TO_LPMCU_182_RAW_STATUS_MASK             0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK                   0x1628
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK_INTR_MERGE_TO_LPMCU_183_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK_INTR_MERGE_TO_LPMCU_183_MASK_EN_MASK                      0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK_STATUS            0x162c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK_STATUS_INTR_MERGE_TO_LPMCU_183_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_MASK_STATUS_INTR_MERGE_TO_LPMCU_183_MASK_STATUS_MASK           0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_RAW_STATUS             0x1630
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_RAW_STATUS_INTR_MERGE_TO_LPMCU_183_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_183_RAW_STATUS_INTR_MERGE_TO_LPMCU_183_RAW_STATUS_MASK             0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK                   0x1634
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK_INTR_MERGE_TO_LPMCU_184_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK_INTR_MERGE_TO_LPMCU_184_MASK_EN_MASK                      0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK_STATUS            0x1638
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK_STATUS_INTR_MERGE_TO_LPMCU_184_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_MASK_STATUS_INTR_MERGE_TO_LPMCU_184_MASK_STATUS_MASK           0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_RAW_STATUS             0x163c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_RAW_STATUS_INTR_MERGE_TO_LPMCU_184_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_184_RAW_STATUS_INTR_MERGE_TO_LPMCU_184_RAW_STATUS_MASK             0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK                   0x1640
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK_INTR_MERGE_TO_LPMCU_200_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK_INTR_MERGE_TO_LPMCU_200_MASK_EN_MASK                      0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK_STATUS            0x1644
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK_STATUS_INTR_MERGE_TO_LPMCU_200_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_MASK_STATUS_INTR_MERGE_TO_LPMCU_200_MASK_STATUS_MASK           0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_RAW_STATUS             0x1648
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_RAW_STATUS_INTR_MERGE_TO_LPMCU_200_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_200_RAW_STATUS_INTR_MERGE_TO_LPMCU_200_RAW_STATUS_MASK             0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK                   0x164c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK_INTR_MERGE_TO_LPMCU_206_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK_INTR_MERGE_TO_LPMCU_206_MASK_EN_MASK                      0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK_STATUS            0x1650
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK_STATUS_INTR_MERGE_TO_LPMCU_206_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_MASK_STATUS_INTR_MERGE_TO_LPMCU_206_MASK_STATUS_MASK           0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_RAW_STATUS             0x1654
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_RAW_STATUS_INTR_MERGE_TO_LPMCU_206_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_206_RAW_STATUS_INTR_MERGE_TO_LPMCU_206_RAW_STATUS_MASK             0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK                      0x1658
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK_INTR_TO_SENSORHUB_72_MASK_EN_SHIFT                           0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK_INTR_TO_SENSORHUB_72_MASK_EN_MASK                            0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK_STATUS               0x165c
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK_STATUS_INTR_TO_SENSORHUB_72_MASK_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_MASK_STATUS_INTR_TO_SENSORHUB_72_MASK_STATUS_MASK                 0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_RAW_STATUS                0x1660
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_RAW_STATUS_INTR_TO_SENSORHUB_72_RAW_STATUS_SHIFT                  0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_72_RAW_STATUS_INTR_TO_SENSORHUB_72_RAW_STATUS_MASK                   0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK                      0x1664
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK_INTR_TO_SENSORHUB_96_MASK_EN_SHIFT                           0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK_INTR_TO_SENSORHUB_96_MASK_EN_MASK                            0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK_STATUS               0x1668
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK_STATUS_INTR_TO_SENSORHUB_96_MASK_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_MASK_STATUS_INTR_TO_SENSORHUB_96_MASK_STATUS_MASK                 0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_RAW_STATUS                0x166c
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_RAW_STATUS_INTR_TO_SENSORHUB_96_RAW_STATUS_SHIFT                  0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_96_RAW_STATUS_INTR_TO_SENSORHUB_96_RAW_STATUS_MASK                   0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK                     0x1670
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK_INTR_TO_SENSORHUB_106_MASK_EN_SHIFT                         0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK_INTR_TO_SENSORHUB_106_MASK_EN_MASK                          0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK_STATUS              0x1674
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK_STATUS_INTR_TO_SENSORHUB_106_MASK_STATUS_SHIFT              0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_MASK_STATUS_INTR_TO_SENSORHUB_106_MASK_STATUS_MASK               0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_RAW_STATUS               0x1678
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_RAW_STATUS_INTR_TO_SENSORHUB_106_RAW_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_106_RAW_STATUS_INTR_TO_SENSORHUB_106_RAW_STATUS_MASK                 0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK                     0x167c
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK_INTR_TO_SENSORHUB_107_MASK_EN_SHIFT                         0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK_INTR_TO_SENSORHUB_107_MASK_EN_MASK                          0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK_STATUS              0x1680
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK_STATUS_INTR_TO_SENSORHUB_107_MASK_STATUS_SHIFT              0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_MASK_STATUS_INTR_TO_SENSORHUB_107_MASK_STATUS_MASK               0x0000000f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_RAW_STATUS               0x1684
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_RAW_STATUS_INTR_TO_SENSORHUB_107_RAW_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_107_RAW_STATUS_INTR_TO_SENSORHUB_107_RAW_STATUS_MASK                 0x0000000f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK                   0x1688
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK_INTR_MERGE_TO_LPMCU_173_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK_INTR_MERGE_TO_LPMCU_173_MASK_EN_MASK                      0x000001ff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK_STATUS            0x168c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK_STATUS_INTR_MERGE_TO_LPMCU_173_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_MASK_STATUS_INTR_MERGE_TO_LPMCU_173_MASK_STATUS_MASK           0x000001ff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_RAW_STATUS             0x1690
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_RAW_STATUS_INTR_MERGE_TO_LPMCU_173_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_173_RAW_STATUS_INTR_MERGE_TO_LPMCU_173_RAW_STATUS_MASK             0x000001ff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK                   0x1694
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK_INTR_MERGE_TO_LPMCU_119_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK_INTR_MERGE_TO_LPMCU_119_MASK_EN_MASK                      0x000003ff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK_STATUS            0x1698
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK_STATUS_INTR_MERGE_TO_LPMCU_119_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_MASK_STATUS_INTR_MERGE_TO_LPMCU_119_MASK_STATUS_MASK           0x000003ff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_RAW_STATUS             0x169c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_RAW_STATUS_INTR_MERGE_TO_LPMCU_119_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_119_RAW_STATUS_INTR_MERGE_TO_LPMCU_119_RAW_STATUS_MASK             0x000003ff
#define LPIS_ACTRL_MRC_EN_GEN_0                                   0x1f00
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE0_SHIFT                                                           0
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE0_MASK                                                            0x00000001
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE1_SHIFT                                                           1
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE1_MASK                                                            0x00000002
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE2_SHIFT                                                           2
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE2_MASK                                                            0x00000004
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE3_SHIFT                                                           3
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE3_MASK                                                            0x00000008
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE4_SHIFT                                                           4
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE4_MASK                                                            0x00000010
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE5_SHIFT                                                           5
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE5_MASK                                                            0x00000020
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE6_SHIFT                                                           6
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE6_MASK                                                            0x00000040
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE7_SHIFT                                                           7
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE7_MASK                                                            0x00000080
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE8_SHIFT                                                           8
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE8_MASK                                                            0x00000100
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE9_SHIFT                                                           9
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CORE9_MASK                                                            0x00000200
#define LPIS_ACTRL_MRC_EN_GEN_0_CME0_SHIFT                                                                10
#define LPIS_ACTRL_MRC_EN_GEN_0_CME0_MASK                                                                 0x00000400
#define LPIS_ACTRL_MRC_EN_GEN_0_CME1_SHIFT                                                                11
#define LPIS_ACTRL_MRC_EN_GEN_0_CME1_MASK                                                                 0x00000800
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE0_SHIFT                                                              12
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE0_MASK                                                               0x00001000
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE1_SHIFT                                                              13
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE1_MASK                                                               0x00002000
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE2_SLICE3_SHIFT                                                       14
#define LPIS_ACTRL_MRC_EN_GEN_0_SLICE2_SLICE3_MASK                                                        0x00004000
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CLUSTER_NN_SHIFT                                                      16
#define LPIS_ACTRL_MRC_EN_GEN_0_CPU_CLUSTER_NN_MASK                                                       0x00010000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE0_SHIFT                                                      17
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE0_MASK                                                       0x00020000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE1_SHIFT                                                      18
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE1_MASK                                                       0x00040000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE2_SHIFT                                                      19
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE2_MASK                                                       0x00080000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE3_SHIFT                                                      20
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE3_MASK                                                       0x00100000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE4_SHIFT                                                      21
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE4_MASK                                                       0x00200000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE5_SHIFT                                                      22
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE5_MASK                                                       0x00400000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE6_SHIFT                                                      23
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE6_MASK                                                       0x00800000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE7_SHIFT                                                      24
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE7_MASK                                                       0x01000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE8_SHIFT                                                      25
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE8_MASK                                                       0x02000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE9_SHIFT                                                      26
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE9_MASK                                                       0x04000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE10_SHIFT                                                     27
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE10_MASK                                                      0x08000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE11_SHIFT                                                     28
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE11_MASK                                                      0x10000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE12_SHIFT                                                     29
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE12_MASK                                                      0x20000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE13_SHIFT                                                     30
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE13_MASK                                                      0x40000000
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE14_SHIFT                                                     31
#define LPIS_ACTRL_MRC_EN_GEN_0_GPU_TILE_CORE14_MASK                                                      0x80000000
#define LPIS_ACTRL_MRC_EN_GEN_1                                   0x1f04
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_CORE_15_SHIFT                                                    0
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_CORE_15_MASK                                                     0x00000001
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_0_SHIFT                                                     1
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_0_MASK                                                      0x00000002
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_1_SHIFT                                                     2
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_1_MASK                                                      0x00000004
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_2_SHIFT                                                     3
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_2_MASK                                                      0x00000008
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_3_SHIFT                                                     4
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_3_MASK                                                      0x00000010
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_4_SHIFT                                                     5
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_4_MASK                                                      0x00000020
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_5_SHIFT                                                     6
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_5_MASK                                                      0x00000040
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_6_SHIFT                                                     7
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_6_MASK                                                      0x00000080
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_7_SHIFT                                                     8
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_SE_W_7_MASK                                                      0x00000100
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU0_SHIFT                                                       9
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU0_MASK                                                        0x00000200
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU1_SHIFT                                                       10
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU1_MASK                                                        0x00000400
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU2_SHIFT                                                       11
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU2_MASK                                                        0x00000800
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU3_SHIFT                                                       12
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU3_MASK                                                        0x00001000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU4_SHIFT                                                       13
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU4_MASK                                                        0x00002000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU5_SHIFT                                                       14
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU5_MASK                                                        0x00004000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU6_SHIFT                                                       15
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU6_MASK                                                        0x00008000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU7_SHIFT                                                       16
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU7_MASK                                                        0x00010000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU8_SHIFT                                                       17
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU8_MASK                                                        0x00020000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU9_SHIFT                                                       18
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU9_MASK                                                        0x00040000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU10_SHIFT                                                      19
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU10_MASK                                                       0x00080000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU11_SHIFT                                                      20
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU11_MASK                                                       0x00100000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU12_SHIFT                                                      21
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU12_MASK                                                       0x00200000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU13_SHIFT                                                      22
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU13_MASK                                                       0x00400000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU14_SHIFT                                                      23
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU14_MASK                                                       0x00800000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU15_SHIFT                                                      24
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_RTU15_MASK                                                       0x01000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE0_SHIFT                                                        25
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE0_MASK                                                         0x02000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE1_SHIFT                                                        26
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE1_MASK                                                         0x04000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE2_SHIFT                                                        27
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE2_MASK                                                         0x08000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE3_SHIFT                                                        28
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE3_MASK                                                         0x10000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE4_SHIFT                                                        29
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE4_MASK                                                         0x20000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE5_SHIFT                                                        30
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE5_MASK                                                         0x40000000
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE6_SHIFT                                                        31
#define LPIS_ACTRL_MRC_EN_GEN_1_GPU_TILE_NE6_MASK                                                         0x80000000
#define LPIS_ACTRL_MRC_EN_GEN_2                                   0x1f08
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_NE_7_SHIFT                                                       0
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_NE_7_MASK                                                        0x00000001
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_CG_SHIFT                                                              1
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_CG_MASK                                                               0x00000002
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_SUBSYS_SHIFT                                                          2
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_SUBSYS_MASK                                                           0x00000004
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_0_SHIFT                                                    3
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_0_MASK                                                     0x00000008
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_1_SHIFT                                                    4
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_1_MASK                                                     0x00000010
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_2_SHIFT                                                    5
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_2_MASK                                                     0x00000020
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_3_SHIFT                                                    6
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_3_MASK                                                     0x00000040
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_4_SHIFT                                                    7
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_4_MASK                                                     0x00000080
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_5_SHIFT                                                    8
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_5_MASK                                                     0x00000100
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_6_SHIFT                                                    9
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_6_MASK                                                     0x00000200
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_7_SHIFT                                                    10
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_TILE_SE_WO_7_MASK                                                     0x00000400
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART1_SHIFT                                                       15
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART1_MASK                                                        0x00008000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART2_SHIFT                                                       16
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART2_MASK                                                        0x00010000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART3_SHIFT                                                       17
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DPU_PART3_MASK                                                        0x00020000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DISP_SHIFT                                                            18
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_DISP_MASK                                                             0x00040000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_VDEC_SHIFT                                                            19
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_VDEC_MASK                                                             0x00080000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_VEU_SHIFT                                                             20
#define LPIS_ACTRL_MRC_EN_GEN_2_MM1_VEU_MASK                                                              0x00100000
#define LPIS_ACTRL_MRC_EN_GEN_2_MM2_VENC_SHIFT                                                            21
#define LPIS_ACTRL_MRC_EN_GEN_2_MM2_VENC_MASK                                                             0x00200000
#define LPIS_ACTRL_MRC_EN_GEN_2_LPIS_SUBSYS_WRAP_LPCTRL_SHIFT                                             22
#define LPIS_ACTRL_MRC_EN_GEN_2_LPIS_SUBSYS_WRAP_LPCTRL_MASK                                              0x00400000
#define LPIS_ACTRL_MRC_EN_GEN_2_LMS_SHIFT                                                                 23
#define LPIS_ACTRL_MRC_EN_GEN_2_LMS_MASK                                                                  0x00800000
#define LPIS_ACTRL_MRC_EN_GEN_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_SHIFT                      26
#define LPIS_ACTRL_MRC_EN_GEN_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_MASK                       0x04000000
#define LPIS_ACTRL_MRC_EN_GEN_2_PERIL_IOCP_SHIFT                                                          28
#define LPIS_ACTRL_MRC_EN_GEN_2_PERIL_IOCP_MASK                                                           0x10000000
#define LPIS_ACTRL_MRC_EN_GEN_2_PERIR_IOCP_SHIFT                                                          29
#define LPIS_ACTRL_MRC_EN_GEN_2_PERIR_IOCP_MASK                                                           0x20000000
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_SUBCHIP_SHIFT                                                         31
#define LPIS_ACTRL_MRC_EN_GEN_2_GPU_SUBCHIP_MASK                                                          0x80000000
#define LPIS_ACTRL_MRC_EN_GEN3                                    0x1f0c
#define LPIS_ACTRL_MRC_EN_GEN3_XRSE_SHIFT                                                                 0
#define LPIS_ACTRL_MRC_EN_GEN3_XRSE_MASK                                                                  0x00000001
#define LPIS_ACTRL_MRC_EN_GEN3_HSS1_USBDP_SUBSYS_SHIFT                                                    1
#define LPIS_ACTRL_MRC_EN_GEN3_HSS1_USBDP_SUBSYS_MASK                                                     0x00000002
#define LPIS_ACTRL_MRC_EN_GEN3_UFS_SHIFT                                                                  2
#define LPIS_ACTRL_MRC_EN_GEN3_UFS_MASK                                                                   0x00000004
#define LPIS_ACTRL_MRC_EN_GEN3_HSS2_SHIFT                                                                 3
#define LPIS_ACTRL_MRC_EN_GEN3_HSS2_MASK                                                                  0x00000008
#define LPIS_ACTRL_MRC_EN_GEN3_DSI_SHIFT                                                                  4
#define LPIS_ACTRL_MRC_EN_GEN3_DSI_MASK                                                                   0x00000010
#define LPIS_ACTRL_MRC_EN_GEN3_CSI_SHIFT                                                                  5
#define LPIS_ACTRL_MRC_EN_GEN3_CSI_MASK                                                                   0x00000020
#define LPIS_ACTRL_MRC_EN_GEN3_MINIISP_SHIFT                                                              6
#define LPIS_ACTRL_MRC_EN_GEN3_MINIISP_MASK                                                               0x00000040
#define LPIS_ACTRL_MRC_EN_GEN3_AUDIO_SUBSYS_SHIFT                                                         7
#define LPIS_ACTRL_MRC_EN_GEN3_AUDIO_SUBSYS_MASK                                                          0x00000080
#define LPIS_ACTRL_MRC_EN_GEN3_SENSORHUB_SHIFT                                                            8
#define LPIS_ACTRL_MRC_EN_GEN3_SENSORHUB_MASK                                                             0x00000100
#define LPIS_ACTRL_MRC_EN_GEN3_XRDC_SHIFT                                                                 9
#define LPIS_ACTRL_MRC_EN_GEN3_XRDC_MASK                                                                  0x00000200
#define LPIS_ACTRL_MRC_EN_GEN3_SATELLITE_SHIFT                                                            10
#define LPIS_ACTRL_MRC_EN_GEN3_SATELLITE_MASK                                                             0x00000400
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU0_SHIFT                                                              11
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU0_MASK                                                               0x00000800
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU1_SHIFT                                                              12
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU1_MASK                                                               0x00001000
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU2_SHIFT                                                              13
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU2_MASK                                                               0x00002000
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU3_SHIFT                                                              14
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_CU3_MASK                                                               0x00004000
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_VDSP_SHIFT                                                             15
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_VDSP_MASK                                                              0x00008000
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_SUBSYS_SHIFT                                                           16
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_SUBSYS_MASK                                                            0x00010000
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_BELL_TOP_SHIFT                                                         17
#define LPIS_ACTRL_MRC_EN_GEN3_NPU_BELL_TOP_MASK                                                          0x00020000
#define LPIS_ACTRL_MRC_EN_GEN3_DDRA_SHIFT                                                                 18
#define LPIS_ACTRL_MRC_EN_GEN3_DDRA_MASK                                                                  0x00040000
#define LPIS_ACTRL_MRC_EN_GEN3_DDRB_SHIFT                                                                 19
#define LPIS_ACTRL_MRC_EN_GEN3_DDRB_MASK                                                                  0x00080000
#define LPIS_ACTRL_MRC_EN_GEN3_DDRC_SHIFT                                                                 20
#define LPIS_ACTRL_MRC_EN_GEN3_DDRC_MASK                                                                  0x00100000
#define LPIS_ACTRL_MRC_EN_GEN3_DDRD_SHIFT                                                                 21
#define LPIS_ACTRL_MRC_EN_GEN3_DDRD_MASK                                                                  0x00200000
#define LPIS_ACTRL_MRC_EN_GEN3_MM1_SUBSYS_SHIFT                                                           22
#define LPIS_ACTRL_MRC_EN_GEN3_MM1_SUBSYS_MASK                                                            0x00400000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_SUBSYS_SHIFT                                                           23
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_SUBSYS_MASK                                                            0x00800000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_MCU_SHIFT                                                              24
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_MCU_MASK                                                               0x01000000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HDR_SHIFT                                                           25
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HDR_MASK                                                            0x02000000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HRES0_SHIFT                                                         26
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HRES0_MASK                                                          0x04000000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HRES1_SHIFT                                                         27
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_FE_HRES1_MASK                                                          0x08000000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_PE_SHIFT                                                               28
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_PE_MASK                                                                0x10000000
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_CVE_LA_SHIFT                                                           29
#define LPIS_ACTRL_MRC_EN_GEN3_ISP_CVE_LA_MASK                                                            0x20000000
#define LPIS_ACTRL_MRC_EN_GEN3_MM2_SUBSYS_SHIFT                                                           30
#define LPIS_ACTRL_MRC_EN_GEN3_MM2_SUBSYS_MASK                                                            0x40000000
#define LPIS_ACTRL_MRC_ACK_0                                      0x1f10
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE0_ACK_SHIFT                                                          0
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE0_ACK_MASK                                                           0x00000001
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE1_ACK_SHIFT                                                          1
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE1_ACK_MASK                                                           0x00000002
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE2_ACK_SHIFT                                                          2
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE2_ACK_MASK                                                           0x00000004
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE3_ACK_SHIFT                                                          3
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE3_ACK_MASK                                                           0x00000008
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE4_ACK_SHIFT                                                          4
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE4_ACK_MASK                                                           0x00000010
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE5_ACK_SHIFT                                                          5
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE5_ACK_MASK                                                           0x00000020
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE6_ACK_SHIFT                                                          6
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE6_ACK_MASK                                                           0x00000040
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE7_ACK_SHIFT                                                          7
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE7_ACK_MASK                                                           0x00000080
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE8_ACK_SHIFT                                                          8
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE8_ACK_MASK                                                           0x00000100
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE9_ACK_SHIFT                                                          9
#define LPIS_ACTRL_MRC_ACK_0_CPU_CORE9_ACK_MASK                                                           0x00000200
#define LPIS_ACTRL_MRC_ACK_0_CME0_ACK_SHIFT                                                               10
#define LPIS_ACTRL_MRC_ACK_0_CME0_ACK_MASK                                                                0x00000400
#define LPIS_ACTRL_MRC_ACK_0_CME1_ACK_SHIFT                                                               11
#define LPIS_ACTRL_MRC_ACK_0_CME1_ACK_MASK                                                                0x00000800
#define LPIS_ACTRL_MRC_ACK_0_SLICE0_ACK_SHIFT                                                             12
#define LPIS_ACTRL_MRC_ACK_0_SLICE0_ACK_MASK                                                              0x00001000
#define LPIS_ACTRL_MRC_ACK_0_SLICE1_ACK_SHIFT                                                             13
#define LPIS_ACTRL_MRC_ACK_0_SLICE1_ACK_MASK                                                              0x00002000
#define LPIS_ACTRL_MRC_ACK_0_SLICE2_SLICE3_ACK_SHIFT                                                      14
#define LPIS_ACTRL_MRC_ACK_0_SLICE2_SLICE3_ACK_MASK                                                       0x00004000
#define LPIS_ACTRL_MRC_ACK_0_CPU_CLUSTER_NN_ACK_SHIFT                                                     16
#define LPIS_ACTRL_MRC_ACK_0_CPU_CLUSTER_NN_ACK_MASK                                                      0x00010000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE0_ACK_SHIFT                                                     17
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE0_ACK_MASK                                                      0x00020000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE1_ACK_SHIFT                                                     18
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE1_ACK_MASK                                                      0x00040000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE2_ACK_SHIFT                                                     19
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE2_ACK_MASK                                                      0x00080000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE3_ACK_SHIFT                                                     20
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE3_ACK_MASK                                                      0x00100000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE4_ACK_SHIFT                                                     21
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE4_ACK_MASK                                                      0x00200000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE5_ACK_SHIFT                                                     22
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE5_ACK_MASK                                                      0x00400000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE6_ACK_SHIFT                                                     23
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE6_ACK_MASK                                                      0x00800000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE7_ACK_SHIFT                                                     24
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE7_ACK_MASK                                                      0x01000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE8_ACK_SHIFT                                                     25
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE8_ACK_MASK                                                      0x02000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE9_ACK_SHIFT                                                     26
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE9_ACK_MASK                                                      0x04000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE10_ACK_SHIFT                                                    27
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE10_ACK_MASK                                                     0x08000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE11_ACK_SHIFT                                                    28
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE11_ACK_MASK                                                     0x10000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE12_ACK_SHIFT                                                    29
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE12_ACK_MASK                                                     0x20000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE13_ACK_SHIFT                                                    30
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE13_ACK_MASK                                                     0x40000000
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE14_ACK_SHIFT                                                    31
#define LPIS_ACTRL_MRC_ACK_0_GPU_TILE_CORE14_ACK_MASK                                                     0x80000000
#define LPIS_ACTRL_MRC_ACK_1                                      0x1f14
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_CORE_15_ACK_SHIFT                                                   0
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_CORE_15_ACK_MASK                                                    0x00000001
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_0_SHIFT                                                    1
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_0_MASK                                                     0x00000002
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_1_SHIFT                                                    2
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_1_MASK                                                     0x00000004
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_2_SHIFT                                                    3
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_2_MASK                                                     0x00000008
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_3_SHIFT                                                    4
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_3_MASK                                                     0x00000010
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_4_SHIFT                                                    5
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_4_MASK                                                     0x00000020
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_5_SHIFT                                                    6
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_5_MASK                                                     0x00000040
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_6_SHIFT                                                    7
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_6_MASK                                                     0x00000080
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_7_SHIFT                                                    8
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_SE_W_ACK_7_MASK                                                     0x00000100
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU0_ACK_SHIFT                                                      9
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU0_ACK_MASK                                                       0x00000200
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU1_ACK_SHIFT                                                      10
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU1_ACK_MASK                                                       0x00000400
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU2_ACK_SHIFT                                                      11
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU2_ACK_MASK                                                       0x00000800
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU3_ACK_SHIFT                                                      12
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU3_ACK_MASK                                                       0x00001000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU4_ACK_SHIFT                                                      13
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU4_ACK_MASK                                                       0x00002000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU5_ACK_SHIFT                                                      14
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU5_ACK_MASK                                                       0x00004000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU6_ACK_SHIFT                                                      15
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU6_ACK_MASK                                                       0x00008000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU7_ACK_SHIFT                                                      16
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU7_ACK_MASK                                                       0x00010000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU8_ACK_SHIFT                                                      17
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU8_ACK_MASK                                                       0x00020000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU9_ACK_SHIFT                                                      18
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU9_ACK_MASK                                                       0x00040000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU10_ACK_SHIFT                                                     19
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU10_ACK_MASK                                                      0x00080000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU11_ACK_SHIFT                                                     20
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU11_ACK_MASK                                                      0x00100000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU12_ACK_SHIFT                                                     21
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU12_ACK_MASK                                                      0x00200000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU13_ACK_SHIFT                                                     22
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU13_ACK_MASK                                                      0x00400000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU14_ACK_SHIFT                                                     23
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU14_ACK_MASK                                                      0x00800000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU15_ACK_SHIFT                                                     24
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_RTU15_ACK_MASK                                                      0x01000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE0_ACK_SHIFT                                                       25
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE0_ACK_MASK                                                        0x02000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE1_ACK_SHIFT                                                       26
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE1_ACK_MASK                                                        0x04000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE2_ACK_SHIFT                                                       27
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE2_ACK_MASK                                                        0x08000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE3_ACK_SHIFT                                                       28
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE3_ACK_MASK                                                        0x10000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE4_ACK_SHIFT                                                       29
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE4_ACK_MASK                                                        0x20000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE5_ACK_SHIFT                                                       30
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE5_ACK_MASK                                                        0x40000000
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE6_ACK_SHIFT                                                       31
#define LPIS_ACTRL_MRC_ACK_1_GPU_TILE_NE6_ACK_MASK                                                        0x80000000
#define LPIS_ACTRL_MRC_ACK_2                                      0x1f18
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_NE_7_ACK_SHIFT                                                      0
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_NE_7_ACK_MASK                                                       0x00000001
#define LPIS_ACTRL_MRC_ACK_2_GPU_CG_ACK_SHIFT                                                             1
#define LPIS_ACTRL_MRC_ACK_2_GPU_CG_ACK_MASK                                                              0x00000002
#define LPIS_ACTRL_MRC_ACK_2_GPU_SUBSYS_ACK_SHIFT                                                         2
#define LPIS_ACTRL_MRC_ACK_2_GPU_SUBSYS_ACK_MASK                                                          0x00000004
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_0_SHIFT                                                   3
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_0_MASK                                                    0x00000008
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_1_SHIFT                                                   4
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_1_MASK                                                    0x00000010
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_2_SHIFT                                                   5
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_2_MASK                                                    0x00000020
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_3_SHIFT                                                   6
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_3_MASK                                                    0x00000040
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_4_SHIFT                                                   7
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_4_MASK                                                    0x00000080
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_5_SHIFT                                                   8
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_5_MASK                                                    0x00000100
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_6_SHIFT                                                   9
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_6_MASK                                                    0x00000200
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_7_SHIFT                                                   10
#define LPIS_ACTRL_MRC_ACK_2_GPU_TILE_SE_WO_ACK_7_MASK                                                    0x00000400
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART1_ACK_SHIFT                                                      15
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART1_ACK_MASK                                                       0x00008000
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART2_ACK_SHIFT                                                      16
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART2_ACK_MASK                                                       0x00010000
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART3_ACK_SHIFT                                                      17
#define LPIS_ACTRL_MRC_ACK_2_MM1_DPU_PART3_ACK_MASK                                                       0x00020000
#define LPIS_ACTRL_MRC_ACK_2_MM1_DISP_ACK_SHIFT                                                           18
#define LPIS_ACTRL_MRC_ACK_2_MM1_DISP_ACK_MASK                                                            0x00040000
#define LPIS_ACTRL_MRC_ACK_2_MM1_VDEC_ACK_SHIFT                                                           19
#define LPIS_ACTRL_MRC_ACK_2_MM1_VDEC_ACK_MASK                                                            0x00080000
#define LPIS_ACTRL_MRC_ACK_2_MM1_VEU_ACK_SHIFT                                                            20
#define LPIS_ACTRL_MRC_ACK_2_MM1_VEU_ACK_MASK                                                             0x00100000
#define LPIS_ACTRL_MRC_ACK_2_MM2_VENC_ACK_SHIFT                                                           21
#define LPIS_ACTRL_MRC_ACK_2_MM2_VENC_ACK_MASK                                                            0x00200000
#define LPIS_ACTRL_MRC_ACK_2_LPIS_SUBSYS_WRAP_LPCTRL_ACK_SHIFT                                            22
#define LPIS_ACTRL_MRC_ACK_2_LPIS_SUBSYS_WRAP_LPCTRL_ACK_MASK                                             0x00400000
#define LPIS_ACTRL_MRC_ACK_2_LMS_ACK_SHIFT                                                                23
#define LPIS_ACTRL_MRC_ACK_2_LMS_ACK_MASK                                                                 0x00800000
#define LPIS_ACTRL_MRC_ACK_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_ACK_SHIFT                     26
#define LPIS_ACTRL_MRC_ACK_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_ACK_MASK                      0x04000000
#define LPIS_ACTRL_MRC_ACK_2_PERIL_IOCP_ACK_SHIFT                                                         28
#define LPIS_ACTRL_MRC_ACK_2_PERIL_IOCP_ACK_MASK                                                          0x10000000
#define LPIS_ACTRL_MRC_ACK_2_PERIR_IOCP_ACK_SHIFT                                                         29
#define LPIS_ACTRL_MRC_ACK_2_PERIR_IOCP_ACK_MASK                                                          0x20000000
#define LPIS_ACTRL_MRC_ACK_2_GPU_SUBCHIP_ACK_SHIFT                                                        31
#define LPIS_ACTRL_MRC_ACK_2_GPU_SUBCHIP_ACK_MASK                                                         0x80000000
#define LPIS_ACTRL_MRC_ACK_3                                      0x1f1c
#define LPIS_ACTRL_MRC_ACK_3_XRSE_ACK_SHIFT                                                               0
#define LPIS_ACTRL_MRC_ACK_3_XRSE_ACK_MASK                                                                0x00000001
#define LPIS_ACTRL_MRC_ACK_3_HSS1_USBDP_SUBSYS_ACK_SHIFT                                                  1
#define LPIS_ACTRL_MRC_ACK_3_HSS1_USBDP_SUBSYS_ACK_MASK                                                   0x00000002
#define LPIS_ACTRL_MRC_ACK_3_UFS_ACK_SHIFT                                                                2
#define LPIS_ACTRL_MRC_ACK_3_UFS_ACK_MASK                                                                 0x00000004
#define LPIS_ACTRL_MRC_ACK_3_HSS2_ACK_SHIFT                                                               3
#define LPIS_ACTRL_MRC_ACK_3_HSS2_ACK_MASK                                                                0x00000008
#define LPIS_ACTRL_MRC_ACK_3_DSI_ACK_SHIFT                                                                4
#define LPIS_ACTRL_MRC_ACK_3_DSI_ACK_MASK                                                                 0x00000010
#define LPIS_ACTRL_MRC_ACK_3_CSI_ACK_SHIFT                                                                5
#define LPIS_ACTRL_MRC_ACK_3_CSI_ACK_MASK                                                                 0x00000020
#define LPIS_ACTRL_MRC_ACK_3_MINIISP_ACK_SHIFT                                                            6
#define LPIS_ACTRL_MRC_ACK_3_MINIISP_ACK_MASK                                                             0x00000040
#define LPIS_ACTRL_MRC_ACK_3_AUDIO_SUBSYS_ACK_SHIFT                                                       7
#define LPIS_ACTRL_MRC_ACK_3_AUDIO_SUBSYS_ACK_MASK                                                        0x00000080
#define LPIS_ACTRL_MRC_ACK_3_SENSORHUB_ACK_SHIFT                                                          8
#define LPIS_ACTRL_MRC_ACK_3_SENSORHUB_ACK_MASK                                                           0x00000100
#define LPIS_ACTRL_MRC_ACK_3_XRDC_ACK_SHIFT                                                               9
#define LPIS_ACTRL_MRC_ACK_3_XRDC_ACK_MASK                                                                0x00000200
#define LPIS_ACTRL_MRC_ACK_3_SATELLITE_ACK_SHIFT                                                          10
#define LPIS_ACTRL_MRC_ACK_3_SATELLITE_ACK_MASK                                                           0x00000400
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU0_ACK_SHIFT                                                            11
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU0_ACK_MASK                                                             0x00000800
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU1_ACK_SHIFT                                                            12
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU1_ACK_MASK                                                             0x00001000
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU2_ACK_SHIFT                                                            13
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU2_ACK_MASK                                                             0x00002000
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU3_ACK_SHIFT                                                            14
#define LPIS_ACTRL_MRC_ACK_3_NPU_CU3_ACK_MASK                                                             0x00004000
#define LPIS_ACTRL_MRC_ACK_3_NPU_VDSP_ACK_SHIFT                                                           15
#define LPIS_ACTRL_MRC_ACK_3_NPU_VDSP_ACK_MASK                                                            0x00008000
#define LPIS_ACTRL_MRC_ACK_3_NPU_SUBSYS_ACK_SHIFT                                                         16
#define LPIS_ACTRL_MRC_ACK_3_NPU_SUBSYS_ACK_MASK                                                          0x00010000
#define LPIS_ACTRL_MRC_ACK_3_NPU_BELL_TOP_ACK_SHIFT                                                       17
#define LPIS_ACTRL_MRC_ACK_3_NPU_BELL_TOP_ACK_MASK                                                        0x00020000
#define LPIS_ACTRL_MRC_ACK_3_DDRA_ACK_SHIFT                                                               18
#define LPIS_ACTRL_MRC_ACK_3_DDRA_ACK_MASK                                                                0x00040000
#define LPIS_ACTRL_MRC_ACK_3_DDRB_ACK_SHIFT                                                               19
#define LPIS_ACTRL_MRC_ACK_3_DDRB_ACK_MASK                                                                0x00080000
#define LPIS_ACTRL_MRC_ACK_3_DDRC_ACK_SHIFT                                                               20
#define LPIS_ACTRL_MRC_ACK_3_DDRC_ACK_MASK                                                                0x00100000
#define LPIS_ACTRL_MRC_ACK_3_DDRD_ACK_SHIFT                                                               21
#define LPIS_ACTRL_MRC_ACK_3_DDRD_ACK_MASK                                                                0x00200000
#define LPIS_ACTRL_MRC_ACK_3_MM1_SUBSYS_ACK_SHIFT                                                         22
#define LPIS_ACTRL_MRC_ACK_3_MM1_SUBSYS_ACK_MASK                                                          0x00400000
#define LPIS_ACTRL_MRC_ACK_3_ISP_SUBSYS_ACK_SHIFT                                                         23
#define LPIS_ACTRL_MRC_ACK_3_ISP_SUBSYS_ACK_MASK                                                          0x00800000
#define LPIS_ACTRL_MRC_ACK_3_ISP_MCU_ACK_SHIFT                                                            24
#define LPIS_ACTRL_MRC_ACK_3_ISP_MCU_ACK_MASK                                                             0x01000000
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HDR_ACK_SHIFT                                                         25
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HDR_ACK_MASK                                                          0x02000000
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HRES0_ACK_SHIFT                                                       26
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HRES0_ACK_MASK                                                        0x04000000
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HRES1_ACK_SHIFT                                                       27
#define LPIS_ACTRL_MRC_ACK_3_ISP_FE_HRES1_ACK_MASK                                                        0x08000000
#define LPIS_ACTRL_MRC_ACK_3_ISP_PE_ACK_SHIFT                                                             28
#define LPIS_ACTRL_MRC_ACK_3_ISP_PE_ACK_MASK                                                              0x10000000
#define LPIS_ACTRL_MRC_ACK_3_ISP_CVE_LA_ACK_SHIFT                                                         29
#define LPIS_ACTRL_MRC_ACK_3_ISP_CVE_LA_ACK_MASK                                                          0x20000000
#define LPIS_ACTRL_MRC_ACK_3_MM2_SUBSYS_ACK_SHIFT                                                         30
#define LPIS_ACTRL_MRC_ACK_3_MM2_SUBSYS_ACK_MASK                                                          0x40000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0                                0x1f20
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE0_EN_SHIFT                                                     0
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE0_EN_MASK                                                      0x00000001
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE1_EN_SHIFT                                                     1
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE1_EN_MASK                                                      0x00000002
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE2_EN_SHIFT                                                     2
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE2_EN_MASK                                                      0x00000004
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE3_EN_SHIFT                                                     3
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE3_EN_MASK                                                      0x00000008
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE4_EN_SHIFT                                                     4
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE4_EN_MASK                                                      0x00000010
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE5_EN_SHIFT                                                     5
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE5_EN_MASK                                                      0x00000020
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE6_EN_SHIFT                                                     6
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE6_EN_MASK                                                      0x00000040
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE7_EN_SHIFT                                                     7
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE7_EN_MASK                                                      0x00000080
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE8_EN_SHIFT                                                     8
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE8_EN_MASK                                                      0x00000100
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE9_EN_SHIFT                                                     9
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CORE9_EN_MASK                                                      0x00000200
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CME0_EN_SHIFT                                                          10
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CME0_EN_MASK                                                           0x00000400
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CME1_EN_SHIFT                                                          11
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CME1_EN_MASK                                                           0x00000800
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE0_EN_SHIFT                                                        12
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE0_EN_MASK                                                         0x00001000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE1_EN_SHIFT                                                        13
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE1_EN_MASK                                                         0x00002000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE2_SLICE3_EN_SHIFT                                                 14
#define LPIS_ACTRL_MRC_REPAIR_EN_0_SLICE2_SLICE3_EN_MASK                                                  0x00004000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CLUSTER_NN_EN_SHIFT                                                16
#define LPIS_ACTRL_MRC_REPAIR_EN_0_CPU_CLUSTER_NN_EN_MASK                                                 0x00010000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE0_EN_SHIFT                                                17
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE0_EN_MASK                                                 0x00020000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE1_EN_SHIFT                                                18
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE1_EN_MASK                                                 0x00040000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE2_EN_SHIFT                                                19
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE2_EN_MASK                                                 0x00080000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE3_EN_SHIFT                                                20
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE3_EN_MASK                                                 0x00100000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE4_EN_SHIFT                                                21
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE4_EN_MASK                                                 0x00200000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE5_EN_SHIFT                                                22
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE5_EN_MASK                                                 0x00400000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE6_EN_SHIFT                                                23
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE6_EN_MASK                                                 0x00800000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE7_EN_SHIFT                                                24
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE7_EN_MASK                                                 0x01000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE8_EN_SHIFT                                                25
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE8_EN_MASK                                                 0x02000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE9_EN_SHIFT                                                26
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE9_EN_MASK                                                 0x04000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE10_EN_SHIFT                                               27
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE10_EN_MASK                                                0x08000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE11_EN_SHIFT                                               28
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE11_EN_MASK                                                0x10000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE12_EN_SHIFT                                               29
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE12_EN_MASK                                                0x20000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE13_EN_SHIFT                                               30
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE13_EN_MASK                                                0x40000000
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE14_EN_SHIFT                                               31
#define LPIS_ACTRL_MRC_REPAIR_EN_0_GPU_TILE_CORE14_EN_MASK                                                0x80000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1                                0x1f24
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_CORE_15_EN_SHIFT                                              0
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_CORE_15_EN_MASK                                               0x00000001
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_0_SHIFT                                               1
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_0_MASK                                                0x00000002
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_1_SHIFT                                               2
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_1_MASK                                                0x00000004
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_2_SHIFT                                               3
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_2_MASK                                                0x00000008
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_3_SHIFT                                               4
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_3_MASK                                                0x00000010
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_4_SHIFT                                               5
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_4_MASK                                                0x00000020
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_5_SHIFT                                               6
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_5_MASK                                                0x00000040
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_6_SHIFT                                               7
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_6_MASK                                                0x00000080
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_7_SHIFT                                               8
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_SE_W_EN_7_MASK                                                0x00000100
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU0_EN_SHIFT                                                 9
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU0_EN_MASK                                                  0x00000200
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU1_EN_SHIFT                                                 10
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU1_EN_MASK                                                  0x00000400
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU2_EN_SHIFT                                                 11
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU2_EN_MASK                                                  0x00000800
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU3_EN_SHIFT                                                 12
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU3_EN_MASK                                                  0x00001000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU4_EN_SHIFT                                                 13
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU4_EN_MASK                                                  0x00002000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU5_EN_SHIFT                                                 14
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU5_EN_MASK                                                  0x00004000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU6_EN_SHIFT                                                 15
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU6_EN_MASK                                                  0x00008000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU7_EN_SHIFT                                                 16
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU7_EN_MASK                                                  0x00010000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU8_EN_SHIFT                                                 17
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU8_EN_MASK                                                  0x00020000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU9_EN_SHIFT                                                 18
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU9_EN_MASK                                                  0x00040000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU10_EN_SHIFT                                                19
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU10_EN_MASK                                                 0x00080000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU11_EN_SHIFT                                                20
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU11_EN_MASK                                                 0x00100000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU12_EN_SHIFT                                                21
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU12_EN_MASK                                                 0x00200000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU13_EN_SHIFT                                                22
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU13_EN_MASK                                                 0x00400000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU14_EN_SHIFT                                                23
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU14_EN_MASK                                                 0x00800000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU15_EN_SHIFT                                                24
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_RTU15_EN_MASK                                                 0x01000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE0_EN_SHIFT                                                  25
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE0_EN_MASK                                                   0x02000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE1_EN_SHIFT                                                  26
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE1_EN_MASK                                                   0x04000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE2_EN_SHIFT                                                  27
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE2_EN_MASK                                                   0x08000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE3_EN_SHIFT                                                  28
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE3_EN_MASK                                                   0x10000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE4_EN_SHIFT                                                  29
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE4_EN_MASK                                                   0x20000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE5_EN_SHIFT                                                  30
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE5_EN_MASK                                                   0x40000000
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE6_EN_SHIFT                                                  31
#define LPIS_ACTRL_MRC_REPAIR_EN_1_GPU_TILE_NE6_EN_MASK                                                   0x80000000
#define LPIS_ACTRL_MRC_REPAIR_EN_2                                0x1f28
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_NE_7_EN_SHIFT                                                 0
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_NE_7_EN_MASK                                                  0x00000001
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_CG_EN_SHIFT                                                        1
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_CG_EN_MASK                                                         0x00000002
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_SUBSYS_EN_SHIFT                                                    2
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_SUBSYS_EN_MASK                                                     0x00000004
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_0_SHIFT                                              3
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_0_MASK                                               0x00000008
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_1_SHIFT                                              4
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_1_MASK                                               0x00000010
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_2_SHIFT                                              5
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_2_MASK                                               0x00000020
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_3_SHIFT                                              6
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_3_MASK                                               0x00000040
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_4_SHIFT                                              7
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_4_MASK                                               0x00000080
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_5_SHIFT                                              8
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_5_MASK                                               0x00000100
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_6_SHIFT                                              9
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_6_MASK                                               0x00000200
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_7_SHIFT                                              10
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_TILE_SE_WO_EN_7_MASK                                               0x00000400
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART1_EN_SHIFT                                                 15
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART1_EN_MASK                                                  0x00008000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART2_EN_SHIFT                                                 16
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART2_EN_MASK                                                  0x00010000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART3_EN_SHIFT                                                 17
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DPU_PART3_EN_MASK                                                  0x00020000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DISP_EN_SHIFT                                                      18
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_DISP_EN_MASK                                                       0x00040000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_VDEC_EN_SHIFT                                                      19
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_VDEC_EN_MASK                                                       0x00080000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_VEU_EN_SHIFT                                                       20
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM1_VEU_EN_MASK                                                        0x00100000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM2_VENC_EN_SHIFT                                                      21
#define LPIS_ACTRL_MRC_REPAIR_EN_2_MM2_VENC_EN_MASK                                                       0x00200000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_LPIS_SUBSYS_WRAP_LPCTRL_EN_SHIFT                                       22
#define LPIS_ACTRL_MRC_REPAIR_EN_2_LPIS_SUBSYS_WRAP_LPCTRL_EN_MASK                                        0x00400000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_LMS_EN_SHIFT                                                           23
#define LPIS_ACTRL_MRC_REPAIR_EN_2_LMS_EN_MASK                                                            0x00800000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_EN_SHIFT                26
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERI_SUBSYS_DCC_SYSMEM01_SYSMEME23_CPU_SUBCHIP_EN_MASK                 0x04000000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERIL_IOCP_EN_SHIFT                                                    28
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERIL_IOCP_EN_MASK                                                     0x10000000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERIR_IOCP_EN_SHIFT                                                    29
#define LPIS_ACTRL_MRC_REPAIR_EN_2_PERIR_IOCP_EN_MASK                                                     0x20000000
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_SUBCHIP_EN_SHIFT                                                   31
#define LPIS_ACTRL_MRC_REPAIR_EN_2_GPU_SUBCHIP_EN_MASK                                                    0x80000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3                                0x1f2c
#define LPIS_ACTRL_MRC_REPAIR_EN_3_XRSE_EN_SHIFT                                                          0
#define LPIS_ACTRL_MRC_REPAIR_EN_3_XRSE_EN_MASK                                                           0x00000001
#define LPIS_ACTRL_MRC_REPAIR_EN_3_HSS1_USBDP_SUBSYS_EN_SHIFT                                             1
#define LPIS_ACTRL_MRC_REPAIR_EN_3_HSS1_USBDP_SUBSYS_EN_MASK                                              0x00000002
#define LPIS_ACTRL_MRC_REPAIR_EN_3_UFS_EN_SHIFT                                                           2
#define LPIS_ACTRL_MRC_REPAIR_EN_3_UFS_EN_MASK                                                            0x00000004
#define LPIS_ACTRL_MRC_REPAIR_EN_3_HSS2_EN_SHIFT                                                          3
#define LPIS_ACTRL_MRC_REPAIR_EN_3_HSS2_EN_MASK                                                           0x00000008
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DSI_EN_SHIFT                                                           4
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DSI_EN_MASK                                                            0x00000010
#define LPIS_ACTRL_MRC_REPAIR_EN_3_CSI_EN_SHIFT                                                           5
#define LPIS_ACTRL_MRC_REPAIR_EN_3_CSI_EN_MASK                                                            0x00000020
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MINIISP_EN_SHIFT                                                       6
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MINIISP_EN_MASK                                                        0x00000040
#define LPIS_ACTRL_MRC_REPAIR_EN_3_AUDIO_SUBSYS_EN_SHIFT                                                  7
#define LPIS_ACTRL_MRC_REPAIR_EN_3_AUDIO_SUBSYS_EN_MASK                                                   0x00000080
#define LPIS_ACTRL_MRC_REPAIR_EN_3_SENSORHUB_EN_SHIFT                                                     8
#define LPIS_ACTRL_MRC_REPAIR_EN_3_SENSORHUB_EN_MASK                                                      0x00000100
#define LPIS_ACTRL_MRC_REPAIR_EN_3_XRDC_EN_SHIFT                                                          9
#define LPIS_ACTRL_MRC_REPAIR_EN_3_XRDC_EN_MASK                                                           0x00000200
#define LPIS_ACTRL_MRC_REPAIR_EN_3_SATELLITE_EN_SHIFT                                                     10
#define LPIS_ACTRL_MRC_REPAIR_EN_3_SATELLITE_EN_MASK                                                      0x00000400
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU0_EN_SHIFT                                                       11
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU0_EN_MASK                                                        0x00000800
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU1_EN_SHIFT                                                       12
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU1_EN_MASK                                                        0x00001000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU2_EN_SHIFT                                                       13
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU2_EN_MASK                                                        0x00002000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU3_EN_SHIFT                                                       14
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_CU3_EN_MASK                                                        0x00004000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_VDSP_EN_SHIFT                                                      15
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_VDSP_EN_MASK                                                       0x00008000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_SUBSYS_EN_SHIFT                                                    16
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_SUBSYS_EN_MASK                                                     0x00010000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_BELL_TOP_EN_SHIFT                                                  17
#define LPIS_ACTRL_MRC_REPAIR_EN_3_NPU_BELL_TOP_EN_MASK                                                   0x00020000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRA_EN_SHIFT                                                          18
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRA_EN_MASK                                                           0x00040000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRB_EN_SHIFT                                                          19
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRB_EN_MASK                                                           0x00080000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRC_EN_SHIFT                                                          20
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRC_EN_MASK                                                           0x00100000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRD_EN_SHIFT                                                          21
#define LPIS_ACTRL_MRC_REPAIR_EN_3_DDRD_EN_MASK                                                           0x00200000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MM1_SUBSYS_EN_SHIFT                                                    22
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MM1_SUBSYS_EN_MASK                                                     0x00400000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_SUBSYS_EN_SHIFT                                                    23
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_SUBSYS_EN_MASK                                                     0x00800000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_MCU_EN_SHIFT                                                       24
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_MCU_EN_MASK                                                        0x01000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HDR_EN_SHIFT                                                    25
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HDR_EN_MASK                                                     0x02000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HRES0_EN_SHIFT                                                  26
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HRES0_EN_MASK                                                   0x04000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HRES1_EN_SHIFT                                                  27
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_FE_HRES1_EN_MASK                                                   0x08000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_PE_EN_SHIFT                                                        28
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_PE_EN_MASK                                                         0x10000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_CVE_LA_EN_SHIFT                                                    29
#define LPIS_ACTRL_MRC_REPAIR_EN_3_ISP_CVE_LA_EN_MASK                                                     0x20000000
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MM2_SUBSYS_EN_SHIFT                                                    30
#define LPIS_ACTRL_MRC_REPAIR_EN_3_MM2_SUBSYS_EN_MASK                                                     0x40000000
#define LPIS_ACTRL_MRC_CFG_0                                      0x1f30
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE0_PARA_DIS_SHIFT                                                     0
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE0_PARA_DIS_MASK                                                      0x00000001
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE1_PARA_DIS_SHIFT                                                     1
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE1_PARA_DIS_MASK                                                      0x00000002
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE2_PARA_DIS_SHIFT                                                     2
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE2_PARA_DIS_MASK                                                      0x00000004
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE3_PARA_DIS_SHIFT                                                     3
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE3_PARA_DIS_MASK                                                      0x00000008
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE4_PARA_DIS_SHIFT                                                     4
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE4_PARA_DIS_MASK                                                      0x00000010
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE5_PARA_DIS_SHIFT                                                     5
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE5_PARA_DIS_MASK                                                      0x00000020
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE6_PARA_DIS_SHIFT                                                     6
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE6_PARA_DIS_MASK                                                      0x00000040
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE7_PARA_DIS_SHIFT                                                     7
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE7_PARA_DIS_MASK                                                      0x00000080
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE8_PARA_DIS_SHIFT                                                     8
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE8_PARA_DIS_MASK                                                      0x00000100
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE9_PARA_DIS_SHIFT                                                     9
#define LPIS_ACTRL_MRC_CFG_0_CPU_CORE9_PARA_DIS_MASK                                                      0x00000200
#define LPIS_ACTRL_MRC_CFG_0_CME0_PARA_DIS_SHIFT                                                          10
#define LPIS_ACTRL_MRC_CFG_0_CME0_PARA_DIS_MASK                                                           0x00000400
#define LPIS_ACTRL_MRC_CFG_0_CME1_PARA_DIS_SHIFT                                                          11
#define LPIS_ACTRL_MRC_CFG_0_CME1_PARA_DIS_MASK                                                           0x00000800
#define LPIS_ACTRL_MRC_CFG_0_SLICE0_PARA_DIS_SHIFT                                                        12
#define LPIS_ACTRL_MRC_CFG_0_SLICE0_PARA_DIS_MASK                                                         0x00001000
#define LPIS_ACTRL_MRC_CFG_0_SLICE1_PARA_DIS_SHIFT                                                        13
#define LPIS_ACTRL_MRC_CFG_0_SLICE1_PARA_DIS_MASK                                                         0x00002000
#define LPIS_ACTRL_MRC_CFG_0_SLICE2_SLICE3_PARA_DIS_SHIFT                                                 14
#define LPIS_ACTRL_MRC_CFG_0_SLICE2_SLICE3_PARA_DIS_MASK                                                  0x00004000
#define LPIS_ACTRL_MRC_CFG_0_CPU_CLUSTER_NN_PARA_DIS_SHIFT                                                16
#define LPIS_ACTRL_MRC_CFG_0_CPU_CLUSTER_NN_PARA_DIS_MASK                                                 0x00010000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE0_PARA_DIS_SHIFT                                                17
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE0_PARA_DIS_MASK                                                 0x00020000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE1_PARA_DIS_SHIFT                                                18
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE1_PARA_DIS_MASK                                                 0x00040000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE2_PARA_DIS_SHIFT                                                19
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE2_PARA_DIS_MASK                                                 0x00080000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE3_PARA_DIS_SHIFT                                                20
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE3_PARA_DIS_MASK                                                 0x00100000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE4_PARA_DIS_SHIFT                                                21
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE4_PARA_DIS_MASK                                                 0x00200000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE5_PARA_DIS_SHIFT                                                22
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE5_PARA_DIS_MASK                                                 0x00400000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE6_PARA_DIS_SHIFT                                                23
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE6_PARA_DIS_MASK                                                 0x00800000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE7_PARA_DIS_SHIFT                                                24
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE7_PARA_DIS_MASK                                                 0x01000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE8_PARA_DIS_SHIFT                                                25
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE8_PARA_DIS_MASK                                                 0x02000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE9_PARA_DIS_SHIFT                                                26
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE9_PARA_DIS_MASK                                                 0x04000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE10_PARA_DIS_SHIFT                                               27
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE10_PARA_DIS_MASK                                                0x08000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE11_PARA_DIS_SHIFT                                               28
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE11_PARA_DIS_MASK                                                0x10000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE12_PARA_DIS_SHIFT                                               29
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE12_PARA_DIS_MASK                                                0x20000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE13_PARA_DIS_SHIFT                                               30
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE13_PARA_DIS_MASK                                                0x40000000
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE14_PARA_DIS_SHIFT                                               31
#define LPIS_ACTRL_MRC_CFG_0_GPU_TILE_CORE14_PARA_DIS_MASK                                                0x80000000
#define LPIS_ACTRL_MRC_CFG_1                                      0x1f34
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_CORE_15_PARA_DIS_SHIFT                                              0
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_CORE_15_PARA_DIS_MASK                                               0x00000001
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_0_SHIFT                                               1
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_0_MASK                                                0x00000002
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_1_SHIFT                                               2
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_1_MASK                                                0x00000004
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_2_SHIFT                                               3
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_2_MASK                                                0x00000008
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_3_SHIFT                                               4
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_3_MASK                                                0x00000010
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_4_SHIFT                                               5
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_4_MASK                                                0x00000020
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_5_SHIFT                                               6
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_5_MASK                                                0x00000040
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_6_SHIFT                                               7
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_6_MASK                                                0x00000080
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_7_SHIFT                                               8
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_SE_W_PARA_DIS_7_MASK                                                0x00000100
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU0_PARA_DIS_SHIFT                                                 9
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU0_PARA_DIS_MASK                                                  0x00000200
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU1_PARA_DIS_SHIFT                                                 10
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU1_PARA_DIS_MASK                                                  0x00000400
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU2_PARA_DIS_SHIFT                                                 11
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU2_PARA_DIS_MASK                                                  0x00000800
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU3_PARA_DIS_SHIFT                                                 12
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU3_PARA_DIS_MASK                                                  0x00001000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU4_PARA_DIS_SHIFT                                                 13
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU4_PARA_DIS_MASK                                                  0x00002000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU5_PARA_DIS_SHIFT                                                 14
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU5_PARA_DIS_MASK                                                  0x00004000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU6_PARA_DIS_SHIFT                                                 15
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU6_PARA_DIS_MASK                                                  0x00008000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU7_PARA_DIS_SHIFT                                                 16
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU7_PARA_DIS_MASK                                                  0x00010000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU8_PARA_DIS_SHIFT                                                 17
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU8_PARA_DIS_MASK                                                  0x00020000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU9_PARA_DIS_SHIFT                                                 18
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU9_PARA_DIS_MASK                                                  0x00040000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU10_PARA_DIS_SHIFT                                                19
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU10_PARA_DIS_MASK                                                 0x00080000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU11_PARA_DIS_SHIFT                                                20
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU11_PARA_DIS_MASK                                                 0x00100000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU12_PARA_DIS_SHIFT                                                21
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU12_PARA_DIS_MASK                                                 0x00200000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU13_PARA_DIS_SHIFT                                                22
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU13_PARA_DIS_MASK                                                 0x00400000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU14_PARA_DIS_SHIFT                                                23
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU14_PARA_DIS_MASK                                                 0x00800000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU15_PARA_DIS_SHIFT                                                24
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_RTU15_PARA_DIS_MASK                                                 0x01000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE0_PARA_DIS_SHIFT                                                  25
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE0_PARA_DIS_MASK                                                   0x02000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE1_PARA_DIS_SHIFT                                                  26
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE1_PARA_DIS_MASK                                                   0x04000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE2_PARA_DIS_SHIFT                                                  27
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE2_PARA_DIS_MASK                                                   0x08000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE3_PARA_DIS_SHIFT                                                  28
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE3_PARA_DIS_MASK                                                   0x10000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE4_PARA_DIS_SHIFT                                                  29
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE4_PARA_DIS_MASK                                                   0x20000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE5_PARA_DIS_SHIFT                                                  30
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE5_PARA_DIS_MASK                                                   0x40000000
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE6_PARA_DIS_SHIFT                                                  31
#define LPIS_ACTRL_MRC_CFG_1_GPU_TILE_NE6_PARA_DIS_MASK                                                   0x80000000
#define LPIS_ACTRL_MRC_CFG_2                                      0x1f38
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_NE_7_PARA_DIS_SHIFT                                                 0
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_NE_7_PARA_DIS_MASK                                                  0x00000001
#define LPIS_ACTRL_MRC_CFG_2_GPU_CG_PARA_DIS_SHIFT                                                        1
#define LPIS_ACTRL_MRC_CFG_2_GPU_CG_PARA_DIS_MASK                                                         0x00000002
#define LPIS_ACTRL_MRC_CFG_2_GPU_SUBSYS_PARA_DIS_SHIFT                                                    2
#define LPIS_ACTRL_MRC_CFG_2_GPU_SUBSYS_PARA_DIS_MASK                                                     0x00000004
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_0_SHIFT                                              3
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_0_MASK                                               0x00000008
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_1_SHIFT                                              4
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_1_MASK                                               0x00000010
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_2_SHIFT                                              5
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_2_MASK                                               0x00000020
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_3_SHIFT                                              6
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_3_MASK                                               0x00000040
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_4_SHIFT                                              7
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_4_MASK                                               0x00000080
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_5_SHIFT                                              8
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_5_MASK                                               0x00000100
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_6_SHIFT                                              9
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_6_MASK                                               0x00000200
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_7_SHIFT                                              10
#define LPIS_ACTRL_MRC_CFG_2_GPU_TILE_SE_WO_PARA_DIS_7_MASK                                               0x00000400
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART1_PARA_DIS_SHIFT                                                 15
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART1_PARA_DIS_MASK                                                  0x00008000
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART2_PARA_DIS_SHIFT                                                 16
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART2_PARA_DIS_MASK                                                  0x00010000
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART3_PARA_DIS_SHIFT                                                 17
#define LPIS_ACTRL_MRC_CFG_2_MM1_DPU_PART3_PARA_DIS_MASK                                                  0x00020000
#define LPIS_ACTRL_MRC_CFG_2_MM1_DISP_PARA_DIS_SHIFT                                                      18
#define LPIS_ACTRL_MRC_CFG_2_MM1_DISP_PARA_DIS_MASK                                                       0x00040000
#define LPIS_ACTRL_MRC_CFG_2_MM1_VDEC_PARA_DIS_SHIFT                                                      19
#define LPIS_ACTRL_MRC_CFG_2_MM1_VDEC_PARA_DIS_MASK                                                       0x00080000
#define LPIS_ACTRL_MRC_CFG_2_MM1_VEU_PARA_DIS_SHIFT                                                       20
#define LPIS_ACTRL_MRC_CFG_2_MM1_VEU_PARA_DIS_MASK                                                        0x00100000
#define LPIS_ACTRL_MRC_CFG_2_MM2_VENC_PARA_DIS_SHIFT                                                      21
#define LPIS_ACTRL_MRC_CFG_2_MM2_VENC_PARA_DIS_MASK                                                       0x00200000
#define LPIS_ACTRL_UART_MUX_SEL0                                  0x1f3c
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C7_MUX_SEL_SHIFT                                                    0
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C7_MUX_SEL_MASK                                                     0x0000001f
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C6_MUX_SEL_SHIFT                                                    5
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C6_MUX_SEL_MASK                                                     0x000003e0
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C5_MUX_SEL_SHIFT                                                    10
#define LPIS_ACTRL_UART_MUX_SEL0_UART_C5_MUX_SEL_MASK                                                     0x00007c00
#define LPIS_ACTRL_UART_MUX_SEL1                                  0x1f40
#define LPIS_ACTRL_UART_MUX_SEL1_UART_C13_MUX_SEL_SHIFT                                                   0
#define LPIS_ACTRL_UART_MUX_SEL1_UART_C13_MUX_SEL_MASK                                                    0x00000007
#define LPIS_ACTRL_UART_MUX_SEL1_PERI_2_LPIS_UART_C13_MUX_SEL_SHIFT                                       3
#define LPIS_ACTRL_UART_MUX_SEL1_PERI_2_LPIS_UART_C13_MUX_SEL_MASK                                        0x000000f8
#define LPIS_ACTRL_UART_MUX_SEL1_UART_C14_MUX_SEL_SHIFT                                                   8
#define LPIS_ACTRL_UART_MUX_SEL1_UART_C14_MUX_SEL_MASK                                                    0x00000700
#define LPIS_ACTRL_UART_MUX_SEL1_PERI_2_LPIS_UART_C14_MUX_SEL_SHIFT                                       11
#define LPIS_ACTRL_UART_MUX_SEL1_PERI_2_LPIS_UART_C14_MUX_SEL_MASK                                        0x0000f800
#define LPIS_ACTRL_UHA_MEM_SD                                     0x1f44
#define LPIS_ACTRL_UHA_MEM_SD_LPIS2UHA_RET_DMEM_SD_SHIFT                                                  0
#define LPIS_ACTRL_UHA_MEM_SD_LPIS2UHA_RET_DMEM_SD_MASK                                                   0x00000001
#define LPIS_ACTRL_UHA_MEM_SD_LPIS2UHA_RET_TMEM_SD_SHIFT                                                  1
#define LPIS_ACTRL_UHA_MEM_SD_LPIS2UHA_RET_TMEM_SD_MASK                                                   0x00000002
#define LPIS_ACTRL_SH_DFX_DUMP_GATHER_DONE                        0x1f98
#define LPIS_ACTRL_SH_DFX_SYS_STATUS                              0x1f9c
#define LPIS_ACTRL_SH_LP_CTRL                                     0x2000
#define LPIS_ACTRL_SH_LP_CTRL_SC_SH_ISO_EN_SHIFT                                                          0
#define LPIS_ACTRL_SH_LP_CTRL_SC_SH_ISO_EN_MASK                                                           0x00000001
#define LPIS_ACTRL_SH_LP_CTRL_SC_SH_MTCMOS_EN_SHIFT                                                       1
#define LPIS_ACTRL_SH_LP_CTRL_SC_SH_MTCMOS_EN_MASK                                                        0x00000002
#define LPIS_ACTRL_SH_MEM_SD                                      0x2004
#define LPIS_ACTRL_SH_MEM_SD_SC_SH_MEM_SD_SHIFT                                                           0
#define LPIS_ACTRL_SH_MEM_SD_SC_SH_MEM_SD_MASK                                                            0x00000001
#define LPIS_ACTRL_SH_MEM_SD_SC_SH_RET_MEM_SD_SHIFT                                                       1
#define LPIS_ACTRL_SH_MEM_SD_SC_SH_RET_MEM_SD_MASK                                                        0x0000003e
#define LPIS_ACTRL_SH_MEM_DS                                      0x2008
#define LPIS_ACTRL_SH_MEM_DS_SC_SH_MEM_DS_SHIFT                                                           0
#define LPIS_ACTRL_SH_MEM_DS_SC_SH_MEM_DS_MASK                                                            0x00000001
#define LPIS_ACTRL_SH_MEM_DS_SC_SH_RET_MEM_DS_SHIFT                                                       1
#define LPIS_ACTRL_SH_MEM_DS_SC_SH_RET_MEM_DS_MASK                                                        0x0000003e
#define LPIS_ACTRL_SH_LP_MEM_ACK                                  0x200c
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MEM_DS_ACK_SHIFT                                                      0
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MEM_DS_ACK_MASK                                                       0x00000001
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_RET_MEM_DS_ACK_SHIFT                                                  1
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_RET_MEM_DS_ACK_MASK                                                   0x0000003e
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MEM_SD_ACK_SHIFT                                                      8
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MEM_SD_ACK_MASK                                                       0x00000100
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_RET_MEM_SD_ACK_SHIFT                                                  9
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_RET_MEM_SD_ACK_MASK                                                   0x00003e00
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MTCMOS_ACK_SHIFT                                                      16
#define LPIS_ACTRL_SH_LP_MEM_ACK_SH_MTCMOS_ACK_MASK                                                       0x00010000
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_DDR_RET                       0x2010
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_DDR_RET_SC_XCTRL_DDR_RET_MEM_SD_SHIFT                                 0
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_DDR_RET_SC_XCTRL_DDR_RET_MEM_SD_MASK                                  0x00000001
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_DDR_RET_SC_XCTRL_DDR_RET_MEM_DS_SHIFT                                 1
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_DDR_RET_SC_XCTRL_DDR_RET_MEM_DS_MASK                                  0x00000002
#define LPIS_ACTRL_MEM_STATUS_XCTRL_DDR_RET                       0x2014
#define LPIS_ACTRL_MEM_STATUS_XCTRL_DDR_RET_XCTRL_DDR_RET_MEM_SD_ACK_SHIFT                                0
#define LPIS_ACTRL_MEM_STATUS_XCTRL_DDR_RET_XCTRL_DDR_RET_MEM_SD_ACK_MASK                                 0x00000001
#define LPIS_ACTRL_MEM_STATUS_XCTRL_DDR_RET_XCTRL_DDR_RET_MEM_DS_ACK_SHIFT                                1
#define LPIS_ACTRL_MEM_STATUS_XCTRL_DDR_RET_XCTRL_DDR_RET_MEM_DS_ACK_MASK                                 0x00000002
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_CPU_RET                       0x2018
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_CPU_RET_SC_XCTRL_CPU_RET_MEM_SD_SHIFT                                 0
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_CPU_RET_SC_XCTRL_CPU_RET_MEM_SD_MASK                                  0x00000001
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_CPU_RET_SC_XCTRL_CPU_RET_MEM_DS_SHIFT                                 1
#define LPIS_ACTRL_MEM_LPCTRL_XCTRL_CPU_RET_SC_XCTRL_CPU_RET_MEM_DS_MASK                                  0x00000002
#define LPIS_ACTRL_MEM_STATUS_XCTRL_CPU_RET                       0x201c
#define LPIS_ACTRL_MEM_STATUS_XCTRL_CPU_RET_XCTRL_CPU_RET_MEM_SD_ACK_SHIFT                                0
#define LPIS_ACTRL_MEM_STATUS_XCTRL_CPU_RET_XCTRL_CPU_RET_MEM_SD_ACK_MASK                                 0x00000001
#define LPIS_ACTRL_MEM_STATUS_XCTRL_CPU_RET_XCTRL_CPU_RET_MEM_DS_ACK_SHIFT                                1
#define LPIS_ACTRL_MEM_STATUS_XCTRL_CPU_RET_XCTRL_CPU_RET_MEM_DS_ACK_MASK                                 0x00000002
#define LPIS_ACTRL_SH_STATUS                                      0x2020
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG                   0x2100
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_MST_AUTOGATE_BYP_SHIFT                 0
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_MST_AUTOGATE_BYP_MASK                  0x00000001
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_SLV_OST_ZERO_FORCE_SHIFT               2
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_SLV_OST_ZERO_FORCE_MASK                0x00000004
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_SLV_AUTOGATE_BYP_SHIFT                 3
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_CFG_LPIS2BROADCAST_NDB_SLV_AUTOGATE_BYP_MASK                  0x00000008
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST                    0x2104
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_MST_BUSY_SHIFT                          1
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_MST_BUSY_MASK                           0x00000002
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_SLV_BUSY_SHIFT                          2
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_SLV_BUSY_MASK                           0x00000004
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_MST_DFX_SHIFT                           3
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_MST_DFX_MASK                            0x000000f8
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_SLV_DFX_SHIFT                           8
#define LPIS_ACTRL_LPIS2BROADCAST_NDB_ASYNC_ST_LPIS2BROADCAST_NDB_SLV_DFX_MASK                            0x00001f00
#define LPIS_ACTRL_STRONGBOX_SEC_IO                               0x2118
#define LPIS_ACTRL_STRONGBOX_SEC_IO_STRONGBOX_SEC_IO_SHIFT                                                0
#define LPIS_ACTRL_STRONGBOX_SEC_IO_STRONGBOX_SEC_IO_MASK                                                 0x00000001
#define LPIS_ACTRL_STRONGBOX_SEC_IO_STRONGBOX_SEC_IO_LOCK_SHIFT                                           1
#define LPIS_ACTRL_STRONGBOX_SEC_IO_STRONGBOX_SEC_IO_LOCK_MASK                                            0x00000002
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_L                       0x211c
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_L_INTR_IPC_S_WAKEUP_MASK_L_SHIFT                                0
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_L_INTR_IPC_S_WAKEUP_MASK_L_MASK                                 0x0000ffff
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_H                       0x2120
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_H_INTR_IPC_S_WAKEUP_MASK_H_SHIFT                                0
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_H_INTR_IPC_S_WAKEUP_MASK_H_MASK                                 0x0000ffff
#define LPIS_ACTRL_INTR_IPC_S_WAKEUP_MASK_ST                      0x2124
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER                             0x21a0
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_B_CH_IDLE_SHIFT                                                0
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_B_CH_IDLE_MASK                                                 0x00000001
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_R_CH_IDLE_SHIFT                                                1
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_R_CH_IDLE_MASK                                                 0x00000002
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_RCH_OCLK_LP_REQ_SHIFT                                          2
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_RCH_OCLK_LP_REQ_MASK                                           0x00000004
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_RCH_LP_REQ_SHIFT                                               3
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_RCH_LP_REQ_MASK                                                0x00000008
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_BCH_OCLK_LP_REQ_SHIFT                                          4
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_BCH_OCLK_LP_REQ_MASK                                           0x00000010
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_BCH_LP_REQ_SHIFT                                               5
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_BCH_LP_REQ_MASK                                                0x00000020
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_WCH_OCLK_LP_REQ_SHIFT                                          6
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_WCH_OCLK_LP_REQ_MASK                                           0x00000040
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_WCH_LP_REQ_SHIFT                                               7
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_WCH_LP_REQ_MASK                                                0x00000080
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_AWCH_OCLK_LP_REQ_SHIFT                                         8
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_AWCH_OCLK_LP_REQ_MASK                                          0x00000100
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_AWCH_LP_REQ_SHIFT                                              9
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_AWCH_LP_REQ_MASK                                               0x00000200
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_ARCH_OCLK_LP_REQ_SHIFT                                         10
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_ARCH_OCLK_LP_REQ_MASK                                          0x00000400
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_ARCH_LP_REQ_SHIFT                                              11
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_MXIF_ARCH_LP_REQ_MASK                                               0x00000800
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_SBIU_LP_REQ_SHIFT                                                   12
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_SBIU_LP_REQ_MASK                                                    0x00001000
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_DMAC_LP_REQ_SHIFT                                                   13
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_DMAC_LP_REQ_MASK                                                    0x00002000
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_CH_LP_REQ_SHIFT                                                     14
#define LPIS_ACTRL_LPIS_DMAC_LOWPOWER_CH_LP_REQ_MASK                                                      0x003fc000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_CH_NUM                         0x21a4
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_CH_NUM_DEBUG_CH_NUM_I_SHIFT                                            0
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_CH_NUM_DEBUG_CH_NUM_I_MASK                                             0x00000007
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0                              0x21a8
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_CH_RD_ARB_REQ_M1_SHIFT                                         0
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_CH_RD_ARB_REQ_M1_MASK                                          0x000000ff
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_CH_WR_ARB_REQ_M1_SHIFT                                         8
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_CH_WR_ARB_REQ_M1_MASK                                          0x0000ff00
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_GRANT_INDEX_AW_CH_M1_SHIFT                                     16
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_GRANT_INDEX_AW_CH_M1_MASK                                      0x001f0000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_GRANT_INDEX_AR_CH_M1_SHIFT                                     21
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_0_DEBUG_GRANT_INDEX_AR_CH_M1_MASK                                      0x03e00000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1                              0x21ac
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_EN_SHIFT                                                    0
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_EN_MASK                                                     0x000000ff
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SUSPENDED_SHIFT                                             8
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SUSPENDED_MASK                                              0x00000100
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_ABORTED_SHIFT                                               9
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_ABORTED_MASK                                                0x00000200
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SHADOWREG_OR_LLI_INVALID_ERR_SHIFT                          10
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SHADOWREG_OR_LLI_INVALID_ERR_MASK                           0x00000400
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_IS_IN_STR_SHIFT                                         11
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_IS_IN_STR_MASK                                          0x00000800
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_IS_IN_STR_SHIFT                                         12
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_IS_IN_STR_MASK                                          0x00001000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_TRANS_REQ_SHIFT                                         13
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_TRANS_REQ_MASK                                          0x00002000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_TRANS_REQ_SHIFT                                         14
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_TRANS_REQ_MASK                                          0x00004000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DMA_TFR_DONE_SHIFT                                          15
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DMA_TFR_DONE_MASK                                           0x00008000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_TRANS_DONE_SHIFT                                        16
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_TRANS_DONE_MASK                                         0x00010000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_TRANS_DONE_SHIFT                                        17
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_TRANS_DONE_MASK                                         0x00020000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_BLK_TFR_DONE_SHIFT                                          18
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_BLK_TFR_DONE_MASK                                           0x00040000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_BLK_TFR_DONE_SHIFT                                      19
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_DST_BLK_TFR_DONE_MASK                                       0x00080000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_BLK_TFR_DONE_SHIFT                                      20
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_SRC_BLK_TFR_DONE_MASK                                       0x00100000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_LLI_RD_REQ_M1_SHIFT                                         21
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_1_DEBUG_CH_LLI_RD_REQ_M1_MASK                                          0x1fe00000
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_2                              0x21b0
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_2_DMAC_BUSY_SHIFT                                                      0
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_2_DMAC_BUSY_MASK                                                       0x00000001
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_2_DMAC_SLVIF_BUSY_SHIFT                                                1
#define LPIS_ACTRL_LPIS_DMAC_DEBUG_2_DMAC_SLVIF_BUSY_MASK                                                 0x00000002
#define LPIS_ACTRL_SH_AITP_MEM_CTRL                               0x21b4
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SH_AITP_MEM_DS_ACK_SHIFT                                              0
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SH_AITP_MEM_DS_ACK_MASK                                               0x00000001
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SH_AITP_MEM_SD_ACK_SHIFT                                              1
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SH_AITP_MEM_SD_ACK_MASK                                               0x00000002
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SC_SH_AITP_MEM_DS_SHIFT                                               2
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SC_SH_AITP_MEM_DS_MASK                                                0x00000004
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SC_SH_AITP_MEM_SD_SHIFT                                               3
#define LPIS_ACTRL_SH_AITP_MEM_CTRL_SC_SH_AITP_MEM_SD_MASK                                                0x00000008
#define LPIS_ACTRL_DBG_CTRL                                       0x2200
#define LPIS_ACTRL_DBG_CTRL_DBG_CTRL_SW_SHIFT                                                             0
#define LPIS_ACTRL_DBG_CTRL_DBG_CTRL_SW_MASK                                                              0x7fffffff
#define LPIS_ACTRL_DBG_CTRL_DBG_CTRL_SW_LOCK_SHIFT                                                        31
#define LPIS_ACTRL_DBG_CTRL_DBG_CTRL_SW_LOCK_MASK                                                         0x80000000
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_0                         0x2204
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_0_FAIL_PMID_LPIS_APB_SHIFT                                        0
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_0_FAIL_PMID_LPIS_APB_MASK                                         0x000000ff
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_0_PERROR_LPIS_APB_SHIFT                                           8
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_0_PERROR_LPIS_APB_MASK                                            0x00000100
#define LPIS_ACTRL_NSFW_LPIS_APB_RESULT_1                         0x2208
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_0                          0x220c
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_0_FAIL_PMID_LMS_APB_SHIFT                                          0
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_0_FAIL_PMID_LMS_APB_MASK                                           0x000000ff
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_0_PERROR_LMS_APB_SHIFT                                             8
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_0_PERROR_LMS_APB_MASK                                              0x00000100
#define LPIS_ACTRL_NSFW_LMS_APB_RESULT_1                          0x2210
#define LPIS_ACTRL_NSFW_LPIS_CLEAR                                0x2214
#define LPIS_ACTRL_NSFW_LPIS_CLEAR_NSFW_LPIS_APB_CLEAR_SHIFT                                              0
#define LPIS_ACTRL_NSFW_LPIS_CLEAR_NSFW_LMS_APB_CLEAR_SHIFT                                               1
#define LPIS_ACTRL_XRSE_STATE                                     0x2280
#define LPIS_ACTRL_XRSE_STATE_XRSE_BUSY_SHIFT                                                             0
#define LPIS_ACTRL_XRSE_STATE_XRSE_BUSY_MASK                                                              0x00000001
#define LPIS_ACTRL_XRSE_STATE_XRSE_E100_CORE0PPUHWSTAT_SHIFT                                              1
#define LPIS_ACTRL_XRSE_STATE_XRSE_E100_CORE0PPUHWSTAT_MASK                                               0x00000ffe
#define LPIS_ACTRL_XRSE_STATE_XRSE_E100_CLUSTERPPUHWSTAT_SHIFT                                            12
#define LPIS_ACTRL_XRSE_STATE_XRSE_E100_CLUSTERPPUHWSTAT_MASK                                             0x7ffff000
#define LPIS_ACTRL_DFXMISC_TESTPIN_SEL_CFG                        0x2300
#define LPIS_ACTRL_DFXMISC_TESTPIN_SEL_CFG_DFXMISC_TESTPIN_SEL_CFG_SHIFT                                  0
#define LPIS_ACTRL_DFXMISC_TESTPIN_SEL_CFG_DFXMISC_TESTPIN_SEL_CFG_MASK                                   0x0000003f
#define LPIS_ACTRL_TESTPIN_HD_MODE_OVERRIDE                       0x2304
#define LPIS_ACTRL_TESTPIN_HD_MODE_OVERRIDE_TESTPIN_HD_MODE_OVERRIDE_SHIFT                                0
#define LPIS_ACTRL_TESTPIN_HD_MODE_OVERRIDE_TESTPIN_HD_MODE_OVERRIDE_MASK                                 0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S                           0x248c
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_72_MASK_EN_SHIFT                                    0
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_72_MASK_EN_MASK                                     0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_73_MASK_EN_SHIFT                                    1
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_73_MASK_EN_MASK                                     0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_74_MASK_EN_SHIFT                                    2
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_S_INTR_TO_LPMCU_74_MASK_EN_MASK                                     0x00000004
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S                    0x2490
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_72_MASK_STATUS_SHIFT                         0
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_72_MASK_STATUS_MASK                          0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_73_MASK_STATUS_SHIFT                         1
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_73_MASK_STATUS_MASK                          0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_74_MASK_STATUS_SHIFT                         2
#define LPIS_ACTRL_INTR_TO_LPMCU_MASK_STATUS_S_INTR_TO_LPMCU_74_MASK_STATUS_MASK                          0x00000004
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S                     0x2494
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_72_RAW_STATUS_SHIFT                           0
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_72_RAW_STATUS_MASK                            0x00000001
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_73_RAW_STATUS_SHIFT                           1
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_73_RAW_STATUS_MASK                            0x00000002
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_74_RAW_STATUS_SHIFT                           2
#define LPIS_ACTRL_INTR_TO_LPMCU_RAW_STATUS_S_INTR_TO_LPMCU_74_RAW_STATUS_MASK                            0x00000004
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK                   0x2498
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK_INTR_MERGE_TO_LPMCU_169_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK_INTR_MERGE_TO_LPMCU_169_MASK_EN_MASK                      0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK_STATUS            0x249c
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK_STATUS_INTR_MERGE_TO_LPMCU_169_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_MASK_STATUS_INTR_MERGE_TO_LPMCU_169_MASK_STATUS_MASK           0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_RAW_STATUS             0x24a0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_RAW_STATUS_INTR_MERGE_TO_LPMCU_169_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_169_RAW_STATUS_INTR_MERGE_TO_LPMCU_169_RAW_STATUS_MASK             0x0000003f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK                   0x24a4
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK_INTR_MERGE_TO_LPMCU_181_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK_INTR_MERGE_TO_LPMCU_181_MASK_EN_MASK                      0x00007fff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK_STATUS            0x24a8
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK_STATUS_INTR_MERGE_TO_LPMCU_181_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_MASK_STATUS_INTR_MERGE_TO_LPMCU_181_MASK_STATUS_MASK           0x00007fff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_RAW_STATUS             0x24ac
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_RAW_STATUS_INTR_MERGE_TO_LPMCU_181_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_181_RAW_STATUS_INTR_MERGE_TO_LPMCU_181_RAW_STATUS_MASK             0x00007fff
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK                   0x24b0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK_INTR_MERGE_TO_LPMCU_201_MASK_EN_SHIFT                     0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK_INTR_MERGE_TO_LPMCU_201_MASK_EN_MASK                      0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK_STATUS            0x24b4
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK_STATUS_INTR_MERGE_TO_LPMCU_201_MASK_STATUS_SHIFT          0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_MASK_STATUS_INTR_MERGE_TO_LPMCU_201_MASK_STATUS_MASK           0x0000007f
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_RAW_STATUS             0x24b8
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_RAW_STATUS_INTR_MERGE_TO_LPMCU_201_RAW_STATUS_SHIFT            0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_201_RAW_STATUS_INTR_MERGE_TO_LPMCU_201_RAW_STATUS_MASK             0x0000007f
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK                      0x24bc
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK_INTR_TO_SENSORHUB_74_MASK_EN_SHIFT                           0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK_INTR_TO_SENSORHUB_74_MASK_EN_MASK                            0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK_STATUS               0x24c0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK_STATUS_INTR_TO_SENSORHUB_74_MASK_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_MASK_STATUS_INTR_TO_SENSORHUB_74_MASK_STATUS_MASK                 0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_RAW_STATUS                0x24c4
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_RAW_STATUS_INTR_TO_SENSORHUB_74_RAW_STATUS_SHIFT                  0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_74_RAW_STATUS_INTR_TO_SENSORHUB_74_RAW_STATUS_MASK                   0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK                      0x24c8
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK_INTR_TO_SENSORHUB_75_MASK_EN_SHIFT                           0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK_INTR_TO_SENSORHUB_75_MASK_EN_MASK                            0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK_STATUS               0x24cc
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK_STATUS_INTR_TO_SENSORHUB_75_MASK_STATUS_SHIFT                0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_MASK_STATUS_INTR_TO_SENSORHUB_75_MASK_STATUS_MASK                 0x00000001
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_RAW_STATUS                0x24d0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_RAW_STATUS_INTR_TO_SENSORHUB_75_RAW_STATUS_SHIFT                  0
#define LPIS_ACTRL_INTR_TO_SENSORHUB_75_RAW_STATUS_INTR_TO_SENSORHUB_75_RAW_STATUS_MASK                   0x00000001
#define LPIS_ACTRL_TIMESTAMP_INTR_THRESHOLD_LOW                   0x24d4
#define LPIS_ACTRL_TIMESTAMP_INTR_THRESHOLD_HIGH                  0x24d8
#define LPIS_ACTRL_TIMESTAMP_INTR_THRESHOLD_HIGH_TIMESTAMP_INTR_THRESHOLD_HIGH_SHIFT                      0
#define LPIS_ACTRL_TIMESTAMP_INTR_THRESHOLD_HIGH_TIMESTAMP_INTR_THRESHOLD_HIGH_MASK                       0x7fffffff
#define LPIS_ACTRL_TIMESTAMP_INTR_THRESHOLD_HIGH_TIMESTAMP_THRESHOLD_CONFIGURE_DONE_SHIFT                 31
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS                     0x24dc
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_SH_MASK_STATUS_SHIFT                         0
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_SH_MASK_STATUS_MASK                          0x00000001
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_LPMCU_MASK_STATUS_SHIFT                      1
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_LPMCU_MASK_STATUS_MASK                       0x00000002
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_WKUP_MASK_STATUS_SHIFT                       2
#define LPIS_ACTRL_INTR_TIMESTAMP_MASK_STATUS_INTR_TIMESTAMP_WKUP_MASK_STATUS_MASK                        0x00000004
#define LPIS_ACTRL_INTR_TIMESTAMP_RAW_STATUS                      0x24e0
#define LPIS_ACTRL_INTR_TIMESTAMP_RAW_STATUS_INTR_TIMESTAMP_RAW_STATUS_SHIFT                              0
#define LPIS_ACTRL_INTR_TIMESTAMP_RAW_STATUS_INTR_TIMESTAMP_RAW_STATUS_MASK                               0x00000001
#define LPIS_ACTRL_VERSION_REG                                    0x3ffc

#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_0  0x2470
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_1  0x2474
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_2  0x2478
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_3  0x247c
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_4  0x2480
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_5  0x2484
#define INTR_MERGE_TO_LPMCU_96_RAW_STATUS_BASE_6  0x2488

#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_96_RAW_STATUS_1(base)            base + 0x00

#define SC_RSV_NS_BASE_0   0x1fa0
#define SC_RSV_NS_BASE_1   0x1fa4
#define SC_RSV_NS_BASE_2   0x1fa8
#define SC_RSV_NS_BASE_3   0x1fac
#define SC_RSV_NS_BASE_4   0x1fb0
#define SC_RSV_NS_BASE_5   0x1fb4
#define SC_RSV_NS_BASE_6   0x1fb8
#define SC_RSV_NS_BASE_7   0x1fbc
#define SC_RSV_NS_BASE_8   0x1fc0
#define SC_RSV_NS_BASE_9   0x1fc4
#define SC_RSV_NS_BASE_10  0x1fc8
#define SC_RSV_NS_BASE_11  0x1fcc
#define SC_RSV_NS_BASE_12  0x1fd0
#define SC_RSV_NS_BASE_13  0x1fd4
#define SC_RSV_NS_BASE_14  0x1fd8
#define SC_RSV_NS_BASE_15  0x1fdc
#define SC_RSV_NS_BASE_16  0x1fe0
#define SC_RSV_NS_BASE_17  0x1fe4
#define SC_RSV_NS_BASE_18  0x1fe8
#define SC_RSV_NS_BASE_19  0x1fec
#define SC_RSV_NS_BASE_20  0x1ff0
#define SC_RSV_NS_BASE_21  0x1ff4
#define SC_RSV_NS_BASE_22  0x1ff8
#define SC_RSV_NS_BASE_23  0x1ffc

#define LPIS_ACTRL_SC_RSV_NS_4(base)            base + 0x00
#define LPIS_ACTRL_SC_RSV_NS_4_SC_RSV_NS_4_SHIFT 0
#define LPIS_ACTRL_SC_RSV_NS_4_SC_RSV_NS_4_MASK  0x0000ffff

#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_0  0x2450
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_1  0x2454
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_2  0x2458
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_3  0x245c
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_4  0x2460
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_5  0x2464
#define INTR_MERGE_TO_LPMCU_96_MASK_STATUS_BASE_6  0x2468

#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_96_MASK_STATUS_4(base)            base + 0x00

#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_0   0x2400
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_1   0x2404
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_2   0x2408
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_3   0x240c
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_4   0x2410
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_5   0x2414
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_6   0x2418
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_7   0x241c
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_8   0x2420
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_9   0x2424
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_10  0x2428
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_11  0x242c
#define INTR_MERGE_TO_LPMCU_96_MASK_BASE_12  0x2430

#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_96_MASK_12(base)            base + 0x00
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_96_MASK_12_INTR_MERGE_TO_LPMCU_96_MASK_EN_12_SHIFT 0
#define LPIS_ACTRL_INTR_MERGE_TO_LPMCU_96_MASK_12_INTR_MERGE_TO_LPMCU_96_MASK_EN_12_MASK  0x0000ffff

#define ACTRL_SECURE_RESERVE_BASE_0  0x3000
#define ACTRL_SECURE_RESERVE_BASE_1  0x3004
#define ACTRL_SECURE_RESERVE_BASE_2  0x3008
#define ACTRL_SECURE_RESERVE_BASE_3  0x300c
#define ACTRL_SECURE_RESERVE_BASE_4  0x3010
#define ACTRL_SECURE_RESERVE_BASE_5  0x3014
#define ACTRL_SECURE_RESERVE_BASE_6  0x3018
#define ACTRL_SECURE_RESERVE_BASE_7  0x301c

#define LPIS_ACTRL_ACTRL_SECURE_RESERVE_3(base)            base + 0x00

#define SC_RSV_S_BASE_0  0x2fe8
#define SC_RSV_S_BASE_1  0x2fec
#define SC_RSV_S_BASE_2  0x2ff0
#define SC_RSV_S_BASE_3  0x2ff4
#define SC_RSV_S_BASE_4  0x2ff8
#define SC_RSV_S_BASE_5  0x2ffc

#define LPIS_ACTRL_SC_RSV_S_4(base)            base + 0x00
#define LPIS_ACTRL_SC_RSV_S_4_SC_RSV_S_4_SHIFT 0
#define LPIS_ACTRL_SC_RSV_S_4_SC_RSV_S_4_MASK  0x0000ffff

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} lpis_actrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int private_key_cam_sw :  8;
        unsigned int reserved_0         : 24;
    } reg;
} lpis_actrl_private_key_cam_sw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int private_key_mic_sw : 21;
        unsigned int reserved_0         : 11;
    } reg;
} lpis_actrl_private_key_mic_sw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_0 : 32;
    } reg;
} lpis_actrl_lpis_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_1 : 32;
    } reg;
} lpis_actrl_lpis_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_2 : 32;
    } reg;
} lpis_actrl_lpis_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpctrl_state : 16;
        unsigned int reserved_0   : 16;
    } reg;
} lpis_actrl_lpctrl_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpctrl_soft_nmi :  1;
        unsigned int reserved_0      : 31;
    } reg;
} lpis_actrl_lpctrl_soft_nmi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_soft_nmi :  1;
        unsigned int reserved_0  : 31;
    } reg;
} lpis_actrl_sh_soft_nmi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_asp_iso_en    :  1;
        unsigned int sc_asp_mtcmos_en :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} lpis_actrl_asp_lp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int asp_mtcmos_ack :  1;
        unsigned int reserved_0     : 31;
    } reg;
} lpis_actrl_asp_lp_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_asp_ret_mem_ds :  1;
        unsigned int sc_asp_ret_mem_sd :  1;
        unsigned int sc_asp_com_mem_ds :  1;
        unsigned int sc_asp_com_mem_sd :  1;
        unsigned int reserved_0        : 12;
        unsigned int _bm_              : 16;
    } reg;
} lpis_actrl_asp_mem_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int asp_ret_mem_ds_ack :  1;
        unsigned int asp_ret_mem_sd_ack :  1;
        unsigned int asp_com_mem_ds_ack :  1;
        unsigned int asp_com_mem_sd_ack :  1;
        unsigned int reserved_0         : 28;
    } reg;
} lpis_actrl_asp_mem_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adsp_core0_ocdhaltonreset :  1;
        unsigned int adsp_core0_statvectorsel  :  1;
        unsigned int adsp_core0_runstall       :  1;
        unsigned int reserved_0                : 29;
    } reg;
} lpis_actrl_adsp_core0_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adsp_core0_altresetvec : 32;
    } reg;
} lpis_actrl_adsp_core0_rst_vec_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adsp_core1_ocdhaltonreset :  1;
        unsigned int adsp_core1_statvectorsel  :  1;
        unsigned int adsp_core1_runstall       :  1;
        unsigned int reserved_0                : 29;
    } reg;
} lpis_actrl_adsp_core1_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adsp_core1_altresetvec : 32;
    } reg;
} lpis_actrl_adsp_core1_rst_vec_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adsp_core0_xocdmode  :  1;
        unsigned int adsp_core0_pwaitmode :  1;
        unsigned int adsp_core1_xocdmode  :  1;
        unsigned int adsp_core1_pwaitmode :  1;
        unsigned int reserved_0           : 28;
    } reg;
} lpis_actrl_adsp_core_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_poweronoff_flow_done :  8;
        unsigned int audsys_power_state          :  8;
        unsigned int reserved_0                  : 16;
    } reg;
} lpis_actrl_asp_power_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_dvfs_index_state : 16;
        unsigned int _bm_                    : 16;
    } reg;
} lpis_actrl_audsys_dvfs_index_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_poweron_time : 32;
    } reg;
} lpis_actrl_audsys_poweron_time_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int acpu2adsp_interrput_lock : 32;
    } reg;
} lpis_actrl_acpu2adsp_interrput_lock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_reserved1 : 32;
    } reg;
} lpis_actrl_audsys_reserved1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_reserved2 : 32;
    } reg;
} lpis_actrl_audsys_reserved2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_reserved3 : 32;
    } reg;
} lpis_actrl_audsys_reserved3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audsys_reserved4 : 32;
    } reg;
} lpis_actrl_audsys_reserved4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_ddr_mem_iso_en :  1;
        unsigned int reserved_0        : 15;
        unsigned int _bm_              : 16;
    } reg;
} lpis_actrl_ddr_mem_isolation_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_ddr_ret_mem_grp0_ds :  1;
        unsigned int sc_ddr_ret_mem_grp0_sd :  1;
        unsigned int sc_ddr_ret_mem_grp1_ds :  1;
        unsigned int sc_ddr_ret_mem_grp1_sd :  1;
        unsigned int sc_ddr_ret_mem_grp2_ds :  1;
        unsigned int sc_ddr_ret_mem_grp2_sd :  1;
        unsigned int reserved_0             : 10;
        unsigned int _bm_                   : 16;
    } reg;
} lpis_actrl_ddr_ret_mem_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_ret_mem_grp0_ds_ack_cha :  1;
        unsigned int ddr_ret_mem_grp0_ds_ack_chb :  1;
        unsigned int ddr_ret_mem_grp0_ds_ack_chc :  1;
        unsigned int ddr_ret_mem_grp0_ds_ack_chd :  1;
        unsigned int ddr_ret_mem_grp0_sd_ack_cha :  1;
        unsigned int ddr_ret_mem_grp0_sd_ack_chb :  1;
        unsigned int ddr_ret_mem_grp0_sd_ack_chc :  1;
        unsigned int ddr_ret_mem_grp0_sd_ack_chd :  1;
        unsigned int ddr_ret_mem_grp1_ds_ack_cha :  1;
        unsigned int ddr_ret_mem_grp1_ds_ack_chb :  1;
        unsigned int ddr_ret_mem_grp1_ds_ack_chc :  1;
        unsigned int ddr_ret_mem_grp1_ds_ack_chd :  1;
        unsigned int ddr_ret_mem_grp1_sd_ack_cha :  1;
        unsigned int ddr_ret_mem_grp1_sd_ack_chb :  1;
        unsigned int ddr_ret_mem_grp1_sd_ack_chc :  1;
        unsigned int ddr_ret_mem_grp1_sd_ack_chd :  1;
        unsigned int ddr_ret_mem_grp2_ds_ack_cha :  1;
        unsigned int ddr_ret_mem_grp2_ds_ack_chb :  1;
        unsigned int ddr_ret_mem_grp2_ds_ack_chc :  1;
        unsigned int ddr_ret_mem_grp2_ds_ack_chd :  1;
        unsigned int ddr_ret_mem_grp2_sd_ack_cha :  1;
        unsigned int ddr_ret_mem_grp2_sd_ack_chb :  1;
        unsigned int ddr_ret_mem_grp2_sd_ack_chc :  1;
        unsigned int ddr_ret_mem_grp2_sd_ack_chd :  1;
        unsigned int reserved_0                  :  8;
    } reg;
} lpis_actrl_ddr_ret_mem_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clear      :  1;
        unsigned int procm_ro_sel     :  7;
        unsigned int procm_timer_sel  :  2;
        unsigned int procm_ro_en      :  1;
        unsigned int procm_ro_clk_div :  1;
        unsigned int procm_ro_dbg_div :  6;
        unsigned int procm_clk_gt     :  1;
        unsigned int reserved_0       : 13;
    } reg;
} lpis_actrl_lpis_procm_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_dout : 25;
        unsigned int reserved_0 :  7;
    } reg;
} lpis_actrl_lpis_procm_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm_ro_en      :  1;
        unsigned int hpm_ro_sel     :  4;
        unsigned int hpm_ro_clk_div :  3;
        unsigned int hpm_aging_en   :  1;
        unsigned int reserved_0     :  7;
        unsigned int _bm_           : 16;
    } reg;
} lpis_actrl_lpis_hpm_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hpm_hpm_data     : 16;
        unsigned int hpm_hpm_data_vld :  1;
        unsigned int reserved_0       : 15;
    } reg;
} lpis_actrl_lpis_hpm_data_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc_s_gt_bypass  :  1;
        unsigned int ipc_ns_gt_bypass :  1;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} lpis_actrl_lpis_ipc_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis2sys0_ndb_mst_autogate_byp   :  1;
        unsigned int reserved_0                       :  1;
        unsigned int lpis2sys0_ndb_slv_ost_zero_force :  1;
        unsigned int lpis2sys0_ndb_slv_autogate_byp   :  1;
        unsigned int reserved_1                       : 28;
    } reg;
} lpis_actrl_lpis2sys0_ndb_async_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  1;
        unsigned int lpis2sys0_ndb_mst_busy :  1;
        unsigned int lpis2sys0_ndb_slv_busy :  1;
        unsigned int lpis2sys0_ndb_mst_dfx  :  5;
        unsigned int lpis2sys0_ndb_slv_dfx  :  5;
        unsigned int reserved_1             : 19;
    } reg;
} lpis_actrl_lpis2sys0_ndb_async_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpisrt2sys0_ndb_mst_autogate_byp   :  1;
        unsigned int reserved_0                         :  1;
        unsigned int lpisrt2sys0_ndb_slv_ost_zero_force :  1;
        unsigned int lpisrt2sys0_ndb_slv_autogate_byp   :  1;
        unsigned int reserved_1                         : 28;
    } reg;
} lpis_actrl_lpisrt2sys0_ndb_async_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0               :  1;
        unsigned int lpisrt2sys0_ndb_mst_busy :  1;
        unsigned int lpisrt2sys0_ndb_slv_busy :  1;
        unsigned int lpisrt2sys0_ndb_mst_dfx  :  5;
        unsigned int lpisrt2sys0_ndb_slv_dfx  :  5;
        unsigned int reserved_1               : 19;
    } reg;
} lpis_actrl_lpisrt2sys0_ndb_async_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_ns_wakeup_mask_l : 16;
        unsigned int _bm_                      : 16;
    } reg;
} lpis_actrl_intr_ipc_ns_wakeup_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_ns_wakeup_mask_h : 16;
        unsigned int _bm_                      : 16;
    } reg;
} lpis_actrl_intr_ipc_ns_wakeup_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_ns_wakeup_mask_st : 32;
    } reg;
} lpis_actrl_intr_ipc_ns_wakeup_mask_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c28_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} lpis_actrl_i2c28_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c29_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} lpis_actrl_i2c29_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart12_debug : 32;
    } reg;
} lpis_actrl_uart12_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_noc_sh_idlereq    :  1;
        unsigned int lpis_noc_audio_idlereq :  1;
        unsigned int reserved_0             : 14;
        unsigned int _bm_                   : 16;
    } reg;
} lpis_actrl_lpis_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_noc_sh_idleack    :  1;
        unsigned int lpis_noc_sh_idle       :  1;
        unsigned int lpis_noc_audio_idleack :  1;
        unsigned int lpis_noc_audio_idle    :  1;
        unsigned int reserved_0             : 28;
    } reg;
} lpis_actrl_lpis_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_xctrlddr_idlereq :  1;
        unsigned int syscfg_noc_gpu_idlereq      :  1;
        unsigned int reserved_0                  : 14;
        unsigned int _bm_                        : 16;
    } reg;
} lpis_actrl_syscfg_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_noc_xctrlddr_idleack :  1;
        unsigned int syscfg_noc_xctrlddr_idle    :  1;
        unsigned int syscfg_noc_gpu_idleack      :  1;
        unsigned int syscfg_noc_gpu_idle         :  1;
        unsigned int reserved_0                  : 28;
    } reg;
} lpis_actrl_syscfg_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_noc_hss1_idlereq          :  1;
        unsigned int sys0_noc_xrse_premerge_idlereq :  1;
        unsigned int reserved_0                     : 14;
        unsigned int _bm_                           : 16;
    } reg;
} lpis_actrl_sys0_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_noc_hss1_idleack :  1;
        unsigned int sys0_noc_hss1_idle    :  1;
        unsigned int sys0_noc_xrse_idleack :  1;
        unsigned int sys0_noc_xrse_idle    :  1;
        unsigned int reserved_0            : 28;
    } reg;
} lpis_actrl_sys0_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys1_noc_hss2_idlereq      :  1;
        unsigned int sys1_noc_satellite_idlereq :  1;
        unsigned int reserved_0                 : 14;
        unsigned int _bm_                       : 16;
    } reg;
} lpis_actrl_sys1_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys1_noc_hss2_idleack      :  1;
        unsigned int sys1_noc_hss2_idle         :  1;
        unsigned int sys1_noc_satellite_idleack :  1;
        unsigned int sys1_noc_satellite_idle    :  1;
        unsigned int reserved_0                 : 28;
    } reg;
} lpis_actrl_sys1_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_noc_debugperi_idlereq :  1;
        unsigned int sysdata_noc_csi_idlereq       :  1;
        unsigned int sysdata_noc_xctrlddr_idlereq  :  1;
        unsigned int sysdata_noc_syscub_idlereq    :  1;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} lpis_actrl_sysdata_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_noc_debugperi_idleack :  1;
        unsigned int sysdata_noc_debugperi_idle    :  1;
        unsigned int sysdata_noc_csi_idleack       :  1;
        unsigned int sysdata_noc_csi_idle          :  1;
        unsigned int sysdata_noc_xctrlddr_idleack  :  1;
        unsigned int sysdata_noc_xctrlddr_idle     :  1;
        unsigned int sysdata_noc_syscub_idleack    :  1;
        unsigned int sysdata_noc_syscub_idle       :  1;
        unsigned int reserved_0                    : 24;
    } reg;
} lpis_actrl_sysdata_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_noc_ddrcfg_idlereq   :  1;
        unsigned int broadcast_noc_xctrlddr_idlereq :  1;
        unsigned int reserved_0                     : 14;
        unsigned int _bm_                           : 16;
    } reg;
} lpis_actrl_broadcast_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_noc_ddrcfg_idleack   :  1;
        unsigned int broadcast_noc_ddrcfg_idle      :  1;
        unsigned int broadcast_noc_xctrlddr_idleack :  1;
        unsigned int broadcast_noc_xctrlddr_idle    :  1;
        unsigned int reserved_0                     : 28;
    } reg;
} lpis_actrl_broadcast_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_noc_dmasys_idlereq :  1;
        unsigned int dma_noc_xrdc_idlereq   :  1;
        unsigned int reserved_0             : 14;
        unsigned int _bm_                   : 16;
    } reg;
} lpis_actrl_dma_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_noc_dmasys_idleack :  1;
        unsigned int dma_noc_dmasys_idle    :  1;
        unsigned int dma_noc_xrdc_idleack   :  1;
        unsigned int dma_noc_xrdc_idle      :  1;
        unsigned int reserved_0             : 28;
    } reg;
} lpis_actrl_dma_noc_pdom_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_pdom_esm_idlereq :  1;
        unsigned int hss1_noc_pdom_ufs_idlereq :  1;
        unsigned int hss1_noc_pdom_usb_idlereq :  1;
        unsigned int reserved_0                : 13;
        unsigned int _bm_                      : 16;
    } reg;
} lpis_actrl_hss1_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_pdom_esm_idleack :  1;
        unsigned int hss1_noc_pdom_esm_idle    :  1;
        unsigned int hss1_noc_pdom_ufs_idleack :  1;
        unsigned int hss1_noc_pdom_ufs_idle    :  1;
        unsigned int hss1_noc_pdom_usb_idleack :  1;
        unsigned int hss1_noc_pdom_usb_idle    :  1;
        unsigned int reserved_0                : 26;
    } reg;
} lpis_actrl_hss1_noc_pdom_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_pdom_pcie0_idlereq :  1;
        unsigned int hss2_noc_pdom_pcie1_idlereq :  1;
        unsigned int hss2_noc_pdom_pcie2_idlereq :  1;
        unsigned int hss2_noc_pdom_pcie3_idlereq :  1;
        unsigned int hss2_noc_pdom_sdio_idlereq  :  1;
        unsigned int reserved_0                  : 11;
        unsigned int _bm_                        : 16;
    } reg;
} lpis_actrl_hss2_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_pdom_pcie0_idleack :  1;
        unsigned int hss2_noc_pdom_pcie0_idle    :  1;
        unsigned int hss2_noc_pdom_pcie1_idleack :  1;
        unsigned int hss2_noc_pdom_pcie1_idle    :  1;
        unsigned int hss2_noc_pdom_pcie2_idleack :  1;
        unsigned int hss2_noc_pdom_pcie2_idle    :  1;
        unsigned int hss2_noc_pdom_pcie3_idleack :  1;
        unsigned int hss2_noc_pdom_pcie3_idle    :  1;
        unsigned int hss2_noc_pdom_sdio_idleack  :  1;
        unsigned int hss2_noc_pdom_sdio_idle     :  1;
        unsigned int reserved_0                  : 22;
    } reg;
} lpis_actrl_hss2_noc_pdom_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_pdom_pcie4_idlereq :  1;
        unsigned int hss2_noc_pdom_xgmac_idlereq :  1;
        unsigned int reserved_0                  : 14;
        unsigned int _bm_                        : 16;
    } reg;
} lpis_actrl_hss2_sub_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_noc_pdom_pcie4_idleack :  1;
        unsigned int hss2_noc_pdom_pcie4_idle    :  1;
        unsigned int hss2_noc_pdom_xgmac_idleack :  1;
        unsigned int hss2_noc_pdom_xgmac_idle    :  1;
        unsigned int reserved_0                  : 28;
    } reg;
} lpis_actrl_hss2_sub_noc_pdom_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int senhub_noc_pdom_aitp_idlereq :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_senhub_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int senhub_noc_pdom_aitp_idleack :  1;
        unsigned int senhub_noc_pdom_aitp_idle    :  1;
        unsigned int reserved_0                   : 30;
    } reg;
} lpis_actrl_senhub_noc_pdom_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_noc_timeout_en  :  1;
        unsigned int senhub_noc_timeout_en :  1;
        unsigned int lpis_noc_timeout_en   :  1;
        unsigned int reserved_0            : 13;
        unsigned int _bm_                  : 16;
    } reg;
} lpis_actrl_noc_timeout_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_dcdr_timeout        :  1;
        unsigned int sh_core_timeout        :  1;
        unsigned int sh_lpiscfg_timeout     :  1;
        unsigned int sh_lpisdata_timeout    :  1;
        unsigned int sh_noc_service_timeout :  1;
        unsigned int reserved_0             : 27;
    } reg;
} lpis_actrl_senhub_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_dcdr_cfg_timeout    :  1;
        unsigned int audio_hifi0_cfg_timeout   :  1;
        unsigned int audio_hifi1_cfg_timeout   :  1;
        unsigned int audio_lpis_cfg_timeout    :  1;
        unsigned int audio_lpis_data_timeout   :  1;
        unsigned int audio_lpis_rt_timeout     :  1;
        unsigned int audio_nne_cfg_timeout     :  1;
        unsigned int audio_noc_service_timeout :  1;
        unsigned int reserved_0                : 24;
    } reg;
} lpis_actrl_audio_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_apbwrap_apb4_32_tgt_timeout       :  1;
        unsigned int lpis_audio_cfg_nsp_64_tgt_timeout      :  1;
        unsigned int lpis_broadcast_nsp_32_tgt_timeout      :  1;
        unsigned int lpis_lmsdcdr_apb4_32_tgt_timeout       :  1;
        unsigned int lpis_lpcore_cfg_ahblite_32_tgt_timeout :  1;
        unsigned int lpis_midfw_apb4_32_tgt_timeout         :  1;
        unsigned int lpis_noc_service_tgt_timeout           :  1;
        unsigned int lpis_senhub_cfg_nsp_64_tgt_timeout     :  1;
        unsigned int lpis_sys0_cfg_nsp_64_tgt_timeout       :  1;
        unsigned int lpis_sys0_data_nsp_64_tgt_timeout      :  1;
        unsigned int lpis_sys0_rt_nsp_64_tgt_timeout        :  1;
        unsigned int lpis_noc_timeout_reserve0              :  1;
        unsigned int lpis_noc_timeout_reserve1              :  1;
        unsigned int lpis_noc_timeout_reserve2              :  1;
        unsigned int lpis_noc_timeout_reserve3              :  1;
        unsigned int lpis_noc_timeout_reserve4              :  1;
        unsigned int reserved_0                             : 16;
    } reg;
} lpis_actrl_lpis_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_sh_no_pending_trans_r         :  1;
        unsigned int dma_sh_no_pending_trans_w         :  1;
        unsigned int core_sh_cfg_no_pending_trans_r    :  1;
        unsigned int core_sh_cfg_no_pending_trans_w    :  1;
        unsigned int core_sh_data_no_pending_trans_r   :  1;
        unsigned int core_sh_data_no_pending_trans_w   :  1;
        unsigned int lpis_sh_cfg_no_pending_trans_r    :  1;
        unsigned int lpis_sh_cfg_no_pending_trans_w    :  1;
        unsigned int sh_dcdr_no_pending_trans          :  1;
        unsigned int sh_core_no_pending_trans          :  1;
        unsigned int sh_lpiscfg_no_pending_trans       :  1;
        unsigned int sh_lpisdata_no_pending_trans      :  1;
        unsigned int sh_noc_service_no_pending_trans_r :  1;
        unsigned int sh_noc_service_no_pending_trans_w :  1;
        unsigned int aitp_sh_cfg_no_pending_trans_r    :  1;
        unsigned int aitp_sh_cfg_no_pending_trans_w    :  1;
        unsigned int reserved_0                        : 16;
    } reg;
} lpis_actrl_senhub_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_audio_data_no_pending_trans_r    :  1;
        unsigned int dma_audio_data_no_pending_trans_w    :  1;
        unsigned int hifi0_audio_data_no_pending_trans_r  :  1;
        unsigned int hifi0_audio_data_no_pending_trans_w  :  1;
        unsigned int hifi1_audio_data_no_pending_trans_r  :  1;
        unsigned int hifi1_audio_data_no_pending_trans_w  :  1;
        unsigned int lpis_audio_cfg_no_pending_trans_r    :  1;
        unsigned int lpis_audio_cfg_no_pending_trans_w    :  1;
        unsigned int nne_audio_data_no_pending_trans_r    :  1;
        unsigned int nne_audio_data_no_pending_trans_w    :  1;
        unsigned int audio_dcdr_cfg_no_pending_trans      :  1;
        unsigned int audio_hifi0_cfg_no_pending_trans     :  1;
        unsigned int audio_hifi1_cfg_no_pending_trans     :  1;
        unsigned int audio_lpis_cfg_no_pending_trans      :  1;
        unsigned int audio_lpis_data_no_pending_trans     :  1;
        unsigned int audio_lpis_rt_no_pending_trans       :  1;
        unsigned int audio_nne_cfg_no_pending_trans       :  1;
        unsigned int audio_noc_service_no_pending_trans_r :  1;
        unsigned int audio_noc_service_no_pending_trans_w :  1;
        unsigned int reserved_0                           : 13;
    } reg;
} lpis_actrl_audio_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_lpis_cfg_nsp_64_ini_rd_no_pending_trans       :  1;
        unsigned int audio_lpis_cfg_nsp_64_ini_wr_no_pending_trans       :  1;
        unsigned int audio_lpis_data_nsp_64_ini_rd_no_pending_trans      :  1;
        unsigned int audio_lpis_data_nsp_64_ini_wr_no_pending_trans      :  1;
        unsigned int audio_lpis_rt_nsp_64_ini_rd_no_pending_trans        :  1;
        unsigned int audio_lpis_rt_nsp_64_ini_wr_no_pending_trans        :  1;
        unsigned int dbg_lpis_apb4_32_ini_rd_no_pending_trans            :  1;
        unsigned int dbg_lpis_apb4_32_ini_wr_no_pending_trans            :  1;
        unsigned int dma_lpis_axi4_32_ini_rd_no_pending_trans            :  1;
        unsigned int dma_lpis_axi4_32_ini_wr_no_pending_trans            :  1;
        unsigned int lpcore_lpis_cfg_ahblite_32_ini_rd_no_pending_trans  :  1;
        unsigned int lpcore_lpis_cfg_ahblite_32_ini_wr_no_pending_trans  :  1;
        unsigned int lpcore_lpis_data_ahblite_32_ini_rd_no_pending_trans :  1;
        unsigned int lpcore_lpis_data_ahblite_32_ini_wr_no_pending_trans :  1;
        unsigned int lpcore_lpis_ft_ahblite_32_ini_rd_no_pending_trans   :  1;
        unsigned int lpcore_lpis_ft_ahblite_32_ini_wr_no_pending_trans   :  1;
        unsigned int senhub_lpis_cfg_nsp_32_ini_rd_no_pending_trans      :  1;
        unsigned int senhub_lpis_cfg_nsp_32_ini_wr_no_pending_trans      :  1;
        unsigned int senhub_lpis_data_nsp_64_ini_rd_no_pending_trans     :  1;
        unsigned int senhub_lpis_data_nsp_64_ini_wr_no_pending_trans     :  1;
        unsigned int spi0dma_lpis_axi4_32_ini_rd_no_pending_trans        :  1;
        unsigned int spi0dma_lpis_axi4_32_ini_wr_no_pending_trans        :  1;
        unsigned int spi1dma_lpis_axi4_32_ini_rd_no_pending_trans        :  1;
        unsigned int spi1dma_lpis_axi4_32_ini_wr_no_pending_trans        :  1;
        unsigned int sys0_lpis_cfg_nsp_64_ini_rd_no_pending_trans        :  1;
        unsigned int sys0_lpis_cfg_nsp_64_ini_wr_no_pending_trans        :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve0              :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve1              :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve2              :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve3              :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve4              :  1;
        unsigned int lpis_noc_ini_no_pending_trans_reserve5              :  1;
    } reg;
} lpis_actrl_lpis_noc_ini_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis_apbwrap_apb4_32_tgt_no_pending_trans       :  1;
        unsigned int lpis_audio_cfg_nsp_64_tgt_no_pending_trans      :  1;
        unsigned int lpis_broadcast_nsp_32_tgt_no_pending_trans      :  1;
        unsigned int lpis_lmsdcdr_apb4_32_tgt_no_pending_trans       :  1;
        unsigned int lpis_lpcore_cfg_ahblite_32_tgt_no_pending_trans :  1;
        unsigned int lpis_midfw_apb4_32_tgt_no_pending_trans         :  1;
        unsigned int lpis_senhub_cfg_nsp_64_tgt_no_pending_trans     :  1;
        unsigned int lpis_sys0_cfg_nsp_64_tgt_no_pending_trans       :  1;
        unsigned int lpis_sys0_data_nsp_64_tgt_no_pending_trans      :  1;
        unsigned int lpis_sys0_rt_nsp_64_tgt_no_pending_trans        :  1;
        unsigned int lpis_noc_service_rd_no_pending_trans            :  1;
        unsigned int lpis_noc_service_wr_no_pending_trans            :  1;
        unsigned int lpis_noc_tgt_no_pending_trans_reserve2          :  1;
        unsigned int lpis_noc_tgt_no_pending_trans_reserve3          :  1;
        unsigned int lpis_noc_tgt_no_pending_trans_reserve4          :  1;
        unsigned int lpis_noc_tgt_no_pending_trans_reserve5          :  1;
        unsigned int reserved_0                                      : 16;
    } reg;
} lpis_actrl_lpis_noc_tgt_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bbip_en     :  1;
        unsigned int bbip_idle_n :  1;
        unsigned int reserved_0  : 30;
    } reg;
} lpis_actrl_bbip_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_70_mask_en :  1;
        unsigned int intr_to_lpmcu_71_mask_en :  1;
        unsigned int reserved_0               : 14;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_actrl_intr_to_lpmcu_mask_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_70_mask_status :  1;
        unsigned int intr_to_lpmcu_71_mask_status :  1;
        unsigned int reserved_0                   : 30;
    } reg;
} lpis_actrl_intr_to_lpmcu_mask_status_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_70_raw_status :  1;
        unsigned int intr_to_lpmcu_71_raw_status :  1;
        unsigned int reserved_0                  : 30;
    } reg;
} lpis_actrl_intr_to_lpmcu_raw_status_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_180_mask_en_l : 16;
        unsigned int _bm_                              : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_180_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_180_mask_en_h :  7;
        unsigned int reserved_0                        :  9;
        unsigned int _bm_                              : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_180_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_180_mask_status : 23;
        unsigned int reserved_0                          :  9;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_180_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_180_raw_status : 23;
        unsigned int reserved_0                         :  9;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_180_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_182_mask_en :  7;
        unsigned int reserved_0                      :  9;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_182_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_182_mask_status :  7;
        unsigned int reserved_0                          : 25;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_182_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_182_raw_status :  7;
        unsigned int reserved_0                         : 25;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_182_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_183_mask_en :  4;
        unsigned int reserved_0                      : 12;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_183_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_183_mask_status :  4;
        unsigned int reserved_0                          : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_183_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_183_raw_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_183_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_184_mask_en :  4;
        unsigned int reserved_0                      : 12;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_184_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_184_mask_status :  4;
        unsigned int reserved_0                          : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_184_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_184_raw_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_184_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_200_mask_en :  6;
        unsigned int reserved_0                      : 10;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_200_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_200_mask_status :  6;
        unsigned int reserved_0                          : 26;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_200_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_200_raw_status :  6;
        unsigned int reserved_0                         : 26;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_200_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_206_mask_en :  4;
        unsigned int reserved_0                      : 12;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_206_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_206_mask_status :  4;
        unsigned int reserved_0                          : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_206_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_206_raw_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_206_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_72_mask_en :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_72_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_72_mask_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_72_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_72_raw_status :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_72_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_96_mask_en :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_96_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_96_mask_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_96_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_96_raw_status :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_96_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_106_mask_en :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_106_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_106_mask_status :  4;
        unsigned int reserved_0                        : 28;
    } reg;
} lpis_actrl_intr_to_sensorhub_106_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_106_raw_status :  4;
        unsigned int reserved_0                       : 28;
    } reg;
} lpis_actrl_intr_to_sensorhub_106_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_107_mask_en :  4;
        unsigned int reserved_0                    : 12;
        unsigned int _bm_                          : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_107_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_107_mask_status :  4;
        unsigned int reserved_0                        : 28;
    } reg;
} lpis_actrl_intr_to_sensorhub_107_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_107_raw_status :  4;
        unsigned int reserved_0                       : 28;
    } reg;
} lpis_actrl_intr_to_sensorhub_107_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_173_mask_en :  9;
        unsigned int reserved_0                      :  7;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_173_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_173_mask_status :  9;
        unsigned int reserved_0                          : 23;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_173_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_173_raw_status :  9;
        unsigned int reserved_0                         : 23;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_173_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_119_mask_en : 10;
        unsigned int reserved_0                      :  6;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_119_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_119_mask_status : 10;
        unsigned int reserved_0                          : 22;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_119_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_119_raw_status : 10;
        unsigned int reserved_0                         : 22;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_119_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_core0       :  1;
        unsigned int cpu_core1       :  1;
        unsigned int cpu_core2       :  1;
        unsigned int cpu_core3       :  1;
        unsigned int cpu_core4       :  1;
        unsigned int cpu_core5       :  1;
        unsigned int cpu_core6       :  1;
        unsigned int cpu_core7       :  1;
        unsigned int cpu_core8       :  1;
        unsigned int cpu_core9       :  1;
        unsigned int cme0            :  1;
        unsigned int cme1            :  1;
        unsigned int slice0          :  1;
        unsigned int slice1          :  1;
        unsigned int slice2_slice3   :  1;
        unsigned int reserved_0      :  1;
        unsigned int cpu_cluster_nn  :  1;
        unsigned int gpu_tile_core0  :  1;
        unsigned int gpu_tile_core1  :  1;
        unsigned int gpu_tile_core2  :  1;
        unsigned int gpu_tile_core3  :  1;
        unsigned int gpu_tile_core4  :  1;
        unsigned int gpu_tile_core5  :  1;
        unsigned int gpu_tile_core6  :  1;
        unsigned int gpu_tile_core7  :  1;
        unsigned int gpu_tile_core8  :  1;
        unsigned int gpu_tile_core9  :  1;
        unsigned int gpu_tile_core10 :  1;
        unsigned int gpu_tile_core11 :  1;
        unsigned int gpu_tile_core12 :  1;
        unsigned int gpu_tile_core13 :  1;
        unsigned int gpu_tile_core14 :  1;
    } reg;
} lpis_actrl_mrc_en_gen_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_core_15 :  1;
        unsigned int gpu_tile_se_w_0  :  1;
        unsigned int gpu_tile_se_w_1  :  1;
        unsigned int gpu_tile_se_w_2  :  1;
        unsigned int gpu_tile_se_w_3  :  1;
        unsigned int gpu_tile_se_w_4  :  1;
        unsigned int gpu_tile_se_w_5  :  1;
        unsigned int gpu_tile_se_w_6  :  1;
        unsigned int gpu_tile_se_w_7  :  1;
        unsigned int gpu_tile_rtu0    :  1;
        unsigned int gpu_tile_rtu1    :  1;
        unsigned int gpu_tile_rtu2    :  1;
        unsigned int gpu_tile_rtu3    :  1;
        unsigned int gpu_tile_rtu4    :  1;
        unsigned int gpu_tile_rtu5    :  1;
        unsigned int gpu_tile_rtu6    :  1;
        unsigned int gpu_tile_rtu7    :  1;
        unsigned int gpu_tile_rtu8    :  1;
        unsigned int gpu_tile_rtu9    :  1;
        unsigned int gpu_tile_rtu10   :  1;
        unsigned int gpu_tile_rtu11   :  1;
        unsigned int gpu_tile_rtu12   :  1;
        unsigned int gpu_tile_rtu13   :  1;
        unsigned int gpu_tile_rtu14   :  1;
        unsigned int gpu_tile_rtu15   :  1;
        unsigned int gpu_tile_ne0     :  1;
        unsigned int gpu_tile_ne1     :  1;
        unsigned int gpu_tile_ne2     :  1;
        unsigned int gpu_tile_ne3     :  1;
        unsigned int gpu_tile_ne4     :  1;
        unsigned int gpu_tile_ne5     :  1;
        unsigned int gpu_tile_ne6     :  1;
    } reg;
} lpis_actrl_mrc_en_gen_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_ne_7                                  :  1;
        unsigned int gpu_cg                                         :  1;
        unsigned int gpu_subsys                                     :  1;
        unsigned int gpu_tile_se_wo_0                               :  1;
        unsigned int gpu_tile_se_wo_1                               :  1;
        unsigned int gpu_tile_se_wo_2                               :  1;
        unsigned int gpu_tile_se_wo_3                               :  1;
        unsigned int gpu_tile_se_wo_4                               :  1;
        unsigned int gpu_tile_se_wo_5                               :  1;
        unsigned int gpu_tile_se_wo_6                               :  1;
        unsigned int gpu_tile_se_wo_7                               :  1;
        unsigned int reserved_0                                     :  4;
        unsigned int mm1_dpu_part1                                  :  1;
        unsigned int mm1_dpu_part2                                  :  1;
        unsigned int mm1_dpu_part3                                  :  1;
        unsigned int mm1_disp                                       :  1;
        unsigned int mm1_vdec                                       :  1;
        unsigned int mm1_veu                                        :  1;
        unsigned int mm2_venc                                       :  1;
        unsigned int lpis_subsys_wrap_lpctrl                        :  1;
        unsigned int lms                                            :  1;
        unsigned int reserved_1                                     :  2;
        unsigned int peri_subsys_dcc_sysmem01_sysmeme23_cpu_subchip :  1;
        unsigned int reserved_2                                     :  1;
        unsigned int peril_iocp                                     :  1;
        unsigned int perir_iocp                                     :  1;
        unsigned int reserved_3                                     :  1;
        unsigned int gpu_subchip                                    :  1;
    } reg;
} lpis_actrl_mrc_en_gen_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse              :  1;
        unsigned int hss1_usbdp_subsys :  1;
        unsigned int ufs               :  1;
        unsigned int hss2              :  1;
        unsigned int dsi               :  1;
        unsigned int csi               :  1;
        unsigned int miniisp           :  1;
        unsigned int audio_subsys      :  1;
        unsigned int sensorhub         :  1;
        unsigned int xrdc              :  1;
        unsigned int satellite         :  1;
        unsigned int npu_cu0           :  1;
        unsigned int npu_cu1           :  1;
        unsigned int npu_cu2           :  1;
        unsigned int npu_cu3           :  1;
        unsigned int npu_vdsp          :  1;
        unsigned int npu_subsys        :  1;
        unsigned int npu_bell_top      :  1;
        unsigned int ddra              :  1;
        unsigned int ddrb              :  1;
        unsigned int ddrc              :  1;
        unsigned int ddrd              :  1;
        unsigned int mm1_subsys        :  1;
        unsigned int isp_subsys        :  1;
        unsigned int isp_mcu           :  1;
        unsigned int isp_fe_hdr        :  1;
        unsigned int isp_fe_hres0      :  1;
        unsigned int isp_fe_hres1      :  1;
        unsigned int isp_pe            :  1;
        unsigned int isp_cve_la        :  1;
        unsigned int mm2_subsys        :  1;
        unsigned int reserved_0        :  1;
    } reg;
} lpis_actrl_mrc_en_gen3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_core0_ack       :  1;
        unsigned int cpu_core1_ack       :  1;
        unsigned int cpu_core2_ack       :  1;
        unsigned int cpu_core3_ack       :  1;
        unsigned int cpu_core4_ack       :  1;
        unsigned int cpu_core5_ack       :  1;
        unsigned int cpu_core6_ack       :  1;
        unsigned int cpu_core7_ack       :  1;
        unsigned int cpu_core8_ack       :  1;
        unsigned int cpu_core9_ack       :  1;
        unsigned int cme0_ack            :  1;
        unsigned int cme1_ack            :  1;
        unsigned int slice0_ack          :  1;
        unsigned int slice1_ack          :  1;
        unsigned int slice2_slice3_ack   :  1;
        unsigned int reserved_0          :  1;
        unsigned int cpu_cluster_nn_ack  :  1;
        unsigned int gpu_tile_core0_ack  :  1;
        unsigned int gpu_tile_core1_ack  :  1;
        unsigned int gpu_tile_core2_ack  :  1;
        unsigned int gpu_tile_core3_ack  :  1;
        unsigned int gpu_tile_core4_ack  :  1;
        unsigned int gpu_tile_core5_ack  :  1;
        unsigned int gpu_tile_core6_ack  :  1;
        unsigned int gpu_tile_core7_ack  :  1;
        unsigned int gpu_tile_core8_ack  :  1;
        unsigned int gpu_tile_core9_ack  :  1;
        unsigned int gpu_tile_core10_ack :  1;
        unsigned int gpu_tile_core11_ack :  1;
        unsigned int gpu_tile_core12_ack :  1;
        unsigned int gpu_tile_core13_ack :  1;
        unsigned int gpu_tile_core14_ack :  1;
    } reg;
} lpis_actrl_mrc_ack_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_core_15_ack :  1;
        unsigned int gpu_tile_se_w_ack_0  :  1;
        unsigned int gpu_tile_se_w_ack_1  :  1;
        unsigned int gpu_tile_se_w_ack_2  :  1;
        unsigned int gpu_tile_se_w_ack_3  :  1;
        unsigned int gpu_tile_se_w_ack_4  :  1;
        unsigned int gpu_tile_se_w_ack_5  :  1;
        unsigned int gpu_tile_se_w_ack_6  :  1;
        unsigned int gpu_tile_se_w_ack_7  :  1;
        unsigned int gpu_tile_rtu0_ack    :  1;
        unsigned int gpu_tile_rtu1_ack    :  1;
        unsigned int gpu_tile_rtu2_ack    :  1;
        unsigned int gpu_tile_rtu3_ack    :  1;
        unsigned int gpu_tile_rtu4_ack    :  1;
        unsigned int gpu_tile_rtu5_ack    :  1;
        unsigned int gpu_tile_rtu6_ack    :  1;
        unsigned int gpu_tile_rtu7_ack    :  1;
        unsigned int gpu_tile_rtu8_ack    :  1;
        unsigned int gpu_tile_rtu9_ack    :  1;
        unsigned int gpu_tile_rtu10_ack   :  1;
        unsigned int gpu_tile_rtu11_ack   :  1;
        unsigned int gpu_tile_rtu12_ack   :  1;
        unsigned int gpu_tile_rtu13_ack   :  1;
        unsigned int gpu_tile_rtu14_ack   :  1;
        unsigned int gpu_tile_rtu15_ack   :  1;
        unsigned int gpu_tile_ne0_ack     :  1;
        unsigned int gpu_tile_ne1_ack     :  1;
        unsigned int gpu_tile_ne2_ack     :  1;
        unsigned int gpu_tile_ne3_ack     :  1;
        unsigned int gpu_tile_ne4_ack     :  1;
        unsigned int gpu_tile_ne5_ack     :  1;
        unsigned int gpu_tile_ne6_ack     :  1;
    } reg;
} lpis_actrl_mrc_ack_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_ne_7_ack                                  :  1;
        unsigned int gpu_cg_ack                                         :  1;
        unsigned int gpu_subsys_ack                                     :  1;
        unsigned int gpu_tile_se_wo_ack_0                               :  1;
        unsigned int gpu_tile_se_wo_ack_1                               :  1;
        unsigned int gpu_tile_se_wo_ack_2                               :  1;
        unsigned int gpu_tile_se_wo_ack_3                               :  1;
        unsigned int gpu_tile_se_wo_ack_4                               :  1;
        unsigned int gpu_tile_se_wo_ack_5                               :  1;
        unsigned int gpu_tile_se_wo_ack_6                               :  1;
        unsigned int gpu_tile_se_wo_ack_7                               :  1;
        unsigned int reserved_0                                         :  4;
        unsigned int mm1_dpu_part1_ack                                  :  1;
        unsigned int mm1_dpu_part2_ack                                  :  1;
        unsigned int mm1_dpu_part3_ack                                  :  1;
        unsigned int mm1_disp_ack                                       :  1;
        unsigned int mm1_vdec_ack                                       :  1;
        unsigned int mm1_veu_ack                                        :  1;
        unsigned int mm2_venc_ack                                       :  1;
        unsigned int lpis_subsys_wrap_lpctrl_ack                        :  1;
        unsigned int lms_ack                                            :  1;
        unsigned int reserved_1                                         :  2;
        unsigned int peri_subsys_dcc_sysmem01_sysmeme23_cpu_subchip_ack :  1;
        unsigned int reserved_2                                         :  1;
        unsigned int peril_iocp_ack                                     :  1;
        unsigned int perir_iocp_ack                                     :  1;
        unsigned int reserved_3                                         :  1;
        unsigned int gpu_subchip_ack                                    :  1;
    } reg;
} lpis_actrl_mrc_ack_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_ack              :  1;
        unsigned int hss1_usbdp_subsys_ack :  1;
        unsigned int ufs_ack               :  1;
        unsigned int hss2_ack              :  1;
        unsigned int dsi_ack               :  1;
        unsigned int csi_ack               :  1;
        unsigned int miniisp_ack           :  1;
        unsigned int audio_subsys_ack      :  1;
        unsigned int sensorhub_ack         :  1;
        unsigned int xrdc_ack              :  1;
        unsigned int satellite_ack         :  1;
        unsigned int npu_cu0_ack           :  1;
        unsigned int npu_cu1_ack           :  1;
        unsigned int npu_cu2_ack           :  1;
        unsigned int npu_cu3_ack           :  1;
        unsigned int npu_vdsp_ack          :  1;
        unsigned int npu_subsys_ack        :  1;
        unsigned int npu_bell_top_ack      :  1;
        unsigned int ddra_ack              :  1;
        unsigned int ddrb_ack              :  1;
        unsigned int ddrc_ack              :  1;
        unsigned int ddrd_ack              :  1;
        unsigned int mm1_subsys_ack        :  1;
        unsigned int isp_subsys_ack        :  1;
        unsigned int isp_mcu_ack           :  1;
        unsigned int isp_fe_hdr_ack        :  1;
        unsigned int isp_fe_hres0_ack      :  1;
        unsigned int isp_fe_hres1_ack      :  1;
        unsigned int isp_pe_ack            :  1;
        unsigned int isp_cve_la_ack        :  1;
        unsigned int mm2_subsys_ack        :  1;
        unsigned int reserved_0            :  1;
    } reg;
} lpis_actrl_mrc_ack_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_core0_en       :  1;
        unsigned int cpu_core1_en       :  1;
        unsigned int cpu_core2_en       :  1;
        unsigned int cpu_core3_en       :  1;
        unsigned int cpu_core4_en       :  1;
        unsigned int cpu_core5_en       :  1;
        unsigned int cpu_core6_en       :  1;
        unsigned int cpu_core7_en       :  1;
        unsigned int cpu_core8_en       :  1;
        unsigned int cpu_core9_en       :  1;
        unsigned int cme0_en            :  1;
        unsigned int cme1_en            :  1;
        unsigned int slice0_en          :  1;
        unsigned int slice1_en          :  1;
        unsigned int slice2_slice3_en   :  1;
        unsigned int reserved_0         :  1;
        unsigned int cpu_cluster_nn_en  :  1;
        unsigned int gpu_tile_core0_en  :  1;
        unsigned int gpu_tile_core1_en  :  1;
        unsigned int gpu_tile_core2_en  :  1;
        unsigned int gpu_tile_core3_en  :  1;
        unsigned int gpu_tile_core4_en  :  1;
        unsigned int gpu_tile_core5_en  :  1;
        unsigned int gpu_tile_core6_en  :  1;
        unsigned int gpu_tile_core7_en  :  1;
        unsigned int gpu_tile_core8_en  :  1;
        unsigned int gpu_tile_core9_en  :  1;
        unsigned int gpu_tile_core10_en :  1;
        unsigned int gpu_tile_core11_en :  1;
        unsigned int gpu_tile_core12_en :  1;
        unsigned int gpu_tile_core13_en :  1;
        unsigned int gpu_tile_core14_en :  1;
    } reg;
} lpis_actrl_mrc_repair_en_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_core_15_en :  1;
        unsigned int gpu_tile_se_w_en_0  :  1;
        unsigned int gpu_tile_se_w_en_1  :  1;
        unsigned int gpu_tile_se_w_en_2  :  1;
        unsigned int gpu_tile_se_w_en_3  :  1;
        unsigned int gpu_tile_se_w_en_4  :  1;
        unsigned int gpu_tile_se_w_en_5  :  1;
        unsigned int gpu_tile_se_w_en_6  :  1;
        unsigned int gpu_tile_se_w_en_7  :  1;
        unsigned int gpu_tile_rtu0_en    :  1;
        unsigned int gpu_tile_rtu1_en    :  1;
        unsigned int gpu_tile_rtu2_en    :  1;
        unsigned int gpu_tile_rtu3_en    :  1;
        unsigned int gpu_tile_rtu4_en    :  1;
        unsigned int gpu_tile_rtu5_en    :  1;
        unsigned int gpu_tile_rtu6_en    :  1;
        unsigned int gpu_tile_rtu7_en    :  1;
        unsigned int gpu_tile_rtu8_en    :  1;
        unsigned int gpu_tile_rtu9_en    :  1;
        unsigned int gpu_tile_rtu10_en   :  1;
        unsigned int gpu_tile_rtu11_en   :  1;
        unsigned int gpu_tile_rtu12_en   :  1;
        unsigned int gpu_tile_rtu13_en   :  1;
        unsigned int gpu_tile_rtu14_en   :  1;
        unsigned int gpu_tile_rtu15_en   :  1;
        unsigned int gpu_tile_ne0_en     :  1;
        unsigned int gpu_tile_ne1_en     :  1;
        unsigned int gpu_tile_ne2_en     :  1;
        unsigned int gpu_tile_ne3_en     :  1;
        unsigned int gpu_tile_ne4_en     :  1;
        unsigned int gpu_tile_ne5_en     :  1;
        unsigned int gpu_tile_ne6_en     :  1;
    } reg;
} lpis_actrl_mrc_repair_en_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_ne_7_en                                  :  1;
        unsigned int gpu_cg_en                                         :  1;
        unsigned int gpu_subsys_en                                     :  1;
        unsigned int gpu_tile_se_wo_en_0                               :  1;
        unsigned int gpu_tile_se_wo_en_1                               :  1;
        unsigned int gpu_tile_se_wo_en_2                               :  1;
        unsigned int gpu_tile_se_wo_en_3                               :  1;
        unsigned int gpu_tile_se_wo_en_4                               :  1;
        unsigned int gpu_tile_se_wo_en_5                               :  1;
        unsigned int gpu_tile_se_wo_en_6                               :  1;
        unsigned int gpu_tile_se_wo_en_7                               :  1;
        unsigned int reserved_0                                        :  4;
        unsigned int mm1_dpu_part1_en                                  :  1;
        unsigned int mm1_dpu_part2_en                                  :  1;
        unsigned int mm1_dpu_part3_en                                  :  1;
        unsigned int mm1_disp_en                                       :  1;
        unsigned int mm1_vdec_en                                       :  1;
        unsigned int mm1_veu_en                                        :  1;
        unsigned int mm2_venc_en                                       :  1;
        unsigned int lpis_subsys_wrap_lpctrl_en                        :  1;
        unsigned int lms_en                                            :  1;
        unsigned int reserved_1                                        :  2;
        unsigned int peri_subsys_dcc_sysmem01_sysmeme23_cpu_subchip_en :  1;
        unsigned int reserved_2                                        :  1;
        unsigned int peril_iocp_en                                     :  1;
        unsigned int perir_iocp_en                                     :  1;
        unsigned int reserved_3                                        :  1;
        unsigned int gpu_subchip_en                                    :  1;
    } reg;
} lpis_actrl_mrc_repair_en_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_en              :  1;
        unsigned int hss1_usbdp_subsys_en :  1;
        unsigned int ufs_en               :  1;
        unsigned int hss2_en              :  1;
        unsigned int dsi_en               :  1;
        unsigned int csi_en               :  1;
        unsigned int miniisp_en           :  1;
        unsigned int audio_subsys_en      :  1;
        unsigned int sensorhub_en         :  1;
        unsigned int xrdc_en              :  1;
        unsigned int satellite_en         :  1;
        unsigned int npu_cu0_en           :  1;
        unsigned int npu_cu1_en           :  1;
        unsigned int npu_cu2_en           :  1;
        unsigned int npu_cu3_en           :  1;
        unsigned int npu_vdsp_en          :  1;
        unsigned int npu_subsys_en        :  1;
        unsigned int npu_bell_top_en      :  1;
        unsigned int ddra_en              :  1;
        unsigned int ddrb_en              :  1;
        unsigned int ddrc_en              :  1;
        unsigned int ddrd_en              :  1;
        unsigned int mm1_subsys_en        :  1;
        unsigned int isp_subsys_en        :  1;
        unsigned int isp_mcu_en           :  1;
        unsigned int isp_fe_hdr_en        :  1;
        unsigned int isp_fe_hres0_en      :  1;
        unsigned int isp_fe_hres1_en      :  1;
        unsigned int isp_pe_en            :  1;
        unsigned int isp_cve_la_en        :  1;
        unsigned int mm2_subsys_en        :  1;
        unsigned int reserved_0           :  1;
    } reg;
} lpis_actrl_mrc_repair_en_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_core0_para_dis       :  1;
        unsigned int cpu_core1_para_dis       :  1;
        unsigned int cpu_core2_para_dis       :  1;
        unsigned int cpu_core3_para_dis       :  1;
        unsigned int cpu_core4_para_dis       :  1;
        unsigned int cpu_core5_para_dis       :  1;
        unsigned int cpu_core6_para_dis       :  1;
        unsigned int cpu_core7_para_dis       :  1;
        unsigned int cpu_core8_para_dis       :  1;
        unsigned int cpu_core9_para_dis       :  1;
        unsigned int cme0_para_dis            :  1;
        unsigned int cme1_para_dis            :  1;
        unsigned int slice0_para_dis          :  1;
        unsigned int slice1_para_dis          :  1;
        unsigned int slice2_slice3_para_dis   :  1;
        unsigned int reserved_0               :  1;
        unsigned int cpu_cluster_nn_para_dis  :  1;
        unsigned int gpu_tile_core0_para_dis  :  1;
        unsigned int gpu_tile_core1_para_dis  :  1;
        unsigned int gpu_tile_core2_para_dis  :  1;
        unsigned int gpu_tile_core3_para_dis  :  1;
        unsigned int gpu_tile_core4_para_dis  :  1;
        unsigned int gpu_tile_core5_para_dis  :  1;
        unsigned int gpu_tile_core6_para_dis  :  1;
        unsigned int gpu_tile_core7_para_dis  :  1;
        unsigned int gpu_tile_core8_para_dis  :  1;
        unsigned int gpu_tile_core9_para_dis  :  1;
        unsigned int gpu_tile_core10_para_dis :  1;
        unsigned int gpu_tile_core11_para_dis :  1;
        unsigned int gpu_tile_core12_para_dis :  1;
        unsigned int gpu_tile_core13_para_dis :  1;
        unsigned int gpu_tile_core14_para_dis :  1;
    } reg;
} lpis_actrl_mrc_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_core_15_para_dis :  1;
        unsigned int gpu_tile_se_w_para_dis_0  :  1;
        unsigned int gpu_tile_se_w_para_dis_1  :  1;
        unsigned int gpu_tile_se_w_para_dis_2  :  1;
        unsigned int gpu_tile_se_w_para_dis_3  :  1;
        unsigned int gpu_tile_se_w_para_dis_4  :  1;
        unsigned int gpu_tile_se_w_para_dis_5  :  1;
        unsigned int gpu_tile_se_w_para_dis_6  :  1;
        unsigned int gpu_tile_se_w_para_dis_7  :  1;
        unsigned int gpu_tile_rtu0_para_dis    :  1;
        unsigned int gpu_tile_rtu1_para_dis    :  1;
        unsigned int gpu_tile_rtu2_para_dis    :  1;
        unsigned int gpu_tile_rtu3_para_dis    :  1;
        unsigned int gpu_tile_rtu4_para_dis    :  1;
        unsigned int gpu_tile_rtu5_para_dis    :  1;
        unsigned int gpu_tile_rtu6_para_dis    :  1;
        unsigned int gpu_tile_rtu7_para_dis    :  1;
        unsigned int gpu_tile_rtu8_para_dis    :  1;
        unsigned int gpu_tile_rtu9_para_dis    :  1;
        unsigned int gpu_tile_rtu10_para_dis   :  1;
        unsigned int gpu_tile_rtu11_para_dis   :  1;
        unsigned int gpu_tile_rtu12_para_dis   :  1;
        unsigned int gpu_tile_rtu13_para_dis   :  1;
        unsigned int gpu_tile_rtu14_para_dis   :  1;
        unsigned int gpu_tile_rtu15_para_dis   :  1;
        unsigned int gpu_tile_ne0_para_dis     :  1;
        unsigned int gpu_tile_ne1_para_dis     :  1;
        unsigned int gpu_tile_ne2_para_dis     :  1;
        unsigned int gpu_tile_ne3_para_dis     :  1;
        unsigned int gpu_tile_ne4_para_dis     :  1;
        unsigned int gpu_tile_ne5_para_dis     :  1;
        unsigned int gpu_tile_ne6_para_dis     :  1;
    } reg;
} lpis_actrl_mrc_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_tile_ne_7_para_dis    :  1;
        unsigned int gpu_cg_para_dis           :  1;
        unsigned int gpu_subsys_para_dis       :  1;
        unsigned int gpu_tile_se_wo_para_dis_0 :  1;
        unsigned int gpu_tile_se_wo_para_dis_1 :  1;
        unsigned int gpu_tile_se_wo_para_dis_2 :  1;
        unsigned int gpu_tile_se_wo_para_dis_3 :  1;
        unsigned int gpu_tile_se_wo_para_dis_4 :  1;
        unsigned int gpu_tile_se_wo_para_dis_5 :  1;
        unsigned int gpu_tile_se_wo_para_dis_6 :  1;
        unsigned int gpu_tile_se_wo_para_dis_7 :  1;
        unsigned int reserved_0                :  4;
        unsigned int mm1_dpu_part1_para_dis    :  1;
        unsigned int mm1_dpu_part2_para_dis    :  1;
        unsigned int mm1_dpu_part3_para_dis    :  1;
        unsigned int mm1_disp_para_dis         :  1;
        unsigned int mm1_vdec_para_dis         :  1;
        unsigned int mm1_veu_para_dis          :  1;
        unsigned int mm2_venc_para_dis         :  1;
        unsigned int reserved_1                : 10;
    } reg;
} lpis_actrl_mrc_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart_c7_mux_sel :  5;
        unsigned int uart_c6_mux_sel :  5;
        unsigned int uart_c5_mux_sel :  5;
        unsigned int reserved_0      :  1;
        unsigned int _bm_            : 16;
    } reg;
} lpis_actrl_uart_mux_sel0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart_c13_mux_sel             :  3;
        unsigned int peri_2_lpis_uart_c13_mux_sel :  5;
        unsigned int uart_c14_mux_sel             :  3;
        unsigned int peri_2_lpis_uart_c14_mux_sel :  5;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_uart_mux_sel1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis2uha_ret_dmem_sd :  1;
        unsigned int lpis2uha_ret_tmem_sd :  1;
        unsigned int reserved_0           : 14;
        unsigned int _bm_                 : 16;
    } reg;
} lpis_actrl_uha_mem_sd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_dfx_dump_gather_done : 32;
    } reg;
} lpis_actrl_sh_dfx_dump_gather_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_dfx_sys_status : 32;
    } reg;
} lpis_actrl_sh_dfx_sys_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_sh_iso_en    :  1;
        unsigned int sc_sh_mtcmos_en :  1;
        unsigned int reserved_0      : 14;
        unsigned int _bm_            : 16;
    } reg;
} lpis_actrl_sh_lp_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_sh_mem_sd     :  1;
        unsigned int sc_sh_ret_mem_sd :  5;
        unsigned int reserved_0       : 10;
        unsigned int _bm_             : 16;
    } reg;
} lpis_actrl_sh_mem_sd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_sh_mem_ds     :  1;
        unsigned int sc_sh_ret_mem_ds :  5;
        unsigned int reserved_0       : 10;
        unsigned int _bm_             : 16;
    } reg;
} lpis_actrl_sh_mem_ds_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_mem_ds_ack     :  1;
        unsigned int sh_ret_mem_ds_ack :  5;
        unsigned int reserved_0        :  2;
        unsigned int sh_mem_sd_ack     :  1;
        unsigned int sh_ret_mem_sd_ack :  5;
        unsigned int reserved_1        :  2;
        unsigned int sh_mtcmos_ack     :  1;
        unsigned int reserved_2        : 15;
    } reg;
} lpis_actrl_sh_lp_mem_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xctrl_ddr_ret_mem_sd :  1;
        unsigned int sc_xctrl_ddr_ret_mem_ds :  1;
        unsigned int reserved_0              : 14;
        unsigned int _bm_                    : 16;
    } reg;
} lpis_actrl_mem_lpctrl_xctrl_ddr_ret_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xctrl_ddr_ret_mem_sd_ack :  1;
        unsigned int xctrl_ddr_ret_mem_ds_ack :  1;
        unsigned int reserved_0               : 30;
    } reg;
} lpis_actrl_mem_status_xctrl_ddr_ret_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xctrl_cpu_ret_mem_sd :  1;
        unsigned int sc_xctrl_cpu_ret_mem_ds :  1;
        unsigned int reserved_0              : 14;
        unsigned int _bm_                    : 16;
    } reg;
} lpis_actrl_mem_lpctrl_xctrl_cpu_ret_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xctrl_cpu_ret_mem_sd_ack :  1;
        unsigned int xctrl_cpu_ret_mem_ds_ack :  1;
        unsigned int reserved_0               : 30;
    } reg;
} lpis_actrl_mem_status_xctrl_cpu_ret_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_status  : 32;
    } reg;
} lpis_actrl_sh_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lpis2broadcast_ndb_mst_autogate_byp   :  1;
        unsigned int reserved_0                            :  1;
        unsigned int lpis2broadcast_ndb_slv_ost_zero_force :  1;
        unsigned int lpis2broadcast_ndb_slv_autogate_byp   :  1;
        unsigned int reserved_1                            : 28;
    } reg;
} lpis_actrl_lpis2broadcast_ndb_async_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0                  :  1;
        unsigned int lpis2broadcast_ndb_mst_busy :  1;
        unsigned int lpis2broadcast_ndb_slv_busy :  1;
        unsigned int lpis2broadcast_ndb_mst_dfx  :  5;
        unsigned int lpis2broadcast_ndb_slv_dfx  :  5;
        unsigned int reserved_1                  : 19;
    } reg;
} lpis_actrl_lpis2broadcast_ndb_async_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int strongbox_sec_io      :  1;
        unsigned int strongbox_sec_io_lock :  1;
        unsigned int reserved_0            : 30;
    } reg;
} lpis_actrl_strongbox_sec_io_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_s_wakeup_mask_l : 16;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_actrl_intr_ipc_s_wakeup_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_s_wakeup_mask_h : 16;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_actrl_intr_ipc_s_wakeup_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_ipc_s_wakeup_mask_st : 32;
    } reg;
} lpis_actrl_intr_ipc_s_wakeup_mask_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mxif_b_ch_idle        :  1;
        unsigned int mxif_r_ch_idle        :  1;
        unsigned int mxif_rch_oclk_lp_req  :  1;
        unsigned int mxif_rch_lp_req       :  1;
        unsigned int mxif_bch_oclk_lp_req  :  1;
        unsigned int mxif_bch_lp_req       :  1;
        unsigned int mxif_wch_oclk_lp_req  :  1;
        unsigned int mxif_wch_lp_req       :  1;
        unsigned int mxif_awch_oclk_lp_req :  1;
        unsigned int mxif_awch_lp_req      :  1;
        unsigned int mxif_arch_oclk_lp_req :  1;
        unsigned int mxif_arch_lp_req      :  1;
        unsigned int sbiu_lp_req           :  1;
        unsigned int dmac_lp_req           :  1;
        unsigned int ch_lp_req             :  8;
        unsigned int reserved_0            : 10;
    } reg;
} lpis_actrl_lpis_dmac_lowpower_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_num_i :  3;
        unsigned int reserved_0     : 29;
    } reg;
} lpis_actrl_lpis_dmac_debug_ch_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_rd_arb_req_m1     :  8;
        unsigned int debug_ch_wr_arb_req_m1     :  8;
        unsigned int debug_grant_index_aw_ch_m1 :  5;
        unsigned int debug_grant_index_ar_ch_m1 :  5;
        unsigned int reserved_0                 :  6;
    } reg;
} lpis_actrl_lpis_dmac_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_ch_en                           :  8;
        unsigned int debug_ch_suspended                    :  1;
        unsigned int debug_ch_aborted                      :  1;
        unsigned int debug_ch_shadowreg_or_lli_invalid_err :  1;
        unsigned int debug_ch_dst_is_in_str                :  1;
        unsigned int debug_ch_src_is_in_str                :  1;
        unsigned int debug_ch_dst_trans_req                :  1;
        unsigned int debug_ch_src_trans_req                :  1;
        unsigned int debug_ch_dma_tfr_done                 :  1;
        unsigned int debug_ch_dst_trans_done               :  1;
        unsigned int debug_ch_src_trans_done               :  1;
        unsigned int debug_ch_blk_tfr_done                 :  1;
        unsigned int debug_ch_dst_blk_tfr_done             :  1;
        unsigned int debug_ch_src_blk_tfr_done             :  1;
        unsigned int debug_ch_lli_rd_req_m1                :  8;
        unsigned int reserved_0                            :  3;
    } reg;
} lpis_actrl_lpis_dmac_debug_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmac_busy       :  1;
        unsigned int dmac_slvif_busy :  1;
        unsigned int reserved_0      : 30;
    } reg;
} lpis_actrl_lpis_dmac_debug_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sh_aitp_mem_ds_ack :  1;
        unsigned int sh_aitp_mem_sd_ack :  1;
        unsigned int sc_sh_aitp_mem_ds  :  1;
        unsigned int sc_sh_aitp_mem_sd  :  1;
        unsigned int reserved_0         : 12;
        unsigned int _bm_               : 16;
    } reg;
} lpis_actrl_sh_aitp_mem_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_ctrl_sw      : 31;
        unsigned int dbg_ctrl_sw_lock :  1;
    } reg;
} lpis_actrl_dbg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fail_pmid_lpis_apb :  8;
        unsigned int perror_lpis_apb    :  1;
        unsigned int reserved_0         : 23;
    } reg;
} lpis_actrl_nsfw_lpis_apb_result_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fail_paddr_lpis_apb : 32;
    } reg;
} lpis_actrl_nsfw_lpis_apb_result_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fail_pmid_lms_apb :  8;
        unsigned int perror_lms_apb    :  1;
        unsigned int reserved_0        : 23;
    } reg;
} lpis_actrl_nsfw_lms_apb_result_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fail_paddr_lms_apb : 32;
    } reg;
} lpis_actrl_nsfw_lms_apb_result_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_lpis_apb_clear :  1;
        unsigned int nsfw_lms_apb_clear  :  1;
        unsigned int reserved_0          : 30;
    } reg;
} lpis_actrl_nsfw_lpis_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_busy                  :  1;
        unsigned int xrse_e100_core0ppuhwstat   : 11;
        unsigned int xrse_e100_clusterppuhwstat : 19;
        unsigned int reserved_0                 :  1;
    } reg;
} lpis_actrl_xrse_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfxmisc_testpin_sel_cfg :  6;
        unsigned int reserved_0              : 26;
    } reg;
} lpis_actrl_dfxmisc_testpin_sel_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_hd_mode_override :  1;
        unsigned int reserved_0               : 31;
    } reg;
} lpis_actrl_testpin_hd_mode_override_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_72_mask_en :  1;
        unsigned int intr_to_lpmcu_73_mask_en :  1;
        unsigned int intr_to_lpmcu_74_mask_en :  1;
        unsigned int reserved_0               : 13;
        unsigned int _bm_                     : 16;
    } reg;
} lpis_actrl_intr_to_lpmcu_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_72_mask_status :  1;
        unsigned int intr_to_lpmcu_73_mask_status :  1;
        unsigned int intr_to_lpmcu_74_mask_status :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} lpis_actrl_intr_to_lpmcu_mask_status_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_lpmcu_72_raw_status :  1;
        unsigned int intr_to_lpmcu_73_raw_status :  1;
        unsigned int intr_to_lpmcu_74_raw_status :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} lpis_actrl_intr_to_lpmcu_raw_status_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_169_mask_en :  6;
        unsigned int reserved_0                      : 10;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_169_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_169_mask_status :  6;
        unsigned int reserved_0                          : 26;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_169_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_169_raw_status :  6;
        unsigned int reserved_0                         : 26;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_169_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_181_mask_en : 15;
        unsigned int reserved_0                      :  1;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_181_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_181_mask_status : 15;
        unsigned int reserved_0                          : 17;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_181_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_181_raw_status : 15;
        unsigned int reserved_0                         : 17;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_181_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_201_mask_en :  7;
        unsigned int reserved_0                      :  9;
        unsigned int _bm_                            : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_201_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_201_mask_status :  7;
        unsigned int reserved_0                          : 25;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_201_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_201_raw_status :  7;
        unsigned int reserved_0                         : 25;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_201_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_74_mask_en :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_74_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_74_mask_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_74_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_74_raw_status :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_74_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_75_mask_en :  1;
        unsigned int reserved_0                   : 15;
        unsigned int _bm_                         : 16;
    } reg;
} lpis_actrl_intr_to_sensorhub_75_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_75_mask_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_75_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_sensorhub_75_raw_status :  1;
        unsigned int reserved_0                      : 31;
    } reg;
} lpis_actrl_intr_to_sensorhub_75_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int timestamp_intr_threshold_low : 32;
    } reg;
} lpis_actrl_timestamp_intr_threshold_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int timestamp_intr_threshold_high      : 31;
        unsigned int timestamp_threshold_configure_done :  1;
    } reg;
} lpis_actrl_timestamp_intr_threshold_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timestamp_sh_mask_status    :  1;
        unsigned int intr_timestamp_lpmcu_mask_status :  1;
        unsigned int intr_timestamp_wkup_mask_status  :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} lpis_actrl_intr_timestamp_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timestamp_raw_status :  1;
        unsigned int reserved_0                : 31;
    } reg;
} lpis_actrl_intr_timestamp_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_reg : 32;
    } reg;
} lpis_actrl_version_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_96_raw_status : 32;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_96_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_rsv_ns  : 16;
        unsigned int _bm_       : 16;
    } reg;
} lpis_actrl_sc_rsv_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_96_mask_status : 32;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_96_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_lpmcu_96_mask_en : 16;
        unsigned int _bm_                           : 16;
    } reg;
} lpis_actrl_intr_merge_to_lpmcu_96_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int actrl_secure_reserve : 32;
    } reg;
} lpis_actrl_actrl_secure_reserve_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_rsv_s   : 16;
        unsigned int _bm_       : 16;
    } reg;
} lpis_actrl_sc_rsv_s_t;

#endif
