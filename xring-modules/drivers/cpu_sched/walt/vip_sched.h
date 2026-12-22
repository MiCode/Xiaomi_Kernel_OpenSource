/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef _VIP_SCHED_H
#define _VIP_SCHED_H

#include <soc/xring/sched.h>

#define VPRI_MAX	(10)
#define VPRI_MIN	(0)

#define	VIP_BALANCE_KICK	(1)

enum vip_preempt_type {
	VIP_PREEMPT_NONE = 0,
	/* Normal task was preempted by vip task */
	VIP_PREEMPT_OTHER,
	/* Low prio vip task was preempted by
	 * high prio vip task, or vip task was
	 * preempted by rt/dl task
	 */
	VIP_PREEMPT_VIP,
};

struct vb_env {
	int src_cpu, dst_cpu;
	struct rq *src_rq, *dst_rq;
	struct vip_rq *src_vrq, *dst_vrq;
	struct task_struct *task;
};

#if IS_ENABLED(CONFIG_XRING_VIP_BANDWIDTH)
struct vip_bandwidth {
	ktime_t period;
	struct hrtimer timer;
};
#endif

struct vip_rq {
	int cpu;
	int h_prio; /* highest prio */
	int nr_running;
	bool sync_waiting;
	enum vip_preempt_type vip_preempt;
	struct list_head vip_list;
#if IS_ENABLED(CONFIG_XRING_VIP_BANDWIDTH)
	/* vip bandwidth */
	u64 runtime;
	int throttled;
	u64 throttled_clk;
#endif
	/* vip balance */
	bool doing_balance;
	call_single_data_t csd;
	atomic_t kick_flags;
	u64 last_grace_ts;
};

extern int vip_sched_init(void);
extern void vip_init_task(struct task_struct *p);
extern void vip_init_rq(int cpu);
extern void vip_sched_enqueue_task_fair(struct rq *rq,
		struct task_struct *p, int flags);
extern void vip_sched_dequeue_task_fair(struct rq *rq,
		struct task_struct *p, int flags);
extern void vip_sched_select_task_rq_fair(struct task_struct *p,
		int prev_cpu, int sd_flag, int wake_flags, int *target_cpu);
extern void vip_sched_replace_next_task_fair(struct rq *rq,
		struct task_struct **p, struct task_struct *prev);
extern void vip_sched_check_preempt_wakeup(struct rq *rq,
		struct task_struct *p, bool *preempt, bool *nopreempt,
		int wake_flags, struct sched_entity *se, struct sched_entity *pse);
extern void vip_sched_schedule(struct task_struct *prev,
		struct task_struct *next, struct rq *rq);
extern void vip_sched_scheduler_tick(struct rq *rq);
extern int vip_sched_newidle_balance(struct rq *rq);
extern int set_vip_prio(struct task_struct *p, int prio, bool set_orig);
extern int find_vip_preempt_cpu(const cpumask_t *mask);

#if IS_ENABLED(CONFIG_XRING_SCHED_VIP)
static inline struct task_struct *vip_to_task(struct vip_task *vip)
{
	struct xr_task_struct *tmp = container_of(vip, struct xr_task_struct, vip);
	struct task_struct *p = xrts_to_ts(tmp);

	return p;
}

static inline struct vip_task *task_to_vip(struct task_struct *p)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct xr_task_struct *tmp = (struct xr_task_struct *)p->android_vendor_data1;
#else
	struct xr_task_struct *tmp = (struct xr_task_struct *)android_task_vendor_data(p);
#endif
	struct vip_task *vip = &tmp->vip;

	return vip;
}

static inline struct task_struct *find_process_by_pid(pid_t pid)
{
	return pid ? find_task_by_vpid(pid) : current;
}

extern bool is_vip_task(struct task_struct *p);
extern int set_vip_prio_locked(struct task_struct *p, int prio, bool set_orig);
extern bool is_vip_cpu(int cpu);
extern int vip_cpu_hprio(int cpu);
#else
static inline bool is_vip_task(struct task_struct *p) { return false; }
static inline int set_vip_prio_locked(struct task_struct *p, int prio,
		bool set_orig) { return 0; }
static inline bool is_vip_cpu(int cpu) { return false; }
static inline int vip_cpu_hprio(int cpu) { return 0; }
#endif

#endif /* _VIP_SCHED_H */
