/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __EADVFS_H__
#define __EADVFS_H__

#include <linux/cpufreq.h>

int eadvfs_init(void);
void eadvfs_exit(void);
void eadvfs_update(struct cpufreq_policy *policy, unsigned int target_freq);
void eadvfs_idle_enter(unsigned int cpu);
void eadvfs_idle_exit(unsigned int cpu);

#endif
