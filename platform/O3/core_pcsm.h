/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for core_pcsm
 *
 */

#ifndef __CORE_PCSM_REGIF_H__
#define __CORE_PCSM_REGIF_H__

#define CORE_PCSM_GPC_REQ_POLL_MSK                     0x0004
#define CORE_PCSM_GPC_REQ_POLL_MSK_PU_REQ_POLL_MSK_SHIFT                       0
#define CORE_PCSM_GPC_REQ_POLL_MSK_PU_REQ_POLL_MSK_MASK                        0x00000001
#define CORE_PCSM_INTR_MSK                             0x0008
#define CORE_PCSM_INTR_MSK_INTR_MSK_SHIFT                                      0
#define CORE_PCSM_INTR_MSK_INTR_MSK_MASK                                       0x00000001
#define CORE_PCSM_INTR_CLR_PU                          0x000c
#define CORE_PCSM_INTR_CLR_PU_INTR_CLR_PU_GPC_SHIFT                            0
#define CORE_PCSM_INTR_CLR_PU_INTR_CLR_PU_GPC_MASK                             0x00000001
#define CORE_PCSM_INTR_CLR_PU_INTR_CLR_PD_GPC_SHIFT                            1
#define CORE_PCSM_INTR_CLR_PU_INTR_CLR_PD_GPC_MASK                             0x00000002
#define CORE_PCSM_INTR_PU                              0x0010
#define CORE_PCSM_INTR_PU_INTR_PU_GPC_SHIFT                                    0
#define CORE_PCSM_INTR_PU_INTR_PU_GPC_MASK                                     0x00000001
#define CORE_PCSM_INTR_PU_INTR_PD_GPC_SHIFT                                    1
#define CORE_PCSM_INTR_PU_INTR_PD_GPC_MASK                                     0x00000002
#define CORE_PCSM_INTR_PU_GPC_PWR_ON_DONE_SHIFT                                2
#define CORE_PCSM_INTR_PU_GPC_PWR_ON_DONE_MASK                                 0x00000004
#define CORE_PCSM_INTR_PU_GPC_PWR_OFF_DONE_SHIFT                               3
#define CORE_PCSM_INTR_PU_GPC_PWR_OFF_DONE_MASK                                0x00000008
#define CORE_PCSM_GPC_STAT                             0x0014
#define CORE_PCSM_GPC_STAT1                            0x0018
#define CORE_PCSM_GPC_CTRL0                            0x0020
#define CORE_PCSM_GPC_CTRL0_MEM_ISO_CHG_SHIFT                                  0
#define CORE_PCSM_GPC_CTRL0_MEM_ISO_CHG_MASK                                   0x00000001
#define CORE_PCSM_GPC_CTRL0_SC_GPC_BYPASS_SHIFT                                1
#define CORE_PCSM_GPC_CTRL0_SC_GPC_BYPASS_MASK                                 0x00000002
#define CORE_PCSM_GPC_CTRL0_MTCMOS_WAIT_TIMEOUT_SHIFT                          2
#define CORE_PCSM_GPC_CTRL0_MTCMOS_WAIT_TIMEOUT_MASK                           0x00000ffc
#define CORE_PCSM_GPC_CTRL0_SD_WAIT_TIMEOUT_SHIFT                              12
#define CORE_PCSM_GPC_CTRL0_SD_WAIT_TIMEOUT_MASK                               0x003ff000
#define CORE_PCSM_GPC_CTRL0_MRB_WAIT_TIMEOUT_SHIFT                             22
#define CORE_PCSM_GPC_CTRL0_MRB_WAIT_TIMEOUT_MASK                              0xffc00000
#define CORE_PCSM_GPC_CTRL1                            0x0024
#define CORE_PCSM_GPC_CTRL1_BUS_PD_TIMEOUT_SHIFT                               0
#define CORE_PCSM_GPC_CTRL1_BUS_PD_TIMEOUT_MASK                                0x000003ff
#define CORE_PCSM_GPC_CTRL1_DEBOUNCE_IN_CFG_SHIFT                              10
#define CORE_PCSM_GPC_CTRL1_DEBOUNCE_IN_CFG_MASK                               0x00003c00
#define CORE_PCSM_GPC_CTRL1_DEBOUNCE_OUT_CFG_SHIFT                             14
#define CORE_PCSM_GPC_CTRL1_DEBOUNCE_OUT_CFG_MASK                              0x0003c000
#define CORE_PCSM_GPC_CTRL1_DEBOUNCEBYPASS_SHIFT                               18
#define CORE_PCSM_GPC_CTRL1_DEBOUNCEBYPASS_MASK                                0x00040000
#define CORE_PCSM_GPC_CTRL1_STEP_TIME_SHIFT                                    19
#define CORE_PCSM_GPC_CTRL1_STEP_TIME_MASK                                     0x07f80000
#define CORE_PCSM_GPC_CTRL1_CPU_GPC_INUSE_SHIFT                                27
#define CORE_PCSM_GPC_CTRL1_CPU_GPC_INUSE_MASK                                 0x08000000
#define CORE_PCSM_GPC_CTRL1_GT_AUTO_CLK_GPC_BYPASS_SHIFT                       28
#define CORE_PCSM_GPC_CTRL1_GT_AUTO_CLK_GPC_BYPASS_MASK                        0x10000000
#define CORE_PCSM_GPC_CTRL1_LP_SYNC_BYPASS_SHIFT                               29
#define CORE_PCSM_GPC_CTRL1_LP_SYNC_BYPASS_MASK                                0x20000000
#define CORE_PCSM_GPC_CTRL1_ISO_RST_CHG_SHIFT                                  30
#define CORE_PCSM_GPC_CTRL1_ISO_RST_CHG_MASK                                   0x40000000
#define CORE_PCSM_GPC_CTRL1_STAT_ACK_BYPASS_SHIFT                              31
#define CORE_PCSM_GPC_CTRL1_STAT_ACK_BYPASS_MASK                               0x80000000
#define CORE_PCSM_GPC_STAT_DEBUG                       0x0028
#define CORE_PCSM_GPC_STAT_DEBUG_GPC_STATE_DEBUG_SHIFT                         0
#define CORE_PCSM_GPC_STAT_DEBUG_GPC_STATE_DEBUG_MASK                          0x00000003
#define CORE_PCSM_GPC_SOFT_CTRL                        0x002c
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MTCMOS_EN_SHIFT                             0
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MTCMOS_EN_MASK                              0x00000001
#define CORE_PCSM_GPC_SOFT_CTRL_SC_ISO_EN_SHIFT                                1
#define CORE_PCSM_GPC_SOFT_CTRL_SC_ISO_EN_MASK                                 0x00000002
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MRB_REQ_SHIFT                               2
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MRB_REQ_MASK                                0x00000004
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MEM_SD_SHIFT                                3
#define CORE_PCSM_GPC_SOFT_CTRL_SC_MEM_SD_MASK                                 0x00000008
#define CORE_PCSM_GPC_SOFT_CTRL_SC_BUS_IDLE_REQ_SHIFT                          6
#define CORE_PCSM_GPC_SOFT_CTRL_SC_BUS_IDLE_REQ_MASK                           0x00000040
#define CORE_PCSM_MTCMOS_ACK_PD_BYPASS                 0x0034
#define CORE_PCSM_MTCMOS_ACK_PD_BYPASS_MTCMOS_ACK_PD_BYPASS_SHIFT              0
#define CORE_PCSM_MTCMOS_ACK_PD_BYPASS_MTCMOS_ACK_PD_BYPASS_MASK               0x00000001
#define CORE_PCSM_GPC_CTRL2                            0x0038
#define CORE_PCSM_GPC_CTRL2_BUS_PD_WAIT_TIMEOUT_ADD_SHIFT                      0
#define CORE_PCSM_GPC_CTRL2_BUS_PD_WAIT_TIMEOUT_ADD_MASK                       0x0000001f
#define CORE_PCSM_GPC_CTRL2_MTCMOS_WAIT_TIMEOUT_ADD_SHIFT                      5
#define CORE_PCSM_GPC_CTRL2_MTCMOS_WAIT_TIMEOUT_ADD_MASK                       0x000003e0
#define CORE_PCSM_GPC_CTRL2_SD_WAIT_TIMEOUT_ADD_SHIFT                          10
#define CORE_PCSM_GPC_CTRL2_SD_WAIT_TIMEOUT_ADD_MASK                           0x00007c00
#define CORE_PCSM_GPC_CTRL2_MRB_WAIT_TIMEOUT_ADD_SHIFT                         15
#define CORE_PCSM_GPC_CTRL2_MRB_WAIT_TIMEOUT_ADD_MASK                          0x000f8000
#define CORE_PCSM_PCSM_CTRL                            0x0800
#define CORE_PCSM_PCSM_CTRL_PU_REQ_BYPASS_SHIFT                                0
#define CORE_PCSM_PCSM_CTRL_PU_REQ_BYPASS_MASK                                 0x00000001
#define CORE_PCSM_PCSM_CTRL_PU_REQ_SOFT_SHIFT                                  1
#define CORE_PCSM_PCSM_CTRL_PU_REQ_SOFT_MASK                                   0x00000002
#define CORE_PCSM_PCSM_CTRL_SD_REQ_BYPASS_SHIFT                                4
#define CORE_PCSM_PCSM_CTRL_SD_REQ_BYPASS_MASK                                 0x00000010
#define CORE_PCSM_PCSM_CTRL_SD_REQ_SOFT_SHIFT                                  5
#define CORE_PCSM_PCSM_CTRL_SD_REQ_SOFT_MASK                                   0x00000020
#define CORE_PCSM_PCSM_CTRL_MEM_CTRL_BYPASS_SHIFT                              16
#define CORE_PCSM_PCSM_CTRL_MEM_CTRL_BYPASS_MASK                               0x00010000
#define CORE_PCSM_PCSM_CTRL_TIMEOUT_BYPASS_SHIFT                               18
#define CORE_PCSM_PCSM_CTRL_TIMEOUT_BYPASS_MASK                                0x00040000
#define CORE_PCSM_PCSM_CTRL_ERR_FLAG_BYPASS_SHIFT                              20
#define CORE_PCSM_PCSM_CTRL_ERR_FLAG_BYPASS_MASK                               0x00100000
#define CORE_PCSM_PCSM_CTRL_QSM_DELAY_BYPASS_SHIFT                             24
#define CORE_PCSM_PCSM_CTRL_QSM_DELAY_BYPASS_MASK                              0x01000000
#define CORE_PCSM_PCSM_CTRL_PWR_ON_FLAG_LOCK_BYPASS_SHIFT                      28
#define CORE_PCSM_PCSM_CTRL_PWR_ON_FLAG_LOCK_BYPASS_MASK                       0x10000000
#define CORE_PCSM_PWRQ_TIMEOUT_THR                     0x0804
#define CORE_PCSM_PWRQ_TIMEOUT_THR_PWRQ_TIMEOUT_THR_SHIFT                      0
#define CORE_PCSM_PWRQ_TIMEOUT_THR_PWRQ_TIMEOUT_THR_MASK                       0x00ffffff
#define CORE_PCSM_PCSMPACCEPT_DELAY_THR                0x0808
#define CORE_PCSM_PCSMPACCEPT_DELAY_THR_PCSMPACCEPT_DELAY_THR_SHIFT            0
#define CORE_PCSM_PCSMPACCEPT_DELAY_THR_PCSMPACCEPT_DELAY_THR_MASK             0x0000003f
#define CORE_PCSM_SDO_TIMEOUT_THR                      0x080c
#define CORE_PCSM_SDO_TIMEOUT_THR_SDO_TIMEOUT_THR_SHIFT                        0
#define CORE_PCSM_SDO_TIMEOUT_THR_SDO_TIMEOUT_THR_MASK                         0x000fffff
#define CORE_PCSM_DSO_TIMEOUT_THR                      0x0810
#define CORE_PCSM_DSO_TIMEOUT_THR_DSO_TIMEOUT_THR_SHIFT                        0
#define CORE_PCSM_DSO_TIMEOUT_THR_DSO_TIMEOUT_THR_MASK                         0x000fffff
#define CORE_PCSM_MEM_OFF_MIN_TIME_THR                 0x0814
#define CORE_PCSM_MEM_OFF_MIN_TIME_THR_MEM_OFF_MIN_TIME_THR_SHIFT              0
#define CORE_PCSM_MEM_OFF_MIN_TIME_THR_MEM_OFF_MIN_TIME_THR_MASK               0x000fffff
#define CORE_PCSM_MEM_OFF_MIN_TIME_THR_MEM_OFF_MIN_TIME_FLAG_BYPASS_SHIFT      31
#define CORE_PCSM_MEM_OFF_MIN_TIME_THR_MEM_OFF_MIN_TIME_FLAG_BYPASS_MASK       0x80000000
#define CORE_PCSM_MEM_CTRL_CFG                         0x0820
#define CORE_PCSM_MEM_CTRL_CFG_MEM_CTRL_CFG_SHIFT                              0
#define CORE_PCSM_MEM_CTRL_CFG_MEM_CTRL_CFG_MASK                               0x000001ff
#define CORE_PCSM_MEM_CTRL_SOFT_SD                     0x0840
#define CORE_PCSM_MEM_CTRL_SOFT_SD_MEM_CTRL_SOFT_SHIFT                         0
#define CORE_PCSM_MEM_CTRL_SOFT_SD_MEM_CTRL_SOFT_MASK                          0x00000007
#define CORE_PCSM_PCSM_PCHANNEL                        0x0860
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPREQ_SHIFT                                 0
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPREQ_MASK                                  0x00000001
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_SHIFT                              1
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_MASK                               0x00000002
#define CORE_PCSM_PCSM_PCHANNEL_PCSM_IDLE_SHIFT                                4
#define CORE_PCSM_PCSM_PCHANNEL_PCSM_IDLE_MASK                                 0x00000010
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPSTATE_SHIFT                               8
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPSTATE_MASK                                0x00000f00
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_BYPASS_SHIFT                       16
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_BYPASS_MASK                        0x00010000
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_SOFT_SHIFT                         17
#define CORE_PCSM_PCSM_PCHANNEL_PCSMPACCEPT_SOFT_MASK                          0x00020000
#define CORE_PCSM_PCSM_QCHANNEL                        0x0864
#define CORE_PCSM_PCSM_QCHANNEL_CLKQREQN_SHIFT                                 0
#define CORE_PCSM_PCSM_QCHANNEL_CLKQREQN_MASK                                  0x00000001
#define CORE_PCSM_PCSM_QCHANNEL_CLKQACCEPTN_SHIFT                              1
#define CORE_PCSM_PCSM_QCHANNEL_CLKQACCEPTN_MASK                               0x00000002
#define CORE_PCSM_PCSM_QCHANNEL_CLKQDENY_SHIFT                                 2
#define CORE_PCSM_PCSM_QCHANNEL_CLKQDENY_MASK                                  0x00000004
#define CORE_PCSM_PCSM_QCHANNEL_CLKQACTIVE_SHIFT                               3
#define CORE_PCSM_PCSM_QCHANNEL_CLKQACTIVE_MASK                                0x00000008
#define CORE_PCSM_PCSM_QCHANNEL_QSMIDLE_SHIFT                                  4
#define CORE_PCSM_PCSM_QCHANNEL_QSMIDLE_MASK                                   0x00000010
#define CORE_PCSM_PCSM_QCHANNEL_CLKQ_BYPASS_SHIFT                              12
#define CORE_PCSM_PCSM_QCHANNEL_CLKQ_BYPASS_MASK                               0x00001000
#define CORE_PCSM_PCSM_QCHANNEL_CLKQREQN_SOFT_SHIFT                            13
#define CORE_PCSM_PCSM_QCHANNEL_CLKQREQN_SOFT_MASK                             0x00002000
#define CORE_PCSM_PCSM_QCHANNEL_QSM_DELAY_CNT_SHIFT                            16
#define CORE_PCSM_PCSM_QCHANNEL_QSM_DELAY_CNT_MASK                             0x00ff0000
#define CORE_PCSM_PCSM_PU_REQ                          0x0868
#define CORE_PCSM_PCSM_PU_REQ_PCSM_PU_REQ_SHIFT                                0
#define CORE_PCSM_PCSM_PU_REQ_PCSM_PU_REQ_MASK                                 0x00000001
#define CORE_PCSM_PPUHWSTAT                            0x086c
#define CORE_PCSM_PPUHWSTAT_PPUHWSTAT_SHIFT                                    0
#define CORE_PCSM_PPUHWSTAT_PPUHWSTAT_MASK                                     0x0000ffff
#define CORE_PCSM_CPU_LP_STATE                         0x0880
#define CORE_PCSM_CPU_LP_STATE_MTCMOS_ACK_PU_SHIFT                             0
#define CORE_PCSM_CPU_LP_STATE_MTCMOS_ACK_PU_MASK                              0x00000001
#define CORE_PCSM_CPU_LP_STATE_MTCMOS_ACK_PD_SHIFT                             1
#define CORE_PCSM_CPU_LP_STATE_MTCMOS_ACK_PD_MASK                              0x00000002
#define CORE_PCSM_CPU_LP_STATE_MEM_SDO_SHIFT                                   16
#define CORE_PCSM_CPU_LP_STATE_MEM_SDO_MASK                                    0x00010000
#define CORE_PCSM_CPU_LP_STATE_MEM_DSO_SHIFT                                   20
#define CORE_PCSM_CPU_LP_STATE_MEM_DSO_MASK                                    0x00100000
#define CORE_PCSM_CPU_LP_STATE_PCSM_ISO_STATE_SHIFT                            24
#define CORE_PCSM_CPU_LP_STATE_PCSM_ISO_STATE_MASK                             0x01000000
#define CORE_PCSM_MEM_CTRL                             0x08c0
#define CORE_PCSM_MEM_CTRL_MEM_CTRL_SHIFT                                      0
#define CORE_PCSM_MEM_CTRL_MEM_CTRL_MASK                                       0x00000007
#define CORE_PCSM_PCSM_CTRL_DUMMY                      0x08e0
#define CORE_PCSM_PCSM_STAT_DUMMY                      0x08e4
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_RAW              0x0900
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_RAW_INTR_PWRDN_FLAG_SRC_RAW_SHIFT        0
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_FORCE            0x0904
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_FORCE_INTR_PWRDN_FLAG_SRC_RAW_SHIFT      0
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_MASK             0x0908
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_MASK_INTR_PWRDN_FLAG_SRC_MASK_SHIFT      0
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_MASK_INTR_PWRDN_FLAG_SRC_MASK_MASK       0x00000001
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_STATUS           0x090c
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_STATUS_INTR_PWRDN_FLAG_SRC_STATUS_SHIFT  0
#define CORE_PCSM_INTR_PWRDN_FLAG_INT_STATUS_INTR_PWRDN_FLAG_SRC_STATUS_MASK   0x00000001
#define CORE_PCSM_INTR_ERR_FLAG_INT_RAW                0x0910
#define CORE_PCSM_INTR_ERR_FLAG_INT_RAW_INTR_ERR_FLAG_SRC_RAW_SHIFT            0
#define CORE_PCSM_INTR_ERR_FLAG_INT_FORCE              0x0914
#define CORE_PCSM_INTR_ERR_FLAG_INT_FORCE_INTR_ERR_FLAG_SRC_RAW_SHIFT          0
#define CORE_PCSM_INTR_ERR_FLAG_INT_MASK               0x0918
#define CORE_PCSM_INTR_ERR_FLAG_INT_MASK_INTR_ERR_FLAG_SRC_MASK_SHIFT          0
#define CORE_PCSM_INTR_ERR_FLAG_INT_MASK_INTR_ERR_FLAG_SRC_MASK_MASK           0x00000001
#define CORE_PCSM_INTR_ERR_FLAG_INT_STATUS             0x091c
#define CORE_PCSM_INTR_ERR_FLAG_INT_STATUS_INTR_ERR_FLAG_SRC_STATUS_SHIFT      0
#define CORE_PCSM_INTR_ERR_FLAG_INT_STATUS_INTR_ERR_FLAG_SRC_STATUS_MASK       0x00000001
#define CORE_PCSM_INTR_TIMEOUT_INT_RAW                 0x0920
#define CORE_PCSM_INTR_TIMEOUT_INT_RAW_INTR_TIMEOUT_SRC_RAW_SHIFT              0
#define CORE_PCSM_INTR_TIMEOUT_INT_FORCE               0x0924
#define CORE_PCSM_INTR_TIMEOUT_INT_FORCE_INTR_TIMEOUT_SRC_RAW_SHIFT            0
#define CORE_PCSM_INTR_TIMEOUT_INT_MASK                0x0928
#define CORE_PCSM_INTR_TIMEOUT_INT_MASK_INTR_TIMEOUT_SRC_MASK_SHIFT            0
#define CORE_PCSM_INTR_TIMEOUT_INT_MASK_INTR_TIMEOUT_SRC_MASK_MASK             0x00000001
#define CORE_PCSM_INTR_TIMEOUT_INT_STATUS              0x092c
#define CORE_PCSM_INTR_TIMEOUT_INT_STATUS_INTR_TIMEOUT_SRC_STATUS_SHIFT        0
#define CORE_PCSM_INTR_TIMEOUT_INT_STATUS_INTR_TIMEOUT_SRC_STATUS_MASK         0x00000001
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_RAW             0x0930
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_RAW_INTR_SDO_TIMEOUT_SRC_RAW_SHIFT      0
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_FORCE           0x0934
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_FORCE_INTR_SDO_TIMEOUT_SRC_RAW_SHIFT    0
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_MASK            0x0938
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_MASK_INTR_SDO_TIMEOUT_SRC_MASK_SHIFT    0
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_MASK_INTR_SDO_TIMEOUT_SRC_MASK_MASK     0x00000001
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_STATUS          0x093c
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_STATUS_INTR_SDO_TIMEOUT_SRC_STATUS_SHIFT 0
#define CORE_PCSM_INTR_SDO_TIMEOUT_INT_STATUS_INTR_SDO_TIMEOUT_SRC_STATUS_MASK  0x00000001
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_RAW             0x0940
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_RAW_INTR_DSO_TIMEOUT_SRC_RAW_SHIFT      0
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_FORCE           0x0944
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_FORCE_INTR_DSO_TIMEOUT_SRC_RAW_SHIFT    0
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_MASK            0x0948
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_MASK_INTR_DSO_TIMEOUT_SRC_MASK_SHIFT    0
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_MASK_INTR_DSO_TIMEOUT_SRC_MASK_MASK     0x00000001
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_STATUS          0x094c
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_STATUS_INTR_DSO_TIMEOUT_SRC_STATUS_SHIFT 0
#define CORE_PCSM_INTR_DSO_TIMEOUT_INT_STATUS_INTR_DSO_TIMEOUT_SRC_STATUS_MASK  0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int pu_req_poll_msk :  1;
        unsigned int reserved_0      : 15;
        unsigned int _bm_            : 16;
    } reg;
} core_pcsm_gpc_req_poll_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_msk   :  1;
        unsigned int reserved_0 : 15;
        unsigned int _bm_       : 16;
    } reg;
} core_pcsm_intr_msk_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_clr_pu_gpc :  1;
        unsigned int intr_clr_pd_gpc :  1;
        unsigned int reserved_0      : 14;
        unsigned int _bm_            : 16;
    } reg;
} core_pcsm_intr_clr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pu_gpc      :  1;
        unsigned int intr_pd_gpc      :  1;
        unsigned int gpc_pwr_on_done  :  1;
        unsigned int gpc_pwr_off_done :  1;
        unsigned int reserved_0       : 28;
    } reg;
} core_pcsm_intr_pu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpc_stat   : 32;
    } reg;
} core_pcsm_gpc_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpc_stat1  : 32;
    } reg;
} core_pcsm_gpc_stat1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_iso_chg         :  1;
        unsigned int sc_gpc_bypass       :  1;
        unsigned int mtcmos_wait_timeout : 10;
        unsigned int sd_wait_timeout     : 10;
        unsigned int mrb_wait_timeout    : 10;
    } reg;
} core_pcsm_gpc_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bus_pd_timeout         : 10;
        unsigned int debounce_in_cfg        :  4;
        unsigned int debounce_out_cfg       :  4;
        unsigned int debouncebypass         :  1;
        unsigned int step_time              :  8;
        unsigned int cpu_gpc_inuse          :  1;
        unsigned int gt_auto_clk_gpc_bypass :  1;
        unsigned int lp_sync_bypass         :  1;
        unsigned int iso_rst_chg            :  1;
        unsigned int stat_ack_bypass        :  1;
    } reg;
} core_pcsm_gpc_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpc_state_debug :  2;
        unsigned int reserved_0      : 30;
    } reg;
} core_pcsm_gpc_stat_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_mtcmos_en    :  1;
        unsigned int sc_iso_en       :  1;
        unsigned int sc_mrb_req      :  1;
        unsigned int sc_mem_sd       :  1;
        unsigned int reserved_0      :  2;
        unsigned int sc_bus_idle_req :  1;
        unsigned int reserved_1      :  9;
        unsigned int _bm_            : 16;
    } reg;
} core_pcsm_gpc_soft_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mtcmos_ack_pd_bypass :  1;
        unsigned int reserved_0           : 31;
    } reg;
} core_pcsm_mtcmos_ack_pd_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bus_pd_wait_timeout_add :  5;
        unsigned int mtcmos_wait_timeout_add :  5;
        unsigned int sd_wait_timeout_add     :  5;
        unsigned int mrb_wait_timeout_add    :  5;
        unsigned int reserved_0              : 12;
    } reg;
} core_pcsm_gpc_ctrl2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pu_req_bypass           :  1;
        unsigned int pu_req_soft             :  1;
        unsigned int reserved_0              :  2;
        unsigned int sd_req_bypass           :  1;
        unsigned int sd_req_soft             :  1;
        unsigned int reserved_1              : 10;
        unsigned int mem_ctrl_bypass         :  1;
        unsigned int reserved_2              :  1;
        unsigned int timeout_bypass          :  1;
        unsigned int reserved_3              :  1;
        unsigned int err_flag_bypass         :  1;
        unsigned int reserved_4              :  3;
        unsigned int qsm_delay_bypass        :  1;
        unsigned int reserved_5              :  3;
        unsigned int pwr_on_flag_lock_bypass :  1;
        unsigned int reserved_6              :  3;
    } reg;
} core_pcsm_pcsm_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pwrq_timeout_thr : 24;
        unsigned int reserved_0       :  8;
    } reg;
} core_pcsm_pwrq_timeout_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcsmpaccept_delay_thr :  6;
        unsigned int reserved_0            : 26;
    } reg;
} core_pcsm_pcsmpaccept_delay_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdo_timeout_thr : 20;
        unsigned int reserved_0      : 12;
    } reg;
} core_pcsm_sdo_timeout_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dso_timeout_thr : 20;
        unsigned int reserved_0      : 12;
    } reg;
} core_pcsm_dso_timeout_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_off_min_time_thr         : 20;
        unsigned int reserved_0                   : 11;
        unsigned int mem_off_min_time_flag_bypass :  1;
    } reg;
} core_pcsm_mem_off_min_time_thr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_ctrl_cfg :  9;
        unsigned int reserved_0   : 23;
    } reg;
} core_pcsm_mem_ctrl_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_ctrl_soft :  3;
        unsigned int reserved_0    : 13;
        unsigned int _bm_          : 16;
    } reg;
} core_pcsm_mem_ctrl_soft_sd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcsmpreq           :  1;
        unsigned int pcsmpaccept        :  1;
        unsigned int reserved_0         :  2;
        unsigned int pcsm_idle          :  1;
        unsigned int reserved_1         :  3;
        unsigned int pcsmpstate         :  4;
        unsigned int reserved_2         :  4;
        unsigned int pcsmpaccept_bypass :  1;
        unsigned int pcsmpaccept_soft   :  1;
        unsigned int reserved_3         : 14;
    } reg;
} core_pcsm_pcsm_pchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkqreqn      :  1;
        unsigned int clkqacceptn   :  1;
        unsigned int clkqdeny      :  1;
        unsigned int clkqactive    :  1;
        unsigned int qsmidle       :  1;
        unsigned int reserved_0    :  7;
        unsigned int clkq_bypass   :  1;
        unsigned int clkqreqn_soft :  1;
        unsigned int reserved_1    :  2;
        unsigned int qsm_delay_cnt :  8;
        unsigned int reserved_2    :  8;
    } reg;
} core_pcsm_pcsm_qchannel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcsm_pu_req :  1;
        unsigned int reserved_0  : 31;
    } reg;
} core_pcsm_pcsm_pu_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ppuhwstat  : 16;
        unsigned int reserved_0 : 16;
    } reg;
} core_pcsm_ppuhwstat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mtcmos_ack_pu  :  1;
        unsigned int mtcmos_ack_pd  :  1;
        unsigned int reserved_0     : 14;
        unsigned int mem_sdo        :  1;
        unsigned int reserved_1     :  3;
        unsigned int mem_dso        :  1;
        unsigned int reserved_2     :  3;
        unsigned int pcsm_iso_state :  1;
        unsigned int reserved_3     :  7;
    } reg;
} core_pcsm_cpu_lp_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mem_ctrl   :  3;
        unsigned int reserved_0 : 29;
    } reg;
} core_pcsm_mem_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcsm_ctrl_dummy : 32;
    } reg;
} core_pcsm_pcsm_ctrl_dummy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcsm_stat_dummy : 32;
    } reg;
} core_pcsm_pcsm_stat_dummy_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pwrdn_flag_src_raw :  1;
        unsigned int reserved_0              : 31;
    } reg;
} core_pcsm_intr_pwrdn_flag_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pwrdn_flag_src_raw :  1;
        unsigned int reserved_0              : 31;
    } reg;
} core_pcsm_intr_pwrdn_flag_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pwrdn_flag_src_mask :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_pwrdn_flag_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_pwrdn_flag_src_status :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} core_pcsm_intr_pwrdn_flag_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_flag_src_raw :  1;
        unsigned int reserved_0            : 31;
    } reg;
} core_pcsm_intr_err_flag_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_flag_src_raw :  1;
        unsigned int reserved_0            : 31;
    } reg;
} core_pcsm_intr_err_flag_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_flag_src_mask :  1;
        unsigned int reserved_0             : 31;
    } reg;
} core_pcsm_intr_err_flag_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_flag_src_status :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_err_flag_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_src_raw :  1;
        unsigned int reserved_0           : 31;
    } reg;
} core_pcsm_intr_timeout_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_src_raw :  1;
        unsigned int reserved_0           : 31;
    } reg;
} core_pcsm_intr_timeout_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_src_mask :  1;
        unsigned int reserved_0            : 31;
    } reg;
} core_pcsm_intr_timeout_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_timeout_src_status :  1;
        unsigned int reserved_0              : 31;
    } reg;
} core_pcsm_intr_timeout_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sdo_timeout_src_raw :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_sdo_timeout_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sdo_timeout_src_raw :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_sdo_timeout_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sdo_timeout_src_mask :  1;
        unsigned int reserved_0                : 31;
    } reg;
} core_pcsm_intr_sdo_timeout_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_sdo_timeout_src_status :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} core_pcsm_intr_sdo_timeout_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_dso_timeout_src_raw :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_dso_timeout_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_dso_timeout_src_raw :  1;
        unsigned int reserved_0               : 31;
    } reg;
} core_pcsm_intr_dso_timeout_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_dso_timeout_src_mask :  1;
        unsigned int reserved_0                : 31;
    } reg;
} core_pcsm_intr_dso_timeout_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_dso_timeout_src_status :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} core_pcsm_intr_dso_timeout_int_status_t;

#endif
