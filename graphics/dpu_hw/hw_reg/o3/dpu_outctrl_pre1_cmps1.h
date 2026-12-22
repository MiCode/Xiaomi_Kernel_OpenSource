/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_outctrl_pre1_cmps1
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 512Byte
 * GenerateDate : 2025-02-18 19:19:17
 * author/date  : 2024.8.30/wanghongling
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_OUTCTRL_PRE1_CMPS1_REGIF_H__
#define __DPU_OUTCTRL_PRE1_CMPS1_REGIF_H__

#define DPU_OUTCTRL_PRE1_CMPS1_REG_DEFAULT_NS                                    0x0000
#define DPU_OUTCTRL_PRE1_CMPS1_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                            0 /* reg_default_ns, W1P, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_REG_DEFAULT_SE                                    0x0004
#define DPU_OUTCTRL_PRE1_CMPS1_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                            0 /* reg_default_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS                                      0x000c
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                             0
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                              0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                             1
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                              0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                              2
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_NS_SHADOW_READ_EN_MASK                               0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE                                      0x0010
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                          0
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                           0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                          1
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                           0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                           2
#define DPU_OUTCTRL_PRE1_CMPS1_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                            0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_FORCE_PULSE                                       0x0014
#define DPU_OUTCTRL_PRE1_CMPS1_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                           0 /* force_update_pulse, W1P, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_FORCE_PULSE_SE                                    0x0018
#define DPU_OUTCTRL_PRE1_CMPS1_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                     0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_SECU_EN                                           0x001c
#define DPU_OUTCTRL_PRE1_CMPS1_SECU_EN_SECU_EN_SHIFT                                          0
#define DPU_OUTCTRL_PRE1_CMPS1_SECU_EN_SECU_EN_MASK                                           0x00000001 /* secu_en, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN                                           0x0060
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_P0_EN_SHIFT                                       0
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_P0_EN_MASK                                        0x00000001 /* DSC1_P0_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_CLR_PER_FRM_EN_SHIFT                              1
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_CLR_PER_FRM_EN_MASK                               0x00000002 /* DSC1_CLR_PER_FRM_EN, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_RELOAD_MODE_SHIFT                                 2
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_EN_DSC1_RELOAD_MODE_MASK                                  0x00000004 /* DSC1_RELOAD_MODE, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME                                         0x0068
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME_DSC1_CLR_CNT_MAX_SHIFT                               0
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME_DSC1_CLR_CNT_MAX_MASK                                0x0000ffff /* DSC1_CLR_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME_DSC1_RELOAD_CNT_MAX_SHIFT                            16
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_TIME_DSC1_RELOAD_CNT_MAX_MASK                             0xffff0000 /* DSC1_RELOAD_CNT_MAX, RW, 16 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_CRC                                          0x0070
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_CRC_DSC1_P0_CRC_DAT_SHIFT                                 0
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_CRC_DSC1_P0_CRC_DAT_MASK                                  0x0000ffff /* DSC1_P0_CRC_DAT, RO, 16 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR                                 0x0080
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR_DSC1_PQ1_SEL_SHIFT                           0
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ1_CROSSBAR_DSC1_PQ1_SEL_MASK                            0x00000001 /* dsc1_pq1_sel, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR                                 0x0084
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR_DSC1_PQ2_SEL_SHIFT                           0
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_PQ2_CROSSBAR_DSC1_PQ2_SEL_MASK                            0x00000001 /* dsc1_pq2_sel, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_DSC1_CORE_ERR_MASK                                0x008c
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW                          0x00a0
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW_DSC1_P0_RELOAD_TIMEOUT_RAW_SHIFT      0 /* dsc1_p0_reload_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW_DSC1_P0_CLR_TIMEOUT_RAW_SHIFT         1 /* dsc1_p0_clr_timeout_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_RAW_DSC1_CROSS_BAR_SEL_ERR_RAW_SHIFT      2 /* dsc1_cross_bar_sel_err_raw, W1C, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_FORCE                        0x00a4
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_FORCE_DSC1_P0_RELOAD_TIMEOUT_RAW_SHIFT    0 /* dsc1_p0_reload_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_FORCE_DSC1_P0_CLR_TIMEOUT_RAW_SHIFT       1 /* dsc1_p0_clr_timeout_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_FORCE_DSC1_CROSS_BAR_SEL_ERR_RAW_SHIFT    2 /* dsc1_cross_bar_sel_err_raw, W1S, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK                         0x00a8
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_P0_RELOAD_TIMEOUT_MASK_SHIFT    0
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_P0_RELOAD_TIMEOUT_MASK_MASK     0x00000001 /* dsc1_p0_reload_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_P0_CLR_TIMEOUT_MASK_SHIFT       1
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_P0_CLR_TIMEOUT_MASK_MASK        0x00000002 /* dsc1_p0_clr_timeout_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_CROSS_BAR_SEL_ERR_MASK_SHIFT    2
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_MASK_DSC1_CROSS_BAR_SEL_ERR_MASK_MASK     0x00000004 /* dsc1_cross_bar_sel_err_mask, RW, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS                       0x00ac
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_P0_RELOAD_TIMEOUT_STATUS_SHIFT 0
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_P0_RELOAD_TIMEOUT_STATUS_MASK  0x00000001 /* dsc1_p0_reload_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_P0_CLR_TIMEOUT_STATUS_SHIFT   1
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_P0_CLR_TIMEOUT_STATUS_MASK    0x00000002 /* dsc1_p0_clr_timeout_status, RO, 1 bit */
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_CROSS_BAR_SEL_ERR_STATUS_SHIFT 2
#define DPU_OUTCTRL_PRE1_CMPS1_OUTCTRL_PRE1_INT_INT_STATUS_DSC1_CROSS_BAR_SEL_ERR_STATUS_MASK  0x00000004 /* dsc1_cross_bar_sel_err_status, RO, 1 bit */



/**
  * @union       dpu_outctrl_pre1_cmps1_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_reg_default_ns_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_reg_default_se_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_reload_en_ns_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_reload_en_se_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_force_pulse_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_force_pulse_se_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_secu_en_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_en_t
  * @address     0x0060
  * @brief       DSC1 IP 使能
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_en          :  1; /* RW, reset: 0x0, 1:dsc1 port0 enable */
        unsigned int dsc1_clr_per_frm_en :  1; /* RW, reset: 0x0, 1:dsc1 can be clr when clr of input is valid */
        unsigned int dsc1_reload_mode    :  1; /* RW, reset: 0x0, 0：dsc1 can revceive reload every frame;1:dsc0 port1 can't be reloaded when reload of input is valid */
        unsigned int reserved_0          : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_en_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_time_t
  * @address     0x0068
  * @brief       DSC1 RELOAD CLR CNT
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_clr_cnt_max    : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 clr timeout counter */
        unsigned int dsc1_reload_cnt_max : 16; /* RW, reset: 0xffff, the maximum value of the dsc0 reload timeout counter */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_time_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_crc_t
  * @address     0x0070
  * @brief       DSC1 CRC
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_crc_dat : 16; /* RO, reset: 0x0000, for test */
        unsigned int reserved_0      : 16; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_crc_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_pq1_crossbar_t
  * @address     0x0080
  * @brief       DSC1_PQ1_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_pq1_sel :  1; /* RW, reset: 0x0, 0: off; 1: on */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_pq1_crossbar_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_pq2_crossbar_t
  * @address     0x0084
  * @brief       DSC1_PQ2_crossbar配置
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_pq2_sel :  1; /* RW, reset: 0x0, 0: off; 1: on */
        unsigned int reserved_0   : 31; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_pq2_crossbar_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_dsc1_core_err_mask_t
  * @address     0x008c
  * @brief       屏蔽dsc_core输出的对于DPU无效的中断状态
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_core_err_mask : 32; /* RW, reset: 0xffffffff, [0]0：dsc_p0_err信号在ECW==120ffff时为1；1：dsc_p0_err信号在ECW==120ffff时为0;\n[13:1]reversed 作为预留寄存器使用 */
    } reg;
} dpu_outctrl_pre1_cmps1_dsc1_core_err_mask_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_raw_t
  * @address     0x00a0
  * @brief       中断寄存器 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_reload_timeout_raw :  1; /* W1C, reset: 0x0, dsc1_p0_reload_timeout raw, default 0 */
        unsigned int dsc1_p0_clr_timeout_raw    :  1; /* W1C, reset: 0x0, dsc1_p0_clr_timeout raw, default 0 */
        unsigned int dsc1_cross_bar_sel_err_raw :  1; /* W1C, reset: 0x0, dsc1_cross_bar_sel_err, mux output is multi-driven raw, default 0 */
        unsigned int reserved_0                 : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_raw_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_force_t
  * @address     0x00a4
  * @brief       中断寄存器 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_reload_timeout_raw :  1; /* W1S, reset: 0x0, dsc1_p0_reload_timeout force, write 1 set, debug use */
        unsigned int dsc1_p0_clr_timeout_raw    :  1; /* W1S, reset: 0x0, dsc1_p0_clr_timeout force, write 1 set, debug use */
        unsigned int dsc1_cross_bar_sel_err_raw :  1; /* W1S, reset: 0x0, dsc1_cross_bar_sel_err, mux output is multi-driven force, write 1 set, debug use */
        unsigned int reserved_0                 : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_force_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_mask_t
  * @address     0x00a8
  * @brief       中断寄存器 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_reload_timeout_mask :  1; /* RW, reset: 0x1, dsc1_p0_reload_timeout mask, default 1, int off */
        unsigned int dsc1_p0_clr_timeout_mask    :  1; /* RW, reset: 0x1, dsc1_p0_clr_timeout mask, default 1, int off */
        unsigned int dsc1_cross_bar_sel_err_mask :  1; /* RW, reset: 0x1, dsc1_cross_bar_sel_err, mux output is multi-driven mask, default 1, int off */
        unsigned int reserved_0                  : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_mask_t;
/**
  * @union       dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_status_t
  * @address     0x00ac
  * @brief       中断寄存器 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dsc1_p0_reload_timeout_status :  1; /* RO, reset: 0x0, dsc1_p0_reload_timeout stauts default 0 */
        unsigned int dsc1_p0_clr_timeout_status    :  1; /* RO, reset: 0x0, dsc1_p0_clr_timeout stauts default 0 */
        unsigned int dsc1_cross_bar_sel_err_status :  1; /* RO, reset: 0x0, dsc1_cross_bar_sel_err, mux output is multi-driven stauts default 0 */
        unsigned int reserved_0                    : 29; /* NA, reserved */
    } reg;
} dpu_outctrl_pre1_cmps1_outctrl_pre1_int_int_status_t;


#endif /* __DPU_OUTCTRL_PRE1_CMPS1_REGIF_H__ */
