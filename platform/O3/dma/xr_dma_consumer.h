/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */
#ifndef __AP_DMA_CONSUMER_H__
#define __AP_DMA_CONSUMER_H__

#define NON_DMA_PER_CFG         0x0
#define USE_DMA_PER_CFG         0x1

#define DMA_CHAN_DISABLE_DEF    0x0
#define DMA_CHAN_FORCE_ABORT    0x1

#define DMA_CHAN_DEF_MSIZE      0x0
#define DMA_CHAN_CUSTOM_MSIZE   0x1

#define DMA_CHAN_DEF_HW_SH      0x0
#define DMA_CHAN_CUSTOM_HW_SH   0x1

enum {
        DMA_MSIZE_BURST_TRANS_LEN_1    = 0,
        DMA_MSIZE_BURST_TRANS_LEN_4,
        DMA_MSIZE_BURST_TRANS_LEN_8,
        DMA_MSIZE_BURST_TRANS_LEN_16,
        DMA_MSIZE_BURST_TRANS_LEN_32,
        DMA_MSIZE_BURST_TRANS_LEN_64,
        DMA_MSIZE_BURST_TRANS_LEN_128,
        DMA_MSIZE_BURST_TRANS_LEN_256,
        DMA_MSIZE_BURST_TRANS_LEN_512,
        DMA_MSIZE_BURST_TRANS_LEN_1024
};

struct xr_dma_peripheral_config {
        unsigned int dma_per_cfg_flag;
        unsigned int per_hw_handshake_flag;
        unsigned int per_hw_handshake;
        unsigned int force_abort;
        unsigned int custom_msize_flag;
        unsigned int src_msize;
        unsigned int dst_msize;
};

#endif
