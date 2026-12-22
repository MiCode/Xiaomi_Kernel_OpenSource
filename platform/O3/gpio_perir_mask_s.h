/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for gpio_perir_mask_s
 *
 */

#ifndef __GPIO_PERIR_MASK_S_REGIF_H__
#define __GPIO_PERIR_MASK_S_REGIF_H__

#define GPIO_PERIR_MASK_S_GPIO_ACPU0_MASK_S                               0x0000
#define GPIO_PERIR_MASK_S_GPIO_ACPU0_MASK_S_GPIO_ACPU0_MASK_S_SHIFT                          0
#define GPIO_PERIR_MASK_S_GPIO_ACPU0_MASK_S_GPIO_ACPU0_MASK_S_MASK                           0x00000003
#define GPIO_PERIR_MASK_S_GPIO_ACPU1_MASK_S                               0x0004
#define GPIO_PERIR_MASK_S_GPIO_ACPU1_MASK_S_GPIO_ACPU1_MASK_S_SHIFT                          0
#define GPIO_PERIR_MASK_S_GPIO_ACPU1_MASK_S_GPIO_ACPU1_MASK_S_MASK                           0x00000003
#define GPIO_PERIR_MASK_S_GPIO_SH_MASK_S                                  0x0008
#define GPIO_PERIR_MASK_S_GPIO_SH_MASK_S_GPIO_SH_MASK_S_SHIFT                                0
#define GPIO_PERIR_MASK_S_GPIO_SH_MASK_S_GPIO_SH_MASK_S_MASK                                 0x00000003
#define GPIO_PERIR_MASK_S_GPIO_LPMCU_MASK_S                               0x000c
#define GPIO_PERIR_MASK_S_GPIO_LPMCU_MASK_S_GPIO_LPMCU_MASK_S_SHIFT                          0
#define GPIO_PERIR_MASK_S_GPIO_LPMCU_MASK_S_GPIO_LPMCU_MASK_S_MASK                           0x00000003
#define GPIO_PERIR_MASK_S_GPIO_WKUP_MASK_S                                0x0010
#define GPIO_PERIR_MASK_S_GPIO_WKUP_MASK_S_GPIO_WKUP_MASK_S_SHIFT                            0
#define GPIO_PERIR_MASK_S_GPIO_WKUP_MASK_S_GPIO_WKUP_MASK_S_MASK                             0x00000003
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_0_ACPU_STAT                  0x0014
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_0_ACPU_STAT_INTR_PERIR_GPIO_SE_0_ACPU_STAT_SHIFT 0
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_0_ACPU_STAT_INTR_PERIR_GPIO_SE_0_ACPU_STAT_MASK  0x00000003
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_1_ACPU_STAT                  0x0018
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_1_ACPU_STAT_INTR_PERIR_GPIO_SE_1_ACPU_STAT_SHIFT 0
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_1_ACPU_STAT_INTR_PERIR_GPIO_SE_1_ACPU_STAT_MASK  0x00000003
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_SH_STAT                      0x001c
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_SH_STAT_INTR_PERIR_GPIO_SE_SH_STAT_SHIFT        0
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_SH_STAT_INTR_PERIR_GPIO_SE_SH_STAT_MASK         0x00000003
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_LPMCU_STAT                   0x0020
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_LPMCU_STAT_INTR_PERIR_GPIO_SE_LPMCU_STAT_SHIFT  0
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_LPMCU_STAT_INTR_PERIR_GPIO_SE_LPMCU_STAT_MASK   0x00000003
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_WKUP_STAT                    0x0024
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_WKUP_STAT_INTR_PERIR_GPIO_SE_WKUP_STAT_SHIFT    0
#define GPIO_PERIR_MASK_S_INTR_PERIR_GPIO_SE_WKUP_STAT_INTR_PERIR_GPIO_SE_WKUP_STAT_MASK     0x00000003

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_acpu0_mask_s :  2;
        unsigned int reserved_0        : 14;
        unsigned int _bm_              : 16;
    } reg;
} gpio_perir_mask_s_gpio_acpu0_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_acpu1_mask_s :  2;
        unsigned int reserved_0        : 14;
        unsigned int _bm_              : 16;
    } reg;
} gpio_perir_mask_s_gpio_acpu1_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_sh_mask_s :  2;
        unsigned int reserved_0     : 14;
        unsigned int _bm_           : 16;
    } reg;
} gpio_perir_mask_s_gpio_sh_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_lpmcu_mask_s :  2;
        unsigned int reserved_0        : 14;
        unsigned int _bm_              : 16;
    } reg;
} gpio_perir_mask_s_gpio_lpmcu_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_wkup_mask_s :  2;
        unsigned int reserved_0       : 14;
        unsigned int _bm_             : 16;
    } reg;
} gpio_perir_mask_s_gpio_wkup_mask_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_perir_gpio_se_0_acpu_stat :  2;
        unsigned int reserved_0                     : 30;
    } reg;
} gpio_perir_mask_s_intr_perir_gpio_se_0_acpu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_perir_gpio_se_1_acpu_stat :  2;
        unsigned int reserved_0                     : 30;
    } reg;
} gpio_perir_mask_s_intr_perir_gpio_se_1_acpu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_perir_gpio_se_sh_stat :  2;
        unsigned int reserved_0                 : 30;
    } reg;
} gpio_perir_mask_s_intr_perir_gpio_se_sh_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_perir_gpio_se_lpmcu_stat :  2;
        unsigned int reserved_0                    : 30;
    } reg;
} gpio_perir_mask_s_intr_perir_gpio_se_lpmcu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_perir_gpio_se_wkup_stat :  2;
        unsigned int reserved_0                   : 30;
    } reg;
} gpio_perir_mask_s_intr_perir_gpio_se_wkup_stat_t;

#endif
