// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/device.h>
#include <linux/cpu.h>
#include <linux/cpumask.h>
#include <linux/string.h>
#include <linux/printk.h>
#include "cpu_hotplug_vote_internal.h"

int cpu_hotplug_get_stats(unsigned int cpu, unsigned long *online_count,
			  unsigned long *offline_count, unsigned long *fail_count,
			  unsigned long *last_online_time, unsigned long *last_offline_time)
{
	struct cpu_hot_cdev *cdev;
	unsigned long flags;

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu))
		return -EINVAL;

	cdev = &cpu_hot_cdevs[cpu];

	spin_lock_irqsave(&cdev->vote_lock, flags);
	if (online_count)
		*online_count = cdev->online_count;
	if (offline_count)
		*offline_count = cdev->offline_count;
	if (fail_count)
		*fail_count = cdev->fail_count;
	if (last_online_time)
		*last_online_time = cdev->last_online_time;
	if (last_offline_time)
		*last_offline_time = cdev->last_offline_time;
	spin_unlock_irqrestore(&cdev->vote_lock, flags);

	return 0;
}
EXPORT_SYMBOL_GPL(cpu_hotplug_get_stats);

int cpu_hotplug_reset_stats(unsigned int cpu)
{
	struct cpu_hot_cdev *cdev;
	unsigned long flags;

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu))
		return -EINVAL;

	cdev = &cpu_hot_cdevs[cpu];

	spin_lock_irqsave(&cdev->vote_lock, flags);
	cdev->online_count = 0;
	cdev->offline_count = 0;
	cdev->fail_count = 0;
	cdev->last_online_time = 0;
	cdev->last_offline_time = 0;
	cdev->last_attempt_time = 0;
	cdev->last_vote_time = 0;
	spin_unlock_irqrestore(&cdev->vote_lock, flags);

	pr_info("CPU%d statistics reset\n", cpu);
	return 0;
}
EXPORT_SYMBOL_GPL(cpu_hotplug_reset_stats);

void cpu_hotplug_print_stats(unsigned int cpu)
{
	struct cpu_hot_cdev *cdev;
	unsigned long flags;
	unsigned long online, offline, fail;
	unsigned long last_online, last_offline, last_attempt, last_vote;
	unsigned long current_time = get_current_time_sec();

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu)) {
		pr_err("Invalid CPU: %u\n", cpu);
		return;
	}

	cdev = &cpu_hot_cdevs[cpu];

	spin_lock_irqsave(&cdev->vote_lock, flags);
	online = cdev->online_count;
	offline = cdev->offline_count;
	fail = cdev->fail_count;
	last_online = cdev->last_online_time;
	last_offline = cdev->last_offline_time;
	last_attempt = cdev->last_attempt_time;
	last_vote = cdev->last_vote_time;
	spin_unlock_irqrestore(&cdev->vote_lock, flags);

	pr_info("CPU%d Statistics:\n", cpu);
	pr_info("  Online operations:  %lu\n", online);
	pr_info("  Offline operations: %lu\n", offline);
	pr_info("  Failed operations:  %lu\n", fail);
	pr_info("  Total operations:   %lu\n", online + offline + fail);

	if (online + offline > 0) {
		unsigned long success_rate = (online + offline) * 100 / (online + offline + fail);

		pr_info("  Success rate:      %lu%%\n", success_rate);
	}

	if (last_online > 0) {
		unsigned long age = current_time - last_online;

		pr_info("  Last online:       %lu seconds ago (%lu)\n", age, last_online);
	} else {
		pr_info("  Last online:       Never\n");
	}

	if (last_offline > 0) {
		unsigned long age = current_time - last_offline;

		pr_info("  Last offline:      %lu seconds ago (%lu)\n", age, last_offline);
	} else {
		pr_info("  Last offline:      Never\n");
	}

	if (last_attempt > 0) {
		unsigned long age = current_time - last_attempt;

		pr_info("  Last attempt:      %lu seconds ago (%lu)\n", age, last_attempt);
	}

	if (last_vote > 0) {
		unsigned long age = current_time - last_vote;

		pr_info("  Last vote:         %lu seconds ago (%lu)\n", age, last_vote);
	}
}
EXPORT_SYMBOL_GPL(cpu_hotplug_print_stats);

static ssize_t stats_show(struct device *dev,
			  struct device_attribute *attr,
			  char *buf)
{
	unsigned int cpu;
	int len = 0;
	unsigned long total_online = 0, total_offline = 0, total_fail = 0;
	unsigned long current_time = get_current_time_sec();

	len += sprintf(buf + len, "CPU Hotplug Statistics\n");
	len += sprintf(buf + len, "======================\n\n");

	len += sprintf(buf + len, "Current time: %lu\n\n", current_time);

	len += sprintf(buf + len, "CPU\tOnline\tOffline\tFailed\tTotal\tSuccess%%\tLastOnline\tLastOffline\tLastVote\n");
	len += sprintf(buf + len, "---\t------\t-------\t------\t-----\t--------\t-----------\t------------\t--------\n");

	for_each_possible_cpu(cpu) {
		struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];
		unsigned long flags;
		unsigned long online_cnt, offline_cnt, fail_cnt;
		unsigned long last_online, last_offline, last_vote, last_attempt;
		unsigned long total, success_rate = 0;

		spin_lock_irqsave(&cdev->vote_lock, flags);
		online_cnt = cdev->online_count;
		offline_cnt = cdev->offline_count;
		fail_cnt = cdev->fail_count;
		last_online = cdev->last_online_time;
		last_offline = cdev->last_offline_time;
		last_vote = cdev->last_vote_time;
		last_attempt = cdev->last_attempt_time;
		spin_unlock_irqrestore(&cdev->vote_lock, flags);

		total = online_cnt + offline_cnt + fail_cnt;
		if (online_cnt + offline_cnt > 0)
			success_rate = (online_cnt + offline_cnt) * 100 / total;

		total_online += online_cnt;
		total_offline += offline_cnt;
		total_fail += fail_cnt;

		len += sprintf(buf + len, "%d\t%lu\t%lu\t%lu\t%lu\t%lu%%\t\t",
			cpu, online_cnt, offline_cnt, fail_cnt, total, success_rate);

		if (last_online > 0) {
			unsigned long age = current_time - last_online;

			len += sprintf(buf + len, "%lus", age);
		} else {
			len += sprintf(buf + len, "-");
		}

		len += sprintf(buf + len, "\t\t");

		if (last_offline > 0) {
			unsigned long age = current_time - last_offline;

			len += sprintf(buf + len, "%lus", age);
		} else {
			len += sprintf(buf + len, "-");
		}

		len += sprintf(buf + len, "\t\t");

		if (last_vote > 0) {
			unsigned long age = current_time - last_vote;

			len += sprintf(buf + len, "%lus", age);
		} else {
			len += sprintf(buf + len, "-");
		}

		len += sprintf(buf + len, "\n");
	}

	len += sprintf(buf + len, "---\t------\t-------\t------\t-----\t--------\t-----------\t------------\t--------\n");
	{
		unsigned long total_all = total_online + total_offline + total_fail;
		unsigned long success_rate_all = 0;

		if (total_online + total_offline > 0)
			success_rate_all = (total_online + total_offline) * 100 / total_all;

		len += sprintf(buf + len, "ALL\t%lu\t%lu\t%lu\t%lu\t%lu%%\n",
			total_online, total_offline, total_fail, total_all, success_rate_all);
	}
	len += sprintf(buf + len, "\nCommands:\n");
	len += sprintf(buf + len, "  Reset all statistics:\n");
	len += sprintf(buf + len, "    echo 'reset' > /sys/class/bcl/cpu_hotplug/vote/stats\n");
	len += sprintf(buf + len, "  Reset CPU N statistics:\n");
	len += sprintf(buf + len, "    echo 'reset N' > /sys/class/bcl/cpu_hotplug/vote/stats\n");
	len += sprintf(buf + len, "  Print statistics to kernel log:\n");
	len += sprintf(buf + len, "    echo 'log' > /sys/class/bcl/cpu_hotplug/vote/stats\n");
	len += sprintf(buf + len, "  Print CPU N statistics to kernel log:\n");
	len += sprintf(buf + len, "    echo 'log N' > /sys/class/bcl/cpu_hotplug/vote/stats\n");

	return len;
}

static ssize_t stats_store(struct device *dev,
			  struct device_attribute *attr,
			  const char *buf, size_t count)
{
	char cmd[32];
	unsigned int cpu;
	int i;
	unsigned long current_time = get_current_time_sec();

	if (sscanf(buf, "%31s %u", cmd, &cpu) == 2) {
		if (cpu >= nr_cpu_ids || !cpu_possible(cpu)) {
			pr_err("Invalid CPU: %u\n", cpu);
			return -EINVAL;
		}
		if (strcmp(cmd, "reset") == 0) {
			cpu_hotplug_reset_stats(cpu);
			pr_info("Reset statistics for CPU%d\n", cpu);
			return count;
		} else if (strcmp(cmd, "log") == 0) {
			cpu_hotplug_print_stats(cpu);
			return count;
		}
	} else if (sscanf(buf, "%31s", cmd) == 1) {
		if (strcmp(cmd, "reset") == 0) {
			for_each_possible_cpu(i)
				cpu_hotplug_reset_stats(i);
			pr_info("Reset all statistics\n");
			return count;
		} else if (strcmp(cmd, "log") == 0) {
			pr_info("=== CPU Hotplug Statistics (Current time: %lu) ===\n", current_time);
			for_each_possible_cpu(i) {
				struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[i];
				unsigned long flags;
				unsigned long online, offline, fail;
				unsigned long last_online, last_offline;

				spin_lock_irqsave(&cdev->vote_lock, flags);
				online = cdev->online_count;
				offline = cdev->offline_count;
				fail = cdev->fail_count;
				last_online = cdev->last_online_time;
				last_offline = cdev->last_offline_time;
				spin_unlock_irqrestore(&cdev->vote_lock, flags);

				if (online + offline + fail > 0) {
					unsigned long success_rate = 0;

					if (online + offline > 0)
						success_rate = (online + offline) * 100 / (online + offline + fail);
					pr_info("CPU%d: Online=%lu, Offline=%lu, Failed=%lu, Success=%lu%%, LastOnline=%lus ago, LastOffline=%lus ago\n",
						i, online, offline, fail, success_rate,
						last_online > 0 ? (current_time - last_online) : 0,
						last_offline > 0 ? (current_time - last_offline) : 0);
				}
			}
			pr_info("=== End Statistics ===\n");
			return count;
		}
	}

	pr_err("Invalid command. Usage:\n");
	pr_err("  echo 'reset' > stats    # Reset all statistics\n");
	pr_err("  echo 'reset N' > stats  # Reset CPU N statistics\n");
	pr_err("  echo 'log' > stats      # Print all statistics to kernel log\n");
	pr_err("  echo 'log N' > stats    # Print CPU N statistics to kernel log\n");

	return -EINVAL;
}

static DEVICE_ATTR_RW(stats);

static struct attribute *cpu_hotplug_debug_attrs[] = {
	&dev_attr_stats.attr,
	NULL,
};

static struct attribute_group cpu_hotplug_debug_attr_group = {
	.attrs = cpu_hotplug_debug_attrs,
	.name = "vote",
};

int cpu_hotplug_debug_init(void)
{
	int ret;

	ret = sysfs_merge_group(&cpu_hotplug_dev->kobj, &cpu_hotplug_debug_attr_group);
	if (ret) {
		pr_err("Failed to create debug sysfs group: %d\n", ret);
		return ret;
	}

	pr_debug("CPU Hotplug Debug Module Initialized\n");
	return 0;
}

void cpu_hotplug_debug_exit(void)
{
	sysfs_unmerge_group(&cpu_hotplug_dev->kobj, &cpu_hotplug_debug_attr_group);
	pr_debug("CPU Hotplug Debug Module Removed\n");
}
