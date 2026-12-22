// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/vmalloc.h>
#include "xring_slc_priv.h"

int slc_cfgcmo_ns_by_addr(enum cmo_ops_type ops_type, u64 start_addr,
			  u64 end_addr)
{
	struct cfgcmo_ops_para para;
	struct xring_slc_device *slc = get_slc_dev();

	if (ops_type < 0 || ops_type >= CMO_TYPE_MAX) {
		slc_err("invalid params: ops_type=%d", ops_type);
		return -EINVAL;
	}
	if (!slc) {
		slc_err("slc device is not ready.");
		return -EINVAL;
	}

	if (start_addr >= end_addr) {
		slc_err("invalid params: start_addr=%llx end_addr=%llx",
			start_addr, end_addr);
		return -EINVAL;
	}
	end_addr = end_addr - 1;
	if (start_addr >= DDR_ADDR_64G) {
		start_addr = start_addr - DDR_ADDR_64G + DDR_ADDR_2_5G;
		end_addr = end_addr - DDR_ADDR_64G + DDR_ADDR_2_5G;
	}

	para = (struct cfgcmo_ops_para){
		.is_secure = false,
		.ops_type = ops_type,
		.ops_dim = CMO_ADDR_64,
		.way_bitmap = 0,
		.partid_bitmap = 0,
		.partid = 0,
		.start_addr = start_addr,
		.end_addr = end_addr,
		.ops_sync = CMO_EVENT,
	};

	if (slc->core_ops.cfgcmo_flush(slc, &para)) {
		slc_err("flush cacheline by addr: [%llx, %llx] failed.",
			start_addr, end_addr);
		return -EINVAL;
	}

	return 0;
}
EXPORT_SYMBOL(slc_cfgcmo_ns_by_addr);

static int set_page(struct page *page_alloc, size_t count)
{
	struct page *pg = page_alloc;

	/* set the page private */
	for (int i = 0; i < count; i++) {
		SetPageSLC(pg);
		pg++;
	}

	return 0;
}

static int reset_page(struct page *page, size_t count)
{
	struct page *pg = page;
	phys_addr_t phys;
	size_t size = count << PAGE_SHIFT;
	struct xring_slc_device *slc = get_slc_dev();

	if (!page) {
		slc_err("page is NULL. reset page failed.");
		return -EINVAL;
	}

	phys = page_to_phys(pg);
	for (int i = 0; i < count; i++) {
		ClearPageSLC(pg);
		pg++;
	}

	/* invalid data for cpu */
	dma_sync_single_for_cpu(slc->dev, phys, size, DMA_BIDIRECTIONAL);

	return 0;
}

static int slc_pages_attach(struct page *pg, size_t count)
{
	int ret;

	// if count = 0, dynamic enable this paritd

	ret = set_page(pg, count);
	if (ret) {
		slc_err("set_page failed.");
		goto err_set_page;
	}

	return 0;

err_set_page:
	// restore, free or bypass partid
	return -EINVAL;
}

static int slc_pages_detach(struct page *pg, size_t count)
{
	int ret;
	// check slc invalid

	ret = reset_page(pg, count);
	if (ret)
		return -EINVAL;

	// reset & free partid info
	return 0;
}

struct page *slc_alloc_pages(gfp_t gfp_mask, unsigned int order)
{
	struct page *slc_page;

	slc_page = alloc_pages(gfp_mask, order);
	if (!slc_page) {
		if (!order)
			slc_err("alloc_pages failed, gfp_mask: 0x%x, order:%d.",
				gfp_mask, order);
		return NULL;
	}

	if (slc_pages_attach(slc_page, 1ULL << order)) {
		slc_err("slc_pages_attach failed, gfp_mask: 0x%x, order:%d.",
			gfp_mask, order);
		goto err;
	}

	return slc_page;

err:
	if (slc_page)
		__free_pages(slc_page, order);

	return NULL;
}
EXPORT_SYMBOL(slc_alloc_pages);

int slc_free_pages(struct page *pages, unsigned int order)
{
	if (!pages) {
		slc_err("pages is NULL.");
		goto err_nofree;
	}

	if (!PageSLC(pages)) {
		slc_warn("not slc pages");
		goto out;
	}

	if (slc_pages_detach(pages, 1ULL << order)) {
		slc_err("slc_pages_detach failed.");
		/* may some data remain in slc, so donot free pages */
		goto err_nofree;
	}

out:
	__free_pages(pages, order);

	return 0;
err_nofree:
	return -EINVAL;
}
EXPORT_SYMBOL(slc_free_pages);

void slc_buf_release(phys_addr_t start, phys_addr_t end, enum slc_partid id)
{
	struct xring_slc_device *slc;

	if (id == 0)
		return;

	if (start >= end || id < 0 || id >= PARTID_MAX) {
		slc_err("invalid input:start: 0x%llx, end: 0x%llx, partid: %d",
			start, end, id);
		return;
	}

	slc = get_slc_dev();
	if (!slc) {
		slc_err("SLC device not available");
		return;
	}
	if (slc->core_ops.is_available())
		return;
	if (slc->core_ops.is_partid_bypass(id))
		return;

	slc_cfgcmo_ns_by_addr(CMO_CLEAN_INVALID, start, end);
}
EXPORT_SYMBOL(slc_buf_release);

int slc_dfx_dump_info(unsigned int bitmap)
{
	struct xring_slc_device *slc;

	/* Validate input bitmap: ensure only valid part IDs are set */
	if (!bitmap || (bitmap & ~SLC_PARTID_MASK)) {
		slc_err("Invalid partid bitmap: 0x%x", bitmap);
		return -EINVAL;
	}

	slc = get_slc_dev();
	if (!slc) {
		slc_err("SLC device not available");
		return -ENODEV;
	}
	if (slc->core_ops.is_available())
		return -EINVAL;

	return slc->core_ops.dfx_info(slc, bitmap);
}
EXPORT_SYMBOL(slc_dfx_dump_info);

int slc_dma_buf_set_partid(struct dma_buf *buf, enum slc_partid id)
{
	u64 *reserved = NULL;

	if (!buf) {
		slc_err("buf is NULL.");
		return -EINVAL;
	}

	if (id <= 0 || id >= PARTID_MAX) {
		slc_err("err partid: %d, out of range.", id);
		return -EINVAL;
	}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	reserved = &buf->android_kabi_reserved1;
#else
	reserved = &buf->__kabi_reserved1;
#endif

	if (*reserved) {
		slc_info("this dma_buf has been set partid-%llu, to set partid-%d", *reserved, id);
		//return -EINVAL;
	}

	// Use the GKI reserved field ANDROID_KABI_RESERVE to store partid
	*reserved = id;

	return 0;
}
EXPORT_SYMBOL(slc_dma_buf_set_partid);

int slc_dma_buf_get_partid(struct dma_buf *buf)
{
	int id;

	if (!buf) {
		slc_err("buf is NULL");
		return 0;
	}

	// Use the GKI reserved field ANDROID_KABI_RESERVE to store partid
#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	id = buf->android_kabi_reserved1;
#else
	id = buf->__kabi_reserved1;
#endif

	if (id <= 0 || id >= PARTID_MAX)
		return 0;

	return id;
}
EXPORT_SYMBOL(slc_dma_buf_get_partid);

/**
 * For dma_map_* series functions, attrs determines the mapping attributes
 * Because #define DMA_ATTR_PRIVILEGED (1UL << 9)
 * So we use bit[14:10] to store partid
 *
 * The SMMU internal logic will use this function:
 * 1) The partid obtained from dma_buf will be set in dma_buf_attachment->dma_map_attrs
 * 2) The dma_map_* series functions will pass attrs all the way down
 * 3) The final underlying function will unify the two
 */
#define DMA_ATTR_PARTID (0x1FUL << 10)
#define DMA_ATTR_PARTID_MASK 0x1F
#define DMA_ATTR_PARTID_SHIFT 10
unsigned long dma_set_attr_partid(unsigned long attr, enum slc_partid partid)
{
	if (partid == 0)
		return attr;

	if (partid < 0 || partid >= PARTID_MAX) {
		slc_err("invalid partid:%d", partid);
		return attr;
	}

	/* Clear the existing partid bit */
	attr &= ~DMA_ATTR_PARTID; /* 0x1F = 11111b */

	/* Make sure partid does not exceed 5 digits. */
	partid &= DMA_ATTR_PARTID_MASK;

	/* Set a new partid */
	return attr | (partid << DMA_ATTR_PARTID_SHIFT);
}
EXPORT_SYMBOL(dma_set_attr_partid);

/* Extract partid (bits[14:10]) from attr */
unsigned int dma_get_attr_partid(unsigned long attr)
{
	/* Shift right by 10 bits and keep only the lower 5 bits */
	return (attr >> DMA_ATTR_PARTID_SHIFT) & DMA_ATTR_PARTID_MASK;
}
EXPORT_SYMBOL(dma_get_attr_partid);

int slc_set_partid_gpu_overwrite(enum slc_partid id, int overwrite)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (!slc) {
		slc_err("slc dev is NULL.");
		return -EINVAL;
	}
	if (id <= 0 || id >= PARTID_MAX) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}
	if (overwrite < 0 || overwrite >= ALLOC_POLICY_SEL_MAX) {
		slc_err("invalid mode:%d", overwrite);
		return -EINVAL;
	}
	if (slc->core_ops.is_available())
		return -EINVAL;

	return slc->hw_ops.gpu_overwrite.set_val(slc, id, overwrite);
}
EXPORT_SYMBOL(slc_set_partid_gpu_overwrite);

static int slc_validate_partid(enum slc_partid id,
			       struct xring_slc_device **slc_out)
{
	struct xring_slc_device *slc;

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}

	slc = get_slc_dev();
	if (!slc) {
		slc_err("slc dev is NULL.");
		return -EINVAL;
	}

	if (slc->core_ops.is_available()) {
		slc_err("slc is not available.");
		return -EINVAL;
	}

	*slc_out = slc;
	return 0;
}

int slc_enable(enum slc_partid id)
{
	struct xring_slc_device *slc;
	int ret;

	ret = slc_validate_partid(id, &slc);
	if (ret)
		return ret;

	if (!slc->partid.info[id].dts_enabled) {
		slc_info("partid-%d is disabled in dts, skip enable.", id);
		return 0;
	}

	if (slc->core_ops.dynamic_enable(slc, BIT_MASK(id), false)) {
		slc_err("enable failed.");
		return -EINVAL;
	}

	if (slc->policy.en && slc->policy.ops.add_q(slc, BIT_MASK(id)))
		slc_err("policy add q fail.");

	slc_info("partid-%d enable success. [caller: %pS]", id, (void *)_RET_IP_);
	return 0;
}
EXPORT_SYMBOL(slc_enable);

int slc_bypass(enum slc_partid id)
{
	struct xring_slc_device *slc;
	int ret;

	ret = slc_validate_partid(id, &slc);
	if (ret)
		return ret;

	if (!slc->partid.info[id].dts_enabled) {
		slc_info("partid-%d is disabled in dts, skip bypass.", id);
		return 0;
	}

	if (slc->core_ops.dynamic_bypass(slc, BIT_MASK(id), false)) {
		slc_err("bypass failed.");
		return -EINVAL;
	}

	if (slc->policy.en && slc->policy.ops.del_q(slc, BIT_MASK(id)))
		slc_err("policy del q fail.");

	slc_info("partid-%d bypass success. [caller: %pS]", id, (void *)_RET_IP_);
	return 0;
}
EXPORT_SYMBOL(slc_bypass);

int slc_set_partid_sticky(enum slc_partid id, u32 sticky)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (!slc) {
		slc_err("slc device is NULL.");
		return -EINVAL;
	}

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}

	if (slc->core_ops.is_available())
		return -EINVAL;

	return slc->hw_ops.sticky.set_val(slc, id, sticky);
}
EXPORT_SYMBOL(slc_set_partid_sticky);

int slc_set_partid_same_replace(enum slc_partid id, u32 replace)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (!slc) {
		slc_err("slc device is NULL.");
		return -EINVAL;
	}

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}

	if (slc->core_ops.is_available())
		return -EINVAL;

	return slc->hw_ops.same_partid_replace.set_val(slc, id, replace);
}
EXPORT_SYMBOL(slc_set_partid_same_replace);

int slc_set_partid_priority(enum slc_partid id, bool is_high_prio)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (!slc) {
		slc_err("slc dev is NULL.");
		return -EINVAL;
	}

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}

	if (slc->core_ops.is_available())
		return -EINVAL;

	return slc->hw_ops.priority.set_val(slc, id, is_high_prio);
}
EXPORT_SYMBOL(slc_set_partid_priority);

u32 slc_get_partid_quota_wmarks(enum slc_partid id)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (!slc) {
		slc_err("slc device is NULL.");
		return 0;
	}

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return 0;
	}

	if (slc->core_ops.is_available())
		return 0;

	return slc->hw_ops.quota_wmarks.get_val(slc, id);
}
EXPORT_SYMBOL(slc_get_partid_quota_wmarks);

int slc_set_partid_quota_wmarks(enum slc_partid id, u16 low, u16 high)
{
	struct xring_slc_device *slc = get_slc_dev();
	unsigned long flags;
	int ret;

	if (!slc) {
		slc_err("slc device is NULL.");
		return -EINVAL;
	}

	if (id < 0 || id >= NR_PARTID) {
		slc_err("invalid partid:%d", id);
		return -EINVAL;
	}

	if (slc->core_ops.is_available())
		return -EINVAL;

	if (slc->policy.en) {
		spin_lock_irqsave(&slc->policy.lock, flags);
		ret = slc->hw_ops.set_quota_wmarks(slc, id, low, high);
		if (!ret) {
			slc->policy.quota[id].low = low;
			slc->policy.quota[id].high = high;
		}
		spin_unlock_irqrestore(&slc->policy.lock, flags);
	} else {
		ret = slc->hw_ops.set_quota_wmarks(slc, id, low, high);
	}

	return ret;
}
EXPORT_SYMBOL(slc_set_partid_quota_wmarks);
