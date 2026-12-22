// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/signal.h>
#include <linux/sched.h>
#include <linux/ioport.h>
#include <linux/string.h>
#include <linux/cdev.h>
#include <linux/version.h>

#include "xring_xplayer_drv.h"
#include "xring_xplayer_source.h"
#include "xring_xplayer_sink.h"
#include "xring_xplayer_utils.h"

#define XPLAYER_DEV_NAME "xplayer"

static struct platform_device *g_xplayer_device;

static int xplayer_init(struct file *filp, unsigned long arg)
{
	struct xplayer_base *xbase = NULL;
	struct xplayer_data *priv;
	atomic_t *opened;
	bool is_source;
	bool is_sink;
	int ret;

	is_source = (arg & XPLAYER_FLAG_SOURCE) ? true : false;
	is_sink = (arg & XPLAYER_FLAG_SINK) ? true : false;
	if (!is_source && !is_sink) {
		XPLAYER_ERR("must be source or sink");
		return -EINVAL;
	} else if (is_source && is_sink) {
		XPLAYER_WARN("source and sink can't be opened at the same time");
		return -EINVAL;
	}

	priv = platform_get_drvdata(g_xplayer_device);
	opened = is_source ? &priv->source_opened : &priv->sink_opened;
	if (atomic_cmpxchg(opened, 0, 1)) {
		XPLAYER_ERR("xplayer %s is already opened\n", is_source ? "source" : "sink");
		return -EBUSY;
	}

	if (arg & XPLAYER_FLAG_SOURCE)
		ret = xplayer_source_init(&xbase, arg);
	else if (arg & XPLAYER_FLAG_SINK)
		ret = xplayer_sink_init(&xbase, arg);
	else
		ret = -EINVAL;

	spin_lock(&filp->f_lock);
	filp->private_data = xbase;
	spin_unlock(&filp->f_lock);

	if (ret == 0) {
		xbase->is_source = is_source;
		atomic_set(&xbase->stopped, 0);
		atomic_set(&xbase->wr_count, 0);
	} else {
		atomic_set(opened, 0);
	}

	return ret;
}

static int xplayer_deinit(struct file *filp)
{
	struct xplayer_base *xbase;
	struct xplayer_data *priv;
	atomic_t *opened;
	int ret;

	spin_lock(&filp->f_lock);
	xbase = filp->private_data;
	if (!xbase) {
		XPLAYER_DBG("not initialized");
		spin_unlock(&filp->f_lock);
		return -EINVAL;
	}

	filp->private_data = NULL;
	spin_unlock(&filp->f_lock);

	atomic_set(&xbase->stopped, 1);
	if (xbase->info_work) {
		wake_up_interruptible(&xbase->info_work->wq);

		while (atomic_read(&xbase->wr_count) > 0)
			cpu_relax();

		if (xbase->is_source)
			xplayer_source_put_dma_buf(&xbase->info_work->data);

		kfifo_free(&xbase->info_work->data);
		kfree(xbase->info_work);
		xbase->info_work = NULL;
	}

	priv = platform_get_drvdata(g_xplayer_device);
	opened = xbase->is_source ? &priv->source_opened : &priv->sink_opened;
	ret = xbase->is_source ? xplayer_source_deinit(xbase) : xplayer_sink_deinit(xbase);
	if (ret == 0)
		atomic_set(opened, 0);

	return ret;
}

static long xring_xplayer_ioctl(struct file *filp, uint32_t cmd, unsigned long arg)
{
	int ret = -EINVAL;

	XPLAYER_DBG("enter");
	xplayer_check_and_return(!filp, -1, "filp is null");

	switch (cmd) {
	case XPLAYER_SLICE_INIT:
		ret = xplayer_init(filp, arg);
		break;
	case XPLAYER_SLICE_DEINIT:
		ret = xplayer_deinit(filp);
		break;
	case XPLAYER_SLICE_PRESENT_INDEX:
		dpu_wfd_sink_set_present_index(arg);
		ret = 0;
		break;
	default:
		XPLAYER_WARN("unknown cmd, check it! cmd is %u", cmd);
		break;
	}
	XPLAYER_DBG("exit");

	return ret;
}

static int xring_xplayer_open(struct inode *inode, struct file *filp)
{
	struct xplayer_data *priv;

	XPLAYER_DBG("enter");
	xplayer_check_and_return(!filp, -1, "filp is null");
	xplayer_check_and_return(!inode, -1, "inode is null");

	priv = platform_get_drvdata(xplayer_get_device());
	if (atomic_read(&priv->source_opened) && atomic_read(&priv->sink_opened)) {
		XPLAYER_WARN("source and sink are already opened");
		return -EBUSY;
	}

	filp->private_data = NULL;

	XPLAYER_DBG("exit");

	return 0;
}

static int xring_xplayer_release(struct inode *inode, struct file *filp)
{
	XPLAYER_DBG("enter");
	xplayer_check_and_return(!filp, -1, "filp is null");
	xplayer_check_and_return(!inode, -1, "inode is null");

	xplayer_deinit(filp);

	XPLAYER_DBG("exit");

	return 0;
}

static ssize_t xring_xplayer_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	struct xplayer_base *xbase = filp->private_data;
	int ret;

	xplayer_check_and_return(!filp, -EINVAL, "filp is null");
	xplayer_check_and_return(!xbase, -EINVAL, "xbase is null");
	xplayer_check_and_return(!xbase->info_work, -EINVAL, "info_work is null");
	xplayer_check_and_return(!len, -EINVAL, "len is 0");

	atomic_inc(&xbase->wr_count);

	if (atomic_read(&xbase->stopped)) {
		XPLAYER_WARN("stopped");
		ret = -ENOMEM;
		goto out;
	}

	if (kfifo_is_empty(&xbase->info_work->data)) {
		if (filp->f_flags & O_NONBLOCK) {
			ret = -EAGAIN;
			goto out;
		}

		if (wait_event_interruptible(xbase->info_work->wq,
				!kfifo_is_empty(&xbase->info_work->data) ||
				atomic_read(&xbase->stopped)) ||
				atomic_read(&xbase->stopped)) {
			ret = -ENOMEM;
			goto out;
		}
	}

	if (xbase->is_source)
		ret = xplayer_source_read(filp, buf, len);
	else
		ret = xplayer_sink_read(filp, buf, len);

out:
	atomic_dec(&xbase->wr_count);
	return ret;
}

static const struct file_operations xplayer_fops = {
	.owner = THIS_MODULE,
	.open = xring_xplayer_open,
	.read = xring_xplayer_read,
	.release = xring_xplayer_release,
	.compat_ioctl = xring_xplayer_ioctl,
	.unlocked_ioctl = xring_xplayer_ioctl,
};

static int xring_xplayer_chrdev_register(struct xplayer_data *priv)
{
	int ret;

	XPLAYER_DBG("enter");

	priv->chr_major = register_chrdev(0, XPLAYER_DEV_NAME, &xplayer_fops);
	if (priv->chr_major < 0) {
		XPLAYER_ERR("register chrdev fail");
		return -ENXIO;
	}

	priv->chr_class = class_create(XPLAYER_DEV_NAME);
	if (IS_ERR_OR_NULL(priv->chr_class)) {
		XPLAYER_ERR("class create fail");
		ret = PTR_ERR(priv->chr_class);
		unregister_chrdev(priv->chr_major, XPLAYER_DEV_NAME);
		return ret;
	}

	priv->chr_dev = device_create(priv->chr_class,
			0, MKDEV(priv->chr_major, 0), priv, XPLAYER_DEV_NAME);
	if (IS_ERR_OR_NULL(priv->chr_dev)) {
		XPLAYER_ERR("dev create fail");
		ret = PTR_ERR(priv->chr_dev);
		class_destroy(priv->chr_class);
		unregister_chrdev(priv->chr_major, XPLAYER_DEV_NAME);
		return ret;
	}

	XPLAYER_DBG("exit");

	return 0;
}

static int xring_xplayer_chrdev_unregister(struct xplayer_data *priv)
{
	XPLAYER_DBG("enter");

	if (priv->chr_major > 0) {
		device_destroy(priv->chr_class, MKDEV(priv->chr_major, 0));
		class_destroy(priv->chr_class);
		unregister_chrdev(priv->chr_major, XPLAYER_DEV_NAME);
	}
	XPLAYER_DBG("exit");

	return 0;
}

static int xring_xplayer_probe(struct platform_device *pdev)
{
	struct xplayer_data *priv = NULL;
	int ret = 0;

	XPLAYER_DBG("enter");

	xplayer_check_and_return(!pdev, -ENODEV, "pdev is null");

	priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
	xplayer_check_and_return(!priv, -EINVAL, "priv is null");

	/* create character device for xplayer */
	ret = xring_xplayer_chrdev_register(priv);
	xplayer_check_and_return(ret, -EINVAL, "chrdev register fail");

	ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret)
		XPLAYER_ERR("dma_set_mask_and_coherent fail\n");

	priv->pdev = pdev;
	platform_set_drvdata(pdev, priv);

	XPLAYER_DBG("exit");

	return 0;
}

static void xring_xplayer_remove(struct platform_device *pdev)
{
	struct xplayer_data *priv = NULL;

	XPLAYER_DBG("enter");

	xplayer_check(!pdev, "pdev is null");

	priv = (struct xplayer_data *)platform_get_drvdata(pdev);
	xplayer_check(!priv, "priv is null");

	xring_xplayer_chrdev_unregister(priv);

	XPLAYER_DBG("exit");
}

static struct platform_driver xring_xplayer_driver = {
	.probe = xring_xplayer_probe,
	.remove = xring_xplayer_remove,
	.driver = {
		.name = "xplayer",
		.owner = THIS_MODULE,
	}
};

int xplayer_drv_register(void)
{
	int ret;

	XPLAYER_DBG("enter");

	g_xplayer_device = platform_device_alloc("xplayer", -1);
	xplayer_check_and_return(!g_xplayer_device, -ENODEV, "xplayer device alloc fail");

	ret = platform_device_add(g_xplayer_device);
	if (ret != 0) {
		XPLAYER_ERR("Failed to add xplayer device\n");
		platform_device_put(g_xplayer_device);
		g_xplayer_device = NULL;
		return -1;
	}

	ret = platform_driver_register(&xring_xplayer_driver);
	xplayer_check_and_return(ret, -EINVAL, "xplayer register fail");
	XPLAYER_DBG("exit");

	return ret;
}

void xplayer_drv_unregister(void)
{
	XPLAYER_DBG("enter");
	platform_device_unregister(g_xplayer_device);
	platform_driver_unregister(&xring_xplayer_driver);
	XPLAYER_DBG("exit");
}

struct platform_device *xplayer_get_device(void)
{
	return g_xplayer_device;
}
