/* SPDX-License-Identifier: GPL-2.0 */
/*
 * task_track.h - Per-task running time tracking interface
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#ifndef TASK_TRACK_H
#define TASK_TRACK_H

#include <linux/kconfig.h>

#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)

/* process-level enum only */
enum task_cpu_overuse_duration {
	TASK_CPU_OVERUSE_SHORT_PROCESS  = 2,
	TASK_CPU_OVERUSE_LONG_PROCESS   = 3,
};

void task_track_scheduler_tick(void *data, struct rq *rq);
void task_track_free_task(void *unused, struct task_struct *tsk);
int task_track_init(void);
void task_track_exit(void);

#else

static inline void task_track_scheduler_tick(void *data, struct rq *rq) {}
static inline void task_track_free_task(void *unused,
					struct task_struct *tsk) {}
static inline int task_track_init(void) { return 0; }
static inline void task_track_exit(void) {}

#endif

#endif /* TASK_TRACK_H */
