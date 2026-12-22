/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __XRING_SLC_INTERNAL_H__
#define __XRING_SLC_INTERNAL_H__

#include <linux/pgtable.h>
#include "soc/xring/xring_slc_helper.h"

#define NR_SLC_SLICE 4

enum ecc_err_type {
	ECC_ERR_CLR = 0,
	ECC_1BIT_TRIGGER = 1,
	ECC_2BIT_TRIGGER = 2,
	ECC_DMEM_1BIT_TRIGGER = 3,
	ECC_DMEM_2BIT_TRIGGER = 4,
	ECC_DBMEM_1BIT_TRIGGER = 5,
	ECC_DBMEM_2BIT_TRIGGER = 6,
	ECC_TRIGGER_MAX = 7,
};

#if IS_ENABLED(CONFIG_XRING_SLC)
unsigned int dma_get_attr_partid(unsigned long attr);
unsigned long dma_set_attr_partid(unsigned long attr, enum slc_partid partid);
void slc_buf_release(phys_addr_t start, phys_addr_t end, enum slc_partid id);
#else
static inline unsigned int dma_get_attr_partid(unsigned long attr) { return 0; }
static inline unsigned long dma_set_attr_partid(unsigned long attr, enum slc_partid partid) { return attr; }
static inline void slc_buf_release(phys_addr_t start, phys_addr_t end, enum slc_partid id) { return; }
#endif

#endif /* __XRING_SLC_INTERNAL_H__ */
