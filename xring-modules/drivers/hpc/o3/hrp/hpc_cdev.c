// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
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
#include <linux/miscdevice.h>
#include <linux/compat.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/timer.h>
#if defined(CONFIG_XR_VERSION_SLT) || defined(CONFIG_FACTORY_BUILD)
#include <soc/xring/xr_tsens.h>
#endif
#include <soc/xring/xr-pmic-spmi.h>
#include <asm/io.h>

#include "soc_addr_base.h"
#include "lpis_actrl.h"
#include "hpc_internal.h"
#include "tsens/tsens_id.h"

struct hpc_cdev {
	struct platform_device *pdev;
	struct hpc_device *hdev;
	struct miscdevice miscdev;
};

struct  hpc_cdev_priv {
	struct hpc_cdev *hcdev;
	bool boot_done;
};

static int g_hcdev_drv_register_flag;

#ifdef CONFIG_XRING_HPC_PROC_TRACKING

struct proc_info {
	pid_t tgid;
	pid_t pid;
	atomic_t count;
	struct list_head list;
};

static struct {
	struct timer_list timer;
	atomic_t open_count;
	struct list_head proc_list;
	spinlock_t list_lock;
} dev_ctx = {
	.open_count = ATOMIC_INIT(0),
	.proc_list = LIST_HEAD_INIT(dev_ctx.proc_list),
	.list_lock = __SPIN_LOCK_UNLOCKED(dev_ctx.list_lock),
};

static DEFINE_MUTEX(timer_mutex);

static void timer_callback(struct timer_list *t)
{
	struct proc_info *entry;

	spin_lock(&dev_ctx.list_lock);
	list_for_each_entry(entry, &dev_ctx.proc_list, list) {
	}

	if (atomic_read(&dev_ctx.open_count) > 0)
		mod_timer(&dev_ctx.timer, jiffies + msecs_to_jiffies(600000));

	spin_unlock(&dev_ctx.list_lock);
}

static int proc_info_add(void)
{
	struct proc_info *info, *entry;
	bool exists = false;

	info = kmalloc(sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->tgid = current->tgid;
	info->pid = current->pid;
	atomic_set(&info->count, 1);

	mutex_lock(&timer_mutex);
	spin_lock_bh(&dev_ctx.list_lock);
	list_for_each_entry(entry, &dev_ctx.proc_list, list) {
		if (entry->tgid == info->tgid) {
			exists = true;
			break;
		}
	}

	if (!exists) {
		list_add(&info->list, &dev_ctx.proc_list);
	} else {
		kfree(info);
		info = NULL;
		atomic_inc(&entry->count);
	}

	if (atomic_inc_return(&dev_ctx.open_count) == 1) {
		timer_setup(&dev_ctx.timer, timer_callback, 0);
		mod_timer(&dev_ctx.timer, jiffies + msecs_to_jiffies(600000));
	}

	spin_unlock_bh(&dev_ctx.list_lock);
	mutex_unlock(&timer_mutex);

	return 0;
}

static void proc_info_remove(void)
{
	bool stop_timer = false;

	mutex_lock(&timer_mutex);
	spin_lock_bh(&dev_ctx.list_lock);
	if (atomic_dec_return(&dev_ctx.open_count) == 0) {
		struct proc_info *entry, *tmp;

		list_for_each_entry_safe(entry, tmp, &dev_ctx.proc_list, list) {
			list_del(&entry->list);
			kfree(entry);
		}
		stop_timer = true;
	} else {
		struct proc_info *entry;

		list_for_each_entry(entry, &dev_ctx.proc_list, list) {
			if (entry->tgid == current->tgid) {
				if (atomic_dec_return(&entry->count) == 0) {
					list_del(&entry->list);
					kfree(entry);
				}
				break;
			}
		}
	}
	spin_unlock_bh(&dev_ctx.list_lock);

	if (stop_timer)
		timer_delete_sync(&dev_ctx.timer);
	mutex_unlock(&timer_mutex);

}
#endif

static int hcdev_open(struct inode *inode, struct file *filp)
{
	struct hpc_cdev_priv *priv;
	struct hpc_cdev *hcdev = container_of(filp->private_data, struct hpc_cdev, miscdev);
	int ret = 0;

	priv = kzalloc(sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;

	priv->hcdev = hcdev;
	priv->boot_done = false;

#ifdef CONFIG_XRING_HPC_PROC_TRACKING
	ret = proc_info_add();
	if (ret != 0) {
		kfree(priv);
		return ret;
	}
#endif

	filp->private_data = priv;

	return ret;
}

#if defined CONFIG_XR_VERSION_SLT || defined CONFIG_FACTORY_BUILD
struct hpc_tsens_info {
	int id;
	int temp;
};

struct hpc_volt_info {
	int npu_volt;
	int mem_volt;
};

struct hpc_freq_info {
	uint32_t npu_core;
};

static struct hpc_freq_info g_freq_info = {0};
static struct hpc_volt_info g_volt_info = {0};
static struct hpc_tsens_info g_tsens_info = {0};

static void get_npu_hw_info(void)
{
	uint32_t data;
	int ret;
	void __iomem *actrl_base;

	actrl_base = ioremap(F3_ACPU_ADDRESS_MAP_LPIS_ACTRL_BASE, 0x4000);

	g_freq_info.npu_core = readl(actrl_base + SC_RSV_NS_BASE_10) & 0x0fff;
	data = readl(actrl_base + SC_RSV_NS_BASE_12);
	g_volt_info.npu_volt = data & 0x0fff;
	g_volt_info.mem_volt = ((data & 0xf000) >> 12) * 10 + 700;
	ret = xr_tsens_read_temp(TSENS_ID_PLAT_IND_NPU, &g_tsens_info.temp);
	if (ret != 0)
		hpcerr("call xr_tens_read_temp failed: %d\n", ret);

	iounmap(actrl_base);
}
#endif

static long hcdev_ioctl(struct file *filp, unsigned int ioctl,
		unsigned long arg)
{
	struct hpc_cdev_priv *priv = filp->private_data;
	struct hpc_cdev *hcdev = priv->hcdev;
	struct hpc_device *hdev = hcdev->hdev;
	int ret = 0;

	switch (ioctl) {
	case _IO('X', 0):
		ret = hdev_boot(hdev);
		if (ret != 0) {
			hpcerr("hdev boot failed: %d\n", ret);
			return ret;
		}
#if defined CONFIG_XR_VERSION_SLT || defined CONFIG_FACTORY_BUILD
		get_npu_hw_info();
#endif
		priv->boot_done = true;
		break;
	case _IO('X', 1):
		ret = atomic_read(&hdev->power);
		break;

#if defined CONFIG_XR_VERSION_SLT || defined CONFIG_FACTORY_BUILD
	case _IOWR('X', 2, struct hpc_tsens_info):
		ret = copy_to_user((void __user *)arg, &g_tsens_info, sizeof(g_tsens_info));
		memset(&g_tsens_info, 0, sizeof(g_tsens_info));
		if (ret != 0) {
			hpcerr("copy to user for tsens_info failed: %d\n", ret);
			return ret;
		}
		break;

	case _IOWR('X', 5, struct hpc_volt_info):
		ret = copy_to_user((void __user *)arg, &g_volt_info, sizeof(g_volt_info));
		memset(&g_volt_info, 0, sizeof(g_volt_info));
		if (ret != 0) {
			hpcerr("copy to user for volt_info failed: %d\n", ret);
			return ret;
		}
		break;

	case _IOWR('X', 6, struct hpc_freq_info):
		ret = copy_to_user((void __user *)arg, &g_freq_info, sizeof(g_freq_info));
		memset(&g_freq_info, 0, sizeof(g_freq_info));
		if (ret != 0) {
			hpcerr("copy to user for freq_info failed: %d\n", ret);
			return ret;
		}
		break;
#endif

	case _IO('X', 10):
		ret = hpc_pm_sr_suspend(hdev);
		if (ret != 0)
			hpcerr("hdev sr suspend failed: %d\n", ret);
		break;

	case _IO('X', 11):
		ret = hpc_pm_sr_resume(hdev);
		if (ret != 0)
			hpcerr("hdev sr resume failed: %d\n", ret);
		break;

	case _IO('X', 12):
		ret = hpc_pm_sr_debug_mem(hdev);
		if (ret != 0)
			hpcerr("hdev sr debug mem failed: %d\n", ret);
		break;

	default:
		hpcerr("Unsupported ioctl\n");
		ret = -EINVAL;
	}

	return ret;
}

static int hcdev_release(struct inode *inode, struct file *filp)
{
	int ret = 0;
	struct hpc_cdev_priv *priv = filp->private_data;
	struct hpc_cdev *hcdev = priv->hcdev;
	struct hpc_device *hdev = hcdev->hdev;

#ifdef CONFIG_XRING_HPC_PROC_TRACKING
	proc_info_remove();
#endif

	if (priv->boot_done) {
		ret = hdev_shutdown(hdev);
		if (ret != 0)
			hpcerr("hdev shutdown failed: %d\n", ret);
	}

	kfree(priv);
	return ret;
}

static const struct file_operations hcdev_fops = {
	.open = hcdev_open,
	.unlocked_ioctl = hcdev_ioctl,
	.compat_ioctl = compat_ptr_ioctl,
	.release = hcdev_release,
};

static int hcdev_miscdev_init(struct hpc_cdev *hcdev)
{
	struct miscdevice *miscdev = &hcdev->miscdev;
	int ret;

	miscdev->parent = &hcdev->pdev->dev;
	miscdev->minor = MISC_DYNAMIC_MINOR;
	miscdev->name = "hpc-cdev";
	miscdev->fops = &hcdev_fops;
	ret = misc_register(miscdev);
	if (ret != 0)
		hpcerr("register hpc cdev failed: %d\n", ret);

	return ret;
}

static void hcdev_miscdev_destroy(struct hpc_cdev *hcdev)
{
	misc_deregister(&hcdev->miscdev);
}

static int hcdev_probe(struct platform_device *pdev)
{
	struct hpc_cdev *hcdev = NULL;
	int ret;

	hcdev = devm_kzalloc(&pdev->dev, sizeof(*hcdev), GFP_KERNEL);
	if (!hcdev) {
		hpcerr("hpc cdev zalloc failed\n");
		return -ENOMEM;
	}

	hcdev->pdev = pdev;
	hcdev->hdev = dev_get_drvdata(pdev->dev.parent);
	ret = hcdev_miscdev_init(hcdev);
	if (ret != 0)
		return ret;

	platform_set_drvdata(pdev, hcdev);

	return 0;
}

#ifdef CONFIG_XRING_HPC_PROC_TRACKING
static void proc_info_cleanup(void)
{
	struct proc_info *entry, *tmp;

	mutex_lock(&timer_mutex);
	spin_lock_bh(&dev_ctx.list_lock);
	atomic_set(&dev_ctx.open_count, 0);
	list_for_each_entry_safe(entry, tmp, &dev_ctx.proc_list, list) {
		list_del(&entry->list);
		kfree(entry);
	}
	spin_unlock_bh(&dev_ctx.list_lock);

	timer_delete_sync(&dev_ctx.timer);
	mutex_unlock(&timer_mutex);
}
#endif

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int hcdev_remove(struct platform_device *pdev)
#else
static void hcdev_remove(struct platform_device *pdev)
#endif
{
	struct hpc_cdev *hcdev = platform_get_drvdata(pdev);

#ifdef CONFIG_XRING_HPC_PROC_TRACKING
	proc_info_cleanup();
#endif

	hcdev_miscdev_destroy(hcdev);

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	return 0;
#endif
}

static struct platform_driver hcdev_driver = {
	.probe = hcdev_probe,
	.remove = hcdev_remove,
	.driver = {
		.name = "hpc-cdev",
	},
};

void hpc_cdev_platform_drv_register(void)
{
	int ret;

	if (g_hcdev_drv_register_flag != 0)
		return;

	ret = platform_driver_register(&hcdev_driver);
	if (ret != 0) {
		hpcerr("regist mem heap driver failed, ret %d\n", ret);
		return;
	}

	g_hcdev_drv_register_flag = 1;
}

void hpc_cdev_platform_drv_unregister(void)
{
	if (g_hcdev_drv_register_flag == 0)
		return;

	platform_driver_unregister(&hcdev_driver);
	g_hcdev_drv_register_flag = 0;
}
