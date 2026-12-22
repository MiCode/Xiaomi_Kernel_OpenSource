// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "cbm_sysfs", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "cbm_sysfs", __func__, __LINE__

#include <linux/mm.h>
#include <linux/list.h>
#include <linux/sysfs.h>
#include <linux/kobject.h>
#include "xrisp_cbm.h"
#include "xrisp_sysfs.h"
#include "xrisp_log.h"


static ssize_t xrisp_cbm_iova_region_show(struct kobject *kobj,
					  struct kobj_attribute *attr,
					  char *buf)
{
	ssize_t len = 0;
	struct cam_share_buf_region *region;
	struct cam_buf_element *cbm_buf = NULL, *tmp = NULL;
	int buf_num = 0;
	int total_size = 0;

	region = container_of(attr, struct cam_share_buf_region, attr);

	len += sysfs_emit_at(buf, len, "buf handle\tinode\tsize(KB)\n");
	cbm_iova_region_lock(region);
	list_for_each_entry_safe(cbm_buf, tmp, &region->buf_elem, region_head) {
		len += sysfs_emit_at(buf, len, "0x%llx\t%lu\t%zu\n",
		 cbm_buf->buf_handle,
		 cbm_buf->i_ino,
		 PAGE_ALIGN(cbm_buf->size) / 4096);

		buf_num++;
		total_size += PAGE_ALIGN(cbm_buf->size);
	}
	len += sysfs_emit_at(buf, len, "TOTAL RSS: %d", PAGE_ALIGN(total_size) / 4096);
	cbm_iova_region_unlock(region);

	return len;
}

int cbm_iova_region_sysfs_install(struct cam_share_buf_region *region)
{
	int ret = 0;
	char *name;

	if (!region)
		return -EINVAL;

	name = kasprintf(GFP_KERNEL, "region%d", region->region_id);
	if (!name) {
		XRISP_PR_ERROR("kasprintf fail");
		return -ENOMEM;
	}

	region->attr.attr.name = name;
	region->attr.attr.mode = 0444;
	region->attr.show = xrisp_cbm_iova_region_show;
	region->attr.store = NULL;

	ret = sysfs_create_file(g_cam_buf_mgr.kobj, &region->attr.attr);
	if (ret) {
		kfree(region->attr.attr.name);
		XRISP_PR_ERROR("create sysfs fail %d", ret);
		return ret;
	}

	return ret;
}

void cbm_iova_region_sysfs_uninstall(struct cam_share_buf_region *region)
{
	if (!region) {
		XRISP_PR_ERROR("uninstall fail region is NULL");
		return;
	}
	sysfs_remove_file(g_cam_buf_mgr.kobj, &region->attr.attr);
	kfree(region->attr.attr.name);
}


int cbm_sysfs_init(void)
{
	int ret = 0;
	struct kobject *kobj;

	kobj = xrisp_get_isp_kobj();
	if (!kobj) {
		XRISP_PR_ERROR("get xrisp kobj fail");
		return -ENODEV;
	}

	g_cam_buf_mgr.kobj = kobject_create_and_add("xrisp_cbm", kobj);
	if (!g_cam_buf_mgr.kobj) {
		XRISP_PR_ERROR("create xrisp_cbm kobj fail");
		xrisp_put_isp_kobj();
		return -ENODEV;
	}

	return ret;
}


void cbm_sysfs_exit(void)
{
	if (g_cam_buf_mgr.kobj)
		kobject_put(g_cam_buf_mgr.kobj);
	xrisp_put_isp_kobj();
}
