// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/debugfs.h>
#include "xring_venc_dbgfs.h"
#include "xring/xring_venc_dev.h"
#include "xring/xring_venc_log.h"

#if defined(CONFIG_XRING_VIDEO_VPU_O3)
#define PLATFORM_MODEL "O3"
#elif defined(CONFIG_FPGA)
#define PLATFORM_MODEL "FPGA"
#else
#define PLATFORM_MODEL "Unknown"
#endif

static int platform_show(struct seq_file *s, void *data)
{
	int ret = 0;

	seq_printf(s, "%s\n", PLATFORM_MODEL);
	return ret;
}

static int smmu_info_show(struct seq_file *s, void *data)
{
	struct xring_venc_dev *venc_dev = s->private;
	int ret = 0;

	seq_puts(s, "==================================\n");
	seq_printf(s, "| tbu_name    |  %s\n", venc_dev->pm->smmu->tbu_name);
	seq_printf(s, "| sid_name    |  %s\n", venc_dev->pm->smmu->sid_name);
	seq_printf(s, "| sid         |  %u\n", venc_dev->pm->smmu->sid);
	seq_printf(s, "| ssid        |  %u\n", venc_dev->pm->smmu->ssid);
	seq_puts(s, "==================================\n");

	return ret;
}

static int power_info_show(struct seq_file *s, void *data)
{
	struct xring_venc_dev *venc_dev = s->private;
	int ret = 0;
	int i;

	seq_puts(s, "==================================\n");
	seq_printf(s, "| always on       |  %d\n", venc_dev->pm->always_on);
	for (i = 0; i < PD_LEVEL_MAX; i++) {
		seq_puts(s, "==================================\n");
		seq_printf(s, "| regulator name  |  %s\n", venc_dev->pm->power[i].rg_name);
		seq_printf(s, "| pd type         |  %d\n", venc_dev->pm->power[i].pd_type);
		seq_printf(s, "| power_count     |  %d\n",
					atomic_read(&venc_dev->pm->power[i].power_count));
		seq_printf(s, "| rg_status       |  %d\n",
					regulator_is_enabled(venc_dev->pm->power[i].rg));
	}
	seq_puts(s, "==================================\n");
	return ret;
}

static int clk_info_show(struct seq_file *s, void *data)
{
	struct xring_venc_dev *venc_dev = s->private;
	int ret = 0;

	seq_puts(s, "==================================\n");
	seq_printf(s, "| clk_name      |  %s\n", venc_dev->pm->clk_info->clk_name);
	seq_printf(s, "| work rate     |  %u\n", venc_dev->pm->clk_info->work_rate);
	seq_printf(s, "| default_rate  |  %u\n", venc_dev->pm->clk_info->default_rate);
	seq_printf(s, "| low_temp_rate |  %u\n", venc_dev->pm->clk_info->low_temp_rate);
	if (venc_dev->cm)
		seq_printf(s, "| print_clk     |  %u\n", venc_dev->cm->print_clk);
	seq_puts(s, "==================================\n");

	return ret;
}

static int clk_info_open(struct inode *inode, struct file *file)
{
	return single_open(file, clk_info_show, inode->i_private);
}

static ssize_t clk_info_write(struct file *file, const char __user *ubuf,
			      size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct xring_venc_dev *venc_dev = s->private;
	char buf[16];
	u32 val;

	if (!venc_dev || !venc_dev->cm)
		return -EINVAL;

	if (count >= sizeof(buf))
		return -EINVAL;

	if (copy_from_user(buf, ubuf, count))
		return -EFAULT;

	buf[count] = '\0';

	if (kstrtou32(strstrip(buf), 0, &val))
		return -EINVAL;

	venc_dev->cm->print_clk = val ? 1 : 0;

	return count;
}

static const struct file_operations clk_info_fops = {
	.owner = THIS_MODULE,
	.open = clk_info_open,
	.read = seq_read,
	.write = clk_info_write,
	.llseek = seq_lseek,
	.release = single_release,
};

DEFINE_SHOW_ATTRIBUTE(platform);
DEFINE_SHOW_ATTRIBUTE(smmu_info);
DEFINE_SHOW_ATTRIBUTE(power_info);

static int clk_rate_show(struct seq_file *s, void *data)
{
	struct xring_venc_dev *venc_dev = s->private;
	struct xring_venc_clk_mgr *cm = venc_dev->cm;
	int i;

	if (!cm)
		return -EINVAL;

	seq_puts(s, "Supported clk rates:\n");
	if (cm->user_clk_rate == 0)
		seq_puts(s, "choose this, 0: disable clk set\n");
	else
		seq_puts(s, "             0: disable clk set\n");
	for (i = 0; i < cm->count; i++) {
		if (cm->clk_rate[i].rate == cm->user_clk_rate)
			seq_printf(s, "choose this, %d: %u\n", i + 1, cm->clk_rate[i].rate);
		else
			seq_printf(s, "             %d: %u\n", i + 1, cm->clk_rate[i].rate);
	}

	return 0;
}

static int clk_rate_open(struct inode *inode, struct file *filp)
{
	return single_open(filp, clk_rate_show, inode->i_private);
}

static ssize_t clk_rate_write(struct file *filp, const char __user *ubuf,
			      size_t len, loff_t *ppos)
{
	struct seq_file *s = filp->private_data;
	struct xring_venc_dev *venc_dev = s->private;
	struct xring_venc_clk_mgr *cm = venc_dev->cm;
	char buf[32];
	u32 val;
	int i;

	if (!cm)
		return -EINVAL;

	if (len >= sizeof(buf))
		return -EINVAL;

	if (copy_from_user(buf, ubuf, len))
		return -EFAULT;

	buf[len] = '\0';

	if (kstrtou32(strstrip(buf), 0, &val))
		return -EINVAL;

	/* If the value doesn't match any supported rate, treat as 0 */
	for (i = 0; i < cm->count; i++) {
		if (val == cm->clk_rate[i].rate)
			break;
	}
	if (i >= cm->count)
		val = 0;

	cm->user_clk_rate = val;

	return len;
}

static const struct file_operations clk_rate_fops = {
	.owner		= THIS_MODULE,
	.open		= clk_rate_open,
	.read		= seq_read,
	.write		= clk_rate_write,
	.llseek		= seq_lseek,
	.release	= single_release,
};

static int xring_venc_dbgfs_init(void *__venc_dev)
{
	int ret;
	struct xring_venc_dev *venc_dev = (struct xring_venc_dev *)__venc_dev;

	if (!venc_dev)
		return -EINVAL;

	venc_dev->venc_dbgfs_dir = debugfs_create_dir("xring_venc", NULL);
	if (!venc_dev->venc_dbgfs_dir) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed to create venc debugfs directory\n");
		return -ENOMEM;
	}

	debugfs_create_file("platform", 0444,
			    venc_dev->venc_dbgfs_dir, venc_dev, &platform_fops);
	debugfs_create_file("smmu_info", 0444,
			    venc_dev->venc_dbgfs_dir, venc_dev, &smmu_info_fops);
	debugfs_create_file("power_info", 0444,
			    venc_dev->venc_dbgfs_dir, venc_dev, &power_info_fops);
	debugfs_create_file("clk_info", 0644,
			    venc_dev->venc_dbgfs_dir, venc_dev, &clk_info_fops);
	debugfs_create_file("clk_rate", 0644,
			    venc_dev->venc_dbgfs_dir, venc_dev, &clk_rate_fops);

	return 0;
}

static void xring_venc_dbgfs_deinit(void *__venc_dev)
{
	struct xring_venc_dev *venc_dev = (struct xring_venc_dev *)__venc_dev;

	if (!venc_dev)
		return;

	debugfs_remove_recursive(venc_dev->venc_dbgfs_dir);
}

struct xring_venc_dbgfs_ops xring_venc_dbgfs_ops = {
	.name = "xring_venc",
	.dbgfs_init = xring_venc_dbgfs_init,
	.dbgfs_deinit = xring_venc_dbgfs_deinit,
};
