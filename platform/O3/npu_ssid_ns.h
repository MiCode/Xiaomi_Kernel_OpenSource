/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_ssid_ns
 *
 */

#ifndef __NPU_SSID_NS_REGIF_H__
#define __NPU_SSID_NS_REGIF_H__

#define NPU_SSID_NS_VERSION                         0x0000
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS              0x0004
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSIDV_AW_OUT_VDSP_ID_NS_SHIFT   0
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSIDV_AW_OUT_VDSP_ID_NS_MASK    0x00000001
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSID_AW_OUT_VDSP_ID_NS_SHIFT    1
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSID_AW_OUT_VDSP_ID_NS_MASK     0x000001fe
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSIDV_AR_OUT_VDSP_ID_NS_SHIFT   9
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSIDV_AR_OUT_VDSP_ID_NS_MASK    0x00000200
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSID_AR_OUT_VDSP_ID_NS_SHIFT    10
#define NPU_SSID_NS_VDSP_ID_MMUSSID_NS_MMUSSID_AR_OUT_VDSP_ID_NS_MASK     0x0003fc00
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS            0x0008
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSIDV_AW_OUT_VDSP_DMA_NS_SHIFT 0
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSIDV_AW_OUT_VDSP_DMA_NS_MASK  0x00000001
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSID_AW_OUT_VDSP_DMA_NS_SHIFT 1
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSID_AW_OUT_VDSP_DMA_NS_MASK  0x000001fe
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSIDV_AR_OUT_VDSP_DMA_NS_SHIFT 9
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSIDV_AR_OUT_VDSP_DMA_NS_MASK  0x00000200
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSID_AR_OUT_VDSP_DMA_NS_SHIFT 10
#define NPU_SSID_NS_VDSP_IDMA_MMUSSID_NS_MMUSSID_AR_OUT_VDSP_DMA_NS_MASK  0x0003fc00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_ssid_ns_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmussidv_aw_out_vdsp_id_ns :  1;
        unsigned int mmussid_aw_out_vdsp_id_ns  :  8;
        unsigned int mmussidv_ar_out_vdsp_id_ns :  1;
        unsigned int mmussid_ar_out_vdsp_id_ns  :  8;
        unsigned int reserved_0                 : 14;
    } reg;
} npu_ssid_ns_vdsp_id_mmussid_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmussidv_aw_out_vdsp_dma_ns :  1;
        unsigned int mmussid_aw_out_vdsp_dma_ns  :  8;
        unsigned int mmussidv_ar_out_vdsp_dma_ns :  1;
        unsigned int mmussid_ar_out_vdsp_dma_ns  :  8;
        unsigned int reserved_0                  : 14;
    } reg;
} npu_ssid_ns_vdsp_idma_mmussid_ns_t;

#endif
