/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for uart_dma
 *
 */

#ifndef __UART_DMA_REGIF_H__
#define __UART_DMA_REGIF_H__

#define UART_DMA_DMA_REQ_INTR_MASK         0x0100
#define UART_DMA_DMA_REQ_INTR_MASK_DMA_REQ_INTR_MASK_SHIFT 0
#define UART_DMA_DMA_REQ_INTR_MASK_DMA_REQ_INTR_MASK_MASK  0x00000003
#define UART_DMA_DMA_TX_REQ_INTR           0x0104
#define UART_DMA_DMA_TX_REQ_INTR_DMA_TX_REQ_INTR_CLR_SHIFT 0
#define UART_DMA_DMA_TX_REQ_INTR_DMA_TX_REQ_INTR_CLR_MASK  0x00000001
#define UART_DMA_DMA_RX_REQ_INTR           0x0108
#define UART_DMA_DMA_RX_REQ_INTR_DMA_RX_REQ_INTR_CLR_SHIFT 0
#define UART_DMA_DMA_RX_REQ_INTR_DMA_RX_REQ_INTR_CLR_MASK  0x00000001
#define UART_DMA_INTR_DISTINGUISH          0x010c
#define UART_DMA_INTR_DISTINGUISH_INTR_DISTINGUISH_SHIFT  0
#define UART_DMA_INTR_DISTINGUISH_INTR_DISTINGUISH_MASK   0x00000007
#define UART_DMA_DMA_REQ_TIMEOUT           0x0110

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_req_intr_mask :  2;
        unsigned int reserved_0        : 30;
    } reg;
} uart_dma_dma_req_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_tx_req_intr_clr :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uart_dma_dma_tx_req_intr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_rx_req_intr_clr :  1;
        unsigned int reserved_0          : 31;
    } reg;
} uart_dma_dma_rx_req_intr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_distinguish :  3;
        unsigned int reserved_0       : 29;
    } reg;
} uart_dma_intr_distinguish_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_req_timeout : 32;
    } reg;
} uart_dma_dma_req_timeout_t;

#endif
