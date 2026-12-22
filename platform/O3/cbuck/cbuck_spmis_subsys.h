/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for spmis_subsys
 *
 */

#ifndef __CBUCK_SPMIS_SUBSYS_REGIF_H__
#define __CBUCK_SPMIS_SUBSYS_REGIF_H__

#define CBUCK_SPMIS_SUBSYS_M_DEMO_VERSION             0x0000
#define CBUCK_SPMIS_SUBSYS_M_DEMO_VERSION_CFG_NUM_BT_SHIFT         0
#define CBUCK_SPMIS_SUBSYS_M_DEMO_VERSION_CFG_NUM_BT_MASK          0x0000001f
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG                0x0001
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_DS_CFG_SHIFT 0
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_DS_CFG_MASK  0x00000001
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_DS_CFG_SHIFT  1
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_DS_CFG_MASK   0x00000002
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_PE_CFG_SHIFT 2
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SDATA_PE_CFG_MASK  0x00000004
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_PE_CFG_SHIFT  3
#define CBUCK_SPMIS_SUBSYS_SPMI_DS_CFG_SPMI_PAD_SCLK_PE_CFG_MASK   0x00000008
#define CBUCK_SPMIS_SUBSYS_SPMI_GSID                  0x0002
#define CBUCK_SPMIS_SUBSYS_SPMI_GSID_CFG_SPMI_GSID_SHIFT           0
#define CBUCK_SPMIS_SUBSYS_SPMI_GSID_CFG_SPMI_GSID_MASK            0x0000000f
#define CBUCK_SPMIS_SUBSYS_SPMI_GSID_CFG_GSID_EN_SHIFT             4
#define CBUCK_SPMIS_SUBSYS_SPMI_GSID_CFG_GSID_EN_MASK              0x00000010
#define CBUCK_SPMIS_SUBSYS_TL_CMD_ADDR0               0x0003
#define CBUCK_SPMIS_SUBSYS_TL_CMD_ADDR1               0x0004
#define CBUCK_SPMIS_SUBSYS_CLK_BYP                    0x0005
#define CBUCK_SPMIS_SUBSYS_CLK_BYP_SW_CRGCFG_CLK_BYP_SHIFT         0
#define CBUCK_SPMIS_SUBSYS_CLK_BYP_SW_CRGCFG_CLK_BYP_MASK          0x00000001
#define CBUCK_SPMIS_SUBSYS_PER_REQ                    0x0006
#define CBUCK_SPMIS_SUBSYS_PER_REQ_A_CMD_REQ_STA_SHIFT             0
#define CBUCK_SPMIS_SUBSYS_PER_REQ_A_CMD_REQ_STA_MASK              0x00000001
#define CBUCK_SPMIS_SUBSYS_PER_REQ_INFOR0             0x0007
#define CBUCK_SPMIS_SUBSYS_PER_REQ_INFOR1             0x0008
#define CBUCK_SPMIS_SUBSYS_PER_INFOR0                 0x0009
#define CBUCK_SPMIS_SUBSYS_PER_INFOR1                 0x000a
#define CBUCK_SPMIS_SUBSYS_TL_BUCK                    0x0010
#define CBUCK_SPMIS_SUBSYS_TL_BUCK_TL_BUCK_NUM_SHIFT               0
#define CBUCK_SPMIS_SUBSYS_TL_BUCK_TL_BUCK_NUM_MASK                0x00000007
#define CBUCK_SPMIS_SUBSYS_TL_BUCK_TL_BIT6_CHG_SHIFT               4
#define CBUCK_SPMIS_SUBSYS_TL_BUCK_ALL_LP_EN_SHIFT                 5
#define CBUCK_SPMIS_SUBSYS_TL_BUCK_ALL_LP_EN_MASK                  0x00000020
#define CBUCK_SPMIS_SUBSYS_TL_EN                      0x0011
#define CBUCK_SPMIS_SUBSYS_TL_EN_TL_VR_EN_SHIFT                    0
#define CBUCK_SPMIS_SUBSYS_TL_EN_TL_VR_EN_MASK                     0x00000001
#define CBUCK_SPMIS_SUBSYS_TL_EN_TL_VR_LP_EN_SHIFT                 1
#define CBUCK_SPMIS_SUBSYS_TL_EN_TL_VR_LP_EN_MASK                  0x00000002
#define CBUCK_SPMIS_SUBSYS_TL_VR_VSET                 0x0012
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR             0x0020
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_WCMD_ERR_SHIFT   0
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_RCMD_ERR_SHIFT   1
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_RX_ERR_CMD_SHIFT    2
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_SSC_ERR_SHIFT       3
#define CBUCK_SPMIS_SUBSYS_SPMI_ERR_INFOR_SPMI_STX_RX_ERR_CMD_SHIFT 4
#define CBUCK_SPMIS_SUBSYS_SR_CMD                     0x0050
#define CBUCK_SPMIS_SUBSYS_SR_CMD_SPMI_CMD_SR_SHIFT                0
#define CBUCK_SPMIS_SUBSYS_SR_CMD_SPMI_CMD_SR_MASK                 0x00000003
#define CBUCK_SPMIS_SUBSYS_SR_SA_ID                   0x0051
#define CBUCK_SPMIS_SUBSYS_SR_SA_ID_SPMI_SA_ID_SR_SHIFT            0
#define CBUCK_SPMIS_SUBSYS_SR_SA_ID_SPMI_SA_ID_SR_MASK             0x0000000f
#define CBUCK_SPMIS_SUBSYS_SR_ADDR1                   0x0052
#define CBUCK_SPMIS_SUBSYS_SR_ADDR0                   0x0053
#define CBUCK_SPMIS_SUBSYS_SR_WDATA0                  0x0054
#define CBUCK_SPMIS_SUBSYS_SR_WDATA1                  0x0055
#define CBUCK_SPMIS_SUBSYS_SR_WDATA2                  0x0056
#define CBUCK_SPMIS_SUBSYS_SR_WDATA3                  0x0057
#define CBUCK_SPMIS_SUBSYS_SR_CMD_REQ                 0x005c
#define CBUCK_SPMIS_SUBSYS_SR_CMD_REQ_SR_CMD_REQ_SHIFT             0
#define CBUCK_SPMIS_SUBSYS_SR_CMD_END                 0x005d
#define CBUCK_SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_END_SHIFT        0
#define CBUCK_SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_END_MASK         0x00000001
#define CBUCK_SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_ERR_SHIFT        1
#define CBUCK_SPMIS_SUBSYS_SR_CMD_END_SPMI_SR_CMD_ERR_MASK         0x00000002
#define CBUCK_SPMIS_SUBSYS_SPMI_BYPASS                0x005e
#define CBUCK_SPMIS_SUBSYS_SPMI_BYPASS_GSID_ACK_BP_RP_BYPASS_SHIFT 0
#define CBUCK_SPMIS_SUBSYS_SPMI_BYPASS_GSID_ACK_BP_RP_BYPASS_MASK  0x00000001
#define CBUCK_SPMIS_SUBSYS_DEBUG                      0x005f
#define CBUCK_SPMIS_SUBSYS_DEBUG_SLAVE_ID_LOCK_FAIL_BYPASS_SHIFT   0
#define CBUCK_SPMIS_SUBSYS_DEBUG_SLAVE_ID_LOCK_FAIL_BYPASS_MASK    0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_num_bt :  5;
        unsigned int reserved_0 :  3;
    } reg;
} cbuck_spmis_subsys_m_demo_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_pad_sdata_ds_cfg :  1;
        unsigned int spmi_pad_sclk_ds_cfg  :  1;
        unsigned int spmi_pad_sdata_pe_cfg :  1;
        unsigned int spmi_pad_sclk_pe_cfg  :  1;
        unsigned int reserved_0            :  4;
    } reg;
} cbuck_spmis_subsys_spmi_ds_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_spmi_gsid :  4;
        unsigned int cfg_gsid_en   :  1;
        unsigned int reserved_0    :  3;
    } reg;
} cbuck_spmis_subsys_spmi_gsid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_cmd_addr0 :  8;
    } reg;
} cbuck_spmis_subsys_tl_cmd_addr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_cmd_addr1 :  8;
    } reg;
} cbuck_spmis_subsys_tl_cmd_addr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_crgcfg_clk_byp :  1;
        unsigned int reserved_0        :  7;
    } reg;
} cbuck_spmis_subsys_clk_byp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_req_sta :  1;
        unsigned int reserved_0    :  7;
    } reg;
} cbuck_spmis_subsys_per_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_infor0_sta :  8;
    } reg;
} cbuck_spmis_subsys_per_req_infor0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int a_cmd_infor1_sta :  8;
    } reg;
} cbuck_spmis_subsys_per_req_infor1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int per_infor0_sta :  8;
    } reg;
} cbuck_spmis_subsys_per_infor0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int per_infor1_sta :  8;
    } reg;
} cbuck_spmis_subsys_per_infor1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_buck_num :  3;
        unsigned int reserved_0  :  1;
        unsigned int tl_bit6_chg :  1;
        unsigned int all_lp_en   :  1;
        unsigned int reserved_1  :  2;
    } reg;
} cbuck_spmis_subsys_tl_buck_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_en    :  1;
        unsigned int tl_vr_lp_en :  1;
        unsigned int reserved_0  :  6;
    } reg;
} cbuck_spmis_subsys_tl_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tl_vr_vset :  8;
    } reg;
} cbuck_spmis_subsys_tl_vr_vset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_rx_wcmd_err    :  1;
        unsigned int spmi_rx_rcmd_err    :  1;
        unsigned int spmi_rx_err_cmd     :  1;
        unsigned int spmi_ssc_err        :  1;
        unsigned int spmi_stx_rx_err_cmd :  1;
        unsigned int reserved_0          :  3;
    } reg;
} cbuck_spmis_subsys_spmi_err_infor_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_cmd_sr :  2;
        unsigned int reserved_0  :  6;
    } reg;
} cbuck_spmis_subsys_sr_cmd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_sa_id_sr :  4;
        unsigned int reserved_0    :  4;
    } reg;
} cbuck_spmis_subsys_sr_sa_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_addr1_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_addr1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_addr0_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_addr0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_wdata0_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_wdata0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_wdata1_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_wdata1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_wdata2_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_wdata2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_wdata3_sr :  8;
    } reg;
} cbuck_spmis_subsys_sr_wdata3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sr_cmd_req :  1;
        unsigned int reserved_0 :  7;
    } reg;
} cbuck_spmis_subsys_sr_cmd_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_sr_cmd_end :  1;
        unsigned int spmi_sr_cmd_err :  1;
        unsigned int reserved_0      :  6;
    } reg;
} cbuck_spmis_subsys_sr_cmd_end_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gsid_ack_bp_rp_bypass :  1;
        unsigned int reserved_0            :  7;
    } reg;
} cbuck_spmis_subsys_spmi_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int slave_id_lock_fail_bypass :  1;
        unsigned int reserved_0                :  7;
    } reg;
} cbuck_spmis_subsys_debug_t;

#endif
