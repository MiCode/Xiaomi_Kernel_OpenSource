// SPDX-License-Identifier: GPL-2.0
/*
 * DMABUF CPA heap exporter
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * Based on the ION carveout heap code
 * Copyright (C) 2011 Google, Inc.
 */

#include <linux/version.h>
#include <linux/dma-buf.h>
#include <linux/dma-mapping.h>
#include <linux/dma-heap.h>
#include <linux/err.h>
#include <linux/highmem.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/scatterlist.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/genalloc.h>
#include <linux/mmzone.h>
#include <linux/vmstat.h>
#include <linux/swap.h>
#include <linux/freezer.h>
#include <linux/list.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/sched.h>
#include <linux/cdev.h>
#include <asm/ptrace.h>
#include <asm/tlbflush.h>
#include <asm/cacheflush.h>
#include <asm/pgtable-types.h>
#include <asm/pgtable-prot.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/xhee_hvc/hvc_id.h>

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
#include "cpa_heap.h"
#endif
#include "linux/dccp.h"
#include "xr_dmabuf_pagepool.h"
#include "xring_heaps.h"
#include "xr_heap_tee_ops.h"
#include "soc/xring/xr_dmabuf_helper.h"
#include "soc/xring/xring_mem_adapter.h"

#define CPA_SIZE_320M_PAGE		81920
#define CPA_KILL_RECLAIM_RATIO	2
#define CPA_KP_FREEMEM_MODEL	0
#define CPA_KP_ZRAM_MODEL		1
#define MAX_RETRY_ALLOCATE_TIMES 1000
#define NUM_ORDERS ARRAY_SIZE(orders)
#define CPA_MIN_ORDER_IDX 2
#define HIGH_ORDER_GFP ((GFP_KERNEL | __GFP_ZERO | __GFP_NOWARN | __GFP_NORETRY) &	\
						~__GFP_DIRECT_RECLAIM)
#define LOW_ORDER_GFP (GFP_KERNEL | __GFP_NOWARN)

static unsigned int orders[] = {9, 4, 0};

struct dma_heap {
	const char *name;
	const struct dma_heap_ops *ops;
	void *priv;
	dev_t heap_devt;
	struct list_head list;
	struct cdev heap_cdev;
};

struct cpa_heap_buffer {
	struct xr_heap_buffer_header header;
	struct cpa_heap *cpa_heap;
	struct sg_table *sg_table;
	struct list_head attachments;
	struct mutex lock;
	size_t size;
	u64 sfd;
	atomic_t TEE_set;
	void (*free_callback)(struct cpa_heap_buffer *buffer);
};

struct cpa_heap {
	struct dma_heap *heap;
	struct mutex mutex;
	size_t heap_scene;
	atomic64_t alloc_size;
	struct device *dev;
	u32 heap_attr;
};

struct dma_heap_attachment {
	struct device *dev;
	struct sg_table *table;
	struct list_head list;
	bool mapped;
};

struct cpa_work_data {
	struct work_struct work;
	size_t size;
	struct cpa_heap *cpa_heap;
};

struct cpa_page_info {
	struct list_head pages;
	unsigned long num;
};

static struct cpa_work_data *cpa_mem_work_data;
static gfp_t order_flags[] = {HIGH_ORDER_GFP, LOW_ORDER_GFP, LOW_ORDER_GFP};
static int cpa_water_mark_ratio = 2;
static unsigned long system_low_watermark = (100 * SZ_1M) >> PAGE_SHIFT;
#if IS_ENABLED(CONFIG_XRING_HEAP_ALLOC_MAX_TIMEOUT)
static unsigned int cpa_alloc_timeout = INT_MAX; // ms
#else
static unsigned int cpa_alloc_timeout = 3000; // ms
#endif

static size_t order_to_size(unsigned int order)
{
	return (size_t)PAGE_SIZE << order;
}

static u64 xr_cpa_get_sfd(struct dma_buf *dmabuf)
{
	struct cpa_heap_buffer *buffer = NULL;
	struct cpa_heap *heap = NULL;

	buffer = dmabuf->priv;
	if (!buffer) {
		xrheap_err("dmabuf has no dma buffer!\n");
		return 0;
	}

	heap = buffer->cpa_heap;
	if (!heap) {
		xrheap_err("invalid dma buffer's heap!\n");
		return 0;
	}

	return buffer->sfd;
}

static void xr_prepare_fill_pool(struct cpa_heap *cpa_heap, size_t size)
{
	struct sg_table *table = NULL;
	size_t size_remaining = ALIGN(size, order_to_size(orders[CPA_MIN_ORDER_IDX]));
	int ret = 0;

	if (!size_remaining)
		return;

	table = kzalloc(sizeof(*table), GFP_KERNEL);
	if (!table)
		return;

	ret = xr_dmabuf_pagepool_alloc_for_buddy(table, size_remaining, orders[CPA_MIN_ORDER_IDX]);
	if (ret < 0) {
		xrheap_debug("fill less than size_remaining\n");
		goto alloc_fail;
	}

	xr_dmabuf_pagepool_free(table);
	xrheap_debug("input-size:%lu, pool-size: %ld\n", size, xr_dmabuf_pagepool_get_size_per_heap());

alloc_fail:
	kfree(table);
}

static void cpa_prepare_memory_for_work(struct work_struct *work)
{
	struct cpa_work_data *work_data = container_of(work, struct cpa_work_data, work);
	size_t size = work_data->size;

	xr_prepare_fill_pool(work_data->cpa_heap, size);
}

static int xr_cpa_pre_alloc(void *heap, size_t size, int action)
{
	long pool_size = xr_dmabuf_pagepool_get_size_per_heap();
	int ret = 0;

	if (pool_size >= size) {
		xrheap_debug("pool has enough size : %lu, alloc size : %llu pool size : %ld\n",
				size, atomic64_read(&((struct cpa_heap *)heap)->alloc_size), pool_size);
		return 0;
	}

	switch (action) {
	case XR_ACTION_PREALLOC_START:
		cpa_mem_work_data->size = ALIGN(size, order_to_size(orders[CPA_MIN_ORDER_IDX]));
		queue_work(system_highpri_wq, &cpa_mem_work_data->work);
		break;
	default:
		xrheap_err("Bad Actions:%u!\n", action);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static u64 get_alloc_size_cpa_heap(void *data)
{
	struct cpa_heap *cpa_heap = (struct cpa_heap *)data;

	return atomic64_read(&cpa_heap->alloc_size);
}

static u64 get_pool_cached_cpa_heap(void *data)
{
	return xr_dmabuf_pagepool_get_size_per_heap();
}

static u64 get_buddy_consumed_cpa_heap(void *data)
{
	return get_alloc_size_cpa_heap(data)
			+ get_pool_cached_cpa_heap(data);
}

static void xr_pagepool_cb(struct cpa_heap_buffer *buffer)
{
	struct sg_table *table = NULL;

	table = buffer->sg_table;

	xr_dmabuf_pagepool_free(table);
}

static int cpa_input_check(struct cpa_heap *cpa_heap,
				  unsigned long size)
{
	unsigned long alloc_size;

	alloc_size = (unsigned long)atomic64_read(&cpa_heap->alloc_size);
	if (alloc_size + size <= alloc_size) {
		xrheap_err("fail --- size overflow! alloc_size=0x%llx, size=0x%lx,\n",
			atomic64_read(&cpa_heap->alloc_size), size);
		return -EINVAL;
	}

	return 0;
}

static inline unsigned long cpa_water_mark_page(unsigned long size)
{
	return system_low_watermark + ((size * cpa_water_mark_ratio) >> PAGE_SHIFT);
}

#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
static void cpa_change_pte_prot(struct sg_table *table,
					pgprot_t prot)
{
	struct scatterlist *sg = NULL;
	int i = 0;

	for_each_sgtable_sg(table, sg, i) {
		struct page *page = sg_page(sg);

		xring_change_secpage_range(page_to_phys(page),
				(unsigned long)page_address(page),
				sg->length, prot);
	}

	flush_tlb_all();
}
#endif

#ifdef CONFIG_XRING_NEED_FFA_MEM_LEND
static int cpa_change_mem_prot(struct cpa_heap *cpa_heap,
				struct cpa_heap_buffer *buffer, u32 cmd)
{
	struct sg_table *table = buffer->sg_table;
	struct ffa_mem_info *info = NULL;
	struct scatterlist *sg = NULL;
	int ret = 0;
	int i = 0;

	info = kzalloc(sizeof(*info), GFP_KERNEL);
	if (!info) {
		ret = -ENOMEM;
		return ret;
	}


#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_ALLOC) {
		for_each_sgtable_sg(table, sg, i) {
			dma_sync_single_for_device(cpa_heap->dev, sg_phys(sg),
						sg->length, DMA_BIDIRECTIONAL);
		}
		cpa_change_pte_prot(table,
				__pgprot(PROT_DEVICE_nGnRE));
	}
#endif

	if (cmd == XRING_SEC_CMD_FREE)
		info->mem_handle = buffer->sfd;

	info->type = CPA_HEAP;
	info->sgt = table;
	info->size = ALIGN(buffer->size, order_to_size(orders[CPA_MIN_ORDER_IDX]));
	ret = xr_ffa_mem_ops(info, cmd);
	if (ret < 0) {
		xrheap_err("xr_ffa_mem_ops excute failed\n");
		ret = -ENOMEM;
		goto tee_excute_failed;
	}


#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_FREE)
		cpa_change_pte_prot(table, PAGE_KERNEL);
#endif

	if (cmd == XRING_SEC_CMD_ALLOC) {
		buffer->sfd = info->mem_handle;
		xrheap_debug("sfd: 0x%llx\n", buffer->sfd);
	}


	kfree(info);

#ifdef CONFIG_XRING_HEAP_NOC_DFX
	if (cmd & XRING_SET_PROTECT_OR_SAFE)
		xr_change_page_flag(table, true);
	else if (cmd & XRING_CLEAR_PROTECT_OR_SAFE)
		xr_change_page_flag(table, false);
#endif

	return 0;

tee_excute_failed:
#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_ALLOC) {
		for_each_sgtable_sg(table, sg, i) {
			dma_sync_single_for_device(cpa_heap->dev, sg_phys(sg),
				sg->length, DMA_BIDIRECTIONAL);
		}
		cpa_change_pte_prot(table, PAGE_KERNEL);
	}
#endif
	kfree(info);
	return ret;
}

#else

static int cpa_change_mem_prot(struct cpa_heap *cpa_heap,
				struct cpa_heap_buffer *buffer, u32 cmd)
{
	struct sg_table *table = buffer->sg_table;
	struct tz_info *info = NULL;
	struct tz_pageinfo *pageinfo = NULL;
	unsigned int nents = table->nents;
	struct scatterlist *sg = NULL;
	int ret = 0;
	int i = 0;
	unsigned long total = 0;

	info = kzalloc(sizeof(*info), GFP_KERNEL);
	if (!info) {
		ret = -ENOMEM;
		return ret;
	}

	total = roundup(nents * sizeof(*pageinfo), PAGE_SIZE);
	pageinfo = kzalloc(total, GFP_KERNEL);
	if (!pageinfo) {
		ret = -ENOMEM;
		goto free_info;
	}

#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_ALLOC) {
		for_each_sgtable_sg(table, sg, i) {
			dma_sync_single_for_device(cpa_heap->dev, sg_phys(sg),
						sg->length, DMA_BIDIRECTIONAL);
		}
		cpa_change_pte_prot(table,
				__pgprot(PROT_DEVICE_nGnRE));
	}
#endif

	for_each_sgtable_sg(table, sg, i) {
		struct page *page = sg_page(sg);

		pageinfo[i].addr = page_to_phys(page);
		pageinfo[i].nr_pages = sg->length / PAGE_SIZE;
		xrheap_debug("size: 0x%x\n", sg->length);
	}

	info->pageinfo = pageinfo;
	info->size = total;
	info->nents = nents;

	if (cmd == XRING_SEC_CMD_ALLOC) {
		ret = xr_xhee_action(info, FID_XHEE_MEM_LEND);
		if (ret < 0) {
			xrheap_err("XHEE excute failed\n");
			ret = -ENOMEM;
			goto tee_excute_failed;
		}
	}

	if (cmd == XRING_SEC_CMD_FREE)
		info->sfd = buffer->sfd;

	info->type = CPA_HEAP;
	ret = xr_change_mem_prot_tee(info, cmd);
	if (ret < 0) {
		xrheap_err("TEE excute failed\n");
		ret = -ENOMEM;
		goto tee_excute_failed;
	}

	if (cmd == XRING_SEC_CMD_FREE) {
		ret = xr_xhee_action(info, FID_XHEE_MEM_RECLAIM);
		if (ret < 0) {
			xrheap_err("XHEE excute failed\n");
			ret = -ENOMEM;
			goto tee_excute_failed;
		}
	}

#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_FREE)
		cpa_change_pte_prot(table, PAGE_KERNEL);
#endif

	if (cmd == XRING_SEC_CMD_ALLOC) {
		buffer->sfd = info->sfd;
		xrheap_debug("sfd: 0x%llx\n", buffer->sfd);
	}

	kfree(pageinfo);
	kfree(info);

#ifdef CONFIG_XRING_HEAP_NOC_DFX
	if (cmd & XRING_SET_PROTECT_OR_SAFE)
		xr_change_page_flag(table, true);
	else if (cmd & XRING_CLEAR_PROTECT_OR_SAFE)
		xr_change_page_flag(table, false);
#endif

	return 0;

tee_excute_failed:
#ifdef CONFIG_XRING_NEED_CHANGE_MAPPING
	if (cmd == XRING_SEC_CMD_ALLOC) {
		for_each_sgtable_sg(table, sg, i) {
			dma_sync_single_for_device(cpa_heap->dev, sg_phys(sg),
				sg->length, DMA_BIDIRECTIONAL);
		}
		cpa_change_pte_prot(table, PAGE_KERNEL);
	}
#endif
	kfree(pageinfo);
free_info:
	kfree(info);
	return ret;
}
#endif

static unsigned long cpa_alloc_large(struct dma_heap *heap,
									struct cpa_page_info *info,
									unsigned long size,
									unsigned int is_nofail)
{
	struct page *page = NULL;
#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
	unsigned int max_order = MAX_PAGE_ORDER;
#else
	unsigned int max_order = MAX_ORDER;
#endif
	unsigned long size_remaining = size;
	int order;
	unsigned int align_order = orders[CPA_MIN_ORDER_IDX];

	while (size_remaining > 0) {
		page = NULL;
		/* alloc for dmabuf pool */
		for (order = max_order; order >= 0; order--) {
			if (!xr_dmabuf_pagepool_valid(order))
				continue;
			if (PAGE_SIZE << order > size_remaining)
				continue;
			if (order < align_order)
				continue;
			page = xr_pagepool_alloc_internel(order);
			if (!!page)
				break;
		}
		if (!page)
			break;

		max_order = order;
		list_add_tail(&page->lru, &info->pages);
		info->num++;
		size_remaining -= page_size(page);
	}

	return size - size_remaining;
}

static int do_size_remaining(unsigned long size_remaining, unsigned long size,
			struct dma_heap *heap, struct cpa_page_info *info, bool flag)
{
	unsigned long retry_to_rk_page = 0;
	unsigned long retry_kill_rem_page = 0;
	unsigned long retry_reclaimed_page = 0;
	int i = 0;

	while (size_remaining && i < MAX_RETRY_ALLOCATE_TIMES) {
		if (fatal_signal_pending(current))
			break;

		retry_to_rk_page = size / PAGE_SIZE;
		retry_kill_rem_page = xring_direct_kill(CPA_KP_FREEMEM_MODEL, retry_to_rk_page);
		if (!retry_kill_rem_page)
			xrheap_debug("retry kill process but no free\n");

		retry_reclaimed_page = xring_reclaim(retry_to_rk_page);
		if (!retry_reclaimed_page)
			xrheap_debug("retry alloc to reclaim page: no mempage to reclaim\n");

		size_remaining -= cpa_alloc_large(heap, info,
						  size_remaining, flag);
		i++;
		xrheap_info("iter:%d size:%lu remaining:%lu retry_to_rk_page:%lu kill_page:%lu reclaimed_page:%lu\n",
			i, size, size_remaining,
			retry_to_rk_page, retry_kill_rem_page, retry_reclaimed_page);

		cond_resched();
	}

	if (size_remaining) {
		xr_meminfo_show(false, FROM_DMAHEAP);
		xrheap_err("No enough memory to alloc! size_remaining: %lx Byte\n", size_remaining);
		xrheap_err("[%s]No enough mem kill process to free mempage: %lu\n",
			__func__, (5 * retry_to_rk_page));
		xring_direct_kill(CPA_KP_FREEMEM_MODEL, 5 * retry_to_rk_page);
		queue_work(system_highpri_wq, &cpa_mem_work_data->work);

		return -1;
	}

	return 0;
}

static int cpa_heap_allocate(struct dma_heap *heap, struct cpa_heap_buffer *buffer,
				struct cpa_heap *cpa_heap, unsigned long size)
{
	struct sg_table *table = NULL;
	struct cpa_page_info info;
	struct page *page, *tmp_page;
	size_t orig_size = ALIGN(size, order_to_size(orders[CPA_MIN_ORDER_IDX]));
	size_t size_remaining = ALIGN(size, order_to_size(orders[CPA_MIN_ORDER_IDX]));
	int ret = 0;
	struct scatterlist *sg = NULL;
	ktime_t start, end, alloc_dur, mem_prot_dur;

	info.num = 0;
	INIT_LIST_HEAD(&info.pages);

	table = kzalloc(sizeof(*table), GFP_KERNEL);
	if (!table) {
		ret = -ENOMEM;
		goto out;
	}

	mutex_lock(&cpa_heap->mutex);
	ret = cpa_input_check(cpa_heap, size);
	if (ret < 0) {
		mutex_unlock(&cpa_heap->mutex);
		xrheap_err("cpa alloc input check: params err!\n");
		ret = -ENODATA;
		goto free_table;
	}

	atomic64_add(orig_size, &cpa_heap->alloc_size);

	mutex_unlock(&cpa_heap->mutex);

	start = ktime_get();
	buffer->free_callback = xr_pagepool_cb;
	size_remaining -= cpa_alloc_large(heap, &info, size_remaining, 0);
	ret = do_size_remaining(size_remaining, size, heap, &info, 0);
	if (!ret) {
		ret = sg_alloc_table(table, info.num, GFP_KERNEL);
		if (ret < 0) {
			list_for_each_entry_safe(page, tmp_page, &info.pages, lru) {
				list_del(&page->lru);
				xr_pagepool_free_internel(compound_order(page), page);
			}
			goto sub_size;
		}
		sg = table->sgl;
		list_for_each_entry_safe(page, tmp_page, &info.pages, lru) {
			sg_set_page(sg, page, page_size(page), 0);
			sg = sg_next(sg);
			list_del(&page->lru);
		}
	} else {
		list_for_each_entry_safe(page, tmp_page, &info.pages, lru) {
			list_del(&page->lru);
			xr_pagepool_free_internel(compound_order(page), page);
		}
		goto sub_size;
	}
	KTIME_GET_END_DURATION(start, end, alloc_dur);

	buffer->sg_table = table;

	start = ktime_get();
	ret = cpa_change_mem_prot(cpa_heap, buffer, XRING_SEC_CMD_ALLOC);
	KTIME_GET_END_DURATION(start, end, mem_prot_dur);
	if (ret < 0)
		goto free_pages;

	if (alloc_dur > ALLOC_DURATION_THR_MS ||
		mem_prot_dur > ALLOC_DURATION_THR_MS)
		xrheap_info("size: 0x%lx, alloc_dur: %lld, mem_prot_dur: %lld\n",
			size, alloc_dur, mem_prot_dur);
	xrheap_debug("success --- alloc size: 0x%lx already alloc size: 0x%llx\n",
			orig_size, atomic64_read(&cpa_heap->alloc_size));

	return ret;

free_pages:
	buffer->free_callback(buffer);
sub_size:
	atomic64_sub(orig_size, &cpa_heap->alloc_size);
free_table:
	kfree(table);
out:
	return ret;
}

static void cpa_heap_release(struct cpa_heap_buffer *buffer)
{
	struct cpa_heap *cpa_heap = buffer->cpa_heap;
	int ret = 0;

	ret = cpa_change_mem_prot(cpa_heap, buffer, XRING_SEC_CMD_FREE);
	if (WARN_ON(ret < 0)) {
		xrheap_err("TEE release fail, verify that other components are in use\n");
		return;
	}
	buffer->free_callback(buffer);
	kfree(buffer->sg_table);
}

static struct sg_table *dup_sg_table(struct sg_table *table)
{
	struct sg_table *new_table = NULL;
	struct scatterlist *sg = NULL;
	struct scatterlist *new_sg = NULL;

	int ret = 0;
	int i = 0;

	new_table = kzalloc(sizeof(*new_table), GFP_KERNEL);
	if (!new_table)
		return ERR_PTR(-ENOMEM);

	ret = sg_alloc_table(new_table, table->orig_nents, GFP_KERNEL);
	if (ret < 0) {
		kfree(new_table);
		return ERR_PTR(-ENOMEM);
	}

	new_sg = new_table->sgl;
	for_each_sgtable_sg(table, sg, i) {
		sg_set_page(new_sg, sg_page(sg), sg->length, sg->offset);
		new_sg = sg_next(new_sg);
	}

	return new_table;
}

static int xr_cpa_heap_attach(struct dma_buf *dmabuf,
			      struct dma_buf_attachment *attachment)
{
	struct cpa_heap_buffer *buffer = dmabuf->priv;
	struct dma_heap_attachment *a = NULL;
	struct sg_table *table = NULL;

	a = kzalloc(sizeof(*a), GFP_KERNEL);
	if (!a)
		return -ENOMEM;

	table = dup_sg_table(buffer->sg_table);
	if (IS_ERR(table)) {
		kfree(a);
		return -ENOMEM;
	}

	a->table = table;
	a->dev = attachment->dev;
	INIT_LIST_HEAD(&a->list);
	attachment->priv = a;

#ifdef CONFIG_XRING_NEED_CMO_OPTI
	a->mapped = false;
	mutex_lock(&buffer->lock);
	list_add(&a->list, &buffer->attachments);
	mutex_unlock(&buffer->lock);
#endif
	return 0;
}

static void xr_cpa_heap_detach(struct dma_buf *dmabuf,
			       struct dma_buf_attachment *attachment)
{
	struct dma_heap_attachment *a = attachment->priv;

#ifdef CONFIG_XRING_NEED_CMO_OPTI
	struct cpa_heap_buffer *buffer = dmabuf->priv;

	mutex_lock(&buffer->lock);
	list_del(&a->list);
	mutex_unlock(&buffer->lock);
#endif
	sg_free_table(a->table);
	kfree(a->table);
	kfree(a);

}

static struct sg_table *xr_cpa_heap_map_dma_buf(struct dma_buf_attachment *attachment,
						enum dma_data_direction direction)
{
	struct dma_heap_attachment *a = attachment->priv;
	int attr = attachment->dma_map_attrs;
	struct sg_table *table = a->table;
	int ret;

	attr |= DMA_ATTR_SKIP_CPU_SYNC;
	ret = xring_heap_dma_map(attachment->dev, attachment->dmabuf, table, direction, attr);
	if (ret)
		return ERR_PTR(ret);

#ifdef CONFIG_XRING_NEED_CMO_OPTI
	a->mapped = true;
#endif
	return table;
}

static void xr_cpa_heap_unmap_dma_buf(struct dma_buf_attachment *attachment,
					struct sg_table *table,
					enum dma_data_direction direction)
{
	int attr = attachment->dma_map_attrs;
#ifdef CONFIG_XRING_NEED_CMO_OPTI
	struct dma_heap_attachment *a = attachment->priv;
#endif

	attr |= DMA_ATTR_SKIP_CPU_SYNC;
	xring_heap_dma_unmap(attachment->dev, attachment->dmabuf, table, direction, attr);

#ifdef CONFIG_XRING_NEED_CMO_OPTI
	a->mapped = false;
#endif
}

static void xr_cpa_heap_dma_buf_release(struct dma_buf *dmabuf)
{
	struct cpa_heap_buffer *buffer = dmabuf->priv;
	struct cpa_heap *cpa_heap = buffer->cpa_heap;
	struct sg_table *table = buffer->sg_table;
	int ret;

	size_t size_remaining = ALIGN(buffer->size, order_to_size(orders[CPA_MIN_ORDER_IDX]));

	ret = cpa_change_mem_prot(cpa_heap, buffer, XRING_SEC_CMD_FREE);
	if (ret < 0) {
		WARN_ON("TEE release fail, verify that other components are in use\n");
		return;
	}

	if (buffer->free_callback)
		buffer->free_callback(buffer);

	atomic64_sub(size_remaining, &cpa_heap->alloc_size);

	kfree(table);
	kfree(buffer);
}

static const struct dma_buf_ops cpa_heap_buf_ops = {
	.attach = xr_cpa_heap_attach,
	.detach = xr_cpa_heap_detach,
	.map_dma_buf = xr_cpa_heap_map_dma_buf,
	.unmap_dma_buf = xr_cpa_heap_unmap_dma_buf,
	.release = xr_cpa_heap_dma_buf_release,
};

static struct dma_buf *xr_cpa_heap_do_allocate(struct dma_heap *heap,
					    unsigned long len,
					    u32 fd_flags,
					    u64 heap_flags)
{
	struct cpa_heap *cpa_heap = heap->priv;
	struct cpa_heap_buffer *buffer = NULL;
	DEFINE_DMA_BUF_EXPORT_INFO(exp_info);
	struct dma_buf *dmabuf = NULL;
	struct sg_table *table = NULL;
	int ret = 0;

	buffer = kzalloc(sizeof(*buffer), GFP_KERNEL);
	if (!buffer)
		return ERR_PTR(-ENOMEM);

#ifdef CONFIG_XRING_NEED_CMO_OPTI
	INIT_LIST_HEAD(&buffer->attachments);
	mutex_init(&buffer->lock);
#endif

	buffer->cpa_heap = cpa_heap;
	buffer->size = len;

	ret = cpa_heap_allocate(heap, buffer, cpa_heap, len);
	if (unlikely(ret)) {
		ret = -EINVAL;
		goto free_buffer;
	}

	table = buffer->sg_table;

	/* create the dmabuf */
	exp_info.exp_name = dma_heap_get_name(heap);
	exp_info.ops = &cpa_heap_buf_ops;
	exp_info.size = buffer->size;
	exp_info.flags = fd_flags;
	exp_info.priv = buffer;
	dmabuf = dma_buf_export(&exp_info);
	if (IS_ERR(dmabuf)) {
		xrheap_err("dma_buf_export fail\n");
		ret = PTR_ERR(dmabuf);
		goto free_pages;
	}

	return dmabuf;

free_pages:
	atomic64_sub(ALIGN(len, order_to_size(orders[CPA_MIN_ORDER_IDX])),
		     &cpa_heap->alloc_size);
	cpa_heap_release(buffer);
free_buffer:
	kfree(buffer);
	return ERR_PTR(ret);
}

static struct dma_buf *xr_cpa_heap_allocate(struct dma_heap *heap, unsigned long len,
					    u32 fd_flags, u64 heap_flags)
{
	struct dma_buf *dmabuf;
	bool alloc_timeout = false;
	bool alloc_failed = false;

	KTIME_DEFINE_GET_START(start, end, duration_ms);

	dmabuf = xr_cpa_heap_do_allocate(heap, len, fd_flags, heap_flags);
	KTIME_GET_END_DURATION(start, end, duration_ms);

	alloc_timeout = duration_ms > cpa_alloc_timeout ? true : false;
	alloc_failed = IS_ERR(dmabuf) ? true : false;

	if (alloc_timeout || alloc_failed) {
		xrheap_info("len: 0x%lx bytes, duration_ms: %lld, dmabuf ok? %c:%ld\n",
			len, duration_ms, alloc_failed ? 'N' : 'Y', alloc_failed ? PTR_ERR(dmabuf) : 0);

		if (alloc_timeout || (PTR_ERR(dmabuf) == -ENOMEM))
			xr_meminfo_show(false, FROM_DMAHEAP);

		if (alloc_timeout)
			xring_memory_event_report(MM_CPA_HEAP_TIMEOUT);
		if (alloc_failed)
			xring_memory_event_report(MM_CPA_HEAP_ERR);
	}
	return dmabuf;
}

static const struct dma_heap_ops xr_cpa_heap_ops = {
	.allocate = xr_cpa_heap_allocate,
};

static void cpa_init_order(void)
{
	int i = 0;

	for (i = 0; i < NUM_ORDERS; i++) {
		if (orders[i] >= 8)
			order_flags[i] = (HIGH_ORDER_GFP) & (~__GFP_RECLAIMABLE);
	}
}

static int cpa_parse_dt(struct xring_heap_platform_data *data, struct cpa_heap *cpa_heap)
{
	struct device *dev = data->priv;
	struct device_node *nd = data->node;
	u32 heap_scene = 0;
	int ret;

	cpa_heap->dev = dev;

	ret = of_property_read_u32(nd, "heap-scene", &heap_scene);
	if (ret < 0)
		xrheap_err("fail --- find property: heap-scene\n");

	cpa_heap->heap_scene = heap_scene;

	xrheap_debug("success --- info:\n"
			"\t\t\t\theap-name : %s\n"
			"\t\t\t\theap-scene : %uM\n",
			data->heap_name,
			heap_scene);

	return 0;
}

int xr_cpa_heap_create(struct xring_heap_platform_data *data)
{
	struct cpa_heap *cpa_heap = NULL;
	struct dma_heap_export_info exp_info;
	struct xr_dmabuf_helper_ops *helper_ops;
	struct cpa_work_data *cpa_work_data = NULL;

	int ret = 0;

	cpa_heap = kzalloc(sizeof(*cpa_heap), GFP_KERNEL);
	if (!cpa_heap)
		return -ENOMEM;

	mutex_init(&cpa_heap->mutex);

	cpa_init_order();
	cpa_parse_dt(data, cpa_heap);

	cpa_work_data = kzalloc(sizeof(*cpa_work_data), GFP_KERNEL);
	if (!cpa_work_data) {
		ret = -ENOMEM;
		goto free_cpa_heap;
	}

	INIT_WORK(&(cpa_work_data->work), cpa_prepare_memory_for_work);

	ret = xr_dmabuf_pagepool_create(orders, order_flags, NUM_ORDERS);
	if (ret < 0) {
		ret = -ENOMEM;
		goto free_work_data;
	}

	exp_info.name = data->heap_name;
	exp_info.ops = &xr_cpa_heap_ops;
	exp_info.priv = cpa_heap;

	helper_ops = devm_kzalloc(data->priv, sizeof(*helper_ops), GFP_KERNEL);
	helper_ops->name = exp_info.name;
	helper_ops->priv = cpa_heap;
	helper_ops->scene = cpa_heap->heap_scene;
	helper_ops->get_sfd = xr_cpa_get_sfd;
	helper_ops->change_mem_prot = NULL;
	helper_ops->pre_alloc = xr_cpa_pre_alloc;
	helper_ops->get_alloc_size = get_alloc_size_cpa_heap;
	helper_ops->get_buddy_consumed = get_buddy_consumed_cpa_heap;
	helper_ops->get_cma_consumed = NULL;
	helper_ops->get_pool_cached = get_pool_cached_cpa_heap;
	if (xr_dmabuf_helper_register(helper_ops)) {
		xrheap_err("dmabuf helper register failed\n");
		ret = -EINVAL;
		goto destroy_pagepools;
	}

	cpa_heap->heap_attr = data->heap_attr;
	cpa_heap->heap = dma_heap_add(&exp_info);
	if (IS_ERR(cpa_heap->heap)) {
		xrheap_err("dma_heap_add fail\n");
		ret = -EINVAL;
		goto destroy_pagepools;
	}

	xrheap_info("success --- info:\n"
			"\t\t\t\t heap-name : %s\n"
			"\t\t\t\t heap-attr : %u\n",
			data->heap_name,
			cpa_heap->heap_attr);

	cpa_work_data->cpa_heap = cpa_heap;
	cpa_mem_work_data = cpa_work_data;

	return 0;
destroy_pagepools:
	xr_dmabuf_pagepool_destroy(orders, NUM_ORDERS);
free_work_data:
	kfree(cpa_work_data);
free_cpa_heap:
	mutex_destroy(&cpa_heap->mutex);
	kfree(cpa_heap);

	return ret;
}

module_param(cpa_alloc_timeout, uint, 0644);
module_param(cpa_water_mark_ratio, int, 0644);
module_param(system_low_watermark, ulong, 0644);
MODULE_LICENSE("GPL v2");
