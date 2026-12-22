/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for miniisp_top_lpctrl
 *
 */

#ifndef __MINIISP_TOP_LPCTRL_REGIF_H__
#define __MINIISP_TOP_LPCTRL_REGIF_H__

#define MINIISP_TOP_LPCTRL_VERSION                                   0x2000
#define MINIISP_TOP_LPCTRL_POWER_GROUP0                              0x2010
#define MINIISP_TOP_LPCTRL_POWER_GROUP0_SC_MINIISP_MTCMOS_EN_SHIFT                  0
#define MINIISP_TOP_LPCTRL_POWER_GROUP0_SC_MINIISP_MTCMOS_EN_MASK                   0x00000001
#define MINIISP_TOP_LPCTRL_POWER_STATUS0                             0x2014
#define MINIISP_TOP_LPCTRL_POWER_STATUS0_MINIISP_MTCMOS_ACK_SHIFT                   0
#define MINIISP_TOP_LPCTRL_POWER_STATUS0_MINIISP_MTCMOS_ACK_MASK                    0x00000001
#define MINIISP_TOP_LPCTRL_ISOLATION_GROUP0                          0x2020
#define MINIISP_TOP_LPCTRL_ISOLATION_GROUP0_SC_MINIISP_ISO_EN_SHIFT                 0
#define MINIISP_TOP_LPCTRL_ISOLATION_GROUP0_SC_MINIISP_ISO_EN_MASK                  0x00000001
#define MINIISP_TOP_LPCTRL_MEM_LPCTRL_GROUP0                         0x2030
#define MINIISP_TOP_LPCTRL_MEM_LPCTRL_GROUP0_SC_MINIISP_MEM_SD_SHIFT                0
#define MINIISP_TOP_LPCTRL_MEM_LPCTRL_GROUP0_SC_MINIISP_MEM_SD_MASK                 0x00000001
#define MINIISP_TOP_LPCTRL_MEM_LPCTRL_GROUP0_SC_MINIISP_MEM_DS_SHIFT                1
#define MINIISP_TOP_LPCTRL_MEM_LPCTRL_GROUP0_SC_MINIISP_MEM_DS_MASK                 0x00000002
#define MINIISP_TOP_LPCTRL_MEM_LPSTATUS0                             0x2034
#define MINIISP_TOP_LPCTRL_MEM_LPSTATUS0_MINIISP_MEM_SD_ACK_SHIFT                   0
#define MINIISP_TOP_LPCTRL_MEM_LPSTATUS0_MINIISP_MEM_SD_ACK_MASK                    0x00000001
#define MINIISP_TOP_LPCTRL_MEM_LPSTATUS0_MINIISP_MEM_DS_ACK_SHIFT                   1
#define MINIISP_TOP_LPCTRL_MEM_LPSTATUS0_MINIISP_MEM_DS_ACK_MASK                    0x00000002
#define MINIISP_TOP_LPCTRL_MEM_CFG_REG_0                             0x2040
#define MINIISP_TOP_LPCTRL_MEM_CFG_REG_1                             0x2044
#define MINIISP_TOP_LPCTRL_MEM_CFG_REG_2                             0x2048
#define MINIISP_TOP_LPCTRL_TAIL                                      0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} miniisp_top_lpctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_miniisp_mtcmos_en :  1;
        unsigned int reserved_0           : 15;
        unsigned int _bm_                 : 16;
    } reg;
} miniisp_top_lpctrl_power_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int miniisp_mtcmos_ack :  1;
        unsigned int reserved_0         : 31;
    } reg;
} miniisp_top_lpctrl_power_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_miniisp_iso_en :  1;
        unsigned int reserved_0        : 15;
        unsigned int _bm_              : 16;
    } reg;
} miniisp_top_lpctrl_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_miniisp_mem_sd :  1;
        unsigned int sc_miniisp_mem_ds :  1;
        unsigned int reserved_0        : 14;
        unsigned int _bm_              : 16;
    } reg;
} miniisp_top_lpctrl_mem_lpctrl_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int miniisp_mem_sd_ack :  1;
        unsigned int miniisp_mem_ds_ack :  1;
        unsigned int reserved_0         : 30;
    } reg;
} miniisp_top_lpctrl_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_0 : 32;
    } reg;
} miniisp_top_lpctrl_mem_cfg_reg_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_1 : 32;
    } reg;
} miniisp_top_lpctrl_mem_cfg_reg_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_ctrl_bus_2 : 32;
    } reg;
} miniisp_top_lpctrl_mem_cfg_reg_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_miniisp_top_lpctrl_tail : 32;
    } reg;
} miniisp_top_lpctrl_tail_t;

#endif
