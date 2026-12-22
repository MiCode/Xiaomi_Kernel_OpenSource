// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/device.h>
#include <linux/cpu.h>
#include <linux/string.h>
#include <linux/printk.h>
#include <soc/xring/securelib/securec.h>
#include "bcl_private.h"
#include "cpu_hotplug_vote_internal.h"

static ssize_t vote_show(struct device *dev, struct device_attribute *attr,
			 char *buf, int voter_id)
{
	unsigned int cpu;
	int len = 0;

	len += sprintf(buf + len, "CPU\tVote\tStatus\tVoters(0x%x)\n",
			(1 << MAX_VOTERS) - 1);

	for_each_possible_cpu(cpu) {
		struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];
		unsigned long flags;
		unsigned int bitmap;
		unsigned int voter_bit;
		int vote;

		spin_lock_irqsave(&cdev->vote_lock, flags);
		bitmap = cdev->vote_bitmap;
		spin_unlock_irqrestore(&cdev->vote_lock, flags);

		voter_bit = (bitmap >> voter_id) & 0x1;
		vote = voter_bit ? 1 : 0;

		len += snprintf(buf + len, PAGE_SIZE - len, "%d\t%d\t%s\t0x%02x\n",
				cpu, vote,
				cpu_online(cpu) ? "online" : "offline",
				bitmap & ((1 << MAX_VOTERS) - 1));
	}

	return len;
}

static ssize_t vote_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count, int voter_id)
{
	unsigned int cpu;
	int value, ret;
	char *kern_buf = NULL;

	kern_buf = kmalloc(count + 1, GFP_KERNEL);
	if (!kern_buf)
		return -ENOMEM;

	ret = strncpy_s(kern_buf, count + 1, buf, count);
	if (ret) {
		pr_err("strncpy_s failed %d\n", ret);
		goto out_free;
	}

	if (sscanf(kern_buf, "%u %d", &cpu, &value) != 2) {
		pr_err("Invalid format. Use: 'cpu value' (0=offline, 1=online)\n");
		ret = -EINVAL;
		goto out_free;
	}

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu)) {
		pr_err("Invalid CPU: %u\n", cpu);
		ret = -EINVAL;
		goto out_free;
	}

	if (value != 0 && value != 1) {
		pr_err("Invalid value: %d (must be 0 or 1)\n", value);
		ret = -EINVAL;
		goto out_free;
	}

	ret = cpu_hotplug_vote(voter_id, cpu,
				value ? VOTE_ONLINE : VOTE_OFFLINE);
	if (ret < 0) {
		pr_err("Failed to vote cpu hotplug, voter_id[%d], cpu[%u], val[%d], ret[%d]\n",
			voter_id, cpu, value, ret);
		goto out_free;
	}

	pr_info("User voted CPU%d %s via voter %s\n",
		cpu, value ? "online" : "offline", voter_names[voter_id]);

	ret = count;

out_free:
	kfree(kern_buf);
	return ret;
}

static ssize_t status_show(struct device *dev,
			   struct device_attribute *attr,
			   char *buf)
{
	unsigned int cpu;
	int len = 0;
	unsigned long current_time = get_current_time_sec();

	len += sprintf(buf + len, "CPU Hotplug Vote Status\n");
	len += sprintf(buf + len, "=======================\n\n");

	len += sprintf(buf + len, "Voter Bits: [3:user][2:kernel][1:bcl][0:thermal]\n\n");

#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	len += sprintf(buf + len, "CPU\tStatus\tVotes\tVoteMap\tThermal\tBCL\tKernel\tUser\tOnline\tOffline\tFailed\tLastOnline\tLastOffline\n");
	len += sprintf(buf + len, "---\t------\t-----\t-------\t-------\t---\t------\t----\t------\t-------\t------\t-----------\t------------\n");

	for_each_possible_cpu(cpu) {
		struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];
		unsigned long flags;
		unsigned int bitmap;
		int thermal_vote, bcl_vote, kernel_vote, user_vote;
		unsigned long online_cnt = 0, offline_cnt = 0, fail_cnt = 0;
		unsigned long last_online = 0, last_offline = 0;

		spin_lock_irqsave(&cdev->vote_lock, flags);
		bitmap = cdev->vote_bitmap;
		online_cnt = cdev->online_count;
		offline_cnt = cdev->offline_count;
		fail_cnt = cdev->fail_count;
		last_online = cdev->last_online_time;
		last_offline = cdev->last_offline_time;
		spin_unlock_irqrestore(&cdev->vote_lock, flags);

		thermal_vote = (bitmap >> VOTER_THERMAL) & 0x1;
		bcl_vote     = (bitmap >> VOTER_BCL) & 0x1;
		kernel_vote  = (bitmap >> VOTER_KERNEL) & 0x1;
		user_vote    = (bitmap >> VOTER_USER) & 0x1;

		len += snprintf(buf + len, PAGE_SIZE - len, "%d\t%s\t%s\t0x%02x\t%d\t%d\t%d\t%d\t%lu\t%lu\t%lu\t",
			cpu,
			cpu_online(cpu) ? "online" : "offline",
			(bitmap == ((1 << MAX_VOTERS) - 1)) ? "online" : "offline",
			bitmap & ((1 << MAX_VOTERS) - 1),
			thermal_vote, bcl_vote, kernel_vote, user_vote,
			online_cnt, offline_cnt, fail_cnt);

		if (last_online > 0) {
			unsigned long age = current_time - last_online;

			len += sprintf(buf + len, "%lus", age);
		} else {
			len += sprintf(buf + len, "-");
		}

		len += sprintf(buf + len, "\t");

		if (last_offline > 0) {
			unsigned long age = current_time - last_offline;

			len += sprintf(buf + len, "%lus", age);
		} else {
			len += sprintf(buf + len, "-");
		}

		len += sprintf(buf + len, "\n");
	}
#else
	len += sprintf(buf + len, "CPU\tStatus\tVotes\tVoteMap\tThermal\tBCL\tKernel\tUser\n");
	len += sprintf(buf + len, "---\t------\t-----\t-------\t-------\t---\t------\t----\n");

	for_each_possible_cpu(cpu) {
		struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];
		unsigned long flags;
		unsigned int bitmap;
		int thermal_vote, bcl_vote, kernel_vote, user_vote;

		spin_lock_irqsave(&cdev->vote_lock, flags);
		bitmap = cdev->vote_bitmap;
		spin_unlock_irqrestore(&cdev->vote_lock, flags);

		thermal_vote = (bitmap >> VOTER_THERMAL) & 0x1;
		bcl_vote     = (bitmap >> VOTER_BCL) & 0x1;
		kernel_vote  = (bitmap >> VOTER_KERNEL) & 0x1;
		user_vote    = (bitmap >> VOTER_USER) & 0x1;

		len += sprintf(buf + len, "%d\t%s\t%s\t0x%02x\t%d\t%d\t%d\t%d\n",
			cpu,
			cpu_online(cpu) ? "online" : "offline",
				(bitmap == ((1 << MAX_VOTERS) - 1)) ? "online" : "offline",
				bitmap & ((1 << MAX_VOTERS) - 1),
			thermal_vote, bcl_vote, kernel_vote, user_vote);
	}
#endif

	len += sprintf(buf + len, "\nLegend:\n");
	len += sprintf(buf + len, "  Status: Actual CPU online/offline status\n");
	len += sprintf(buf + len, "  Votes: 'online' = all voters agree to online, 'offline' = any voter votes offline\n");
	len += sprintf(buf + len, "  VoteMap: Bitmask of votes (bit0=thermal, bit1=bcl, bit2=kernel, bit3=user)\n");

#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	len += sprintf(buf + len, "  Online: Number of successful online operations\n");
	len += sprintf(buf + len, "  Offline: Number of successful offline operations\n");
	len += sprintf(buf + len, "  Failed: Number of failed operations\n");
	len += sprintf(buf + len, "  LastOnline: Time since last successful online operation (seconds)\n");
	len += sprintf(buf + len, "  LastOffline: Time since last successful offline operation (seconds)\n");
#endif

	len += sprintf(buf + len, "\nCurrent time: %lu\n", current_time);

	return len;
}

static DEVICE_ATTR_RO(status);

#define DEFINE_VOTE_ATTR(_name, voter) \
static ssize_t _name##_show(struct device *dev, \
			    struct device_attribute *attr, \
			    char *buf) \
{ \
	return vote_show(dev, attr, buf, VOTER_##voter); \
} \
static ssize_t _name##_store(struct device *dev, \
			     struct device_attribute *attr, \
			     const char *buf, size_t count) \
{ \
	return vote_store(dev, attr, buf, count, VOTER_##voter); \
} \
static DEVICE_ATTR(_name, 0644, _name##_show, _name##_store)

#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
DEFINE_VOTE_ATTR(thermal, THERMAL);
DEFINE_VOTE_ATTR(bcl, BCL);
DEFINE_VOTE_ATTR(kernel, KERNEL);
#endif
DEFINE_VOTE_ATTR(user, USER);

static struct attribute *cpu_hotplug_attrs[] = {
	&dev_attr_user.attr,
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	&dev_attr_thermal.attr,
	&dev_attr_bcl.attr,
	&dev_attr_kernel.attr,
#endif
	&dev_attr_status.attr,
	NULL,
};

static struct attribute_group cpu_hotplug_attr_group = {
	.attrs = cpu_hotplug_attrs,
	.name = "vote",
};

int cpu_hotplug_sysfs_init(void)
{
	int ret;

	bcl_class = class_create("bcl");
	if (IS_ERR(bcl_class)) {
		pr_err("Failed to create bcl class\n");
		return PTR_ERR(bcl_class);
	}

	cpu_hotplug_dev = device_create(bcl_class, NULL, MKDEV(0, 0), NULL, "cpu_hotplug");
	if (IS_ERR(cpu_hotplug_dev)) {
		pr_err("Failed to create device\n");
		ret = PTR_ERR(cpu_hotplug_dev);
		goto err_class;
	}

	ret = sysfs_create_group(&cpu_hotplug_dev->kobj, &cpu_hotplug_attr_group);
	if (ret) {
		pr_err("Failed to create sysfs group: %d\n", ret);
		goto err_device;
	}

	return 0;

err_device:
	device_destroy(bcl_class, MKDEV(0, 0));
err_class:
	class_destroy(bcl_class);
	return ret;
}

void cpu_hotplug_sysfs_exit(void)
{
	sysfs_remove_group(&cpu_hotplug_dev->kobj, &cpu_hotplug_attr_group);
	device_destroy(bcl_class, MKDEV(0, 0));
	class_destroy(bcl_class);
}
