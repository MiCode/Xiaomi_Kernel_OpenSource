// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "cbm_buf", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "cbm_buf", __func__, __LINE__

#include <linux/device.h>
#include <linux/string.h>
#include <linux/printk.h>
#include <linux/version.h>
#include <linux/dma-heap.h>
#include <linux/dma-buf.h>
#include <linux/iommu.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_cbm.h"
#include "xrisp_cbm_api.h"
#include "xrisp_trace.h"
#include "xrisp_debug.h"
#include "xrisp_rproc_api.h"
#include "soc/xring/xr_dmabuf_helper.h"
#include "xrisp_log.h"
#include "xrisp_edr_common.h"
#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>

#define BUF_FREE_MAX_USE_TIME_MS (15)
#define DEBUG_USETIME_TRACK	 (true)

#ifdef DEBUG_USETIME_TRACK
#define TIME_TRACE_START(time_num)                                                                 \
	ktime_t time_trace[(time_num)];                                                              \
	int time_nums = (time_num);                                                                  \
	int time_idx = 0

#define TIME_TRACE_ADD_POINT()                                                                     \
	do {                                                                                       \
		if (time_idx < time_nums) {                                                         \
			time_trace[time_idx++] = ktime_get(); }                                      \
	} while (0)

#define TIME_TRACE_CHECK(max_time)                                                                 \
	do {                                                                                       \
		if (time_nums < 2) {                                                               \
			break;                                                                     \
		}                                                                                  \
		ktime_t total_time = time_trace[time_nums - 1] - time_trace[0];                    \
		long total_time_ms = ktime_to_ms(total_time);                                      \
		char trace_print[256] = { 0 };                                                     \
		size_t size;                                                                       \
		if (total_time_ms > max_time) {                                                    \
			size = sprintf(trace_print, "timeout: %ld ms > %u ms, ", total_time_ms,    \
				       max_time);                                                  \
			for (uint32_t i = 0; i < time_nums - 1; i++) {                             \
				ktime_t diff = time_trace[i + 1] - time_trace[i];                  \
				long diff_ms = ktime_to_ms(diff);                                  \
				size += sprintf(trace_print + size, "slot[%d] %ld ms, ", i,        \
						diff_ms);                                          \
			}                                                                          \
			XRISP_PR_INFO("%s", trace_print);                                          \
		}                                                                                  \
	} while (0)
#else
#define TIME_TRACE_START()
#define TIME_TRACE_POINT_ADD()
#define TIME_TRACE_CHECK()
#endif

static int cbm_dma_heaps_find(void)
{
	int ret = 0;
	struct device *dev;

	dev = g_cam_buf_mgr.dev;

	g_cam_buf_mgr.system_heap = dma_heap_find("system");
	if (IS_ERR_OR_NULL((void *)g_cam_buf_mgr.system_heap)) {
		ret = PTR_ERR((void *)g_cam_buf_mgr.system_heap);
		XRISP_DEV_ERROR(dev, "system head not find, ret = %d(%pe)", ret,
			g_cam_buf_mgr.system_heap);
		g_cam_buf_mgr.system_heap = NULL;
		return -EPROBE_DEFER;
	}

	g_cam_buf_mgr.system_uncached_heap = dma_heap_find("system-uncached");
	if (IS_ERR_OR_NULL((void *)g_cam_buf_mgr.system_uncached_heap)) {
		ret = PTR_ERR((void *)g_cam_buf_mgr.system_uncached_heap);
		XRISP_DEV_ERROR(dev, "system uncached head not find, ret = %d(%pe)", ret,
			g_cam_buf_mgr.system_uncached_heap);
		g_cam_buf_mgr.system_uncached_heap = NULL;
		return 0;
	}

	g_cam_buf_mgr.sec_heap = dma_heap_find("xring_isp_faceid");
	if (IS_ERR_OR_NULL((void *)g_cam_buf_mgr.sec_heap)) {
		ret = PTR_ERR((void *)g_cam_buf_mgr.sec_heap);
		XRISP_DEV_ERROR(dev, " secure head not find, ret = %d(%pe)", ret,
			g_cam_buf_mgr.sec_heap);
		g_cam_buf_mgr.sec_heap = NULL;
		return 0;
	}
	return ret;
}

static void cbm_dma_heap_put(void)
{
	if (g_cam_buf_mgr.system_heap)
		dma_heap_put(g_cam_buf_mgr.system_heap);

	if (g_cam_buf_mgr.system_uncached_heap)
		dma_heap_put(g_cam_buf_mgr.system_uncached_heap);

	if (g_cam_buf_mgr.sec_heap)
		dma_heap_put(g_cam_buf_mgr.sec_heap);
}

void cbm_buf_lock(struct cam_buf_element *cbm_buf)
{
	mutex_lock(&cbm_buf->lock);
}

void cbm_buf_unlock(struct cam_buf_element *cbm_buf)
{
	mutex_unlock(&cbm_buf->lock);
}

static void cbt_element_reinit(struct cam_buf_element *cbm_buf)
{
	cbm_buf->status = CAM_BUF_INVALID;
	cbm_buf->buf_handle = 0;
	INIT_LIST_HEAD(&cbm_buf->region_head);
	cbm_buf->region_handle = 0;
	cbm_buf->fd = -1;
	cbm_buf->i_ino = 0;
	cbm_buf->size = 0;
	cbm_buf->buf = NULL;
	cbm_buf->mapio = false;
	cbm_buf->iova = 0;
	cbm_buf->mapk = false;
	cbm_buf->kva = 0;
	cbm_buf->sfd = 0;
	memset(&cbm_buf->iomap, 0, sizeof(cbm_buf->iomap));
	cbm_buf->is_internal = false;
	cbm_buf->is_imported = false;
	memset(&cbm_buf->timestamp, 0, sizeof(struct timespec64));
	cbm_buf->uncached = false;
	cbm_buf->entry = NULL;
}

static void cbt_element_init(struct cam_buf_element *cbm_buf)
{
	mutex_init(&cbm_buf->lock);
	cbt_element_reinit(cbm_buf);
}

static int cbt_get_element(void)
{
	int idx = 0;

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	idx = find_first_zero_bit(g_cam_buf_mgr.bitmap, g_cam_buf_mgr.bits);
	if (idx <= 0 || idx >= CBM_MAX_TABLE_LEN) {
		XRISP_PR_ERROR("no available cbm buf");
		mutex_unlock(&g_cam_buf_mgr.lock_tbl);
		return 0;
	}
	//XRISP_PR_DEBUG("get cbm_buf idx : %d", idx);
	set_bit(idx, g_cam_buf_mgr.bitmap);
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

	return idx;
}

static void cbt_put_element(int idx)
{
	//XRISP_PR_DEBUG("put cbm buf idx : %d", idx);
	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	clear_bit(idx, g_cam_buf_mgr.bitmap);
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

}

static struct dma_buf *cbm_dma_buf_alloc(struct dma_heap *heap, size_t size,
					 unsigned int fd_flags)
{
	struct dma_buf *buf;

	buf = dma_heap_buffer_alloc(heap, size, fd_flags, 0);
	if (IS_ERR(buf)) {
		XRISP_PR_ERROR("dma heap alloc buf fail, ret = %ld(%pe)", PTR_ERR(buf), buf);
		return NULL;
	}

	return buf;
}

static void cbm_dma_buf_release(struct dma_buf *buf)
{
	dma_heap_buffer_free(buf);
}

static int cbm_buf_free(struct cam_buf_element *cbm_buf)
{
	struct cam_buf_handle *hdl;
	struct iosys_map map;

	TIME_TRACE_START(4);

	if (!cbm_buf)
		return -EINVAL;
	hdl = &cbm_buf->hdl;

	if (cbm_buf->status == CAM_BUF_INVALID)
		XRISP_PR_ERROR("invalid buf status");

	TIME_TRACE_ADD_POINT();
	if (cbm_buf->mapk) {
		map.is_iomem = false;
		map.vaddr = (void *)cbm_buf->kva;
		dma_buf_vunmap(cbm_buf->buf, &map);
	}
	TIME_TRACE_ADD_POINT();
	if (cbm_buf->mapio)
		cbm_buf_iovunmap(&cbm_buf->iomap);

	TIME_TRACE_ADD_POINT();
	cbm_dma_buf_release(cbm_buf->buf);
	TIME_TRACE_ADD_POINT();
	TIME_TRACE_CHECK(BUF_FREE_MAX_USE_TIME_MS);
	if (cbm_buf->entry)
		cbt_debugfs_uninstall(cbm_buf);

	return 0;
}

int cbm_cbt_init(void)
{
	int ret = 0;
	int i = 0;
	struct cam_buf_element *cbm_buf;

	ret = cbm_dma_heaps_find();
	if (ret)
		return ret;

	g_cam_buf_mgr.bitmap = devm_bitmap_zalloc(g_cam_buf_mgr.dev,
						  CBM_MAX_TABLE_LEN,
						  __GFP_ZERO);
	if (!g_cam_buf_mgr.bitmap) {
		XRISP_DEV_ERROR(g_cam_buf_mgr.dev, "bitmap alloc fail");
		return -ENOMEM;
	}
	g_cam_buf_mgr.bits = BITS_TO_LONGS(CBM_MAX_TABLE_LEN) *
			  sizeof(unsigned long) * BITS_PER_BYTE;
	bitmap_zero(g_cam_buf_mgr.bitmap, g_cam_buf_mgr.bits);
	set_bit(0, g_cam_buf_mgr.bitmap);
	mutex_init(&g_cam_buf_mgr.lock_tbl);
	for (i = 0; i < CBM_MAX_TABLE_LEN; i++) {
		cbm_buf = &g_cam_buf_mgr.buf_tbl[i];
		cbt_element_init(cbm_buf);
	}
	return 0;
}

void cbm_buf_release_all(void)
{
	int i = 0;
	struct cam_buf_element *cbm_buf;

	if (!cbm_valid())
		return;

	for (i = XRISP_CAM_SHM_REGION_PROVIDER; i < XRISP_CAM_SHM_REGION_MAX; i++)
		cbm_iova_region_free_idx(i);

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	for (i = 1; i < CBM_MAX_TABLE_LEN; i++) {
		if (!test_bit(i, g_cam_buf_mgr.bitmap))
			continue;

		cbm_buf = &g_cam_buf_mgr.buf_tbl[i];
		cbm_buf_lock(cbm_buf);
		cbm_buf->status = CAM_BUF_RELEASE;
		pr_cam_buf(cbm_buf);
		cbm_buf_free(cbm_buf);
		cbt_element_reinit(cbm_buf);
		cbm_buf_unlock(cbm_buf);
		clear_bit(i, g_cam_buf_mgr.bitmap);
	}

	XRISP_PR_INFO("bit map: %*pbl\n", (int)g_cam_buf_mgr.bits, g_cam_buf_mgr.bitmap);
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);
}

void cbm_buf_release_ctx(int ctx_id)
{
	int i = 0;
	struct cam_buf_element *cbm_buf;

	cbm_iova_region_free_ctx(ctx_id);

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	for (i = 1; i < CBM_MAX_TABLE_LEN; i++) {
		if (!test_bit(i, g_cam_buf_mgr.bitmap))
			continue;

		cbm_buf = &g_cam_buf_mgr.buf_tbl[i];
		cbm_buf_lock(cbm_buf);
		if (cbm_buf->hdl.ctx_id != ctx_id) {
			cbm_buf_unlock(cbm_buf);
			continue;
		}
		if (cbm_buf->status == CAM_BUF_DEFER_RELEASE) {
			pr_cam_buf(cbm_buf);
			cbm_buf_unlock(cbm_buf);
			continue;
		}
		if (cbm_buf->region_hdl.id) {
			XRISP_PR_DEBUG("buf hdl 0x%016llx in region %d, defer release",
					cbm_buf->buf_handle, cbm_buf->region_hdl.id);
			cbm_buf->hdl.ctx_id = 0;
			cbm_buf->hdl.fd = 0;
			cbm_buf->region_hdl.ctx_id = 0;
			cbm_buf->status = CAM_BUF_DEFER_RELEASE;
			pr_cam_buf(cbm_buf);
			cbm_buf_unlock(cbm_buf);
			continue;
		}
		cbm_buf_free(cbm_buf);
		cbt_element_reinit(cbm_buf);
		cbm_buf_unlock(cbm_buf);
		clear_bit(i, g_cam_buf_mgr.bitmap);
	}
	XRISP_PR_INFO("bit map: %*pbl\n", (int)g_cam_buf_mgr.bits, g_cam_buf_mgr.bitmap);
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

}

void cbm_cbt_exit(void)
{
	cbm_dma_heap_put();
	mutex_destroy(&g_cam_buf_mgr.lock_tbl);
}

static int to_dma_buf_flags(uint32_t user_flags)
{
	int ret = -EINVAL;

	if (user_flags & CAM_BUF_USER_READ_ONLY)
		ret = O_RDONLY;
	else if (user_flags & CAM_BUF_USER_WRITE_ONLY)
		ret = O_WRONLY;
	else if (user_flags & CAM_BUF_USER_READ_WRITE)
		ret = O_RDWR;
	else
		XRISP_PR_INFO("user_flags: %d\n", user_flags);

	return ret;
}

static int to_dma_dir(uint32_t user_flags)
{
	int ret = -EINVAL;

	if (user_flags & CAM_BUF_HW_READ_ONLY)
		ret = DMA_TO_DEVICE;
	else if (user_flags & CAM_BUF_HW_WRITE_ONLY)
		ret = DMA_FROM_DEVICE;
	else if (user_flags & CAM_BUF_HW_READ_WRITE)
		ret = DMA_BIDIRECTIONAL;
	else
		XRISP_PR_INFO("user_flags: %d\n", user_flags);

	return ret;
}

static int to_dma_port(uint32_t user_flags)
{
	int ret = -EINVAL;

	if (user_flags & CAM_BUF_HW_READ_ONLY)
		ret = IOMMU_READ;
	else if (user_flags & CAM_BUF_HW_WRITE_ONLY)
		ret = IOMMU_WRITE;
	else if (user_flags & CAM_BUF_HW_READ_WRITE)
		ret = IOMMU_READ | IOMMU_WRITE;
	else
		XRISP_PR_INFO("user_flags: %d\n", user_flags);

	return ret;
}

static struct dma_heap *to_dma_heap(uint32_t user_flags)
{
	if (user_flags & SEC_BUF_TYPE_PROTECT)
		return g_cam_buf_mgr.sec_heap;
	else if (user_flags & (CAM_BUF_HAL_UNCACHED))
		return g_cam_buf_mgr.system_uncached_heap;
	else
		return g_cam_buf_mgr.system_heap;
}

int cbm_buf_get(struct cam_buf_request *req, struct cam_buf_desc *desc)
{
	int ret = 0;
	struct dma_heap *heap;
	int idx = 0;
	struct cam_buf_element *cbm_buf;
	struct cam_share_buf_region *region = NULL;
	struct cam_region_handle region_hdl = { 0 };
	struct dma_buf *buf;
	struct iosys_map kmap;
	struct cam_buf_iomap iomap = { 0 };
	uint32_t sfd = 0;
	bool mapio = false;
	bool mapk = false;

	if (cbm_valid() == false)
		return -ENODEV;

	if (req == NULL || desc == NULL)
		return -EINVAL;

	if (!(to_dma_dir(req->flags) > 0 ||
	    to_dma_port(req->flags) > 0 ||
	    to_dma_buf_flags(req->flags) > 0)) {
		XRISP_PR_ERROR("inval cam buf flags 0x%x", req->flags);
		return -EINVAL;
	}

	heap = to_dma_heap(req->flags);
	if (heap == NULL) {
		XRISP_PR_ERROR("get heap failure.");
		return -ENODEV;
	}

	memcpy(&region_hdl, &req->region_handle, sizeof(struct cam_region_handle));

	if (region_hdl.id) {
		region = cbm_get_iova_region(req->region_handle);
		if (!region) {
			XRISP_PR_ERROR("invalid iova region handle 0x%08x",
					req->region_handle);
			return -EINVAL;
		}

		cbm_buf = cbm_iova_region_find_suitable_buf(region, req->size);
		if (cbm_buf) {
			cbm_buf_lock(cbm_buf);

			if ((req->flags & CAM_BUF_RPC_ALLOC) == 0) {
				cbm_buf->fd = dma_buf_fd(cbm_buf->buf, req->flags);
				get_dma_buf(cbm_buf->buf);
			}

			cbm_buf->hdl.fd = cbm_buf->fd;
			cbm_buf->hdl.ctx_id = region_hdl.ctx_id;
			cbm_buf->region_hdl.ctx_id = region_hdl.ctx_id;
			desc->buf_handle = cbm_buf->buf_handle;
			desc->iovaddr = cbm_buf->iova;
			desc->kvaddr = cbm_buf->kva;
			XRISP_PR_DEBUG("return buf handle 0x%016llx", desc->buf_handle);
			pr_cam_buf(cbm_buf);
			cbm_buf_unlock(cbm_buf);
			return 0;
		}
		cbm_iova_region_lock(region);
	}

	buf = cbm_dma_buf_alloc(heap, req->size, to_dma_buf_flags(req->flags));
	if (!buf) {
		ret = -ENOBUFS;
		goto exit;
	}

	if ((req->flags & CAM_BUF_RPC_ALLOC) == 0)
		get_dma_buf(buf);

	if (req->flags & SEC_BUF_TYPE_PROTECT)
		sfd = xr_dmabuf_helper_get_sfd(buf);

	if (req->flags & CAM_BUF_KERNEL_ACCESS) {
		ret = dma_buf_vmap(buf, &kmap);
		if (ret) {
			XRISP_PR_ERROR("dma buf vmap fail ret = %d", ret);
			goto buf_release;
		}
		mapk = true;
	}

	if (to_dma_dir(req->flags) >= 0) {
		iomap.buf = buf;
		iomap.direction = to_dma_dir(req->flags);
		iomap.iommu_port = to_dma_port(req->flags);
		iomap.region = region;
		iomap.size = req->size;
		iomap.is_sec = !!(req->flags & SEC_BUF_TYPE_PROTECT);

		ret = cbm_buf_iovmap(&iomap);
		if (ret) {
			XRISP_PR_ERROR("dma buf iomap fail ret = %d", ret);
			goto buf_vunmap;
		}
		mapio = true;
	}

	idx = cbt_get_element();
	if (idx <= 0) {
		ret = -EBADSLT;
		goto buf_iounmap;
	}
	cbm_buf = &g_cam_buf_mgr.buf_tbl[idx];
	cbm_buf_lock(cbm_buf);
	if (cbm_buf->status != CAM_BUF_INVALID) {
		XRISP_PR_ERROR("cbm buf in error status %d", cbm_buf->status);
		cbm_buf_unlock(cbm_buf);
		cbt_put_element(idx);
		ret = -EFAULT;
		goto buf_iounmap;
	}
	cbm_buf->status = CAM_BUF_ALLOC;

	if ((req->flags & CAM_BUF_RPC_ALLOC) == 0)
		cbm_buf->fd = dma_buf_fd(buf, req->flags);

	cbm_buf->i_ino = file_inode(buf->file)->i_ino;
	cbm_buf->buf = buf;
	cbm_buf->is_internal = true;
	cbm_buf->is_imported = false;
	cbm_buf->uncached = !!(req->flags & CAM_BUF_HAL_UNCACHED);
	cbm_buf->size = req->size;
	cbm_buf->sfd = sfd;
	if (mapk) {
		cbm_buf->kva = (uintptr_t)kmap.vaddr;
		cbm_buf->mapk = true;
	}
	if (mapio) {
		memcpy(&cbm_buf->iomap, &iomap, sizeof(iomap));
		cbm_buf->iova = iomap.iovaddr;
		cbm_buf->mapio = true;
	}

	cbm_buf->hdl.fd = (uint64_t)cbm_buf->fd;
	cbm_buf->hdl.idx = idx;
	cbm_buf->hdl.ctx_id = req->ctx_id;

	if (region_hdl.id) {
		cbm_buf_add_to_region(region, cbm_buf);
		cbm_buf->iomap.region = region;
		cbm_buf->region_handle =
			region->user[req->ctx_id].region_handle;
	}

	cbt_debugfs_install(g_cam_buf_mgr.cbt_entry, cbm_buf);
	pr_cam_buf(cbm_buf);

	desc->buf_handle = cbm_buf->buf_handle;
	desc->iovaddr = cbm_buf->iova;
	desc->kvaddr = cbm_buf->kva;

	cbm_buf_unlock(cbm_buf);

	if (region_hdl.id)
		cbm_iova_region_unlock(region);

	return 0;
buf_iounmap:
	if (mapio)
		cbm_buf_iovunmap(&iomap);

buf_vunmap:
	if (req->flags & CAM_BUF_KERNEL_ACCESS)
		dma_buf_vunmap(buf, &kmap);
buf_release:
	if ((req->flags & CAM_BUF_RPC_ALLOC) == 0)
		dma_buf_put(buf);

	cbm_dma_buf_release(buf);
exit:
	if (region_hdl.id)
		cbm_iova_region_unlock(region);

	desc->buf_handle = -1;
	desc->iovaddr = 0;
	desc->kvaddr = 0;
	return ret;
}

int cbm_buf_put(struct cam_buf_desc *desc)
{
	int idx = 0;
	struct cam_buf_handle hdl = {0};
	struct cam_buf_element *cbm_buf;

	TIME_TRACE_START(4);

	if (cbm_valid() == false)
		return -ENODEV;

	if (desc == NULL)
		return -EINVAL;

	memcpy(&hdl, &desc->buf_handle, sizeof(struct cam_buf_handle));
	idx = hdl.idx;
	if (hdl.idx <= 0 || hdl.idx >= CBM_MAX_TABLE_LEN) {
		XRISP_PR_ERROR("invalid table idx : %d", hdl.idx);
		return -EINVAL;
	}

	TIME_TRACE_ADD_POINT();

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	if (!test_bit(idx, g_cam_buf_mgr.bitmap)) {
		XRISP_PR_ERROR("test bit fail");
		mutex_unlock(&g_cam_buf_mgr.lock_tbl);
		return -EINVAL;
	}
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

	cbm_buf = &g_cam_buf_mgr.buf_tbl[hdl.idx];

	cbm_buf_lock(cbm_buf);
	if (cbm_buf->buf_handle != desc->buf_handle) {
		XRISP_PR_ERROR("invalid buf handle");
		cbm_buf_unlock(cbm_buf);
		return -EINVAL;
	}
	if (cbm_buf->status == CAM_BUF_INVALID) {
		XRISP_PR_ERROR("invalid buf status %d", cbm_buf->status);
		cbm_buf_unlock(cbm_buf);
		return -EINVAL;
	}

	if (cbm_buf->region_hdl.id) {
		XRISP_PR_DEBUG("buf hdl 0x%016llx in region %d, defer release",
				cbm_buf->buf_handle, cbm_buf->region_hdl.id);
		cbm_buf->hdl.ctx_id = 0;
		cbm_buf->hdl.fd = 0;
		cbm_buf->region_hdl.ctx_id = 0;
		cbm_buf->status = CAM_BUF_DEFER_RELEASE;
		pr_cam_buf(cbm_buf);
		cbm_buf_unlock(cbm_buf);
		return 0;
	}

	cbm_buf->status = CAM_BUF_RELEASE;

	pr_cam_buf(cbm_buf);

	TIME_TRACE_ADD_POINT();

	cbm_buf_free(cbm_buf);

	TIME_TRACE_ADD_POINT();

	cbt_element_reinit(cbm_buf);
	cbm_buf_unlock(cbm_buf);
	cbt_put_element(idx);

	TIME_TRACE_ADD_POINT();
	TIME_TRACE_CHECK(BUF_FREE_MAX_USE_TIME_MS);
	return 0;
}

static bool cbm_buf_is_internal(int fd, unsigned long i_ino)
{
	uint32_t i = 0;
	bool is_internal = false;

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	for_each_set_bit(i, g_cam_buf_mgr.bitmap, g_cam_buf_mgr.bits) {
		if ((g_cam_buf_mgr.buf_tbl[i].fd == fd) &&
			(g_cam_buf_mgr.buf_tbl[i].i_ino == i_ino)) {
			is_internal = g_cam_buf_mgr.buf_tbl[i].is_internal;
			break;
		}
	}
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);
	return is_internal;
}

int cbm_buf_map(struct cam_buf_map *map_info, struct cam_buf_desc *desc)
{
	int ret = 0;
	int idx = 0;
	unsigned long i_ino;
	bool is_internal;
	struct cam_buf_element *cbm_buf;
	struct cam_share_buf_region *region = NULL;
	struct cam_region_handle region_hdl;
	struct dma_buf *buf;
	bool mapk = false;
	struct iosys_map kmap;
	struct cam_buf_iomap iomap = { 0 };
	uint32_t sfd = 0;

	if (cbm_valid() == false)
		return -ENODEV;

	if (map_info == NULL || desc == NULL)
		return -EINVAL;

	if (to_dma_dir(map_info->flags) < 0 ||
	    to_dma_port(map_info->flags) < 0) {
		XRISP_PR_ERROR("inval cam buf flags 0x%x", map_info->flags);
		return -EINVAL;
	}

	memcpy(&region_hdl, &map_info->region_handle, sizeof(struct cam_region_handle));
	if (region_hdl.id) {
		region = cbm_get_iova_region(map_info->region_handle);
		if (!region) {
			XRISP_PR_ERROR("invalid iova region 0x%08x", map_info->region_handle);
			return -EINVAL;
		}
		cbm_iova_region_lock(region);
	}

	buf = dma_buf_get(map_info->fd);
	if (IS_ERR_OR_NULL(buf)) {
		ret = PTR_ERR(buf);
		XRISP_PR_ERROR("import dma_buf fd fail ret = %d", ret);
		goto exit;
	}

	i_ino = file_inode(buf->file)->i_ino;
	is_internal = cbm_buf_is_internal(map_info->fd, i_ino);
	if (map_info->flags & CAM_BUF_KERNEL_ACCESS) {
		ret = dma_buf_vmap(buf, &kmap);
		if (ret) {
			XRISP_PR_ERROR("dma buf vmap fail ret = %d", ret);
			goto buf_put;
		}
		mapk = true;
	}

	iomap.buf = buf;
	iomap.region = region;
	iomap.direction = to_dma_dir(map_info->flags);
	iomap.iommu_port = to_dma_port(map_info->flags);
	iomap.size = 0;
	iomap.is_sec = !!(map_info->flags & SEC_BUF_TYPE_PROTECT);

	ret = cbm_buf_iovmap(&iomap);
	if (ret) {
		XRISP_PR_ERROR("dma buf iomap fail ret = %d", ret);
		goto buf_vunmap;
	}

	idx = cbt_get_element();
	if (idx <= 0) {
		ret = -EBADSLT;
		goto buf_iounmap;
	}

	cbm_buf = &g_cam_buf_mgr.buf_tbl[idx];
	cbm_buf_lock(cbm_buf);
	if (cbm_buf->status != CAM_BUF_INVALID) {
		XRISP_PR_ERROR("cbm buf req error status");
		cbm_buf_unlock(cbm_buf);
		cbt_put_element(idx);
		ret = -EBADSLT;
		goto buf_iounmap;
	}

	cbm_buf->fd = map_info->fd;
	cbm_buf->i_ino = i_ino;
	cbm_buf->buf = buf;
	cbm_buf->is_internal = is_internal;
	cbm_buf->is_imported = true;
	cbm_buf->uncached = !!(map_info->flags & CAM_BUF_HAL_UNCACHED);
	cbm_buf->size = iomap.size;
	if (mapk) {
		cbm_buf->kva = (uintptr_t)kmap.vaddr;
		cbm_buf->mapk = true;
	}
	memcpy(&cbm_buf->iomap, &iomap, sizeof(iomap));
	cbm_buf->iova = iomap.iovaddr;
	cbm_buf->sfd = sfd;
	cbm_buf->mapio = true;
	cbm_buf->status = CAM_BUF_MAP;
	cbm_buf->hdl.fd = cbm_buf->fd;
	cbm_buf->hdl.idx = idx;
	cbm_buf->hdl.ctx_id = map_info->ctx_id;
	if (region_hdl.id) {
		cbm_buf_add_to_region(region, cbm_buf);
		cbm_buf->iomap.region = region;
		cbm_buf->region_handle =
			region->user[map_info->ctx_id].region_handle;
	}

	cbt_debugfs_install(g_cam_buf_mgr.cbt_entry, cbm_buf);
	pr_cam_buf(cbm_buf);

	cbm_buf_unlock(cbm_buf);
	if (region_hdl.id)
		cbm_iova_region_unlock(region);

	desc->buf_handle = cbm_buf->buf_handle;
	desc->iovaddr = cbm_buf->iova;
	desc->kvaddr = cbm_buf->kva;
	return 0;

buf_iounmap:
	cbm_buf_iovunmap(&iomap);
buf_vunmap:
	if (map_info->flags & CAM_BUF_KERNEL_ACCESS)
		dma_buf_vunmap(buf, &kmap);
buf_put:
	dma_buf_put(buf);
exit:
	if (region_hdl.id)
		cbm_iova_region_unlock(region);

	desc->buf_handle = -1;
	desc->iovaddr = 0;
	desc->kvaddr = 0;

	return ret;
}

static void cdm_dma_buf_partial_cache_ops(struct device *dev,
		dma_addr_t phys,
		size_t size,
		enum dma_data_direction dir,
		enum cam_buf_cache_ops op)
{
	//XRISP_PR_INFO("%s cache phys:0x%lx size:%zu.",
	//	((op == CAM_BUF_CPU_ACCESS_BEGIN) ? "invalid" : "flush"),
	//	(unsigned long)phys,
	//	size);

	switch (op) {
	case CAM_BUF_CPU_ACCESS_BEGIN:
		dma_sync_single_for_cpu(dev, phys, size, dir);
		break;
	case CAM_BUF_CPU_ACCESS_END:
		dma_sync_single_for_device(dev, phys, size, dir);
		break;
	default:
		XRISP_PR_ERROR("unknown cam buf cache ops");
		break;
	}
}

static int cbm_dma_buf_partial_cache(struct cam_buf_cache *cache,
		struct cam_buf_element *cbm_buf)
{
	int ret = 0;
	struct device *dev;
	struct scatterlist *sgl;
	struct scatterlist *sg;
	int i = 0;
	struct dma_buf *dmabuf;
	struct cam_buf_iomap *iomap;
	struct dma_buf_attachment *attach;
	phys_addr_t paddr;
	int offset = 0;
	int size = 0;
	int nents = 0;
	int sg_offset = 0;
	int pre_len = 0;
	int len = 0;
	int updata_size = 0;

	if ((!cbm_buf) || (!cache) || (!cbm_buf->buf))
		return -EINVAL;

	iomap = &cbm_buf->iomap;
	if ((!iomap->sgl) || (!iomap->attach) || (!iomap->sgl->sgl))
		return -EINVAL;

	sgl    = iomap->sgl->sgl;
	nents  = iomap->sgl->orig_nents;
	attach = iomap->attach;
	dev    = attach->dev;
	dmabuf = cbm_buf->buf;

	if (cbm_buf->uncached) {
		XRISP_PR_DEBUG("dmabuf is uncached.");
		return ret;
	}

	offset = cache->offset;
	size   = cache->size;
	//XRISP_PR_INFO("offset:%d size:%d nents:%d dmabuf_size:%d. cache line:%d",
	//	offset, size, nents, (unsigned int)cbm_buf->size,
	//	dma_get_cache_alignment());
	if ((size <= 0) || (offset + size > cbm_buf->size))
		return -EINVAL;

	for_each_sg(sgl, sg, nents, i) {
		paddr = sg_phys(sg);
		pre_len = len;
		len += sg->length;
		//XRISP_PR_INFO("nents:%d i:%d paddr:0x%lx sg_len:%d total_len:%d.",
		//	nents, i, (unsigned long)paddr, sg->length, len);
		if (offset >= len) {
			continue;
		} else if ((offset < len) && (offset + size <= len)) {
			if (offset > pre_len) {
				sg_offset = offset - pre_len;
				updata_size = size;
			} else {
				sg_offset = 0;
				updata_size = offset + size - pre_len;
			}
			cdm_dma_buf_partial_cache_ops(dev,
				paddr + sg_offset, updata_size,
				cbm_buf->iomap.direction, cache->ops);
			break;
		} else if ((offset < len) && (offset + size > len)) {
			if (offset > pre_len) {
				sg_offset = offset - pre_len;
				updata_size = len - offset;
			} else {
				sg_offset = 0;
				updata_size = sg->length;
			}
			cdm_dma_buf_partial_cache_ops(dev,
				paddr + sg_offset, updata_size,
				cbm_buf->iomap.direction, cache->ops);
		} else {
			continue;
		}
	}

	return ret;
}

int cbm_dma_buf_cache_ops(struct cam_buf_cache *cache)
{
	int ret = 0;
	int idx = 0;
	struct cam_buf_handle hdl = {0};
	struct cam_buf_element *cbm_buf;

	if (!cbm_valid())
		return -ENODEV;

	if (!cache)
		return -EINVAL;
	memcpy(&hdl, &cache->buf_handle, sizeof(struct cam_buf_handle));
	idx = hdl.idx;
	if (hdl.idx <= 0 || hdl.idx >= CBM_MAX_TABLE_LEN) {
		XRISP_PR_ERROR("invalid table idx : %d", hdl.idx);
		return -EINVAL;
	}

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	if (!test_bit(idx, g_cam_buf_mgr.bitmap)) {
		XRISP_PR_ERROR("test bit fail");
		mutex_unlock(&g_cam_buf_mgr.lock_tbl);
		return -EINVAL;
	}
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

	cbm_buf = &g_cam_buf_mgr.buf_tbl[hdl.idx];
	cbm_buf_lock(cbm_buf);
	if (cbm_buf->status == CAM_BUF_INVALID ||
	    cbm_buf->buf == NULL) {
		XRISP_PR_INFO("refresh already put buf cache");
		cbm_buf_unlock(cbm_buf);
		return -EINVAL;
	}

	if (!cache->is_partial) {
		switch (cache->ops) {
		case CAM_BUF_CPU_ACCESS_BEGIN:
			ret = dma_buf_begin_cpu_access(cbm_buf->buf, cbm_buf->iomap.direction);
			if (ret)
				XRISP_PR_ERROR("dma buf begin cpu access fail ret = %d", ret);
			break;
		case CAM_BUF_CPU_ACCESS_END:
			ret = dma_buf_end_cpu_access(cbm_buf->buf, cbm_buf->iomap.direction);
			if (ret)
				XRISP_PR_ERROR("dma buf end cpu access fail ret = %d", ret);
			break;
		default:
			XRISP_PR_ERROR("unknown cam buf cache ops");
			break;
		}
	} else {
		ret = cbm_dma_buf_partial_cache(cache, cbm_buf);
		if (ret) {
			XRISP_PR_ERROR("dma buf cache %s fail ret = %d",
			    ((cache->ops == CAM_BUF_CPU_ACCESS_BEGIN) ? "invalid" : "flush"),
			    ret);
		}
	}

	cbm_buf_unlock(cbm_buf);
	return ret;
}

static inline int cbm_buf_cpu_access_begin(struct xrisp_cam_buf_cache cache_req, int ctx_id)
{
	struct cam_buf_cache cache;
	struct cam_buf_handle hdl = {0};

	memcpy(&hdl, &cache_req.buf_handle, sizeof(struct cam_buf_handle));
	if (hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("buffer 0x%016llx belongs ctx %d, current ctx %d",
				cache_req.buf_handle, hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	cache.buf_handle = cache_req.buf_handle;
	cache.is_partial = cache_req.is_partial;
	cache.offset     = cache_req.offset;
	cache.size       = cache_req.size;
	cache.ops        = CAM_BUF_CPU_ACCESS_BEGIN;
	return cbm_dma_buf_cache_ops(&cache);
}

static inline int cbm_buf_cpu_access_end(struct xrisp_cam_buf_cache cache_req, int ctx_id)
{
	struct cam_buf_cache cache;
	struct cam_buf_handle hdl = {0};

	memcpy(&hdl, &cache_req.buf_handle, sizeof(struct cam_buf_handle));
	if (hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("buffer 0x%016llx belong ctx %d, current ctx %d",
				cache_req.buf_handle, hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	cache.buf_handle = cache_req.buf_handle;
	cache.is_partial = cache_req.is_partial;
	cache.offset     = cache_req.offset;
	cache.size       = cache_req.size;
	cache.ops        = CAM_BUF_CPU_ACCESS_END;
	return cbm_dma_buf_cache_ops(&cache);
}

static int xrisp_cam_buf_alloc_map(struct xrisp_cam_buf_req *buf_req, int ctx_id)
{
	int ret = 0;
	struct cam_buf_request req;
	struct cam_buf_desc desc;
	struct cam_buf_handle hdl = {0};
	struct cam_region_handle region_hdl = {0};

	if (buf_req->size == 0 || buf_req->size > XRISP_CAM_BUF_MAX_SIZE) {
		XRISP_PR_ERROR("invalid buf size 0x%x, max allowed 0x%x",
				buf_req->size, XRISP_CAM_BUF_MAX_SIZE);
		return -EINVAL;
	}

	req.size = buf_req->size;
	req.flags = buf_req->flags;
	req.region_handle = buf_req->buf_region;
	req.ctx_id = ctx_id;

	memcpy(&region_hdl, &buf_req->buf_region, sizeof(struct cam_region_handle));
	if (region_hdl.id && region_hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("region 0x%08x belongs ctx %d, current ctx %d",
				req.region_handle, region_hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	ret = cbm_buf_get(&req, &desc);
	if (ret) {
		XRISP_PR_ERROR("alloc buf fail ret = %d", ret);
		return ret;
	}

	memcpy(&hdl, &desc.buf_handle, sizeof(struct cam_buf_handle));
	buf_req->desc.buf_handle = desc.buf_handle;
	buf_req->desc.fd = hdl.fd;
	buf_req->desc.hwaddr = desc.iovaddr;

	return 0;
}

static int xrisp_cam_buf_map(struct xrisp_cam_buf_map *buf_map, int ctx_id)
{
	int ret = 0;
	struct cam_buf_map map;
	struct cam_buf_desc desc;
	struct cam_buf_handle hdl = {0};
	struct cam_region_handle region_hdl = {0};

	map.fd = buf_map->fd;
	map.flags = buf_map->flags;
	map.region_handle = buf_map->buf_region;
	map.ctx_id = ctx_id;

	memcpy(&region_hdl, &buf_map->buf_region, sizeof(struct cam_region_handle));
	if (region_hdl.id != 0 && region_hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("region 0x%08x belongs ctx %d, current ctx %d",
				map.region_handle, region_hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	ret = cbm_buf_map(&map, &desc);
	if (ret) {
		XRISP_PR_ERROR("map buf fail ret = %d", ret);
		return ret;
	}

	memcpy(&hdl, &desc.buf_handle, sizeof(struct cam_buf_handle));
	buf_map->desc.buf_handle = desc.buf_handle;
	buf_map->desc.fd = hdl.fd;
	buf_map->desc.hwaddr = desc.iovaddr;

	return 0;
}

static int xrisp_cam_buf_release(struct xrisp_cam_buf_release release, int ctx_id)
{
	struct cam_buf_desc desc;
	struct cam_buf_handle hdl = {0};

	memcpy(&hdl, &release.buf_handle, sizeof(struct cam_buf_handle));
	if (hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("buffer 0x%016llx belong ctx %d, current ctx %d",
				release.buf_handle, hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	desc.buf_handle = release.buf_handle;

	return cbm_buf_put(&desc);
}

static int xrisp_cam_region_free(uint32_t region_handle, int ctx_id)
{

	struct cam_region_handle hdl = {0};

	memcpy(&hdl, &region_handle, sizeof(struct cam_region_handle));
	if (hdl.ctx_id != ctx_id) {
		XRISP_PR_ERROR("region 0x%08x belong ctx %d, current ctx %d",
				region_handle, hdl.ctx_id, ctx_id);
		return -EINVAL;
	}

	return cbm_iova_region_free(region_handle);
}

int xrisp_cbm_ioctl(void *cmd, int ctx_id)
{
	int ret = 0;
	struct xrisp_control_arg *arg;
	uint32_t log_info = EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG;
	ktime_t ioctl_start, ioctl_use;

	if (!cmd)
		return -EINVAL;

	arg = (struct xrisp_control_arg *)cmd;
	ioctl_start = ktime_get();
	switch (arg->op_code) {
	case XRISP_CBM_BUF_ALLOC_MAP: {
		struct xrisp_cam_buf_req req;

		if (arg->size != sizeof(req)) {
			ret = -EINVAL;
			break;
		}

		if (copy_from_user(&req, u64_to_user_ptr(arg->handle),
		    sizeof(req))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = xrisp_cam_buf_alloc_map(&req, ctx_id);
		if (ret) {
			if (ret != -EDOM) {
				int panic_flag = 0;

				panic_flag = atomic_read(&fw_panic_flag);

				if (panic_flag == 0)
					edr_drv_submit_api(EDR_MCU, EDR_BUF_ALLOC_ERROR, log_info, 1, 1, 0);
			}
			XRISP_PR_ERROR("alloc buffer fail");
		}

		if (copy_to_user(u64_to_user_ptr(arg->handle), &req,
		    sizeof(req))) {
			XRISP_PR_ERROR("fail copy to user");
			ret = -EINVAL;
			break;
		}
	}
	break;

	case XRISP_CBM_BUF_MAP: {
		struct xrisp_cam_buf_map map;

		if (arg->size != sizeof(map)) {
			ret = -EINVAL;
			break;
		}

		if (copy_from_user(&map, u64_to_user_ptr(arg->handle), sizeof(map))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = xrisp_cam_buf_map(&map, ctx_id);
		if (ret) {
			if (atomic_read(&fw_panic_flag) == 0) {
				edr_drv_submit_api(EDR_MCU, EDR_BUF_MAP_ERROR, log_info, 1, 1, 0);
					pr_err("map buffer fail");
			}
		}

		if (copy_to_user(u64_to_user_ptr(arg->handle), &map,
		    sizeof(map))) {
			XRISP_PR_ERROR("fail copy to user");
			ret = -EINVAL;
			break;
		}
	}
	break;

	case XRISP_CBM_BUF_RELEASE: {
		struct xrisp_cam_buf_release release;

		if (arg->size != sizeof(release)) {
			ret = -EINVAL;
			break;
		}
		if (copy_from_user(&release, u64_to_user_ptr(arg->handle),
		    sizeof(release))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = xrisp_cam_buf_release(release, ctx_id);
		if (ret)
			XRISP_PR_ERROR("release buffer handle 0x%016llx fail", release.buf_handle);

	}
	break;

	case XRISP_CBM_BUF_CPU_ACCESS_BEGIN: {
		struct xrisp_cam_buf_cache cache;

		if (arg->size != sizeof(cache)) {
			ret = -EINVAL;
			break;
		}
		if (copy_from_user(&cache, u64_to_user_ptr(arg->handle),
		    sizeof(cache))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = cbm_buf_cpu_access_begin(cache, ctx_id);
	}
	break;

	case XRISP_CBM_BUF_CPU_ACCESS_END: {
		struct xrisp_cam_buf_cache cache;

		if (arg->size != sizeof(cache)) {
			ret = -EINVAL;
			break;
		}
		if (copy_from_user(&cache, u64_to_user_ptr(arg->handle),
		    sizeof(cache))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = cbm_buf_cpu_access_end(cache, ctx_id);
	}
	break;

	case XRISP_CBM_BUF_FREE_IOVA_REGION: {
		struct xrisp_cam_buf_region region;

		if (arg->size != sizeof(region)) {
			ret = -EINVAL;
			break;
		}
		if (copy_from_user(&region, u64_to_user_ptr(arg->handle),
		    sizeof(region))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = xrisp_cam_region_free(region.region_handle, ctx_id);
	}
	break;

	case XRISP_CBM_BUF_ALLOC_IOVA_REGION: {
		struct xrisp_cam_buf_region region;
		int ret = 0;

		if (arg->size != sizeof(region)) {
			ret = -EINVAL;
			break;
		}
		if (copy_from_user(&region, u64_to_user_ptr(arg->handle),
		    sizeof(region))) {
			XRISP_PR_ERROR("fail copy from user");
			ret = -EINVAL;
			break;
		}

		ret = cbm_iova_region_alloc(region.region_id, ctx_id);
		if (ret < 0) {
			if (atomic_read(&fw_panic_flag) == 0)
				edr_drv_submit_api(EDR_MCU, EDR_IOVA_REGION_ALLOC_ERROR, log_info, 1, 1, 0);
			XRISP_PR_ERROR("iova region alloc fail ctx %d", ctx_id);
			break;
		}
		region.region_handle = ret;
		if (copy_to_user(u64_to_user_ptr(arg->handle), &region,
		    sizeof(region))) {
			XRISP_PR_ERROR("fail copy to user");
			ret = -EFAULT;
			break;
		}
	}
	break;

	default:
		XRISP_PR_ERROR("no such cmd");
		ret = -ENOIOCTLCMD;
		break;
	}

	ioctl_use = ktime_ms_delta(ktime_get(), ioctl_start);
	//if (ioctl_use > ISP_IOCTL_TIMEMS_MAX)
	//	XRISP_PR_INFO("cbm ioctl %d use long time: %lldms", arg->op_code, ioctl_use);

	return ret;
}

__maybe_unused
static int xrisp_cdm_user_shm_get_by_handle(uint64_t buf_handle, uintptr_t *kva, uint32_t *len)
{
	uint32_t idx = 0;
	struct cam_buf_handle s_handle = {0};
	struct cam_buf_element *buf_element;

	if (unlikely(!cbm_valid()))
		return -ENODEV;

	memcpy(&s_handle, &buf_handle, sizeof(struct cam_buf_handle));
	idx = s_handle.idx;

	if (unlikely(idx >= CBM_MAX_TABLE_LEN)) {
		XRISP_PR_ERROR("invalid buf idx[%d]", idx);
		return -EINVAL;
	}

	mutex_lock(&g_cam_buf_mgr.lock_tbl);
	if (test_bit(idx, g_cam_buf_mgr.bitmap) == 0) {
		mutex_unlock(&g_cam_buf_mgr.lock_tbl);
		XRISP_PR_ERROR("buf idx[%d] no map", idx);
		return -EINVAL;
	}
	mutex_unlock(&g_cam_buf_mgr.lock_tbl);

	buf_element = &g_cam_buf_mgr.buf_tbl[idx];
	cbm_buf_lock(buf_element);
	if (buf_element->status < CAM_BUF_ALLOC || !buf_element->uncached) {
		cbm_buf_unlock(buf_element);

		XRISP_PR_ERROR("buf idx[%d] status err, status=%d, uncache=%d", idx,
			       buf_element->status, buf_element->uncached);
		return -EINVAL;
	}

	*kva = buf_element->kva;
	*len = buf_element->size;

	cbm_buf_unlock(buf_element);

	XRISP_PR_INFO("buf find success, hdl=0x%llx,  kva=0x%lx, len=%u", buf_handle, *kva, *len);

	return 0;
}
