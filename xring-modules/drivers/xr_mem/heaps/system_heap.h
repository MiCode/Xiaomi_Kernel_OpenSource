/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMABUF System heap exporter
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#ifndef __DMABUF_SYSTEM_HEAP_H__
#define __DMABUF_SYSTEM_HEAP_H__

#include "xring_heaps.h"

#ifdef CONFIG_XRING_SMMU_CONTIGUOUS
#define NUM_ORDERS 4
#else
#define NUM_ORDERS 3
#endif

int xr_system_heap_create(struct xring_heap_platform_data *data);

struct dmabuf_page_pool;
void xr_system_pool_set_reserved_pages(int pages, unsigned int order);
int xr_system_pool_get_count(void);
struct dmabuf_page_pool *xr_system_pool_get(int index);
void wakeup_refill_thread(void);

#endif
