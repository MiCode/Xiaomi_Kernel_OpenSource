// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/module.h>
#include <linux/kref.h>
#include <linux/mutex.h>

#include "dpu_log.h"
#include "dksm_chrdev.h"

#ifndef DPU_DEV_CLASS_NAME
#define DPU_DEV_CLASS_NAME "graphics"
#endif

struct dpu_chr_class_ctx {
	struct class *chr_class;
	struct kref refcount;
};
static DEFINE_MUTEX(g_dpu_chr_class_mutex);
static struct dpu_chr_class_ctx *g_dpu_chr_class;

static void dpu_chr_class_ctx_release(struct kref *refcount)
{
	struct dpu_chr_class_ctx *ctx =
		container_of(refcount, struct dpu_chr_class_ctx, refcount);

	if (ctx->chr_class) {
		class_destroy(ctx->chr_class);
		ctx->chr_class = NULL;
	}
	kfree(ctx);
}

static struct dpu_chr_class_ctx *dpu_get_chr_class_ctx(void)
{
	struct dpu_chr_class_ctx *ctx;

	mutex_lock(&g_dpu_chr_class_mutex);
	ctx = g_dpu_chr_class;
	if (ctx) {
		kref_get(&ctx->refcount);
		mutex_unlock(&g_dpu_chr_class_mutex);
		return ctx;
	}

	ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
	if (!ctx) {
		DPU_ERROR("alloc ctx failed\n");
		return ERR_PTR(-ENOMEM);
	}

	ctx->chr_class = class_create(DPU_DEV_CLASS_NAME);
	if (IS_ERR(ctx->chr_class)) {
		DPU_ERROR("class_create fail! name=%s\n", DPU_DEV_CLASS_NAME);
		kfree(ctx);
		return ERR_PTR(-ENOENT);
	}
	kref_init(&ctx->refcount);

	g_dpu_chr_class = ctx;
	DPU_INFO("create class success, name=%s\n", DPU_DEV_CLASS_NAME);
	mutex_unlock(&g_dpu_chr_class_mutex);

	return ctx;
}

int dksm_create_chrdev(struct dksm_chrdev *chrdev)
{
	struct dpu_chr_class_ctx *ctx;
	int cur_ref;
	int ret;

	if (!chrdev)
		return -EINVAL;

	ctx = dpu_get_chr_class_ctx();
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	if (alloc_chrdev_region(&chrdev->devno, 0, 1, chrdev->name)) {
		DPU_ERROR("alloc_chrdev_region fail, name=%s", chrdev->name);
		kref_put(&ctx->refcount, dpu_chr_class_ctx_release);
		return -EINVAL;
	}

	cdev_init(&chrdev->cdev, chrdev->fops);
	chrdev->cdev.owner = THIS_MODULE;
	if (cdev_add(&chrdev->cdev, chrdev->devno, 1)) {
		DPU_ERROR("cdev_add fail!, name=%s", chrdev->name);
		ret = -ENOENT;
		goto err_cdev_add;
	}

	chrdev->chr_dev = device_create(ctx->chr_class, NULL,
			chrdev->devno, chrdev->drv_data, "%s", chrdev->name);
	if (IS_ERR(chrdev->chr_dev)) {
		DPU_ERROR("device_create fail! name=%s", chrdev->name);
		ret = PTR_ERR(chrdev->chr_dev);
		goto err_create_device;
	}
	dev_set_drvdata(chrdev->chr_dev, chrdev->drv_data);

	cur_ref = refcount_read(&ctx->refcount.refcount);
	DPU_INFO("create: refcount=%d, major=%d, minor=%d, name=/dev/" DPU_DEV_CLASS_NAME "/%s",
		cur_ref, MAJOR(chrdev->devno), MINOR(chrdev->devno), chrdev->name);

	return 0;

err_create_device:
	cdev_del(&chrdev->cdev);
err_cdev_add:
	unregister_chrdev_region(chrdev->devno, 1);
	kref_put(&ctx->refcount, dpu_chr_class_ctx_release);
	return ret;
}

void dksm_destroy_chrdev(struct dksm_chrdev *chrdev)
{
	struct dpu_chr_class_ctx *ctx = g_dpu_chr_class;
	int cur_ref;

	if (IS_ERR_OR_NULL(ctx) || !chrdev)
		return;

	cur_ref = refcount_read(&ctx->refcount.refcount);
	DPU_INFO("destroy: refcount=%d, major=%d, minor=%d, name=/dev/" DPU_DEV_CLASS_NAME "/%s",
		cur_ref, MAJOR(chrdev->devno), MINOR(chrdev->devno), chrdev->name);

	device_destroy(ctx->chr_class, chrdev->devno);
	cdev_del(&chrdev->cdev);
	unregister_chrdev_region(chrdev->devno, 1);
	kref_put(&ctx->refcount, dpu_chr_class_ctx_release);
}
