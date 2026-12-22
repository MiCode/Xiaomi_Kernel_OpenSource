/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for aa_scup
 *
 */

#ifndef __AA_SCUP_REGIF_H__
#define __AA_SCUP_REGIF_H__

#define AA_SCUP_CKG_BYP                       0x0000
#define AA_SCUP_CKG_BYP_TOP_CKG_BYP_SHIFT                      0
#define AA_SCUP_CKG_BYP_TOP_CKG_BYP_MASK                       0x00000001
#define AA_SCUP_CKG_BYP_REQ_STA_CFC_CKG_BYP_SHIFT              1
#define AA_SCUP_CKG_BYP_REQ_STA_CFC_CKG_BYP_MASK               0x00000002
#define AA_SCUP_CKG_BYP_REQ_DYN_CFC_CKG_BYP_SHIFT              2
#define AA_SCUP_CKG_BYP_REQ_DYN_CFC_CKG_BYP_MASK               0x00000004
#define AA_SCUP_CKG_BYP_REQ_CFC_SFW_CKG_BYP_SHIFT              3
#define AA_SCUP_CKG_BYP_REQ_CFC_SFW_CKG_BYP_MASK               0x00000008
#define AA_SCUP_CKG_BYP_CRSP_STA_CFC_CKG_BYP_SHIFT             4
#define AA_SCUP_CKG_BYP_CRSP_STA_CFC_CKG_BYP_MASK              0x00000010
#define AA_SCUP_CKG_BYP_CRSP_CFC_SFW_CKG_BYP_SHIFT             5
#define AA_SCUP_CKG_BYP_CRSP_CFC_SFW_CKG_BYP_MASK              0x00000020
#define AA_SCUP_CKG_BYP_REQ_CA_CKG_BYP_SHIFT                   6
#define AA_SCUP_CKG_BYP_REQ_CA_CKG_BYP_MASK                    0x00000040
#define AA_SCUP_CKG_BYP_SRSP_CA_CKG_BYP_SHIFT                  7
#define AA_SCUP_CKG_BYP_SRSP_CA_CKG_BYP_MASK                   0x00000080
#define AA_SCUP_CKG_BYP_WDAT_CA_CKG_BYP_SHIFT                  8
#define AA_SCUP_CKG_BYP_WDAT_CA_CKG_BYP_MASK                   0x00000100
#define AA_SCUP_CKG_BYP_CRSP_CA_CKG_BYP_SHIFT                  9
#define AA_SCUP_CKG_BYP_CRSP_CA_CKG_BYP_MASK                   0x00000200
#define AA_SCUP_CKG_BYP_RDAT_CA_CKG_BYP_SHIFT                  10
#define AA_SCUP_CKG_BYP_RDAT_CA_CKG_BYP_MASK                   0x00000400
#define AA_SCUP_CKG_BYP_SNP_CA_CKG_BYP_SHIFT                   11
#define AA_SCUP_CKG_BYP_SNP_CA_CKG_BYP_MASK                    0x00000800
#define AA_SCUP_CKG_BYP_REQ_SFW_CKG_BYP_SHIFT                  12
#define AA_SCUP_CKG_BYP_REQ_SFW_CKG_BYP_MASK                   0x00001000
#define AA_SCUP_CKG_BYP_SRSP_SFW_CKG_BYP_SHIFT                 13
#define AA_SCUP_CKG_BYP_SRSP_SFW_CKG_BYP_MASK                  0x00002000
#define AA_SCUP_CKG_BYP_WDAT_SFW_CKG_BYP_SHIFT                 14
#define AA_SCUP_CKG_BYP_WDAT_SFW_CKG_BYP_MASK                  0x00004000
#define AA_SCUP_CKG_BYP_CRSP_SFW_CKG_BYP_SHIFT                 15
#define AA_SCUP_CKG_BYP_CRSP_SFW_CKG_BYP_MASK                  0x00008000
#define AA_SCUP_CKG_BYP_RDAT_SFW_CKG_BYP_SHIFT                 16
#define AA_SCUP_CKG_BYP_RDAT_SFW_CKG_BYP_MASK                  0x00010000
#define AA_SCUP_CKG_BYP_SNP_SFW_CKG_BYP_SHIFT                  17
#define AA_SCUP_CKG_BYP_SNP_SFW_CKG_BYP_MASK                   0x00020000
#define AA_SCUP_CKG_BYP_CHI2CUP_CKG_BYP_SHIFT                  18
#define AA_SCUP_CKG_BYP_CHI2CUP_CKG_BYP_MASK                   0x003c0000
#define AA_SCUP_CKG_BYP_PD_MST_CKG_BYP_SHIFT                   22
#define AA_SCUP_CKG_BYP_PD_MST_CKG_BYP_MASK                    0x00400000
#define AA_SCUP_CKG_BYP_PD_SLV_CKG_BYP_SHIFT                   23
#define AA_SCUP_CKG_BYP_PD_SLV_CKG_BYP_MASK                    0x00800000
#define AA_SCUP_CKG_IDLE_DLY                  0x0004
#define AA_SCUP_CKG_IDLE_DLY_CKG_IDLE_DLY_SHIFT                0
#define AA_SCUP_CKG_IDLE_DLY_CKG_IDLE_DLY_MASK                 0x0000000f
#define AA_SCUP_CKG_IDLE_DLY_CHI2CUP_CKG_IDLE_DLY_SHIFT        4
#define AA_SCUP_CKG_IDLE_DLY_CHI2CUP_CKG_IDLE_DLY_MASK         0x000000f0
#define AA_SCUP_CRSP_STA_CFC_CTRL             0x0110
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_EN_SHIFT        0
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_EN_MASK         0x00000001
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_BW_TGT_SHIFT    1
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_BW_TGT_MASK     0x000007fe
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_BW_SAT_SHIFT    11
#define AA_SCUP_CRSP_STA_CFC_CTRL_CRSP_STA_CFC_BW_SAT_MASK     0x07fff800
#define AA_SCUP_CFC_SCALE                     0x0114
#define AA_SCUP_CFC_SCALE_CFC_SCALE_SHIFT                      0
#define AA_SCUP_CFC_SCALE_CFC_SCALE_MASK                       0x00000007
#define AA_SCUP_STOREFORWARD_FIFO_CTRL        0x0118
#define AA_SCUP_STOREFORWARD_FIFO_CTRL_DAT_TX_FIFO_SFW_EN_SHIFT 0
#define AA_SCUP_STOREFORWARD_FIFO_CTRL_DAT_TX_FIFO_SFW_EN_MASK  0x00000001
#define AA_SCUP_STOREFORWARD_FIFO_CTRL_DAT_RX_FIFO_SFW_EN_SHIFT 1
#define AA_SCUP_STOREFORWARD_FIFO_CTRL_DAT_RX_FIFO_SFW_EN_MASK  0x00000002
#define AA_SCUP_CFG_ASYNC_CTRL                0x011c
#define AA_SCUP_CFG_ASYNC_CTRL_WRITE_CFG_EN_SHIFT              0
#define AA_SCUP_CFG_ASYNC_CTRL_WRITE_CFG_EN_MASK               0x00000001
#define AA_SCUP_CFG_ASYNC_CTRL_WRITE_CFG_DONE_SHIFT            1
#define AA_SCUP_CFG_ASYNC_CTRL_WRITE_CFG_DONE_MASK             0x00000002
#define AA_SCUP_CFG_ASYNC_CTRL_READ_CFG_EN_SHIFT               2
#define AA_SCUP_CFG_ASYNC_CTRL_READ_CFG_EN_MASK                0x00000004
#define AA_SCUP_CFG_ASYNC_CTRL_READ_CFG_DONE_SHIFT             3
#define AA_SCUP_CFG_ASYNC_CTRL_READ_CFG_DONE_MASK              0x00000008
#define AA_SCUP_PD_DFX_CLR                    0x0120
#define AA_SCUP_PD_DFX_CLR_PD_DFX_CLR_SHIFT                    0
#define AA_SCUP_PD_REQ_DFX_0                  0x012c
#define AA_SCUP_PD_REQ_DFX_1                  0x0130
#define AA_SCUP_PD_REQ_DFX_2                  0x0134
#define AA_SCUP_PD_REQ_DFX_3                  0x0138
#define AA_SCUP_PD_REQ_DFX_4                  0x013c
#define AA_SCUP_PD_REQ_DFX_5                  0x0140
#define AA_SCUP_PD_REQ_DFX_6                  0x0144
#define AA_SCUP_PD_REQ_DFX_7                  0x0148
#define AA_SCUP_PD_CRSP_DFX_0                 0x014c
#define AA_SCUP_PD_CRSP_DFX_1                 0x0150
#define AA_SCUP_PD_CRSP_DFX_2                 0x0154
#define AA_SCUP_PD_SRSP_DFX_0                 0x0158
#define AA_SCUP_PD_SRSP_DFX_1                 0x015c
#define AA_SCUP_PD_SRSP_DFX_2                 0x0160
#define AA_SCUP_PD_WDAT_DFX_0                 0x0164
#define AA_SCUP_PD_WDAT_DFX_1                 0x0168
#define AA_SCUP_PD_WDAT_DFX_2                 0x016c
#define AA_SCUP_PD_RDAT_DFX_0                 0x0170
#define AA_SCUP_PD_RDAT_DFX_1                 0x0174
#define AA_SCUP_PD_RDAT_DFX_2                 0x0178
#define AA_SCUP_SMU_CTRL                      0x017c
#define AA_SCUP_SMU_CTRL_SMU_WDAT_EN_SHIFT                     0
#define AA_SCUP_SMU_CTRL_SMU_WDAT_EN_MASK                      0x00000001
#define AA_SCUP_SMU_CTRL_SMU_RDAT_EN_SHIFT                     1
#define AA_SCUP_SMU_CTRL_SMU_RDAT_EN_MASK                      0x00000002
#define AA_SCUP_SMU_WDAT_PERIOD               0x0180
#define AA_SCUP_SMU_WDAT_PERIOD_SMU_WDAT_PERIOD_SHIFT          0
#define AA_SCUP_SMU_WDAT_PERIOD_SMU_WDAT_PERIOD_MASK           0x000fffff
#define AA_SCUP_SMU_RDAT_PERIOD               0x0184
#define AA_SCUP_SMU_RDAT_PERIOD_SMU_RDAT_PERIOD_SHIFT          0
#define AA_SCUP_SMU_RDAT_PERIOD_SMU_RDAT_PERIOD_MASK           0x000fffff
#define AA_SCUP_SMU_WDAT_BLOCK                0x0188
#define AA_SCUP_SMU_WDAT_BLOCK_SMU_WDAT_BLOCK_SHIFT            0
#define AA_SCUP_SMU_WDAT_BLOCK_SMU_WDAT_BLOCK_MASK             0x000fffff
#define AA_SCUP_SMU_RDAT_BLOCK                0x018c
#define AA_SCUP_SMU_RDAT_BLOCK_SMU_RDAT_BLOCK_SHIFT            0
#define AA_SCUP_SMU_RDAT_BLOCK_SMU_RDAT_BLOCK_MASK             0x000fffff
#define AA_SCUP_SMU_WDAT_IDLE                 0x0190
#define AA_SCUP_SMU_WDAT_IDLE_SMU_WDAT_IDLE_SHIFT              0
#define AA_SCUP_SMU_WDAT_IDLE_SMU_WDAT_IDLE_MASK               0x000fffff
#define AA_SCUP_SMU_RDAT_IDLE                 0x0194
#define AA_SCUP_SMU_RDAT_IDLE_SMU_RDAT_IDLE_SHIFT              0
#define AA_SCUP_SMU_RDAT_IDLE_SMU_RDAT_IDLE_MASK               0x000fffff
#define AA_SCUP_SMU_DONE                      0x0198
#define AA_SCUP_SMU_DONE_SMU_WDAT_DONE_SHIFT                   0
#define AA_SCUP_SMU_DONE_SMU_WDAT_DONE_MASK                    0x00000001
#define AA_SCUP_SMU_DONE_SMU_RDAT_DONE_SHIFT                   1
#define AA_SCUP_SMU_DONE_SMU_RDAT_DONE_MASK                    0x00000002
#define AA_SCUP_AA_DFX_0                      0x019c
#define AA_SCUP_AA_DFX_1                      0x01a0
#define AA_SCUP_AA_INTR_INT_RAW               0x01a4
#define AA_SCUP_AA_INTR_INT_RAW_PD_MST_INTR_RAW_SHIFT          0
#define AA_SCUP_AA_INTR_INT_RAW_PD_SLV_INTR_RAW_SHIFT          1
#define AA_SCUP_AA_INTR_INT_FORCE             0x01a8
#define AA_SCUP_AA_INTR_INT_FORCE_PD_MST_INTR_RAW_SHIFT        0
#define AA_SCUP_AA_INTR_INT_FORCE_PD_SLV_INTR_RAW_SHIFT        1
#define AA_SCUP_AA_INTR_INT_MASK              0x01ac
#define AA_SCUP_AA_INTR_INT_MASK_PD_MST_INTR_MASK_SHIFT        0
#define AA_SCUP_AA_INTR_INT_MASK_PD_MST_INTR_MASK_MASK         0x00000001
#define AA_SCUP_AA_INTR_INT_MASK_PD_SLV_INTR_MASK_SHIFT        1
#define AA_SCUP_AA_INTR_INT_MASK_PD_SLV_INTR_MASK_MASK         0x00000002
#define AA_SCUP_AA_INTR_INT_STATUS            0x01b0
#define AA_SCUP_AA_INTR_INT_STATUS_PD_MST_INTR_STATUS_SHIFT    0
#define AA_SCUP_AA_INTR_INT_STATUS_PD_MST_INTR_STATUS_MASK     0x00000001
#define AA_SCUP_AA_INTR_INT_STATUS_PD_SLV_INTR_STATUS_SHIFT    1
#define AA_SCUP_AA_INTR_INT_STATUS_PD_SLV_INTR_STATUS_MASK     0x00000002
#define AA_SCUP_AA_EMPTY                      0x3ffc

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
} aa_scup_ckg_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ckg_idle_dly         :  4;
        unsigned int chi2cup_ckg_idle_dly :  4;
        unsigned int reserved_0           : 24;
    } reg;
} aa_scup_ckg_idle_dly_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crsp_sta_cfc_en     :  1;
        unsigned int crsp_sta_cfc_bw_tgt : 10;
        unsigned int crsp_sta_cfc_bw_sat : 16;
        unsigned int reserved_0          :  5;
    } reg;
} aa_scup_crsp_sta_cfc_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfc_scale  :  3;
        unsigned int reserved_0 : 29;
    } reg;
} aa_scup_cfc_scale_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dat_tx_fifo_sfw_en :  1;
        unsigned int dat_rx_fifo_sfw_en :  1;
        unsigned int reserved_0         : 30;
    } reg;
} aa_scup_storeforward_fifo_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int write_cfg_en   :  1;
        unsigned int write_cfg_done :  1;
        unsigned int read_cfg_en    :  1;
        unsigned int read_cfg_done  :  1;
        unsigned int reserved_0     : 28;
    } reg;
} aa_scup_cfg_async_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_dfx_clr :  1;
        unsigned int reserved_0 : 31;
    } reg;
} aa_scup_pd_dfx_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_0 : 32;
    } reg;
} aa_scup_pd_req_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_1 : 32;
    } reg;
} aa_scup_pd_req_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_2 : 32;
    } reg;
} aa_scup_pd_req_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_3 : 32;
    } reg;
} aa_scup_pd_req_dfx_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_4 : 32;
    } reg;
} aa_scup_pd_req_dfx_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_5 : 32;
    } reg;
} aa_scup_pd_req_dfx_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_6 : 32;
    } reg;
} aa_scup_pd_req_dfx_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_req_dfx_7 : 32;
    } reg;
} aa_scup_pd_req_dfx_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_0 : 32;
    } reg;
} aa_scup_pd_crsp_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_1 : 32;
    } reg;
} aa_scup_pd_crsp_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_crsp_dfx_2 : 32;
    } reg;
} aa_scup_pd_crsp_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_0 : 32;
    } reg;
} aa_scup_pd_srsp_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_1 : 32;
    } reg;
} aa_scup_pd_srsp_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_srsp_dfx_2 : 32;
    } reg;
} aa_scup_pd_srsp_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_0 : 32;
    } reg;
} aa_scup_pd_wdat_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_1 : 32;
    } reg;
} aa_scup_pd_wdat_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_wdat_dfx_2 : 32;
    } reg;
} aa_scup_pd_wdat_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_0 : 32;
    } reg;
} aa_scup_pd_rdat_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_1 : 32;
    } reg;
} aa_scup_pd_rdat_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_rdat_dfx_2 : 32;
    } reg;
} aa_scup_pd_rdat_dfx_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_wdat_en :  1;
        unsigned int smu_rdat_en :  1;
        unsigned int reserved_0  : 30;
    } reg;
} aa_scup_smu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_wdat_period : 20;
        unsigned int reserved_0      : 12;
    } reg;
} aa_scup_smu_wdat_period_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_rdat_period : 20;
        unsigned int reserved_0      : 12;
    } reg;
} aa_scup_smu_rdat_period_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_wdat_block : 20;
        unsigned int reserved_0     : 12;
    } reg;
} aa_scup_smu_wdat_block_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_rdat_block : 20;
        unsigned int reserved_0     : 12;
    } reg;
} aa_scup_smu_rdat_block_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_wdat_idle : 20;
        unsigned int reserved_0    : 12;
    } reg;
} aa_scup_smu_wdat_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_rdat_idle : 20;
        unsigned int reserved_0    : 12;
    } reg;
} aa_scup_smu_rdat_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smu_wdat_done :  1;
        unsigned int smu_rdat_done :  1;
        unsigned int reserved_0    : 30;
    } reg;
} aa_scup_smu_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_dfx_0   : 32;
    } reg;
} aa_scup_aa_dfx_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_dfx_1   : 32;
    } reg;
} aa_scup_aa_dfx_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_raw :  1;
        unsigned int pd_slv_intr_raw :  1;
        unsigned int reserved_0      : 30;
    } reg;
} aa_scup_aa_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_raw :  1;
        unsigned int pd_slv_intr_raw :  1;
        unsigned int reserved_0      : 30;
    } reg;
} aa_scup_aa_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_mask :  1;
        unsigned int pd_slv_intr_mask :  1;
        unsigned int reserved_0       : 30;
    } reg;
} aa_scup_aa_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pd_mst_intr_status :  1;
        unsigned int pd_slv_intr_status :  1;
        unsigned int reserved_0         : 30;
    } reg;
} aa_scup_aa_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aa_empty   : 32;
    } reg;
} aa_scup_aa_empty_t;

#endif
