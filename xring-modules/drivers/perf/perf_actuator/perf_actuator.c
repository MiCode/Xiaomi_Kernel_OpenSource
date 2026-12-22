// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "perf_actuator: " fmt

#include <linux/module.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <soc/xring/perf_actuator.h>
#include "perf_common.h"
#include "perf_fbt.h"

#define EPOLL_EVENT_USER_BIT_OFFSET 16
#define SYS_CALL_MAX_UID 1000

struct perf_unit {
	unsigned int cmd;
	PERF_ACTUATOR_FUNC func;
};

struct perf_unit g_perf_actuator_table[PERF_ACTUATOR_MAX_NR];

static DECLARE_RWSEM(g_table_rwsem);

int register_perf_actuator(unsigned int cmd, PERF_ACTUATOR_FUNC func)
{
	unsigned int idx = _IOC_NR(cmd);

	if (idx >= PERF_ACTUATOR_MAX_NR ||
		func == NULL)
		return -EINVAL;

	down_write(&g_table_rwsem);

	if (g_perf_actuator_table[idx].func)
		pr_err("perf_actuator: register %u conflict\n", cmd);

	g_perf_actuator_table[idx].cmd = cmd;
	g_perf_actuator_table[idx].func = func;

	up_write(&g_table_rwsem);

	return 0;
}
EXPORT_SYMBOL_GPL(register_perf_actuator);

int unregister_perf_actuator(unsigned int cmd)
{
	unsigned int idx = _IOC_NR(cmd);

	if (idx >= PERF_ACTUATOR_MAX_NR)
		return -EINVAL;

	down_write(&g_table_rwsem);

	if (g_perf_actuator_table[idx].func == NULL ||
		g_perf_actuator_table[idx].cmd != cmd)
		pr_err("perf_actuator: unregister %u conflict\n", cmd);

	g_perf_actuator_table[idx].cmd = 0;
	g_perf_actuator_table[idx].func = NULL;

	up_write(&g_table_rwsem);

	return 0;
}
EXPORT_SYMBOL_GPL(unregister_perf_actuator);

static long perf_actuator_ioctl(struct file *file, unsigned int cmd,
			  unsigned long arg)
{
	void __user *uarg = (void __user *)(uintptr_t)arg;
	unsigned int idx = _IOC_NR(cmd);
	int uid = current_uid().val;
	int ret;

	/* Check permission for system-level commands */
	if (uid > SYS_CALL_MAX_UID)
		return -EACCES;

	if (uarg == NULL) {
		pr_err("perf_actuator: invalid user uarg\n");
		return -EINVAL;
	}

	if (_IOC_TYPE(cmd) != PERF_ACTUATOR_MAGIC) {
		pr_err("perf_actuator: invalid magic %u\n", _IOC_TYPE(cmd));
		return -EINVAL;
	}

	if (idx >= PERF_ACTUATOR_MAX_NR) {
		pr_err("perf_actuator: invalid cmd, %u > %d\n",
			   idx, PERF_ACTUATOR_MAX_NR);
		return -ERANGE;
	}

	down_read(&g_table_rwsem);
	if (g_perf_actuator_table[idx].func == NULL ||
		g_perf_actuator_table[idx].cmd != cmd) {
		pr_err("perf_actuator: cmd not match or not registered!\n");
		ret = -ENOENT;
	} else {
		ret = g_perf_actuator_table[idx].func(uarg);
	}

	up_read(&g_table_rwsem);
	return ret;
}

static int perf_actuator_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int perf_actuator_release(struct inode *inode, struct file *file)
{
	return 0;
}

void on_gpu_fence_signal(int pid, int tid, uint64_t fence_addr, uint64_t seqno)
{
#if IS_ENABLED(CONFIG_XRING_FBT)
	set_gpu_fence(pid, tid, fence_addr, seqno);
#endif
}
EXPORT_SYMBOL_GPL(on_gpu_fence_signal);

void on_hwc_fence_signal(int64_t timestamp, int index)
{
#if IS_ENABLED(CONFIG_XRING_FBT)
	set_hwc_fence_timestamp(timestamp, index);
#endif
}
EXPORT_SYMBOL_GPL(on_hwc_fence_signal);

static unsigned int perf_actuator_poll(struct file *file, poll_table *wait)
{
	u32 ret = POLLIN;

	poll_wait(file, &g_event_wait_queue, wait);
	ret |= get_poll_notify_type() << EPOLL_EVENT_USER_BIT_OFFSET;

	return ret;
}

static const struct file_operations perf_actuator_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = perf_actuator_ioctl,
	.open = perf_actuator_open,
	.release = perf_actuator_release,
	.poll = perf_actuator_poll,
};

static struct miscdevice perf_actuator_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "xr_perf_actuator",
	.fops = &perf_actuator_fops,
};

static int __init perf_actuator_dev_init(void)
{
	int err;

	perf_actuator_common_init();
	err = misc_register(&perf_actuator_device);
	if (err != 0)
		return err;

#if IS_ENABLED(CONFIG_XRING_FBT)
	err = xr_fbt_dev_init();
	if (err != 0)
		return err;
#endif

	return 0;
}

static void __exit perf_actuator_dev_exit(void)
{
	misc_deregister(&perf_actuator_device);
#if IS_ENABLED(CONFIG_XRING_FBT)
	xr_fbt_dev_exit();
#endif
}

module_init(perf_actuator_dev_init);
module_exit(perf_actuator_dev_exit);
MODULE_LICENSE("GPL v2");
