/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pctrl_iocp_r
 *
 */

#ifndef __PCTRL_IOCP_R_REGIF_H__
#define __PCTRL_IOCP_R_REGIF_H__

#define PCTRL_IOCP_R_SPI2_PORT                     0x0000
#define PCTRL_IOCP_R_SPI2_PORT_SPI2_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_R_SPI2_PORT_SPI2_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_R_SPI2_PORT_SPI2_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_R_SPI2_PORT_SPI2_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_R_SPI5_PORT                     0x0004
#define PCTRL_IOCP_R_SPI5_PORT_SPI5_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_R_SPI5_PORT_SPI5_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_R_SPI5_PORT_SPI5_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_R_SPI5_PORT_SPI5_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_R_SPI7_PORT_NS                  0x0008
#define PCTRL_IOCP_R_SPI7_PORT_NS_SPI7_DEBUG_PORT_SHIFT                   0
#define PCTRL_IOCP_R_SPI7_PORT_NS_SPI7_DEBUG_PORT_MASK                    0x0000000f
#define PCTRL_IOCP_R_SPI8_PORT                     0x000c
#define PCTRL_IOCP_R_SPI8_PORT_SPI8_DEBUG_PORT_SHIFT                      0
#define PCTRL_IOCP_R_SPI8_PORT_SPI8_DEBUG_PORT_MASK                       0x0000000f
#define PCTRL_IOCP_R_SPI8_PORT_SPI8_SS_IN_N_SHIFT                         4
#define PCTRL_IOCP_R_SPI8_PORT_SPI8_SS_IN_N_MASK                          0x00000010
#define PCTRL_IOCP_R_SPI9_PORT_NS                  0x0010
#define PCTRL_IOCP_R_SPI9_PORT_NS_QSPI9_DEBUG_PORT_SHIFT                  0
#define PCTRL_IOCP_R_SPI9_PORT_NS_QSPI9_DEBUG_PORT_MASK                   0x00000003
#define PCTRL_IOCP_R_PERIR_IOCP_BYPASS             0x0014
#define PCTRL_IOCP_R_PERIR_IOCP_BYPASS_CLKRST_FLAG_PERIR_IOCP_BYPASS_SHIFT 0
#define PCTRL_IOCP_R_PERIR_IOCP_BYPASS_CLKRST_FLAG_PERIR_IOCP_BYPASS_MASK  0x00000001
#define PCTRL_IOCP_R_MEM_CFG_REG_0                 0x1000
#define PCTRL_IOCP_R_MEM_CFG_REG_1                 0x1004
#define PCTRL_IOCP_R_MEM_CFG_REG_2                 0x1008
#define PCTRL_IOCP_R_SPI7_PORT_S                   0x100c
#define PCTRL_IOCP_R_SPI7_PORT_S_SPI7_SS_IN_N_SHIFT                       0
#define PCTRL_IOCP_R_SPI7_PORT_S_SPI7_SS_IN_N_MASK                        0x00000001
#define PCTRL_IOCP_R_SPI9_PORT_S                   0x1010
#define PCTRL_IOCP_R_SPI9_PORT_S_QSPI9_SPI_MODE_SLV_SHIFT                 0
#define PCTRL_IOCP_R_SPI9_PORT_S_QSPI9_SPI_MODE_SLV_MASK                  0x00000003

typedef union {
    unsigned int val;
    struct {
        unsigned int spi2_debug_port :  4;
        unsigned int spi2_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_r_spi2_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi5_debug_port :  4;
        unsigned int spi5_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_r_spi5_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi7_debug_port :  4;
        unsigned int reserved_0      : 28;
    } reg;
} pctrl_iocp_r_spi7_port_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi8_debug_port :  4;
        unsigned int spi8_ss_in_n    :  1;
        unsigned int reserved_0      : 11;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_iocp_r_spi8_port_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qspi9_debug_port :  2;
        unsigned int reserved_0       : 30;
    } reg;
} pctrl_iocp_r_spi9_port_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkrst_flag_perir_iocp_bypass :  1;
        unsigned int reserved_0                    : 15;
        unsigned int _bm_                          : 16;
    } reg;
} pctrl_iocp_r_perir_iocp_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perir_mem_cfg_reg_0 : 32;
    } reg;
} pctrl_iocp_r_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perir_mem_cfg_reg_1 : 32;
    } reg;
} pctrl_iocp_r_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perir_mem_cfg_reg_2 : 32;
    } reg;
} pctrl_iocp_r_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spi7_ss_in_n :  1;
        unsigned int reserved_0   : 15;
        unsigned int _bm_         : 16;
    } reg;
} pctrl_iocp_r_spi7_port_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qspi9_spi_mode_slv :  2;
        unsigned int reserved_0         : 14;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_iocp_r_spi9_port_s_t;

#endif
