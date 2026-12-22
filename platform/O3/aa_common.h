/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for aa_common
 *
 */

#ifndef __AA_COMMON_REGIF_H__
#define __AA_COMMON_REGIF_H__

#define AA_COMMON_CKG_BYP                         0x0000
#define AA_COMMON_CKG_BYP_TOP_CKG_BYP_SHIFT                      0
#define AA_COMMON_CKG_BYP_TOP_CKG_BYP_MASK                       0x00000001
#define AA_COMMON_CKG_BYP_REQ_STA_CFC_CKG_BYP_SHIFT              1
#define AA_COMMON_CKG_BYP_REQ_STA_CFC_CKG_BYP_MASK               0x00000002
#define AA_COMMON_CKG_BYP_REQ_DYN_CFC_CKG_BYP_SHIFT              2
#define AA_COMMON_CKG_BYP_REQ_DYN_CFC_CKG_BYP_MASK               0x00000004
#define AA_COMMON_CKG_BYP_REQ_CFC_SFW_CKG_BYP_SHIFT              3
#define AA_COMMON_CKG_BYP_REQ_CFC_SFW_CKG_BYP_MASK               0x00000008
#define AA_COMMON_CKG_BYP_CRSP_STA_CFC_CKG_BYP_SHIFT             4
#define AA_COMMON_CKG_BYP_CRSP_STA_CFC_CKG_BYP_MASK              0x00000010
#define AA_COMMON_CKG_BYP_CRSP_CFC_SFW_CKG_BYP_SHIFT             5
#define AA_COMMON_CKG_BYP_CRSP_CFC_SFW_CKG_BYP_MASK              0x00000020
#define AA_COMMON_CKG_BYP_REQ_CA_CKG_BYP_SHIFT                   6
#define AA_COMMON_CKG_BYP_REQ_CA_CKG_BYP_MASK                    0x00000040
#define AA_COMMON_CKG_BYP_SRSP_CA_CKG_BYP_SHIFT                  7
#define AA_COMMON_CKG_BYP_SRSP_CA_CKG_BYP_MASK                   0x00000080
#define AA_COMMON_CKG_BYP_WDAT_CA_CKG_BYP_SHIFT                  8
#define AA_COMMON_CKG_BYP_WDAT_CA_CKG_BYP_MASK                   0x00000100
#define AA_COMMON_CKG_BYP_CRSP_CA_CKG_BYP_SHIFT                  9
#define AA_COMMON_CKG_BYP_CRSP_CA_CKG_BYP_MASK                   0x00000200
#define AA_COMMON_CKG_BYP_RDAT_CA_CKG_BYP_SHIFT                  10
#define AA_COMMON_CKG_BYP_RDAT_CA_CKG_BYP_MASK                   0x00000400
#define AA_COMMON_CKG_BYP_SNP_CA_CKG_BYP_SHIFT                   11
#define AA_COMMON_CKG_BYP_SNP_CA_CKG_BYP_MASK                    0x00000800
#define AA_COMMON_CKG_BYP_REQ_SFW_CKG_BYP_SHIFT                  12
#define AA_COMMON_CKG_BYP_REQ_SFW_CKG_BYP_MASK                   0x00001000
#define AA_COMMON_CKG_BYP_SRSP_SFW_CKG_BYP_SHIFT                 13
#define AA_COMMON_CKG_BYP_SRSP_SFW_CKG_BYP_MASK                  0x00002000
#define AA_COMMON_CKG_BYP_WDAT_SFW_CKG_BYP_SHIFT                 14
#define AA_COMMON_CKG_BYP_WDAT_SFW_CKG_BYP_MASK                  0x00004000
#define AA_COMMON_CKG_BYP_CRSP_SFW_CKG_BYP_SHIFT                 15
#define AA_COMMON_CKG_BYP_CRSP_SFW_CKG_BYP_MASK                  0x00008000
#define AA_COMMON_CKG_BYP_RDAT_SFW_CKG_BYP_SHIFT                 16
#define AA_COMMON_CKG_BYP_RDAT_SFW_CKG_BYP_MASK                  0x00010000
#define AA_COMMON_CKG_BYP_SNP_SFW_CKG_BYP_SHIFT                  17
#define AA_COMMON_CKG_BYP_SNP_SFW_CKG_BYP_MASK                   0x00020000
#define AA_COMMON_CKG_BYP_CHI2CUP_CKG_BYP_SHIFT                  18
#define AA_COMMON_CKG_BYP_CHI2CUP_CKG_BYP_MASK                   0x003c0000
#define AA_COMMON_CKG_BYP_PD_MST_CKG_BYP_SHIFT                   22
#define AA_COMMON_CKG_BYP_PD_MST_CKG_BYP_MASK                    0x00400000
#define AA_COMMON_CKG_BYP_PD_SLV_CKG_BYP_SHIFT                   23
#define AA_COMMON_CKG_BYP_PD_SLV_CKG_BYP_MASK                    0x00800000
#define AA_COMMON_CKG_IDLE_DLY                    0x0004
#define AA_COMMON_CKG_IDLE_DLY_CKG_IDLE_DLY_SHIFT                0
#define AA_COMMON_CKG_IDLE_DLY_CKG_IDLE_DLY_MASK                 0x0000000f
#define AA_COMMON_CKG_IDLE_DLY_CHI2CUP_CKG_IDLE_DLY_SHIFT        4
#define AA_COMMON_CKG_IDLE_DLY_CHI2CUP_CKG_IDLE_DLY_MASK         0x000000f0
#define AA_COMMON_STOREFORWARD_FIFO_CTRL          0x0118
#define AA_COMMON_STOREFORWARD_FIFO_CTRL_DAT_TX_FIFO_SFW_EN_SHIFT 0
#define AA_COMMON_STOREFORWARD_FIFO_CTRL_DAT_TX_FIFO_SFW_EN_MASK  0x00000001
#define AA_COMMON_STOREFORWARD_FIFO_CTRL_DAT_RX_FIFO_SFW_EN_SHIFT 1
#define AA_COMMON_STOREFORWARD_FIFO_CTRL_DAT_RX_FIFO_SFW_EN_MASK  0x00000002
#define AA_COMMON_CFG_ASYNC_CTRL                  0x011c
#define AA_COMMON_CFG_ASYNC_CTRL_WRITE_CFG_EN_SHIFT              0
#define AA_COMMON_CFG_ASYNC_CTRL_WRITE_CFG_EN_MASK               0x00000001
#define AA_COMMON_CFG_ASYNC_CTRL_WRITE_CFG_DONE_SHIFT            1
#define AA_COMMON_CFG_ASYNC_CTRL_WRITE_CFG_DONE_MASK             0x00000002
#define AA_COMMON_CFG_ASYNC_CTRL_READ_CFG_EN_SHIFT               2
#define AA_COMMON_CFG_ASYNC_CTRL_READ_CFG_EN_MASK                0x00000004
#define AA_COMMON_CFG_ASYNC_CTRL_READ_CFG_DONE_SHIFT             3
#define AA_COMMON_CFG_ASYNC_CTRL_READ_CFG_DONE_MASK              0x00000008
#define AA_COMMON_PD_DFX_CLR                      0x0120
#define AA_COMMON_PD_DFX_CLR_PD_DFX_CLR_SHIFT                    0
#define AA_COMMON_PD_REQ_DFX_0                    0x012c
#define AA_COMMON_PD_REQ_DFX_1                    0x0130
#define AA_COMMON_PD_REQ_DFX_2                    0x0134
#define AA_COMMON_PD_REQ_DFX_3                    0x0138
#define AA_COMMON_PD_REQ_DFX_4                    0x013c
#define AA_COMMON_PD_REQ_DFX_5                    0x0140
#define AA_COMMON_PD_REQ_DFX_6                    0x0144
#define AA_COMMON_PD_REQ_DFX_7                    0x0148
#define AA_COMMON_PD_CRSP_DFX_0                   0x014c
#define AA_COMMON_PD_CRSP_DFX_1                   0x0150
#define AA_COMMON_PD_CRSP_DFX_2                   0x0154
#define AA_COMMON_PD_SRSP_DFX_0                   0x0158
#define AA_COMMON_PD_SRSP_DFX_1                   0x015c
#define AA_COMMON_PD_SRSP_DFX_2                   0x0160
#define AA_COMMON_PD_WDAT_DFX_0                   0x0164
#define AA_COMMON_PD_WDAT_DFX_1                   0x0168
#define AA_COMMON_PD_WDAT_DFX_2                   0x016c
#define AA_COMMON_PD_RDAT_DFX_0                   0x0170
#define AA_COMMON_PD_RDAT_DFX_1                   0x0174
#define AA_COMMON_PD_RDAT_DFX_2                   0x0178
#define AA_COMMON_AA_DFX_0                        0x019c
#define AA_COMMON_AA_DFX_1                        0x01a0
#define AA_COMMON_AA_INTR_INT_RAW                 0x01a4
#define AA_COMMON_AA_INTR_INT_RAW_PD_MST_INTR_RAW_SHIFT          0
#define AA_COMMON_AA_INTR_INT_RAW_PD_SLV_INTR_RAW_SHIFT          1
#define AA_COMMON_AA_INTR_INT_FORCE               0x01a8
#define AA_COMMON_AA_INTR_INT_FORCE_PD_MST_INTR_RAW_SHIFT        0
#define AA_COMMON_AA_INTR_INT_FORCE_PD_SLV_INTR_RAW_SHIFT        1
#define AA_COMMON_AA_INTR_INT_MASK                0x01ac
#define AA_COMMON_AA_INTR_INT_MASK_PD_MST_INTR_MASK_SHIFT        0
#define AA_COMMON_AA_INTR_INT_MASK_PD_MST_INTR_MASK_MASK         0x00000001
#define AA_COMMON_AA_INTR_INT_MASK_PD_SLV_INTR_MASK_SHIFT        1
#define AA_COMMON_AA_INTR_INT_MASK_PD_SLV_INTR_MASK_MASK         0x00000002
#define AA_COMMON_AA_INTR_INT_STATUS              0x01b0
#define AA_COMMON_AA_INTR_INT_STATUS_PD_MST_INTR_STATUS_SHIFT    0
#define AA_COMMON_AA_INTR_INT_STATUS_PD_MST_INTR_STATUS_MASK     0x00000001
#define AA_COMMON_AA_INTR_INT_STATUS_PD_SLV_INTR_STATUS_SHIFT    1
#define AA_COMMON_AA_INTR_INT_STATUS_PD_SLV_INTR_STATUS_MASK     0x00000002
#define AA_COMMON_AA_EMPTY                        0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int top_ckg_byp          :  1;
        unsigned int req_sta_cfc_ckg_byp  :  1;
        unsigned int req_dyn_cfc_ckg_byp  :  1;
        unsigned int req_cfc_sfw_ckg_byp  :  1;
        unsigned int crsp_sta_cfc_ckg_byp :  1;
        unsigned int crsp_cfc_sfw_ckg_byp :  1;
        unsigned int req_ca_ckg_byp       :  1;
        unsigned int srsp_ca_ckg_byp      :  1;
        unsigned int wdat_ca_ckg_byp      :  1;
        unsigned int crsp_ca_ckg_byp      :  1;
        unsigned int rdat_ca_ckg_byp      :  1;
        unsigned int snp_ca_ckg_byp       :  1;
        unsigned int req_sfw_ckg_byp      :  1;
        unsigned int srsp_sfw_ckg_byp     :  1;
        unsigned int wdat_sfw_ckg_byp     :  1;
        unsigned int crsp_sfw_ckg_byp     :  1;
        unsigned int rdat_sfw_ckg_byp     :  1;
        unsigned int snp_sfw_ckg_byp      :  1;
        unsigned int chi2cup_ckg_byp      :  4;
        unsigned int pd_mst_ckg_byp       :  1;
        unsigned int pd_slv_ckg_byp       :  1;
        unsigned int reserved_0           :  8;
    } reg;
} aa_common_ckg_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_idle_dly         :  4;
        unsigned int chi2cup_ckg_idle_dly :  4;
        unsigned int reserved_0           : 24;
    } reg;
} aa_common_ckg_idle_dly_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dat_tx_fifo_sfw_en :  1;
        unsigned int dat_rx_fifo_sfw_en :  1;
        unsigned int reserved_0         : 30;
    } reg;
} aa_common_storeforward_fifo_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int write_cfg_en   :  1;
        unsigned int write_cfg_done :  1;
        unsigned int read_cfg_en    :  1;
        unsigned int read_cfg_done  :  1;
        unsigned int reserved_0     : 28;
    } reg;
} aa_common_cfg_async_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_dfx_clr :  1;
        unsigned int reserved_0 : 31;
    } reg;
} aa_common_pd_dfx_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_0 : 32;
    } reg;
} aa_common_pd_req_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_1 : 32;
    } reg;
} aa_common_pd_req_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_2 : 32;
    } reg;
} aa_common_pd_req_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_3 : 32;
    } reg;
} aa_common_pd_req_dfx_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_4 : 32;
    } reg;
} aa_common_pd_req_dfx_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_5 : 32;
    } reg;
} aa_common_pd_req_dfx_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_6 : 32;
    } reg;
} aa_common_pd_req_dfx_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_7 : 32;
    } reg;
} aa_common_pd_req_dfx_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_0 : 32;
    } reg;
} aa_common_pd_crsp_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_1 : 32;
    } reg;
} aa_common_pd_crsp_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_2 : 32;
    } reg;
} aa_common_pd_crsp_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_0 : 32;
    } reg;
} aa_common_pd_srsp_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_1 : 32;
    } reg;
} aa_common_pd_srsp_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_2 : 32;
    } reg;
} aa_common_pd_srsp_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_0 : 32;
    } reg;
} aa_common_pd_wdat_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_1 : 32;
    } reg;
} aa_common_pd_wdat_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_2 : 32;
    } reg;
} aa_common_pd_wdat_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_0 : 32;
    } reg;
} aa_common_pd_rdat_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_1 : 32;
    } reg;
} aa_common_pd_rdat_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_2 : 32;
    } reg;
} aa_common_pd_rdat_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_dfx_0   : 32;
    } reg;
} aa_common_aa_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_dfx_1   : 32;
    } reg;
} aa_common_aa_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_raw :  1;
        unsigned int pd_slv_intr_raw :  1;
        unsigned int reserved_0      : 30;
    } reg;
} aa_common_aa_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_raw :  1;
        unsigned int pd_slv_intr_raw :  1;
        unsigned int reserved_0      : 30;
    } reg;
} aa_common_aa_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_mask :  1;
        unsigned int pd_slv_intr_mask :  1;
        unsigned int reserved_0       : 30;
    } reg;
} aa_common_aa_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_status :  1;
        unsigned int pd_slv_intr_status :  1;
        unsigned int reserved_0         : 30;
    } reg;
} aa_common_aa_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_empty   : 32;
    } reg;
} aa_common_aa_empty_t;

#endif
