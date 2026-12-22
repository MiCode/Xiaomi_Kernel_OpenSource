/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMA BUF PagePool implementation
 * Based on earlier ION code by Google
 *
 * Copyright (C) 2011 Google, Inc.
 * Copyright (C) 2020 Linaro Ltd.
 */

#ifndef _PAGE_POOL_WRAPPER_MI_LLM_H
#define _PAGE_POOL_WRAPPER_MI_LLM_H

#include "../page_pool.h"
#include <linux/os-mem/mi_low_lat_mem/mi_dmabuf_smart_refill.h>
#include <trace/events/mi_low_lat_mem.h>

static inline struct mi_smart_refill_data *pool_sr_data(struct dmabuf_page_pool *pool)
{
	return (struct mi_smart_refill_data *)pool->sr_data;
}

static inline bool pool_sr_data_valid(struct dmabuf_page_pool *pool)
{
	return pool->sr_data && !IS_ERR(pool->sr_data);
}

struct dmabuf_page_pool *xr_page_pool_find_byid(int id);
void mi_smart_refill_pools_init(struct list_head *list, int *dmabuf_pool_nums);
void mi_smart_refill_update(void);

void xr_page_pool_update_extend_data(void);
void xr_page_pool_init_extend_data(struct dmabuf_page_pool *pool);
void trace_page_pool_shrinker(struct dmabuf_page_pool *pool, int *nr_to_scan);
void trace_page_pool_alloc_stat(void *data, struct page *page, int dmabuf_alloc_from_buddy);

#endif
