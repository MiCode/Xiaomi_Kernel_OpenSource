/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for isp_sys_nsec_ctrl
 *
 */

#ifndef __ISP_SYS_NSEC_CTRL_REGIF_H__
#define __ISP_SYS_NSEC_CTRL_REGIF_H__

#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL0                  0x0000
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL1                  0x0004
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL2                  0x0008
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL3                  0x000c
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL4                  0x0010
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL5                  0x0014
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL6                  0x0018
#define ISP_SYS_NSEC_CTRL_SOFTWARE_DEBUG_CONTROL7                  0x001c
#define ISP_SYS_NSEC_CTRL_REG_SCAN_VERSION                         0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl0   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl1   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl2   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl3   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl4   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl5   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl6   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sw_ctrl7   : 32;
    } reg;
} isp_sys_nsec_ctrl_software_debug_control7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_scan_version : 32;
    } reg;
} isp_sys_nsec_ctrl_reg_scan_version_t;

#endif
