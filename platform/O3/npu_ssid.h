/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_ssid
 *
 */

#ifndef __NPU_SSID_REGIF_H__
#define __NPU_SSID_REGIF_H__

#define NPU_SSID_VERSION                     0x0000
#define NPU_SSID_VDSP_ID_MMUSSID_S           0x0004
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSIDV_AW_OUT_VDSP_ID_S_SHIFT   0
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSIDV_AW_OUT_VDSP_ID_S_MASK    0x00000001
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSID_AW_OUT_VDSP_ID_S_SHIFT    1
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSID_AW_OUT_VDSP_ID_S_MASK     0x000001fe
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSIDV_AR_OUT_VDSP_ID_S_SHIFT   9
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSIDV_AR_OUT_VDSP_ID_S_MASK    0x00000200
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSID_AR_OUT_VDSP_ID_S_SHIFT    10
#define NPU_SSID_VDSP_ID_MMUSSID_S_MMUSSID_AR_OUT_VDSP_ID_S_MASK     0x0003fc00
#define NPU_SSID_VDSP_IDMA_MMUSSID_S         0x0008
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSIDV_AW_OUT_VDSP_DMA_S_SHIFT 0
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSIDV_AW_OUT_VDSP_DMA_S_MASK  0x00000001
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSID_AW_OUT_VDSP_DMA_S_SHIFT 1
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSID_AW_OUT_VDSP_DMA_S_MASK  0x000001fe
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSIDV_AR_OUT_VDSP_DMA_S_SHIFT 9
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSIDV_AR_OUT_VDSP_DMA_S_MASK  0x00000200
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSID_AR_OUT_VDSP_DMA_S_SHIFT 10
#define NPU_SSID_VDSP_IDMA_MMUSSID_S_MMUSSID_AR_OUT_VDSP_DMA_S_MASK  0x0003fc00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_ssid_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmussidv_aw_out_vdsp_id_s :  1;
        unsigned int mmussid_aw_out_vdsp_id_s  :  8;
        unsigned int mmussidv_ar_out_vdsp_id_s :  1;
        unsigned int mmussid_ar_out_vdsp_id_s  :  8;
        unsigned int reserved_0                : 14;
    } reg;
} npu_ssid_vdsp_id_mmussid_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmussidv_aw_out_vdsp_dma_s :  1;
        unsigned int mmussid_aw_out_vdsp_dma_s  :  8;
        unsigned int mmussidv_ar_out_vdsp_dma_s :  1;
        unsigned int mmussid_ar_out_vdsp_dma_s  :  8;
        unsigned int reserved_0                 : 14;
    } reg;
} npu_ssid_vdsp_idma_mmussid_s_t;

#endif
