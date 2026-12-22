// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/cpu.h>
#include <linux/workqueue.h>
#include <linux/spinlock.h>
#include <linux/slab.h>
#include <linux/suspend.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/string.h>
#include <linux/delay.h>
#include <linux/printk.h>
#include <linux/ktime.h>
#include <linux/timekeeping.h>
#define CREATE_TRACE_POINTS
#include "cpu_hotplug_vote_trace.h"
#include "bcl_private.h"
#include "cpu_hotplug_vote_internal.h"
#include "cpu_hotplug_vote.h"

#define RETRY_DELAY_MS 100

EXPORT_TRACEPOINT_SYMBOL_GPL(cpu_hotplug_vote);
EXPORT_TRACEPOINT_SYMBOL_GPL(cpu_hotplug_execute);

struct cpu_hot_cdev *cpu_hot_cdevs;
struct class *bcl_class;
struct device *cpu_hotplug_dev;

static struct workqueue_struct *cpu_hotplug_wq;
static bool pm_hotplug_disabled;

const char *voter_names[MAX_VOTERS] = {
	[VOTER_THERMAL] = "thermal",
	[VOTER_BCL]     = "bcl",
	[VOTER_KERNEL]  = "kernel",
	[VOTER_USER]    = "user",
};

struct class *bcl_get_class(void)
{
	return bcl_class;
}
EXPORT_SYMBOL(bcl_get_class);

unsigned long get_current_time_sec(void)
{
	struct timespec64 ts;

	ktime_get_real_ts64(&ts);
	return ts.tv_sec;
}

static void cpu_hot_execute_work(struct work_struct *work)
{
	struct cpu_hot_cdev *cpu_hot_cdev =
			container_of(work, struct cpu_hot_cdev, exec_work.work);
	unsigned long flags;
	unsigned int bitmap;
	int target_state;
	int cpu, current_online_state;
	int ret = 0;
	unsigned long current_time = get_current_time_sec();

	cpu = cpu_hot_cdev->cpu_id;
	spin_lock_irqsave(&cpu_hot_cdev->vote_lock, flags);
	bitmap = cpu_hot_cdev->vote_bitmap;
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	cpu_hot_cdev->last_attempt_time = current_time;
#endif
	spin_unlock_irqrestore(&cpu_hot_cdev->vote_lock, flags);

	/* calculate the target state: online only if all voters agree to be online */
	target_state = (bitmap == ((1 << MAX_VOTERS) - 1)) ? 1 : 0;

	pr_debug("CPU%d execute work: bitmap=0x%x, target_state=%d, cur_state=%d\n",
		cpu, bitmap, target_state, cpu_hot_cdev->cpu_cur_state);

	current_online_state = cpu_online(cpu);

	/* if the current state is already the target state, return directly */
	if (target_state == current_online_state) {
		cpu_hot_cdev->cpu_cur_state = target_state;
		pr_debug("CPU%d already in desired state\n", cpu);
		trace_cpu_hotplug_execute(cpu, bitmap, target_state,
					current_online_state, 0, current_time);
		return;
	}

	/* CPU0 is typically not allowed to be shut down */
	if (!target_state && cpu == 0) {
		pr_warn("CPU0 cannot be powered down\n");
		trace_cpu_hotplug_execute(cpu, bitmap, target_state,
					current_online_state, 0, current_time);
		return;
	}

	if (pm_hotplug_disabled) {
		cpu_hot_cdev->sr_pending = true;
		return;
	}

#if IS_ENABLED(CONFIG_XRING_IDLE_WA)
	/* check previous reset work has finished before next inject */
	idle_wa_sync_work(cpu);
#endif

	if (target_state) {
		ret = add_cpu(cpu);
		if (ret == 0) {
			cpu_hot_cdev->cpu_cur_state = true;
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
			cpu_hot_cdev->online_count++;
			cpu_hot_cdev->last_online_time = current_time;
#endif
		} else {
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
			cpu_hot_cdev->fail_count++;
#endif
		}
	} else {
		ret = remove_cpu(cpu);
		if (ret == 0) {
			cpu_hot_cdev->cpu_cur_state = false;
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
			cpu_hot_cdev->offline_count++;
			cpu_hot_cdev->last_offline_time = current_time;
#endif
		} else {
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
			cpu_hot_cdev->fail_count++;
#endif
		}
	}

	trace_cpu_hotplug_execute(cpu, bitmap, target_state,
				current_online_state, ret, current_time);

	if (ret) {
		pr_err("CPU%d %s operation failed: %d\n",
			cpu, target_state ? "online" : "offline", ret);
		queue_delayed_work(cpu_hotplug_wq, &cpu_hot_cdev->exec_work,
				   msecs_to_jiffies(RETRY_DELAY_MS));
	} else {
		pr_info("CPU%d %s operation successful\n",
			cpu, target_state ? "online" : "offline");
	}
}

int cpu_hotplug_vote(enum cpu_voter voter, unsigned int cpu, enum vote_action action)
{
	struct cpu_hot_cdev *cdev;
	unsigned long flags;
	unsigned int old_bitmap, new_bitmap;

	if (voter >= MAX_VOTERS) {
		pr_err("Invalid voter: %d\n", voter);
		return -EINVAL;
	}

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu)) {
		pr_err("Invalid CPU: %u\n", cpu);
		return -EINVAL;
	}

	if (action != VOTE_ONLINE && action != VOTE_OFFLINE) {
		pr_err("Invalid action: %d\n", action);
		return -EINVAL;
	}

	cdev = &cpu_hot_cdevs[cpu];

	spin_lock_irqsave(&cdev->vote_lock, flags);

	old_bitmap = cdev->vote_bitmap;

	if (action == VOTE_ONLINE)
		new_bitmap = old_bitmap | (1 << voter);
	else
		new_bitmap = old_bitmap & ~(1 << voter);

	if (new_bitmap == old_bitmap) {
		spin_unlock_irqrestore(&cdev->vote_lock, flags);
		return 0;
	}

	cdev->vote_bitmap = new_bitmap;
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	cdev->last_vote_time = get_current_time_sec();
#endif

	spin_unlock_irqrestore(&cdev->vote_lock, flags);

	pr_debug("CPU%d: voter %s(%d) changed vote: 0x%x -> 0x%x (action: %s)\n",
		cpu, voter_names[voter], voter, old_bitmap, new_bitmap,
		action == VOTE_ONLINE ? "online" : "offline");

	trace_cpu_hotplug_vote(voter, cpu, action ? VOTE_ONLINE : VOTE_OFFLINE,
		current->pid, current->comm);

	queue_delayed_work(cpu_hotplug_wq, &cdev->exec_work, 0);

	return 0;
}
EXPORT_SYMBOL_GPL(cpu_hotplug_vote);

int cpu_hotplug_get_vote_status(unsigned int cpu, unsigned int *vote_bitmap)
{
	struct cpu_hot_cdev *cdev;
	unsigned long flags;

	if (cpu >= nr_cpu_ids || !cpu_possible(cpu))
		return -EINVAL;

	if (!vote_bitmap)
		return -EINVAL;

	cdev = &cpu_hot_cdevs[cpu];

	spin_lock_irqsave(&cdev->vote_lock, flags);
	*vote_bitmap = cdev->vote_bitmap;
	spin_unlock_irqrestore(&cdev->vote_lock, flags);

	return 0;
}
EXPORT_SYMBOL_GPL(cpu_hotplug_get_vote_status);

int cpu_hotplug_get_cpu_status(unsigned int cpu)
{
	if (cpu >= nr_cpu_ids || !cpu_possible(cpu))
		return -EINVAL;

	return cpu_online(cpu) ? 1 : 0;
}
EXPORT_SYMBOL_GPL(cpu_hotplug_get_cpu_status);

static int
cpu_hotplug_vote_pm_callback(struct notifier_block *nb,
			unsigned long action, void *ptr)
{
	unsigned int cpu;

	switch (action) {
	case PM_SUSPEND_PREPARE:
	case PM_HIBERNATION_PREPARE:
		pm_hotplug_disabled = true;
		break;

	case PM_POST_SUSPEND:
	case PM_POST_HIBERNATION:
		pm_hotplug_disabled = false;
		for_each_possible_cpu(cpu) {
			struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];

			if (!cdev->sr_pending)
				continue;

			cdev->sr_pending = false;
			queue_delayed_work(cpu_hotplug_wq, &cdev->exec_work,
				   msecs_to_jiffies(RETRY_DELAY_MS));
		}
		break;

	default:
		return NOTIFY_DONE;
	}

	return NOTIFY_OK;
}

static int __init cpu_hotplug_vote_init(void)
{
	int ret;
	unsigned int cpu;

	pr_info("CPU Hotplug Vote Module Initializing\n");

	cpu_hot_cdevs = kcalloc(nr_cpu_ids, sizeof(struct cpu_hot_cdev), GFP_KERNEL);
	if (!cpu_hot_cdevs)
		return -ENOMEM;

	cpu_hotplug_wq = alloc_workqueue("cpu_hotplug_wq",
					WQ_HIGHPRI | WQ_UNBOUND | WQ_FREEZABLE, 0);
	if (!cpu_hotplug_wq) {
		pr_err("Failed to create workqueue cpu_hotplug_wq\n");
		ret = -ENOMEM;
		goto err_free;
	}

	for_each_possible_cpu(cpu) {
		struct cpu_hot_cdev *cdev = &cpu_hot_cdevs[cpu];

		cdev->cpu_id = cpu;
		cdev->vote_bitmap = (1 << MAX_VOTERS) - 1;
		cdev->cpu_cur_state = cpu_online(cpu) ? true : false;
		cdev->sr_pending = false;
		spin_lock_init(&cdev->vote_lock);
		INIT_DELAYED_WORK(&cdev->exec_work, cpu_hot_execute_work);
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
		cdev->online_count = 0;
		cdev->offline_count = 0;
		cdev->fail_count = 0;
		cdev->last_online_time = 0;
		cdev->last_offline_time = 0;
		cdev->last_attempt_time = 0;
		cdev->last_vote_time = 0;
#endif
	}

	ret = cpu_hotplug_sysfs_init();
	if (ret)
		goto err_wq;

	ret = cpu_hotplug_debug_init();
	if (ret)
		goto err_sysfs;

#if IS_ENABLED(CONFIG_XRING_IDLE_WA)
	idle_wa_init();
#endif
	pm_notifier(cpu_hotplug_vote_pm_callback, 0);

	pr_info("CPU Hotplug Vote Module Initialized (max CPUs: %d, voters: %d)\n",
		nr_cpu_ids, MAX_VOTERS);
	pr_info("Vote logic: CPU online only when all voters (thermal,bcl,kernel,user) vote 1\n");
	pr_info("Default: All voters vote 1, all CPUs online\n");

	return 0;

err_sysfs:
	cpu_hotplug_sysfs_exit();
err_wq:
	destroy_workqueue(cpu_hotplug_wq);
err_free:
	kfree(cpu_hot_cdevs);
	return ret;
}

module_init(cpu_hotplug_vote_init);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("Shaobo Zheng <zhengshaobo1@xiaomi.com>");
MODULE_DESCRIPTION("Xring CPU Hotplug Vote Module");
MODULE_IMPORT_NS("IDLE_INJECT");
