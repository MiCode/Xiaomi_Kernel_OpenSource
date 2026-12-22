/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for miniisp_top_sctrl
 *
 */

#ifndef __MINIISP_TOP_SCTRL_REGIF_H__
#define __MINIISP_TOP_SCTRL_REGIF_H__

#define MINIISP_TOP_SCTRL_VERSION                                 0x2000
#define MINIISP_TOP_SCTRL_PARTID                                  0x2004
#define MINIISP_TOP_SCTRL_PARTID_SC_PARTID_SHIFT                                 0
#define MINIISP_TOP_SCTRL_PARTID_SC_PARTID_MASK                                  0x0000000f
#define MINIISP_TOP_SCTRL_PRIVATE                                 0x2010
#define MINIISP_TOP_SCTRL_PRIVATE_PRIVATE_KEY_CTRL_MINIISP0_SHIFT                0
#define MINIISP_TOP_SCTRL_PRIVATE_PRIVATE_KEY_CTRL_MINIISP0_MASK                 0x00000001
#define MINIISP_TOP_SCTRL_PRIVATE_PRIVATE_KEY_CTRL_MINIISP1_SHIFT                1
#define MINIISP_TOP_SCTRL_PRIVATE_PRIVATE_KEY_CTRL_MINIISP1_MASK                 0x00000002
#define MINIISP_TOP_SCTRL_FLUX                                    0x2014
#define MINIISP_TOP_SCTRL_FLUX_MINIISP_FLUX_REQ_W_SHIFT                          0
#define MINIISP_TOP_SCTRL_FLUX_MINIISP_FLUX_REQ_W_MASK                           0x0000007f
#define MINIISP_TOP_SCTRL_TAIL                                    0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} miniisp_top_sctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_partid  :  4;
        unsigned int reserved_0 : 28;
    } reg;
} miniisp_top_sctrl_partid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int private_key_ctrl_miniisp0 :  1;
        unsigned int private_key_ctrl_miniisp1 :  1;
        unsigned int reserved_0                : 30;
    } reg;
} miniisp_top_sctrl_private_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int miniisp_flux_req_w :  7;
        unsigned int reserved_0         : 25;
    } reg;
} miniisp_top_sctrl_flux_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_miniisp_top_sctrl_tail : 32;
    } reg;
} miniisp_top_sctrl_tail_t;

#endif
