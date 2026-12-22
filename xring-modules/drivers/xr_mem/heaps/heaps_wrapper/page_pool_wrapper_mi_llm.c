// SPDX-License-Identifier: GPL-2.0
/*
 * DMA BUF page pool system
 *
 * Copyright (C) 2020 Linaro Ltd.
 *
 * Based on the ION page pool code
 * Copyright (C) 2011 Google, Inc.
 */
#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/mm_types.h>
#include <linux/types.h>
#include "../page_pool.h"
#include "page_pool_wrapper_mi_llm.h"

EXPORT_TRACEPOINT_SYMBOL_GPL(mi_alloc_pre_compact_page);
EXPORT_TRACEPOINT_SYMBOL_GPL(mi_smart_refill_pool_shrink);

void xr_page_pool_update_extend_data(void)
{
	struct dmabuf_page_pool *pool = NULL;
	struct mi_smart_refill_data *data;
	struct list_head *pool_list = NULL;
	struct mutex *pool_list_lock = NULL;

	pool_list = xr_get_page_pool_list();
	pool_list_lock = xr_get_page_pool_list_lock();
	mutex_lock(pool_list_lock);
	list_for_each_entry(pool, pool_list, list) {
		if (!pool_sr_data_valid(pool))
			continue;
		data = pool_sr_data(pool);
		data->count = pool->count[POOL_LOWPAGE];
	}
	mutex_unlock(pool_list_lock);
}

void xr_page_pool_init_extend_data(struct dmabuf_page_pool *pool)
{
	struct mi_smart_refill_data *data;

	pool->sr_data = kzalloc(sizeof(struct mi_smart_refill_data), GFP_KERNEL);
	if (!pool->sr_data)
		return;

	data = pool_sr_data(pool);
	data->id = -1;
	data->order = pool->order;
}

void trace_page_pool_shrinker(struct dmabuf_page_pool *pool, int *nr_to_scan)
{
	int nr_to_scan_org = *nr_to_scan;

	trace_mi_smart_refill_pool_shrink(pool->sr_data,
		pool->gfp_mask, pool->count[POOL_LOWPAGE], nr_to_scan);

	pr_debug("low_lat_mem order %u nr_to_scan %d(%d)\n", pool->order, *nr_to_scan, nr_to_scan_org);
}

void trace_page_pool_alloc_stat(void *data, struct page *page, int dmabuf_alloc_from_buddy)
{
	trace_mi_smart_refill_alloc(data, page, dmabuf_alloc_from_buddy);
}

struct dmabuf_page_pool *xr_page_pool_find_byid(int id)
{
	struct dmabuf_page_pool *pool = NULL;
	struct mi_smart_refill_data *data;
	int found = 0;
	struct list_head *pool_list = NULL;
	struct mutex *pool_list_lock = NULL;

	pool_list = xr_get_page_pool_list();
	pool_list_lock = xr_get_page_pool_list_lock();
	mutex_lock(pool_list_lock);
	list_for_each_entry(pool, pool_list, list) {
		if (!pool_sr_data_valid(pool)) {
			pr_debug("low_lat_mem: find_pool data is null\n");
			continue;
		}
		data = pool_sr_data(pool);
		if (id == data->id) {
			found = 1;
			pr_debug("low_lat_mem: find_pool id=%d\n", id);
			break;
		}
	}
	mutex_unlock(pool_list_lock);

	return found ? pool : NULL;
}
EXPORT_SYMBOL_GPL(xr_page_pool_find_byid);

void mi_smart_refill_update(void)
{
	struct dmabuf_page_pool *pool = NULL;
	struct mi_smart_refill_data *data;
	struct list_head *pool_list = NULL;

	pool_list = xr_get_page_pool_list();
	list_for_each_entry(pool, pool_list, list) {
		if (!pool_sr_data_valid(pool))
			continue;
		data = pool_sr_data(pool);
		data->count = pool->count[POOL_LOWPAGE];
	}
}
EXPORT_SYMBOL_GPL(mi_smart_refill_update);

void mi_smart_refill_pools_init(struct list_head *list, int *dmabuf_pool_nums)
{
	struct dmabuf_page_pool *pool = NULL;
	struct mi_smart_refill_data *data;
	struct list_head *pool_list = NULL;
	struct mutex *pool_list_lock = NULL;

	pool_list = xr_get_page_pool_list();
	pool_list_lock = xr_get_page_pool_list_lock();
	*dmabuf_pool_nums = 0;
	mutex_lock(pool_list_lock);
	list_for_each_entry(pool, pool_list, list) {
		if (!pool_sr_data_valid(pool))
			continue;
		data = pool_sr_data(pool);
		if (data->active) {
			list_add(&data->list, list);
			(*dmabuf_pool_nums)++;
		}
	}
	mutex_unlock(pool_list_lock);
}
EXPORT_SYMBOL_GPL(mi_smart_refill_pools_init);
