// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "Walt ed-task: " fmt

#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/sched/rt.h>
#include "walt.h"
#include "trace.h"

static inline bool is_ed_task_wait(struct task_struct *p,
				   struct walt_rq *wrq,
				   struct walt_related_thread_group *grp)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *)p->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
#endif
	u64 thres = grp ? grp->xr_ed_wait_thres : wrq->ed_wait_thres;

	if (thres && wts->xr_runnable_sum >= thres) {
		trace_xr_ed_wait_task(p, grp ? grp->id : 0, wts->xr_runnable_sum, thres,
					wts->last_wake_ts, wts->last_enqueued_ts);
		return true;
	}

	return false;
}

static inline bool is_ed_task_run(struct task_struct *p,
				  struct walt_rq *wrq,
				  struct walt_related_thread_group *grp,
				  u64 wallclock)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *)p->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
#endif
	u64 delta = wallclock - max(wts->last_wake_ts, wts->last_enqueued_ts);
	u64 thres = 0;

	if (is_new_task(p))
		thres = grp ? grp->xr_ed_first_run_thres : wrq->ed_first_run_thres;
	else
		thres = grp ? grp->xr_ed_run_thres : wrq->ed_run_thres;

	if (thres && delta >= thres) {
		trace_xr_ed_run_task(p, grp ? grp->id : 0, wallclock, delta, thres,
			wts->last_wake_ts, wts->last_enqueued_ts);
		return true;
	}

	return false;
}

/* make sure the rq lock is held */
bool is_ed_task(struct task_struct *p,
		struct walt_rq *wrq,
		u64 wallclock)
{
	struct walt_related_thread_group *grp = NULL;
	bool ret = false;

	rcu_read_lock();
	grp = task_related_thread_group(p);
	if (is_ed_task_wait(p, wrq, grp) || is_ed_task_run(p, wrq, grp, wallclock))
		ret = true;

	rcu_read_unlock();

	return ret;
}

bool is_ed_task_present(struct rq *rq, u64 wallclock, struct task_struct *deq_task)
{
	struct task_struct *p = NULL;
	int loop_max = 10;
	struct walt_rq *wrq = &per_cpu(walt_rq, cpu_of(rq));
	struct rt_rq *rt_rq = &rq->rt;
	int idx = 0;
	struct list_head *queue;
	struct sched_rt_entity *rt_se;

	wrq->ed_task = NULL;

	if (!is_ed_enabled() || (!cfs_rq_nr_runnable(rq) && !rq->rt.rt_nr_running))
		return false;

	for_each_set_bit(idx, rt_rq->active.bitmap, MAX_RT_PRIO) {
		queue = rt_rq->active.queue + idx;
		list_for_each_entry(rt_se, queue, run_list) {
			p = container_of(rt_se, struct task_struct, rt);

			if (p == deq_task)
				continue;

			if (is_ed_task(p, wrq, wallclock)) {
				wrq->ed_task = p;
				return true;
			}
			--loop_max;
		}
	}

	list_for_each_entry(p, &rq->cfs_tasks, se.group_node) {
		if (!loop_max)
			break;

		if (p == deq_task)
			continue;

		if (is_ed_task(p, wrq, wallclock)) {
			wrq->ed_task = p;
			return true;
		}

		--loop_max;
	}

	return false;
}

void sched_stat_wait(void *unused, struct task_struct *p, u64 delta)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *)p->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
#endif

	if (unlikely(walt_disabled))
		return;

	/*
	 * Avoid some sched_stat bugs introduced by
	 * sched/fair: Improve the accuracy of sched_stat_wait statistics
	 * commit b9c88f752268383beff0d56e50d52b8ae62a02f8
	 */
	if (delta <= wts->last_wake_ts)
		wts->xr_runnable_sum += delta;
}
