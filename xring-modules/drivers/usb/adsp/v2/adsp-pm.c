// SPDX-License-Identifier: GPL-2.0
/*
 * adsp-pm.c - PM Override Driver of USB Audio Device.
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#include "adsp-pm.h"
#include "core.h"

#include <asm-generic/errno-base.h>
#include <linux/device.h>
#include <linux/pm_runtime.h>
#include <soc/xring/securelib/securec.h>

static inline struct xr_usb_adsp_type *dev_to_adsp_type(const struct device *dev)
{
	return container_of(dev->type, struct xr_usb_adsp_type,
			    type_override);
}

static int xr_adsp_usb_dev_prepare(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static void xr_adsp_usb_dev_complete(struct device *dev)
{
	pr_info("enter");
}

static int xr_adsp_usb_dev_suspend(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int xr_adsp_usb_dev_resume(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int xr_adsp_usb_dev_freeze(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int xr_adsp_usb_dev_thaw(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int xr_adsp_usb_dev_poweroff(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int xr_adsp_usb_dev_restore(struct device *dev)
{
	pr_info("enter");
	return 0;
}

static int check_adsp_type(struct xr_usb_adsp_type *type)
{
	if (!type) {
		pr_err("no adsp dev type\n");
		return -EINVAL;
	}

	if (!type->type_origin) {
		pr_err("no type_origin\n");
		return -EINVAL;
	}

	return 0;
}

static int xr_adsp_usb_runtime_suspend(struct device *dev)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);
	struct xring_usb_adsp *usb_adsp = NULL;
	int ret;

	pr_info("enter\n");

	ret = check_adsp_type(type);
	if (ret) {
		pr_err("check adsp type fail\n");
		return ret;
	}

	if (!type->type_origin->pm) {
		pr_err("no origin pm\n");
		return -EINVAL;
	}

	if (!type->type_origin->pm->runtime_suspend) {
		pr_info("no origin runtime suspend\n");
		return -EINVAL;
	}

	ret = type->type_origin->pm->runtime_suspend(dev);
	if (ret) {
		pr_err("adsp usb runtime suspend fail\n");
		return ret;
	}

	usb_adsp = type->usb_adsp;

	atomic_set(&usb_adsp->udev_suspend_pending, 1);
	pm_runtime_put(usb_adsp->dev);

	return 0;
}

static int xr_adsp_usb_runtime_resume(struct device *dev)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);
	struct xring_usb_adsp *usb_adsp = NULL;
	int ret;

	pr_info("enter\n");
	ret = check_adsp_type(type);
	if (ret) {
		pr_err("check adsp type fail\n");
		return ret;
	}

	usb_adsp = type->usb_adsp;
	/* Only clear pending and balance PM if we are the first to transition 1→0 */
	if (atomic_cmpxchg(&usb_adsp->udev_suspend_pending, 1, 0) == 1)
		pm_runtime_get(usb_adsp->dev);

	if (!type->type_origin->pm) {
		pr_err("no origin pm\n");
		return -EINVAL;
	}

	if (!type->type_origin->pm->runtime_resume) {
		pr_info("no origin runtime resume\n");
		return -EINVAL;
	}

	ret = type->type_origin->pm->runtime_resume(dev);
	if (ret) {
		pr_err("adsp usb runtime resume fail\n");
		return ret;
	}

	return 0;
}

static int xr_adsp_usb_runtime_idle(struct device *dev)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);
	int ret;

	pr_info("enter\n");
	ret = check_adsp_type(type);
	if (ret) {
		pr_err("check adsp type fail\n");
		return ret;
	}

	if (!type->type_origin->pm) {
		pr_err("no origin pm\n");
		return -EINVAL;
	}

	if (!type->type_origin->pm->runtime_idle) {
		pr_info("no origin runtime idle\n");
		return -EINVAL;
	}

	return type->type_origin->pm->runtime_idle(dev);
}

static const struct dev_pm_ops xr_usb_adsp_udev_pm_ops = {
	.prepare =	xr_adsp_usb_dev_prepare,
	.complete =	xr_adsp_usb_dev_complete,
	.suspend =	xr_adsp_usb_dev_suspend,
	.resume =	xr_adsp_usb_dev_resume,
	.freeze =	xr_adsp_usb_dev_freeze,
	.thaw =		xr_adsp_usb_dev_thaw,
	.poweroff =	xr_adsp_usb_dev_poweroff,
	.restore =	xr_adsp_usb_dev_restore,
	.runtime_suspend =	xr_adsp_usb_runtime_suspend,
	.runtime_resume =	xr_adsp_usb_runtime_resume,
	.runtime_idle =		xr_adsp_usb_runtime_idle,
};

static void xr_usb_adsp_release_dev(struct device *dev)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);

	if (check_adsp_type(type)) {
		pr_err("check adsp type fail or no origin release\n");
		return;
	}

	if (type->type_origin->release)
		type->type_origin->release(dev);
}

static int xr_usb_adsp_dev_uevent(const struct device *dev,
				  struct kobj_uevent_env *env)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);
	int ret;

	ret = check_adsp_type(type);
	if (ret) {
		pr_err("check adsp type fail\n");
		return ret;
	}

	if (!type->type_origin->uevent) {
		pr_err("no origin uevent\n");
		return -EINVAL;
	}

	return type->type_origin->uevent(dev, env);
}

static char *xr_usb_adsp_devnode(const struct device *dev,
			 umode_t *mode, kuid_t *uid, kgid_t *gid)
{
	struct xr_usb_adsp_type *type = dev_to_adsp_type(dev);
	int ret;

	ret = check_adsp_type(type);
	if (ret) {
		pr_err("check adsp type fail\n");
		return NULL;
	}

	if (!type->type_origin->devnode) {
		pr_err("no origin devnode\n");
		return NULL;
	}

	return type->type_origin->devnode(dev, mode, uid, gid);
}

static const struct device_type xr_usb_adsp_udev_type = {
	.name =		"usb_device",
	.release =	xr_usb_adsp_release_dev,
	.uevent =	xr_usb_adsp_dev_uevent,
	.devnode =	xr_usb_adsp_devnode,
#ifdef CONFIG_PM
	.pm =		&xr_usb_adsp_udev_pm_ops,
#endif
};

void xr_usb_adsp_type_add(struct xr_usb_adsp_type *type, struct device *dev)
{
	if (!dev || !type)
		return;

	if (!dev->type) {
		pr_err("no adsp dev type\n");
		return;
	}

	if (strcmp(dev->type->name, "usb_device")) {
		pr_err("dev not usb\n");
		return;
	}

	if (!type->type_origin)
		type->type_origin = dev->type;

	pr_info("Override usb_device type driver\n");
	dev->type = &type->type_override;
}

void xr_usb_adsp_type_remove(struct xr_usb_adsp_type *type, struct device *dev)
{
	if (!dev || !type)
		return;

	if (dev->type == &type->type_override) {
		pr_info("Restore usb_device type driver\n");
		dev->type = type->type_origin;
		type->type_origin = NULL;
	}
}

int xr_usb_adsp_type_create(struct device *dev,
			    struct xring_usb_adsp *usb_adsp)
{
	struct xr_usb_adsp_type *type = NULL;

	if (!usb_adsp) {
		pr_err("no usb_adsp\n");
		return -ENODEV;
	}

	type = &usb_adsp->adsp_pm_type;
	type->usb_adsp = usb_adsp;
	if (memcpy_s(&type->type_override,
		     sizeof(type->type_override), &xr_usb_adsp_udev_type,
		     sizeof(xr_usb_adsp_udev_type)) != EOK) {
		pr_err("failed to copy xr_usb_adsp_type\n");
		return -EFAULT;
	}

	return 0;
}

void xr_usb_adsp_type_destroy(struct device *dev,
			      struct xring_usb_adsp *usb_adsp)
{
	struct xr_usb_adsp_type *type = NULL;

	if (!usb_adsp) {
		pr_err("no usb_adsp\n");
		return;
	}

	type = &usb_adsp->adsp_pm_type;
	type->usb_adsp = NULL;
}
