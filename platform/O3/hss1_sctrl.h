/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for hss1_sctrl
 *
 */

#ifndef __HSS1_SCTRL_REGIF_H__
#define __HSS1_SCTRL_REGIF_H__

#define HSS1_SCTRL_USBDP_MEM_DS_CTRL                    0x0000
#define HSS1_SCTRL_USBDP_MEM_DS_ACK                     0x0004
#define HSS1_SCTRL_HSS1_NOC_MEM_DS_CTRL                 0x0008
#define HSS1_SCTRL_HSS1_NOC_MEM_DS_ACK                  0x000c
#define HSS1_SCTRL_HSS1_NOC_MEM_CTRL_BUS0               0x0010
#define HSS1_SCTRL_HSS1_NOC_MEM_CTRL_BUS1               0x0014
#define HSS1_SCTRL_HSS1_NOC_MEM_CTRL_BUS2               0x0018
#define HSS1_SCTRL_HSS1_PERF_CFG                        0x001c
#define HSS1_SCTRL_HSS1_PERF_CFG_USB_AXI_PERF_GATE_BYPASS_SHIFT                0
#define HSS1_SCTRL_HSS1_PERF_CFG_USB_AXI_PERF_GATE_BYPASS_MASK                 0x00000001
#define HSS1_SCTRL_HSS1_PERF_CFG_UFS_AXI_PERF_GATE_BYPASS_SHIFT                1
#define HSS1_SCTRL_HSS1_PERF_CFG_UFS_AXI_PERF_GATE_BYPASS_MASK                 0x00000002
#define HSS1_SCTRL_HSS1_PERF_STATUS                     0x0020
#define HSS1_SCTRL_HSS1_PERF_STATUS_USB_AXI_PERF_IDLE_FLAG_SHIFT               0
#define HSS1_SCTRL_HSS1_PERF_STATUS_USB_AXI_PERF_IDLE_FLAG_MASK                0x00000001
#define HSS1_SCTRL_HSS1_PERF_STATUS_UFS_AXI_PERF_IDLE_FLAG_SHIFT               1
#define HSS1_SCTRL_HSS1_PERF_STATUS_UFS_AXI_PERF_IDLE_FLAG_MASK                0x00000002
#define HSS1_SCTRL_HSS1_TESTPIN_SEL                     0x0024
#define HSS1_SCTRL_HSS1_TESTPIN_SEL_HSS1_TESTPIN_SEL_SHIFT                     0
#define HSS1_SCTRL_HSS1_TESTPIN_SEL_HSS1_TESTPIN_SEL_MASK                      0x00000003
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_CLEAR              0x3000
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_CLEAR_HSS1_APB_NSFW_CLEAR_SHIFT           0
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_0           0x3004
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_0_HSS1_APB_NSFW_PERROR_ERROR_SHIFT 0
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_0_HSS1_APB_NSFW_PERROR_ERROR_MASK  0x00000001
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_0_HSS1_APB_NSFW_PERROR_MID_SHIFT   8
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_0_HSS1_APB_NSFW_PERROR_MID_MASK    0x0000ff00
#define HSS1_SCTRL_HSS1_APB_CFG_NSFW_STATUS_1           0x3008
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_CLEAR              0x300c
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_CLEAR_HSS1_AXI_NSFW_CLEAR_SHIFT           0
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_0           0x3010
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_0_HSS1_AXI_NSFW_AWERROR_ERROR_SHIFT 0
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_0_HSS1_AXI_NSFW_AWERROR_ERROR_MASK  0x00000001
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_0_HSS1_AXI_NSFW_AWERROR_MID_SHIFT  8
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_0_HSS1_AXI_NSFW_AWERROR_MID_MASK   0x0000ff00
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_1           0x3014
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_2           0x3018
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_2_HSS1_AXI_NSFW_ARERROR_ERROR_SHIFT 0
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_2_HSS1_AXI_NSFW_ARERROR_ERROR_MASK  0x00000001
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_2_HSS1_AXI_NSFW_ARERROR_MID_SHIFT  8
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_2_HSS1_AXI_NSFW_ARERROR_MID_MASK   0x0000ff00
#define HSS1_SCTRL_HSS1_AXI_CFG_NSFW_STATUS_3           0x301c
#define HSS1_SCTRL_HSS1_EDA_SIMUL                       0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} hss1_sctrl_usbdp_mem_ds_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} hss1_sctrl_usbdp_mem_ds_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} hss1_sctrl_hss1_noc_mem_ds_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0 : 32;
    } reg;
} hss1_sctrl_hss1_noc_mem_ds_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_mem_cfg_reg_0 : 32;
    } reg;
} hss1_sctrl_hss1_noc_mem_ctrl_bus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_mem_cfg_reg_1 : 32;
    } reg;
} hss1_sctrl_hss1_noc_mem_ctrl_bus1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_noc_mem_cfg_reg_2 : 32;
    } reg;
} hss1_sctrl_hss1_noc_mem_ctrl_bus2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usb_axi_perf_gate_bypass :  1;
        unsigned int ufs_axi_perf_gate_bypass :  1;
        unsigned int reserved_0               : 30;
    } reg;
} hss1_sctrl_hss1_perf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usb_axi_perf_idle_flag :  1;
        unsigned int ufs_axi_perf_idle_flag :  1;
        unsigned int reserved_0             : 30;
    } reg;
} hss1_sctrl_hss1_perf_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_testpin_sel :  2;
        unsigned int reserved_0       : 30;
    } reg;
} hss1_sctrl_hss1_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_apb_nsfw_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} hss1_sctrl_hss1_apb_cfg_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_apb_nsfw_perror_error :  1;
        unsigned int reserved_0                 :  7;
        unsigned int hss1_apb_nsfw_perror_mid   :  8;
        unsigned int reserved_1                 : 16;
    } reg;
} hss1_sctrl_hss1_apb_cfg_nsfw_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_apb_nsfw_perror_addr : 32;
    } reg;
} hss1_sctrl_hss1_apb_cfg_nsfw_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_axi_nsfw_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} hss1_sctrl_hss1_axi_cfg_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_axi_nsfw_awerror_error :  1;
        unsigned int reserved_0                  :  7;
        unsigned int hss1_axi_nsfw_awerror_mid   :  8;
        unsigned int reserved_1                  : 16;
    } reg;
} hss1_sctrl_hss1_axi_cfg_nsfw_status_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_axi_nsfw_awerror_addr : 32;
    } reg;
} hss1_sctrl_hss1_axi_cfg_nsfw_status_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_axi_nsfw_arerror_error :  1;
        unsigned int reserved_0                  :  7;
        unsigned int hss1_axi_nsfw_arerror_mid   :  8;
        unsigned int reserved_1                  : 16;
    } reg;
} hss1_sctrl_hss1_axi_cfg_nsfw_status_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_axi_nsfw_arerror_addr : 32;
    } reg;
} hss1_sctrl_hss1_axi_cfg_nsfw_status_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_eda_simul : 32;
    } reg;
} hss1_sctrl_hss1_eda_simul_t;

#endif
