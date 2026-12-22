/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for bell_cu_dsmem_cfg
 *
 */

#ifndef __BELL_CU_DSMEM_CFG_REGIF_H__
#define __BELL_CU_DSMEM_CFG_REGIF_H__

#define BEL15_HEAD                 0x0000
#define BEL15_DSM_CG_DISABLE       0x0004
#define BEL15_DSM_CG_DISABLE_ALL_CG_DISABLE_SHIFT      0
#define BEL15_DSM_CG_DISABLE_ALL_CG_DISABLE_MASK       0x00000001
#define BEL15_DSM_CG_DISABLE_ACT_RD_CG_DISABLE_SHIFT   1
#define BEL15_DSM_CG_DISABLE_ACT_RD_CG_DISABLE_MASK    0x00000002
#define BEL15_DSM_CG_DISABLE_WGT_RD_CG_DISABLE_SHIFT   2
#define BEL15_DSM_CG_DISABLE_WGT_RD_CG_DISABLE_MASK    0x00000004
#define BEL15_DSM_CG_DISABLE_ACT_WR_CG_DISABLE_SHIFT   3
#define BEL15_DSM_CG_DISABLE_ACT_WR_CG_DISABLE_MASK    0x00000008
#define BEL15_DSM_CG_DISABLE_VEC0_CG_DISABLE_SHIFT     4
#define BEL15_DSM_CG_DISABLE_VEC0_CG_DISABLE_MASK      0x00000010
#define BEL15_DSM_CG_DISABLE_VEC1_CG_DISABLE_SHIFT     5
#define BEL15_DSM_CG_DISABLE_VEC1_CG_DISABLE_MASK      0x00000020
#define BEL15_DSM_CG_DISABLE_VEC2_CG_DISABLE_SHIFT     6
#define BEL15_DSM_CG_DISABLE_VEC2_CG_DISABLE_MASK      0x00000040
#define BEL15_DSM_CG_DISABLE_VEC3_CG_DISABLE_SHIFT     7
#define BEL15_DSM_CG_DISABLE_VEC3_CG_DISABLE_MASK      0x00000080
#define BEL15_DSM_CG_DISABLE_ARB_CG_DISABLE_SHIFT      8
#define BEL15_DSM_CG_DISABLE_ARB_CG_DISABLE_MASK       0x00000100
#define BEL15_DSM_CG_DISABLE_ATOM_CG_DISABLE_SHIFT     9
#define BEL15_DSM_CG_DISABLE_ATOM_CG_DISABLE_MASK      0x00000200
#define BEL15_DSM_CG_DISABLE_MBAR_CG_DISABLE_SHIFT     10
#define BEL15_DSM_CG_DISABLE_MBAR_CG_DISABLE_MASK      0x00000400
#define BEL15_DSM_CG_DISABLE_DSMEM_MEM_CG_DISABLE_SHIFT 11
#define BEL15_DSM_CG_DISABLE_DSMEM_MEM_CG_DISABLE_MASK  0x00000800
#define BEL15_DSMEM_SRAM_MODE      0x0008
#define BEL15_DSMEM_SRAM_MODE_DSMEM_SIZE_TYPE_SHIFT    0
#define BEL15_DSMEM_SRAM_MODE_DSMEM_SIZE_TYPE_MASK     0x00000003
#define BEL15_DSM_ARB_L1           0x000c
#define BEL15_DSM_ARB_L1_ACT_RD_WGT_SHIFT              0
#define BEL15_DSM_ARB_L1_ACT_RD_WGT_MASK               0x0000000f
#define BEL15_DSM_ARB_L1_EWS_RD_WGT_SHIFT              4
#define BEL15_DSM_ARB_L1_EWS_RD_WGT_MASK               0x000000f0
#define BEL15_DSM_ARB_L1_TMA_RD_WGT_SHIFT              8
#define BEL15_DSM_ARB_L1_TMA_RD_WGT_MASK               0x00000f00
#define BEL15_DSM_ARB_L1_WGT_RD_WGT_SHIFT              12
#define BEL15_DSM_ARB_L1_WGT_RD_WGT_MASK               0x0000f000
#define BEL15_DSM_ARB_L1_PARA_RD_WGT_SHIFT             16
#define BEL15_DSM_ARB_L1_PARA_RD_WGT_MASK              0x000f0000
#define BEL15_DSM_ARB_CLI          0x0010
#define BEL15_DSM_ARB_CLI_ARB_CLI_WGT_SHIFT            0
#define BEL15_DSM_ARB_CLI_ARB_CLI_WGT_MASK             0x000000ff
#define BEL15_TAIL                 0x0014

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel15_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int all_cg_disable       :  1;
        unsigned int act_rd_cg_disable    :  1;
        unsigned int wgt_rd_cg_disable    :  1;
        unsigned int act_wr_cg_disable    :  1;
        unsigned int vec0_cg_disable      :  1;
        unsigned int vec1_cg_disable      :  1;
        unsigned int vec2_cg_disable      :  1;
        unsigned int vec3_cg_disable      :  1;
        unsigned int arb_cg_disable       :  1;
        unsigned int atom_cg_disable      :  1;
        unsigned int mbar_cg_disable      :  1;
        unsigned int dsmem_mem_cg_disable :  1;
        unsigned int reserved_0           : 20;
    } reg;
} bel15_dsm_cg_disable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsmem_size_type :  2;
        unsigned int reserved_0      : 30;
    } reg;
} bel15_dsmem_sram_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int act_rd_wgt  :  4;
        unsigned int ews_rd_wgt  :  4;
        unsigned int tma_rd_wgt  :  4;
        unsigned int wgt_rd_wgt  :  4;
        unsigned int para_rd_wgt :  4;
        unsigned int reserved_0  : 12;
    } reg;
} bel15_dsm_arb_l1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int arb_cli_wgt :  8;
        unsigned int reserved_0  : 24;
    } reg;
} bel15_dsm_arb_cli_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel15_tail_t;

#endif
