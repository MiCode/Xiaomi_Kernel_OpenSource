/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pctrl_iocp_l
 *
 */

#ifndef __PCTRL_IOCP_L_REGIF_H__
#define __PCTRL_IOCP_L_REGIF_H__

#define PCTRL_IOCP_L_I3C0_DEBUG_PORT_L             0x0000
#define PCTRL_IOCP_L_I3C0_DEBUG_PORT_H             0x0004
#define PCTRL_IOCP_L_I3C0_DEBUG_PORT_H_I3C0_DEBUG_PORT_H_SHIFT            0
#define PCTRL_IOCP_L_I3C0_DEBUG_PORT_H_I3C0_DEBUG_PORT_H_MASK             0x00ffffff
#define PCTRL_IOCP_L_I3C1_DEBUG_PORT_L             0x0008
#define PCTRL_IOCP_L_I3C1_DEBUG_PORT_H             0x000c
#define PCTRL_IOCP_L_I3C1_DEBUG_PORT_H_I3C1_DEBUG_PORT_H_SHIFT            0
#define PCTRL_IOCP_L_I3C1_DEBUG_PORT_H_I3C1_DEBUG_PORT_H_MASK             0x00ffffff
#define PCTRL_IOCP_L_I3C2_DEBUG_PORT_L             0x0010
#define PCTRL_IOCP_L_I3C2_DEBUG_PORT_H             0x0014
#define PCTRL_IOCP_L_I3C2_DEBUG_PORT_H_I3C2_DEBUG_PORT_H_SHIFT            0
#define PCTRL_IOCP_L_I3C2_DEBUG_PORT_H_I3C2_DEBUG_PORT_H_MASK             0x00ffffff
#define PCTRL_IOCP_L_I3C3_DEBUG_PORT_L             0x0018
#define PCTRL_IOCP_L_I3C3_DEBUG_PORT_H             0x001c
#define PCTRL_IOCP_L_I3C3_DEBUG_PORT_H_I3C3_DEBUG_PORT_H_SHIFT            0
#define PCTRL_IOCP_L_I3C3_DEBUG_PORT_H_I3C3_DEBUG_PORT_H_MASK             0x00ffffff
#define PCTRL_IOCP_L_I3C4_DEBUG_PORT_L             0x0020
#define PCTRL_IOCP_L_I3C4_DEBUG_PORT_H             0x0024
#define PCTRL_IOCP_L_I3C4_DEBUG_PORT_H_I3C4_DEBUG_PORT_H_SHIFT            0
#define PCTRL_IOCP_L_I3C4_DEBUG_PORT_H_I3C4_DEBUG_PORT_H_MASK             0x00ffffff
#define PCTRL_IOCP_L_SPI0_DEBUG_PORT               0x0028
#define PCTRL_IOCP_L_SPI0_DEBUG_PORT_SPI0_DEBUG_PORT_SHIFT                0
#define PCTRL_IOCP_L_SPI0_DEBUG_PORT_SPI0_DEBUG_PORT_MASK                 0x0000000f
#define PCTRL_IOCP_L_SPI1_PORT_0                   0x002c
#define PCTRL_IOCP_L_SPI1_PORT_0_SPI1_DMA_DEBUG_PORT_SHIFT                0
#define PCTRL_IOCP_L_SPI1_PORT_0_SPI1_DMA_DEBUG_PORT_MASK                 0x0000000f
#define PCTRL_IOCP_L_SPI1_PORT_1                   0x0030
#define PCTRL_IOCP_L_SPI1_PORT_1_SPI1_DMA_SSID_NSEC_SHIFT                 0
#define PCTRL_IOCP_L_SPI1_PORT_1_SPI1_DMA_SSID_NSEC_MASK                  0x000000ff
#define PCTRL_IOCP_L_SPI1_PORT_1_SPI1_DMA_SID_NSEC_SHIFT                  8
#define PCTRL_IOCP_L_SPI1_PORT_1_SPI1_DMA_SID_NSEC_MASK                   0x0000ff00
#define PCTRL_IOCP_L_SPI1_PORT_2                   0x0034
#define PCTRL_IOCP_L_SPI1_PORT_2_SPI1_DMA_SSIDV_NSEC_SHIFT                0
#define PCTRL_IOCP_L_SPI1_PORT_2_SPI1_DMA_SSIDV_NSEC_MASK                 0x00000001
#define PCTRL_IOCP_L_SPI1_PORT_2_SPI1_DMA_QOS_NSEC_SHIFT                  1
#define PCTRL_IOCP_L_SPI1_PORT_2_SPI1_DMA_QOS_NSEC_MASK                   0x0000000e
#define PCTRL_IOCP_L_SPI3_PORT                     0x0038
#define PCTRL_IOCP_L_SPI3_PORT_SPI3_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_L_SPI3_PORT_SPI3_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_L_SPI3_PORT_SPI3_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_L_SPI3_PORT_SPI3_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_L_SPI4_PORT                     0x003c
#define PCTRL_IOCP_L_SPI4_PORT_SPI4_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_L_SPI4_PORT_SPI4_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_L_SPI4_PORT_SPI4_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_L_SPI4_PORT_SPI4_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_L_SPI6_PORT                     0x0040
#define PCTRL_IOCP_L_SPI6_PORT_SPI6_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_L_SPI6_PORT_SPI6_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_L_SPI6_PORT_SPI6_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_L_SPI6_PORT_SPI6_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_L_PERIL_IOCP_BYPASS             0x0044
#define PCTRL_IOCP_L_PERIL_IOCP_BYPASS_CLKRST_FLAG_PERIL_IOCP_BYPASS_SHIFT 0
#define PCTRL_IOCP_L_PERIL_IOCP_BYPASS_CLKRST_FLAG_PERIL_IOCP_BYPASS_MASK  0x00000001
#define PCTRL_IOCP_L_MEM_CFG_REG_0                 0x1000
#define PCTRL_IOCP_L_MEM_CFG_REG_1                 0x1004
#define PCTRL_IOCP_L_MEM_CFG_REG_2                 0x1008
#define PCTRL_IOCP_L_SPI0_PORT_S                   0x100c
#define PCTRL_IOCP_L_SPI0_PORT_S_SPI0_SS_IN_N_SHIFT                       0
#define PCTRL_IOCP_L_SPI0_PORT_S_SPI0_SS_IN_N_MASK                        0x00000001
#define PCTRL_IOCP_L_SPI1_PORT_0_S                 0x1010
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SS_IN_N_SHIFT                 0
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SS_IN_N_MASK                  0x00000001
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_QOS_SEC_SHIFT                 1
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_QOS_SEC_MASK                  0x0000000e
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SSID_SEC_SHIFT                4
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SSID_SEC_MASK                 0x00000ff0
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SCLK_MASK_BYPASS_SHIFT        12
#define PCTRL_IOCP_L_SPI1_PORT_0_S_SPI1_DMA_SCLK_MASK_BYPASS_MASK         0x00001000
#define PCTRL_IOCP_L_SPI1_PORT_1_S                 0x1014
#define PCTRL_IOCP_L_SPI1_PORT_1_S_SPI1_DMA_SID_SEC_SHIFT                 0
#define PCTRL_IOCP_L_SPI1_PORT_1_S_SPI1_DMA_SID_SEC_MASK                  0x000000ff
#define PCTRL_IOCP_L_SPI1_PORT_1_S_SPI1_DMA_SSIDV_SEC_SHIFT               8
#define PCTRL_IOCP_L_SPI1_PORT_1_S_SPI1_DMA_SSIDV_SEC_MASK                0x00000100

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c0_debug_port_l : 32;
    } reg;
} pctrl_iocp_l_i3c0_debug_port_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c0_debug_port_h : 24;
        unsigned int reserved_0        :  8;
    } reg;
} pctrl_iocp_l_i3c0_debug_port_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c1_debug_port_l : 32;
    } reg;
} pctrl_iocp_l_i3c1_debug_port_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c1_debug_port_h : 24;
        unsigned int reserved_0        :  8;
    } reg;
} pctrl_iocp_l_i3c1_debug_port_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c2_debug_port_l : 32;
    } reg;
} pctrl_iocp_l_i3c2_debug_port_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c2_debug_port_h : 24;
        unsigned int reserved_0        :  8;
    } reg;
} pctrl_iocp_l_i3c2_debug_port_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c3_debug_port_l : 32;
    } reg;
} pctrl_iocp_l_i3c3_debug_port_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c3_debug_port_h : 24;
        unsigned int reserved_0        :  8;
    } reg;
} pctrl_iocp_l_i3c3_debug_port_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c4_debug_port_l : 32;
    } reg;
} pctrl_iocp_l_i3c4_debug_port_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i3c4_debug_port_h : 24;
        unsigned int reserved_0        :  8;
    } reg;
} pctrl_iocp_l_i3c4_debug_port_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi0_debug_port :  4;
        unsigned int reserved_0      : 28;
    } reg;
} pctrl_iocp_l_spi0_debug_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi1_dma_debug_port :  4;
        unsigned int reserved_0          : 28;
    } reg;
} pctrl_iocp_l_spi1_port_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi1_dma_ssid_nsec :  8;
        unsigned int spi1_dma_sid_nsec  :  8;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_iocp_l_spi1_port_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi1_dma_ssidv_nsec :  1;
        unsigned int spi1_dma_qos_nsec   :  3;
        unsigned int reserved_0          : 12;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_iocp_l_spi1_port_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi3_debug_port :  4;
        unsigned int spi3_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_l_spi3_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi4_debug_port :  4;
        unsigned int spi4_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_l_spi4_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi6_debug_port :  4;
        unsigned int spi6_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_l_spi6_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_peril_iocp_bypass :  1;
        unsigned int reserved_0                    : 15;
        unsigned int _bm_                          : 16;
    } reg;
} pctrl_iocp_l_peril_iocp_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peril_mem_cfg_reg_0 : 32;
    } reg;
} pctrl_iocp_l_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peril_mem_cfg_reg_1 : 32;
    } reg;
} pctrl_iocp_l_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peril_mem_cfg_reg_2 : 32;
    } reg;
} pctrl_iocp_l_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi0_ss_in_n :  1;
        unsigned int reserved_0   : 15;
        unsigned int _bm_         : 16;
    } reg;
} pctrl_iocp_l_spi0_port_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi1_dma_ss_in_n          :  1;
        unsigned int spi1_dma_qos_sec          :  3;
        unsigned int spi1_dma_ssid_sec         :  8;
        unsigned int spi1_dma_sclk_mask_bypass :  1;
        unsigned int reserved_0                :  3;
        unsigned int _bm_                      : 16;
    } reg;
} pctrl_iocp_l_spi1_port_0_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi1_dma_sid_sec   :  8;
        unsigned int spi1_dma_ssidv_sec :  1;
        unsigned int reserved_0         :  7;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_iocp_l_spi1_port_1_s_t;

#endif
