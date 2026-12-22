/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for npu_ste
 *
 */

#ifndef __NPU_STE_REGIF_H__
#define __NPU_STE_REGIF_H__

#define NPU_STE_VERSION_START                 0x0000
#define NPU_STE_GLOBAL_CFG_0                  0x0004
#define NPU_STE_GLOBAL_CFG_0_TRANSCLASS_H_SHIFT                       0
#define NPU_STE_GLOBAL_CFG_0_TRANSCLASS_H_MASK                        0x0000000f
#define NPU_STE_GLOBAL_CFG_0_TRANSCLASS_L_SHIFT                       4
#define NPU_STE_GLOBAL_CFG_0_TRANSCLASS_L_MASK                        0x000000f0
#define NPU_STE_GLOBAL_CFG_0_RQ_TRANS_ARB_MODE_SHIFT                  8
#define NPU_STE_GLOBAL_CFG_0_RQ_TRANS_ARB_MODE_MASK                   0x00000100
#define NPU_STE_GLOBAL_CFG_0_STASH_OSD_THRESHOLD_SHIFT                9
#define NPU_STE_GLOBAL_CFG_0_STASH_OSD_THRESHOLD_MASK                 0x0001fe00
#define NPU_STE_GLOBAL_CFG_0_NORMAL_OSD_THRESHOLD_SHIFT               17
#define NPU_STE_GLOBAL_CFG_0_NORMAL_OSD_THRESHOLD_MASK                0x01fe0000
#define NPU_STE_GLOBAL_CFG_0_RDY_CHECK_FOR_PAGE_DISABLE_SHIFT         25
#define NPU_STE_GLOBAL_CFG_0_RDY_CHECK_FOR_PAGE_DISABLE_MASK          0x02000000
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_0_DISABLE_SHIFT             26
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_0_DISABLE_MASK              0x04000000
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_1_DISABLE_SHIFT             27
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_1_DISABLE_MASK              0x08000000
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_2_DISABLE_SHIFT             28
#define NPU_STE_GLOBAL_CFG_0_PREFETCH_FUC_2_DISABLE_MASK              0x10000000
#define NPU_STE_GLOBAL_CFG_0_STE_CG_DISABLE_SHIFT                     29
#define NPU_STE_GLOBAL_CFG_0_STE_CG_DISABLE_MASK                      0x20000000
#define NPU_STE_GLOBAL_CFG_0_H_L_DYN_SPLIT_DISABLE_SHIFT              30
#define NPU_STE_GLOBAL_CFG_0_H_L_DYN_SPLIT_DISABLE_MASK               0x40000000
#define NPU_STE_GLOBAL_CFG_1                  0x0008
#define NPU_STE_GLOBAL_CFG_1_STASH_MODE_SHIFT                         0
#define NPU_STE_GLOBAL_CFG_1_STASH_MODE_MASK                          0x00000003
#define NPU_STE_GLOBAL_CFG_1_SLICE_ID_SHIFT                           2
#define NPU_STE_GLOBAL_CFG_1_SLICE_ID_MASK                            0x0000000c
#define NPU_STE_GLOBAL_CFG_1_Q_MODE_SHIFT                             4
#define NPU_STE_GLOBAL_CFG_1_Q_MODE_MASK                              0x00000030
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_0_SHIFT           6
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_0_MASK            0x000003c0
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_1_SHIFT           10
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_1_MASK            0x00003c00
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_2_SHIFT           14
#define NPU_STE_GLOBAL_CFG_1_PREFETCH_MASK_FOR_FUNC_2_MASK            0x0003c000
#define NPU_STE_GLOBAL_CFG_1_STASH_2M_DISABLE_SHIFT                   18
#define NPU_STE_GLOBAL_CFG_1_STASH_2M_DISABLE_MASK                    0x00040000
#define NPU_STE_SET_HASH_IDX_0_L_CFG          0x000c
#define NPU_STE_SET_HASH_IDX_0_H_CFG          0x0010
#define NPU_STE_SET_HASH_IDX_0_H_CFG_SET_HASH_IDX_0_H_SHIFT           0
#define NPU_STE_SET_HASH_IDX_0_H_CFG_SET_HASH_IDX_0_H_MASK            0x0000007f
#define NPU_STE_SET_HASH_IDX_1_L_CFG          0x0014
#define NPU_STE_SET_HASH_IDX_1_H_CFG          0x0018
#define NPU_STE_SET_HASH_IDX_1_H_CFG_SET_HASH_IDX_1_H_SHIFT           0
#define NPU_STE_SET_HASH_IDX_1_H_CFG_SET_HASH_IDX_1_H_MASK            0x0000007f
#define NPU_STE_SET_HASH_IDX_2_L_CFG          0x001c
#define NPU_STE_SET_HASH_IDX_2_H_CFG          0x0020
#define NPU_STE_SET_HASH_IDX_2_H_CFG_SET_HASH_IDX_2_H_SHIFT           0
#define NPU_STE_SET_HASH_IDX_2_H_CFG_SET_HASH_IDX_2_H_MASK            0x0000007f
#define NPU_STE_SET_HASH_IDX_3_L_CFG          0x0024
#define NPU_STE_SET_HASH_IDX_3_H_CFG          0x0028
#define NPU_STE_SET_HASH_IDX_3_H_CFG_SET_HASH_IDX_3_H_SHIFT           0
#define NPU_STE_SET_HASH_IDX_3_H_CFG_SET_HASH_IDX_3_H_MASK            0x0000007f
#define NPU_STE_CMO_CFG                       0x0040
#define NPU_STE_CMO_CFG_CMO_TYPE_SHIFT                                0
#define NPU_STE_CMO_CFG_CMO_TYPE_MASK                                 0x00000001
#define NPU_STE_CMO_CFG_CMO_RANGE_SHIFT                               1
#define NPU_STE_CMO_CFG_CMO_RANGE_MASK                                0x00000002
#define NPU_STE_CMO_CFG_CMO_SSID_SHIFT                                2
#define NPU_STE_CMO_CFG_CMO_SSID_MASK                                 0x000003fc
#define NPU_STE_CMO_CFG_CMO_SID_SHIFT                                 10
#define NPU_STE_CMO_CFG_CMO_SID_MASK                                  0x0003fc00
#define NPU_STE_CMO_DONE                      0x0044
#define NPU_STE_CMO_DONE_CMO_DONE_SHIFT                               0
#define NPU_STE_CMO_DONE_CMO_DONE_MASK                                0x00000001
#define NPU_STE_DB_STE_STATUS                 0x2000
#define NPU_STE_DB_STE_STATUS_STE_ACTIVE_PRE_SHIFT                    0
#define NPU_STE_DB_STE_STATUS_STE_ACTIVE_PRE_MASK                     0x00000001
#define NPU_STE_DB_STE_STATUS_STE_IFIFO_BUSY_SHIFT                    1
#define NPU_STE_DB_STE_STATUS_STE_IFIFO_BUSY_MASK                     0x00000002
#define NPU_STE_DB_STE_STATUS_STE_TAG_BUSY_SHIFT                      2
#define NPU_STE_DB_STE_STATUS_STE_TAG_BUSY_MASK                       0x00000004
#define NPU_STE_DB_STE_STATUS_STE_RQ_BUSY_SHIFT                       3
#define NPU_STE_DB_STE_STATUS_STE_RQ_BUSY_MASK                        0x00000008
#define NPU_STE_DB_STE_STATUS_STE_OFIFO_CTR_BUSY_SHIFT                4
#define NPU_STE_DB_STE_STATUS_STE_OFIFO_CTR_BUSY_MASK                 0x00000010
#define NPU_STE_DB_STE_STATUS_STE_STASHCTR_BUSY_SHIFT                 5
#define NPU_STE_DB_STE_STATUS_STE_STASHCTR_BUSY_MASK                  0x00000020
#define NPU_STE_DB_IFIFO_STATUS               0x2004
#define NPU_STE_DB_IFIFO_STATUS_LQFIFO_OUT_VLD_SHIFT                  0
#define NPU_STE_DB_IFIFO_STATUS_LQFIFO_OUT_VLD_MASK                   0x00000001
#define NPU_STE_DB_IFIFO_STATUS_LQFIFO_OUT_RDY_SHIFT                  1
#define NPU_STE_DB_IFIFO_STATUS_LQFIFO_OUT_RDY_MASK                   0x00000002
#define NPU_STE_DB_IFIFO_STATUS_HQFIFO_OUT_VLD_SHIFT                  2
#define NPU_STE_DB_IFIFO_STATUS_HQFIFO_OUT_VLD_MASK                   0x00000004
#define NPU_STE_DB_IFIFO_STATUS_HQFIFO_OUT_RDY_SHIFT                  3
#define NPU_STE_DB_IFIFO_STATUS_HQFIFO_OUT_RDY_MASK                   0x00000008
#define NPU_STE_DB_IFIFO_STATUS_CMOFIFO_OUT_VLD_SHIFT                 4
#define NPU_STE_DB_IFIFO_STATUS_CMOFIFO_OUT_VLD_MASK                  0x00000010
#define NPU_STE_DB_IFIFO_STATUS_CMOFIFO_OUT_RDY_SHIFT                 5
#define NPU_STE_DB_IFIFO_STATUS_CMOFIFO_OUT_RDY_MASK                  0x00000020
#define NPU_STE_DB_IFIFO_STATUS_IFIFO_ARB_OUT_VLD_SHIFT               6
#define NPU_STE_DB_IFIFO_STATUS_IFIFO_ARB_OUT_VLD_MASK                0x00000040
#define NPU_STE_DB_IFIFO_STATUS_IFIFO_ARB_OUT_RDY_SHIFT               7
#define NPU_STE_DB_IFIFO_STATUS_IFIFO_ARB_OUT_RDY_MASK                0x00000080
#define NPU_STE_DB_IFIFO_STATUS_CUR_STATE_SHIFT                       8
#define NPU_STE_DB_IFIFO_STATUS_CUR_STATE_MASK                        0x00000300
#define NPU_STE_DB_IFIFO_ERROR                0x2008
#define NPU_STE_DB_IFIFO_ERROR_CFG_PREFETCH_MASK_ERROR_SHIFT          0
#define NPU_STE_DB_IFIFO_ERROR_CFG_PREFETCH_MASK_ERROR_MASK           0x00000001
#define NPU_STE_DB_IFIFO_ERROR_SRCID_ERROR_SHIFT                      1
#define NPU_STE_DB_IFIFO_ERROR_SRCID_ERROR_MASK                       0x00000002
#define NPU_STE_DB_IFIFO_ERROR_AWID_ERROR_SHIFT                       2
#define NPU_STE_DB_IFIFO_ERROR_AWID_ERROR_MASK                        0x00000004
#define NPU_STE_DB_IFIFO_ERROR_CFG_QMODE_ERROR_SHIFT                  3
#define NPU_STE_DB_IFIFO_ERROR_CFG_QMODE_ERROR_MASK                   0x00000008
#define NPU_STE_DB_IFIFO_ERROR_CFG_TC_ERROR_SHIFT                     4
#define NPU_STE_DB_IFIFO_ERROR_CFG_TC_ERROR_MASK                      0x00000010
#define NPU_STE_DB_IFIFO_ERROR_CMOFIFO_OVEFLOW_SHIFT                  5
#define NPU_STE_DB_IFIFO_ERROR_CMOFIFO_OVEFLOW_MASK                   0x00000020
#define NPU_STE_DB_TAG_STATE                  0x200c
#define NPU_STE_DB_TAG_STATE_S1_REQ_IN_VLD_SHIFT                      0
#define NPU_STE_DB_TAG_STATE_S1_REQ_IN_VLD_MASK                       0x00000001
#define NPU_STE_DB_TAG_STATE_S1_REQ_IN_RDY_SHIFT                      1
#define NPU_STE_DB_TAG_STATE_S1_REQ_IN_RDY_MASK                       0x00000002
#define NPU_STE_DB_TAG_STATE_TAG_RQ_REQ_VLD_SHIFT                     2
#define NPU_STE_DB_TAG_STATE_TAG_RQ_REQ_VLD_MASK                      0x00000004
#define NPU_STE_DB_TAG_STATE_RQ_TAG_REQ_RDY_SHIFT                     3
#define NPU_STE_DB_TAG_STATE_RQ_TAG_REQ_RDY_MASK                      0x00000008
#define NPU_STE_DB_TAG_STATE_TAG_STASHCTR_REQ_VLD_SHIFT               4
#define NPU_STE_DB_TAG_STATE_TAG_STASHCTR_REQ_VLD_MASK                0x00000010
#define NPU_STE_DB_TAG_STATE_STASHCTR_TAG_REQ_RDY_SHIFT               5
#define NPU_STE_DB_TAG_STATE_STASHCTR_TAG_REQ_RDY_MASK                0x00000020
#define NPU_STE_DB_TAG_STATE_S1_HT_RQ_LQ_FULL_SHIFT                   6
#define NPU_STE_DB_TAG_STATE_S1_HT_RQ_LQ_FULL_MASK                    0x00000040
#define NPU_STE_DB_TAG_STATE_S1_HT_RQ_HQ_FULL_SHIFT                   7
#define NPU_STE_DB_TAG_STATE_S1_HT_RQ_HQ_FULL_MASK                    0x00000080
#define NPU_STE_DB_TAG_STATE_S1_HT_REFCNT_FULL_SHIFT                  8
#define NPU_STE_DB_TAG_STATE_S1_HT_REFCNT_FULL_MASK                   0x00000100
#define NPU_STE_DB_TAG_STATE_S1_HT_MISS_NO_FREE_LINE_SHIFT            9
#define NPU_STE_DB_TAG_STATE_S1_HT_MISS_NO_FREE_LINE_MASK             0x00000200
#define NPU_STE_DB_TAG_STATE_S0_HT_CMO_LOOP_UNDONE_SHIFT              10
#define NPU_STE_DB_TAG_STATE_S0_HT_CMO_LOOP_UNDONE_MASK               0x00000400
#define NPU_STE_DB_TAG_REQ_CNT                0x2010
#define NPU_STE_DB_TAG_HIT_CNT                0x2014
#define NPU_STE_DB_TAG_HIT_ON_MISS_CNT        0x2018
#define NPU_STE_DB_STE_RQ_0                   0x201c
#define NPU_STE_DB_STE_RQ_0_FIFO_EMPTY_SHIFT                          0
#define NPU_STE_DB_STE_RQ_0_FIFO_EMPTY_MASK                           0x00000001
#define NPU_STE_DB_STE_RQ_0_FIFO_L_EMPTY_SHIFT                        1
#define NPU_STE_DB_STE_RQ_0_FIFO_L_EMPTY_MASK                         0x00000002
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_EMPTY_SHIFT                      2
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_EMPTY_MASK                       0x00000004
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_EMPTY_PRE_SHIFT                  3
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_EMPTY_PRE_MASK                   0x00000008
#define NPU_STE_DB_STE_RQ_0_RT_BUF_L_EMPTY_SHIFT                      4
#define NPU_STE_DB_STE_RQ_0_RT_BUF_L_EMPTY_MASK                       0x00000010
#define NPU_STE_DB_STE_RQ_0_FIFO_H_EMPTY_SHIFT                        5
#define NPU_STE_DB_STE_RQ_0_FIFO_H_EMPTY_MASK                         0x00000020
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_EMPTY_SHIFT                      6
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_EMPTY_MASK                       0x00000040
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_EMPTY_PRE_SHIFT                  7
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_EMPTY_PRE_MASK                   0x00000080
#define NPU_STE_DB_STE_RQ_0_RT_BUF_H_EMPTY_SHIFT                      8
#define NPU_STE_DB_STE_RQ_0_RT_BUF_H_EMPTY_MASK                       0x00000100
#define NPU_STE_DB_STE_RQ_0_FIFO_FULL_SHIFT                           9
#define NPU_STE_DB_STE_RQ_0_FIFO_FULL_MASK                            0x00000200
#define NPU_STE_DB_STE_RQ_0_FIFO_L_FULL_SHIFT                         10
#define NPU_STE_DB_STE_RQ_0_FIFO_L_FULL_MASK                          0x00000400
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_FULL_SHIFT                       11
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_FULL_MASK                        0x00000800
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_FULL_PRE_SHIFT                   12
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_FULL_PRE_MASK                    0x00001000
#define NPU_STE_DB_STE_RQ_0_RT_BUF_L_FULL_SHIFT                       13
#define NPU_STE_DB_STE_RQ_0_RT_BUF_L_FULL_MASK                        0x00002000
#define NPU_STE_DB_STE_RQ_0_FIFO_H_FULL_SHIFT                         14
#define NPU_STE_DB_STE_RQ_0_FIFO_H_FULL_MASK                          0x00004000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_FULL_SHIFT                       15
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_FULL_MASK                        0x00008000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_FULL_PRE_SHIFT                   16
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_FULL_PRE_MASK                    0x00010000
#define NPU_STE_DB_STE_RQ_0_RT_BUF_H_FULL_SHIFT                       17
#define NPU_STE_DB_STE_RQ_0_RT_BUF_H_FULL_MASK                        0x00020000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_REN_DLY_SHIFT                      18
#define NPU_STE_DB_STE_RQ_0_CK_BUF_REN_DLY_MASK                       0x000c0000
#define NPU_STE_DB_STE_RQ_0_CFG_Q_MODE_SHIFT                          20
#define NPU_STE_DB_STE_RQ_0_CFG_Q_MODE_MASK                           0x00300000
#define NPU_STE_DB_STE_RQ_0_CFG_DIST_FLAG_SHIFT                       22
#define NPU_STE_DB_STE_RQ_0_CFG_DIST_FLAG_MASK                        0x00400000
#define NPU_STE_DB_STE_RQ_0_CFG_ARB_MODE_SHIFT                        23
#define NPU_STE_DB_STE_RQ_0_CFG_ARB_MODE_MASK                         0x00800000
#define NPU_STE_DB_STE_RQ_0_FIFO_BUF_RIDX_SHIFT                       24
#define NPU_STE_DB_STE_RQ_0_FIFO_BUF_RIDX_MASK                        0x01000000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_CHECK_FLAG_DLY_SHIFT             25
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_CHECK_FLAG_DLY_MASK              0x02000000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_BYPASS_SHIFT                     26
#define NPU_STE_DB_STE_RQ_0_CK_BUF_L_BYPASS_MASK                      0x04000000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_CHECK_FLAG_DLY_SHIFT             27
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_CHECK_FLAG_DLY_MASK              0x08000000
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_BYPASS_SHIFT                     28
#define NPU_STE_DB_STE_RQ_0_CK_BUF_H_BYPASS_MASK                      0x10000000
#define NPU_STE_DB_STE_RQ_1                   0x2020
#define NPU_STE_DB_STE_RQ_1_FIFO_L_WPTR_SHIFT                         0
#define NPU_STE_DB_STE_RQ_1_FIFO_L_WPTR_MASK                          0x0000007f
#define NPU_STE_DB_STE_RQ_1_FIFO_L_RPTR_SHIFT                         7
#define NPU_STE_DB_STE_RQ_1_FIFO_L_RPTR_MASK                          0x00003f80
#define NPU_STE_DB_STE_RQ_1_FIFO_H_WPTR_SHIFT                         14
#define NPU_STE_DB_STE_RQ_1_FIFO_H_WPTR_MASK                          0x001fc000
#define NPU_STE_DB_STE_RQ_1_FIFO_H_RPTR_SHIFT                         21
#define NPU_STE_DB_STE_RQ_1_FIFO_H_RPTR_MASK                          0x0fe00000
#define NPU_STE_DB_STE_RQ_1_FIFO_BOUNDARY_L_RELEASE_FLAG_SHIFT        28
#define NPU_STE_DB_STE_RQ_1_FIFO_BOUNDARY_L_RELEASE_FLAG_MASK         0x10000000
#define NPU_STE_DB_STE_RQ_1_FIFO_BOUNDARY_H_RELEASE_FLAG_SHIFT        29
#define NPU_STE_DB_STE_RQ_1_FIFO_BOUNDARY_H_RELEASE_FLAG_MASK         0x20000000
#define NPU_STE_DB_STE_RQ_2                   0x2024
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_VLD_SHIFT                   0
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_VLD_MASK                    0x00000001
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_PTR_SHIFT                   1
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_PTR_MASK                    0x000000fe
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_PTR_PLUS1_SHIFT             8
#define NPU_STE_DB_STE_RQ_2_FIFO_BOUNDARY_PTR_PLUS1_MASK              0x00007f00
#define NPU_STE_DB_STE_RQ_2_FIFO_L_CNT_SHIFT                          15
#define NPU_STE_DB_STE_RQ_2_FIFO_L_CNT_MASK                           0x007f8000
#define NPU_STE_DB_STE_RQ_2_FIFO_H_CNT_SHIFT                          23
#define NPU_STE_DB_STE_RQ_2_FIFO_H_CNT_MASK                           0x7f800000
#define NPU_STE_DB_STE_STASHCTR_0             0x2028
#define NPU_STE_DB_STE_STASHCTR_0_STASH_BUF_EMPTY_SHIFT               0
#define NPU_STE_DB_STE_STASHCTR_0_STASH_BUF_EMPTY_MASK                0x00000001
#define NPU_STE_DB_STE_STASHCTR_0_STASH_BUF_FULL_SHIFT                1
#define NPU_STE_DB_STE_STASHCTR_0_STASH_BUF_FULL_MASK                 0x00000002
#define NPU_STE_DB_STE_STASHCTR_0_STASH_OSD_CNT_SHIFT                 2
#define NPU_STE_DB_STE_STASHCTR_0_STASH_OSD_CNT_MASK                  0x000003fc
#define NPU_STE_DB_STE_STASHCTR_0_STASH_LP_OFST_ID_SHIFT              10
#define NPU_STE_DB_STE_STASHCTR_0_STASH_LP_OFST_ID_MASK               0x00003c00
#define NPU_STE_DB_STE_STASHCTR_0_STASHCTR_2M_ST_SHIFT                14
#define NPU_STE_DB_STE_STASHCTR_0_STASHCTR_2M_ST_MASK                 0x00004000
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_MODE_SHIFT                15
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_MODE_MASK                 0x00018000
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_OSD_THRESHOLD_SHIFT       17
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_OSD_THRESHOLD_MASK        0x01fe0000
#define NPU_STE_DB_STE_STASHCTR_0_CFG_SLICE_ID_SHIFT                  25
#define NPU_STE_DB_STE_STASHCTR_0_CFG_SLICE_ID_MASK                   0x06000000
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_2M_DISABLE_SHIFT          27
#define NPU_STE_DB_STE_STASHCTR_0_CFG_STASH_2M_DISABLE_MASK           0x08000000
#define NPU_STE_DB_STE_STASHCTR_1             0x202c
#define NPU_STE_DB_STE_STASHCTR_2             0x2030
#define NPU_STE_DB_STE_OFIFO_CTR_0            0x2034
#define NPU_STE_DB_STE_OFIFO_CTR_0_AR_OFIFO_EMPTY_SHIFT               0
#define NPU_STE_DB_STE_OFIFO_CTR_0_AR_OFIFO_EMPTY_MASK                0x00000001
#define NPU_STE_DB_STE_OFIFO_CTR_0_AW_OFIFO_EMPTY_SHIFT               1
#define NPU_STE_DB_STE_OFIFO_CTR_0_AW_OFIFO_EMPTY_MASK                0x00000002
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_IFIFO_EMPTY_SHIFT                2
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_IFIFO_EMPTY_MASK                 0x00000004
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_NORMAL_BUF_EMPTY_SHIFT           3
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_NORMAL_BUF_EMPTY_MASK            0x00000008
#define NPU_STE_DB_STE_OFIFO_CTR_0_AR_OFIFO_FULL_SHIFT                4
#define NPU_STE_DB_STE_OFIFO_CTR_0_AR_OFIFO_FULL_MASK                 0x00000010
#define NPU_STE_DB_STE_OFIFO_CTR_0_AW_OFIFO_FULL_SHIFT                5
#define NPU_STE_DB_STE_OFIFO_CTR_0_AW_OFIFO_FULL_MASK                 0x00000020
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_IFIFO_FULL_SHIFT                 6
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_IFIFO_FULL_MASK                  0x00000040
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_NORMAL_BUF_FULL_SHIFT            7
#define NPU_STE_DB_STE_OFIFO_CTR_0_B_NORMAL_BUF_FULL_MASK             0x00000080
#define NPU_STE_DB_STE_OFIFO_CTR_0_NORMAL_OSD_CNT_SHIFT               8
#define NPU_STE_DB_STE_OFIFO_CTR_0_NORMAL_OSD_CNT_MASK                0x0000ff00
#define NPU_STE_DB_STE_OFIFO_CTR_0_STASH_OFIFO_WBUF_BUSY_SHIFT        16
#define NPU_STE_DB_STE_OFIFO_CTR_0_STASH_OFIFO_WBUF_BUSY_MASK         0x00010000
#define NPU_STE_DB_STE_OFIFO_CTR_0_DEBUG_STASH_OFIFO_WBUF_GP_SHIFT    17
#define NPU_STE_DB_STE_OFIFO_CTR_0_DEBUG_STASH_OFIFO_WBUF_GP_MASK     0x03fe0000
#define NPU_STE_DB_STE_OFIFO_CTR_0_NORMAL_OSD_SEL_SHIFT               26
#define NPU_STE_DB_STE_OFIFO_CTR_0_NORMAL_OSD_SEL_MASK                0x04000000
#define NPU_STE_DB_STE_OFIFO_CTR_1            0x2038
#define NPU_STE_DB_STE_OFIFO_CTR_1_CFG_NORMAL_OSD_THRESHOLD_SHIFT     0
#define NPU_STE_DB_STE_OFIFO_CTR_1_CFG_NORMAL_OSD_THRESHOLD_MASK      0x000000ff
#define NPU_STE_DB_STE_REQ_CNT_0              0x203c
#define NPU_STE_DB_STE_REQ_CNT_1              0x2040
#define NPU_STE_DB_STE_REQ_CNT_2              0x2044
#define NPU_STE_DB_STE_REQ_CNT_3              0x2048
#define NPU_STE_DB_STE_REQ_CNT_4              0x204c
#define NPU_STE_DB_STE_REQ_CNT_5              0x2050
#define NPU_STE_DB_STE_REQ_CNT_6              0x2054
#define NPU_STE_DB_STE_REQ_CNT_7              0x205c
#define NPU_STE_VERSION_END                   0x2060

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_ste_version_start_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int transclass_h               :  4;
        unsigned int transclass_l               :  4;
        unsigned int rq_trans_arb_mode          :  1;
        unsigned int stash_osd_threshold        :  8;
        unsigned int normal_osd_threshold       :  8;
        unsigned int rdy_check_for_page_disable :  1;
        unsigned int prefetch_fuc_0_disable     :  1;
        unsigned int prefetch_fuc_1_disable     :  1;
        unsigned int prefetch_fuc_2_disable     :  1;
        unsigned int ste_cg_disable             :  1;
        unsigned int h_l_dyn_split_disable      :  1;
        unsigned int reserved_0                 :  1;
    } reg;
} npu_ste_global_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int stash_mode               :  2;
        unsigned int slice_id                 :  2;
        unsigned int q_mode                   :  2;
        unsigned int prefetch_mask_for_func_0 :  4;
        unsigned int prefetch_mask_for_func_1 :  4;
        unsigned int prefetch_mask_for_func_2 :  4;
        unsigned int stash_2m_disable         :  1;
        unsigned int reserved_0               : 13;
    } reg;
} npu_ste_global_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_0_l : 32;
    } reg;
} npu_ste_set_hash_idx_0_l_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_0_h :  7;
        unsigned int reserved_0       : 25;
    } reg;
} npu_ste_set_hash_idx_0_h_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_1_l : 32;
    } reg;
} npu_ste_set_hash_idx_1_l_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_1_h :  7;
        unsigned int reserved_0       : 25;
    } reg;
} npu_ste_set_hash_idx_1_h_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_2_l : 32;
    } reg;
} npu_ste_set_hash_idx_2_l_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_2_h :  7;
        unsigned int reserved_0       : 25;
    } reg;
} npu_ste_set_hash_idx_2_h_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_3_l : 32;
    } reg;
} npu_ste_set_hash_idx_3_l_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int set_hash_idx_3_h :  7;
        unsigned int reserved_0       : 25;
    } reg;
} npu_ste_set_hash_idx_3_h_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_type   :  1;
        unsigned int cmo_range  :  1;
        unsigned int cmo_ssid   :  8;
        unsigned int cmo_sid    :  8;
        unsigned int reserved_0 : 14;
    } reg;
} npu_ste_cmo_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmo_done   :  1;
        unsigned int reserved_0 : 31;
    } reg;
} npu_ste_cmo_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ste_active_pre     :  1;
        unsigned int ste_ififo_busy     :  1;
        unsigned int ste_tag_busy       :  1;
        unsigned int ste_rq_busy        :  1;
        unsigned int ste_ofifo_ctr_busy :  1;
        unsigned int ste_stashctr_busy  :  1;
        unsigned int reserved_0         : 26;
    } reg;
} npu_ste_db_ste_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lqfifo_out_vld    :  1;
        unsigned int lqfifo_out_rdy    :  1;
        unsigned int hqfifo_out_vld    :  1;
        unsigned int hqfifo_out_rdy    :  1;
        unsigned int cmofifo_out_vld   :  1;
        unsigned int cmofifo_out_rdy   :  1;
        unsigned int ififo_arb_out_vld :  1;
        unsigned int ififo_arb_out_rdy :  1;
        unsigned int cur_state         :  2;
        unsigned int reserved_0        : 22;
    } reg;
} npu_ste_db_ififo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_prefetch_mask_error :  1;
        unsigned int srcid_error             :  1;
        unsigned int awid_error              :  1;
        unsigned int cfg_qmode_error         :  1;
        unsigned int cfg_tc_error            :  1;
        unsigned int cmofifo_oveflow         :  1;
        unsigned int reserved_0              : 26;
    } reg;
} npu_ste_db_ififo_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int s1_req_in_vld           :  1;
        unsigned int s1_req_in_rdy           :  1;
        unsigned int tag_rq_req_vld          :  1;
        unsigned int rq_tag_req_rdy          :  1;
        unsigned int tag_stashctr_req_vld    :  1;
        unsigned int stashctr_tag_req_rdy    :  1;
        unsigned int s1_ht_rq_lq_full        :  1;
        unsigned int s1_ht_rq_hq_full        :  1;
        unsigned int s1_ht_refcnt_full       :  1;
        unsigned int s1_ht_miss_no_free_line :  1;
        unsigned int s0_ht_cmo_loop_undone   :  1;
        unsigned int reserved_0              : 21;
    } reg;
} npu_ste_db_tag_state_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_tag_req_cnt : 32;
    } reg;
} npu_ste_db_tag_req_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_tag_hit_cnt : 32;
    } reg;
} npu_ste_db_tag_hit_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_tag_hit_on_miss_cnt : 32;
    } reg;
} npu_ste_db_tag_hit_on_miss_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_empty              :  1;
        unsigned int fifo_l_empty            :  1;
        unsigned int ck_buf_l_empty          :  1;
        unsigned int ck_buf_l_empty_pre      :  1;
        unsigned int rt_buf_l_empty          :  1;
        unsigned int fifo_h_empty            :  1;
        unsigned int ck_buf_h_empty          :  1;
        unsigned int ck_buf_h_empty_pre      :  1;
        unsigned int rt_buf_h_empty          :  1;
        unsigned int fifo_full               :  1;
        unsigned int fifo_l_full             :  1;
        unsigned int ck_buf_l_full           :  1;
        unsigned int ck_buf_l_full_pre       :  1;
        unsigned int rt_buf_l_full           :  1;
        unsigned int fifo_h_full             :  1;
        unsigned int ck_buf_h_full           :  1;
        unsigned int ck_buf_h_full_pre       :  1;
        unsigned int rt_buf_h_full           :  1;
        unsigned int ck_buf_ren_dly          :  2;
        unsigned int cfg_q_mode              :  2;
        unsigned int cfg_dist_flag           :  1;
        unsigned int cfg_arb_mode            :  1;
        unsigned int fifo_buf_ridx           :  1;
        unsigned int ck_buf_l_check_flag_dly :  1;
        unsigned int ck_buf_l_bypass         :  1;
        unsigned int ck_buf_h_check_flag_dly :  1;
        unsigned int ck_buf_h_bypass         :  1;
        unsigned int reserved_0              :  3;
    } reg;
} npu_ste_db_ste_rq_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_l_wptr                  :  7;
        unsigned int fifo_l_rptr                  :  7;
        unsigned int fifo_h_wptr                  :  7;
        unsigned int fifo_h_rptr                  :  7;
        unsigned int fifo_boundary_l_release_flag :  1;
        unsigned int fifo_boundary_h_release_flag :  1;
        unsigned int reserved_0                   :  2;
    } reg;
} npu_ste_db_ste_rq_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_boundary_vld       :  1;
        unsigned int fifo_boundary_ptr       :  7;
        unsigned int fifo_boundary_ptr_plus1 :  7;
        unsigned int fifo_l_cnt              :  8;
        unsigned int fifo_h_cnt              :  8;
        unsigned int reserved_0              :  1;
    } reg;
} npu_ste_db_ste_rq_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int stash_buf_empty         :  1;
        unsigned int stash_buf_full          :  1;
        unsigned int stash_osd_cnt           :  8;
        unsigned int stash_lp_ofst_id        :  4;
        unsigned int stashctr_2m_st          :  1;
        unsigned int cfg_stash_mode          :  2;
        unsigned int cfg_stash_osd_threshold :  8;
        unsigned int cfg_slice_id            :  2;
        unsigned int cfg_stash_2m_disable    :  1;
        unsigned int reserved_0              :  4;
    } reg;
} npu_ste_db_ste_stashctr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_msk_31_0 : 32;
    } reg;
} npu_ste_db_ste_stashctr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int osd_msk_63_32 : 32;
    } reg;
} npu_ste_db_ste_stashctr_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ar_ofifo_empty            :  1;
        unsigned int aw_ofifo_empty            :  1;
        unsigned int b_ififo_empty             :  1;
        unsigned int b_normal_buf_empty        :  1;
        unsigned int ar_ofifo_full             :  1;
        unsigned int aw_ofifo_full             :  1;
        unsigned int b_ififo_full              :  1;
        unsigned int b_normal_buf_full         :  1;
        unsigned int normal_osd_cnt            :  8;
        unsigned int stash_ofifo_wbuf_busy     :  1;
        unsigned int debug_stash_ofifo_wbuf_gp :  9;
        unsigned int normal_osd_sel            :  1;
        unsigned int reserved_0                :  5;
    } reg;
} npu_ste_db_ste_ofifo_ctr_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_normal_osd_threshold :  8;
        unsigned int reserved_0               : 24;
    } reg;
} npu_ste_db_ste_ofifo_ctr_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axis_rd_req_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axis_rdata_last_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axis_wr_req_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axis_wdata_last_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axim_rd_req_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axim_wr_req_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axim_stash_req_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int axim_stash_rsp_cnt : 32;
    } reg;
} npu_ste_db_ste_req_cnt_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_ste_version_end_t;

#endif
