/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_spr
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:26:02
 * author/date  : 2024.8.28/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_SPR_REGIF_H__
#define __DPU_SPR_REGIF_H__

#define DPU_SPR_REG_DEFAULT_NS           0x0000
#define DPU_SPR_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_SPR_RELOAD_EN_NS             0x000c
#define DPU_SPR_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT           0
#define DPU_SPR_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_SPR_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT           1
#define DPU_SPR_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_SPR_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT            2
#define DPU_SPR_RELOAD_EN_NS_SHADOW_READ_EN_MASK             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_SPR_FORCE_PULSE              0x0014
#define DPU_SPR_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_SPR_SPR_EN                   0x0040
#define DPU_SPR_SPR_EN_ENABLE_SHIFT                          0
#define DPU_SPR_SPR_EN_ENABLE_MASK                           0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_SPR_SPR_EOTF_EN              0x0044
#define DPU_SPR_SPR_EOTF_EN_EOTF_EN_SHIFT                    0
#define DPU_SPR_SPR_EOTF_EN_EOTF_EN_MASK                     0x00000001 /* EOTF_EN, RW, 1 bit */
#define DPU_SPR_SPR_OETF_EN              0x0048
#define DPU_SPR_SPR_OETF_EN_OETF_EN_SHIFT                    0
#define DPU_SPR_SPR_OETF_EN_OETF_EN_MASK                     0x00000001 /* OETF_EN, RW, 1 bit */
#define DPU_SPR_SPR_ARRANGEMENT          0x004c
#define DPU_SPR_SPR_ARRANGEMENT_SPR_ARRANGEMENT_SHIFT        0
#define DPU_SPR_SPR_ARRANGEMENT_SPR_ARRANGEMENT_MASK         0x00000007 /* SPR_ARRANGEMENT, RW, 3 bit */
#define DPU_SPR_SPR_FILTER_COEF          0x0050
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_0_SHIFT          0
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_0_MASK           0x000000ff /* SPR_FILTER0_0, RW, 8 bit */
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_1_SHIFT          8
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER0_1_MASK           0x0000ff00 /* SPR_FILTER0_1, RW, 8 bit */
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_0_SHIFT          16
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_0_MASK           0x00ff0000 /* SPR_FILTER1_0, RW, 8 bit */
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_1_SHIFT          24
#define DPU_SPR_SPR_FILTER_COEF_SPR_FILTER1_1_MASK           0xff000000 /* SPR_FILTER1_1, RW, 8 bit */
#define DPU_SPR_UP_BORDERRATIO           0x0054
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_0_SHIFT        0
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_0_MASK         0x000000ff /* U_BORDER_RATIO_0, RW, 8 bit */
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_1_SHIFT        8
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_1_MASK         0x0000ff00 /* U_BORDER_RATIO_1, RW, 8 bit */
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_2_SHIFT        16
#define DPU_SPR_UP_BORDERRATIO_U_BORDER_RATIO_2_MASK         0x00ff0000 /* U_BORDER_RATIO_2, RW, 8 bit */
#define DPU_SPR_DOWN_BORDERRATIO         0x0058
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_0_SHIFT      0
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_0_MASK       0x000000ff /* D_BORDER_RATIO_0, RW, 8 bit */
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_1_SHIFT      8
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_1_MASK       0x0000ff00 /* D_BORDER_RATIO_1, RW, 8 bit */
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_2_SHIFT      16
#define DPU_SPR_DOWN_BORDERRATIO_D_BORDER_RATIO_2_MASK       0x00ff0000 /* D_BORDER_RATIO_2, RW, 8 bit */
#define DPU_SPR_LEFT_BORDERRATIO         0x005c
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_0_SHIFT      0
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_0_MASK       0x000000ff /* L_BORDER_RATIO_0, RW, 8 bit */
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_1_SHIFT      8
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_1_MASK       0x0000ff00 /* L_BORDER_RATIO_1, RW, 8 bit */
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_2_SHIFT      16
#define DPU_SPR_LEFT_BORDERRATIO_L_BORDER_RATIO_2_MASK       0x00ff0000 /* L_BORDER_RATIO_2, RW, 8 bit */
#define DPU_SPR_RIGHT_BORDERRATIO        0x0060
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_0_SHIFT     0
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_0_MASK      0x000000ff /* R_BORDER_RATIO_0, RW, 8 bit */
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_1_SHIFT     8
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_1_MASK      0x0000ff00 /* R_BORDER_RATIO_1, RW, 8 bit */
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_2_SHIFT     16
#define DPU_SPR_RIGHT_BORDERRATIO_R_BORDER_RATIO_2_MASK      0x00ff0000 /* R_BORDER_RATIO_2, RW, 8 bit */
#define DPU_SPR_SPR_IMG_SIZE             0x0180
#define DPU_SPR_SPR_IMG_SIZE_IMG_HEIGHT_SHIFT                0
#define DPU_SPR_SPR_IMG_SIZE_IMG_HEIGHT_MASK                 0x00003fff /* IMG_HEIGHT, RW, 14 bit */
#define DPU_SPR_SPR_IMG_SIZE_IMG_WIDTH_SHIFT                 16
#define DPU_SPR_SPR_IMG_SIZE_IMG_WIDTH_MASK                  0x3fff0000 /* IMG_WIDTH, RW, 14 bit */


/* part 'GAMMA_CURVE_0' declare --> */
#define GAMMA_CURVE_0_BASE_0  0x64
#define GAMMA_CURVE_0_BASE_1  0x68
#define GAMMA_CURVE_0_BASE_2  0x6c
#define GAMMA_CURVE_0_BASE_3  0x70
#define GAMMA_CURVE_0_BASE_4  0x74
#define GAMMA_CURVE_0_BASE_5  0x78
#define GAMMA_CURVE_0_BASE_6  0x7c
#define GAMMA_CURVE_0_BASE_7  0x80
#define GAMMA_CURVE_0_BASE_8  0x84
/* part 'GAMMA_CURVE_0' defines */
#define DPU_SPR_GAMMA_CURVE_0_4(base)         base + 0x00
#define DPU_SPR_GAMMA_CURVE_0_4_ARRAY_GAMMA_CURVE_0_4_SHIFT 0
#define DPU_SPR_GAMMA_CURVE_0_4_ARRAY_GAMMA_CURVE_0_4_MASK  0x00ffffff /* ARRAY_GAMMA_CURVE_0_4, RW, 24 bit */
/* <--- part 'GAMMA_CURVE_0' declare */

/* part 'GAMMA_CURVE_1' declare --> */
#define GAMMA_CURVE_1_BASE_0   0x88
#define GAMMA_CURVE_1_BASE_1   0x8c
#define GAMMA_CURVE_1_BASE_2   0x90
#define GAMMA_CURVE_1_BASE_3   0x94
#define GAMMA_CURVE_1_BASE_4   0x98
#define GAMMA_CURVE_1_BASE_5   0x9c
#define GAMMA_CURVE_1_BASE_6   0xa0
#define GAMMA_CURVE_1_BASE_7   0xa4
#define GAMMA_CURVE_1_BASE_8   0xa8
#define GAMMA_CURVE_1_BASE_9   0xac
#define GAMMA_CURVE_1_BASE_10  0xb0
#define GAMMA_CURVE_1_BASE_11  0xb4
#define GAMMA_CURVE_1_BASE_12  0xb8
#define GAMMA_CURVE_1_BASE_13  0xbc
#define GAMMA_CURVE_1_BASE_14  0xc0
#define GAMMA_CURVE_1_BASE_15  0xc4
#define GAMMA_CURVE_1_BASE_16  0xc8
#define GAMMA_CURVE_1_BASE_17  0xcc
#define GAMMA_CURVE_1_BASE_18  0xd0
#define GAMMA_CURVE_1_BASE_19  0xd4
#define GAMMA_CURVE_1_BASE_20  0xd8
#define GAMMA_CURVE_1_BASE_21  0xdc
#define GAMMA_CURVE_1_BASE_22  0xe0
#define GAMMA_CURVE_1_BASE_23  0xe4
#define GAMMA_CURVE_1_BASE_24  0xe8
#define GAMMA_CURVE_1_BASE_25  0xec
#define GAMMA_CURVE_1_BASE_26  0xf0
#define GAMMA_CURVE_1_BASE_27  0xf4
#define GAMMA_CURVE_1_BASE_28  0xf8
#define GAMMA_CURVE_1_BASE_29  0xfc
#define GAMMA_CURVE_1_BASE_30  0x100
#define GAMMA_CURVE_1_BASE_31  0x104
#define GAMMA_CURVE_1_BASE_32  0x108
#define GAMMA_CURVE_1_BASE_33  0x10c
#define GAMMA_CURVE_1_BASE_34  0x110
#define GAMMA_CURVE_1_BASE_35  0x114
#define GAMMA_CURVE_1_BASE_36  0x118
#define GAMMA_CURVE_1_BASE_37  0x11c
#define GAMMA_CURVE_1_BASE_38  0x120
#define GAMMA_CURVE_1_BASE_39  0x124
#define GAMMA_CURVE_1_BASE_40  0x128
#define GAMMA_CURVE_1_BASE_41  0x12c
#define GAMMA_CURVE_1_BASE_42  0x130
#define GAMMA_CURVE_1_BASE_43  0x134
#define GAMMA_CURVE_1_BASE_44  0x138
#define GAMMA_CURVE_1_BASE_45  0x13c
#define GAMMA_CURVE_1_BASE_46  0x140
#define GAMMA_CURVE_1_BASE_47  0x144
#define GAMMA_CURVE_1_BASE_48  0x148
#define GAMMA_CURVE_1_BASE_49  0x14c
#define GAMMA_CURVE_1_BASE_50  0x150
#define GAMMA_CURVE_1_BASE_51  0x154
#define GAMMA_CURVE_1_BASE_52  0x158
#define GAMMA_CURVE_1_BASE_53  0x15c
#define GAMMA_CURVE_1_BASE_54  0x160
#define GAMMA_CURVE_1_BASE_55  0x164
#define GAMMA_CURVE_1_BASE_56  0x168
#define GAMMA_CURVE_1_BASE_57  0x16c
#define GAMMA_CURVE_1_BASE_58  0x170
#define GAMMA_CURVE_1_BASE_59  0x174
#define GAMMA_CURVE_1_BASE_60  0x178
#define GAMMA_CURVE_1_BASE_61  0x17c
/* part 'GAMMA_CURVE_1' defines */
#define DPU_SPR_GAMMA_CURVE_1_59(base)         base + 0x00
#define DPU_SPR_GAMMA_CURVE_1_59_ARRAY_GAMMA_CURVE_1_59_SHIFT 0
#define DPU_SPR_GAMMA_CURVE_1_59_ARRAY_GAMMA_CURVE_1_59_MASK  0x00ffffff /* ARRAY_GAMMA_CURVE_1_59, RW, 24 bit */
/* <--- part 'GAMMA_CURVE_1' declare */


/**
  * @union       dpu_spr_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_spr_reg_default_ns_t;
/**
  * @union       dpu_spr_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_spr_reload_en_ns_t;
/**
  * @union       dpu_spr_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_spr_force_pulse_t;
/**
  * @union       dpu_spr_spr_en_t
  * @address     0x0040
  * @brief       SPR开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, spr enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_spr_spr_en_t;
/**
  * @union       dpu_spr_spr_eotf_en_t
  * @address     0x0044
  * @brief       SPR_EOTF开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int eotf_en    :  1; /* RW, reset: 0x0, spr eotf enable,与oetf同开同关 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_spr_spr_eotf_en_t;
/**
  * @union       dpu_spr_spr_oetf_en_t
  * @address     0x0048
  * @brief       SPR_OETF开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int oetf_en    :  1; /* RW, reset: 0x0, spr oetf enable，与eotf同开同关 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_spr_spr_oetf_en_t;
/**
  * @union       dpu_spr_spr_arrangement_t
  * @address     0x004c
  * @brief       SPR子像素排列方式
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int spr_arrangement :  3; /* RW, reset: 0x4, spr arrangement */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_spr_spr_arrangement_t;
/**
  * @union       dpu_spr_spr_filter_coef_t
  * @address     0x0050
  * @brief       SPR滤波系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int spr_filter0_0 :  8; /* RW, reset: 0x40, spr p00 filter coef */
        unsigned int spr_filter0_1 :  8; /* RW, reset: 0x40, spr p01 filter coef */
        unsigned int spr_filter1_0 :  8; /* RW, reset: 0x40, spr p10 filter coef */
        unsigned int spr_filter1_1 :  8; /* RW, reset: 0x40, spr p11 filter coef */
    } reg;
} dpu_spr_spr_filter_coef_t;
/**
  * @union       dpu_spr_up_borderratio_t
  * @address     0x0054
  * @brief       上边缘系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int u_border_ratio_0 :  8; /* RW, reset: 0x80, spr up border ratio 0 */
        unsigned int u_border_ratio_1 :  8; /* RW, reset: 0x80, spr up border ratio 1 */
        unsigned int u_border_ratio_2 :  8; /* RW, reset: 0x80, spr up border ratio 2 */
        unsigned int reserved_0       :  8; /* NA, reserved */
    } reg;
} dpu_spr_up_borderratio_t;
/**
  * @union       dpu_spr_down_borderratio_t
  * @address     0x0058
  * @brief       下边缘系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int d_border_ratio_0 :  8; /* RW, reset: 0x80, spr down border ratio 0 */
        unsigned int d_border_ratio_1 :  8; /* RW, reset: 0x80, spr down border ratio 1 */
        unsigned int d_border_ratio_2 :  8; /* RW, reset: 0x80, spr down border ratio 2 */
        unsigned int reserved_0       :  8; /* NA, reserved */
    } reg;
} dpu_spr_down_borderratio_t;
/**
  * @union       dpu_spr_left_borderratio_t
  * @address     0x005c
  * @brief       左边缘系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int l_border_ratio_0 :  8; /* RW, reset: 0x80, spr left border ratio 0 */
        unsigned int l_border_ratio_1 :  8; /* RW, reset: 0x80, spr left border ratio 1 */
        unsigned int l_border_ratio_2 :  8; /* RW, reset: 0x80, spr left border ratio 2 */
        unsigned int reserved_0       :  8; /* NA, reserved */
    } reg;
} dpu_spr_left_borderratio_t;
/**
  * @union       dpu_spr_right_borderratio_t
  * @address     0x0060
  * @brief       右边缘系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int r_border_ratio_0 :  8; /* RW, reset: 0x80, spr right border ratio 0 */
        unsigned int r_border_ratio_1 :  8; /* RW, reset: 0x80, spr right border ratio 1 */
        unsigned int r_border_ratio_2 :  8; /* RW, reset: 0x80, spr right border ratio 2 */
        unsigned int reserved_0       :  8; /* NA, reserved */
    } reg;
} dpu_spr_right_borderratio_t;
/**
  * @union       dpu_spr_spr_img_size_t
  * @address     0x0180
  * @brief       SPR图像高度/宽度
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int img_height : 14; /* RW, reset: 0x0010, spr image hsize */
        unsigned int reserved_0 :  2; /* NA, Reserved */
        unsigned int img_width  : 14; /* RW, reset: 0x0040, spr image vsize */
        unsigned int reserved_1 :  2; /* NA, reserved */
    } reg;
} dpu_spr_spr_img_size_t;

/*part 'GAMMA_CURVE_0' start --> */
/**
  * @union       dpu_spr_gamma_curve_0_0_t
  * @address     0x0064
  * @brief       Gamma曲线0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_gamma_curve_0_0 : 24; /* RW, reset: 0x000000, EOTF/OETF LUT Curve0,num is 9 */
        unsigned int reserved_0            :  8; /* NA, reserved */
    } reg;
} dpu_spr_gamma_curve_0_0_t;
/*<-- part 'GAMMA_CURVE_0' end*/

/*part 'GAMMA_CURVE_1' start --> */
/**
  * @union       dpu_spr_gamma_curve_1_0_t
  * @address     0x0088
  * @brief       Gamma曲线0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_gamma_curve_1_0 : 24; /* RW, reset: 0x004e20, EOTF/OETF LUT Curve1,num is 62 */
        unsigned int reserved_0            :  8; /* NA, reserved */
    } reg;
} dpu_spr_gamma_curve_1_0_t;
/*<-- part 'GAMMA_CURVE_1' end*/

#endif /* __DPU_SPR_REGIF_H__ */
