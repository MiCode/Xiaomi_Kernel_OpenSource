/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for isp_acpu_intc
 *
 */

#ifndef __ISP_ACPU_INTC_REGIF_H__
#define __ISP_ACPU_INTC_REGIF_H__

#define ISP_ACPU_INTC_ACPU_SOFT_INTR_EVENT                          0x0000
#define ISP_ACPU_INTC_ACPU_SOFT_INTR_EVENT_ISP_ACPU_SOFT_INTR_EVENT_SHIFT                 0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_RAW                   0x0004
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_RAW_ISP_FE_TOP_HW_EVENT0_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_FORCE                 0x0008
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_FORCE_ISP_FE_TOP_HW_EVENT0_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_MASK                  0x000c
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR0_INT_STATUS                0x0010
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_RAW                   0x0014
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_RAW_ISP_FE_TOP_HW_EVENT1_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_FORCE                 0x0018
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_FORCE_ISP_FE_TOP_HW_EVENT1_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_MASK                  0x001c
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR1_INT_STATUS                0x0020
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_RAW                   0x0024
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_RAW_ISP_FE_TOP_HW_EVENT2_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_FORCE                 0x0028
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_FORCE_ISP_FE_TOP_HW_EVENT2_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_MASK                  0x002c
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR2_INT_STATUS                0x0030
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_RAW                   0x0034
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_RAW_ISP_FE_TOP_HW_EVENT3_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_FORCE                 0x0038
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_FORCE_ISP_FE_TOP_HW_EVENT3_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_MASK                  0x003c
#define ISP_ACPU_INTC_ISP_FE_TOP_HW_INTR3_INT_STATUS                0x0040
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_RAW                   0x0044
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_RAW_ISP_FE_HDR_HW_EVENT0_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_FORCE                 0x0048
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_FORCE_ISP_FE_HDR_HW_EVENT0_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_MASK                  0x004c
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR0_INT_STATUS                0x0050
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_RAW                   0x0054
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_RAW_ISP_FE_HDR_HW_EVENT1_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_FORCE                 0x0058
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_FORCE_ISP_FE_HDR_HW_EVENT1_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_MASK                  0x005c
#define ISP_ACPU_INTC_ISP_FE_HDR_HW_INTR1_INT_STATUS                0x0060
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_RAW                 0x0064
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_RAW_ISP_FE_HRES0_HW_EVENT0_RAW_SHIFT      0
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_FORCE               0x0068
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_FORCE_ISP_FE_HRES0_HW_EVENT0_RAW_SHIFT    0
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_MASK                0x006c
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR0_INT_STATUS              0x0070
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_RAW                 0x0074
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_RAW_ISP_FE_HRES0_HW_EVENT1_RAW_SHIFT      0
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_FORCE               0x0078
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_FORCE_ISP_FE_HRES0_HW_EVENT1_RAW_SHIFT    0
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_MASK                0x007c
#define ISP_ACPU_INTC_ISP_FE_HRES0_HW_INTR1_INT_STATUS              0x0080
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_RAW                 0x0084
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_RAW_ISP_FE_HRES1_HW_EVENT0_RAW_SHIFT      0
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_FORCE               0x0088
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_FORCE_ISP_FE_HRES1_HW_EVENT0_RAW_SHIFT    0
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_MASK                0x008c
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR0_INT_STATUS              0x0090
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_RAW                 0x0094
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_RAW_ISP_FE_HRES1_HW_EVENT1_RAW_SHIFT      0
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_FORCE               0x0098
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_FORCE_ISP_FE_HRES1_HW_EVENT1_RAW_SHIFT    0
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_MASK                0x009c
#define ISP_ACPU_INTC_ISP_FE_HRES1_HW_INTR1_INT_STATUS              0x00a0
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_RAW                       0x00a4
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_RAW_ISP_BEF_HW_EVENT_RAW_SHIFT                  0
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_FORCE                     0x00a8
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_FORCE_ISP_BEF_HW_EVENT_RAW_SHIFT                0
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_MASK                      0x00ac
#define ISP_ACPU_INTC_ISP_BEF_HW_INTR_INT_STATUS                    0x00b0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_RAW                       0x00b4
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_RAW_ISP_BE_HW_EVENT0_RAW_SHIFT                  0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_FORCE                     0x00b8
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_FORCE_ISP_BE_HW_EVENT0_RAW_SHIFT                0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_MASK                      0x00bc
#define ISP_ACPU_INTC_ISP_BE_HW_INTR0_INT_STATUS                    0x00c0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_RAW                       0x00c4
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_RAW_ISP_BE_HW_EVENT1_RAW_SHIFT                  0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_FORCE                     0x00c8
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_FORCE_ISP_BE_HW_EVENT1_RAW_SHIFT                0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_MASK                      0x00cc
#define ISP_ACPU_INTC_ISP_BE_HW_INTR1_INT_STATUS                    0x00d0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_RAW                       0x00d4
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_RAW_ISP_BE_HW_EVENT2_RAW_SHIFT                  0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_FORCE                     0x00d8
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_FORCE_ISP_BE_HW_EVENT2_RAW_SHIFT                0
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_MASK                      0x00dc
#define ISP_ACPU_INTC_ISP_BE_HW_INTR2_INT_STATUS                    0x00e0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_RAW                   0x00e4
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_RAW_ISP_PE_TOP_HW_EVENT0_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_FORCE                 0x00e8
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_FORCE_ISP_PE_TOP_HW_EVENT0_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_MASK                  0x00ec
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR0_INT_STATUS                0x00f0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_RAW                   0x00f4
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_RAW_ISP_PE_TOP_HW_EVENT1_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_FORCE                 0x00f8
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_FORCE_ISP_PE_TOP_HW_EVENT1_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_MASK                  0x00fc
#define ISP_ACPU_INTC_ISP_PE_TOP_HW_INTR1_INT_STATUS                0x0100
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_RAW                   0x0104
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_RAW_ISP_CVE_GA_HW_EVENT0_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_FORCE                 0x0108
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_FORCE_ISP_CVE_GA_HW_EVENT0_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_MASK                  0x010c
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR0_INT_STATUS                0x0110
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_RAW                   0x0114
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_RAW_ISP_CVE_GA_HW_EVENT1_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_FORCE                 0x0118
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_FORCE_ISP_CVE_GA_HW_EVENT1_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_MASK                  0x011c
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR1_INT_STATUS                0x0120
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_RAW                   0x0124
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_RAW_ISP_CVE_GA_HW_EVENT2_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_FORCE                 0x0128
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_FORCE_ISP_CVE_GA_HW_EVENT2_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_MASK                  0x012c
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_MASK_ISP_CVE_GA_HW_EVENT2_MASK_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_MASK_ISP_CVE_GA_HW_EVENT2_MASK_MASK         0x0000ffff
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_STATUS                0x0130
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_STATUS_ISP_CVE_GA_HW_EVENT2_STATUS_SHIFT    0
#define ISP_ACPU_INTC_ISP_CVE_GA_HW_INTR2_INT_STATUS_ISP_CVE_GA_HW_EVENT2_STATUS_MASK     0x0000ffff
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_RAW                   0x0134
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_RAW_ISP_CVE_LA_HW_EVENT0_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_FORCE                 0x0138
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_FORCE_ISP_CVE_LA_HW_EVENT0_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_MASK                  0x013c
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR0_INT_STATUS                0x0140
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_RAW                   0x0144
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_RAW_ISP_CVE_LA_HW_EVENT1_RAW_SHIFT          0
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_FORCE                 0x0148
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_FORCE_ISP_CVE_LA_HW_EVENT1_RAW_SHIFT        0
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_MASK                  0x014c
#define ISP_ACPU_INTC_ISP_CVE_LA_HW_INTR1_INT_STATUS                0x0150
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_RAW                    0x0154
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_RAW_ISP_ACPU_SOFT_EVENT_RAW_SHIFT            0
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_FORCE                  0x0158
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_FORCE_ISP_ACPU_SOFT_EVENT_RAW_SHIFT          0
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_MASK                   0x015c
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_MASK_ISP_ACPU_SOFT_EVENT_MASK_SHIFT          0
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_MASK_ISP_ACPU_SOFT_EVENT_MASK_MASK           0x000000ff
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_STATUS                 0x0160
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_STATUS_ISP_ACPU_SOFT_EVENT_STATUS_SHIFT      0
#define ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_STATUS_ISP_ACPU_SOFT_EVENT_STATUS_MASK       0x000000ff
#define ISP_ACPU_INTC_REG_SCAN_VERSION                              0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_acpu_soft_intr_event :  8;
        unsigned int reserved_0               : 24;
    } reg;
} isp_acpu_intc_acpu_soft_intr_event_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event2_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event2_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event2_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event2_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event3_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr3_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event3_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr3_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event3_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr3_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_top_hw_event3_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_top_hw_intr3_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hdr_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hdr_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres0_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres0_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_fe_hres1_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_fe_hres1_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_bef_hw_event_raw : 32;
    } reg;
} isp_acpu_intc_isp_bef_hw_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_bef_hw_event_raw : 32;
    } reg;
} isp_acpu_intc_isp_bef_hw_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_bef_hw_event_mask : 32;
    } reg;
} isp_acpu_intc_isp_bef_hw_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_bef_hw_event_status : 32;
    } reg;
} isp_acpu_intc_isp_bef_hw_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event2_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event2_raw : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event2_mask : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_be_hw_event2_status : 32;
    } reg;
} isp_acpu_intc_isp_be_hw_intr2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_pe_top_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_pe_top_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event2_raw : 16;
        unsigned int reserved_0               : 16;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr2_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event2_raw : 16;
        unsigned int reserved_0               : 16;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr2_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event2_mask : 16;
        unsigned int reserved_0                : 16;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr2_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_ga_hw_event2_status : 16;
        unsigned int reserved_0                  : 16;
    } reg;
} isp_acpu_intc_isp_cve_ga_hw_intr2_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr0_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event0_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr0_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event0_mask : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr0_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event0_status : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr0_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr1_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event1_raw : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr1_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event1_mask : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr1_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_cve_la_hw_event1_status : 32;
    } reg;
} isp_acpu_intc_isp_cve_la_hw_intr1_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_acpu_soft_event_raw :  8;
        unsigned int reserved_0              : 24;
    } reg;
} isp_acpu_intc_intr_isp_acpu_soft_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_acpu_soft_event_raw :  8;
        unsigned int reserved_0              : 24;
    } reg;
} isp_acpu_intc_intr_isp_acpu_soft_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_acpu_soft_event_mask :  8;
        unsigned int reserved_0               : 24;
    } reg;
} isp_acpu_intc_intr_isp_acpu_soft_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_acpu_soft_event_status :  8;
        unsigned int reserved_0                 : 24;
    } reg;
} isp_acpu_intc_intr_isp_acpu_soft_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_scan_version : 32;
    } reg;
} isp_acpu_intc_reg_scan_version_t;

#endif
