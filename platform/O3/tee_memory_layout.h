/*
 * Copyright (C) 2025 Xiaomi Inc. All rights reserved
 *
 */
#ifndef __TEE_MEMORY_LAYOUT__
#define __TEE_MEMORY_LAYOUT__

#include "memory_layout.h"

#define TEE_MEM_BASEADDR                        (0x16a00000)
#define TEE_MEM_SIZE                            (0xc000000)

#define SPI_DMA_CHAN_BUF_SIZE_MAX               (300 * 1024)
#define SPI_CHANNEL_NUM_MAX                     (3)
#define SPI_CHANNEL_DOUBLE_DIRC                 (2)

#define TEE_MEM_SIZE_FOR_SPI                    (SPI_CHANNEL_NUM_MAX * SPI_CHANNEL_DOUBLE_DIRC * SPI_DMA_CHAN_BUF_SIZE_MAX)
#define TEE_MEM_SIZE_FOR_XRCC                   (512 * 1024)

#define TEEOS_MEM_SIZE                          (TEE_MEM_SIZE - TEE_MEM_SIZE_FOR_SPI - TEE_MEM_SIZE_FOR_XRCC)
#define TEEOS_MEM_OFFSET                        (0)
#define TEEOS_MEM_ADDR                          (TEE_MEM_BASEADDR + TEEOS_MEM_OFFSET)

#define TEEOS_SPI_MEM_SIZE                      (TEE_MEM_SIZE_FOR_SPI)
#define TEEOS_SPI_MEM_OFFSET                    (TEEOS_MEM_OFFSET + TEEOS_MEM_SIZE)
#define TEEOS_SPI_MEM_ADDR                      (TEE_MEM_BASEADDR + TEEOS_SPI_MEM_OFFSET)

#define TEEOS_XRCC_MEM_SIZE                     (TEE_MEM_SIZE_FOR_XRCC)
#define TEEOS_XRCC_MEM_OFFSET                   (TEEOS_SPI_MEM_OFFSET + TEEOS_SPI_MEM_SIZE)
#define TEEOS_XRCC_MEM_ADDR                     (TEE_MEM_BASEADDR + TEEOS_XRCC_MEM_OFFSET)

#endif
