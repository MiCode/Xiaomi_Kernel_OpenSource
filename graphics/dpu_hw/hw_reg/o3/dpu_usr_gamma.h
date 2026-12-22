/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_usr_gamma
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 160Byte
 * GenerateDate : 2024-12-19 19:26:11
 * author/date  : 2024.8.28/zhaohaoran5
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_USR_GAMMA_REGIF_H__
#define __DPU_USR_GAMMA_REGIF_H__

#define DPU_USR_GAMMA_REG_DEFAULT_NS              0x0000
#define DPU_USR_GAMMA_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT 0 /* reg_default_ns, W1P, 1 bit */
#define DPU_USR_GAMMA_RELOAD_EN_NS                0x000c
#define DPU_USR_GAMMA_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT  0
#define DPU_USR_GAMMA_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK   0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_USR_GAMMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT  1
#define DPU_USR_GAMMA_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK   0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_USR_GAMMA_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT   2
#define DPU_USR_GAMMA_RELOAD_EN_NS_SHADOW_READ_EN_MASK    0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_USR_GAMMA_FORCE_PULSE                 0x0014
#define DPU_USR_GAMMA_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT 0 /* force_update_pulse, W1P, 1 bit */
#define DPU_USR_GAMMA_USERGAMMA_EN                0x0040
#define DPU_USR_GAMMA_USERGAMMA_EN_USR_GMA_EN_SHIFT       0
#define DPU_USR_GAMMA_USERGAMMA_EN_USR_GMA_EN_MASK        0x00000001 /* usr_gma_en, RW, 1 bit */
#define DPU_USR_GAMMA_GMA_CFG_DONE                0x0044
#define DPU_USR_GAMMA_GMA_CFG_DONE_USR_GMA_CFG_DONE_SHIFT 0
#define DPU_USR_GAMMA_GMA_CFG_DONE_USR_GMA_CFG_DONE_MASK  0x00000001 /* usr_gma_cfg_done, RWHS, 1 bit */
#define DPU_USR_GAMMA_PING_PANG_FLAG              0x0048
#define DPU_USR_GAMMA_PING_PANG_FLAG_GMA_MEM_PING_SHIFT   0
#define DPU_USR_GAMMA_PING_PANG_FLAG_GMA_MEM_PING_MASK    0x00000001 /* GMA_MEM_PING, RO, 1 bit */

#define DPU_USR_GAMMA_LUT_M_NCURVE_R_000_OFFSET                       0x0a0
#define DPU_USR_GAMMA_LUT_M_NCURVE_G_000_OFFSET                       0x2a4
#define DPU_USR_GAMMA_LUT_M_NCURVE_B_000_OFFSET                       0x4a8
#define DPU_USR_GAMMA_LUT_M_NCURVE_000_SHIFT                          0
#define DPU_USR_GAMMA_LUT_M_NCURVE_000_LENGTH                         12
#define DPU_USR_GAMMA_LUT_M_NCURVE_001_SHIFT                          16
#define DPU_USR_GAMMA_LUT_M_NCURVE_001_LENGTH                         12
#define DPU_USR_GAMMA_LUT_M_NCURVE_R_256_OFFSET                       0x2a0
#define DPU_USR_GAMMA_LUT_M_NCURVE_G_256_OFFSET                       0x4a4
#define DPU_USR_GAMMA_LUT_M_NCURVE_B_256_OFFSET                       0x6a8

/**
  * @union       dpu_usr_gamma_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_usr_gamma_reg_default_ns_t;
/**
  * @union       dpu_usr_gamma_reload_en_ns_t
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
} dpu_usr_gamma_reload_en_ns_t;
/**
  * @union       dpu_usr_gamma_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_usr_gamma_force_pulse_t;
/**
  * @union       dpu_usr_gamma_usergamma_en_t
  * @address     0x0040
  * @brief       UserGamma开关
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int usr_gma_en :  1; /* RW, reset: 0x0, UserGamma模块使能开关，1-Enable，0-Bypass，[0,1] */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_usr_gamma_usergamma_en_t;
/**
  * @union       dpu_usr_gamma_gma_cfg_done_t
  * @address     0x0044
  * @brief       Gamma曲线配置完成指示信号
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int usr_gma_cfg_done :  1; /* RWHS, reset: 0x0, UserGamma曲线全部配置完成的标志 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_usr_gamma_gma_cfg_done_t;
/**
  * @union       dpu_usr_gamma_ping_pang_flag_t
  * @address     0x0048
  * @brief       表示当前function core读取LUT表系数来自ping mem还是pang mem
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int gma_mem_ping :  1; /* RO, reset: 0x0, RO寄存器，该寄存器来自内部信号gma_mem_ping。该RO寄存器用来表示当前function core读取LUT表系数来自ping mem还是pang mem，供软件查询状态使用。1：来自ping mem；0：来自pang mem。 */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_usr_gamma_ping_pang_flag_t;


#endif /* __DPU_USR_GAMMA_REGIF_H__ */
