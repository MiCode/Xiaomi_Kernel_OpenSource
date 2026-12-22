/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_lut_3d
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 256Byte
 * GenerateDate : 2024-12-19 19:25:24
 * author/date  : 2024.8.28/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_LUT_3D_REGIF_H__
#define __DPU_LUT_3D_REGIF_H__

#define DPU_LUT_3D_REG_DEFAULT_NS                0x0000
#define DPU_LUT_3D_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_LUT_3D_RELOAD_EN_NS                  0x000c
#define DPU_LUT_3D_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT           0
#define DPU_LUT_3D_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_LUT_3D_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT           1
#define DPU_LUT_3D_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_LUT_3D_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT            2
#define DPU_LUT_3D_RELOAD_EN_NS_SHADOW_READ_EN_MASK             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_LUT_3D_FORCE_PULSE                   0x0014
#define DPU_LUT_3D_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_LUT_3D_LUT_3D_EN                     0x0040
#define DPU_LUT_3D_LUT_3D_EN_LUT_3D_EN_SHIFT                    0
#define DPU_LUT_3D_LUT_3D_EN_LUT_3D_EN_MASK                     0x00000001 /* lut_3d_en, RW, 1 bit */
#define DPU_LUT_3D_LUT_CFG_DONE                  0x0044
#define DPU_LUT_3D_LUT_CFG_DONE_LUT_3D_CFG_DONE_SHIFT           0
#define DPU_LUT_3D_LUT_CFG_DONE_LUT_3D_CFG_DONE_MASK            0x00000001 /* lut_3d_cfg_done, RWHS, 1 bit */
#define DPU_LUT_3D_DEBUG_MODE                    0x0048
#define DPU_LUT_3D_DEBUG_MODE_DEBUG_MODE_SHIFT                  0
#define DPU_LUT_3D_DEBUG_MODE_DEBUG_MODE_MASK                   0x00000001 /* debug_mode, RW, 1 bit */
#define DPU_LUT_3D_PING_PANG_FLAG                0x00d0
#define DPU_LUT_3D_PING_PANG_FLAG_LUT_3D_WPING_RPANG_SHIFT      0
#define DPU_LUT_3D_PING_PANG_FLAG_LUT_3D_WPING_RPANG_MASK       0x00000001 /* LUT_3D_WPING_RPANG, RO, 1 bit */
#define DPU_LUT_3D_LUT_3D_COEFREG_0_R_OFFSET                    0x0100
#define DPU_LUT_3D_LUT_3D_COEFREG_0_R_SHIFT                     0
#define DPU_LUT_3D_LUT_3D_COEFREG_0_R_LENGTH                    13
#define DPU_LUT_3D_LUT_3D_COEFREG_0_G_SHIFT                     16
#define DPU_LUT_3D_LUT_3D_COEFREG_0_G_LENGTH                    13

/* part 'ENTRY' declare --> */
#define ENTRY_BASE_0   0x4c
#define ENTRY_BASE_1   0x50
#define ENTRY_BASE_2   0x54
#define ENTRY_BASE_3   0x58
#define ENTRY_BASE_4   0x5c
#define ENTRY_BASE_5   0x60
#define ENTRY_BASE_6   0x64
#define ENTRY_BASE_7   0x68
#define ENTRY_BASE_8   0x6c
#define ENTRY_BASE_9   0x70
#define ENTRY_BASE_10  0x74
#define ENTRY_BASE_11  0x78
#define ENTRY_BASE_12  0x7c
#define ENTRY_BASE_13  0x80
#define ENTRY_BASE_14  0x84
#define ENTRY_BASE_15  0x88
#define ENTRY_BASE_16  0x8c
/* part 'ENTRY' defines */
#define DPU_LUT_3D_ENTRY_4(base)            base + 0x00
#define DPU_LUT_3D_ENTRY_4_PENTRY_4_SHIFT  0
#define DPU_LUT_3D_ENTRY_4_PENTRY_4_MASK   0x00000fff /* PENTRY_4, RW, 12 bit */
/* <--- part 'ENTRY' declare */

/* part 'INTER_RECIPROCAL' declare --> */
#define INTER_RECIPROCAL_BASE_0   0x90
#define INTER_RECIPROCAL_BASE_1   0x94
#define INTER_RECIPROCAL_BASE_2   0x98
#define INTER_RECIPROCAL_BASE_3   0x9c
#define INTER_RECIPROCAL_BASE_4   0xa0
#define INTER_RECIPROCAL_BASE_5   0xa4
#define INTER_RECIPROCAL_BASE_6   0xa8
#define INTER_RECIPROCAL_BASE_7   0xac
#define INTER_RECIPROCAL_BASE_8   0xb0
#define INTER_RECIPROCAL_BASE_9   0xb4
#define INTER_RECIPROCAL_BASE_10  0xb8
#define INTER_RECIPROCAL_BASE_11  0xbc
#define INTER_RECIPROCAL_BASE_12  0xc0
#define INTER_RECIPROCAL_BASE_13  0xc4
#define INTER_RECIPROCAL_BASE_14  0xc8
#define INTER_RECIPROCAL_BASE_15  0xcc
/* part 'INTER_RECIPROCAL' defines */
#define DPU_LUT_3D_INTER_RECIPROCAL_6(base)            base + 0x00
#define DPU_LUT_3D_INTER_RECIPROCAL_6_PINTERRECIPROCAL_6_SHIFT 0
#define DPU_LUT_3D_INTER_RECIPROCAL_6_PINTERRECIPROCAL_6_MASK  0x07ffffff /* PINTERRECIPROCAL_6, RW, 27 bit */
/* <--- part 'INTER_RECIPROCAL' declare */


/**
  * @union       dpu_lut_3d_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_reg_default_ns_t;
/**
  * @union       dpu_lut_3d_reload_en_ns_t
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
} dpu_lut_3d_reload_en_ns_t;
/**
  * @union       dpu_lut_3d_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_force_pulse_t;
/**
  * @union       dpu_lut_3d_lut_3d_en_t
  * @address     0x0040
  * @brief       3DLUT开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lut_3d_en  :  1; /* RW, reset: 0x0, lut_3d模块使能开关，1-Enable，0-Bypass，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_lut_3d_en_t;
/**
  * @union       dpu_lut_3d_lut_cfg_done_t
  * @address     0x0044
  * @brief       LUT表配置完成指示信号
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lut_3d_cfg_done :  1; /* RWHS, reset: 0x0, lut_3d LUT表全部配置完成标志 */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_lut_cfg_done_t;
/**
  * @union       dpu_lut_3d_debug_mode_t
  * @address     0x0048
  * @brief       3DLUT DeBug模式
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int debug_mode :  1; /* RW, reset: 0x0, debug mode */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_debug_mode_t;
/**
  * @union       dpu_lut_3d_ping_pang_flag_t
  * @address     0x00d0
  * @brief       表示当前function core读取LUT表系数来自ping mem还是pang mem
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lut_3d_wping_rpang :  1; /* RO, reset: 0x0, RO寄存器，该寄存器来自内部信号lut_3d_wping_rpang。该RO寄存器用来表示当前function core读取LUT表系数来自ping mem还是pang mem，供软件查询状态使用。1：来自pang mem；0：来自ping mem。 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_lut_3d_ping_pang_flag_t;

/*part 'ENTRY' start --> */
/**
  * @union       dpu_lut_3d_entry_0_t
  * @address     0x004c
  * @brief       LUT表控制点
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pentry_0   : 12; /* RW, reset: 0x000, LUT表控制点，u12*17,rst_value默认等间隔 */
        unsigned int reserved_0 : 20; /* NA, reserved */
    } reg;
} dpu_lut_3d_entry_0_t;
/*<-- part 'ENTRY' end*/

/*part 'INTER_RECIPROCAL' start --> */
/**
  * @union       dpu_lut_3d_inter_reciprocal_0_t
  * @address     0x0090
  * @brief       LUT表控制点间隔倒数
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pinterreciprocal_0 : 27; /* RW, reset: 0x0040000, LUT表控制点间隔倒数，u27*16 */
        unsigned int reserved_0         :  5; /* NA, reserved */
    } reg;
} dpu_lut_3d_inter_reciprocal_0_t;
/*<-- part 'INTER_RECIPROCAL' end*/

#endif /* __DPU_LUT_3D_REGIF_H__ */
