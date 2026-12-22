/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#ifndef _CPU_HOTPLUG_VOTE_H
#define _CPU_HOTPLUG_VOTE_H

#include <linux/types.h>

enum cpu_voter {
	VOTER_THERMAL = 0,   /* bit0: thermal */
	VOTER_BCL,           /* bit1: bcl */
	VOTER_KERNEL,        /* bit2: kernel */
	VOTER_USER,          /* bit3: user(perfflinger) */
	VOTER_IDLE_WA,       /* bit4: BCPU idle workaround */
	MAX_VOTERS
};

enum vote_action {
	VOTE_OFFLINE = 0,
	VOTE_ONLINE  = 1,
};

int cpu_hotplug_vote(enum cpu_voter voter, unsigned int cpu, enum vote_action action);
int cpu_hotplug_get_vote_status(unsigned int cpu, unsigned int *vote_bitmap);
int cpu_hotplug_get_cpu_status(unsigned int cpu);

#if IS_ENABLED(CONFIG_XRING_IDLE_WA)
extern void idle_wa_init(void);
extern void idle_wa_trigger(int cpu, bool halt);
extern bool is_idle_wa_triggered(cpumask_t *mask);
extern void idle_wa_sync_work(int cpu);
#else
static inline bool is_idle_wa_triggered(cpumask_t *mask) { return false; }
#endif

#endif /* _CPU_HOTPLUG_VOTE_H */
