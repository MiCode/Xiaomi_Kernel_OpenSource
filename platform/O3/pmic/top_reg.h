/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for top_reg
 *
 */

#ifndef __TOP_REG_REGIF_H__
#define __TOP_REG_REGIF_H__

#define TOP_REG_SPMI_INT1LVL_1_INT_RAW           0x1400
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TL_LP_IN_DLY_ERR_RAW_SHIFT      0
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TL_VROPT_ERR_RAW_SHIFT          1
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TX_CMD_ERR_RAW_SHIFT            2
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_96US_ERR_RAW_SHIFT              3
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TL_CMD_ERR_RAW_SHIFT            4
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TL_CMD_DB_RAW_SHIFT             5
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_TL_SVROPT_ERR_RAW_SHIFT         6
#define TOP_REG_SPMI_INT1LVL_1_INT_RAW_SPMI_INT_SR_CMD_ERR_RAW_SHIFT            7
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE         0x1401
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TL_LP_IN_DLY_ERR_RAW_SHIFT    0
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TL_VROPT_ERR_RAW_SHIFT        1
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TX_CMD_ERR_RAW_SHIFT          2
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_96US_ERR_RAW_SHIFT            3
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TL_CMD_ERR_RAW_SHIFT          4
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TL_CMD_DB_RAW_SHIFT           5
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_TL_SVROPT_ERR_RAW_SHIFT       6
#define TOP_REG_SPMI_INT1LVL_1_INT_FORCE_SPMI_INT_SR_CMD_ERR_RAW_SHIFT          7
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK          0x1402
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_LP_IN_DLY_ERR_MASK_SHIFT    0
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_LP_IN_DLY_ERR_MASK_MASK     0x00000001
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_VROPT_ERR_MASK_SHIFT        1
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_VROPT_ERR_MASK_MASK         0x00000002
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TX_CMD_ERR_MASK_SHIFT          2
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TX_CMD_ERR_MASK_MASK           0x00000004
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_96US_ERR_MASK_SHIFT            3
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_96US_ERR_MASK_MASK             0x00000008
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_CMD_ERR_MASK_SHIFT          4
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_CMD_ERR_MASK_MASK           0x00000010
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_CMD_DB_MASK_SHIFT           5
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_CMD_DB_MASK_MASK            0x00000020
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_SVROPT_ERR_MASK_SHIFT       6
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_TL_SVROPT_ERR_MASK_MASK        0x00000040
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_SR_CMD_ERR_MASK_SHIFT          7
#define TOP_REG_SPMI_INT1LVL_1_INT_MASK_SPMI_INT_SR_CMD_ERR_MASK_MASK           0x00000080
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS        0x1403
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_LP_IN_DLY_ERR_STATUS_SHIFT 0
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_LP_IN_DLY_ERR_STATUS_MASK  0x00000001
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_VROPT_ERR_STATUS_SHIFT    1
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_VROPT_ERR_STATUS_MASK     0x00000002
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TX_CMD_ERR_STATUS_SHIFT      2
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TX_CMD_ERR_STATUS_MASK       0x00000004
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_96US_ERR_STATUS_SHIFT        3
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_96US_ERR_STATUS_MASK         0x00000008
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_CMD_ERR_STATUS_SHIFT      4
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_CMD_ERR_STATUS_MASK       0x00000010
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_CMD_DB_STATUS_SHIFT       5
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_CMD_DB_STATUS_MASK        0x00000020
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_SVROPT_ERR_STATUS_SHIFT   6
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_TL_SVROPT_ERR_STATUS_MASK    0x00000040
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_SR_CMD_ERR_STATUS_SHIFT      7
#define TOP_REG_SPMI_INT1LVL_1_INT_STATUS_SPMI_INT_SR_CMD_ERR_STATUS_MASK       0x00000080
#define TOP_REG_SPMI_INT1LVL_2_INT_RAW           0x1404
#define TOP_REG_SPMI_INT1LVL_2_INT_RAW_SPMI_INT_SR_BIT6_CMD_ERR_RAW_SHIFT       0
#define TOP_REG_SPMI_INT1LVL_2_INT_RAW_SPMI_INT_SVR_96US_RAW_SHIFT              1
#define TOP_REG_SPMI_INT1LVL_2_INT_RAW_TOPREG_AD_ERR_INT_RAW_SHIFT              2
#define TOP_REG_SPMI_INT1LVL_2_INT_FORCE         0x1405
#define TOP_REG_SPMI_INT1LVL_2_INT_FORCE_SPMI_INT_SR_BIT6_CMD_ERR_RAW_SHIFT     0
#define TOP_REG_SPMI_INT1LVL_2_INT_FORCE_SPMI_INT_SVR_96US_RAW_SHIFT            1
#define TOP_REG_SPMI_INT1LVL_2_INT_FORCE_TOPREG_AD_ERR_INT_RAW_SHIFT            2
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK          0x1406
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_SPMI_INT_SR_BIT6_CMD_ERR_MASK_SHIFT     0
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_SPMI_INT_SR_BIT6_CMD_ERR_MASK_MASK      0x00000001
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_SPMI_INT_SVR_96US_MASK_SHIFT            1
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_SPMI_INT_SVR_96US_MASK_MASK             0x00000002
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_TOPREG_AD_ERR_INT_MASK_SHIFT            2
#define TOP_REG_SPMI_INT1LVL_2_INT_MASK_TOPREG_AD_ERR_INT_MASK_MASK             0x00000004
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS        0x1407
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_SPMI_INT_SR_BIT6_CMD_ERR_STATUS_SHIFT 0
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_SPMI_INT_SR_BIT6_CMD_ERR_STATUS_MASK  0x00000001
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_SPMI_INT_SVR_96US_STATUS_SHIFT        1
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_SPMI_INT_SVR_96US_STATUS_MASK         0x00000002
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_TOPREG_AD_ERR_INT_STATUS_SHIFT        2
#define TOP_REG_SPMI_INT1LVL_2_INT_STATUS_TOPREG_AD_ERR_INT_STATUS_MASK         0x00000004
#define TOP_REG_SPMI_INT2LVL_1_INT_STATUS        0x1408
#define TOP_REG_SPMI_INT2LVL_1_INT_STATUS_SPMI_INT1LVL_I1_STATUS_SHIFT          0
#define TOP_REG_SPMI_INT2LVL_1_INT_STATUS_SPMI_INT1LVL_I1_STATUS_MASK           0x00000001
#define TOP_REG_SPMI_INT2LVL_1_INT_STATUS_SPMI_INT1LVL_I2_STATUS_SHIFT          1
#define TOP_REG_SPMI_INT2LVL_1_INT_STATUS_SPMI_INT1LVL_I2_STATUS_MASK           0x00000002
#define TOP_REG_PMIC_INT3LVL_INT_STATUS          0x1409
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_OTPCTRL_TOPREG_STATUS_SHIFT        0
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_OTPCTRL_TOPREG_STATUS_MASK         0x00000001
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_AUXADC_TOPREG_STATUS_SHIFT         1
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_AUXADC_TOPREG_STATUS_MASK          0x00000002
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_COUL1CTRL_TOPREG_STATUS_SHIFT      2
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_COUL1CTRL_TOPREG_STATUS_MASK       0x00000004
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_COUL2CTRL_TOPREG_STATUS_SHIFT      3
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_COUL2CTRL_TOPREG_STATUS_MASK       0x00000008
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_VRCTRL_TOPREG_STATUS_SHIFT         4
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_VRCTRL_TOPREG_STATUS_MASK          0x00000010
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_PCTRL_TOPREG_STATUS_SHIFT          5
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_PCTRL_TOPREG_STATUS_MASK           0x00000020
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_RTCCTRL_TOPREG_STATUS_SHIFT        6
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_RTCCTRL_TOPREG_STATUS_MASK         0x00000040
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_SPMI_TOPREG_STATUS_SHIFT           7
#define TOP_REG_PMIC_INT3LVL_INT_STATUS_INTR_SPMI_TOPREG_STATUS_MASK            0x00000080
#define TOP_REG_TOPREG_RESERVED1                 0x1450
#define TOP_REG_TOPREG_RESERVED2                 0x1451
#define TOP_REG_TOPREG_RESERVED3                 0x1452
#define TOP_REG_TOPREG_RESERVED4                 0x1453
#define TOP_REG_TOPREG_RESERVED5                 0x1454
#define TOP_REG_TOPREG_RESERVED6                 0x1455
#define TOP_REG_TOPREG_RESERVED7                 0x1456
#define TOP_REG_TOPREG_RESERVED8                 0x1457
#define TOP_REG_TOPREG_RESERVED9                 0x1458
#define TOP_REG_TOPREG_RESERVED10                0x1459
#define TOP_REG_TOPREG_RESERVED11                0x145a
#define TOP_REG_TOPREG_RESERVED12                0x145b
#define TOP_REG_TOPREG_RESERVED13                0x145c
#define TOP_REG_TOPREG_RESERVED14                0x145d
#define TOP_REG_TOPREG_RESERVED15                0x145e
#define TOP_REG_TOPREG_RESERVED16                0x145f
#define TOP_REG_TOPREG_RESERVED17                0x1460
#define TOP_REG_TOPREG_RESERVED18                0x1461
#define TOP_REG_TOPREG_RESERVED19                0x1462
#define TOP_REG_TOPREG_RESERVED20                0x1463
#define TOP_REG_TOPREG_RESERVED21                0x1464
#define TOP_REG_TOPREG_RESERVED22                0x1465
#define TOP_REG_TOPREG_RESERVED23                0x1466
#define TOP_REG_TOPREG_RESERVED24                0x1467
#define TOP_REG_TOPREG_RESERVED25                0x1468
#define TOP_REG_TOPREG_RESERVED26                0x1469
#define TOP_REG_TOPREG_RESERVED27                0x146a
#define TOP_REG_TOPREG_RESERVED28                0x146b
#define TOP_REG_TOPREG_RESERVED29                0x146c
#define TOP_REG_TOPREG_RESERVED30                0x146d

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_tl_lp_in_dly_err_raw :  1;
        unsigned int spmi_int_tl_vropt_err_raw     :  1;
        unsigned int spmi_int_tx_cmd_err_raw       :  1;
        unsigned int spmi_int_96us_err_raw         :  1;
        unsigned int spmi_int_tl_cmd_err_raw       :  1;
        unsigned int spmi_int_tl_cmd_db_raw        :  1;
        unsigned int spmi_int_tl_svropt_err_raw    :  1;
        unsigned int spmi_int_sr_cmd_err_raw       :  1;
    } reg;
} top_reg_spmi_int1lvl_1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_tl_lp_in_dly_err_raw :  1;
        unsigned int spmi_int_tl_vropt_err_raw     :  1;
        unsigned int spmi_int_tx_cmd_err_raw       :  1;
        unsigned int spmi_int_96us_err_raw         :  1;
        unsigned int spmi_int_tl_cmd_err_raw       :  1;
        unsigned int spmi_int_tl_cmd_db_raw        :  1;
        unsigned int spmi_int_tl_svropt_err_raw    :  1;
        unsigned int spmi_int_sr_cmd_err_raw       :  1;
    } reg;
} top_reg_spmi_int1lvl_1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_tl_lp_in_dly_err_mask :  1;
        unsigned int spmi_int_tl_vropt_err_mask     :  1;
        unsigned int spmi_int_tx_cmd_err_mask       :  1;
        unsigned int spmi_int_96us_err_mask         :  1;
        unsigned int spmi_int_tl_cmd_err_mask       :  1;
        unsigned int spmi_int_tl_cmd_db_mask        :  1;
        unsigned int spmi_int_tl_svropt_err_mask    :  1;
        unsigned int spmi_int_sr_cmd_err_mask       :  1;
    } reg;
} top_reg_spmi_int1lvl_1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_tl_lp_in_dly_err_status :  1;
        unsigned int spmi_int_tl_vropt_err_status     :  1;
        unsigned int spmi_int_tx_cmd_err_status       :  1;
        unsigned int spmi_int_96us_err_status         :  1;
        unsigned int spmi_int_tl_cmd_err_status       :  1;
        unsigned int spmi_int_tl_cmd_db_status        :  1;
        unsigned int spmi_int_tl_svropt_err_status    :  1;
        unsigned int spmi_int_sr_cmd_err_status       :  1;
    } reg;
} top_reg_spmi_int1lvl_1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_sr_bit6_cmd_err_raw :  1;
        unsigned int spmi_int_svr_96us_raw        :  1;
        unsigned int topreg_ad_err_int_raw        :  1;
        unsigned int reserved_0                   :  5;
    } reg;
} top_reg_spmi_int1lvl_2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_sr_bit6_cmd_err_raw :  1;
        unsigned int spmi_int_svr_96us_raw        :  1;
        unsigned int topreg_ad_err_int_raw        :  1;
        unsigned int reserved_0                   :  5;
    } reg;
} top_reg_spmi_int1lvl_2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_sr_bit6_cmd_err_mask :  1;
        unsigned int spmi_int_svr_96us_mask        :  1;
        unsigned int topreg_ad_err_int_mask        :  1;
        unsigned int reserved_0                    :  5;
    } reg;
} top_reg_spmi_int1lvl_2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int_sr_bit6_cmd_err_status :  1;
        unsigned int spmi_int_svr_96us_status        :  1;
        unsigned int topreg_ad_err_int_status        :  1;
        unsigned int reserved_0                      :  5;
    } reg;
} top_reg_spmi_int1lvl_2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spmi_int1lvl_i1_status :  1;
        unsigned int spmi_int1lvl_i2_status :  1;
        unsigned int reserved_0             :  6;
    } reg;
} top_reg_spmi_int2lvl_1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_otpctrl_topreg_status   :  1;
        unsigned int intr_auxadc_topreg_status    :  1;
        unsigned int intr_coul1ctrl_topreg_status :  1;
        unsigned int intr_coul2ctrl_topreg_status :  1;
        unsigned int intr_vrctrl_topreg_status    :  1;
        unsigned int intr_pctrl_topreg_status     :  1;
        unsigned int intr_rtcctrl_topreg_status   :  1;
        unsigned int intr_spmi_topreg_status      :  1;
    } reg;
} top_reg_pmic_int3lvl_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved1 :  8;
    } reg;
} top_reg_topreg_reserved1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved2 :  8;
    } reg;
} top_reg_topreg_reserved2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved3 :  8;
    } reg;
} top_reg_topreg_reserved3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved4 :  8;
    } reg;
} top_reg_topreg_reserved4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved5 :  8;
    } reg;
} top_reg_topreg_reserved5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved6 :  8;
    } reg;
} top_reg_topreg_reserved6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved7 :  8;
    } reg;
} top_reg_topreg_reserved7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved8 :  8;
    } reg;
} top_reg_topreg_reserved8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved9 :  8;
    } reg;
} top_reg_topreg_reserved9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved10 :  8;
    } reg;
} top_reg_topreg_reserved10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved11 :  8;
    } reg;
} top_reg_topreg_reserved11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved12 :  8;
    } reg;
} top_reg_topreg_reserved12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved13 :  8;
    } reg;
} top_reg_topreg_reserved13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved14 :  8;
    } reg;
} top_reg_topreg_reserved14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved15 :  8;
    } reg;
} top_reg_topreg_reserved15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved16 :  8;
    } reg;
} top_reg_topreg_reserved16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved17 :  8;
    } reg;
} top_reg_topreg_reserved17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved18 :  8;
    } reg;
} top_reg_topreg_reserved18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved19 :  8;
    } reg;
} top_reg_topreg_reserved19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved20 :  8;
    } reg;
} top_reg_topreg_reserved20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved21 :  8;
    } reg;
} top_reg_topreg_reserved21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved22 :  8;
    } reg;
} top_reg_topreg_reserved22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved23 :  8;
    } reg;
} top_reg_topreg_reserved23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved24 :  8;
    } reg;
} top_reg_topreg_reserved24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved25 :  8;
    } reg;
} top_reg_topreg_reserved25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved26 :  8;
    } reg;
} top_reg_topreg_reserved26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved27 :  8;
    } reg;
} top_reg_topreg_reserved27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved28 :  8;
    } reg;
} top_reg_topreg_reserved28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved29 :  8;
    } reg;
} top_reg_topreg_reserved29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int topreg_reserved30 :  8;
    } reg;
} top_reg_topreg_reserved30_t;

#endif
