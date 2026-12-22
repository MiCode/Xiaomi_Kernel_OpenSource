/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMA BUF PagePool implementation
 * Based on earlier ION code by Google
 *
 * Copyright (C) 2011 Google, Inc.
 * Copyright (C) 2020 Linaro Ltd.
 */

#ifndef _PAGE_POOL_WRAPPER_H
#define _PAGE_POOL_WRAPPER_H

#include <linux/list.h>
#include "../page_pool.h"

#if IS_ENABLED(CONFIG_XR_SUPPORT_MI_LOW_LAT_MEM)

#include "page_pool_wrapper_mi_llm.h"

#else

/* xring default define */
static inline void xr_page_pool_update_extend_data(void) { }
static inline void xr_page_pool_init_extend_data(struct dmabuf_page_pool *pool) { }
static inline void trace_page_pool_shrinker(struct dmabuf_page_pool *pool, int *nr_to_scan) { }
static inline void trace_page_pool_alloc_stat(void *data, struct page *page, int dmabuf_alloc_from_buddy) { }

#endif


#endif
