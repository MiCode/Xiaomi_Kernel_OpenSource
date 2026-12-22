/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for npu_sid_ns
 *
 */

#ifndef __NPU_SID_NS_REGIF_H__
#define __NPU_SID_NS_REGIF_H__

#define NPU_SID_NS_VERSION                        0x0000
#define NPU_SID_NS_VDSP_ID_MMU_SID_NS             0x0004
#define NPU_SID_NS_VDSP_ID_MMU_SID_NS_MMUSID_AW_OUT_VDSP_ID_NS_SHIFT   0
#define NPU_SID_NS_VDSP_ID_MMU_SID_NS_MMUSID_AW_OUT_VDSP_ID_NS_MASK    0x000000ff
#define NPU_SID_NS_VDSP_ID_MMU_SID_NS_MMUSID_AR_OUT_VDSP_ID_NS_SHIFT   8
#define NPU_SID_NS_VDSP_ID_MMU_SID_NS_MMUSID_AR_OUT_VDSP_ID_NS_MASK    0x0000ff00
#define NPU_SID_NS_VDSP_IDMA_MMU_SID_NS           0x0008
#define NPU_SID_NS_VDSP_IDMA_MMU_SID_NS_MMUSID_AW_OUT_VDSP_DMA_NS_SHIFT 0
#define NPU_SID_NS_VDSP_IDMA_MMU_SID_NS_MMUSID_AW_OUT_VDSP_DMA_NS_MASK  0x000000ff
#define NPU_SID_NS_VDSP_IDMA_MMU_SID_NS_MMUSID_AR_OUT_VDSP_DMA_NS_SHIFT 8
#define NPU_SID_NS_VDSP_IDMA_MMU_SID_NS_MMUSID_AR_OUT_VDSP_DMA_NS_MASK  0x0000ff00

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} npu_sid_ns_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmusid_aw_out_vdsp_id_ns :  8;
        unsigned int mmusid_ar_out_vdsp_id_ns :  8;
        unsigned int reserved_0               : 16;
    } reg;
} npu_sid_ns_vdsp_id_mmu_sid_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mmusid_aw_out_vdsp_dma_ns :  8;
        unsigned int mmusid_ar_out_vdsp_dma_ns :  8;
        unsigned int reserved_0                : 16;
    } reg;
} npu_sid_ns_vdsp_idma_mmu_sid_ns_t;

#endif
