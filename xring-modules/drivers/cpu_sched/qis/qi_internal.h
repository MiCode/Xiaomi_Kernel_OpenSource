/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __QIS_QOS_INTERNAL_H__
#define __QIS_QOS_INTERNAL_H__

#include <linux/list.h>
#include <linux/sched.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/sched/task.h>
#include <linux/sched/clock.h>
#include <soc/xring/qos_inherit.h>
#include <soc/xring/sched.h>


#if IS_ENABLED(CONFIG_XRING_QIS_V1)
struct task_conf_t {
	u32 qos;
	pid_t pid;
};
#elif IS_ENABLED(CONFIG_XRING_QIS_V2)
struct task_conf_t {
	u32 value;
	pid_t pid;
};

struct task_event_t {
	pid_t pid;
	u32 event;
	u32 fence_fd;
};
#endif
#endif
