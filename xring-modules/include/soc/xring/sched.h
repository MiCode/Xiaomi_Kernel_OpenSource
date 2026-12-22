/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#ifndef _LINUX_XR_SCHED_H
#define _LINUX_XR_SCHED_H

#include <linux/version.h>
#include <linux/sched/cputime.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include "../../../kernel/sched/sched.h"
#include <soc/xring/qos_inherit.h>
#include <soc/xring/qos_sched.h>
#include <soc/xring/sched_walt.h>

enum {
	PINGPONG_THERM = 0,
};

#if (IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)))
struct vip_task {
	int prio;
	int orig_prio;
	struct list_head entry;
#if IS_ENABLED(CONFIG_XRING_VIP_BANDWIDTH) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	u64 exec_start;
#endif
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	u32 orig_nice;
	u32 orig_runtime;
#endif
};
#endif

struct xr_mutex {
	/*
	 * Number of vip thread in this mutex's
	 * waiter_list
	 */
	atomic_long_t cnt;
};

#define ITER_MAX_DEPTH	3

struct xr_task_struct {
#if IS_ENABLED(CONFIG_XRING_SCHED_WALT) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	/*
	 * wts must be the first member
	 * of xr_task_struct
	 */
	struct walt_task_struct wts;
#endif
#if IS_ENABLED(CONFIG_XRING_CME) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	s8 smpri;
#endif
#if IS_ENABLED(CONFIG_XRING_MPAM) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	u16 mpam_partid;
	u8 mpam_qi_enabled;
#endif
#if IS_ENABLED(CONFIG_XRING_QOS_INHERIT) || IS_ENABLED(CONFIG_OS_CPU_QOS_INHERIT) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	pid_t binder_client;
	u32 uaddr2_saved;
	void *blocked_on_queue;
	pid_t blocked_owner;
	/*
	 * This flag indicate this vip task is
	 * waiting a mutex or a rwsem
	 */
	u8 blocked;
	/*
	 * This indicate which type lock this task is blocked on,
	 * binder, mutex, rwsem, percpu-rwsem or futex
	 */
	u8 blocked_type;
	u8 blocked_inited;
	u8 iter_depth;
	unsigned long iter_ptrs[ITER_MAX_DEPTH];
	spinlock_t blocked_lock;
	struct qi_struct *qi;
#endif
#if IS_ENABLED(CONFIG_XRING_QOS_SCHED) || IS_ENABLED(CONFIG_OS_CPU_QOS_SCHED) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct qs_struct qs;
#endif

#if IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct vip_task			vip;
#endif

#if IS_ENABLED(CONFIG_PMT) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct pmt_info		*pmt_info;
#endif
	/* Reserved for other modules */
#if IS_ENABLED(CONFIG_XRING_MM_EVENT) || (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	unsigned long mem_alloc_cost;
#endif
};

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#define xrts_to_ts(xrts) ({ \
		void *__mptr = (void *)(xrts); \
		((struct task_struct *)(__mptr - \
			offsetof(struct task_struct, android_vendor_data1))); })
#else
#define xrts_to_ts(xrts) ({ \
	void *__mptr = (void *)(xrts); \
	(u64 *)xrts == &vendor_data_pad[0] ? &init_task :\
	((struct task_struct *)(__mptr - \
		sizeof(struct task_struct))); })
#endif

#ifdef CONFIG_UCLAMP_TASK
static inline bool uclamp_boosted(struct task_struct *p)
{
	return uclamp_eff_value(p, UCLAMP_MIN) > 0;
}
#else
static inline bool uclamp_boosted(struct task_struct *p)
{
	return false;
}
#endif

#ifdef CONFIG_UCLAMP_TASK_GROUP
static inline bool uclamp_latency_sensitive(struct task_struct *p)
{
	struct cgroup_subsys_state *css = task_css(p, cpu_cgrp_id);
	struct task_group *tg;

	if (!css)
		return false;

	tg = container_of(css, struct task_group, css);
	return tg->latency_sensitive;
}
#else
static inline bool uclamp_latency_sensitive(struct task_struct *p)
{
	return false;
}
#endif

static inline struct xr_mutex *mutex_to_xr(struct mutex *lock)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	return (struct xr_mutex *)lock->android_oem_data1;
#else
	return (struct xr_mutex *)(&lock->android_oem_data1);
#endif
}

#if IS_ENABLED(CONFIG_XRING_TASK_PP)
extern void set_pingpong_flag(int type);
extern void clear_pingpong_flag(int type);
extern int get_pingpong_flag(void);
#else /* CONFIG_XRING_TASK_PP */
static inline void set_pingpong_flag(int type) { }
static inline void clear_pingpong_flag(int type) { }
static inline int get_pingpong_flag(void) { return 0; }
#endif /* CONFIG_XRING_TASK_PP */

#endif /* _LINUX_XR_SCHED_H */
