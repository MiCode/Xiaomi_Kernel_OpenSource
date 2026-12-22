// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "cdm", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "cdm", __func__, __LINE__

#include <linux/of.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include <linux/miscdevice.h>
#include <linux/platform_device.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_top.h"
#include "xrisp_log.h"
#include "xrisp_cdm.h"
#include "xrisp_cdm_api.h"
#include "xrisp_cbm_api.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_rproc_api.h"
#include "xrisp_cam_module_api.h"
#include "xrisp_sysfs.h"
#include "xrisp_sensor_dev.h"

/* xrisp_cdm_to_data: use container_of directly to avoid macro raw/expanded form issue */

static int xrisp_cdm_open(struct inode *inode, struct file *file)
{
	int ret = 0;
	struct xrisp_cdm_ctx *ctx;
	struct xrisp_cdm_data *priv = NULL;
	struct xrisp_rproc_ctx_data *rproc_data;

	if (inode == NULL || file == NULL || file->private_data == NULL) {
		XRISP_PR_ERROR("inode or file is NULL");
		return -EINVAL;
	}

	priv = container_of(file->private_data, struct xrisp_cdm_data, mdev);

	ctx = kzalloc(sizeof(struct xrisp_cdm_ctx), GFP_KERNEL);
	if (ctx == NULL)
		return -ENOMEM;

	ctx->driver_data = priv;
	spin_lock(&priv->lock);
	ctx->id = idr_alloc(&priv->ctx_idr, ctx, MIN_CTX_ID, MAX_CTX_ID, GFP_NOWAIT);
	spin_unlock(&priv->lock);
	if (ctx->id < 0) {
		XRISP_PR_ERROR("idr alloc fail");
		ret = -EINVAL;
		goto free_ctx;
	}
	atomic_inc(&priv->open_count);

	/* rproc priv ctx data*/
	rproc_data = &ctx->rproc_data;
	atomic_set(&rproc_data->power_count, 0);
	rproc_data->ctx_id = ctx->id;

	/* Init sensor module context date*/
	xrisp_cam_module_ctx_init(ctx->id, &ctx->sensor_module_data);
	xrisp_sys_set_user_task(ctx->id);

	file->private_data = ctx;

	XRISP_PR_INFO("opened by %s pid %d ctx id %d open count %d", current->comm, current->pid,
		      ctx->id, atomic_read(&priv->open_count));

	return 0;
free_ctx:
	kfree(ctx);
	return ret;
}

static int xrisp_cdm_release(struct inode *inode, struct file *file)
{
	int ret = 0;
	struct xrisp_cdm_ctx *ctx = file->private_data;
	struct xrisp_cdm_data *priv = ctx->driver_data;

	XRISP_PR_INFO("closed by %s pid %d ctx id %d open count %d", current->comm, current->pid,
		      ctx->id, atomic_read(&priv->open_count));

	WARN(atomic_read(&priv->open_count) == 0, "open count is zero");

	xrisp_sys_clear_user_task(ctx->id);

	if (atomic_read(&ctx->rproc_data.power_count) > 0 && shutdown_on_release) {
		ret = xrisp_isp_power_down();
		XRISP_PR_INFO("ctx %d power_count %d", ctx->id,
			      atomic_read(&ctx->rproc_data.power_count));
		if (ret)
			XRISP_PR_ERROR("CAMERA_IOC_CMD_ISP_POWER_DOWN failed");
		else
			XRISP_PR_INFO("CAMERA_IOC_CMD_ISP_POWER_DOWN success");
	}

	xrisp_notify_shub_ois_power_down();

	xrisp_cam_module_ctx_deinit(ctx->id, &ctx->sensor_module_data);
	xrisp_ipcm_user_shm_unregister(ctx->id);
	cbm_buf_release_ctx(ctx->id);

	atomic_dec(&priv->open_count);
	spin_lock(&priv->lock);
	idr_remove(&priv->ctx_idr, ctx->id);
	spin_unlock(&priv->lock);
	kfree(ctx);

	return 0;
}

static ssize_t xrisp_cdm_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int ret = 0;
	struct xrisp_cdm_ctx *ctx = file->private_data;
	struct miscdevice *mdev = &ctx->driver_data->mdev;
	size_t size = strlen(mdev->name);

	XRISP_PR_INFO("mdev name %s size %ld count %ld", mdev->name, size, count);

	if (*ppos >= size) {
		ret = 0;
		goto out;
	}

	if (count > size - *ppos)
		count = size - *ppos;

	ret = copy_to_user(buf, mdev->name + *ppos, count);
	if (ret) {
		XRISP_PR_ERROR("fail copy to user ret = %d", ret);
		ret = -EFAULT;
		goto out;
	}
	*ppos += count;
	ret = count;
out:
	return ret;
}

static __poll_t xrisp_cdm_poll(struct file *file, struct poll_table_struct *wait)
{
	struct xrisp_cdm_ctx *ctx = file->private_data;
	__poll_t mask = 0;

	mask = xrisp_ipcm_poll_msg(file, wait, ctx->id);

	return mask;
}

static long xrisp_cdm_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	struct xrisp_cdm_ctx *ctx = file->private_data;
	struct xrisp_cdm_data *priv = ctx->driver_data;
	struct xrisp_control_arg cmd_arg;

	if (!priv)
		return -ENODEV;

	if (copy_from_user(&cmd_arg, (struct xrisp_control_arg *)arg,
			   sizeof(struct xrisp_control_arg))) {
		return -EFAULT;
	}

	switch (cmd) {
	case XRING_IOC_CBM_BUF:
		ret = xrisp_cbm_ioctl(&cmd_arg, ctx->id);
		if (ret)
			XRISP_PR_INFO("xrisp_cbm_ioctl fail ret = %d", ret);
		break;

	case XRING_IOCTL_REMOTE_PROC:
		ret = xrisp_rproc_ioctl(&cmd_arg, &ctx->rproc_data);
		if (ret)
			XRISP_PR_ERROR("xrisp_rproc_ioctl fail ret = %d", ret);
		break;

	case XRING_IOC_CAM_MODULE:
		ret = xrisp_cam_module_ioctl(&cmd_arg, &ctx->sensor_module_data);
		if (ret)
			XRISP_PR_ERROR("xrisp_cam_module_ioctl fail ret = %d", ret);
		break;

	case XRING_IOCTL_CAM_IPCM:
		ret = xrisp_ipcm_ioctl(&cmd_arg, ctx->id);
		if (ret)
			XRISP_PR_ERROR("ipcm ioctl fail ret = %d\n", ret);
		break;

	case XRING_IOCTL_COMMON_SET:
		ret = xrisp_common_set_ioctl(&cmd_arg, ctx->id);
		break;

	default:
		XRISP_PR_ERROR("invalid input cmd");
		ret = -ENOIOCTLCMD;
		break;
	}

	return ret;
}

static const struct file_operations xrisp_cdm_fops = {
	.owner = THIS_MODULE,
	.open = xrisp_cdm_open,
	.release = xrisp_cdm_release,
	.read = xrisp_cdm_read,
	.poll = xrisp_cdm_poll,
	.llseek = noop_llseek,
	.unlocked_ioctl = xrisp_cdm_ioctl,
};

static int xrisp_cdm_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct xrisp_cdm_data *priv;

	XRISP_PR_INFO("cdm probe start");

	priv = devm_kzalloc(&pdev->dev, sizeof(struct xrisp_cdm_data), GFP_KERNEL);
	if (priv == NULL) {
		XRISP_PR_ERROR("%s Out of memory", __func__);
		return -ENOMEM;
	}

	priv->mdev.name = "xrisp-cdm";
	priv->mdev.minor = MISC_DYNAMIC_MINOR;
	priv->mdev.parent = &pdev->dev;
	priv->mdev.fops = &xrisp_cdm_fops;

	ret = misc_register(&priv->mdev);
	if (ret) {
		XRISP_PR_ERROR("failed to register misc device");
		return ret;
	}

	atomic_set(&priv->open_count, 0);
	idr_init(&priv->ctx_idr);
	spin_lock_init(&priv->lock);

	platform_set_drvdata(pdev, priv);

	XRISP_PR_DEBUG("cdm probe finish");
	return 0;
}

static void xrisp_cdm_remove(struct platform_device *pdev)
{
	struct xrisp_cdm_data *priv = platform_get_drvdata(pdev);

	misc_deregister(&priv->mdev);
	XRISP_PR_DEBUG("xrisp cdm remove finish");
}

static const struct of_device_id xrisp_cdm_of_match[] = {
	{
		.compatible = "xring,cam-device-manager",
	},
	{},
};

static struct platform_driver xrisp_cdm_driver = {
	.probe	= xrisp_cdm_probe,
	.remove	= xrisp_cdm_remove,
	.driver	= {
		.name		= "cam-device-manager",
		.of_match_table	= xrisp_cdm_of_match,
	},
};

int xrisp_cdm_init(void)
{
	return platform_driver_register(&xrisp_cdm_driver);
}

void xrisp_cdm_exit(void)
{
	platform_driver_unregister(&xrisp_cdm_driver);
}

MODULE_AUTHOR("Zhangjiawei <zhangjiawei1@xiaomi.com>");
MODULE_AUTHOR("zhenbin <zhenbin@xiaomi.com>");
MODULE_AUTHOR("lizexin <lizexin@xiaomi.com>");
MODULE_LICENSE("GPL v2");
