/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_mmu_top
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:39
 * author/date  : 2024.9.02/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_MMU_TOP_REGIF_H__
#define __DPU_MMU_TOP_REGIF_H__

#define DPU_MMU_TOP_REG_DEFAULT_NS                    0x0000
#define DPU_MMU_TOP_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                    0 /* reg_default_ns, W1P, 1 bit */
#define DPU_MMU_TOP_REG_DEFAULT_SE                    0x0004
#define DPU_MMU_TOP_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                    0 /* reg_default_se, W1P, 1 bit */
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG               0x0040
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_BURST_SPLIT_MODE_SHIFT             0
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_BURST_SPLIT_MODE_MASK              0x00000001 /* burst_split_mode, RW, 1 bit */
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_BURST_SPLIT_EN_SHIFT               1
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_BURST_SPLIT_EN_MASK                0x00000002 /* burst_split_en, RW, 1 bit */
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_TLB_TIMEOUT_LIMIT_SHIFT            16
#define DPU_MMU_TOP_TLB_BURST_SPLIT_CFG_TLB_TIMEOUT_LIMIT_MASK             0xffff0000 /* tlb_timeout_limit, RW, 16 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0                 0x0044
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_RD_OUTS_NUM_SHIFT              0
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_RD_OUTS_NUM_MASK               0x000000ff /* dmac0_rd_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_ARREGION_SHIFT                 8
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_ARREGION_MASK                  0x00000f00 /* dmac0_arregion, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_ARCACHE_SHIFT                  12
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_ARCACHE_MASK                   0x0000f000 /* dmac0_arcache, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_BURST_LENGTH_SHIFT             16
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_0_DMAC0_BURST_LENGTH_MASK              0x00070000 /* dmac0_burst_length, RW, 3 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1                 0x0048
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_RD_OUTS_NUM_SHIFT              0
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_RD_OUTS_NUM_MASK               0x000000ff /* dmac1_rd_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_ARREGION_SHIFT                 8
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_ARREGION_MASK                  0x00000f00 /* dmac1_arregion, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_ARCACHE_SHIFT                  12
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_ARCACHE_MASK                   0x0000f000 /* dmac1_arcache, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_BURST_LENGTH_SHIFT             16
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_1_DMAC1_BURST_LENGTH_MASK              0x00070000 /* dmac1_burst_length, RW, 3 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2                 0x004c
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_RD_OUTS_NUM_SHIFT              0
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_RD_OUTS_NUM_MASK               0x000000ff /* dmac2_rd_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_ARREGION_SHIFT                 8
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_ARREGION_MASK                  0x00000f00 /* dmac2_arregion, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_ARCACHE_SHIFT                  12
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_ARCACHE_MASK                   0x0000f000 /* dmac2_arcache, RW, 4 bit */
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_BURST_LENGTH_SHIFT             16
#define DPU_MMU_TOP_TLB_REQ_BUS_CFG_2_DMAC2_BURST_LENGTH_MASK              0x00070000 /* dmac2_burst_length, RW, 3 bit */
#define DPU_MMU_TOP_TLB_ENTRY_SIZE                    0x0050
#define DPU_MMU_TOP_TLB_ENTRY_SIZE_ENTRY_UNIT_SHIFT                        0
#define DPU_MMU_TOP_TLB_ENTRY_SIZE_ENTRY_UNIT_MASK                         0x00000001 /* entry_unit, RW, 1 bit */
#define DPU_MMU_TOP_STASH_AW_TIMLIMIE_CFG             0x0060
#define DPU_MMU_TOP_STASH_AW_TIMLIMIE_CFG_STASH_TIMEOUT_LIMIT_SHIFT        0
#define DPU_MMU_TOP_STASH_AW_TIMLIMIE_CFG_STASH_TIMEOUT_LIMIT_MASK         0x0000ffff /* stash_timeout_limit, RW, 16 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0                0x0064
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AW_OUTS_NUM_SHIFT       0
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AW_OUTS_NUM_MASK        0x000000ff /* stash_dmac0_aw_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AWREGION_SHIFT          8
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AWREGION_MASK           0x00000f00 /* stash_dmac0_awregion, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AWCACHE_SHIFT           12
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AWCACHE_MASK            0x0000f000 /* stash_dmac0_awcache, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AW_EN_SHIFT             16
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_0_STASH_DMAC0_AW_EN_MASK              0x00010000 /* stash_dmac0_aw_en, RW, 1 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1                0x0068
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AW_OUTS_NUM_SHIFT       0
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AW_OUTS_NUM_MASK        0x000000ff /* stash_dmac1_aw_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AWREGION_SHIFT          8
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AWREGION_MASK           0x00000f00 /* stash_dmac1_awregion, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AWCACHE_SHIFT           12
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AWCACHE_MASK            0x0000f000 /* stash_dmac1_awcache, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AW_EN_SHIFT             16
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_1_STASH_DMAC1_AW_EN_MASK              0x00010000 /* stash_dmac1_aw_en, RW, 1 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2                0x006c
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AW_OUTS_NUM_SHIFT       0
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AW_OUTS_NUM_MASK        0x000000ff /* stash_dmac2_aw_outs_num, RW, 8 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AWREGION_SHIFT          8
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AWREGION_MASK           0x00000f00 /* stash_dmac2_awregion, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AWCACHE_SHIFT           12
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AWCACHE_MASK            0x0000f000 /* stash_dmac2_awcache, RW, 4 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AW_EN_SHIFT             16
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_STASH_DMAC2_AW_EN_MASK              0x00010000 /* stash_dmac2_aw_en, RW, 1 bit */
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_PARTID_AXI2_BYPASS_SHIFT            17
#define DPU_MMU_TOP_STASH_AW_BUS_CFG_2_PARTID_AXI2_BYPASS_MASK             0x00020000 /* partid_axi2_bypass, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG                  0x0070
#define DPU_MMU_TOP_STASH_ESCAPE_REG_STASH_INDEX_MODE_SHIFT                0
#define DPU_MMU_TOP_STASH_ESCAPE_REG_STASH_INDEX_MODE_MASK                 0x00000001 /* stash_index_mode, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_PRE_STASH_EN_SHIFT                    1
#define DPU_MMU_TOP_STASH_ESCAPE_REG_PRE_STASH_EN_MASK                     0x00000002 /* pre_stash_en, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SOFT_CFG_INDEX_EN_SHIFT               2
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SOFT_CFG_INDEX_EN_MASK                0x00000004 /* soft_cfg_index_en, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SMMU_SID_SEL_SHIFT                    3
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SMMU_SID_SEL_MASK                     0x00000008 /* smmu_sid_sel, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_STASH_ORDER_SEL_SHIFT                 4
#define DPU_MMU_TOP_STASH_ESCAPE_REG_STASH_ORDER_SEL_MASK                  0x00000010 /* stash_order_sel, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SMMU_TBU_STASH_UTLB_MISS_SHIFT        5
#define DPU_MMU_TOP_STASH_ESCAPE_REG_SMMU_TBU_STASH_UTLB_MISS_MASK         0x00000020 /* smmu_tbu_stash_utlb_miss, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_PLD_STASH_ORDER_SHIFT                 6
#define DPU_MMU_TOP_STASH_ESCAPE_REG_PLD_STASH_ORDER_MASK                  0x00000040 /* pld_stash_order, RW, 1 bit */
#define DPU_MMU_TOP_STASH_ESCAPE_REG_MONITOR_COUNT_CLOSE_SHIFT             7
#define DPU_MMU_TOP_STASH_ESCAPE_REG_MONITOR_COUNT_CLOSE_MASK              0x00000080 /* monitor_count_close, RW, 1 bit */
#define DPU_MMU_TOP_RDMA_OFF_SEL                      0x0074
#define DPU_MMU_TOP_RDMA_OFF_SEL_RDMA_OFF_SEL_SHIFT                        0
#define DPU_MMU_TOP_RDMA_OFF_SEL_RDMA_OFF_SEL_MASK                         0x00000001 /* rdma_off_sel, RW, 1 bit */
#define DPU_MMU_TOP_PREFETCH_TLB_MID                  0x0080
#define DPU_MMU_TOP_PREFETCH_TLB_MID_TBU_NSAID_SEL_SHIFT                   0
#define DPU_MMU_TOP_PREFETCH_TLB_MID_TBU_NSAID_SEL_MASK                    0x00000001 /* tbu_nsaid_sel, RW, 1 bit */
#define DPU_MMU_TOP_STASH_AW_MID                      0x0084
#define DPU_MMU_TOP_STASH_AW_MID_STASH_NSAID_SEL_SHIFT                     0
#define DPU_MMU_TOP_STASH_AW_MID_STASH_NSAID_SEL_MASK                      0x00000001 /* stash_nsaid_sel, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_BYPASS_SID                   0x0090
#define DPU_MMU_TOP_SMMU_BYPASS_SID_BYPASS_SMMU_SID_SHIFT                  0
#define DPU_MMU_TOP_SMMU_BYPASS_SID_BYPASS_SMMU_SID_MASK                   0x000000ff /* bypass_smmu_sid, RW, 8 bit */
#define DPU_MMU_TOP_SMMU_TBU_BYPASS0                  0x00a0
#define DPU_MMU_TOP_SMMU_TBU_BYPASS0_SC_SMMU_TBU_BYPASS_0_SHIFT            0
#define DPU_MMU_TOP_SMMU_TBU_BYPASS0_SC_SMMU_TBU_BYPASS_0_MASK             0x00000001 /* sc_smmu_tbu_bypass_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0             0x00a4
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0_SC_SMMU_TBU_PUSH_BYPASS_0_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0_SC_SMMU_TBU_PUSH_BYPASS_0_MASK   0x00000001 /* sc_smmu_tbu_push_bypass_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF0                 0x00a8
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF0_SC_SMMU_TBU_UTLB_ROUNDROBIN_0_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF0_SC_SMMU_TBU_UTLB_ROUNDROBIN_0_MASK   0x00000001 /* sc_smmu_tbu_utlb_roundrobin_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF0_SC_SMMU_TBU_MAX_TOK_TRANS_0_SHIFT    1
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF0_SC_SMMU_TBU_MAX_TOK_TRANS_0_MASK     0x0000007e /* sc_smmu_tbu_max_tok_trans_0, RW, 6 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0                  0x00ac
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QACTIVE_CG_THRESH_0_SHIFT 0
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QACTIVE_CG_THRESH_0_MASK  0x0000ffff /* sc_smmu_tbu_qactive_cg_thresh_0, RW, 16 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QREQN_CG_SET_0_SHIFT      16
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QREQN_CG_SET_0_MASK       0x00010000 /* sc_smmu_tbu_qreqn_cg_set_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QCH_CG_CTRL_EN_0_SHIFT    17
#define DPU_MMU_TOP_SMMU_TBU_CG_SET0_SC_SMMU_TBU_QCH_CG_CTRL_EN_0_MASK     0x00020000 /* sc_smmu_tbu_qch_cg_ctrl_en_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0                   0x00b0
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCH_CG_STATE_NXT_0_SHIFT   0
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCH_CG_STATE_NXT_0_MASK    0x00000003 /* sc_smmu_tbu_qch_cg_state_nxt_0, RO, 2 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCH_CG_STATE_0_SHIFT       2
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCH_CG_STATE_0_MASK        0x0000000c /* sc_smmu_tbu_qch_cg_state_0, RO, 2 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCTRL_CLKEN_ST_0_SHIFT     4
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QCTRL_CLKEN_ST_0_MASK      0x00000010 /* sc_smmu_tbu_qctrl_clken_st_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QACTIVE_CG_ST_0_SHIFT      5
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QACTIVE_CG_ST_0_MASK       0x00000020 /* sc_smmu_tbu_qactive_cg_st_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QDENY_CG_ST_0_SHIFT        6
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QDENY_CG_ST_0_MASK         0x00000040 /* sc_smmu_tbu_qdeny_cg_st_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QACCEPTN_CG_ST_0_SHIFT     7
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QACCEPTN_CG_ST_0_MASK      0x00000080 /* sc_smmu_tbu_qacceptn_cg_st_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QREQN_CG_ST_0_SHIFT        8
#define DPU_MMU_TOP_SMMU_TBU_CG_ST0_SC_SMMU_TBU_QREQN_CG_ST_0_MASK         0x00000100 /* sc_smmu_tbu_qreqn_cg_st_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD0                0x00b4
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD0_SC_SMMU_TBU_QREQN_PD_0_SHIFT        0
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD0_SC_SMMU_TBU_QREQN_PD_0_MASK         0x00000001 /* sc_smmu_tbu_qreqn_pd_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0                 0x00b8
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QACTIVE_PD_0_SHIFT       0
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QACTIVE_PD_0_MASK        0x00000001 /* sc_smmu_tbu_qactive_pd_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QDENY_PD_0_SHIFT         1
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QDENY_PD_0_MASK          0x00000002 /* sc_smmu_tbu_qdeny_pd_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QACCEPTN_PD_0_SHIFT      2
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST0_SC_SMMU_TBU_QACCEPTN_PD_0_MASK       0x00000004 /* sc_smmu_tbu_qacceptn_pd_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ0                 0x00bc
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ0_SC_SMMU_TBU_PMUSNAPSHOT_REQ_0_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ0_SC_SMMU_TBU_PMUSNAPSHOT_REQ_0_MASK   0x00000001 /* sc_smmu_tbu_pmusnapshot_req_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK0                 0x00c0
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK0_SC_SMMU_TBU_PMUSNAPSHOT_ACK_0_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK0_SC_SMMU_TBU_PMUSNAPSHOT_ACK_0_MASK   0x00000001 /* sc_smmu_tbu_pmusnapshot_ack_0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE0            0x00c4
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE0_SC_SMMU_TBU_SEC_OVERRIDE_0_SHIFT 0
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE0_SC_SMMU_TBU_SEC_OVERRIDE_0_MASK  0x00000001 /* sc_smmu_tbu_sec_override_0, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG0               0x00c8
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG0_IDLE_FLAG_SMMU_TBU0_SHIFT          0
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG0_IDLE_FLAG_SMMU_TBU0_MASK           0x00000001 /* idle_flag_smmu_tbu0, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_BYPASS1                  0x00f0
#define DPU_MMU_TOP_SMMU_TBU_BYPASS1_SC_SMMU_TBU_BYPASS_1_SHIFT            0
#define DPU_MMU_TOP_SMMU_TBU_BYPASS1_SC_SMMU_TBU_BYPASS_1_MASK             0x00000001 /* sc_smmu_tbu_bypass_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1             0x00f4
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1_SC_SMMU_TBU_PUSH_BYPASS_1_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1_SC_SMMU_TBU_PUSH_BYPASS_1_MASK   0x00000001 /* sc_smmu_tbu_push_bypass_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF1                 0x00f8
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF1_SC_SMMU_TBU_UTLB_ROUNDROBIN_1_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF1_SC_SMMU_TBU_UTLB_ROUNDROBIN_1_MASK   0x00000001 /* sc_smmu_tbu_utlb_roundrobin_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF1_SC_SMMU_TBU_MAX_TOK_TRANS_1_SHIFT    1
#define DPU_MMU_TOP_SMMU_TBU_TIE_OFF1_SC_SMMU_TBU_MAX_TOK_TRANS_1_MASK     0x0000007e /* sc_smmu_tbu_max_tok_trans_1, RW, 6 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1                  0x00fc
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QACTIVE_CG_THRESH_1_SHIFT 0
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QACTIVE_CG_THRESH_1_MASK  0x0000ffff /* sc_smmu_tbu_qactive_cg_thresh_1, RW, 16 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QREQN_CG_SET_1_SHIFT      16
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QREQN_CG_SET_1_MASK       0x00010000 /* sc_smmu_tbu_qreqn_cg_set_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QCH_CG_CTRL_EN_1_SHIFT    17
#define DPU_MMU_TOP_SMMU_TBU_CG_SET1_SC_SMMU_TBU_QCH_CG_CTRL_EN_1_MASK     0x00020000 /* sc_smmu_tbu_qch_cg_ctrl_en_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1                   0x0100
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCH_CG_STATE_NXT_1_SHIFT   0
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCH_CG_STATE_NXT_1_MASK    0x00000003 /* sc_smmu_tbu_qch_cg_state_nxt_1, RO, 2 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCH_CG_STATE_1_SHIFT       2
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCH_CG_STATE_1_MASK        0x0000000c /* sc_smmu_tbu_qch_cg_state_1, RO, 2 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCTRL_CLKEN_ST_1_SHIFT     4
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QCTRL_CLKEN_ST_1_MASK      0x00000010 /* sc_smmu_tbu_qctrl_clken_st_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QACTIVE_CG_ST_1_SHIFT      5
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QACTIVE_CG_ST_1_MASK       0x00000020 /* sc_smmu_tbu_qactive_cg_st_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QDENY_CG_ST_1_SHIFT        6
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QDENY_CG_ST_1_MASK         0x00000040 /* sc_smmu_tbu_qdeny_cg_st_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QACCEPTN_CG_ST_1_SHIFT     7
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QACCEPTN_CG_ST_1_MASK      0x00000080 /* sc_smmu_tbu_qacceptn_cg_st_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QREQN_CG_ST_1_SHIFT        8
#define DPU_MMU_TOP_SMMU_TBU_CG_ST1_SC_SMMU_TBU_QREQN_CG_ST_1_MASK         0x00000100 /* sc_smmu_tbu_qreqn_cg_st_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD1                0x0104
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD1_SC_SMMU_TBU_QREQN_PD_1_SHIFT        0
#define DPU_MMU_TOP_SMMU_TBU_QREQN_PD1_SC_SMMU_TBU_QREQN_PD_1_MASK         0x00000001 /* sc_smmu_tbu_qreqn_pd_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1                 0x0108
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QACTIVE_PD_1_SHIFT       0
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QACTIVE_PD_1_MASK        0x00000001 /* sc_smmu_tbu_qactive_pd_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QDENY_PD_1_SHIFT         1
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QDENY_PD_1_MASK          0x00000002 /* sc_smmu_tbu_qdeny_pd_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QACCEPTN_PD_1_SHIFT      2
#define DPU_MMU_TOP_SMMU_TBU_PORT_ST1_SC_SMMU_TBU_QACCEPTN_PD_1_MASK       0x00000004 /* sc_smmu_tbu_qacceptn_pd_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ1                 0x010c
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ1_SC_SMMU_TBU_PMUSNAPSHOT_REQ_1_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PMU_REQ1_SC_SMMU_TBU_PMUSNAPSHOT_REQ_1_MASK   0x00000001 /* sc_smmu_tbu_pmusnapshot_req_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK1                 0x0110
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK1_SC_SMMU_TBU_PMUSNAPSHOT_ACK_1_SHIFT  0
#define DPU_MMU_TOP_SMMU_TBU_PMU_ACK1_SC_SMMU_TBU_PMUSNAPSHOT_ACK_1_MASK   0x00000001 /* sc_smmu_tbu_pmusnapshot_ack_1, RO, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE1            0x0114
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE1_SC_SMMU_TBU_SEC_OVERRIDE_1_SHIFT 0
#define DPU_MMU_TOP_SMMU_TBU_SEC_OVERRIDE1_SC_SMMU_TBU_SEC_OVERRIDE_1_MASK  0x00000001 /* sc_smmu_tbu_sec_override_1, RW, 1 bit */
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG1               0x0118
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG1_IDLE_FLAG_SMMU_TBU1_SHIFT          0
#define DPU_MMU_TOP_SMMU_TBU_IDLE_FLAG1_IDLE_FLAG_SMMU_TBU1_MASK           0x00000001 /* idle_flag_smmu_tbu1, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG                   0x0150
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARADDR_S0_SHIFT                        0
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARADDR_S0_MASK                         0x3fffffff /* araddr_s0, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARVALID_S0_SHIFT                       30
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARVALID_S0_MASK                        0x40000000 /* arvalid_s0, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARREADY_S0_SHIFT                       31
#define DPU_MMU_TOP_AXI_S0_AR_DEBUG_ARREADY_S0_MASK                        0x80000000 /* arready_s0, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG                   0x0154
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARADDR_S1_SHIFT                        0
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARADDR_S1_MASK                         0x3fffffff /* araddr_s1, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARVALID_S1_SHIFT                       30
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARVALID_S1_MASK                        0x40000000 /* arvalid_s1, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARREADY_S1_SHIFT                       31
#define DPU_MMU_TOP_AXI_S1_AR_DEBUG_ARREADY_S1_MASK                        0x80000000 /* arready_s1, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG                   0x0158
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARADDR_S2_SHIFT                        0
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARADDR_S2_MASK                         0x3fffffff /* araddr_s2, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARVALID_S2_SHIFT                       30
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARVALID_S2_MASK                        0x40000000 /* arvalid_s2, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARREADY_S2_SHIFT                       31
#define DPU_MMU_TOP_AXI_S2_AR_DEBUG_ARREADY_S2_MASK                        0x80000000 /* arready_s2, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG                   0x015c
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWADDR_S0_SHIFT                        0
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWADDR_S0_MASK                         0x3fffffff /* awaddr_s0, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWVALID_S0_SHIFT                       30
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWVALID_S0_MASK                        0x40000000 /* awvalid_s0, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWREADY_S0_SHIFT                       31
#define DPU_MMU_TOP_AXI_S0_AW_DEBUG_AWREADY_S0_MASK                        0x80000000 /* awready_s0, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG                   0x0160
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWADDR_S1_SHIFT                        0
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWADDR_S1_MASK                         0x3fffffff /* awaddr_s1, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWVALID_S1_SHIFT                       30
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWVALID_S1_MASK                        0x40000000 /* awvalid_s1, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWREADY_S1_SHIFT                       31
#define DPU_MMU_TOP_AXI_S1_AW_DEBUG_AWREADY_S1_MASK                        0x80000000 /* awready_s1, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG                   0x0164
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWADDR_S2_SHIFT                        0
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWADDR_S2_MASK                         0x3fffffff /* awaddr_s2, RO, 30 bit */
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWVALID_S2_SHIFT                       30
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWVALID_S2_MASK                        0x40000000 /* awvalid_s2, RO, 1 bit */
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWREADY_S2_SHIFT                       31
#define DPU_MMU_TOP_AXI_S2_AW_DEBUG_AWREADY_S2_MASK                        0x80000000 /* awready_s2, RO, 1 bit */
#define DPU_MMU_TOP_TLB_MISS_REG                      0x0168
#define DPU_MMU_TOP_CMD_NUM_REG                       0x016c
#define DPU_MMU_TOP_WAIT_CYCLE_REG                    0x0170
#define DPU_MMU_TOP_DEBUG_CFG_REG                     0x0174
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_WAIT_CYCLE_SEL_SHIFT                 0
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_WAIT_CYCLE_SEL_MASK                  0x0000007f /* tlb_wait_cycle_sel, RW, 7 bit */
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_CMD_NUM_SEL_SHIFT                    8
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_CMD_NUM_SEL_MASK                     0x00007f00 /* tlb_cmd_num_sel, RW, 7 bit */
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_MISS_NUM_SEL_SHIFT                   16
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_MISS_NUM_SEL_MASK                    0x007f0000 /* tlb_miss_num_sel, RW, 7 bit */
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_MISS_NUM_CLR_SHIFT                   23
#define DPU_MMU_TOP_DEBUG_CFG_REG_TLB_MISS_NUM_CLR_MASK                    0x00800000 /* tlb_miss_num_clr, RW, 1 bit */
#define DPU_MMU_TOP_WAIT_CYCLE_TOTAL                  0x0178
#define DPU_MMU_TOP_CMD_NUM_TOTAL                     0x017c
#define DPU_MMU_TOP_MISS_NUM_TOTAL                    0x0180
#define DPU_MMU_TOP_STASH_DBG_REG                     0x0184
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_BRESP_SHIFT                  0
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_BRESP_MASK                   0x00000003 /* stash_dmac0_bresp, RO, 2 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_BRESP_SHIFT                  2
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_BRESP_MASK                   0x0000000c /* stash_dmac1_bresp, RO, 2 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_BRESP_SHIFT                  4
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_BRESP_MASK                   0x00000030 /* stash_dmac2_bresp, RO, 2 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI0_RREADY_M_SHIFT                      6
#define DPU_MMU_TOP_STASH_DBG_REG_AXI0_RREADY_M_MASK                       0x00000040 /* axi0_rready_m, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI1_RREADY_M_SHIFT                      7
#define DPU_MMU_TOP_STASH_DBG_REG_AXI1_RREADY_M_MASK                       0x00000080 /* axi1_rready_m, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI2_RREADY_M_SHIFT                      8
#define DPU_MMU_TOP_STASH_DBG_REG_AXI2_RREADY_M_MASK                       0x00000100 /* axi2_rready_m, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_HEAD_BUF_MONITOR_FULL_SHIFT  9
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_HEAD_BUF_MONITOR_FULL_MASK   0x00000200 /* stash_dmac0_head_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_HEAD_BUF_MONITOR_FULL_SHIFT  10
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_HEAD_BUF_MONITOR_FULL_MASK   0x00000400 /* stash_dmac1_head_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_HEAD_BUF_MONITOR_FULL_SHIFT  11
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_HEAD_BUF_MONITOR_FULL_MASK   0x00000800 /* stash_dmac2_head_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_PLD_BUF_MONITOR_FULL_SHIFT   12
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_PLD_BUF_MONITOR_FULL_MASK    0x00001000 /* stash_dmac0_pld_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_PLD_BUF_MONITOR_FULL_SHIFT   13
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_PLD_BUF_MONITOR_FULL_MASK    0x00002000 /* stash_dmac1_pld_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_PLD_BUF_MONITOR_FULL_SHIFT   14
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_PLD_BUF_MONITOR_FULL_MASK    0x00004000 /* stash_dmac2_pld_buf_monitor_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_TLB_CACHE_FULL_SHIFT         15
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_TLB_CACHE_FULL_MASK          0x00008000 /* stash_dmac0_tlb_cache_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_TLB_CACHE_FULL_SHIFT         16
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_TLB_CACHE_FULL_MASK          0x00010000 /* stash_dmac1_tlb_cache_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_TLB_CACHE_FULL_SHIFT         17
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_TLB_CACHE_FULL_MASK          0x00020000 /* stash_dmac2_tlb_cache_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_HEAD_BUF_FULL_SHIFT          18
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_HEAD_BUF_FULL_MASK           0x00040000 /* stash_dmac0_head_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_HEAD_BUF_FULL_SHIFT          19
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_HEAD_BUF_FULL_MASK           0x00080000 /* stash_dmac1_head_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_HEAD_BUF_FULL_SHIFT          20
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_HEAD_BUF_FULL_MASK           0x00100000 /* stash_dmac2_head_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_PLD_BUF_FULL_SHIFT           21
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_PLD_BUF_FULL_MASK            0x00200000 /* stash_dmac0_pld_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_PLD_BUF_FULL_SHIFT           22
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_PLD_BUF_FULL_MASK            0x00400000 /* stash_dmac1_pld_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_PLD_BUF_FULL_SHIFT           23
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_PLD_BUF_FULL_MASK            0x00800000 /* stash_dmac2_pld_buf_full, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_TIMEOUT_SHIFT                24
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC0_TIMEOUT_MASK                 0x01000000 /* stash_dmac0_timeout, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_TIMEOUT_SHIFT                25
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC1_TIMEOUT_MASK                 0x02000000 /* stash_dmac1_timeout, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_TIMEOUT_SHIFT                26
#define DPU_MMU_TOP_STASH_DBG_REG_STASH_DMAC2_TIMEOUT_MASK                 0x04000000 /* stash_dmac2_timeout, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI0_MONITOR_EMPTY_SHIFT                 27
#define DPU_MMU_TOP_STASH_DBG_REG_AXI0_MONITOR_EMPTY_MASK                  0x08000000 /* axi0_monitor_empty, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI1_MONITOR_EMPTY_SHIFT                 28
#define DPU_MMU_TOP_STASH_DBG_REG_AXI1_MONITOR_EMPTY_MASK                  0x10000000 /* axi1_monitor_empty, RO, 1 bit */
#define DPU_MMU_TOP_STASH_DBG_REG_AXI2_MONITOR_EMPTY_SHIFT                 29
#define DPU_MMU_TOP_STASH_DBG_REG_AXI2_MONITOR_EMPTY_MASK                  0x20000000 /* axi2_monitor_empty, RO, 1 bit */



/**
  * @union       dpu_mmu_top_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_reg_default_ns_t;
/**
  * @union       dpu_mmu_top_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_reg_default_se_t;
/**
  * @union       dpu_mmu_top_tlb_burst_split_cfg_t
  * @address     0x0040
  * @brief       tlb burst transation cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int burst_split_mode  :  1; /* RW, reset: 0x0, 0:预取tlb命令跨128B会进行拆分\n1:预取tlb命令跨256B会进行拆分 */
        unsigned int burst_split_en    :  1; /* RW, reset: 0x1, 0：预取请求不做地址拆分；\n1：预取请求做地址拆分。\nburst_split_en固定配置为1 */
        unsigned int reserved_0        : 14; /* NA, Reserved */
        unsigned int tlb_timeout_limit : 16; /* RW, reset: 0xffff, 预取tlb超时中断计数阈值，debug使用；\n不可配置为0，否则会一直触发超时中断 */
    } reg;
} dpu_mmu_top_tlb_burst_split_cfg_t;
/**
  * @union       dpu_mmu_top_tlb_req_bus_cfg_0_t
  * @address     0x0044
  * @brief       tlb transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac0_rd_outs_num  :  8; /* RW, reset: 0x10, AXI0预取tlb请求的outstanding阈值,最大配置为16；\n0:在AXI0口上，预取tlb请求无oustanding限制；\n1~32：AXI0口预取tlb请求的outstanding阈值；\nAXI0相关配置P1H0、P1H1、Part2、Part0、VEU需要 */
        unsigned int dmac0_arregion     :  4; /* RW, reset: 0x0, axi0 arregion cfg */
        unsigned int dmac0_arcache      :  4; /* RW, reset: 0x0, axi0 arcache cfg,默认配置为4’b0000\narcache[0]:0,Non-bufferable;1,bufferable\narcache[1]:0:Non-modifiable;1，modifiable\narcache[2]:0,No allocate;1,Read-allocate\narcache[3]:0，No allocate;1,Write-allocate */
        unsigned int dmac0_burst_length :  3; /* RW, reset: 0x0, 预取tlb请求，在AXI0出口处最大的burst传输量：\n0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0         : 13; /* NA, reserved */
    } reg;
} dpu_mmu_top_tlb_req_bus_cfg_0_t;
/**
  * @union       dpu_mmu_top_tlb_req_bus_cfg_1_t
  * @address     0x0048
  * @brief       tlb transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac1_rd_outs_num  :  8; /* RW, reset: 0x10, AXI1预取tlb请求的outstanding阈值,最大配置为16；\n0:在AXI1口上，预取tlb请求无oustanding限制；\n1~32：AXI1口预取tlb请求的outstanding阈值.\nAXI1相关配置仅P1H0、P1H1、Part2使用 */
        unsigned int dmac1_arregion     :  4; /* RW, reset: 0x0, axi1 arregion cfg */
        unsigned int dmac1_arcache      :  4; /* RW, reset: 0x0, axi1 arcache cfg,默认配置为4’b0000\narcache[0]:0,Non-bufferable;1,bufferable\narcache[1]:0:Non-modifiable;1，modifiable\narcache[2]:0,No allocate;1,Read-allocate\narcache[3]:0，No allocate;1,Write-allocate */
        unsigned int dmac1_burst_length :  3; /* RW, reset: 0x0, 预取tlb请求，在AXI1出口处最大的burst传输量：\n0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0         : 13; /* NA, reserved */
    } reg;
} dpu_mmu_top_tlb_req_bus_cfg_1_t;
/**
  * @union       dpu_mmu_top_tlb_req_bus_cfg_2_t
  * @address     0x004c
  * @brief       tlb transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dmac2_rd_outs_num  :  8; /* RW, reset: 0x10, AXI2预取tlb请求的outstanding阈值,最大配置为16；\n0:在AXI2口上，预取tlb请求无oustanding限制；\n1~32：AXI2口预取tlb请求的outstanding阈值\nAXI2相关配置仅P1H0使用 */
        unsigned int dmac2_arregion     :  4; /* RW, reset: 0x0, axi2 arregion cfg */
        unsigned int dmac2_arcache      :  4; /* RW, reset: 0x0, axi2 arcache cfg,默认配置为4’b0000\narcache[0]:0,Non-bufferable;1,bufferable\narcache[1]:0:Non-modifiable;1，modifiable\narcache[2]:0,No allocate;1,Read-allocate\narcache[3]:0，No allocate;1,Write-allocate */
        unsigned int dmac2_burst_length :  3; /* RW, reset: 0x0, 预取tlb请求，在AXI2出口处最大的burst传输量：\n0:128B,\n1:256B,\n2:512B,\n3:1KB,\n4:2KB,\n5:4KB */
        unsigned int reserved_0         : 13; /* NA, reserved */
    } reg;
} dpu_mmu_top_tlb_req_bus_cfg_2_t;
/**
  * @union       dpu_mmu_top_tlb_entry_size_t
  * @address     0x0050
  * @brief       tlb_entry_size cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int entry_unit :  1; /* RW, reset: 0x0, 0:tlb_entry unit is 4KB\n1:tlb_entry unit is 16KB */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_tlb_entry_size_t;
/**
  * @union       dpu_mmu_top_stash_aw_timlimie_cfg_t
  * @address     0x0060
  * @brief       stash_aw timeout cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_timeout_limit : 16; /* RW, reset: 0xffff, stash_aw超时中断计数阈值，debug使用；\n不可配置为0，否则会一直触发超时中断 */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_aw_timlimie_cfg_t;
/**
  * @union       dpu_mmu_top_stash_aw_bus_cfg_0_t
  * @address     0x0064
  * @brief       stash_aw transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_dmac0_aw_outs_num :  8; /* RW, reset: 0x40, AXI0 stash_aw请求的outstanding阈值,最大配置为32；\n0:在AXI0口上，预取tlb请求无oustanding限制；\n1~64：AXI0口预取tlb请求的outstanding阈值；\n此寄存器配置为>=32，均表示outstaning能力为32\nAXI0相关配置P1H0、P1H1、Part2、Part0、VEU需要 */
        unsigned int stash_dmac0_awregion    :  4; /* RW, reset: 0x0, axi0 awregion cfg */
        unsigned int stash_dmac0_awcache     :  4; /* RW, reset: 0x0, axi0 awcache cfg,默认配置为4’b0000\nawcache[0]:0,Non-bufferable;1,bufferable\nawcache[1]:0:Non-modifiable;1，modifiable\nawcache[2]:0,No allocate;1,Read-allocate\nawcache[3]:0，No allocate;1,Write-allocate */
        unsigned int stash_dmac0_aw_en       :  1; /* RW, reset: 0x1, stash传输使能寄存器：\n1:axi0 stash传输使能；\n0:axi0 stash传输关闭。\n当AXI0对应的SMMU处于hw_bypass或者global bypass状态下，配置为0；其余情况配置为1.\n如果该寄存器配置为1，对应的dmmu_tbu未使能或者为安全数据流，对应的dmmu_tbu stash传输仍然处于关闭状态 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_aw_bus_cfg_0_t;
/**
  * @union       dpu_mmu_top_stash_aw_bus_cfg_1_t
  * @address     0x0068
  * @brief       stash_aw transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_dmac1_aw_outs_num :  8; /* RW, reset: 0x40, AXI1 stash_aw请求的outstanding阈值,最大配置为32；\n0:在AXI1口上，预取tlb请求无oustanding限制；\n1~64：AXI1口预取tlb请求的outstanding阈值；\n此寄存器配置为>=32，均表示outstaning能力为32\nAXI1相关配置P1H0、P1H1、Part2需要 */
        unsigned int stash_dmac1_awregion    :  4; /* RW, reset: 0x0, axi2 awregion cfg */
        unsigned int stash_dmac1_awcache     :  4; /* RW, reset: 0x0, axi1 awcache cfg,默认配置为4’b0000\nawcache[0]:0,Non-bufferable;1,bufferable\nawcache[1]:0:Non-modifiable;1，modifiable\nawcache[2]:0,No allocate;1,Read-allocate\nawcache[3]:0，No allocate;1,Write-allocate */
        unsigned int stash_dmac1_aw_en       :  1; /* RW, reset: 0x1, stash传输使能寄存器：\n1:axi0 stash传输使能；\n0:axi0 stash传输关闭。\n当AXI1对应的SMMU处于hw_bypass或者global bypass状态下，配置为0；其余情况配置为1。\n如果该寄存器配置为1，对应的dmmu_tbu未使能或者为安全数据流，对应的dmmu_tbu stash传输仍然处于关闭状态 */
        unsigned int reserved_0              : 15; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_aw_bus_cfg_1_t;
/**
  * @union       dpu_mmu_top_stash_aw_bus_cfg_2_t
  * @address     0x006c
  * @brief       stash_aw transation axi parameter cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_dmac2_aw_outs_num :  8; /* RW, reset: 0x40, AXI2 stash_aw请求的outstanding阈值,最大配置为32；\n0:在AXI2口上，预取tlb请求无oustanding限制；\n1~64：AXI2口预取tlb请求的outstanding阈值；\n此寄存器配置为>=32，均表示outstaning能力为32\nAXI2仅P1H0需要 */
        unsigned int stash_dmac2_awregion    :  4; /* RW, reset: 0x0, axi2 awregion cfg */
        unsigned int stash_dmac2_awcache     :  4; /* RW, reset: 0x0, axi2 awcache cfg,默认配置为4’b0000\nawcache[0]:0,Non-bufferable;1,bufferable\nawcache[1]:0:Non-modifiable;1，modifiable\nawcache[2]:0,No allocate;1,Read-allocate\nawcache[3]:0，No allocate;1,Write-allocate */
        unsigned int stash_dmac2_aw_en       :  1; /* RW, reset: 0x1, stash传输使能寄存器：\n1:axi2 stash传输使能；\n0:axi2 stash传输关闭。\n当AXI2对应的SMMU处于hw_bypass或者global bypass状态下，配置为0；其余情况配置为1。\n如果该寄存器配置为1，对应的dmmu_tbu未使能或者为安全数据流，对应的dmmu_tbu stash传输仍然处于关闭状态 */
        unsigned int partid_axi2_bypass      :  1; /* RW, reset: 0x0, 1:axi2 partid bypass smmu输出，仅P1H0离线RDMA数据流需要hw_bypass smmu时，配置为1，\nnot used */
        unsigned int reserved_0              : 14; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_aw_bus_cfg_2_t;
/**
  * @union       dpu_mmu_top_stash_escape_reg_t
  * @address     0x0070
  * @brief       stash escape mode
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_index_mode         :  1; /* RW, reset: 0x1, stash mtlb index映射策略\n0：mtlb index值和dmmu访问tlb buffer地址一一对应,作为逃生手段，正常情况下配置为1\n1：mtbl indx值相较dmmu访问tlb buffer地址+2，性能更优\nNot used */
        unsigned int pre_stash_en             :  1; /* RW, reset: 0x1, 0:关闭dmmu预取dmmu tlb请求的stash传输，作为逃生手段，正常情况下配置为1\n1:开启dmmu预取dmmu tlb请求的stash传输，性能更优.\n仅允许配置为1 */
        unsigned int soft_cfg_index_en        :  1; /* RW, reset: 0x0, 0:Direct index的基地址由硬件tie值分配；\n1:Direct index的基地址由软件配置，作为逃生手段，正常情况下配置为0 */
        unsigned int smmu_sid_sel             :  1; /* RW, reset: 0x1, 0:smmu sid统一由dmmu寄存器配置；\n1:smmu sid统一由media1_subsys寄存器配置。作为逃生手段，防止cmdlist无法配置smmu_sid的情况，正常情况下配置为1 */
        unsigned int stash_order_sel          :  1; /* RW, reset: 0x1, 1:Pld stash buf中对于同一个4KB/16KB VA，按照先进先出方式发出Stash，性能更优\n0:Pld stash buf中对于同一个4KB/16KB VA，按照round-robin仲裁方式发出Stash */
        unsigned int smmu_tbu_stash_utlb_miss :  1; /* RW, reset: 0x1, 1:stash请求不会会触发SMMU UTLB Hit，肯定会触发SMMU UTLB Miss；\n0:stash请求会触发SMMU UTLB Hit，此为SMMU原始代码逻辑，为逃生机制。\n配置为1性能更优，配置为0，为逃生选项 */
        unsigned int pld_stash_order          :  1; /* RW, reset: 0x0, 0:待当前同一个direct_index的实取VA全部发出，才可发送该笔pld stash。性能更优\n1:将PLD stash buf中的信息顺序发出Stash，逻辑简单，作为逃生手段\n正常情况下配置为0，配置为1为逃生选项 */
        unsigned int monitor_count_close      :  1; /* RW, reset: 0x0, 0:正常情况配置为0，为了减少反压总线rready的概率；\n1:作为逃生手段 */
        unsigned int reserved_0               : 24; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_escape_reg_t;
/**
  * @union       dpu_mmu_top_rdma_off_sel_t
  * @address     0x0074
  * @brief       rdma off sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_off_sel :  1; /* RW, reset: 0x0, 仅支持初始化配置，仅作用在P1H0 RDMA离线数据流上\n0:默认配置为0，PAD场景下配置为0.PAD场景下P1H0最多支持3条离线rdma path，每条rdma path osd最大=64；\n1:仅在手机应用场景下，配置为1.手机场景下，P1H0最多支持4条离线rdma path，每条rdma path osd最大=32\n仅在P1H0中，离线rdma通道对应的tbu此bit配置生效(即通过P1H0 AXI2口的tbu)，其余partion中此bit配置无效 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_rdma_off_sel_t;
/**
  * @union       dpu_mmu_top_prefetch_tlb_mid_t
  * @address     0x0080
  * @brief       prefetch tlb mid
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_nsaid_sel :  1; /* RW, reset: 0x0, NSAID 安全建全值选择，硬件内部赋值固定值。\n[0] 为0，硬件选择固定的非安全值\n      为1，硬件选择固定的安全值(此值由SOC规划，硬件实现，软件不关系配置为多少)\nDPU DMMU固定输出nsaid值:8'd208;\nVEU DMMU固定输出nsaid值:8'd214 */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_prefetch_tlb_mid_t;
/**
  * @union       dpu_mmu_top_stash_aw_mid_t
  * @address     0x0084
  * @brief       stash_aw mid
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_nsaid_sel :  1; /* RW, reset: 0x0, NSAID 安全建全值选择，硬件内部赋值固定值。\n[0] 为0，硬件选择固定的非安全值\n      为1，硬件选择固定的安全值(此值由SOC规划，硬件实现，软件不关系配置为多少)\nDPU DMMU固定输出nsaid值:8'd208;\nVEU DMMU固定输出nsaid值:8'd214 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_aw_mid_t;
/**
  * @union       dpu_mmu_top_smmu_bypass_sid_t
  * @address     0x0090
  * @brief       bypass smmu sid
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_smmu_sid :  8; /* RW, reset: 0x00, bypass dmmu+smmu数据流对应的SID号\n应用在cmdlist数据流、wb_header_info数据流 */
        unsigned int reserved_0      : 24; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_bypass_sid_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_bypass0_t
  * @address     0x00a0
  * @brief       tbu_bypass_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_bypass_0 :  1; /* RW, reset: 0x0, 硬件bypass smmu_tbu0 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_bypass0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_push_bypass0_t
  * @address     0x00a4
  * @brief       tbu_push_bypass_0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_push_bypass_0 :  1; /* RW, reset: 0x0, 硬件bypass smmu_tbu0 qos-push功能 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_push_bypass0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_tie_off0_t
  * @address     0x00a8
  * @brief       TBU tie-off cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_utlb_roundrobin_0 :  1; /* RW, reset: 0x0, TBU tie-off配置接口:utlb_roundrobin接口，含义见mmu600手册 */
        unsigned int sc_smmu_tbu_max_tok_trans_0   :  6; /* RW, reset: 0x3f, TBU tie-off配置接口:max_tok_trans接口，表示最大的tbu master数目，固定配置为6'h3f */
        unsigned int reserved_0                    : 25; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_tie_off0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_cg_set0_t
  * @address     0x00ac
  * @brief       cg_port cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qactive_cg_thresh_0 : 16; /* RW, reset: 0x0000, qactive_cg计数阈值，使能clock-gate q-channel硬件控制后，qactive_cg接口持续为0达到阈值时才触发低功耗。\n初始化配置为16'h100 */
        unsigned int sc_smmu_tbu_qreqn_cg_set_0      :  1; /* RW, reset: 0x0, qreqn_cg接口电平驱动值，只在不使能clock-gate q-channel硬件控制时生效 */
        unsigned int sc_smmu_tbu_qch_cg_ctrl_en_0    :  1; /* RW, reset: 0x0, clock-gate q-channel硬件控制使能，1：enable，0：disable；\n初始化配置为1 */
        unsigned int reserved_0                      : 14; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_cg_set0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_cg_st0_t
  * @address     0x00b0
  * @brief       tbu cg port status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qch_cg_state_nxt_0 :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机next状态 */
        unsigned int sc_smmu_tbu_qch_cg_state_0     :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机当前状态 */
        unsigned int sc_smmu_tbu_qctrl_clken_st_0   :  1; /* RO, reset: 0x0, clock-gate q-channel硬件控制逻辑clock gate cell的enable状态 */
        unsigned int sc_smmu_tbu_qactive_cg_st_0    :  1; /* RO, reset: 0x0, qactive_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qdeny_cg_st_0      :  1; /* RO, reset: 0x0, qdeny_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qacceptn_cg_st_0   :  1; /* RO, reset: 0x0, qacceptn_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qreqn_cg_st_0      :  1; /* RO, reset: 0x0, qreqn_cg接口电平状态 */
        unsigned int reserved_0                     : 23; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_cg_st0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_qreqn_pd0_t
  * @address     0x00b4
  * @brief       tbu qreqn_pd port level
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qreqn_pd_0 :  1; /* RW, reset: 0x0, qreqn_pd接口电平驱动值\n初始化配置为1 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_qreqn_pd0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_port_st0_t
  * @address     0x00b8
  * @brief       tbu port_level_status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qactive_pd_0  :  1; /* RO, reset: 0x0, qactive_pd接口电平状态 */
        unsigned int sc_smmu_tbu_qdeny_pd_0    :  1; /* RO, reset: 0x0, qdeny_pd接口电平状态 */
        unsigned int sc_smmu_tbu_qacceptn_pd_0 :  1; /* RO, reset: 0x0, qacceptn_pd接口电平状态 */
        unsigned int reserved_0                : 29; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_port_st0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_pmu_req0_t
  * @address     0x00bc
  * @brief       tbu pmusnapshot_req
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_pmusnapshot_req_0 :  1; /* RW, reset: 0x0, pmusnapshot_req接口电平驱动值 */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_pmu_req0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_pmu_ack0_t
  * @address     0x00c0
  * @brief       tbu_pmusnapshot_ack
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_pmusnapshot_ack_0 :  1; /* RO, reset: 0x0, pmusnapshot_ack接口电平状态 */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_pmu_ack0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_sec_override0_t
  * @address     0x00c4
  * @brief       tbu_sec_override
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_sec_override_0 :  1; /* RW, reset: 0x0, TBU tie-off配置接口:sec_override接口，smmu_tbu寄存器安全属性配置寄存器；\n1：非安全\n0：安全。\n仅用于SMMU RAS/NOTE_CTRL寄存器安全属性配置，Not Used */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_sec_override0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_idle_flag0_t
  * @address     0x00c8
  * @brief       tbu_idle_flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu0 :  1; /* RO, reset: 0x1, 1:SMMU_TBU处于IDLE状态；\n0:SMMU_TBU处于工作状态 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_idle_flag0_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_bypass1_t
  * @address     0x00f0
  * @brief       tbu_bypass_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_bypass_1 :  1; /* RW, reset: 0x0, 硬件bypass smmu_tbu1 */
        unsigned int reserved_0           : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_bypass1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_push_bypass1_t
  * @address     0x00f4
  * @brief       tbu_push_bypass_1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_push_bypass_1 :  1; /* RW, reset: 0x0, 硬件bypass smmu_tbu1 qos-push功能 */
        unsigned int reserved_0                : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_push_bypass1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_tie_off1_t
  * @address     0x00f8
  * @brief       TBU tie-off cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_utlb_roundrobin_1 :  1; /* RW, reset: 0x0, TBU tie-off配置接口:utlb_roundrobin接口，含义见mmu600手册 */
        unsigned int sc_smmu_tbu_max_tok_trans_1   :  6; /* RW, reset: 0x3f, TBU tie-off配置接口:max_tok_trans接口，含义见mmu600手册 */
        unsigned int reserved_0                    : 25; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_tie_off1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_cg_set1_t
  * @address     0x00fc
  * @brief       cg_port cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qactive_cg_thresh_1 : 16; /* RW, reset: 0x0000, qactive_cg计数阈值，使能clock-gate q-channel硬件控制后，qactive_cg接口持续为0达到阈值时才触发低功耗。\n初始化配置为16'h100 */
        unsigned int sc_smmu_tbu_qreqn_cg_set_1      :  1; /* RW, reset: 0x0, qreqn_cg接口电平驱动值，只在不使能clock-gate q-channel硬件控制时生效 */
        unsigned int sc_smmu_tbu_qch_cg_ctrl_en_1    :  1; /* RW, reset: 0x0, clock-gate q-channel硬件控制使能，1：enable，0：disable；\n初始化配置为1 */
        unsigned int reserved_0                      : 14; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_cg_set1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_cg_st1_t
  * @address     0x0100
  * @brief       tbu cg port status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qch_cg_state_nxt_1 :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机next状态 */
        unsigned int sc_smmu_tbu_qch_cg_state_1     :  2; /* RO, reset: 0x0, clock-gate q-channel硬件控制状态机当前状态 */
        unsigned int sc_smmu_tbu_qctrl_clken_st_1   :  1; /* RO, reset: 0x0, clock-gate q-channel硬件控制逻辑clock gate cell的enable状态 */
        unsigned int sc_smmu_tbu_qactive_cg_st_1    :  1; /* RO, reset: 0x0, qactive_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qdeny_cg_st_1      :  1; /* RO, reset: 0x0, qdeny_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qacceptn_cg_st_1   :  1; /* RO, reset: 0x0, qacceptn_cg接口电平状态 */
        unsigned int sc_smmu_tbu_qreqn_cg_st_1      :  1; /* RO, reset: 0x0, qreqn_cg接口电平状态 */
        unsigned int reserved_0                     : 23; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_cg_st1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_qreqn_pd1_t
  * @address     0x0104
  * @brief       tbu qreqn_pd port level
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qreqn_pd_1 :  1; /* RW, reset: 0x0, qreqn_pd接口电平驱动值，\n初始化配置为1 */
        unsigned int reserved_0             : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_qreqn_pd1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_port_st1_t
  * @address     0x0108
  * @brief       tbu port_level_status
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_qactive_pd_1  :  1; /* RO, reset: 0x0, qactive_pd接口电平状态 */
        unsigned int sc_smmu_tbu_qdeny_pd_1    :  1; /* RO, reset: 0x0, qdeny_pd接口电平状态 */
        unsigned int sc_smmu_tbu_qacceptn_pd_1 :  1; /* RO, reset: 0x0, qacceptn_pd接口电平状态 */
        unsigned int reserved_0                : 29; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_port_st1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_pmu_req1_t
  * @address     0x010c
  * @brief       tbu pmusnapshot_req
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_pmusnapshot_req_1 :  1; /* RW, reset: 0x0, pmusnapshot_req接口电平驱动值 */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_pmu_req1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_pmu_ack1_t
  * @address     0x0110
  * @brief       tbu_pmusnapshot_ack
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_pmusnapshot_ack_1 :  1; /* RO, reset: 0x0, pmusnapshot_ack接口电平状态 */
        unsigned int reserved_0                    : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_pmu_ack1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_sec_override1_t
  * @address     0x0114
  * @brief       tbu_sec_override
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sc_smmu_tbu_sec_override_1 :  1; /* RW, reset: 0x0, TBU tie-off配置接口:sec_override接口，smmu_tbu寄存器安全属性配置寄存器；\n1：非安全\n0：安全\n仅用于SMMU RAS/NOTE_CTRL寄存器安全属性配置，Not used */
        unsigned int reserved_0                 : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_sec_override1_t;
/**
  * @union       dpu_mmu_top_smmu_tbu_idle_flag1_t
  * @address     0x0118
  * @brief       tbu_idle_flag
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_smmu_tbu1 :  1; /* RO, reset: 0x1, 1:SMMU_TBU1处于IDLE状态；\n0:SMMU_TBU1处于工作状态 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_mmu_top_smmu_tbu_idle_flag1_t;
/**
  * @union       dpu_mmu_top_axi_s0_ar_debug_t
  * @address     0x0150
  * @brief       axi_s0_ar_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int araddr_s0  : 30; /* RO, reset: 0x00000000, araddr_s0[41:12] before tlb map\nAXI0相关信号P1H0、P1H1、Part2、Part0、VEU需要；\nAXI1相关信号P1H0、P1H1、Part2需要；\nAXI2相关信号P1H0需要 */
        unsigned int arvalid_s0 :  1; /* RO, reset: 0x0, arvalid_s0 */
        unsigned int arready_s0 :  1; /* RO, reset: 0x0, arready_s0 */
    } reg;
} dpu_mmu_top_axi_s0_ar_debug_t;
/**
  * @union       dpu_mmu_top_axi_s1_ar_debug_t
  * @address     0x0154
  * @brief       axi_s1_ar_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int araddr_s1  : 30; /* RO, reset: 0x00000000, araddr_s1[41:12] before tlb map */
        unsigned int arvalid_s1 :  1; /* RO, reset: 0x0, arvalid_s1 */
        unsigned int arready_s1 :  1; /* RO, reset: 0x0, arready_s1 */
    } reg;
} dpu_mmu_top_axi_s1_ar_debug_t;
/**
  * @union       dpu_mmu_top_axi_s2_ar_debug_t
  * @address     0x0158
  * @brief       axi_s2_ar_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int araddr_s2  : 30; /* RO, reset: 0x00000000, araddr_s2[41:12] before tlb map */
        unsigned int arvalid_s2 :  1; /* RO, reset: 0x0, arvalid_s2 */
        unsigned int arready_s2 :  1; /* RO, reset: 0x0, arready_s2 */
    } reg;
} dpu_mmu_top_axi_s2_ar_debug_t;
/**
  * @union       dpu_mmu_top_axi_s0_aw_debug_t
  * @address     0x015c
  * @brief       axi_s0_aw_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int awaddr_s0  : 30; /* RO, reset: 0x00000000, awaddr_s0[41:12] before tlb map */
        unsigned int awvalid_s0 :  1; /* RO, reset: 0x0, awvalid_s0 */
        unsigned int awready_s0 :  1; /* RO, reset: 0x0, awready_s0 */
    } reg;
} dpu_mmu_top_axi_s0_aw_debug_t;
/**
  * @union       dpu_mmu_top_axi_s1_aw_debug_t
  * @address     0x0160
  * @brief       axi_s1_aw_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int awaddr_s1  : 30; /* RO, reset: 0x00000000, awaddr_s1[41:12] before tlb map */
        unsigned int awvalid_s1 :  1; /* RO, reset: 0x0, awvalid_s1 */
        unsigned int awready_s1 :  1; /* RO, reset: 0x0, awready_s1 */
    } reg;
} dpu_mmu_top_axi_s1_aw_debug_t;
/**
  * @union       dpu_mmu_top_axi_s2_aw_debug_t
  * @address     0x0164
  * @brief       axi_s2_aw_debug signals
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int awaddr_s2  : 30; /* RO, reset: 0x00000000, awaddr_s2[41:12] before tlb map */
        unsigned int awvalid_s2 :  1; /* RO, reset: 0x0, awvalid_s2 */
        unsigned int awready_s2 :  1; /* RO, reset: 0x0, awready_s2 */
    } reg;
} dpu_mmu_top_axi_s2_aw_debug_t;
/**
  * @union       dpu_mmu_top_tlb_miss_reg_t
  * @address     0x0168
  * @brief       tlb miss counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_miss_num : 32; /* RO, reset: 0x00000000, 某个tbu中，tlb_miss次数的计数值。每产生一次tlb miss，计数值加1.\n当When (tlb_miss_num_clr && tlb_miss_sel) || tbu_start),即软件配置或者一帧运行完毕后计数值清零 */
    } reg;
} dpu_mmu_top_tlb_miss_reg_t;
/**
  * @union       dpu_mmu_top_cmd_num_reg_t
  * @address     0x016c
  * @brief       tlb cmd counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_cmd_num : 32; /* RO, reset: 0x00000000, the cmd num of selected tbu.When tbu start,the num is valid */
    } reg;
} dpu_mmu_top_cmd_num_reg_t;
/**
  * @union       dpu_mmu_top_wait_cycle_reg_t
  * @address     0x0170
  * @brief       tlb wait counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_wait_cycle : 32; /* RO, reset: 0x00000000, when tlb miss，tlb_wiat_cycle开始计数；When tbu start，tlb_wait_cycle计数值清零，并且写入寄存器中 */
    } reg;
} dpu_mmu_top_wait_cycle_reg_t;
/**
  * @union       dpu_mmu_top_debug_cfg_reg_t
  * @address     0x0174
  * @brief       mmu_debug_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_wait_cycle_sel :  7; /* RW, reset: 0x00, the accumulative waiting cycle caused by tlb miss,cleared in each clr\ntlb wait cycle info of selected tbu */
        unsigned int reserved_0         :  1; /* NA, Reserved */
        unsigned int tlb_cmd_num_sel    :  7; /* RW, reset: 0x00, read tlb cmd num info of selected tbu */
        unsigned int reserved_1         :  1; /* NA, Reserved */
        unsigned int tlb_miss_num_sel   :  7; /* RW, reset: 0x00, read or clr tlb miss num info of selected tbu */
        unsigned int tlb_miss_num_clr   :  1; /* RW, reset: 0x0, 1:clr tlb miss number;\n0:tlb miss num start counting */
        unsigned int reserved_2         :  8; /* NA, reserved */
    } reg;
} dpu_mmu_top_debug_cfg_reg_t;
/**
  * @union       dpu_mmu_top_wait_cycle_total_t
  * @address     0x0178
  * @brief       total wait cycle counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_wait_cycle_total : 32; /* RO, reset: 0x00000000, tlb wait cycle of all read channel */
    } reg;
} dpu_mmu_top_wait_cycle_total_t;
/**
  * @union       dpu_mmu_top_cmd_num_total_t
  * @address     0x017c
  * @brief       total cmd num counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_cmd_num_total : 32; /* RO, reset: 0x00000000, tlb cmd num of all read channel */
    } reg;
} dpu_mmu_top_cmd_num_total_t;
/**
  * @union       dpu_mmu_top_miss_num_total_t
  * @address     0x0180
  * @brief       total miss num counter
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_miss_num_total : 32; /* RO, reset: 0x00000000, tlb miss num of all read channel */
    } reg;
} dpu_mmu_top_miss_num_total_t;
/**
  * @union       dpu_mmu_top_stash_dbg_reg_t
  * @address     0x0184
  * @brief       stash ctrl debug signal
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_dmac0_bresp                 :  2; /* RO, reset: 0x0, stash传输返回的bresp，如果为非0，则表示SMMU相关配置有误 */
        unsigned int stash_dmac1_bresp                 :  2; /* RO, reset: 0x0, stash传输返回的bresp，如果为非0，则表示SMMU相关配置有误 */
        unsigned int stash_dmac2_bresp                 :  2; /* RO, reset: 0x0, stash传输返回的bresp，如果为非0，则表示SMMU相关配置有误 */
        unsigned int axi0_rready_m                     :  1; /* RO, reset: 0x1, axi rready在极端场景下会拉低反压总线，\n当tlb_cache_full || head_buf_full || pld_buf_full时会拉低 */
        unsigned int axi1_rready_m                     :  1; /* RO, reset: 0x1, axi rready在极端场景下会拉低反压总线，\n当tlb_cache_full || head_buf_full || pld_buf_full时会拉低 */
        unsigned int axi2_rready_m                     :  1; /* RO, reset: 0x1, axi rready在极端场景下会拉低反压总线，\n当tlb_cache_full || head_buf_full || pld_buf_full时会拉低 */
        unsigned int stash_dmac0_head_buf_monitor_full :  1; /* RO, reset: 0x0, 在总线latency较大，多图层fbc模式下，运行起始阶段会触发，从而反压预取请求 */
        unsigned int stash_dmac1_head_buf_monitor_full :  1; /* RO, reset: 0x0, 在总线latency较大，多图层fbc模式下，运行起始阶段会触发，从而反压预取请求 */
        unsigned int stash_dmac2_head_buf_monitor_full :  1; /* RO, reset: 0x0, 在总线latency较大，多图层fbc模式下，运行起始阶段会触发，从而反压预取请求 */
        unsigned int stash_dmac0_pld_buf_monitor_full  :  1; /* RO, reset: 0x0, 在stash请求返回resp latency较大的情况下，会触发 */
        unsigned int stash_dmac1_pld_buf_monitor_full  :  1; /* RO, reset: 0x0, 在stash请求返回resp latency较大的情况下，会触发 */
        unsigned int stash_dmac2_pld_buf_monitor_full  :  1; /* RO, reset: 0x0, 在stash请求返回resp latency较大的情况下，会触发 */
        unsigned int stash_dmac0_tlb_cache_full        :  1; /* RO, reset: 0x0, tlb缓存buffer为满，在极端场景下可能触发 */
        unsigned int stash_dmac1_tlb_cache_full        :  1; /* RO, reset: 0x0, tlb缓存buffer为满，在极端场景下可能触发 */
        unsigned int stash_dmac2_tlb_cache_full        :  1; /* RO, reset: 0x0, tlb缓存buffer为满，在极端场景下可能触发 */
        unsigned int stash_dmac0_head_buf_full         :  1; /* RO, reset: 0x0, stash_head_buf为满，在总线latency较大，多图层fbc模式下，运行起始阶段会触发 */
        unsigned int stash_dmac1_head_buf_full         :  1; /* RO, reset: 0x0, stash_head_buf为满，在总线latency较大，多图层fbc模式下，运行起始阶段会触发 */
        unsigned int stash_dmac2_head_buf_full         :  1; /* RO, reset: 0x0, stash_head_buf为满，在总线latency较大，多图层fbc模式下，运行起始阶段会触发 */
        unsigned int stash_dmac0_pld_buf_full          :  1; /* RO, reset: 0x0, 不会被触发 */
        unsigned int stash_dmac1_pld_buf_full          :  1; /* RO, reset: 0x0, 不会被触发 */
        unsigned int stash_dmac2_pld_buf_full          :  1; /* RO, reset: 0x0, 不会被触发 */
        unsigned int stash_dmac0_timeout               :  1; /* RO, reset: 0x0, stash传输返回的bresp超时了 */
        unsigned int stash_dmac1_timeout               :  1; /* RO, reset: 0x0, stash传输返回的bresp超时了 */
        unsigned int stash_dmac2_timeout               :  1; /* RO, reset: 0x0, stash传输返回的bresp超时了 */
        unsigned int axi0_monitor_empty                :  1; /* RO, reset: 0x1, 每一帧更新一次，为1表示pld_monitor_count和head_monitor_counter已清空 */
        unsigned int axi1_monitor_empty                :  1; /* RO, reset: 0x1, 每一帧更新一次，为1表示pld_monitor_count和head_monitor_counter已清空 */
        unsigned int axi2_monitor_empty                :  1; /* RO, reset: 0x1, 每一帧更新一次，为1表示pld_monitor_count和head_monitor_counter已清空 */
        unsigned int reserved_0                        :  2; /* NA, reserved */
    } reg;
} dpu_mmu_top_stash_dbg_reg_t;


#endif /* __DPU_MMU_TOP_REGIF_H__ */
