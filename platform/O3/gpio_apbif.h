/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for gpio_apbif
 *
 */

#ifndef __GPIO_APBIF_REGIF_H__
#define __GPIO_APBIF_REGIF_H__

#define GPIO_APBIF_VERSION_HEAD                   0x0000
#define GPIO_APBIF_GPIO_SWPORTA_DR_L              0x0004
#define GPIO_APBIF_GPIO_SWPORTA_DR_L_GPIO_SWPORTA_DR_L_SHIFT      0
#define GPIO_APBIF_GPIO_SWPORTA_DR_L_GPIO_SWPORTA_DR_L_MASK       0x0000ffff
#define GPIO_APBIF_GPIO_SWPORTA_DR_H              0x0008
#define GPIO_APBIF_GPIO_SWPORTA_DR_H_GPIO_SWPORTA_DR_H_SHIFT      0
#define GPIO_APBIF_GPIO_SWPORTA_DR_H_GPIO_SWPORTA_DR_H_MASK       0x0000ffff
#define GPIO_APBIF_GPIO_SWPORTA_DDR_L             0x000c
#define GPIO_APBIF_GPIO_SWPORTA_DDR_L_GPIO_SWPORTA_DDR_L_SHIFT    0
#define GPIO_APBIF_GPIO_SWPORTA_DDR_L_GPIO_SWPORTA_DDR_L_MASK     0x0000ffff
#define GPIO_APBIF_GPIO_SWPORTA_DDR_H             0x0010
#define GPIO_APBIF_GPIO_SWPORTA_DDR_H_GPIO_SWPORTA_DDR_H_SHIFT    0
#define GPIO_APBIF_GPIO_SWPORTA_DDR_H_GPIO_SWPORTA_DDR_H_MASK     0x0000ffff
#define GPIO_APBIF_GPIO_INTEN_L                   0x0014
#define GPIO_APBIF_GPIO_INTEN_L_GPIO_INTEN_L_SHIFT                0
#define GPIO_APBIF_GPIO_INTEN_L_GPIO_INTEN_L_MASK                 0x0000ffff
#define GPIO_APBIF_GPIO_INTEN_H                   0x0018
#define GPIO_APBIF_GPIO_INTEN_H_GPIO_INTEN_H_SHIFT                0
#define GPIO_APBIF_GPIO_INTEN_H_GPIO_INTEN_H_MASK                 0x0000ffff
#define GPIO_APBIF_GPIO_INTMASK_L                 0x001c
#define GPIO_APBIF_GPIO_INTMASK_L_GPIO_INTMASK_L_SHIFT            0
#define GPIO_APBIF_GPIO_INTMASK_L_GPIO_INTMASK_L_MASK             0x0000ffff
#define GPIO_APBIF_GPIO_INTMASK_H                 0x0020
#define GPIO_APBIF_GPIO_INTMASK_H_GPIO_INTMASK_H_SHIFT            0
#define GPIO_APBIF_GPIO_INTMASK_H_GPIO_INTMASK_H_MASK             0x0000ffff
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_L           0x0024
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_L_GPIO_INTTYPE_LEVEL_L_SHIFT 0
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_L_GPIO_INTTYPE_LEVEL_L_MASK  0x0000ffff
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_H           0x0028
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_H_GPIO_INTTYPE_LEVEL_H_SHIFT 0
#define GPIO_APBIF_GPIO_INTTYPE_LEVEL_H_GPIO_INTTYPE_LEVEL_H_MASK  0x0000ffff
#define GPIO_APBIF_GPIO_INT_POLARITY_L            0x002c
#define GPIO_APBIF_GPIO_INT_POLARITY_L_GPIO_INT_POLARITY_L_SHIFT  0
#define GPIO_APBIF_GPIO_INT_POLARITY_L_GPIO_INT_POLARITY_L_MASK   0x0000ffff
#define GPIO_APBIF_GPIO_INT_POLARITY_H            0x0030
#define GPIO_APBIF_GPIO_INT_POLARITY_H_GPIO_INT_POLARITY_H_SHIFT  0
#define GPIO_APBIF_GPIO_INT_POLARITY_H_GPIO_INT_POLARITY_H_MASK   0x0000ffff
#define GPIO_APBIF_GPIO_INTSTATUS                 0x0034
#define GPIO_APBIF_GPIO_RAW_INTSTATUS             0x0038
#define GPIO_APBIF_GPIO_DEBOUNCE_L                0x003c
#define GPIO_APBIF_GPIO_DEBOUNCE_L_GPIO_DEBOUNCE_L_SHIFT          0
#define GPIO_APBIF_GPIO_DEBOUNCE_L_GPIO_DEBOUNCE_L_MASK           0x0000ffff
#define GPIO_APBIF_GPIO_DEBOUNCE_H                0x0040
#define GPIO_APBIF_GPIO_DEBOUNCE_H_GPIO_DEBOUNCE_H_SHIFT          0
#define GPIO_APBIF_GPIO_DEBOUNCE_H_GPIO_DEBOUNCE_H_MASK           0x0000ffff
#define GPIO_APBIF_GPIO_PORTA_EOI                 0x0044
#define GPIO_APBIF_GPIO_PORTA_EOI_GPIO_PORTA_EOI_SHIFT            0
#define GPIO_APBIF_GPIO_EXT_PORTA                 0x0048
#define GPIO_APBIF_GPIO_LS_SYNC                   0x004c
#define GPIO_APBIF_GPIO_LS_SYNC_GPIO_LS_SYNC_SHIFT                0
#define GPIO_APBIF_GPIO_LS_SYNC_GPIO_LS_SYNC_MASK                 0x00000001
#define GPIO_APBIF_GPIO_ID_CODE                   0x0050
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_L            0x0054
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_L_GPIO_INT_BOTHEDGE_L_SHIFT  0
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_L_GPIO_INT_BOTHEDGE_L_MASK   0x0000ffff
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_H            0x0058
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_H_GPIO_INT_BOTHEDGE_H_SHIFT  0
#define GPIO_APBIF_GPIO_INT_BOTHEDGE_H_GPIO_INT_BOTHEDGE_H_MASK   0x0000ffff
#define GPIO_APBIF_GPIO_VER_ID_CODE               0x005c
#define GPIO_APBIF_GPIO_CONFIG_REG2               0x0060
#define GPIO_APBIF_GPIO_CONFIG_REG1               0x0064
#define GPIO_APBIF_VERSION_TAIL                   0x007c

typedef union {
    unsigned int val;
    struct {
        unsigned int version_head : 32;
    } reg;
} gpio_apbif_version_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_swporta_dr_l : 16;
        unsigned int _bm_              : 16;
    } reg;
} gpio_apbif_gpio_swporta_dr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_swporta_dr_h : 16;
        unsigned int _bm_              : 16;
    } reg;
} gpio_apbif_gpio_swporta_dr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_swporta_ddr_l : 16;
        unsigned int _bm_               : 16;
    } reg;
} gpio_apbif_gpio_swporta_ddr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_swporta_ddr_h : 16;
        unsigned int _bm_               : 16;
    } reg;
} gpio_apbif_gpio_swporta_ddr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_inten_l : 16;
        unsigned int _bm_         : 16;
    } reg;
} gpio_apbif_gpio_inten_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_inten_h : 16;
        unsigned int _bm_         : 16;
    } reg;
} gpio_apbif_gpio_inten_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_intmask_l : 16;
        unsigned int _bm_           : 16;
    } reg;
} gpio_apbif_gpio_intmask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_intmask_h : 16;
        unsigned int _bm_           : 16;
    } reg;
} gpio_apbif_gpio_intmask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_inttype_level_l : 16;
        unsigned int _bm_                 : 16;
    } reg;
} gpio_apbif_gpio_inttype_level_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_inttype_level_h : 16;
        unsigned int _bm_                 : 16;
    } reg;
} gpio_apbif_gpio_inttype_level_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_int_polarity_l : 16;
        unsigned int _bm_                : 16;
    } reg;
} gpio_apbif_gpio_int_polarity_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_int_polarity_h : 16;
        unsigned int _bm_                : 16;
    } reg;
} gpio_apbif_gpio_int_polarity_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_intstatus : 32;
    } reg;
} gpio_apbif_gpio_intstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_raw_intstatus : 32;
    } reg;
} gpio_apbif_gpio_raw_intstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_debounce_l : 16;
        unsigned int _bm_            : 16;
    } reg;
} gpio_apbif_gpio_debounce_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_debounce_h : 16;
        unsigned int _bm_            : 16;
    } reg;
} gpio_apbif_gpio_debounce_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_porta_eoi : 32;
    } reg;
} gpio_apbif_gpio_porta_eoi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_ext_porta : 32;
    } reg;
} gpio_apbif_gpio_ext_porta_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_ls_sync :  1;
        unsigned int reserved_0   : 15;
        unsigned int _bm_         : 16;
    } reg;
} gpio_apbif_gpio_ls_sync_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} gpio_apbif_gpio_id_code_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_int_bothedge_l : 16;
        unsigned int _bm_                : 16;
    } reg;
} gpio_apbif_gpio_int_bothedge_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpio_int_bothedge_h : 16;
        unsigned int _bm_                : 16;
    } reg;
} gpio_apbif_gpio_int_bothedge_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} gpio_apbif_gpio_ver_id_code_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      :  5;
        unsigned int rov_1      :  5;
        unsigned int rov_2      :  5;
        unsigned int rov_3      :  5;
        unsigned int reserved_0 : 12;
    } reg;
} gpio_apbif_gpio_config_reg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      :  2;
        unsigned int rov_1      :  2;
        unsigned int rov_2      :  1;
        unsigned int rov_3      :  1;
        unsigned int rov_4      :  1;
        unsigned int rov_5      :  1;
        unsigned int rov_6      :  1;
        unsigned int rov_7      :  1;
        unsigned int rov_8      :  1;
        unsigned int rov_9      :  1;
        unsigned int rov_10     :  1;
        unsigned int rov_11     :  1;
        unsigned int rov_12     :  1;
        unsigned int rov_13     :  1;
        unsigned int rov_14     :  5;
        unsigned int rov_15     :  1;
        unsigned int reserved_0 : 10;
    } reg;
} gpio_apbif_gpio_config_reg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int version_tail : 32;
    } reg;
} gpio_apbif_version_tail_t;

#endif
