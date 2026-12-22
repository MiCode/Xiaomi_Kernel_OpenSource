/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMA BUF PagePool implementation
 * Based on earlier ION code by Google
 *
 * Copyright (C) 2011 Google, Inc.
 * Copyright (C) 2020 Linaro Ltd.
 */

#ifndef _SYSTEM_HEAP_WRAPPER_H
#define _SYSTEM_HEAP_WRAPPER_H

#if IS_ENABLED(CONFIG_XR_SUPPORT_MI_LOW_LAT_MEM)

#include "system_heap_wrapper_mi_llm.h"

#else
/* xring default define */
static inline void xr_system_heap_pool_refill_active(struct dmabuf_page_pool **pool_list, int num_order) { }
static inline void trace_system_heap_refill_sg_free(void **data, int orders, struct page *page) { }
static inline void trace_system_heap_refill_deferred_free(void **data, int orders, struct page *page) { }
static inline void xr_system_heap_pool_get_extend_data(void **data, struct dmabuf_page_pool **pool_list, int num_order) { }

#endif

#endif
