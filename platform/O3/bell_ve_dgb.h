/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_ve_dgb
 *
 */

#ifndef __BELL_VE_DGB_REGIF_H__
#define __BELL_VE_DGB_REGIF_H__

#define BEL14_HEAD            0x0000
#define BEL14_VLSC_DB3        0x001c
#define BEL14_VLSC_DB3_EXCP_ADDR_OOB0_SHIFT           0
#define BEL14_VLSC_DB3_EXCP_ADDR_OOB0_MASK            0x00000001
#define BEL14_VLSC_DB3_EXCP_ADDR_UNALIGN0_SHIFT       1
#define BEL14_VLSC_DB3_EXCP_ADDR_UNALIGN0_MASK        0x00000002
#define BEL14_VLSC_DB4        0x0020
#define BEL14_VLSC_DB4_EXCP_ADDR_OOB1_SHIFT           0
#define BEL14_VLSC_DB4_EXCP_ADDR_OOB1_MASK            0x00000001
#define BEL14_VLSC_DB4_EXCP_ADDR_UNALIGN1_SHIFT       1
#define BEL14_VLSC_DB4_EXCP_ADDR_UNALIGN1_MASK        0x00000002
#define BEL14_VE_DB0          0x0080
#define BEL14_VE_DB0_INST_WR_PTR_SET0_SHIFT           0
#define BEL14_VE_DB0_INST_WR_PTR_SET0_MASK            0x00000007
#define BEL14_VE_DB0_OPERAND_FETCH_PTR_SET0_SHIFT     3
#define BEL14_VE_DB0_OPERAND_FETCH_PTR_SET0_MASK      0x00000038
#define BEL14_VE_DB0_OP_ASSIGN_PTR_SET0_SHIFT         6
#define BEL14_VE_DB0_OP_ASSIGN_PTR_SET0_MASK          0x000001c0
#define BEL14_VE_DB0_SFU_CREDIT_SET0_SHIFT            9
#define BEL14_VE_DB0_SFU_CREDIT_SET0_MASK             0x00000600
#define BEL14_VE_DB0_VLSC_RD_AVL_SET0_SHIFT           11
#define BEL14_VE_DB0_VLSC_RD_AVL_SET0_MASK            0x00000800
#define BEL14_VE_DB0_VE_RSV0_SHIFT                    12
#define BEL14_VE_DB0_VE_RSV0_MASK                     0xfffff000
#define BEL14_VE_DB1          0x0084
#define BEL14_VE_DB1_INST_WR_PTR_SET1_SHIFT           0
#define BEL14_VE_DB1_INST_WR_PTR_SET1_MASK            0x00000007
#define BEL14_VE_DB1_OPERAND_FETCH_PTR_SET1_SHIFT     3
#define BEL14_VE_DB1_OPERAND_FETCH_PTR_SET1_MASK      0x00000038
#define BEL14_VE_DB1_OP_ASSIGN_PTR_SET1_SHIFT         6
#define BEL14_VE_DB1_OP_ASSIGN_PTR_SET1_MASK          0x000001c0
#define BEL14_VE_DB1_SFU_CREDIT_SET1_SHIFT            9
#define BEL14_VE_DB1_SFU_CREDIT_SET1_MASK             0x00000600
#define BEL14_VE_DB1_VLSC_RD_AVL_SET1_SHIFT           11
#define BEL14_VE_DB1_VLSC_RD_AVL_SET1_MASK            0x00000800
#define BEL14_VE_DB1_VE_RSV1_SHIFT                    12
#define BEL14_VE_DB1_VE_RSV1_MASK                     0xfffff000
#define BEL14_VE_DB2          0x0088
#define BEL14_VE_DB2_INST_WR_PTR_SET2_SHIFT           0
#define BEL14_VE_DB2_INST_WR_PTR_SET2_MASK            0x00000007
#define BEL14_VE_DB2_OPERAND_FETCH_PTR_SET2_SHIFT     3
#define BEL14_VE_DB2_OPERAND_FETCH_PTR_SET2_MASK      0x00000038
#define BEL14_VE_DB2_OP_ASSIGN_PTR_SET2_SHIFT         6
#define BEL14_VE_DB2_OP_ASSIGN_PTR_SET2_MASK          0x000001c0
#define BEL14_VE_DB2_SFU_CREDIT_SET2_SHIFT            9
#define BEL14_VE_DB2_SFU_CREDIT_SET2_MASK             0x00000600
#define BEL14_VE_DB2_VLSC_RD_AVL_SET2_SHIFT           11
#define BEL14_VE_DB2_VLSC_RD_AVL_SET2_MASK            0x00000800
#define BEL14_VE_DB2_VE_RSV2_SHIFT                    12
#define BEL14_VE_DB2_VE_RSV2_MASK                     0xfffff000
#define BEL14_VE_DB3          0x008c
#define BEL14_VE_DB3_INST_WR_PTR_SET3_SHIFT           0
#define BEL14_VE_DB3_INST_WR_PTR_SET3_MASK            0x00000007
#define BEL14_VE_DB3_OPERAND_FETCH_PTR_SET3_SHIFT     3
#define BEL14_VE_DB3_OPERAND_FETCH_PTR_SET3_MASK      0x00000038
#define BEL14_VE_DB3_OP_ASSIGN_PTR_SET3_SHIFT         6
#define BEL14_VE_DB3_OP_ASSIGN_PTR_SET3_MASK          0x000001c0
#define BEL14_VE_DB3_SFU_CREDIT_SET3_SHIFT            9
#define BEL14_VE_DB3_SFU_CREDIT_SET3_MASK             0x00000600
#define BEL14_VE_DB3_VLSC_RD_AVL_SET3_SHIFT           11
#define BEL14_VE_DB3_VLSC_RD_AVL_SET3_MASK            0x00000800
#define BEL14_VE_DB3_VE_RSV3_SHIFT                    12
#define BEL14_VE_DB3_VE_RSV3_MASK                     0xfffff000
#define BEL14_TAIL            0x0ffc

#define VLSC_DB0_BASE_0  0x4
#define VLSC_DB0_BASE_1  0x10

#define BEL14_VLSC_DB0(base)       base + 0x00
#define BEL14_VLSC_DB0_DEC_IDLE_SHIFT             0
#define BEL14_VLSC_DB0_DEC_IDLE_MASK              0x00000001
#define BEL14_VLSC_DB0_AGU_IDLE_SHIFT             1
#define BEL14_VLSC_DB0_AGU_IDLE_MASK              0x00000002
#define BEL14_VLSC_DB0_PACK_IDLE_SHIFT            2
#define BEL14_VLSC_DB0_PACK_IDLE_MASK             0x00000004
#define BEL14_VLSC_DB0_WR_BUF_IDLE_SHIFT          3
#define BEL14_VLSC_DB0_WR_BUF_IDLE_MASK           0x00000008
#define BEL14_VLSC_DB0_DSM_REORDER_IDLE_SHIFT     4
#define BEL14_VLSC_DB0_DSM_REORDER_IDLE_MASK      0x00000010
#define BEL14_VLSC_DB0_VMEM_REORDER_IDLE_SHIFT    5
#define BEL14_VLSC_DB0_VMEM_REORDER_IDLE_MASK     0x00000020
#define BEL14_VLSC_DB0_MBAR_REORDER_IDLE_SHIFT    6
#define BEL14_VLSC_DB0_MBAR_REORDER_IDLE_MASK     0x00000040
#define BEL14_VLSC_DB0_VLSC_RSV0_SHIFT            7
#define BEL14_VLSC_DB0_VLSC_RSV0_MASK             0xffffff80
#define BEL14_VLSC_DB1(base)       base + 0x04
#define BEL14_VLSC_DB1_PACK_FSM_IDLE_SHIFT        0
#define BEL14_VLSC_DB1_PACK_FSM_IDLE_MASK         0x00000001
#define BEL14_VLSC_DB1_PACK_FIFO_FULL_SHIFT       1
#define BEL14_VLSC_DB1_PACK_FIFO_FULL_MASK        0x00000002
#define BEL14_VLSC_DB1_PACK_FIFO_EMPTY_SHIFT      2
#define BEL14_VLSC_DB1_PACK_FIFO_EMPTY_MASK       0x00000004
#define BEL14_VLSC_DB1_WR_BUF_FULL_SHIFT          3
#define BEL14_VLSC_DB1_WR_BUF_FULL_MASK           0x00000008
#define BEL14_VLSC_DB1_WR_BUF_EMPTY_SHIFT         4
#define BEL14_VLSC_DB1_WR_BUF_EMPTY_MASK          0x00000010
#define BEL14_VLSC_DB1_VMEM_EXCP_BUF_FULL_SHIFT   5
#define BEL14_VLSC_DB1_VMEM_EXCP_BUF_FULL_MASK    0x00000020
#define BEL14_VLSC_DB1_VMEM_EXCP_BUF_EMPTY_SHIFT  6
#define BEL14_VLSC_DB1_VMEM_EXCP_BUF_EMPTY_MASK   0x00000040
#define BEL14_VLSC_DB1_MBAR_RSP_BUF_FULL_SHIFT    7
#define BEL14_VLSC_DB1_MBAR_RSP_BUF_FULL_MASK     0x00000080
#define BEL14_VLSC_DB1_MBAR_RSP_BUF_EMPTY_SHIFT   8
#define BEL14_VLSC_DB1_MBAR_RSP_BUF_EMPTY_MASK    0x00000100
#define BEL14_VLSC_DB1_DSM_REORDER_BUF_FULL_SHIFT 9
#define BEL14_VLSC_DB1_DSM_REORDER_BUF_FULL_MASK  0x00000200
#define BEL14_VLSC_DB1_DSM_REORDER_BUF_EMPTY_SHIFT 10
#define BEL14_VLSC_DB1_DSM_REORDER_BUF_EMPTY_MASK  0x00000400
#define BEL14_VLSC_DB1_DSM_REORDER_LD_EMPTY_SHIFT 11
#define BEL14_VLSC_DB1_DSM_REORDER_LD_EMPTY_MASK  0x00000800
#define BEL14_VLSC_DB1_DSM_REORDER_ST_EMPTY_SHIFT 12
#define BEL14_VLSC_DB1_DSM_REORDER_ST_EMPTY_MASK  0x00001000
#define BEL14_VLSC_DB1_VLS_VRF_STALL_ALU_SHIFT    13
#define BEL14_VLSC_DB1_VLS_VRF_STALL_ALU_MASK     0x00002000
#define BEL14_VLSC_DB1_VLSC_RSV1_SHIFT            14
#define BEL14_VLSC_DB1_VLSC_RSV1_MASK             0xffffc000
#define BEL14_VLSC_DB2(base)       base + 0x08
#define BEL14_VLSC_DB2_VMEM_REORDER_STS_SHIFT     0
#define BEL14_VLSC_DB2_VMEM_REORDER_STS_MASK      0x0000ffff
#define BEL14_VLSC_DB2_MBAR_REORDER_STS_SHIFT     16
#define BEL14_VLSC_DB2_MBAR_REORDER_STS_MASK      0xffff0000

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel14_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int excp_addr_oob0     :  1;
        unsigned int excp_addr_unalign0 :  1;
        unsigned int reserved_0         : 30;
    } reg;
} bel14_vlsc_db3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int excp_addr_oob1     :  1;
        unsigned int excp_addr_unalign1 :  1;
        unsigned int reserved_0         : 30;
    } reg;
} bel14_vlsc_db4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst_wr_ptr_set0       :  3;
        unsigned int operand_fetch_ptr_set0 :  3;
        unsigned int op_assign_ptr_set0     :  3;
        unsigned int sfu_credit_set0        :  2;
        unsigned int vlsc_rd_avl_set0       :  1;
        unsigned int ve_rsv0                : 20;
    } reg;
} bel14_ve_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst_wr_ptr_set1       :  3;
        unsigned int operand_fetch_ptr_set1 :  3;
        unsigned int op_assign_ptr_set1     :  3;
        unsigned int sfu_credit_set1        :  2;
        unsigned int vlsc_rd_avl_set1       :  1;
        unsigned int ve_rsv1                : 20;
    } reg;
} bel14_ve_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst_wr_ptr_set2       :  3;
        unsigned int operand_fetch_ptr_set2 :  3;
        unsigned int op_assign_ptr_set2     :  3;
        unsigned int sfu_credit_set2        :  2;
        unsigned int vlsc_rd_avl_set2       :  1;
        unsigned int ve_rsv2                : 20;
    } reg;
} bel14_ve_db2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst_wr_ptr_set3       :  3;
        unsigned int operand_fetch_ptr_set3 :  3;
        unsigned int op_assign_ptr_set3     :  3;
        unsigned int sfu_credit_set3        :  2;
        unsigned int vlsc_rd_avl_set3       :  1;
        unsigned int ve_rsv3                : 20;
    } reg;
} bel14_ve_db3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel14_tail_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dec_idle          :  1;
        unsigned int agu_idle          :  1;
        unsigned int pack_idle         :  1;
        unsigned int wr_buf_idle       :  1;
        unsigned int dsm_reorder_idle  :  1;
        unsigned int vmem_reorder_idle :  1;
        unsigned int mbar_reorder_idle :  1;
        unsigned int vlsc_rsv0         : 25;
    } reg;
} bel14_vlsc_db0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pack_fsm_idle         :  1;
        unsigned int pack_fifo_full        :  1;
        unsigned int pack_fifo_empty       :  1;
        unsigned int wr_buf_full           :  1;
        unsigned int wr_buf_empty          :  1;
        unsigned int vmem_excp_buf_full    :  1;
        unsigned int vmem_excp_buf_empty   :  1;
        unsigned int mbar_rsp_buf_full     :  1;
        unsigned int mbar_rsp_buf_empty    :  1;
        unsigned int dsm_reorder_buf_full  :  1;
        unsigned int dsm_reorder_buf_empty :  1;
        unsigned int dsm_reorder_ld_empty  :  1;
        unsigned int dsm_reorder_st_empty  :  1;
        unsigned int vls_vrf_stall_alu     :  1;
        unsigned int vlsc_rsv1             : 18;
    } reg;
} bel14_vlsc_db1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vmem_reorder_sts : 16;
        unsigned int mbar_reorder_sts : 16;
    } reg;
} bel14_vlsc_db2_t;

#endif
