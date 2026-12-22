// SPDX-License-Identifier: GPL-2.0
/*
 * DMA BUF page pool system
 *
 * Copyright (C) 2020 Linaro Ltd.
 *
 * Based on the ION page pool code
 * Copyright (C) 2011 Google, Inc.
 */

#include <linux/atomic.h>

#include "system_heap_wrapper_mi_llm.h"
#include "page_pool_wrapper_mi_llm.h"

#define SR_ORDER_9 8
#define SR_ORDER_4 4
#define SR_ORDER_9_THRESHOLD 50
#define SR_ORDER_4_THRESHOLD 500

#define CREATE_TRACE_POINTS
#include <trace/events/mi_low_lat_mem.h>
#undef CREATE_TRACE_POINTS

EXPORT_TRACEPOINT_SYMBOL_GPL(mi_smart_refill_alloc);
EXPORT_TRACEPOINT_SYMBOL_GPL(mi_smart_refill_deferred_free);
EXPORT_TRACEPOINT_SYMBOL_GPL(mi_smart_refill_sg_free);
static atomic_t mi_smart_refill_id = ATOMIC_INIT(0);

void xr_system_heap_pool_get_extend_data(void **data,
					 struct dmabuf_page_pool **pool_list,
					 int num_order)
{
	int i;

	for (i = 0; i < num_order; i++)
		data[i] = pool_list[i]->sr_data;
}

void xr_system_heap_pool_refill_active(struct dmabuf_page_pool **pool_list,
					int num_order)
{
	int i;
	struct mi_smart_refill_data *data;

	for (i = 0; i < num_order; i++) {
		if (pool_list[i]->order) {
			data = (struct mi_smart_refill_data *)(pool_list[i]->sr_data);
			if (!data) {
				pr_warn("low_lat_mem: pool[%d] sr_data is NULL, skip\n", i);
				continue;
			}
			data->active = 1;
			data->id = atomic_inc_return(&mi_smart_refill_id) - 1;
		}
	}
}

void trace_system_heap_refill_deferred_free(void **data, int orders,
					    struct page *page)
{
	trace_mi_smart_refill_deferred_free(data, orders, page);
}

void trace_system_heap_refill_sg_free(void **data, int orders,
				      struct page *page)
{
	trace_mi_smart_refill_sg_free(data, orders, page);
}

void mi_smart_refill_dynamic_page_pool_refill(int id, int count)
{
	struct page *page;
	struct dmabuf_page_pool *pool;
	int count_l = 0;
	int count_org = 0;
	struct mi_smart_refill_data *data;
	int pre_count = 0;
	int threshold = 0;
	int need = 0;
	unsigned int fill_mark = 0;
	unsigned int low_mark = 0;
	u64 bytes = 0;

	pool = (struct dmabuf_page_pool *)xr_page_pool_find_byid(id);
	if (IS_ERR_OR_NULL(pool)) {
		pr_warn("low_lat_mem: dynamic_refill pool err\n");
		return;
	}
	count_org = pool->count[POOL_LOWPAGE];
	data = (struct mi_smart_refill_data *)(pool->sr_data);
	if (IS_ERR_OR_NULL(data) || !data->active) {
		pr_warn("low_lat_mem: dynamic_refill pool inactive\n");
		return;
	}
	if (!pool->order) {
		pr_warn("low_lat_mem: dynamic_refill pool order is 0\n");
		return;
	}
	if (pool->order == SR_ORDER_9)
		threshold = SR_ORDER_9_THRESHOLD;
	else if (pool->order == SR_ORDER_4)
		threshold = SR_ORDER_4_THRESHOLD;
	if (threshold > 0) {
		need = max(count, threshold);

		if (need > count_org)
			count_l = need - count_org;
	}
	if (count_l <= 0)
		goto out;

	while (count_l--) {
		page = NULL;
		trace_mi_alloc_pre_compact_page(
			pool->gfp_mask, pool->order, &page);
		if (IS_ERR_OR_NULL(page))
			break;
		pre_count++;
		xr_dmabuf_page_pool_free(pool, page);
	}

	if (need > 0) {
		bytes = (u64)need * ((u64)1 << pool->order) * PAGE_SIZE;
		if (bytes > UINT_MAX)
			bytes = UINT_MAX;
		fill_mark = (unsigned int)bytes;
		if (fill_mark > PAGE_SIZE)
			low_mark = fill_mark - PAGE_SIZE;
		else
			low_mark = 1;
		dmabuf_page_pool_set_watermark(pool, fill_mark, low_mark);
		if (id == NUM_ORDERS - 1 - 1)
			wakeup_refill_thread();
	}

out:
	pr_info("low_lat_mem: %s id %d count:%d pre_count:%d order:%u (p_cnt-b_cnt:%llu-%llu)\n",
		__func__, id, count, pre_count, pool->order,
		data->dmabuf_alloc_from_pool_cnt,
		data->dmabuf_alloc_from_buddy_cnt);
}
EXPORT_SYMBOL_GPL(mi_smart_refill_dynamic_page_pool_refill);
