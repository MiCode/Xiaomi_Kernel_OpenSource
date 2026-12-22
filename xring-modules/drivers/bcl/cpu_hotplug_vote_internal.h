/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#ifndef _CPU_HOTPLUG_VOTE_INTERNAL_H
#define _CPU_HOTPLUG_VOTE_INTERNAL_H

#include <linux/device.h>
#include <linux/cpu.h>
#include <linux/workqueue.h>
#include <linux/spinlock.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include "cpu_hotplug_vote.h"

struct cpu_hot_cdev {
	int cpu_id;
	unsigned int vote_bitmap;
	bool cpu_cur_state;
	bool sr_pending;
	struct delayed_work exec_work;
	spinlock_t vote_lock;
#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
	/* statistical information */
	unsigned long online_count;
	unsigned long offline_count;
	unsigned long fail_count;
	unsigned long last_online_time;
	unsigned long last_offline_time;
	unsigned long last_attempt_time;
	unsigned long last_vote_time;
#endif
};

extern struct cpu_hot_cdev *cpu_hot_cdevs;
extern struct mutex cpu_hot_lock;
extern struct class *bcl_class;
extern struct device *cpu_hotplug_dev;
extern const char *voter_names[MAX_VOTERS];

unsigned long get_current_time_sec(void);

int cpu_hotplug_sysfs_init(void);
void cpu_hotplug_sysfs_exit(void);

int cpu_hotplug_get_stats(unsigned int cpu, unsigned long *online_count,
			 unsigned long *offline_count, unsigned long *fail_count,
			 unsigned long *last_online_time, unsigned long *last_offline_time);

int cpu_hotplug_reset_stats(unsigned int cpu);
void cpu_hotplug_print_stats(unsigned int cpu);

#ifdef CONFIG_XRING_CPU_HOTPLUG_VOTE_DEBUG
int cpu_hotplug_debug_init(void);
void cpu_hotplug_debug_exit(void);
#else
static inline int cpu_hotplug_debug_init(void) { return 0; }
static inline void cpu_hotplug_debug_exit(void) {}
#endif

#endif /* _CPU_HOTPLUG_VOTE_INTERNAL_H */
