/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pvtc
 *
 */

#ifndef __PVTC_REGIF_H__
#define __PVTC_REGIF_H__

#define PVTC_CMN_SENSOR_GROUPS       0x0000
#define PVTC_CMN_SENSOR_GROUPS_NUM_GROUPS_SHIFT    0
#define PVTC_CMN_SENSOR_GROUPS_NUM_GROUPS_MASK     0x0000000f
#define PVTC_CMN_COMP_ID             0x0004
#define PVTC_CMN_COMP_ID_REV_MINOR_SHIFT           0
#define PVTC_CMN_COMP_ID_REV_MINOR_MASK            0x0000001f
#define PVTC_CMN_COMP_ID_REV_MAJOR_SHIFT           5
#define PVTC_CMN_COMP_ID_REV_MAJOR_MASK            0x000003e0
#define PVTC_CMN_COMP_ID_COMPONENT_ID_SHIFT        12
#define PVTC_CMN_COMP_ID_COMPONENT_ID_MASK         0x0003f000
#define PVTC_CMN_COMP_ID_VENDOR_ID_SHIFT           18
#define PVTC_CMN_COMP_ID_VENDOR_ID_MASK            0xfffc0000
#define PVTC_CMN_CUSTOM_ID           0x0008
#define PVTC_CMN_SOFT_LOCK           0x000c
#define PVTC_CMN_LOCK_STATUS         0x0010
#define PVTC_CMN_LOCK_STATUS_SW_LOCK_STATUS_SHIFT  0
#define PVTC_CMN_LOCK_STATUS_SW_LOCK_STATUS_MASK   0x00000001
#define PVTC_CMN_LOCK_STATUS_HW_LOCK_STATUS_SHIFT  1
#define PVTC_CMN_LOCK_STATUS_HW_LOCK_STATUS_MASK   0x00000002
#define PVTC_G0_CMN_GROUP_CFG        0x1000
#define PVTC_G0_CMN_GROUP_CFG_SENSOR_TYPE_SHIFT    0
#define PVTC_G0_CMN_GROUP_CFG_SENSOR_TYPE_MASK     0x000000ff
#define PVTC_G0_CMN_GROUP_CFG_SENSOR_NUM_SHIFT     8
#define PVTC_G0_CMN_GROUP_CFG_SENSOR_NUM_MASK      0x0000ff00
#define PVTC_G0_CMN_CLK_SYNTH        0x1010
#define PVTC_G0_CMN_CLK_SYNTH_LO_SHIFT             0
#define PVTC_G0_CMN_CLK_SYNTH_LO_MASK              0x000000ff
#define PVTC_G0_CMN_CLK_SYNTH_HI_SHIFT             8
#define PVTC_G0_CMN_CLK_SYNTH_HI_MASK              0x0000ff00
#define PVTC_G0_CMN_CLK_SYNTH_STROBE_SHIFT         16
#define PVTC_G0_CMN_CLK_SYNTH_STROBE_MASK          0x000f0000
#define PVTC_G0_CMN_CLK_SYNTH_EN_SHIFT             24
#define PVTC_G0_CMN_CLK_SYNTH_EN_MASK              0x01000000
#define PVTC_G0_CMN_CLK_SYNTH_BYPASS_SHIFT         25
#define PVTC_G0_CMN_CLK_SYNTH_BYPASS_MASK          0x02000000
#define PVTC_G0_CMN_SDIF_DISABLE     0x1020
#define PVTC_G0_CMN_SDIF_DISABLE_SDIF_DISABLE_SHIFT 0
#define PVTC_G0_CMN_SDIF_DISABLE_SDIF_DISABLE_MASK  0x0000007f
#define PVTC_G0_CMN_SDIF_STATUS      0x1024
#define PVTC_G0_CMN_SDIF_STATUS_BUSY_SHIFT         0
#define PVTC_G0_CMN_SDIF_STATUS_BUSY_MASK          0x00000001
#define PVTC_G0_CMN_SDIF_STATUS_LOCK_SHIFT         1
#define PVTC_G0_CMN_SDIF_STATUS_LOCK_MASK          0x00000002
#define PVTC_G0_CMN_SDIF             0x1028
#define PVTC_G0_CMN_SDA_POWER_STATUS               0x0000163c
#define PVTC_G0_CMN_SDIF_CONTROL                   0x00001030
#define PVTC_G0_INST0_SDIF_RDATA     0x1234
#define PVTC_G0_INST0_SDIF_RDATA_INST0_DATA_SHIFT  0
#define PVTC_G0_INST0_SDIF_RDATA_INST0_DATA_MASK   0x0000ffff
#define PVTC_G0_INST0_SDIF_RDATA_INST0_STYPE_SHIFT 16
#define PVTC_G0_INST0_SDIF_RDATA_INST0_STYPE_MASK  0x00010000
#define PVTC_G0_INST0_SDIF_RDATA_INST0_FAULT_SHIFT 17
#define PVTC_G0_INST0_SDIF_RDATA_INST0_FAULT_MASK  0x00020000
#define PVTC_G0_INST0_SDIF_RDATA_INST0_DONE_SHIFT  18
#define PVTC_G0_INST0_SDIF_RDATA_INST0_DONE_MASK   0x00040000
#define PVTC_G0_INST0_SDIF_RDATA_INST0_CH_SHIFT    20
#define PVTC_G0_INST0_SDIF_RDATA_INST0_CH_MASK     0x00f00000
#define PVTC_G0_INST1_SDIF_RDATA     0x1434
#define PVTC_G0_INST1_SDIF_RDATA_INST1_DATA_SHIFT  0
#define PVTC_G0_INST1_SDIF_RDATA_INST1_DATA_MASK   0x0000ffff
#define PVTC_G0_INST1_SDIF_RDATA_INST1_STYPE_SHIFT 16
#define PVTC_G0_INST1_SDIF_RDATA_INST1_STYPE_MASK  0x00010000
#define PVTC_G0_INST1_SDIF_RDATA_INST1_FAULT_SHIFT 17
#define PVTC_G0_INST1_SDIF_RDATA_INST1_FAULT_MASK  0x00020000
#define PVTC_G0_INST1_SDIF_RDATA_INST1_DONE_SHIFT  18
#define PVTC_G0_INST1_SDIF_RDATA_INST1_DONE_MASK   0x00040000
#define PVTC_G0_INST1_SDIF_RDATA_INST1_CH_SHIFT    20
#define PVTC_G0_INST1_SDIF_RDATA_INST1_CH_MASK     0x00f00000
#define PVTC_G0_INST2_SDIF_RDATA     0x1634
#define PVTC_G0_INST2_SDIF_RDATA_INST2_DATA_SHIFT  0
#define PVTC_G0_INST2_SDIF_RDATA_INST2_DATA_MASK   0x0000ffff
#define PVTC_G0_INST2_SDIF_RDATA_INST2_STYPE_SHIFT 16
#define PVTC_G0_INST2_SDIF_RDATA_INST2_STYPE_MASK  0x00010000
#define PVTC_G0_INST2_SDIF_RDATA_INST2_FAULT_SHIFT 17
#define PVTC_G0_INST2_SDIF_RDATA_INST2_FAULT_MASK  0x00020000
#define PVTC_G0_INST2_SDIF_RDATA_INST2_DONE_SHIFT  18
#define PVTC_G0_INST2_SDIF_RDATA_INST2_DONE_MASK   0x00040000
#define PVTC_G0_INST2_SDIF_RDATA_INST2_CH_SHIFT    20
#define PVTC_G0_INST2_SDIF_RDATA_INST2_CH_MASK     0x00f00000

typedef union {
    unsigned int val;
    struct {
        unsigned int num_groups :  4;
        unsigned int reserved_0 : 28;
    } reg;
} pvtc_cmn_sensor_groups_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rev_minor    :  5;
        unsigned int rev_major    :  5;
        unsigned int reserved_0   :  2;
        unsigned int component_id :  6;
        unsigned int vendor_id    : 14;
    } reg;
} pvtc_cmn_comp_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int custom_id  : 32;
    } reg;
} pvtc_cmn_custom_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int soft_lock  : 32;
    } reg;
} pvtc_cmn_soft_lock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_lock_status :  1;
        unsigned int hw_lock_status :  1;
        unsigned int reserved_0     : 30;
    } reg;
} pvtc_cmn_lock_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sensor_type :  8;
        unsigned int sensor_num  :  8;
        unsigned int reserved_0  : 16;
    } reg;
} pvtc_g0_cmn_group_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lo         :  8;
        unsigned int hi         :  8;
        unsigned int strobe     :  4;
        unsigned int reserved_0 :  4;
        unsigned int en         :  1;
        unsigned int bypass     :  1;
        unsigned int reserved_1 :  6;
    } reg;
} pvtc_g0_cmn_clk_synth_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdif_disable :  7;
        unsigned int reserved_0   : 25;
    } reg;
} pvtc_g0_cmn_sdif_disable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int busy       :  1;
        unsigned int lock       :  1;
        unsigned int reserved_0 : 30;
    } reg;
} pvtc_g0_cmn_sdif_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdif_cmd   : 32;
    } reg;
} pvtc_g0_cmn_sdif_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst0_data  : 16;
        unsigned int inst0_stype :  1;
        unsigned int inst0_fault :  1;
        unsigned int inst0_done  :  1;
        unsigned int reserved_0  :  1;
        unsigned int inst0_ch    :  4;
        unsigned int reserved_1  :  8;
    } reg;
} pvtc_g0_inst0_sdif_rdata_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst1_data  : 16;
        unsigned int inst1_stype :  1;
        unsigned int inst1_fault :  1;
        unsigned int inst1_done  :  1;
        unsigned int reserved_0  :  1;
        unsigned int inst1_ch    :  4;
        unsigned int reserved_1  :  8;
    } reg;
} pvtc_g0_inst1_sdif_rdata_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inst2_data  : 16;
        unsigned int inst2_stype :  1;
        unsigned int inst2_fault :  1;
        unsigned int inst2_done  :  1;
        unsigned int reserved_0  :  1;
        unsigned int inst2_ch    :  4;
        unsigned int reserved_1  :  8;
    } reg;
} pvtc_g0_inst2_sdif_rdata_t;

#endif
