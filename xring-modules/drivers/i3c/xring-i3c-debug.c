// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 *
 * Author: Hu Wei <huwei19@xiaomi.com>
 */

#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/debugfs.h>
#include <linux/uaccess.h>

#include "dw-i3c-master.h"

#define DEBUGFS_CHAN_NAME_LEN	24
#define DEBUGFS_FILE_MASK	0644

#ifdef CONFIG_DEBUG_FS
int i3c_reg_show(struct seq_file *s, void *p)
{
	struct dw_i3c_master *master = NULL;
	int ret = 0;

	master = s->private;
	if (master == NULL)
		return -EINVAL;

	mutex_lock(&master->xfer_lock);
	ret = i3c_prepare_clk(master, I3C_CLK_ENABLE);
	if (ret) {
		dev_err(master->dev, "prepare clk failed, ret = %d\n", ret);
		mutex_unlock(&master->xfer_lock);
		return ret;
	}

	seq_printf(s, "=======dump i3c(0x%x) reg=======\n", (u32)master->ip_paddr);
	seq_printf(s, "DATA_BUFFER_THLD_CTRL: 0x%x\n",
			readl(master->regs + DATA_BUFFER_THLD_CTRL));
	seq_printf(s, "INTR_STATUS: 0x%x\n", readl(master->regs + INTR_STATUS));
	seq_printf(s, "INTR_STATUS_EN: 0x%x\n", readl(master->regs + INTR_STATUS_EN));
	seq_printf(s, "INTR_SIGNAL_EN: 0x%x\n", readl(master->regs + INTR_SIGNAL_EN));
	seq_printf(s, "DEVICE_ADDR: 0x%x\n", readl(master->regs + DEVICE_ADDR));
	seq_printf(s, "DEVICE_CTRL: 0x%x\n", readl(master->regs + DEVICE_CTRL));
	seq_printf(s, "QUEUE_THLD_CTRL: 0x%x\n", readl(master->regs + QUEUE_THLD_CTRL));
	seq_printf(s, "SCL_I3C_PP_TIMING: 0x%x\n", readl(master->regs + SCL_I3C_PP_TIMING));
	seq_printf(s, "BUS_FREE_TIMING: 0x%x\n", readl(master->regs + BUS_FREE_TIMING));
	seq_printf(s, "SCL_I3C_OD_TIMING: 0x%x\n", readl(master->regs + SCL_I3C_OD_TIMING));
	seq_printf(s, "SCL_EXT_LCNT_TIMING: 0x%x\n", readl(master->regs + SCL_EXT_LCNT_TIMING));
	seq_printf(s, "QUEUE_STATUS_LEVEL: 0x%x\n", readl(master->regs + QUEUE_STATUS_LEVEL));
	seq_printf(s, "DATA_BUFFER_STATUS_LEVEL: 0x%x\n",
			readl(master->regs + DATA_BUFFER_STATUS_LEVEL));
	seq_printf(s, "DEVICE_ADDR_TABLE_POINTER: 0x%x\n",
			readl(master->regs + DEVICE_ADDR_TABLE_POINTER));

	seq_printf(s, "QUEUE_SIZE_CAPABILITY: 0x%x\n",
		readl(master->regs + QUEUE_SIZE_CAPABILITY));
	seq_printf(s, "HW_CAPABILITY: 0x%x\n",
		readl(master->regs + HW_CAPABILITY));

	ret = i3c_prepare_clk(master, I3C_CLK_DISABLE);
	if (ret)
		dev_err(master->dev, "disable clk failed, ret = %d\n", ret);

	mutex_unlock(&master->xfer_lock);

	return ret;
}
DEFINE_SHOW_ATTRIBUTE(i3c_reg);

int xr_i3c_debugfs_init(struct dw_i3c_master *master)
{
	char i3c_dentry_name[DEBUGFS_CHAN_NAME_LEN] = {0};

	/* create dir */
	scnprintf(i3c_dentry_name, sizeof(i3c_dentry_name),
		"xring-i3c-%x", (u32)master->ip_paddr);
	master->xr_i3c_dentry = debugfs_create_dir(i3c_dentry_name, NULL);

	if (!master->xr_i3c_dentry) {
		dev_err(master->dev, "xring-i3c %x is NULL", (u32)master->ip_paddr);
		return -EINVAL;
	}

	debugfs_create_file("reg", DEBUGFS_FILE_MASK,
			master->xr_i3c_dentry, master, &i3c_reg_fops);

	dev_dbg(master->dev, "Debugfs node created.\n");

	return 0;
}

void xr_i3c_cleanup_debugfs(struct dw_i3c_master *master)
{
	debugfs_remove_recursive(master->xr_i3c_dentry);
}
#else
int xr_i3c_debugfs_init(struct dw_i3c_master *master) { return 0; }
void xr_i3c_cleanup_debugfs(struct dw_i3c_master *master) {}
#endif
