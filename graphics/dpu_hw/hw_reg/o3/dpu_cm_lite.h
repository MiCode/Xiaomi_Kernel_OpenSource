/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_cm_lite
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 4KiB
 * GenerateDate : 2024-12-19 19:23:38
 * author/date  : 2024.8.29/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_CM_LITE_REGIF_H__
#define __DPU_CM_LITE_REGIF_H__

#define DPU_CM_LITE_REG_DEFAULT_NS                 0x0000
#define DPU_CM_LITE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_CM_LITE_RELOAD_EN_NS                   0x000c
#define DPU_CM_LITE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT           0
#define DPU_CM_LITE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_CM_LITE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT           1
#define DPU_CM_LITE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_CM_LITE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT            2
#define DPU_CM_LITE_RELOAD_EN_NS_SHADOW_READ_EN_MASK             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_CM_LITE_FORCE_PULSE                    0x0014
#define DPU_CM_LITE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_CM_LITE_CM_LITE_EN                     0x0040
#define DPU_CM_LITE_CM_LITE_EN_ENABLE_SHIFT                      0
#define DPU_CM_LITE_CM_LITE_EN_ENABLE_MASK                       0x00000001 /* ENABLE, RW, 1 bit */
#define DPU_CM_LITE_LUMA_CORRECTION_EN             0x0044
#define DPU_CM_LITE_LUMA_CORRECTION_EN_LUMA_CORRECTION_EN_SHIFT  0
#define DPU_CM_LITE_LUMA_CORRECTION_EN_LUMA_CORRECTION_EN_MASK   0x00000001 /* LUMA_CORRECTION_EN, RW, 1 bit */
#define DPU_CM_LITE_SAT_THRLOW_THRHIGH             0x014c
#define DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_LOW_SHIFT         0
#define DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_LOW_MASK          0x000007ff /* SAT_THR_LOW, RW, 11 bit */
#define DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_SHIFT        11
#define DPU_CM_LITE_SAT_THRLOW_THRHIGH_SAT_THR_HIGH_MASK         0x003ff800 /* SAT_THR_HIGH, RW, 11 bit */
#define DPU_CM_LITE_SAT_THR_RECIPROCAL             0x0150
#define DPU_CM_LITE_SAT_THR_RECIPROCAL_SAT_THR_RECIPROCAL_SHIFT  0
#define DPU_CM_LITE_SAT_THR_RECIPROCAL_SAT_THR_RECIPROCAL_MASK   0x001fffff /* SAT_THR_RECIPROCAL, RW, 21 bit */
#define DPU_CM_LITE_BLENDER                        0x0160
#define DPU_CM_LITE_BLENDER_BLENDER_SHIFT                        0
#define DPU_CM_LITE_BLENDER_BLENDER_MASK                         0x000007ff /* BLENDER, RW, 11 bit */


/* part 'ARRAY_GAIN_CURVE' declare --> */
#define ARRAY_GAIN_CURVE_BASE_0   0x48
#define ARRAY_GAIN_CURVE_BASE_1   0x4c
#define ARRAY_GAIN_CURVE_BASE_2   0x50
#define ARRAY_GAIN_CURVE_BASE_3   0x54
#define ARRAY_GAIN_CURVE_BASE_4   0x58
#define ARRAY_GAIN_CURVE_BASE_5   0x5c
#define ARRAY_GAIN_CURVE_BASE_6   0x60
#define ARRAY_GAIN_CURVE_BASE_7   0x64
#define ARRAY_GAIN_CURVE_BASE_8   0x68
#define ARRAY_GAIN_CURVE_BASE_9   0x6c
#define ARRAY_GAIN_CURVE_BASE_10  0x70
#define ARRAY_GAIN_CURVE_BASE_11  0x74
#define ARRAY_GAIN_CURVE_BASE_12  0x78
#define ARRAY_GAIN_CURVE_BASE_13  0x7c
#define ARRAY_GAIN_CURVE_BASE_14  0x80
#define ARRAY_GAIN_CURVE_BASE_15  0x84
#define ARRAY_GAIN_CURVE_BASE_16  0x88
#define ARRAY_GAIN_CURVE_BASE_17  0x8c
#define ARRAY_GAIN_CURVE_BASE_18  0x90
#define ARRAY_GAIN_CURVE_BASE_19  0x94
#define ARRAY_GAIN_CURVE_BASE_20  0x98
#define ARRAY_GAIN_CURVE_BASE_21  0x9c
#define ARRAY_GAIN_CURVE_BASE_22  0xa0
#define ARRAY_GAIN_CURVE_BASE_23  0xa4
#define ARRAY_GAIN_CURVE_BASE_24  0xa8
#define ARRAY_GAIN_CURVE_BASE_25  0xac
#define ARRAY_GAIN_CURVE_BASE_26  0xb0
#define ARRAY_GAIN_CURVE_BASE_27  0xb4
#define ARRAY_GAIN_CURVE_BASE_28  0xb8
#define ARRAY_GAIN_CURVE_BASE_29  0xbc
#define ARRAY_GAIN_CURVE_BASE_30  0xc0
#define ARRAY_GAIN_CURVE_BASE_31  0xc4
#define ARRAY_GAIN_CURVE_BASE_32  0xc8
#define ARRAY_GAIN_CURVE_BASE_33  0xcc
#define ARRAY_GAIN_CURVE_BASE_34  0xd0
#define ARRAY_GAIN_CURVE_BASE_35  0xd4
#define ARRAY_GAIN_CURVE_BASE_36  0xd8
#define ARRAY_GAIN_CURVE_BASE_37  0xdc
#define ARRAY_GAIN_CURVE_BASE_38  0xe0
#define ARRAY_GAIN_CURVE_BASE_39  0xe4
#define ARRAY_GAIN_CURVE_BASE_40  0xe8
#define ARRAY_GAIN_CURVE_BASE_41  0xec
#define ARRAY_GAIN_CURVE_BASE_42  0xf0
#define ARRAY_GAIN_CURVE_BASE_43  0xf4
#define ARRAY_GAIN_CURVE_BASE_44  0xf8
#define ARRAY_GAIN_CURVE_BASE_45  0xfc
#define ARRAY_GAIN_CURVE_BASE_46  0x100
#define ARRAY_GAIN_CURVE_BASE_47  0x104
#define ARRAY_GAIN_CURVE_BASE_48  0x108
#define ARRAY_GAIN_CURVE_BASE_49  0x10c
#define ARRAY_GAIN_CURVE_BASE_50  0x110
#define ARRAY_GAIN_CURVE_BASE_51  0x114
#define ARRAY_GAIN_CURVE_BASE_52  0x118
#define ARRAY_GAIN_CURVE_BASE_53  0x11c
#define ARRAY_GAIN_CURVE_BASE_54  0x120
#define ARRAY_GAIN_CURVE_BASE_55  0x124
#define ARRAY_GAIN_CURVE_BASE_56  0x128
#define ARRAY_GAIN_CURVE_BASE_57  0x12c
#define ARRAY_GAIN_CURVE_BASE_58  0x130
#define ARRAY_GAIN_CURVE_BASE_59  0x134
#define ARRAY_GAIN_CURVE_BASE_60  0x138
#define ARRAY_GAIN_CURVE_BASE_61  0x13c
#define ARRAY_GAIN_CURVE_BASE_62  0x140
#define ARRAY_GAIN_CURVE_BASE_63  0x144
#define ARRAY_GAIN_CURVE_BASE_64  0x148
/* part 'ARRAY_GAIN_CURVE' defines */
#define DPU_CM_LITE_ARRAY_GAIN_CURVE_4(base)             base + 0x00
#define DPU_CM_LITE_ARRAY_GAIN_CURVE_4_ARRAY_GAIN_CURVE_4_SHIFT 0
#define DPU_CM_LITE_ARRAY_GAIN_CURVE_4_ARRAY_GAIN_CURVE_4_MASK  0x000001ff /* ARRAY_GAIN_CURVE_4, RW, 9 bit */
/* <--- part 'ARRAY_GAIN_CURVE' declare */

/* part 'ARRAY_LUMA_WEIGHT' declare --> */
#define ARRAY_LUMA_WEIGHT_BASE_0  0x154
#define ARRAY_LUMA_WEIGHT_BASE_1  0x158
#define ARRAY_LUMA_WEIGHT_BASE_2  0x15c
/* part 'ARRAY_LUMA_WEIGHT' defines */
#define DPU_CM_LITE_ARRAY_LUMA_WEIGHT_0(base)             base + 0x00
#define DPU_CM_LITE_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_SHIFT 0
#define DPU_CM_LITE_ARRAY_LUMA_WEIGHT_0_ARRAY_LUMA_WEIGHT_0_MASK  0x000007ff /* ARRAY_LUMA_WEIGHT_0, RW, 11 bit */
/* <--- part 'ARRAY_LUMA_WEIGHT' declare */


/**
  * @union       dpu_cm_lite_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_cm_lite_reg_default_ns_t;
/**
  * @union       dpu_cm_lite_reload_en_ns_t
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
} dpu_cm_lite_reload_en_ns_t;
/**
  * @union       dpu_cm_lite_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_cm_lite_force_pulse_t;
/**
  * @union       dpu_cm_lite_cm_lite_en_t
  * @address     0x0040
  * @brief       CM_Lite开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, CM_Lite开关，u1，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_cm_lite_cm_lite_en_t;
/**
  * @union       dpu_cm_lite_luma_correction_en_t
  * @address     0x0044
  * @brief       亮度校正开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int luma_correction_en :  1; /* RW, reset: 0x0, 亮度校正开关，u1，[0,1] */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_cm_lite_luma_correction_en_t;
/**
  * @union       dpu_cm_lite_sat_thrlow_thrhigh_t
  * @address     0x014c
  * @brief       低/高饱和度阈值
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sat_thr_low  : 11; /* RW, reset: 0x000, CM_Lite低饱和度阈值，u11，[0,1024](注意：CM该寄存器为u9)。低饱和度阈值不超过高饱和度阈值 */
        unsigned int sat_thr_high : 11; /* RW, reset: 0x000, CM_Lite高饱和度阈值，u11，[0,1024](注意：CM该寄存器为u9)。高饱和度阈值不小于低饱和度阈值 */
        unsigned int reserved_0   : 10; /* NA, reserved */
    } reg;
} dpu_cm_lite_sat_thrlow_thrhigh_t;
/**
  * @union       dpu_cm_lite_sat_thr_reciprocal_t
  * @address     0x0150
  * @brief       饱和度阈值间隔倒数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sat_thr_reciprocal : 21; /* RW, reset: 0x000000, CM_Lite饱和度阈值间隔倒数，u21，[0,1048576](注意：CM该寄存器为u17) */
        unsigned int reserved_0         : 11; /* NA, reserved */
    } reg;
} dpu_cm_lite_sat_thr_reciprocal_t;
/**
  * @union       dpu_cm_lite_blender_t
  * @address     0x0160
  * @brief       亮度融合系数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blender    : 11; /* RW, reset: 0x000, 亮度融合系数，u11，[0,1024] */
        unsigned int reserved_0 : 21; /* NA, reserved */
    } reg;
} dpu_cm_lite_blender_t;

/*part 'ARRAY_GAIN_CURVE' start --> */
/**
  * @union       dpu_cm_lite_array_gain_curve_0_t
  * @address     0x0048
  * @brief       亮度-饱和度增益曲线
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_gain_curve_0 :  9; /* RW, reset: 0x000, 亮度-饱和度增益曲线，s9*65，[-256,255] */
        unsigned int reserved_0         : 23; /* NA, reserved */
    } reg;
} dpu_cm_lite_array_gain_curve_0_t;
/*<-- part 'ARRAY_GAIN_CURVE' end*/

/*part 'ARRAY_LUMA_WEIGHT' start --> */
/**
  * @union       dpu_cm_lite_array_luma_weight_0_t
  * @address     0x0154
  * @brief       RGB对应的亮度权重
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int array_luma_weight_0 : 11; /* RW, reset: 0x100, [0]~[2]：RGB对应的亮度权重，u11*3，[0,1024]。权重系数总和=1024 */
        unsigned int reserved_0          : 21; /* NA, reserved */
    } reg;
} dpu_cm_lite_array_luma_weight_0_t;
/*<-- part 'ARRAY_LUMA_WEIGHT' end*/

#endif /* __DPU_CM_LITE_REGIF_H__ */
