// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "cbm_iova", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "cbm_iova", __func__, __LINE__

#include <linux/list.h>
#include <linux/iommu.h>
#include <linux/mutex.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/printk.h>
#include <linux/dma-buf.h>
#include <linux/completion.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_cbm.h"
#include "xrisp_cbm_api.h"
#include "xrisp_rproc_api.h"
#include "xrisp_log.h"

#define XRISP_MPU_SET_TIMEOUT_MS (2000)

size_t sg_table_len(struct sg_table *sg_tlb)
{
	size_t size = 0;
	int i = 0;
	struct scatterlist *s = NULL;

	//XRISP_PR_DEBUG("sg nents %d orig_nents %d", sg_tlb->nents, sg_tlb->orig_nents);
	for_each_sg((sg_tlb->sgl), (s), (sg_tlb->orig_nents), (i)) {
	//XRISP_PR_DEBUG("sg %d, phy : 0x%llx length : %d", i, sg_phys(s), s->length);
	//XRISP_PR_DEBUG("dma_address %llx, dma_length : %d", s->dma_address, s->dma_length);
		size += s->length;
	}
	return size;
}

static void cbm_set_mpu_region_cb(void *priv, void *msg)
{
	struct cam_buf_manager *cam_buf_mgr = priv;
	struct xrisp_set_mpu_region *mpu_region = msg;

	if (mpu_region->msg == XRISP_RPROC_SET_MUP_REGION_DONE)
		complete(&cam_buf_mgr->set_region_complete);
}

static int cbm_set_mpu_region(struct cam_share_buf_region *region)
{
	int ret = 0;
	struct xrisp_set_mpu_region mpu_region;

	mpu_region.msg = XRISP_RPROC_SET_MUP_REGION;
	mpu_region.region_id = region->region_id;
	mpu_region.base = region->addr_base;
	mpu_region.size = region->cur_size;

	if (region->region_id == XRISP_CAM_SHM_REGION_FW_PERVIEW ||
	    region->region_id == XRISP_CAM_SHM_REGION_FW_SNAPSHOT) {
		return 0;
	}

	xrisp_rproc_mpu_lock();
	if (!xrisp_rproc_mpu_avail()) {
		xrisp_rproc_mpu_unlock();
		return 0;
	}

	reinit_completion(&g_cam_buf_mgr.set_region_complete);

	ret = xrisp_rproc_ipcc_msg_send_sync((unsigned int *)(void *)&mpu_region, sizeof(mpu_region));
	if (ret) {
		XRISP_PR_ERROR(
			"send set mpu region fail ret = %d, mpu region %d, base 0x%llx, size 0x%x",
			ret, mpu_region.region_id, mpu_region.base, mpu_region.size);
		xrisp_rproc_mpu_unlock();
		return ret;
	}

	ret = wait_for_completion_timeout(&g_cam_buf_mgr.set_region_complete,
					  msecs_to_jiffies(XRISP_MPU_SET_TIMEOUT_MS));
	if (ret) {
		XRISP_PR_DEBUG("set mpu region %d, base 0x%llx, size 0x%x, completion use %d ms",
			       mpu_region.region_id, mpu_region.base, mpu_region.size,
			       XRISP_MPU_SET_TIMEOUT_MS - jiffies_to_msecs(ret));
		xrisp_rproc_mpu_unlock();
		return 0;
	}

	xrisp_rproc_mpu_unlock();
	XRISP_PR_ERROR("set mpu region %d ,base 0x%llx, size 0x%x, timeout", region->region_id,
		       mpu_region.base, mpu_region.size);
	return -ETIMEDOUT;
}

static int cbm_mpu_region_start(void *priv)
{
	int ret = 0;
	int i = 0;
	struct cam_share_buf_region *region;

	for (i = XRISP_CAM_SHM_REGION_PROVIDER; i < XRISP_CAM_SHM_REGION_MAX; i++) {
		int user_count = 0;

		region = &g_cam_buf_mgr.sh_buf_region[i];
		cbm_iova_region_lock(region);
		user_count = atomic_read(&region->user_count);
		if (region->cur_size == 0 || user_count == 0) {
			cbm_iova_region_unlock(region);
			continue;
		}

		ret = cbm_set_mpu_region(region);
		if (ret) {
			cbm_iova_region_unlock(region);
			break;
		}
		cbm_iova_region_unlock(region);

	}

	return ret;
}

static void cbm_mpu_region_stop(void *priv, bool crashed)
{

}

int cbm_iova_region_init(void)
{
	struct device_node *np = g_cam_buf_mgr.dev->of_node;
	struct device_node *iova_region_np;
	struct device_node *child;
	uint64_t range[2];
	uint64_t start, end;
	struct cam_share_buf_region *region;
	uint32_t region_id = 0;
	uint32_t region_size = 0;

	if (of_property_read_u64_array(np, "iova-range", range, 2)) {
		XRISP_PR_ERROR("fail read iova-range");
		return -EINVAL;
	}
	start = range[0];
	end = range[0] +  range[1];

	iova_region_np = of_get_child_by_name(np, "iova-region");
	if (!iova_region_np) {
		XRISP_PR_ERROR("fail get iova-region");
		return -EINVAL;
	}

	for_each_child_of_node(iova_region_np, child) {
		if (of_property_read_u32(child, "id", &region_id)) {
			XRISP_PR_ERROR("region %s missing id", child->name);
			return -EINVAL;
		}
		if (region_id <= XRISP_CAM_SHM_REGION_INVALID ||
		    region_id >= XRISP_CAM_SHM_REGION_MAX) {
			XRISP_PR_ERROR("region %s invalid id %d", child->name, region_id);
			return -EINVAL;
		}
		region = &g_cam_buf_mgr.sh_buf_region[region_id];
		region->region_id = region_id;
		if (of_property_read_u32(child, "size", &region_size)) {
			XRISP_PR_ERROR("region %s missing size", child->name);
			return -EINVAL;
		}
		region->addr_base = start;
		region->max_size = region_size;
		region->cur_size = 0;
		INIT_LIST_HEAD(&region->buf_elem);
		atomic_set(&region->user_count, 0);
		mutex_init(&region->lock);
		cbm_iova_region_sysfs_install(region);
		XRISP_PR_DEBUG("region %d, user_count %d base 0x%llx, size 0x%zx",
				region->region_id, atomic_read(&region->user_count),
				region->addr_base, region->max_size);
		start += region_size;
		if (start > end) {
			XRISP_PR_ERROR("iova-range overflow start 0x%llx", start);
			return -EINVAL;
		}
	}

	init_completion(&g_cam_buf_mgr.set_region_complete);

	xrisp_rproc_msg_register(XRISP_RPROC_SET_MUP_REGION_DONE,
				 cbm_set_mpu_region_cb, &g_cam_buf_mgr);
	xrisp_register_rproc_mpu_ops(&g_cam_buf_mgr,
				      cbm_mpu_region_start,
				      cbm_mpu_region_stop);
	return 0;
}

void cbm_iova_region_exit(void)
{
	int i = 0;

	xrisp_rproc_msg_unregister(XRISP_RPROC_SET_MUP_REGION_DONE);
	xrisp_unregister_rproc_mpu_ops();

	for (i = XRISP_CAM_SHM_REGION_PROVIDER; i < XRISP_CAM_SHM_REGION_MAX; i++)
		cbm_iova_region_sysfs_uninstall(&g_cam_buf_mgr.sh_buf_region[i]);
}

int cbm_iova_region_alloc(uint32_t region_id, int ctx_id)
{
	int ret = 0;
	struct cam_share_buf_region *region;

	if (region_id <= XRISP_CAM_SHM_REGION_INVALID || region_id >= XRISP_CAM_SHM_REGION_MAX) {
		XRISP_PR_ERROR("unkonwn region invlid %d", region_id);
		return -EINVAL;
	}

	XRISP_PR_DEBUG("ctx %d alloc region %d", ctx_id, region_id);

	region = &g_cam_buf_mgr.sh_buf_region[region_id];
	cbm_iova_region_lock(region);
	if (region->user[ctx_id].region_handle != 0) {
		XRISP_PR_ERROR("region : %d, has alloc by ctx %d",
				region->user[ctx_id].hdl.id,
				region->user[ctx_id].hdl.ctx_id);
		ret = -EINVAL;
		goto iova_region_unlock;
	}
	region->user[ctx_id].hdl.ctx_id = ctx_id;
	region->user[ctx_id].hdl.id = region_id;
	atomic_inc(&region->user_count);
	ret = region->user[ctx_id].region_handle;
	XRISP_PR_DEBUG("alloc region %d, user_count %d, region handle 0x%08x",
		region->region_id, atomic_read(&region->user_count), ret);
iova_region_unlock:
	cbm_iova_region_unlock(region);
	return ret;
}

int cbm_iova_region_free(uint32_t region_handle)
{
	int ret = 0;
	struct cam_share_buf_region *region;
	struct cam_region_handle region_hdl = {0};
	struct cam_buf_element *buf = NULL, *tmp = NULL;
	struct cam_buf_desc desc;
	int user_count;

	memcpy(&region_hdl, &region_handle, sizeof(struct cam_region_handle));
	if (region_hdl.id < XRISP_CAM_SHM_REGION_PROVIDER ||
	    region_hdl.id >= XRISP_CAM_SHM_REGION_MAX) {
		XRISP_PR_ERROR("ctx %d invalid region id %d",
				region_hdl.ctx_id, region_hdl.id);
		return -EINVAL;
	}

	region = &g_cam_buf_mgr.sh_buf_region[region_hdl.id];
	cbm_iova_region_lock(region);
	if (region->user[region_hdl.ctx_id].region_handle != region_handle) {
		XRISP_PR_WARN("ctx %d invalid region handle %08x != %08x",
				region_hdl.ctx_id,
				region->user[region_hdl.ctx_id].region_handle,
				region_handle);
		cbm_iova_region_unlock(region);
		return -EINVAL;
	}
	if (!atomic_dec_and_test(&region->user_count)) {
		region->user[region_hdl.ctx_id].region_handle = 0;
		XRISP_PR_DEBUG("region %d in use", region_hdl.id);
		goto iova_region_unlock;
	}
	user_count = atomic_read(&region->user_count);
	if (region->cur_size > 0 && user_count == 0) {
		region->cur_size = 0;
		ret = cbm_set_mpu_region(region);
		if (ret)
			XRISP_PR_WARN("set mpu region fail");
	}
	region->user[region_hdl.ctx_id].region_handle = 0;
	list_for_each_entry_safe((buf), (tmp), (&region->buf_elem), region_head) {
		if (atomic_read(&region->user_count) == 0)
			cbm_buf_del_form_region(buf);

		desc.buf_handle = buf->buf_handle;
		if (cbm_buf_put(&desc))
			XRISP_PR_ERROR("release buffer handle 0x%016llx fail", desc.buf_handle);
		else
			XRISP_PR_DEBUG("release buffer handle 0x%016llx", desc.buf_handle);
	}

iova_region_unlock:
	XRISP_PR_DEBUG("free region %d, user_count %d, region handle 0x%08x",
		region->region_id, atomic_read(&region->user_count), region_handle);
	cbm_iova_region_unlock(region);
	return ret;
}

int cbm_iova_region_free_idx(uint32_t region_idx)
{
	int ret = 0;
	struct cam_share_buf_region *region;
	struct cam_buf_element *buf = NULL, *tmp = NULL;
	struct cam_buf_desc desc;

	if (region_idx < XRISP_CAM_SHM_REGION_PROVIDER ||
	    region_idx >= XRISP_CAM_SHM_REGION_MAX) {
		XRISP_PR_ERROR("invalid region id %d", region_idx);
		return -EINVAL;
	}

	region = &g_cam_buf_mgr.sh_buf_region[region_idx];

	cbm_iova_region_lock(region);
	if (atomic_read(&region->user_count)) {
		XRISP_PR_WARN("region id %d user count %d",
			       region_idx,
			       atomic_read(&region->user_count));
	}

	if (region->cur_size > 0) {
		region->cur_size = 0;
		ret = cbm_set_mpu_region(region);
		if (ret)
			XRISP_PR_WARN("set mpu region fail");
	}

	list_for_each_entry_safe((buf), (tmp), (&region->buf_elem), region_head) {
		cbm_buf_del_form_region(buf);
		desc.buf_handle = buf->buf_handle;
		if (cbm_buf_put(&desc))
			XRISP_PR_ERROR("release buffer handle 0x%016llx fail", desc.buf_handle);
		else
			XRISP_PR_DEBUG("release buffer handle 0x%016llx", desc.buf_handle);
	}
	atomic_set(&region->user_count, 0);
	cbm_iova_region_unlock(region);
	return ret;
}

int cbm_iova_region_free_ctx(int ctx_id)
{
	int i = 0;
	union region_handle region_hdl;

	if (!cbm_valid())
		return -EINVAL;

	for (i = XRISP_CAM_SHM_REGION_PROVIDER; i < XRISP_CAM_SHM_REGION_MAX; i++) {
		region_hdl.hdl.ctx_id = ctx_id;
		region_hdl.hdl.id = i;
		cbm_iova_region_free(region_hdl.region_handle);
	}

	return 0;
}

int cbm_iova_region_size(uint32_t region_handle)
{
	int ret = 0;
	struct cam_share_buf_region *region;
	struct cam_region_handle region_hdl;

	memcpy(&region_hdl, &region_handle, sizeof(struct cam_region_handle));

	if (region_hdl.id < XRISP_CAM_SHM_REGION_PROVIDER ||
	    region_hdl.id >= XRISP_CAM_SHM_REGION_MAX) {
		XRISP_PR_ERROR("ctx %d invalid region id %d",
				region_hdl.ctx_id, region_hdl.id);
		return -EINVAL;
	}

	region = &g_cam_buf_mgr.sh_buf_region[region_hdl.id];
	cbm_iova_region_lock(region);
	if (region->user[region_hdl.ctx_id].region_handle != region_handle) {
		XRISP_PR_WARN("ctx %d invalid region handle %08x != %08x",
				region_hdl.ctx_id,
				region->user[region_hdl.ctx_id].region_handle,
				region_handle);
		cbm_iova_region_unlock(region);
		return -EINVAL;
	}
	ret = region->max_size;
	cbm_iova_region_unlock(region);

	return ret;
}

struct cam_share_buf_region *cbm_get_iova_region(uint32_t region_handle)
{
	struct cam_region_handle hdl = {0};
	struct cam_share_buf_region *region = NULL;

	memcpy(&hdl, &region_handle, sizeof(struct cam_region_handle));
	if (hdl.id <= XRISP_CAM_SHM_REGION_INVALID ||
		hdl.id >= XRISP_CAM_SHM_REGION_MAX) {
		return NULL;
	}

	region = &g_cam_buf_mgr.sh_buf_region[hdl.id];
	cbm_iova_region_lock(region);
	if (region->user[hdl.ctx_id].region_handle == 0) {
		XRISP_PR_ERROR("region : %d, not alloc by ctx %d",
				hdl.id, hdl.ctx_id);
		cbm_iova_region_unlock(region);
		return NULL;
	}
	cbm_iova_region_unlock(region);
	return region;
}

void cbm_buf_add_to_region(struct cam_share_buf_region *region, struct cam_buf_element *buf)
{
	if (WARN_ON(!region || !buf))
		return;
	list_add(&buf->region_head, &region->buf_elem);
}

void cbm_buf_del_form_region(struct cam_buf_element *buf)
{
	if (WARN_ON(!buf))
		return;
	list_del(&buf->region_head);
	buf->region_handle = 0;
}

void cbm_iova_region_lock(struct cam_share_buf_region *region)
{
	mutex_lock(&region->lock);
}

void cbm_iova_region_unlock(struct cam_share_buf_region *region)
{
	mutex_unlock(&region->lock);
}

struct cam_buf_element *cbm_iova_region_find_suitable_buf(struct cam_share_buf_region *region,
							  uint32_t size)
{
	struct cam_buf_element *buf = NULL, *tmp = NULL;

	if (!cbm_valid())
		return NULL;

	cbm_iova_region_lock(region);
	list_for_each_entry_safe((buf), (tmp), (&region->buf_elem), region_head) {
		cbm_buf_lock(buf);
		if (buf->status == CAM_BUF_DEFER_RELEASE && buf->size == size) {
			buf->status = CAM_BUF_ALLOC;
			XRISP_PR_DEBUG("find buf 0x%016llx", buf->buf_handle);
			cbm_buf_unlock(buf);
			cbm_iova_region_unlock(region);
			return buf;
		}
		cbm_buf_unlock(buf);
		continue;
	}
	cbm_iova_region_unlock(region);
	return NULL;
}

int cbm_buf_iovmap(struct cam_buf_iomap *iomap)
{
	int ret = 0;
	struct cam_share_buf_region *region;
	struct device *dev;
	struct iommu_domain *domain;
	uint64_t sid_sel_bits;

	if (!iomap)
		return -EINVAL;

	region = iomap->region;

	if (iomap->is_sec) {
		dev = g_cam_buf_mgr.sec_domain.dev;
		domain = g_cam_buf_mgr.sec_domain.domain;
		sid_sel_bits = g_cam_buf_mgr.sec_domain.sid_sel_bits;
	} else {
		dev = g_cam_buf_mgr.dev;
		domain = g_cam_buf_mgr.i_domain;
		sid_sel_bits = 0;
	}

	iomap->attach = dma_buf_attach(iomap->buf, dev);
	if (IS_ERR_OR_NULL(iomap->attach)) {
		ret = PTR_ERR(iomap->attach);
		XRISP_PR_ERROR("dma buf attach failed %d", ret);
		goto exit;
	}
	iomap->sgl = dma_buf_map_attachment(iomap->attach, iomap->direction);
	if (IS_ERR_OR_NULL(iomap->sgl)) {
		ret = PTR_ERR(iomap->sgl);
		XRISP_PR_ERROR("dma buf attachment map failed %d", ret);
		goto dma_detach;
	}

	iomap->iovaddr = sg_dma_address(iomap->sgl->sgl);
	if (iomap->is_sec)
		iomap->iovaddr = sid_sel_bits << SID_SEL_SHIFT | iomap->iovaddr;
	iomap->size = sg_table_len(iomap->sgl);

	if (region) {
		if (iomap->is_sec) {
			XRISP_PR_ERROR("iommu region map not support sec buf");
			ret = -EINVAL;
			goto unmap_attachment;
		}

		if (iomap->size > region->max_size - region->cur_size) {
			XRISP_PR_ERROR(
				"region %d overflow, maxsize 0x%lx, cur_size 0x%lx, map size 0x%lx",
				region->region_id, region->max_size,
				region->cur_size, iomap->size);
			ret = -ENOMEM;
			goto unmap_attachment;
		}

		iomap->iommuaddr = region->addr_base + region->cur_size;
		iomap->iommu_size = iommu_map_sgtable(domain, iomap->iommuaddr,
						      iomap->sgl, iomap->iommu_port);

		region->cur_size += iomap->iommu_size;
		if (iomap->iommu_size <= 0) {
			XRISP_PR_ERROR("iommu map fail ret = %ld", iomap->iommu_size);
			ret = -ENOMEM;
			goto unmap_attachment;
		}
		iomap->iovaddr = iomap->iommuaddr;

		ret = cbm_set_mpu_region(region);

		if (ret)
			goto iommu_unmap;
	}
	if (!iomap->is_sec) {
		ret = dma_buf_begin_cpu_access(iomap->buf, iomap->direction);
		if (ret) {
			XRISP_PR_ERROR("dma buf begin cpu access fail ret = %d", ret);
			goto iommu_unmap;
		}
	}

	return 0;
iommu_unmap:
	if (region) {
		region->cur_size -= iomap->iommu_size;
		iommu_unmap(g_cam_buf_mgr.i_domain, iomap->iommuaddr,
			    iomap->iommu_size);
	}
unmap_attachment:
	dma_buf_unmap_attachment(iomap->attach, iomap->sgl, iomap->direction);
dma_detach:
	dma_buf_detach(iomap->buf, iomap->attach);
exit:
	return ret;
}

void cbm_buf_iovunmap(struct cam_buf_iomap *iomap)
{
	struct iommu_domain *domain;

	if (WARN_ON(!iomap || !iomap->attach || !iomap->buf || !iomap->sgl))
		return;

	if (iomap->is_sec)
		domain = g_cam_buf_mgr.sec_domain.domain;
	else
		domain = g_cam_buf_mgr.i_domain;

	if (iomap->region)
		iommu_unmap(domain, iomap->iommuaddr, iomap->iommu_size);

	dma_buf_unmap_attachment(iomap->attach, iomap->sgl, iomap->direction);
	dma_buf_detach(iomap->buf, iomap->attach);
}
