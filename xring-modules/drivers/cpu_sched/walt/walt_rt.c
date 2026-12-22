// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "walt-rt: " fmt

#include <trace/hooks/sched.h>

#include "walt.h"
#include "trace.h"

static DEFINE_PER_CPU(cpumask_var_t, walt_local_cpu_mask);
DEFINE_PER_CPU(struct rt_demote_stat, rt_demote_stat) = {
	.arrival_ts = 0,
	.demote_task = -1,
	.throttle_task = NULL,
};
static bool long_running_rt_task_trace_rgstrd;

static void long_running_rt_task_work_func(struct work_struct *work)
{
	struct task_struct *p;
	int cpu;
	pid_t pid;
	struct rt_demote_stat *rds;
	struct sched_attr attr = {
		.size		= sizeof(attr),
		.sched_policy	= SCHED_RR,
		/* p->prio = 98 */
		.sched_priority	= 1,
	};

	for_each_possible_cpu(cpu) {
		rds = &per_cpu(rt_demote_stat, cpu);
		pid = rds->demote_task;
		if (pid == -1)
			continue;

		rcu_read_lock();
		p = find_process_by_pid(pid);
		if (!p) {
			rcu_read_unlock();
			continue;
		}
		get_task_struct(p);
		rcu_read_unlock();

		if ((p->policy != SCHED_RR) || (p->rt_priority != 1))
			sched_setattr_nocheck(p, &attr);

		put_task_struct(p);
		rds->demote_task = -1;
	}
}
static DECLARE_WORK(long_running_rt_work, long_running_rt_task_work_func);

static void rt_task_arrival_marker(void *unused, bool preempt,
	struct task_struct *prev, struct task_struct *next,
	unsigned int prev_state)
{
	unsigned int cpu = raw_smp_processor_id();
	struct rq *rq = cpu_rq(cpu);
	struct rt_demote_stat *rds = &per_cpu(rt_demote_stat, cpu);

	/* RT task scheduled in: resume or start tracking */
	if (rt_task(next) && next != rq->stop) {
		/* New RT task, start fresh tracking */
		if (rds->throttle_task != next || rds->arrival_ts == 0)
			rds->arrival_ts = rq_clock_task(rq);

		/*
		 * RT task returning from fair server preemption,
		 * preserve arrival_ts.
		 */
		rds->throttle_task = NULL;
		return;
	}

	/*
	 * RT task switched out due to fair server preemption,
	 * keep arrival_ts so long-running detection continues.
	 */
	if (rt_task(prev) && walt_fair_task(next) &&
		(prev_state == TASK_RUNNING)) {
		rds->throttle_task = prev;
		return;
	}

	/*
	 * While fair server is running CFS tasks after preempting RT,
	 * preserve the tracking state so the RT task's arrival_ts
	 * survives until it resumes.
	 */
	if (walt_fair_task(prev) && walt_fair_task(next) &&
		rds->throttle_task)
		return;

	/* Normal switch out or non-RT task in: reset everything */
	rds->arrival_ts = 0;
	rds->throttle_task = NULL;
}

static void demote_long_running_rt_task(struct task_struct *p)
{
	struct rt_demote_stat *rds = this_cpu_ptr(&rt_demote_stat);

	/* No need to demote kernel threads */
	if (p->flags & PF_KTHREAD)
		return;

	/* No need to demote a demoted RT task */
	if ((p->policy == SCHED_RR) && (p->rt_priority == 1))
		return;


	/* Wait last demote in this cpu finished */
	if (rds->demote_task != -1)
		return;

	rds->demote_task = p->pid;
	queue_work(system_unbound_wq, &long_running_rt_work);
}

static void long_running_rt_task_notifier(void *unused, struct rq *rq)
{
	struct task_struct *curr = rq->curr;
	unsigned int cpu = raw_smp_processor_id();
	struct rt_demote_stat *rds = &per_cpu(rt_demote_stat, cpu);
	u64 delta = 0;
	u64 thres;

	if (!sysctl_sched_long_running_rt_task_ms)
		return;

	if (!rds->arrival_ts)
		return;

	if (!rt_task(curr)) {
		/*
		 * It is possible that the scheduling policy for the current
		 * task might get changed after task arrival time stamp is
		 * noted during sched_switch of RT task. To avoid such false
		 * positives, reset arrival time stamp.
		 */
		if (rq->rt.rt_nr_running == 0) {
			rds->arrival_ts = 0;
			rds->throttle_task = NULL;
		}
		return;
	}

	/*
	 * Since we are called from the main tick, rq clock task must have
	 * been updated very recently. Use it directly, instead of
	 * update_rq_clock_task() to avoid warnings.
	 */
	delta = rq->clock_task - rds->arrival_ts;
	thres = (u64)sysctl_sched_long_running_rt_task_ms * MSEC_TO_NSEC;
	if (delta > thres) {
		printk_deferred("WALT-DEBUG: RT task %s (%d) runtime > %llu now=%llu task arrival time=%llu runtime=%llu\n",
				curr->comm, curr->pid, thres,
				rq->clock_task, rds->arrival_ts, delta);

		demote_long_running_rt_task(curr);
		rds->arrival_ts = rq->clock_task;
		rds->throttle_task = NULL;
	}
}

int sched_long_running_rt_task_ms_handler(const struct ctl_table *table, int write,
				       void *buffer, size_t *lenp,
				       loff_t *ppos)
{
	int ret;
	static DEFINE_MUTEX(mutex);

	mutex_lock(&mutex);

	ret = proc_douintvec_minmax(table, write, buffer, lenp, ppos);

	if (write && !long_running_rt_task_trace_rgstrd) {
		register_trace_sched_switch(rt_task_arrival_marker, NULL);
		register_trace_android_vh_scheduler_tick(long_running_rt_task_notifier, NULL);
		long_running_rt_task_trace_rgstrd = true;
	}

	mutex_unlock(&mutex);

	return ret;
}

// MIUI ADD: Performance_BoostFramework
static bool is_prefer_cluster_task(struct task_struct *task)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *)task->group_leader->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(task->group_leader);
#endif

	if (wts->prefer_cluster_index == -1)
		return false;
	else
		return true;
}

static void is_prefer_cluster_boost(struct task_struct *task, int *order_index, int *end_index)
{
	struct walt_task_struct *wts;
	unsigned long tutil = task_util(task);
	bool need_boost = tutil > sysctl_sched_prefer_cluster_boost_thres;
	int8_t cluster_index = 0;

	if (!need_boost || !is_prefer_cluster_task(task))
		return;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	wts = (struct walt_task_struct *)task->group_leader->android_vendor_data1;
#else
	wts = (struct walt_task_struct *)android_task_vendor_data(task->group_leader);
#endif
	cluster_index = wts->prefer_cluster_index;
	*order_index = cluster_index >> 4;
	*end_index = cluster_index & 0xF;
}
// END Performance_BoostFramework

static void walt_rt_energy_aware_wake_cpu(struct task_struct *task, struct cpumask *lowest_mask,
					  int ret, int *best_cpu)
{
	cpumask_t prefer_cpus;
	int cpu;
	unsigned long util, best_cpu_util = ULONG_MAX;
	unsigned long best_cpu_util_cum = ULONG_MAX;
	unsigned long util_cum;
	unsigned long tutil = task_util(task);
	unsigned int best_idle_exit_latency = UINT_MAX;
	unsigned int cpu_idle_exit_latency = UINT_MAX;
	bool best_sleep_enough = false;
	s64 best_wakeup_time = -1;
	bool boost_on_big = rt_boost_on_big();
	int cluster;
	int best_prefer_cpu = -1;
	// MIUI ADD: Performance_BoostFramework
	bool is_rtg = task_in_related_thread_group(task);
	// END Performance_BoostFramework
	int order_index = (boost_on_big && num_sched_clusters > 1) ? 1 : 0;
	int end_index = 0;
	bool best_cpu_lt = true;
	int best_vip_prio = INT_MAX;

	if (unlikely(walt_disabled))
		return;

	if (!ret)
		return; /* No targets found */

	rcu_read_lock();

	xr_get_group_prefer_cpus(task, &prefer_cpus);
	if (cpumask_full(&prefer_cpus))
		cpumask_clear(&prefer_cpus);

	// MIUI ADD: Performance_BoostFramework
	if (is_rtg && sched_boost_type == CONSERVATIVE_BOOST) {
		order_index = max(0, num_sched_clusters - 2);
		end_index = max(0, num_sched_clusters - 3);
	} else {
		is_prefer_cluster_boost(task, &order_index, &end_index);
	}
	// END Performance_BoostFramework

	if (num_sched_clusters > 3 && order_index == 0)
		end_index = 1;

	for (cluster = 0; cluster < num_sched_clusters; cluster++) {
		int waiting_cpu = false;

		for_each_cpu_and(cpu, lowest_mask, &cpu_array[order_index][cluster]) {
			bool lt;
			s64 this_wakeup_time;
			s64 this_sleep_time;
			bool this_sleep_enough;
			int vip_prio;
			struct rq *rq = cpu_rq(cpu);
			struct task_struct *curr = READ_ONCE(rq->curr);

			trace_sched_cpu_util(cpu, lowest_mask);

			if (!cpu_active(cpu))
				continue;

			if (cpu_halted(cpu))
				continue;

			/* Prefer CPU with lowest vip priority */
			vip_prio = vip_cpu_hprio(cpu);
			if (vip_prio > best_vip_prio)
				continue;

			if (best_prefer_cpu < 0 &&
			    cpumask_test_cpu(cpu, &prefer_cpus))
				best_prefer_cpu = cpu;

			if (sched_cpu_high_irqload(cpu))
				continue;

			if (__cpu_overutilized(cpu, tutil))
				continue;

			/* Honor the tracked task */
			if (curr && walt_task_tracked(curr) >= 0)
				continue;

			util = cpu_util(cpu);

			/* Prefer the CPU not running the low latency task. */
			lt = walt_nr_rtg_high_prio(cpu);

			/*
			 * Skip if this CPU is running a low latency task, while the
			 * candidate is not.
			 */
			if (lt && !best_cpu_lt)
				continue;

			/* Choose the one with lower utilization. */
			if (util > best_cpu_util)
				continue;

			/*
			 * For the waking CPUs
			 * 1. choose the previous CPU waited for it
			 * 2. do not schedule on the CPUs waiting for other events
			 * 3. if all the CPUs are waiting for events, schedule it
			 *    on the furtest
			 */
			this_wakeup_time = walt_get_wakeup_time(cpu);
			if (this_wakeup_time > 0) {
				if ((cpumask_test_cpu(cpu, &rt_cpu_mask) || walt_task_tracked(task)) &&
				    available_idle_cpu(cpu) &&
				    cpu == task_cpu(task)) {
					*best_cpu = cpu;
					waiting_cpu = true;
					break;
				}

				if (*best_cpu != -1 && cpu != task_cpu(task)) {
					if (best_wakeup_time < 0)
						continue;

					if (best_wakeup_time > 0 &&
					    this_wakeup_time < best_wakeup_time)
						continue;
				}
			}

			/*
			 * But if they're are same in performance, prefer the previous CPU.
			 * That is
			 * 1. running the same type of tasks (both low latency, or both not)
			 * 2. equal in utilization
			 * 3. equal in idle exit latency
			 */
			cpu_idle_exit_latency = walt_get_idle_exit_latency(cpu_rq(cpu)) * NSEC_PER_USEC;
			if (best_cpu_lt == lt &&
			    util == best_cpu_util &&
			    best_idle_exit_latency == cpu_idle_exit_latency &&
			    *best_cpu == task_cpu(task))
				continue;

			/*
			 * For the idle CPUs, prefer the one of
			 * 1. the shallowest idle state
			 * 2. the longest sleep time
			 * 3. the least cumulative window demand
			 */
			if (available_idle_cpu(cpu)) {
				/* Intends to find the shallowest CPU */
				if (best_idle_exit_latency < cpu_idle_exit_latency)
					continue;

				this_sleep_time = walt_get_sleep_time(cpu);
				this_sleep_enough = this_sleep_time > cpu_idle_exit_latency;

				/*
				 * Best CPU has slept long enough to prevent the latency
				 * from the sleep process.
				 */
				if (best_idle_exit_latency == cpu_idle_exit_latency &&
				    best_sleep_enough && !this_sleep_enough)
					continue;

				/*
				 * This CPU is not waiting for events, and the latency
				 * is not worse
				 */
				if (best_wakeup_time > 0 && this_wakeup_time < 0)
					goto new_candidate;

				util_cum = cpu_util_cum(cpu);
				if (best_idle_exit_latency == cpu_idle_exit_latency &&
				    best_sleep_enough == this_sleep_enough &&
				    best_cpu_util_cum <= util_cum)
					continue;

				best_idle_exit_latency = cpu_idle_exit_latency;
				best_sleep_enough = this_sleep_enough;
				best_cpu_util_cum = util_cum;
			}

new_candidate:
			best_cpu_util = util;
			*best_cpu = cpu;
			best_cpu_lt = lt;
			best_wakeup_time = this_wakeup_time;
			best_vip_prio = vip_prio;

			if (cpumask_test_cpu(cpu, &prefer_cpus))
				best_prefer_cpu = cpu;
		}

		if (*best_cpu != -1 && best_vip_prio == 0 && waiting_cpu)
			break;

		if (cluster < end_index) {
			if (*best_cpu == -1 || !available_idle_cpu(*best_cpu))
				continue;
		}

		if (*best_cpu != -1 && best_vip_prio == 0 &&
		    (*best_cpu == best_prefer_cpu || cpumask_empty(&prefer_cpus)))
			break;
	}

	rcu_read_unlock();
	if (best_prefer_cpu != -1)
		*best_cpu = best_prefer_cpu;
}

#ifdef CONFIG_UCLAMP_TASK
static inline bool walt_rt_task_fits_capacity(struct task_struct *p, int cpu)
{
	unsigned int min_cap;
	unsigned int max_cap;
	unsigned int cpu_cap;

	min_cap = uclamp_eff_value(p, UCLAMP_MIN);
	max_cap = uclamp_eff_value(p, UCLAMP_MAX);

	cpu_cap = arch_scale_cpu_capacity(cpu);

	if (!xr_is_task_prefer_cpu(p, cpu) &&
	    arch_scale_cpu_capacity(cpu) < xr_get_group_prefer_util(p))
		return false;

	return cpu_cap >= min(min_cap, max_cap);
}
#else
static inline bool walt_rt_task_fits_capacity(struct task_struct *p, int cpu)
{
	return true;
}
#endif

/*
 * walt specific should_honor_rt_sync (see rt.c).  this will honor
 * the sync flag regardless of whether the current waker is cfs or rt
 */
static inline bool walt_should_honor_rt_sync(struct rq *rq, struct task_struct *p,
					     bool sync)
{
	return sync &&
		p->prio <= rq->rt.highest_prio.next &&
		rq->rt.rt_nr_running <= 2;
}

enum rt_fastpaths {
	NONE = 0,
	NON_WAKEUP,
	SYNC_WAKEUP,
	CLUSTER_PACKING_FASTPATH,
};

// MIUI ADD: Performance_BoostFramework
static bool should_skip_sync_wakeup(struct task_struct *task, int this_cpu)
{
	struct task_struct *curr;
	bool is_rtg = task_in_related_thread_group(task);

	curr = cpu_rq(this_cpu)->curr;

	if (!curr)
		return false;

	if (is_rtg && curr->pid == curr->tgid && !strncmp(task->comm, "InputDispatcher", TASK_COMM_LEN))
		return true;

	return false;
}
// END Performance_BoostFramework

static void walt_select_task_rq_rt(void *unused, struct task_struct *task, int cpu,
					int sd_flag, int wake_flags, int *new_cpu)
{
	struct task_struct *curr;
	struct rq *rq, *this_cpu_rq;
	bool softirqs_busy;
	bool sync = !!(wake_flags & WF_SYNC);
	int ret, target = -1, this_cpu;
	struct cpumask *lowest_mask = NULL;
	struct cpumask rtg_mask;
	int packing_cpu = -1;
	int fastpath = NONE;
	struct walt_task_struct *wts;

	if (unlikely(walt_disabled))
		return;

	/* For anything but wake ups, just return the task_cpu */
	if (sd_flag != SD_BALANCE_WAKE && sd_flag != SD_BALANCE_FORK) {
		fastpath = NON_WAKEUP;
		goto out;
	}

	walt_trace_rt_arrival(task, wake_flags);

	this_cpu = raw_smp_processor_id();
	this_cpu_rq = cpu_rq(this_cpu);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	wts = (struct walt_task_struct *)task->android_vendor_data1;
#else
	wts = (struct walt_task_struct *)android_task_vendor_data(task);
#endif

	/*
	 * Respect the sync flag as long as the task can run on this CPU.
	 */
	if (sysctl_sched_rt_sync_hint_enable && cpu_active(this_cpu) && !cpu_halted(this_cpu) &&
		cpumask_test_cpu(this_cpu, task->cpus_ptr) &&
		// MIUI ADD: Performance_BoostFramework
		walt_should_honor_rt_sync(this_cpu_rq, task, sync) &&
		!should_skip_sync_wakeup(task, this_cpu)) {
		// END Performance_BoostFramework
		fastpath = SYNC_WAKEUP;
		*new_cpu = this_cpu;
		goto out;
	}

	*new_cpu = cpu; /* previous CPU as back up */
	rq = cpu_rq(cpu);

	rcu_read_lock();
	curr = READ_ONCE(rq->curr); /* unlocked access */

	/*
	 * If the current task on @p's runqueue is a softirq task,
	 * it may run without preemption for a time that is
	 * ill-suited for a waiting RT task. Therefore, try to
	 * wake this RT task on another runqueue.
	 *
	 * Otherwise, just let it ride on the affined RQ and the
	 * post-schedule router will push the preempted task away
	 *
	 * This test is optimistic, if we get it wrong the load-balancer
	 * will have to sort it out.
	 *
	 * We take into account the capacity of the CPU to ensure it fits the
	 * requirement of the task - which is only important on heterogeneous
	 * systems like big.LITTLE.
	 */
	softirqs_busy = cpu_busy_with_softirqs(cpu);

	lowest_mask = this_cpu_cpumask_var_ptr(walt_local_cpu_mask);

	/*
	 * If we're on asym system ensure we consider the different capacities
	 * of the CPUs when searching for the lowest_mask.
	 */
	ret = cpupri_find_fitness(&task_rq(task)->rd->cpupri, task, task,
				lowest_mask, walt_rt_task_fits_capacity);

	packing_cpu = walt_find_and_choose_cluster_packing_cpu(0, task);
	if (packing_cpu >= 0 && !cpu_busy_with_softirqs(packing_cpu)) {
		fastpath = CLUSTER_PACKING_FASTPATH;
		*new_cpu = packing_cpu;
		goto unlock;
	}

	walt_rt_energy_aware_wake_cpu(task, lowest_mask, ret, &target);

	/*
	 * If cpu is non-preemptible, prefer remote cpu
	 * even if it's running a higher-prio task.
	 * Otherwise: Don't bother moving it if the destination CPU is
	 * not running a lower priority task.
	 */
	if (target != -1 &&
	    (softirqs_busy || task->prio < cpu_rq(target)->rt.highest_prio.curr))
		*new_cpu = target;

	/* if backup or chosen cpu is halted, pick something else */
	if (cpu_halted(*new_cpu)) {
		cpumask_t non_halted;

		xr_get_group_prefer_cpus(task, &non_halted);
		cpumask_andnot(&non_halted, &non_halted, cpu_halt_mask);
		target = cpumask_first_and(&non_halted, task->cpus_ptr);
		if (target < nr_cpu_ids) {
			*new_cpu = target;
			goto unlock;
		}

		/* choose the lowest-order, unhalted, allowed CPU */
		cpumask_andnot(&non_halted, task->cpus_ptr, cpu_halt_mask);
		target = cpumask_first(&non_halted);
		if (target < nr_cpu_ids)
			*new_cpu = target;
	}
unlock:
	rcu_read_unlock();
out:
	if (trace_sched_select_task_rt_enabled())
		xr_get_group_prefer_cpus(task, &rtg_mask);

	cpumask_clear_cpu(*new_cpu, &rt_cpu_mask);

	trace_sched_select_task_rt(task, wake_flags, fastpath, *new_cpu, lowest_mask, &rtg_mask);
}

static void walt_rt_find_lowest_rq(void *unused, struct task_struct *sched_ctx,
				   struct task_struct *exec_ctx, struct cpumask *lowest_mask,
				   int ret, int *best_cpu)
{
	int packing_cpu = -1;
	int fastpath = 0;
	struct walt_task_struct *wts;

	if (unlikely(walt_disabled))
		return;

	ret = cpupri_find_fitness(&task_rq(sched_ctx)->rd->cpupri, sched_ctx, sched_ctx,
				  lowest_mask, walt_rt_task_fits_capacity);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	wts = (struct walt_task_struct *)sched_ctx->android_vendor_data1;
#else
	wts = (struct walt_task_struct *)android_task_vendor_data(sched_ctx);
#endif

	packing_cpu = walt_find_and_choose_cluster_packing_cpu(0, sched_ctx);
	if (packing_cpu >= 0 && !cpu_busy_with_softirqs(packing_cpu)) {
		*best_cpu = packing_cpu;
		fastpath = CLUSTER_PACKING_FASTPATH;
		goto out;
	}

	walt_rt_energy_aware_wake_cpu(sched_ctx, lowest_mask, ret, best_cpu);

	/*
	 * Walt was not able to find a non-halted best cpu. Ensure that
	 * find_lowest_rq doesn't use a halted cpu going forward, but
	 * does a best effort itself to find a good CPU.
	 */
	if (*best_cpu == -1)
		cpumask_andnot(lowest_mask, lowest_mask, cpu_halt_mask);
out:
	trace_sched_rt_find_lowest_rq(sched_ctx, fastpath, *best_cpu, lowest_mask);
}

int walt_rt_find_best_cpu(struct task_struct *task)
{
	int best_cpu = -1;
	struct cpumask *lowest_mask =
		this_cpu_cpumask_var_ptr(walt_local_cpu_mask);

	walt_rt_find_lowest_rq(NULL, task, task, lowest_mask, 0, &best_cpu);
	return best_cpu;
}

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
static void android_should_honor_rt_sync(void *unused, struct rq *rq,
	struct task_struct *p, bool sync, bool *honor)
{
	*honor = !!sysctl_sched_rt_sync_hint_enable;
}
#endif

void walt_rt_init(void)
{
	unsigned int i = 0;

	for_each_possible_cpu(i) {
		if (!(zalloc_cpumask_var_node(&per_cpu(walt_local_cpu_mask, i),
					GFP_KERNEL, cpu_to_node(i)))) {
			pr_err("walt_local_cpu_mask alloc failed for cpu%d\n", i);
			return;
		}
	}

	register_trace_android_rvh_select_task_rq_rt(walt_select_task_rq_rt, NULL);
	register_trace_android_rvh_find_lowest_rq(walt_rt_find_lowest_rq, NULL);
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	register_trace_android_rvh_should_honor_rt_sync(android_should_honor_rt_sync, NULL);
#endif
}
