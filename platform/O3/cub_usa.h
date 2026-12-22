/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for cub_usa
 *
 */

#ifndef __CUB_USA_REGIF_H__
#define __CUB_USA_REGIF_H__

#define CUB_USA_VERSION                             0x0000
#define CUB_USA_USA_CKG_BYP                         0x0010
#define CUB_USA_USA_CKG_BYP_CKG_BYP_SHIFT                             0
#define CUB_USA_USA_CKG_BYP_CKG_BYP_MASK                              0x000007ff
#define CUB_USA_USA_CKG_DLY                         0x0014
#define CUB_USA_USA_CKG_DLY_CKG_DLY_SHIFT                             0
#define CUB_USA_USA_CKG_DLY_CKG_DLY_MASK                              0x000007ff
#define CUB_USA_USA_CKG_STS                         0x0018
#define CUB_USA_USA_CKG_STS_CKG_ST_SHIFT                              0
#define CUB_USA_USA_CKG_STS_CKG_ST_MASK                               0x000007ff
#define CUB_USA_DDR_FUNC                            0x0020
#define CUB_USA_DDR_FUNC_STALL_MODE_SHIFT                             0
#define CUB_USA_DDR_FUNC_STALL_MODE_MASK                              0x00000001
#define CUB_USA_DDR_FUNC_STALL_REQ_SHIFT                              1
#define CUB_USA_DDR_FUNC_STALL_REQ_MASK                               0x00000002
#define CUB_USA_DDR_FUNC_STALL_ACK_SHIFT                              2
#define CUB_USA_DDR_FUNC_STALL_ACK_MASK                               0x00000004
#define CUB_USA_DDR_FUNC_STALL_TYPE_SHIFT                             3
#define CUB_USA_DDR_FUNC_STALL_TYPE_MASK                              0x00000008
#define CUB_USA_DDR_FUNC_EFF_SWCH_MODE_SHIFT                          4
#define CUB_USA_DDR_FUNC_EFF_SWCH_MODE_MASK                           0x00000010
#define CUB_USA_DDR_FUNC_STALL_ST_SHIFT                               8
#define CUB_USA_DDR_FUNC_STALL_ST_MASK                                0x00000700
#define CUB_USA_DDR_RSV_ADDR                        0x0024
#define CUB_USA_DDR_RSV_CTRL                        0x0028
#define CUB_USA_DDR_RSV_CTRL_DDR_RSV_LOCK_SHIFT                       0
#define CUB_USA_DDR_RSV_CTRL_DDR_RSV_RMP_EN_SHIFT                     1
#define CUB_USA_DDR_RSV_CTRL_DDR_RSV_RMP_EN_MASK                      0x00000002
#define CUB_USA_USA_PCQ_CTRL                        0x002c
#define CUB_USA_USA_PCQ_CTRL_PCQ_BYP_EN_SHIFT                         0
#define CUB_USA_USA_PCQ_CTRL_PCQ_BYP_EN_MASK                          0x00000001
#define CUB_USA_USA_PCQ_CTRL_PCQ_TMO_EN_SHIFT                         1
#define CUB_USA_USA_PCQ_CTRL_PCQ_TMO_EN_MASK                          0x00000002
#define CUB_USA_USA_DIB                             0x0050
#define CUB_USA_USA_DIB_DIB_ACPU_EN_SHIFT                             0
#define CUB_USA_USA_DIB_DIB_ACPU_EN_MASK                              0x00000001
#define CUB_USA_USA_DIB_DIB_NCPU_EN_SHIFT                             1
#define CUB_USA_USA_DIB_DIB_NCPU_EN_MASK                              0x00000002
#define CUB_USA_USA_RTY_CTRL                        0x005c
#define CUB_USA_USA_RTY_CTRL_RTY_TC_EN_SHIFT                          0
#define CUB_USA_USA_RTY_CTRL_RTY_TC_EN_MASK                           0x000000ff
#define CUB_USA_USA_RTY_CTRL_RTY_NDMC_EN_SHIFT                        8
#define CUB_USA_USA_RTY_CTRL_RTY_NDMC_EN_MASK                         0x00000100
#define CUB_USA_USA_RTY_CTRL_RTY_TMO_EN_SHIFT                         9
#define CUB_USA_USA_RTY_CTRL_RTY_TMO_EN_MASK                          0x00000200
#define CUB_USA_USA_TC_PRI                          0x00a0
#define CUB_USA_USA_TC_PRI_TC0_PRI_SHIFT                              0
#define CUB_USA_USA_TC_PRI_TC0_PRI_MASK                               0x00000007
#define CUB_USA_USA_TC_PRI_TC1_PRI_SHIFT                              4
#define CUB_USA_USA_TC_PRI_TC1_PRI_MASK                               0x00000070
#define CUB_USA_USA_TC_PRI_TC2_PRI_SHIFT                              8
#define CUB_USA_USA_TC_PRI_TC2_PRI_MASK                               0x00000700
#define CUB_USA_USA_TC_PRI_TC3_PRI_SHIFT                              12
#define CUB_USA_USA_TC_PRI_TC3_PRI_MASK                               0x00007000
#define CUB_USA_USA_TC_PRI_TC4_PRI_SHIFT                              16
#define CUB_USA_USA_TC_PRI_TC4_PRI_MASK                               0x00070000
#define CUB_USA_USA_TC_PRI_TC5_PRI_SHIFT                              20
#define CUB_USA_USA_TC_PRI_TC5_PRI_MASK                               0x00700000
#define CUB_USA_USA_TC_PRI_TC6_PRI_SHIFT                              24
#define CUB_USA_USA_TC_PRI_TC6_PRI_MASK                               0x07000000
#define CUB_USA_USA_TC_PRI_TC7_PRI_SHIFT                              28
#define CUB_USA_USA_TC_PRI_TC7_PRI_MASK                               0x70000000
#define CUB_USA_USA_URG_CTRL                        0x00ac
#define CUB_USA_USA_URG_CTRL_URG_CBUSY_MODE_SHIFT                     0
#define CUB_USA_USA_URG_CTRL_URG_CBUSY_MODE_MASK                      0x00000003
#define CUB_USA_VWDB_CFG0                           0x00d8
#define CUB_USA_VWDB_CFG0_VWDB_EN_SHIFT                               0
#define CUB_USA_VWDB_CFG0_VWDB_EN_MASK                                0x00000001
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_BYP_EN_SHIFT                     1
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_BYP_EN_MASK                      0x00000002
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_BYP_QOS_TH_SHIFT                 4
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_BYP_QOS_TH_MASK                  0x000000f0
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_ALFULL_TH_SHIFT                  8
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_ALFULL_TH_MASK                   0x0000ff00
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_FULL_OUT_EN_SHIFT                16
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_FULL_OUT_EN_MASK                 0x00010000
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_STS_EN_SHIFT                     17
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_STS_EN_MASK                      0x00020000
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_HQOS_TH_SHIFT                    20
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_HQOS_TH_MASK                     0x00f00000
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_HQOS_NUM_TH_SHIFT                24
#define CUB_USA_VWDB_CFG0_VWDB_RFIFO_HQOS_NUM_TH_MASK                 0xff000000
#define CUB_USA_VWDB_CFG1                           0x00dc
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_MQOS_TH_SHIFT                    0
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_MQOS_TH_MASK                     0x0000000f
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_MQOS_NUM_TH_SHIFT                8
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_MQOS_NUM_TH_MASK                 0x0000ff00
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_HPRI_EN_SHIFT                    16
#define CUB_USA_VWDB_CFG1_VWDB_RFIFO_HPRI_EN_MASK                     0x00010000
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_BYP_EN_SHIFT                     17
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_BYP_EN_MASK                      0x00020000
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_BYP_QOS_TH_SHIFT                 20
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_BYP_QOS_TH_MASK                  0x00f00000
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_FULL_OUT_EN_SHIFT                24
#define CUB_USA_VWDB_CFG1_VWDB_WFIFO_FULL_OUT_EN_MASK                 0x01000000
#define CUB_USA_VWDB_CFG1_VWDB_RQUE_HPRI_EN_SHIFT                     25
#define CUB_USA_VWDB_CFG1_VWDB_RQUE_HPRI_EN_MASK                      0x02000000
#define CUB_USA_TM_CFG                              0x0200
#define CUB_USA_TM_CFG_TM_EN_SHIFT                                    0
#define CUB_USA_TM_CFG_TM_EN_MASK                                     0x00000001
#define CUB_USA_TM_CFG_TM_SC_SEL_SHIFT                                1
#define CUB_USA_TM_CFG_TM_SC_SEL_MASK                                 0x00000002
#define CUB_USA_TM_CFG_TM_MODE_SHIFT                                  2
#define CUB_USA_TM_CFG_TM_MODE_MASK                                   0x00000004
#define CUB_USA_TM_CFG_TM_SCALAR_SHIFT                                4
#define CUB_USA_TM_CFG_TM_SCALAR_MASK                                 0x000000f0
#define CUB_USA_TM_CFG_TM_CNT_LINK_EN_SHIFT                           8
#define CUB_USA_TM_CFG_TM_CNT_LINK_EN_MASK                            0x00000100
#define CUB_USA_TM_CFG_TM_INTR_EN_SHIFT                               9
#define CUB_USA_TM_CFG_TM_INTR_EN_MASK                                0x00000200
#define CUB_USA_INTR_TM_USA_INT_RAW                 0x0400
#define CUB_USA_INTR_TM_USA_INT_RAW_INTR_TM_RAW_SHIFT                 0
#define CUB_USA_INTR_TM_USA_INT_FORCE               0x0404
#define CUB_USA_INTR_TM_USA_INT_FORCE_INTR_TM_RAW_SHIFT               0
#define CUB_USA_INTR_TM_USA_INT_MASK                0x0408
#define CUB_USA_INTR_TM_USA_INT_MASK_INTR_TM_MASK_SHIFT               0
#define CUB_USA_INTR_TM_USA_INT_MASK_INTR_TM_MASK_MASK                0x00000001
#define CUB_USA_INTR_TM_USA_INT_STATUS              0x040c
#define CUB_USA_INTR_TM_USA_INT_STATUS_INTR_TM_STATUS_SHIFT           0
#define CUB_USA_INTR_TM_USA_INT_STATUS_INTR_TM_STATUS_MASK            0x00000001
#define CUB_USA_INTR_ERR_USA_INT_RAW                0x0410
#define CUB_USA_INTR_ERR_USA_INT_RAW_INTR_ERR_RAW_SHIFT               0
#define CUB_USA_INTR_ERR_USA_INT_FORCE              0x0414
#define CUB_USA_INTR_ERR_USA_INT_FORCE_INTR_ERR_RAW_SHIFT             0
#define CUB_USA_INTR_ERR_USA_INT_MASK               0x0418
#define CUB_USA_INTR_ERR_USA_INT_MASK_INTR_ERR_MASK_SHIFT             0
#define CUB_USA_INTR_ERR_USA_INT_MASK_INTR_ERR_MASK_MASK              0x00000001
#define CUB_USA_INTR_ERR_USA_INT_STATUS             0x041c
#define CUB_USA_INTR_ERR_USA_INT_STATUS_INTR_ERR_STATUS_SHIFT         0
#define CUB_USA_INTR_ERR_USA_INT_STATUS_INTR_ERR_STATUS_MASK          0x00000001
#define CUB_USA_DFX_PCT_ERR_ST_CFG                  0x0420
#define CUB_USA_DFX_PCT_ERR_ST_CFG_DFX_PCT_ERR_ST_SHIFT               0
#define CUB_USA_DFX_PCT_ERR_ST_CFG_DFX_PCT_ERR_ST_MASK                0x000000ff
#define CUB_USA_DFX_PCT_ERR_ST_CFG_DFX_PCT_ACPU_INTR_EN_SHIFT         8
#define CUB_USA_DFX_PCT_ERR_ST_CFG_DFX_PCT_ACPU_INTR_EN_MASK          0x00000100
#define CUB_USA_DFX_PCT_ERR_ST_CFG_DFX_PCT_ERR_CLR_SHIFT              9
#define CUB_USA_DFX_PCT_IQRY_CFG                    0x0480
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_EN_SHIFT                0
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_EN_MASK                 0x00000001
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_CSP_IDX_SHIFT           4
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_CSP_IDX_MASK            0x00000030
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_SC_IDX_SHIFT            6
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_SC_IDX_MASK             0x000000c0
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_ENT_IDX_SHIFT           8
#define CUB_USA_DFX_PCT_IQRY_CFG_DFX_PCT_IQRY_ENT_IDX_MASK            0x0000ff00
#define CUB_USA_DFX_PCT_ST                          0x0494
#define CUB_USA_DFX_PCT_ST_DFX_PCT_ST_SHIFT                           0
#define CUB_USA_DFX_PCT_ST_DFX_PCT_ST_MASK                            0x000000ff
#define CUB_USA_DFX_PCQ_IQRY_CFG                    0x0498
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_EN_SHIFT                0
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_EN_MASK                 0x00000001
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_CSP_IDX_SHIFT           2
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_CSP_IDX_MASK            0x0000000c
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_BYP_SEL_SHIFT           4
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_BYP_SEL_MASK            0x00000010
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_SC_IDX_SHIFT            6
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_SC_IDX_MASK             0x000000c0
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_ENT_IDX_SHIFT           8
#define CUB_USA_DFX_PCQ_IQRY_CFG_DFX_PCQ_IQRY_ENT_IDX_MASK            0x0000ff00
#define CUB_USA_DFX_PCQ_ST                          0x04ac
#define CUB_USA_DFX_PCQ_ST_DFX_PCQ_ST_SHIFT                           0
#define CUB_USA_DFX_PCQ_ST_DFX_PCQ_ST_MASK                            0x000000ff
#define CUB_USA_DFX_RTY_IQRY_CFG                    0x04b0
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_EN_SHIFT                0
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_EN_MASK                 0x00000001
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_CSP_IDX_SHIFT           4
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_CSP_IDX_MASK            0x00000030
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_SC_IDX_SHIFT            6
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_SC_IDX_MASK             0x000000c0
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_ENT_IDX_SHIFT           8
#define CUB_USA_DFX_RTY_IQRY_CFG_DFX_RTY_IQRY_ENT_IDX_MASK            0x0000ff00
#define CUB_USA_DFX_RTY_IQRY_INFO                   0x04b4
#define CUB_USA_DFX_CFG0                            0x04c0
#define CUB_USA_DFX_CFG1                            0x04c4
#define CUB_USA_DFX_CFG2                            0x04c8
#define CUB_USA_DFX_CFG3                            0x04cc
#define CUB_USA_DFX_ST0                             0x04d0
#define CUB_USA_DFX_ST1                             0x04d4
#define CUB_USA_DFX_ST2                             0x04d8
#define CUB_USA_DFX_ST3                             0x04dc
#define CUB_USA_DFX_ST4                             0x04e0
#define CUB_USA_DFX_ST5                             0x04e4
#define CUB_USA_DFX_ST6                             0x04e8
#define CUB_USA_DFX_ST7                             0x04ec
#define CUB_USA_CB_CFG0                             0x0500
#define CUB_USA_RESERVED_RW                         0x0600
#define CUB_USA_RESERVED_RO                         0x0604
#define CUB_USA_DDR_TYPE                            0x2000
#define CUB_USA_DDR_TYPE_DDR_TYPE_SHIFT                               0
#define CUB_USA_DDR_TYPE_DDR_TYPE_MASK                                0x00000001

#define DFX_PCQ_IQRY_INFO_BASE_0  0x49c
#define DFX_PCQ_IQRY_INFO_BASE_1  0x4a0
#define DFX_PCQ_IQRY_INFO_BASE_2  0x4a4
#define DFX_PCQ_IQRY_INFO_BASE_3  0x4a8

#define CUB_USA_DFX_PCQ_IQRY_INFO(base)         base + 0x00

#define TM_FT_LPID_OPC_BASE_0  0x290
#define TM_FT_LPID_OPC_BASE_1  0x294
#define TM_FT_LPID_OPC_BASE_2  0x298
#define TM_FT_LPID_OPC_BASE_3  0x29c

#define CUB_USA_TM_FT_LPID_OPC(base)         base + 0x00
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_LPID_SHIFT     0
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_LPID_MASK      0x000000ff
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_LPID_MASK_SHIFT 8
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_LPID_MASK_MASK  0x0000ff00
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_OPC_SHIFT      16
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_OPC_MASK       0x00ff0000
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_OPC_MASK_SHIFT 24
#define CUB_USA_TM_FT_LPID_OPC_TM_FT_OPC_MASK_MASK  0xff000000

#define USA_RTY_TH_BASE_0  0x60
#define USA_RTY_TH_BASE_1  0x64
#define USA_RTY_TH_BASE_2  0x68
#define USA_RTY_TH_BASE_3  0x6c
#define USA_RTY_TH_BASE_4  0x70
#define USA_RTY_TH_BASE_5  0x74
#define USA_RTY_TH_BASE_6  0x78
#define USA_RTY_TH_BASE_7  0x7c

#define CUB_USA_USA_RTY_TH_1(base)         base + 0x00
#define CUB_USA_USA_RTY_TH_1_RTY_RETRY_TH_1_SHIFT 0
#define CUB_USA_USA_RTY_TH_1_RTY_RETRY_TH_1_MASK  0x000000ff
#define CUB_USA_USA_RTY_TH_1_RTY_PGRANT_TH_1_SHIFT 8
#define CUB_USA_USA_RTY_TH_1_RTY_PGRANT_TH_1_MASK  0x0000ff00
#define CUB_USA_USA_RTY_TH_1_RTY_TMO_TH_1_SHIFT   16
#define CUB_USA_USA_RTY_TH_1_RTY_TMO_TH_1_MASK    0xffff0000

#define TM_FT_TSIZE_BASE_0  0x2a0
#define TM_FT_TSIZE_BASE_1  0x2a4
#define TM_FT_TSIZE_BASE_2  0x2a8
#define TM_FT_TSIZE_BASE_3  0x2ac

#define CUB_USA_TM_FT_TSIZE(base)         base + 0x00
#define CUB_USA_TM_FT_TSIZE_TM_FT_TSIZE_SHIFT     0
#define CUB_USA_TM_FT_TSIZE_TM_FT_TSIZE_MASK      0x0000ffff
#define CUB_USA_TM_FT_TSIZE_TM_FT_TSIZE_MASK_SHIFT 16
#define CUB_USA_TM_FT_TSIZE_TM_FT_TSIZE_MASK_MASK  0xffff0000

#define TM_FT_ADDR_MASK_L_BASE_0  0x250
#define TM_FT_ADDR_MASK_L_BASE_1  0x254
#define TM_FT_ADDR_MASK_L_BASE_2  0x258
#define TM_FT_ADDR_MASK_L_BASE_3  0x25c

#define CUB_USA_TM_FT_ADDR_MASK_L(base)         base + 0x00

#define DFX_PCT_ERR_INFO_BASE_0  0x430
#define DFX_PCT_ERR_INFO_BASE_1  0x434
#define DFX_PCT_ERR_INFO_BASE_2  0x438
#define DFX_PCT_ERR_INFO_BASE_3  0x43c

#define CUB_USA_DFX_PCT_ERR_INFO(base)         base + 0x00

#define VWDB_CFG2_BASE_0  0xe0
#define VWDB_CFG2_BASE_1  0xe4
#define VWDB_CFG2_BASE_2  0xe8
#define VWDB_CFG2_BASE_3  0xec
#define VWDB_CFG2_BASE_4  0xf0
#define VWDB_CFG2_BASE_5  0xf4
#define VWDB_CFG2_BASE_6  0xf8
#define VWDB_CFG2_BASE_7  0xfc

#define CUB_USA_VWDB_CFG2_4(base)         base + 0x00
#define CUB_USA_VWDB_CFG2_4_VWDB_URG_LOW_TH_4_SHIFT 0
#define CUB_USA_VWDB_CFG2_4_VWDB_URG_LOW_TH_4_MASK  0x000000ff
#define CUB_USA_VWDB_CFG2_4_VWDB_URG_HIGH_TH_4_SHIFT 8
#define CUB_USA_VWDB_CFG2_4_VWDB_URG_HIGH_TH_4_MASK  0x0000ff00

#define TM_FT_ADDR_MASK_H_BASE_0  0x260
#define TM_FT_ADDR_MASK_H_BASE_1  0x264
#define TM_FT_ADDR_MASK_H_BASE_2  0x268
#define TM_FT_ADDR_MASK_H_BASE_3  0x26c

#define CUB_USA_TM_FT_ADDR_MASK_H(base)         base + 0x00

#define TM_CNT_EVENT_MAP_BASE_0   0x2c0
#define TM_CNT_EVENT_MAP_BASE_1   0x2c4
#define TM_CNT_EVENT_MAP_BASE_2   0x2c8
#define TM_CNT_EVENT_MAP_BASE_3   0x2cc
#define TM_CNT_EVENT_MAP_BASE_4   0x2d0
#define TM_CNT_EVENT_MAP_BASE_5   0x2d4
#define TM_CNT_EVENT_MAP_BASE_6   0x2d8
#define TM_CNT_EVENT_MAP_BASE_7   0x2dc
#define TM_CNT_EVENT_MAP_BASE_8   0x2e0
#define TM_CNT_EVENT_MAP_BASE_9   0x2e4
#define TM_CNT_EVENT_MAP_BASE_10  0x2e8
#define TM_CNT_EVENT_MAP_BASE_11  0x2ec
#define TM_CNT_EVENT_MAP_BASE_12  0x2f0
#define TM_CNT_EVENT_MAP_BASE_13  0x2f4
#define TM_CNT_EVENT_MAP_BASE_14  0x2f8
#define TM_CNT_EVENT_MAP_BASE_15  0x2fc

#define CUB_USA_TM_CNT_EVENT_MAP_3(base)         base + 0x00
#define CUB_USA_TM_CNT_EVENT_MAP_3_TM_CNT_EVENT_MAP_3_SHIFT 0
#define CUB_USA_TM_CNT_EVENT_MAP_3_TM_CNT_EVENT_MAP_3_MASK  0x0000001f

#define TM_FT_RSVDC_BASE_0  0x270
#define TM_FT_RSVDC_BASE_1  0x274
#define TM_FT_RSVDC_BASE_2  0x278
#define TM_FT_RSVDC_BASE_3  0x27c

#define CUB_USA_TM_FT_RSVDC(base)         base + 0x00

#define TM_FT_SRCID_BASE_0  0x210
#define TM_FT_SRCID_BASE_1  0x214
#define TM_FT_SRCID_BASE_2  0x218
#define TM_FT_SRCID_BASE_3  0x21c

#define CUB_USA_TM_FT_SRCID(base)         base + 0x00
#define CUB_USA_TM_FT_SRCID_TM_FT_SRCID_SHIFT     0
#define CUB_USA_TM_FT_SRCID_TM_FT_SRCID_MASK      0x0000ffff
#define CUB_USA_TM_FT_SRCID_TM_FT_SRCID_MASK_SHIFT 16
#define CUB_USA_TM_FT_SRCID_TM_FT_SRCID_MASK_MASK  0xffff0000

#define TM_FT_TGTID_BASE_0  0x220
#define TM_FT_TGTID_BASE_1  0x224
#define TM_FT_TGTID_BASE_2  0x228
#define TM_FT_TGTID_BASE_3  0x22c

#define CUB_USA_TM_FT_TGTID(base)         base + 0x00
#define CUB_USA_TM_FT_TGTID_TM_FT_TGTID_SHIFT     0
#define CUB_USA_TM_FT_TGTID_TM_FT_TGTID_MASK      0x0000ffff
#define CUB_USA_TM_FT_TGTID_TM_FT_TGTID_MASK_SHIFT 16
#define CUB_USA_TM_FT_TGTID_TM_FT_TGTID_MASK_MASK  0xffff0000

#define TM_CNT_TH_BASE_0   0x300
#define TM_CNT_TH_BASE_1   0x304
#define TM_CNT_TH_BASE_2   0x308
#define TM_CNT_TH_BASE_3   0x30c
#define TM_CNT_TH_BASE_4   0x310
#define TM_CNT_TH_BASE_5   0x314
#define TM_CNT_TH_BASE_6   0x318
#define TM_CNT_TH_BASE_7   0x31c
#define TM_CNT_TH_BASE_8   0x320
#define TM_CNT_TH_BASE_9   0x324
#define TM_CNT_TH_BASE_10  0x328
#define TM_CNT_TH_BASE_11  0x32c
#define TM_CNT_TH_BASE_12  0x330
#define TM_CNT_TH_BASE_13  0x334
#define TM_CNT_TH_BASE_14  0x338
#define TM_CNT_TH_BASE_15  0x33c

#define CUB_USA_TM_CNT_TH(base)         base + 0x00

#define TM_TF_QOS_TC_PARTID_ALWRTY_BASE_0  0x2b0
#define TM_TF_QOS_TC_PARTID_ALWRTY_BASE_1  0x2b4
#define TM_TF_QOS_TC_PARTID_ALWRTY_BASE_2  0x2b8
#define TM_TF_QOS_TC_PARTID_ALWRTY_BASE_3  0x2bc

#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY(base)         base + 0x00
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_QOS_SHIFT        0
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_QOS_MASK         0x0000000f
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_QOS_MASK_SHIFT   4
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_QOS_MASK_MASK    0x000000f0
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_TC_SHIFT         8
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_TC_MASK          0x00000f00
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_TC_MASK_SHIFT    12
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_TC_MASK_MASK     0x0000f000
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_PARTID_SHIFT     16
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_PARTID_MASK      0x007f0000
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_PARTID_MASK_SHIFT 23
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_PARTID_MASK_MASK  0x3f800000
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_ALWRTY_SHIFT     30
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_ALWRTY_MASK      0x40000000
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_ALWRTY_MASK_SHIFT 31
#define CUB_USA_TM_TF_QOS_TC_PARTID_ALWRTY_TM_FT_ALWRTY_MASK_MASK  0x80000000

#define USA_PCQ_TMO_TH_BASE_0  0x30
#define USA_PCQ_TMO_TH_BASE_1  0x34
#define USA_PCQ_TMO_TH_BASE_2  0x38
#define USA_PCQ_TMO_TH_BASE_3  0x3c
#define USA_PCQ_TMO_TH_BASE_4  0x40
#define USA_PCQ_TMO_TH_BASE_5  0x44
#define USA_PCQ_TMO_TH_BASE_6  0x48
#define USA_PCQ_TMO_TH_BASE_7  0x4c

#define CUB_USA_USA_PCQ_TMO_TH_4(base)         base + 0x00
#define CUB_USA_USA_PCQ_TMO_TH_4_PCQ_TMO_TH_4_SHIFT 0
#define CUB_USA_USA_PCQ_TMO_TH_4_PCQ_TMO_TH_4_MASK  0x0000ffff

#define TM_FT_ADDR_L_BASE_0  0x230
#define TM_FT_ADDR_L_BASE_1  0x234
#define TM_FT_ADDR_L_BASE_2  0x238
#define TM_FT_ADDR_L_BASE_3  0x23c

#define CUB_USA_TM_FT_ADDR_L(base)         base + 0x00

#define USA_URG_TH_BASE_0  0xb0
#define USA_URG_TH_BASE_1  0xb4
#define USA_URG_TH_BASE_2  0xb8
#define USA_URG_TH_BASE_3  0xbc
#define USA_URG_TH_BASE_4  0xc0
#define USA_URG_TH_BASE_5  0xc4
#define USA_URG_TH_BASE_6  0xc8
#define USA_URG_TH_BASE_7  0xcc

#define CUB_USA_USA_URG_TH(base)         base + 0x00
#define CUB_USA_USA_URG_TH_URG_LOW_TH_SHIFT 0
#define CUB_USA_USA_URG_TH_URG_LOW_TH_MASK  0x000000ff
#define CUB_USA_USA_URG_TH_URG_HIGH_TH_SHIFT 8
#define CUB_USA_USA_URG_TH_URG_HIGH_TH_MASK  0x0000ff00

#define TM_FT_ADDR_H_BASE_0  0x240
#define TM_FT_ADDR_H_BASE_1  0x244
#define TM_FT_ADDR_H_BASE_2  0x248
#define TM_FT_ADDR_H_BASE_3  0x24c

#define CUB_USA_TM_FT_ADDR_H(base)         base + 0x00

#define TM_FT_RSVDC_MASK_BASE_0  0x280
#define TM_FT_RSVDC_MASK_BASE_1  0x284
#define TM_FT_RSVDC_MASK_BASE_2  0x288
#define TM_FT_RSVDC_MASK_BASE_3  0x28c

#define CUB_USA_TM_FT_RSVDC_MASK(base)         base + 0x00

#define TM_CNT_VALUE_BASE_0   0x340
#define TM_CNT_VALUE_BASE_1   0x344
#define TM_CNT_VALUE_BASE_2   0x348
#define TM_CNT_VALUE_BASE_3   0x34c
#define TM_CNT_VALUE_BASE_4   0x350
#define TM_CNT_VALUE_BASE_5   0x354
#define TM_CNT_VALUE_BASE_6   0x358
#define TM_CNT_VALUE_BASE_7   0x35c
#define TM_CNT_VALUE_BASE_8   0x360
#define TM_CNT_VALUE_BASE_9   0x364
#define TM_CNT_VALUE_BASE_10  0x368
#define TM_CNT_VALUE_BASE_11  0x36c
#define TM_CNT_VALUE_BASE_12  0x370
#define TM_CNT_VALUE_BASE_13  0x374
#define TM_CNT_VALUE_BASE_14  0x378
#define TM_CNT_VALUE_BASE_15  0x37c

#define CUB_USA_TM_CNT_VALUE_3(base)         base + 0x00

#define DFX_PCT_IQRY_INFO_BASE_0  0x484
#define DFX_PCT_IQRY_INFO_BASE_1  0x488
#define DFX_PCT_IQRY_INFO_BASE_2  0x48c
#define DFX_PCT_IQRY_INFO_BASE_3  0x490

#define CUB_USA_DFX_PCT_IQRY_INFO(base)         base + 0x00

#define USA_RTY_OST_BASE_0  0x80
#define USA_RTY_OST_BASE_1  0x84
#define USA_RTY_OST_BASE_2  0x88
#define USA_RTY_OST_BASE_3  0x8c
#define USA_RTY_OST_BASE_4  0x90
#define USA_RTY_OST_BASE_5  0x94
#define USA_RTY_OST_BASE_6  0x98
#define USA_RTY_OST_BASE_7  0x9c

#define CUB_USA_USA_RTY_OST_7(base)         base + 0x00
#define CUB_USA_USA_RTY_OST_7_RTY_OST_CNT_7_SHIFT 0
#define CUB_USA_USA_RTY_OST_7_RTY_OST_CNT_7_MASK  0x0000ffff

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} cub_usa_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_byp    : 11;
        unsigned int reserved_0 : 21;
    } reg;
} cub_usa_usa_ckg_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_dly    : 11;
        unsigned int reserved_0 : 21;
    } reg;
} cub_usa_usa_ckg_dly_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_st     : 11;
        unsigned int reserved_0 : 21;
    } reg;
} cub_usa_usa_ckg_sts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int stall_mode    :  1;
        unsigned int stall_req     :  1;
        unsigned int stall_ack     :  1;
        unsigned int stall_type    :  1;
        unsigned int eff_swch_mode :  1;
        unsigned int reserved_0    :  3;
        unsigned int stall_st      :  3;
        unsigned int reserved_1    : 21;
    } reg;
} cub_usa_ddr_func_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_rsv_addr : 32;
    } reg;
} cub_usa_ddr_rsv_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_rsv_lock   :  1;
        unsigned int ddr_rsv_rmp_en :  1;
        unsigned int reserved_0     : 30;
    } reg;
} cub_usa_ddr_rsv_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_byp_en :  1;
        unsigned int pcq_tmo_en :  1;
        unsigned int reserved_0 : 30;
    } reg;
} cub_usa_usa_pcq_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dib_acpu_en :  1;
        unsigned int dib_ncpu_en :  1;
        unsigned int reserved_0  : 30;
    } reg;
} cub_usa_usa_dib_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rty_tc_en   :  8;
        unsigned int rty_ndmc_en :  1;
        unsigned int rty_tmo_en  :  1;
        unsigned int reserved_0  : 22;
    } reg;
} cub_usa_usa_rty_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tc0_pri    :  3;
        unsigned int reserved_0 :  1;
        unsigned int tc1_pri    :  3;
        unsigned int reserved_1 :  1;
        unsigned int tc2_pri    :  3;
        unsigned int reserved_2 :  1;
        unsigned int tc3_pri    :  3;
        unsigned int reserved_3 :  1;
        unsigned int tc4_pri    :  3;
        unsigned int reserved_4 :  1;
        unsigned int tc5_pri    :  3;
        unsigned int reserved_5 :  1;
        unsigned int tc6_pri    :  3;
        unsigned int reserved_6 :  1;
        unsigned int tc7_pri    :  3;
        unsigned int reserved_7 :  1;
    } reg;
} cub_usa_usa_tc_pri_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_cbusy_mode :  2;
        unsigned int reserved_0     : 30;
    } reg;
} cub_usa_usa_urg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_en                :  1;
        unsigned int vwdb_rfifo_byp_en      :  1;
        unsigned int reserved_0             :  2;
        unsigned int vwdb_rfifo_byp_qos_th  :  4;
        unsigned int vwdb_rfifo_alfull_th   :  8;
        unsigned int vwdb_rfifo_full_out_en :  1;
        unsigned int vwdb_rfifo_sts_en      :  1;
        unsigned int reserved_1             :  2;
        unsigned int vwdb_rfifo_hqos_th     :  4;
        unsigned int vwdb_rfifo_hqos_num_th :  8;
    } reg;
} cub_usa_vwdb_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_rfifo_mqos_th     :  4;
        unsigned int reserved_0             :  4;
        unsigned int vwdb_rfifo_mqos_num_th :  8;
        unsigned int vwdb_rfifo_hpri_en     :  1;
        unsigned int vwdb_wfifo_byp_en      :  1;
        unsigned int reserved_1             :  2;
        unsigned int vwdb_wfifo_byp_qos_th  :  4;
        unsigned int vwdb_wfifo_full_out_en :  1;
        unsigned int vwdb_rque_hpri_en      :  1;
        unsigned int reserved_2             :  6;
    } reg;
} cub_usa_vwdb_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_en          :  1;
        unsigned int tm_sc_sel      :  1;
        unsigned int tm_mode        :  1;
        unsigned int reserved_0     :  1;
        unsigned int tm_scalar      :  4;
        unsigned int tm_cnt_link_en :  1;
        unsigned int tm_intr_en     :  1;
        unsigned int reserved_1     : 22;
    } reg;
} cub_usa_tm_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_tm_raw :  1;
        unsigned int reserved_0  : 31;
    } reg;
} cub_usa_intr_tm_usa_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_tm_raw :  1;
        unsigned int reserved_0  : 31;
    } reg;
} cub_usa_intr_tm_usa_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_tm_mask :  1;
        unsigned int reserved_0   : 31;
    } reg;
} cub_usa_intr_tm_usa_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_tm_status :  1;
        unsigned int reserved_0     : 31;
    } reg;
} cub_usa_intr_tm_usa_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_raw :  1;
        unsigned int reserved_0   : 31;
    } reg;
} cub_usa_intr_err_usa_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_raw :  1;
        unsigned int reserved_0   : 31;
    } reg;
} cub_usa_intr_err_usa_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_mask :  1;
        unsigned int reserved_0    : 31;
    } reg;
} cub_usa_intr_err_usa_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_err_status :  1;
        unsigned int reserved_0      : 31;
    } reg;
} cub_usa_intr_err_usa_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_err_st       :  8;
        unsigned int dfx_pct_acpu_intr_en :  1;
        unsigned int dfx_pct_err_clr      :  1;
        unsigned int reserved_0           : 22;
    } reg;
} cub_usa_dfx_pct_err_st_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_iqry_en      :  1;
        unsigned int reserved_0           :  3;
        unsigned int dfx_pct_iqry_csp_idx :  2;
        unsigned int dfx_pct_iqry_sc_idx  :  2;
        unsigned int dfx_pct_iqry_ent_idx :  8;
        unsigned int reserved_1           : 16;
    } reg;
} cub_usa_dfx_pct_iqry_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_st :  8;
        unsigned int reserved_0 : 24;
    } reg;
} cub_usa_dfx_pct_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pcq_iqry_en      :  1;
        unsigned int reserved_0           :  1;
        unsigned int dfx_pcq_iqry_csp_idx :  2;
        unsigned int dfx_pcq_iqry_byp_sel :  1;
        unsigned int reserved_1           :  1;
        unsigned int dfx_pcq_iqry_sc_idx  :  2;
        unsigned int dfx_pcq_iqry_ent_idx :  8;
        unsigned int reserved_2           : 16;
    } reg;
} cub_usa_dfx_pcq_iqry_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pcq_st :  8;
        unsigned int reserved_0 : 24;
    } reg;
} cub_usa_dfx_pcq_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_rty_iqry_en      :  1;
        unsigned int reserved_0           :  3;
        unsigned int dfx_rty_iqry_csp_idx :  2;
        unsigned int dfx_rty_iqry_sc_idx  :  2;
        unsigned int dfx_rty_iqry_ent_idx :  8;
        unsigned int reserved_1           : 16;
    } reg;
} cub_usa_dfx_rty_iqry_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_rty_iqry_info : 32;
    } reg;
} cub_usa_dfx_rty_iqry_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_cfg0   : 32;
    } reg;
} cub_usa_dfx_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_cfg1   : 32;
    } reg;
} cub_usa_dfx_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_cfg2   : 32;
    } reg;
} cub_usa_dfx_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_cfg3   : 32;
    } reg;
} cub_usa_dfx_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st0    : 32;
    } reg;
} cub_usa_dfx_st0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st1    : 32;
    } reg;
} cub_usa_dfx_st1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st2    : 32;
    } reg;
} cub_usa_dfx_st2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st3    : 32;
    } reg;
} cub_usa_dfx_st3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st4    : 32;
    } reg;
} cub_usa_dfx_st4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st5    : 32;
    } reg;
} cub_usa_dfx_st5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st6    : 32;
    } reg;
} cub_usa_dfx_st6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_st7    : 32;
    } reg;
} cub_usa_dfx_st7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cb_cfg0    : 32;
    } reg;
} cub_usa_cb_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_rw : 32;
    } reg;
} cub_usa_reserved_rw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_ro : 32;
    } reg;
} cub_usa_reserved_ro_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_type   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} cub_usa_ddr_type_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pcq_iqry_info : 32;
    } reg;
} cub_usa_dfx_pcq_iqry_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_lpid      :  8;
        unsigned int tm_ft_lpid_mask :  8;
        unsigned int tm_ft_opc       :  8;
        unsigned int tm_ft_opc_mask  :  8;
    } reg;
} cub_usa_tm_ft_lpid_opc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rty_retry_th  :  8;
        unsigned int rty_pgrant_th :  8;
        unsigned int rty_tmo_th    : 16;
    } reg;
} cub_usa_usa_rty_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_tsize      : 16;
        unsigned int tm_ft_tsize_mask : 16;
    } reg;
} cub_usa_tm_ft_tsize_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_addr_mask_l : 32;
    } reg;
} cub_usa_tm_ft_addr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_err_info : 32;
    } reg;
} cub_usa_dfx_pct_err_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vwdb_urg_low_th  :  8;
        unsigned int vwdb_urg_high_th :  8;
        unsigned int reserved_0       : 16;
    } reg;
} cub_usa_vwdb_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_addr_mask_h : 32;
    } reg;
} cub_usa_tm_ft_addr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_cnt_event_map :  5;
        unsigned int reserved_0       : 27;
    } reg;
} cub_usa_tm_cnt_event_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_rsvdc : 32;
    } reg;
} cub_usa_tm_ft_rsvdc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_srcid      : 16;
        unsigned int tm_ft_srcid_mask : 16;
    } reg;
} cub_usa_tm_ft_srcid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_tgtid      : 16;
        unsigned int tm_ft_tgtid_mask : 16;
    } reg;
} cub_usa_tm_ft_tgtid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_cnt_th  : 32;
    } reg;
} cub_usa_tm_cnt_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_qos         :  4;
        unsigned int tm_ft_qos_mask    :  4;
        unsigned int tm_ft_tc          :  4;
        unsigned int tm_ft_tc_mask     :  4;
        unsigned int tm_ft_partid      :  7;
        unsigned int tm_ft_partid_mask :  7;
        unsigned int tm_ft_alwrty      :  1;
        unsigned int tm_ft_alwrty_mask :  1;
    } reg;
} cub_usa_tm_tf_qos_tc_partid_alwrty_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcq_tmo_th : 16;
        unsigned int reserved_0 : 16;
    } reg;
} cub_usa_usa_pcq_tmo_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_addr_l : 32;
    } reg;
} cub_usa_tm_ft_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_low_th  :  8;
        unsigned int urg_high_th :  8;
        unsigned int reserved_0  : 16;
    } reg;
} cub_usa_usa_urg_th_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_addr_h : 32;
    } reg;
} cub_usa_tm_ft_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_ft_rsvdc_mask : 32;
    } reg;
} cub_usa_tm_ft_rsvdc_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tm_cnt_value : 32;
    } reg;
} cub_usa_tm_cnt_value_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dfx_pct_iqry_info : 32;
    } reg;
} cub_usa_dfx_pct_iqry_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rty_ost_cnt : 16;
        unsigned int reserved_0  : 16;
    } reg;
} cub_usa_usa_rty_ost_t;

#endif
