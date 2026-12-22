/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for gpio_hss2_1_mask_ns
 *
 */

#ifndef __GPIO_HSS2_1_MASK_NS_REGIF_H__
#define __GPIO_HSS2_1_MASK_NS_REGIF_H__

#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU0_MASK_NS_0                     0x0000
#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU0_MASK_NS_0_GPIO_ACPU0_MASK_NS_0_SHIFT  0
#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU0_MASK_NS_0_GPIO_ACPU0_MASK_NS_0_MASK   0x00000fff
#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU1_MASK_NS_0                     0x0004
#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU1_MASK_NS_0_GPIO_ACPU1_MASK_NS_0_SHIFT  0
#define GPIO_HSS2_1_MASK_NS_GPIO_ACPU1_MASK_NS_0_GPIO_ACPU1_MASK_NS_0_MASK   0x00000fff
#define GPIO_HSS2_1_MASK_NS_GPIO_SH_MASK_NS_0                        0x0008
#define GPIO_HSS2_1_MASK_NS_GPIO_SH_MASK_NS_0_GPIO_SH_MASK_NS_0_SHIFT        0
#define GPIO_HSS2_1_MASK_NS_GPIO_SH_MASK_NS_0_GPIO_SH_MASK_NS_0_MASK         0x00000fff
#define GPIO_HSS2_1_MASK_NS_GPIO_ISP_MASK_NS_0                       0x000c
#define GPIO_HSS2_1_MASK_NS_GPIO_ISP_MASK_NS_0_GPIO_ISP_MASK_NS_0_SHIFT      0
#define GPIO_HSS2_1_MASK_NS_GPIO_ISP_MASK_NS_0_GPIO_ISP_MASK_NS_0_MASK       0x00000fff
#define GPIO_HSS2_1_MASK_NS_GPIO_LPMCU_MASK_NS_0                     0x0010
#define GPIO_HSS2_1_MASK_NS_GPIO_LPMCU_MASK_NS_0_GPIO_LPMCU_MASK_NS_0_SHIFT  0
#define GPIO_HSS2_1_MASK_NS_GPIO_LPMCU_MASK_NS_0_GPIO_LPMCU_MASK_NS_0_MASK   0x00000fff
#define GPIO_HSS2_1_MASK_NS_GPIO_WKUP_MASK_NS_0                      0x0014
#define GPIO_HSS2_1_MASK_NS_GPIO_WKUP_MASK_NS_0_GPIO_WKUP_MASK_NS_0_SHIFT    0
#define GPIO_HSS2_1_MASK_NS_GPIO_WKUP_MASK_NS_0_GPIO_WKUP_MASK_NS_0_MASK     0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_0_ACPU_STAT                    0x0018
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_0_ACPU_STAT_INTR_GPIO_0_ACPU_STAT_SHIFT 0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_0_ACPU_STAT_INTR_GPIO_0_ACPU_STAT_MASK  0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_1_ACPU_STAT                    0x001c
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_1_ACPU_STAT_INTR_GPIO_1_ACPU_STAT_SHIFT 0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_1_ACPU_STAT_INTR_GPIO_1_ACPU_STAT_MASK  0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_SH_STAT                        0x0020
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_SH_STAT_INTR_GPIO_SH_STAT_SHIFT        0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_SH_STAT_INTR_GPIO_SH_STAT_MASK         0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_ISP_STAT                       0x0024
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_ISP_STAT_INTR_GPIO_ISP_STAT_SHIFT      0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_ISP_STAT_INTR_GPIO_ISP_STAT_MASK       0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_LPMCU_STAT                     0x0028
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_LPMCU_STAT_INTR_GPIO_LPMCU_STAT_SHIFT  0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_LPMCU_STAT_INTR_GPIO_LPMCU_STAT_MASK   0x00000fff
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_WKUP_STAT                      0x002c
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_WKUP_STAT_INTR_GPIO_WKUP_STAT_SHIFT    0
#define GPIO_HSS2_1_MASK_NS_INTR_GPIO_WKUP_STAT_INTR_GPIO_WKUP_STAT_MASK     0x00000fff

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_acpu0_mask_ns_0 : 12;
        unsigned int reserved_0           :  4;
        unsigned int _bm_                 : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_acpu0_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_acpu1_mask_ns_0 : 12;
        unsigned int reserved_0           :  4;
        unsigned int _bm_                 : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_acpu1_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_sh_mask_ns_0 : 12;
        unsigned int reserved_0        :  4;
        unsigned int _bm_              : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_sh_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_isp_mask_ns_0 : 12;
        unsigned int reserved_0         :  4;
        unsigned int _bm_               : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_isp_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_lpmcu_mask_ns_0 : 12;
        unsigned int reserved_0           :  4;
        unsigned int _bm_                 : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_lpmcu_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_wkup_mask_ns_0 : 12;
        unsigned int reserved_0          :  4;
        unsigned int _bm_                : 16;
    } reg;
} gpio_hss2_1_mask_ns_gpio_wkup_mask_ns_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_0_acpu_stat : 12;
        unsigned int reserved_0            : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_0_acpu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_1_acpu_stat : 12;
        unsigned int reserved_0            : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_1_acpu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_sh_stat : 12;
        unsigned int reserved_0        : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_sh_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_isp_stat : 12;
        unsigned int reserved_0         : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_isp_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_lpmcu_stat : 12;
        unsigned int reserved_0           : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_lpmcu_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_gpio_wkup_stat : 12;
        unsigned int reserved_0          : 20;
    } reg;
} gpio_hss2_1_mask_ns_intr_gpio_wkup_stat_t;

#endif
