// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_mem", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "xrisp_mem", __func__, __LINE__
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/io.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/vmalloc.h>
#include "xrisp_log.h"
#include "xrisp_debug.h"

#define DEVICE_NAME "xrisp_mem"

static uint64_t reg_addr;

#define XRISP_MEM_MAX_ADDR (0x1000000000UL)

static ssize_t xrisp_mem_misc_read(struct file *file, char __user *buf, size_t bs,
									loff_t *ppos)
{
	int ret;
	void __iomem *va;

	if (*ppos == 0)
		reg_addr /= bs;

	if (reg_addr >= XRISP_MEM_MAX_ADDR) {
		XRISP_PR_ERROR("Invalid address: 0x%llx", reg_addr);
		return -EFAULT;
	}

	if (bs == 4) {
		uint32_t val;

		va = ioremap(reg_addr + *ppos, bs);
		if (va == NULL) {
			XRISP_PR_ERROR("ioremap failed, addr:0x%llx, bs:%zu", reg_addr + *ppos, bs);
			return -EFAULT;
		}

		val = readl(va);
		ret = copy_to_user(buf, &val, bs);
		iounmap(va);
		if (ret != 0) {
			XRISP_PR_ERROR("Failed to copy data to user space");
			return -EFAULT;
		}
	} else {
		va = ioremap_wc(reg_addr + *ppos, bs);
		if (IS_ERR_OR_NULL(va)) {
			XRISP_PR_ERROR("ioremap_wc failed, addr:0x%llx, bs:%zu", reg_addr + *ppos, bs);
			return -EFAULT;
		}

		ret = copy_to_user(buf, va, bs);
		iounmap(va);
		if (ret != 0) {
			XRISP_PR_ERROR("Failed to copy data to user space");
			return -EFAULT;
		}
	}
	XRISP_PR_INFO("xrisp reg read: addr:0x%llx, bs:%zu, pos = %lld", reg_addr, bs, *ppos);
	*ppos += bs;
	return bs;
}


static ssize_t xrisp_mem_misc_write(struct file *file, const char __user *buf, size_t bs,
									 loff_t *ppos)
{
	int ret;
	void __iomem *va;

	if (*ppos == 0)
		reg_addr /= bs;

	if (reg_addr >= XRISP_MEM_MAX_ADDR) {
		XRISP_PR_ERROR("Invalid address: 0x%llx", reg_addr);
		return -EFAULT;
	}

	if (bs == 4) {
		uint32_t val;

		va = ioremap(reg_addr + *ppos, bs);
		if (va == NULL) {
			XRISP_PR_ERROR("ioremap failed, addr:0x%llx, bs:%zu", reg_addr + *ppos, bs);
			return -EFAULT;
		}

		ret = copy_from_user(&val, buf, bs);
		writel(val, va);
		iounmap(va);
	} else {
		va = ioremap_wc(reg_addr + *ppos, bs);
		if (IS_ERR_OR_NULL(va)) {
			XRISP_PR_ERROR("ioremap_wc failed, addr:0x%llx, bs:%zu", reg_addr + *ppos, bs);
			return -EFAULT;
		}

		ret = copy_from_user(va, buf, bs);
		iounmap(va);
	}

	XRISP_PR_INFO("xrisp reg write: addr:0x%llx, bs:%zu, pos = %lld", reg_addr + *ppos, bs, *ppos);
	*ppos += bs;
	return bs - ret;
}

static loff_t xrisp_mem_llseek(struct file *filp, loff_t off, int whence)
{
	reg_addr = off;
	XRISP_PR_INFO("xrisp reg set reg_addr:0x%llx", reg_addr);
	filp->f_pos = 0;
	return 0;
}

static const struct file_operations xrisp_mem_misc_fops = {
	.owner = THIS_MODULE,
	.read = xrisp_mem_misc_read,
	.write = xrisp_mem_misc_write,
	.llseek = xrisp_mem_llseek,
};

static struct miscdevice xrisp_mem_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = DEVICE_NAME,
	.fops = &xrisp_mem_misc_fops,
};

int xrisp_mem_misc_init(void)
{
	if (misc_register(&xrisp_mem_misc)) {
		XRISP_PR_ERROR("Failed to register misc device");
		return -ENODEV;
	}

	XRISP_PR_DEBUG("Misc device registered successfully");
	return 0;
}

void xrisp_mem_misc_exit(void)
{
	misc_deregister(&xrisp_mem_misc);
	XRISP_PR_DEBUG("Misc device deregistered");
}
