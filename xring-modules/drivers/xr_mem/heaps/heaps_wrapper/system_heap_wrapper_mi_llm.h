/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMA BUF PagePool implementation
 * Based on earlier ION code by Google
 *
 * Copyright (C) 2011 Google, Inc.
 * Copyright (C) 2020 Linaro Ltd.
 */

#ifndef _SYSTEM_HEAP_WRAPPER_MI_LLM_H
#define _SYSTEM_HEAP_WRAPPER_MI_LLM_H

#include "../page_pool.h"
#include "../system_heap.h"
#include <linux/os-mem/mi_low_lat_mem/mi_dmabuf_smart_refill.h>

void xr_system_heap_pool_refill_active(struct dmabuf_page_pool **pool_list, int num_order);
void trace_system_heap_refill_sg_free(void **data, int orders, struct page *page);
void trace_system_heap_refill_deferred_free(void **data, int orders, struct page *page);
void xr_system_heap_pool_get_extend_data(void **data, struct dmabuf_page_pool **pool_list, int num_order);
void mi_smart_refill_dynamic_page_pool_refill(int id, int count);

#endif
