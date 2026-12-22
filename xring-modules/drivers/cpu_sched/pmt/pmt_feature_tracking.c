// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#include <linux/sched.h>
#include <linux/cpumask.h>
#include <linux/topology.h>
#include <linux/sched/task.h>
#include <linux/sched/cputime.h>
#include <kernel/sched/sched.h>
#include <soc/xring/securelib/securec.h>
#include "pmt_feature.h"

#define CREATE_TRACE_POINTS
#include <trace_pmt.h>
#undef CREATE_TRACE_POINTS

EXPORT_TRACEPOINT_SYMBOL_GPL(pmt_calc_task_pmu_delta);

#define PMT_SCALE_VALUE	1024

DECLARE_STATIC_KEY_FALSE(sched_pmt);

static inline u64 walt_ktime_clock(void)
{
	return ktime_get_ns();
}

static inline u64 pmt_event_count_sub(u64 curr, u64 prev)
{
	if (curr < prev) { /* ovewrflow */
		u64 tmp = PMT_EVENT_OVERFLOW - prev;

		return curr + tmp;
	} else {
		return curr - prev;
	}
}

static inline void pmt_calc_delta(struct task_struct *p,
				    struct pmt_event_count *prev,
				    struct pmt_event_count *curr,
				    struct pmt_event_count *delta)
{
	int index, event_id;
	int *pevents = pmt_perf_pinned_events();
	int *fevents = pmt_perf_flexible_events();

	for_each_pmt_pevents(index, pevents) {
		event_id = pevents[index];
		delta->pcount.data[index] = pmt_event_count_sub(curr->pcount.data[index],
								  prev->pcount.data[index]);
		trace_pmt_calc_task_pmu_delta(p, event_id, prev->pcount.data[index],
						curr->pcount.data[index], delta->pcount.data[index]);
	}

	for_each_pmt_fevents(index, fevents) {
		event_id = fevents[index];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			continue;
		delta->fcount.data[index] = pmt_event_count_sub(curr->fcount.data[index],
								  prev->fcount.data[index]);
		trace_pmt_calc_task_pmu_delta(p, event_id, prev->fcount.data[index],
						curr->fcount.data[index], delta->fcount.data[index]);
	}
}

static inline u64 pmt_data_of_pevent(struct pmt_event_pcount *counter, int event_id)
{
	int index;
	int *events = pmt_perf_pinned_events();

	for_each_pmt_pevents(index, events) {
		if (event_id == events[index])
			return counter->data[index];
	}

	return 0;
}

static inline void pmt_count_split(struct pmt_event_pcount *orig,
				     u64 ratio, struct pmt_event_pcount *prev)
{
	int *events = pmt_perf_pinned_events();
	int index;

	for_each_pmt_pevents(index, events) {
		prev->data[index] = orig->data[index] * PMT_SCALE_VALUE / ratio;
		orig->data[index] = orig->data[index] - prev->data[index];
	}
}

static inline void pmt_count_merge(struct pmt_event_pcount *count,
		       struct pmt_event_pcount *merge)
{
	int *events = pmt_perf_pinned_events();
	int index;

	for_each_pmt_pevents(index, events)
		count->data[index] += merge->data[index];
}

static inline void pmt_count_assign(struct pmt_event_pcount *count,
				      struct pmt_event_pcount *assign)
{
	int *events = pmt_perf_pinned_events();
	int index;

	for_each_pmt_pevents(index, events)
		count->data[index] = assign->data[index];
}

static DEFINE_PER_CPU(struct pmt_event_count, prev_pmt_event_count);
static DEFINE_PER_CPU(struct pmt_event_count, curr_pmt_event_count);
static DEFINE_PER_CPU(u64, pmt_last_update_time);
static DEFINE_PER_CPU(u64, pmt_print_count);

static inline struct pmt_event_count *pmt_read_prev(int cpu)
{
	return &per_cpu(prev_pmt_event_count, cpu);
}

static inline struct pmt_event_count *pmt_read_curr(int cpu)
{
	struct pmt_event_count *curr = &per_cpu(curr_pmt_event_count, cpu);

	pmt_perf_read_events(cpu, curr->pcount.data, curr->fcount.data);
	return curr;
}

static inline void pmt_clear_count(struct pmt_event_pcount *count)
{
	(void)memset_s(count, sizeof(*count), 0, sizeof(*count));
}

void clear_cpu_pmt_count(int cpu)
{
	struct pmt_event_count *curr = &per_cpu(curr_pmt_event_count, cpu);
	struct pmt_event_count *prev = &per_cpu(prev_pmt_event_count, cpu);

	pmt_clear_count(&curr->pcount);
	pmt_clear_count(&prev->pcount);
}

#ifdef CONFIG_PMT_TASK_PERF
void clear_task_pmt_count(struct task_struct *p)
{
	if (p == NULL || !TASK_PMT_INFO(p))
		return;
	pmt_clear_count(&TASK_PMT_INFO(p)->prev.pcount);
	pmt_clear_count(&TASK_PMT_INFO(p)->curr.pcount);
}
#endif

#ifdef CONFIG_PMT_COUNTER_WINDOW
static void pmt_clear_count_window(pmt_counter_window *window)
{
	int smt, win;

	for (smt = 0; smt < NR_SMT_MODE; smt++) {
		for (win = 0; win < NR_PMT_WINDOW; win++)
			pmt_clear_count(pmt_window_counter(window, smt, win));

		window->queue[smt].rear = 0;
		window->queue[smt].size = 1;
		window->queue[smt].last_delta = 0;
	}
}

struct pmt_event_pcount *pmt_active_counter(struct pmt_counter_queue *queue,
						enum pmt_window_policy policy)
{
	unsigned int index, nr_buffer;
	struct pmt_event_pcount *counter = NULL;
	struct pmt_event_pcount *buffer = NULL;

	counter = &queue->counter;
	(void)memset_s(counter, sizeof(*counter), 0, sizeof(*counter));

	switch (policy) {
	case WINDOW_POLICY_LATEST: /* using latest buffer: maybe non-full */
		nr_buffer = 1;
		break;
	case WINDOW_POLICY_RECENT: /* using recent buffer: the last two buffers */
		nr_buffer = 2;
		break;
	case WINDOW_POLICY_AVERAGE: /* using average buffer: sum of all buffers in use */
		nr_buffer = queue->size;
		break;
	default:
		nr_buffer = 0;
		pr_err("window policy invalid\n");
	}

	if (nr_buffer > queue->size)
		nr_buffer = queue->size;

	index = queue->rear;
	while (nr_buffer-- > 0) {
		buffer = &queue->buffer[index];
		pmt_count_merge(counter, buffer);
		index = (index + NR_PMT_WINDOW - 1) % NR_PMT_WINDOW;
	}

	return counter;
}

static void pmt_save_count_window(struct pmt_info *info,
				    struct pmt_event_pcount *delta,
				    u64 delta_exec, enum smt_mode smt)
{
	struct pmt_counter_queue *queue = NULL;
	unsigned int rear;
	u64 last_delta, window_size;
	struct pmt_event_pcount *curr_counter = NULL;

	queue = &info->window.queue[smt];
	rear = queue->rear;
	last_delta = queue->last_delta;

	curr_counter = &queue->buffer[rear];

	/* Should invalid another window ? */
	if (info->last_mode != smt) {
		info->curr_delta = delta_exec;
		info->last_mode = smt;
	} else {
		info->curr_delta += delta_exec;
	}
	if (info->curr_delta >= sysctl_pmt_invalid_interval_ns)
		info->valid[next_smt_mode(smt)] = false;

	window_size = sysctl_pmt_counter_window_size[smt];
	if (last_delta + delta_exec < window_size) {
		/* Merged into last buffer */
		pmt_count_merge(curr_counter, delta);
		queue->last_delta += delta_exec;
	} else {
		/* Split data into different buffers */
		u64 ratio, remain;
		struct pmt_event_pcount prev;

		remain = window_size - last_delta;
		while (delta_exec > remain) {
			ratio = delta_exec * PMT_SCALE_VALUE / remain;
			pmt_count_split(delta, ratio, &prev);
			pmt_count_merge(curr_counter, &prev);

			rear = (rear + 1) % NR_PMT_WINDOW;
			curr_counter = &queue->buffer[rear];
			(void)memset_s(curr_counter, sizeof(*curr_counter), 0, sizeof(*curr_counter));

			if (queue->size < NR_PMT_WINDOW)
				queue->size++;
			delta_exec -= remain;
			remain = window_size;
		}
		queue->rear = rear;
		queue->last_delta = delta_exec;
		pmt_count_merge(curr_counter, delta);
	}
}

#else

static inline void pmt_clear_count_window(pmt_counter_window *window)
{
	pmt_clear_count(pmt_active_counter(window));
}

static inline void pmt_save_count_window(struct pmt_info *info,
					   struct pmt_event_pcount *delta,
					   u64 delta_exec, enum smt_mode smt)
{
	struct pmt_event_pcount *counter = pmt_active_counter(&info->window);

	pmt_count_assign(counter, delta);
}
#endif

int pmt_fork(struct task_struct *p)
{
	struct pmt_info *info = NULL;

	if (p == NULL)
		return -EINVAL;

	info = kzalloc(sizeof(*info), GFP_KERNEL);
	if (info == NULL) {
		TASK_PMT_INFO(p) = NULL;
		return -ENOMEM;
	}

	info->new_task = true;
	info->last_mode = NR_SMT_MODE;
	pmt_clear_count_window(&info->window);

	TASK_PMT_INFO(p) = info;
	return 0;
}

void pmt_free(struct task_struct *p)
{
	if (p == NULL)
		return;

	if (TASK_PMT_INFO(p)) {
		kfree(TASK_PMT_INFO(p));
		TASK_PMT_INFO(p) = NULL;
	}
}

static void print_pmt_delta(struct task_struct *p, u64 delta_exec,
			      struct pmt_event_count *delta,
			      unsigned long flags, u64 total_inst)
{
	int ret = 0;
	int event_id, index;
	static char output[1024] = { 0 };
	int *pevents = pmt_perf_pinned_events();
	int *fevents = pmt_perf_flexible_events();
	u64 *pcount = &per_cpu(pmt_print_count, smp_processor_id());

	for_each_pmt_pevents(index, pevents) {
		event_id = pevents[index];
		ret += sprintf_s(output + ret, sizeof(output) - ret,
				" event_id=0x%x delta=%llu",
				event_id, delta->pcount.data[index]);
		if (ret <= 0)
			goto out;
	}

	for_each_pmt_fevents(index, fevents) {
		event_id = fevents[index];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			continue;

		ret += sprintf_s(output + ret, sizeof(output) - ret,
				" event_id=0x%x delta=%llu",
				event_id, delta->fcount.data[index]);
		if (ret <= 0)
			goto out;
	}

out:
	trace_printk("pmu_delta[%lu]: comm=%s pid=%d delta_exec=%llu %s total_inst=%llu cnt=%llu\n",
		     flags & ~(PMT_RESET_MT_INFO | PMT_PREV_MODE),
		     p->comm, p->pid, delta_exec, output, total_inst, (*pcount)++);
}

static void __pmt_account_task(struct task_struct *p,
				 unsigned int cpu,
				 struct pmt_event_count *delta,
				 unsigned long flags)
{
	struct pmt_info *info = TASK_PMT_INFO(p);
	u64 *pmt_update_time = NULL;
	u64 *task_update_time = NULL;
	u64 delta_exec;
	struct rq *rq;
	u64 now;
	enum smt_mode smt = ST_MODE;

	if (info == NULL || is_idle_task(p))
		return;

	rq = cpu_rq(cpu);
	now = rq_clock_task(rq);

#ifdef CONFIG_SCHED_CORE
	if (sched_core_enabled(rq))
		smt = flags & PMT_PREV_MODE ?
			rq->core->core_prev_mode : get_smt_mode(cpu, true);
#endif

	pmt_update_time = &per_cpu(pmt_last_update_time, cpu);
	task_update_time = &info->last_update_time;
	if (now < *task_update_time) {
		*task_update_time = *pmt_update_time = now;
		if (pmt_data_of_pevent(&delta->pcount, CYCLES))
			trace_printk("now %llu < *task_update_time %llu\n", now, *task_update_time);
		return;
	}

	/*
	 *	SWITCH_OUT              OTHER_PRCOESS   SWITCH_IN               SWITCH_OUT
	 *	task_last_update_time   ......          pmt_last_update_time  now
	 */
	delta_exec = now - *pmt_update_time;

	/* update last pmt update time */
	*task_update_time = now;
	*pmt_update_time = now;

	/* ignore invalid PMU data */
	if (delta_exec == 0 || pmt_data_of_pevent(&delta->pcount, CYCLES) == 0)
		goto out;

	info->total_inst += pmt_data_of_pevent(&delta->pcount, INST_RETIRED);
	print_pmt_delta(p, delta_exec, delta, flags, info->total_inst);

out:
	if (!sched_core_enabled(rq))
		return;

	if (!fair_policy(p->policy))
		return;

	if (smt < ST_MODE || smt > SMT_MODE)
		return;

	pmt_save_count_window(info, &delta->pcount, delta_exec, smt);
	if (!info->valid[smt])
		info->valid[smt] = true;

#ifdef CONFIG_SCHED_CORE
	if ((flags & PMT_RESET_MT_INFO) && (rq->core->core_next_mode == SMT_MODE)) {
#ifdef CONFIG_PMT_COUNTER_WINDOW
		struct pmt_counter_queue *queue = &info->window.queue[SMT_MODE];
		(void)memset_s(queue, sizeof(*queue), 0, sizeof(*queue));
		queue->size = 1;
#endif
		rq->core->core_start_time = now;
		info->valid[SMT_MODE] = false;
	}
#endif
}

#ifdef CONFIG_MIPS_LOAD_TRACKING
static void pmt_account_mips(struct task_struct *prev_task,
			       struct task_struct *next_task,
			       unsigned int cpu,
			       struct pmt_event_count *delta,
			       unsigned long flags)
{
	u64 now;
	u64 prev_inst, prev_cycle;
	struct rq *rq = cpu_rq(cpu);

	now = walt_ktime_clock();

	if (!is_idle_task(prev_task)) {
		prev_inst = pmt_data_of_pevent(&delta->pcount, INST_RETIRED);
		prev_cycle = pmt_data_of_pevent(&delta->pcount, CYCLES);
		pmt_update_task_tmipsd(prev_task, cpu,  prev_inst, prev_cycle, flags);
		pmt_update_rq_rmipsd(rq, &delta->pcount, flags);
	}
	update_mips_window(next_task, rq, now, flags);
}
#endif

__read_mostly unsigned int mips_task_enable;
void pmt_account_task(struct task_struct *prev_task, struct task_struct *next_task,
			int cpu, unsigned long flags)
{
	struct pmt_event_count delta;
	struct pmt_event_count next_delta;
	struct pmt_event_count *prev = NULL;
	struct pmt_event_count *curr = NULL;

	if (!static_branch_likely(&sched_pmt) || prev_task == NULL || next_task == NULL)
		return;

#ifdef CONFIG_MIPS_LOAD_TRACKING
	if ((!mips_task_enable) && flags != PMT_TASK_TICK) {
		if (walt_ktime_clock() - cpu_rq(cpu)->rmipsd.mips_window_start < mips_window_size)
			return;
	}
#endif

	if (!cpumask_test_cpu(cpu, &sysctl_pmt_cpumask))
		return;

	/* update pmt_event_count */
	prev = pmt_read_prev(cpu);
	curr = pmt_read_curr(cpu);
	//trace_printk("flags[0x%lx]\n", flags);
	pmt_calc_delta(prev_task, prev, curr, &delta);
	(void)memset_s(&next_delta, sizeof(next_delta), 0, sizeof(next_delta));
	*prev = *curr;

#ifdef CONFIG_MIPS_LOAD_TRACKING
	pmt_account_mips(prev_task, next_task, cpu, &delta, flags);
#endif

	/* calculate pmt */
	if (prev_task == next_task) {
		__pmt_account_task(prev_task, cpu, &delta, flags);
	} else {
		__pmt_account_task(prev_task, cpu, &delta, PMT_PREV_MODE | PMT_TASK_SWITCH);
		__pmt_account_task(next_task, cpu, &next_delta, PMT_RESET_MT_INFO | PMT_TASK_SWITCH);
	}
}

#ifdef CONFIG_PMT_TASK_PERF
static inline struct pmt_event_count *pmt_task_read_prev(struct task_struct *p)
{
	return &TASK_PMT_INFO(p)->prev;
}

static inline struct pmt_event_count *pmt_task_read_curr(struct task_struct *p)
{
	struct pmt_event_count *curr = &TASK_PMT_INFO(p)->curr;

	pmt_perf_task_read_events(p, curr->pcount.data, curr->fcount.data, PMT_PEVENT_NUM, PMT_FEVENT_NUM);

	return curr;
}

static void __pmt_task_event(struct task_struct *p, struct pmt_event_count *delta,
			unsigned long flags)
{
	struct pmt_info *info = TASK_PMT_INFO(p);
	u64 delta_exec, now;

	if (info == NULL || !fair_policy(p->policy) || is_idle_task(p))
		return;

	now = walt_ktime_clock();
	delta_exec = now - info->last_update_time_task;
	info->last_update_time_task = now;
	info->total_inst_task += pmt_data_of_pevent(&delta->pcount, INST_RETIRED);
	print_pmt_delta(p, delta_exec, delta, flags, info->total_inst_task);
}

void pmt_task_event(struct task_struct *p, unsigned long flags)
{
	struct pmt_event_count delta;
	struct pmt_event_count *prev = NULL;
	struct pmt_event_count *curr = NULL;

	if (!static_branch_likely(&sched_pmt) || p == NULL)
		return;
	/* update pmt_event_count */
	prev = pmt_task_read_prev(p);
	curr = pmt_task_read_curr(p);
	pmt_calc_delta(p, prev, curr, &delta);
	*prev = *curr;
	__pmt_task_event(p, &delta, flags);
}

#endif
