/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMA BUF PagePool implementation
 * Based on earlier ION code by Google
 *
 * Copyright (C) 2011 Google, Inc.
 * Copyright (C) 2020 Linaro Ltd.
 */

#ifndef _DMABUF_PAGE_POOL_H
#define _DMABUF_PAGE_POOL_H

#include <linux/mm_types.h>
#include <linux/types.h>
#include <linux/mutex.h>

#if IS_ENABLED(CONFIG_XRING_SLC)
#include "xring_slc_internal.h"
#endif

/* page types we track in the pool */
enum {
	POOL_LOWPAGE,      /* Clean lowmem pages */
	POOL_HIGHPAGE,     /* Clean highmem pages */

	POOL_TYPE_SIZE,
};

/**
 * struct dmabuf_page_pool - pagepool struct
 * @count[]:		array of number of pages of that type in the pool
 * @items[]:		array of list of pages of the specific type
 * @lock:		lock protecting this struct and especially the count
 *			item list
 * @gfp_mask:		gfp_mask to use from alloc
 * @order:		order of pages in the pool
 * @list:		list node for list of pools
 * @sr_data:		mi llm extend data
 *
 * Allows you to keep a pool of pre allocated pages to use
 */
struct dmabuf_page_pool {
	int count[POOL_TYPE_SIZE];
	struct list_head items[POOL_TYPE_SIZE];
	spinlock_t lock;
	gfp_t gfp_mask;
	unsigned int order;
	unsigned int reserved_pages;
	struct list_head list;
	unsigned int fill_mark;
	unsigned int low_mark;
	void *sr_data;
};

struct dmabuf_page_pool *xr_dmabuf_page_pool_create(gfp_t gfp_mask, unsigned int order);
void xr_dmabuf_page_pool_destroy(struct dmabuf_page_pool *pool);
struct page *xr_dmabuf_page_pool_alloc(struct dmabuf_page_pool *pool);
struct page *xr_dmabuf_page_pool_alloc_from_buddy(struct dmabuf_page_pool *pool);
void xr_dmabuf_page_pool_free(struct dmabuf_page_pool *pool, struct page *page);
void xr_dmabuf_page_pool_free_to_buddy(struct dmabuf_page_pool *pool, struct page *page);
void dmabuf_page_pool_set_reserved_pages(struct dmabuf_page_pool *pool, unsigned int reserved_pages);
void dmabuf_page_pool_dump(void);

/* get pool size in bytes */
unsigned long xr_dmabuf_page_pool_get_size(struct dmabuf_page_pool *pool);
int xr_dmabuf_pagepool_init_shrinker(void);
bool xring_dmabuf_pool_fill_ok(struct dmabuf_page_pool *pool);

/* page pool reserve enable interface */
int page_pool_get_resv_enabled(void);
void page_pool_set_resv_enabled(int enable);
struct page *xr_dmabuf_page_pool_alloc_from_pool(struct dmabuf_page_pool *pool);

struct mutex *xr_get_page_pool_list_lock(void);
struct list_head *xr_get_page_pool_list(void);

/*
 * dmabuf_page_pool_set_watermark - set per-pool refill watermarks
 * @pool:      target page pool
 * @fill_mark: refill target in bytes, refill stops when
 *             count[POOL_LOWPAGE] >= fill_mark / (PAGE_SIZE << order)
 * @low_mark:  refill trigger in bytes, refill starts when
 *             count[POOL_LOWPAGE] < low_mark / (PAGE_SIZE << order)
 *
 * Note: fill_mark/low_mark are compared against POOL_LOWPAGE count only,
 * while reserved_pages (shrinker protection) is compared against total
 * pool count (low + high). External modules should be aware of this
 * difference when configuring both watermarks and reserved_pages.
 *
 * Return: true on success, false if validation fails.
 */
bool dmabuf_page_pool_set_watermark(struct dmabuf_page_pool *pool, unsigned int fill_mark, unsigned int low_mark);

#endif /* _DMABUF_PAGE_POOL_H */
