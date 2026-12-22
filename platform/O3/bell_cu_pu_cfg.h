/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for bell_cu_pu_cfg
 *
 */

#ifndef __BELL_CU_PU_CFG_REGIF_H__
#define __BELL_CU_PU_CFG_REGIF_H__

#define BEL11_HEAD            0x0000
#define BEL11_WS_CFG_0        0x0004
#define BEL11_WS_CFG_0_CFG_WARP_HANG_TIMEOUT_SHIFT        0
#define BEL11_WS_CFG_0_CFG_WARP_HANG_TIMEOUT_MASK         0x0000ffff
#define BEL11_WS_CFG_0_WS_CFG_0_RSV_SHIFT                 16
#define BEL11_WS_CFG_0_WS_CFG_0_RSV_MASK                  0xffff0000
#define BEL11_WS_CFG_1        0x0008
#define BEL11_WS_CFG_1_CFG_SLOT_OCCP_TIMEOUT_SHIFT        0
#define BEL11_WS_CFG_1_CFG_SLOT_OCCP_TIMEOUT_MASK         0x0000ffff
#define BEL11_WS_CFG_1_CFG_WARP_INIT_TIMEOUT_SHIFT        16
#define BEL11_WS_CFG_1_CFG_WARP_INIT_TIMEOUT_MASK         0xffff0000
#define BEL11_WS_CFG_2        0x000c
#define BEL11_WS_CFG_2_CFG_AUTO_PFETCH_EN_SHIFT           0
#define BEL11_WS_CFG_2_CFG_AUTO_PFETCH_EN_MASK            0x00000001
#define BEL11_WS_CFG_2_CFG_AUTO_PFETCH_NUM_SHIFT          1
#define BEL11_WS_CFG_2_CFG_AUTO_PFETCH_NUM_MASK           0x0000000e
#define BEL11_WS_CFG_2_WS_CFG_2_RSV_SHIFT                 4
#define BEL11_WS_CFG_2_WS_CFG_2_RSV_MASK                  0xfffffff0
#define BEL11_WS_CFG_3        0x0010
#define BEL11_WS_CFG_3_CFG_WS_ICG_DISABLE_SHIFT           0
#define BEL11_WS_CFG_3_CFG_WS_ICG_DISABLE_MASK            0x00000001
#define BEL11_WS_CFG_3_CFG_L0_ICG_DISABLE_SHIFT           1
#define BEL11_WS_CFG_3_CFG_L0_ICG_DISABLE_MASK            0x00000002
#define BEL11_WS_CFG_3_CFG_SLOT_ALLOC_ARB_SHIFT           2
#define BEL11_WS_CFG_3_CFG_SLOT_ALLOC_ARB_MASK            0x00000004
#define BEL11_WS_CFG_3_WS_CFG_3_RSV_SHIFT                 3
#define BEL11_WS_CFG_3_WS_CFG_3_RSV_MASK                  0xfffffff8
#define BEL11_SE_CFG_0        0x0014
#define BEL11_SE_CFG_0_CFG_SE_SALU_ICG_DISABLE_SHIFT      0
#define BEL11_SE_CFG_0_CFG_SE_SALU_ICG_DISABLE_MASK       0x00000001
#define BEL11_SE_CFG_0_CFG_SE_SLSU_ICG_DISABLE_SHIFT      1
#define BEL11_SE_CFG_0_CFG_SE_SLSU_ICG_DISABLE_MASK       0x00000002
#define BEL11_SE_CFG_0_CFG_SALU_STALL_DIS_SHIFT           2
#define BEL11_SE_CFG_0_CFG_SALU_STALL_DIS_MASK            0x00000004
#define BEL11_SE_CFG_0_CFG_SALU_STALL_NUM_SHIFT           3
#define BEL11_SE_CFG_0_CFG_SALU_STALL_NUM_MASK            0x00000018
#define BEL11_SE_CFG_0_CFG_SALU_STALL_TIMEOUT_DIS_SHIFT   5
#define BEL11_SE_CFG_0_CFG_SALU_STALL_TIMEOUT_DIS_MASK    0x00000020
#define BEL11_SE_CFG_0_SE_CFG_0_RSV_SHIFT                 6
#define BEL11_SE_CFG_0_SE_CFG_0_RSV_MASK                  0xffffffc0
#define BEL11_VE_CFG_0        0x0018
#define BEL11_VE_CFG_0_VRF_STALL_VLS_TH_SHIFT             0
#define BEL11_VE_CFG_0_VRF_STALL_VLS_TH_MASK              0x000000ff
#define BEL11_VE_CFG_0_VRF_STALL_VLS_ISS_EN_SHIFT         8
#define BEL11_VE_CFG_0_VRF_STALL_VLS_ISS_EN_MASK          0x00000100
#define BEL11_VE_CFG_0_VLS_STALL_VALU_OPA_EN_SHIFT        9
#define BEL11_VE_CFG_0_VLS_STALL_VALU_OPA_EN_MASK         0x00000200
#define BEL11_VE_CFG_0_SFU_CG_DISABLE_SHIFT               10
#define BEL11_VE_CFG_0_SFU_CG_DISABLE_MASK                0x00000400
#define BEL11_VE_CFG_0_FMA_CG_DISABLE_SHIFT               11
#define BEL11_VE_CFG_0_FMA_CG_DISABLE_MASK                0x00000800
#define BEL11_VE_CFG_0_CLA_CG_DISABLE_SHIFT               12
#define BEL11_VE_CFG_0_CLA_CG_DISABLE_MASK                0x00001000
#define BEL11_VE_CFG_0_VRF_CG_DISABLE_SHIFT               13
#define BEL11_VE_CFG_0_VRF_CG_DISABLE_MASK                0x00002000
#define BEL11_VE_CFG_0_VLSW_STALL_BY_VALU_TIMEOUT_EN_SHIFT 14
#define BEL11_VE_CFG_0_VLSW_STALL_BY_VALU_TIMEOUT_EN_MASK  0x00004000
#define BEL11_VE_CFG_0_VLSW_STALL_BY_VALU_TIMEOUT_TH_SHIFT 15
#define BEL11_VE_CFG_0_VLSW_STALL_BY_VALU_TIMEOUT_TH_MASK  0x007f8000
#define BEL11_VE_CFG_0_VE_CFG_0_RSV_SHIFT                 23
#define BEL11_VE_CFG_0_VE_CFG_0_RSV_MASK                  0xff800000
#define BEL11_VLSC_CFG_0      0x001c
#define BEL11_VLSC_CFG_0_VLSC_TX_CG_DISABLE_SHIFT         0
#define BEL11_VLSC_CFG_0_VLSC_TX_CG_DISABLE_MASK          0x00000001
#define BEL11_VLSC_CFG_0_VLSC_RX_CG_DISABLE_SHIFT         1
#define BEL11_VLSC_CFG_0_VLSC_RX_CG_DISABLE_MASK          0x00000002
#define BEL11_VLSC_CFG_0_VLSC_RSV_SHIFT                   2
#define BEL11_VLSC_CFG_0_VLSC_RSV_MASK                    0xfffffffc
#define BEL11_TAIL            0x0020

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel11_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_warp_hang_timeout : 16;
        unsigned int ws_cfg_0_rsv          : 16;
    } reg;
} bel11_ws_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_slot_occp_timeout : 16;
        unsigned int cfg_warp_init_timeout : 16;
    } reg;
} bel11_ws_cfg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_auto_pfetch_en  :  1;
        unsigned int cfg_auto_pfetch_num :  3;
        unsigned int ws_cfg_2_rsv        : 28;
    } reg;
} bel11_ws_cfg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_ws_icg_disable :  1;
        unsigned int cfg_l0_icg_disable :  1;
        unsigned int cfg_slot_alloc_arb :  1;
        unsigned int ws_cfg_3_rsv       : 29;
    } reg;
} bel11_ws_cfg_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_se_salu_icg_disable    :  1;
        unsigned int cfg_se_slsu_icg_disable    :  1;
        unsigned int cfg_salu_stall_dis         :  1;
        unsigned int cfg_salu_stall_num         :  2;
        unsigned int cfg_salu_stall_timeout_dis :  1;
        unsigned int se_cfg_0_rsv               : 26;
    } reg;
} bel11_se_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vrf_stall_vls_th              :  8;
        unsigned int vrf_stall_vls_iss_en          :  1;
        unsigned int vls_stall_valu_opa_en         :  1;
        unsigned int sfu_cg_disable                :  1;
        unsigned int fma_cg_disable                :  1;
        unsigned int cla_cg_disable                :  1;
        unsigned int vrf_cg_disable                :  1;
        unsigned int vlsw_stall_by_valu_timeout_en :  1;
        unsigned int vlsw_stall_by_valu_timeout_th :  8;
        unsigned int ve_cfg_0_rsv                  :  9;
    } reg;
} bel11_ve_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vlsc_tx_cg_disable :  1;
        unsigned int vlsc_rx_cg_disable :  1;
        unsigned int vlsc_rsv           : 30;
    } reg;
} bel11_vlsc_cfg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bel11_tail_t;

#endif
