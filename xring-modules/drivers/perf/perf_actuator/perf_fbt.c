// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "xr_fbt: " fmt

#include <linux/module.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <soc/xring/perf_actuator.h>
#include "perf_fbt.h"

struct xr_fbt_unit {
	unsigned int cmd;
	XR_FBT_FUNC func;
};

struct xr_fbt_unit g_xr_fbt_table[XR_FBT_MAX_NR];

static DECLARE_RWSEM(g_fbt_table_rwsem);

int register_xr_fbt(unsigned int cmd, XR_FBT_FUNC func)
{
	unsigned int idx = _IOC_NR(cmd);

	if (idx >= XR_FBT_MAX_NR || func == NULL)
		return -EINVAL;

	down_write(&g_fbt_table_rwsem);

	if (g_xr_fbt_table[idx].func)
		pr_err("xr_fbt: register %u conflict\n", cmd);

	g_xr_fbt_table[idx].cmd = cmd;
	g_xr_fbt_table[idx].func = func;

	up_write(&g_fbt_table_rwsem);

	return 0;
}
EXPORT_SYMBOL_GPL(register_xr_fbt);

int unregister_xr_fbt(unsigned int cmd)
{
	unsigned int idx = _IOC_NR(cmd);

	if (idx >= XR_FBT_MAX_NR)
		return -EINVAL;

	down_write(&g_fbt_table_rwsem);

	if (g_xr_fbt_table[idx].func == NULL ||
		g_xr_fbt_table[idx].cmd != cmd)
		pr_err("xr_fbt: unregister %u conflict\n", cmd);

	g_xr_fbt_table[idx].cmd = 0;
	g_xr_fbt_table[idx].func = NULL;

	up_write(&g_fbt_table_rwsem);

	return 0;
}
EXPORT_SYMBOL_GPL(unregister_xr_fbt);

static long xr_fbt_ioctl(struct file *file, unsigned int cmd,
			  unsigned long arg)
{
	void __user *uarg = (void __user *)(uintptr_t)arg;
	unsigned int idx = _IOC_NR(cmd);
	int ret;

	if (uarg == NULL) {
		pr_err("xr_fbt: invalid user uarg\n");
		return -EINVAL;
	}

	if (_IOC_TYPE(cmd) != XR_FBT_MAGIC) {
		pr_err("xr_fbt: invalid magic %u\n", _IOC_TYPE(cmd));
		return -EINVAL;
	}

	if (idx >= XR_FBT_MAX_NR) {
		pr_err("xr_fbt: invalid cmd, %u > %d\n",
			   idx, XR_FBT_MAX_NR);
		return -ERANGE;
	}

	down_read(&g_fbt_table_rwsem);
	if (g_xr_fbt_table[idx].func == NULL ||
		g_xr_fbt_table[idx].cmd != cmd) {
		pr_err("xr_fbt: cmd not match or not registered!\n");
		ret = -ENOENT;
	} else {
		ret = g_xr_fbt_table[idx].func(uarg);
	}

	up_read(&g_fbt_table_rwsem);
	return ret;
}

static int xr_fbt_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int xr_fbt_release(struct inode *inode, struct file *file)
{
	return 0;
}

static const struct file_operations xr_fbt_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = xr_fbt_ioctl,
	.open = xr_fbt_open,
	.release = xr_fbt_release,
};

static struct miscdevice xr_fbt_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "xr_fbt",
	.fops = &xr_fbt_fops,
};

int __init xr_fbt_dev_init(void)
{
	int err;

	err = misc_register(&xr_fbt_device);
	if (err != 0)
		return err;

	xr_fbt_common_init();

	return 0;
}

void __exit xr_fbt_dev_exit(void)
{
	misc_deregister(&xr_fbt_device);
}
