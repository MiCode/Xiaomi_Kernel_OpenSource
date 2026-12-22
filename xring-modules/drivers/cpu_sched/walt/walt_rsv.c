// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <trace/hooks/sched.h>

#include "walt.h"
#include "trace.h"

#define NUM_HIST	8

struct history {
	int idx;
	ktime_t last_event;
	ktime_t next_event;
	unsigned int data[NUM_HIST];
};

static struct history task_hist[MAX_TRACKERS];
static DEFINE_PER_CPU(struct history, cpu_hist);


static unsigned int get_typical_interval(struct history *hist)
{
	s64 value, min_thresh = -1, max_thresh = UINT_MAX;
	unsigned int max, min, divisor;
	u64 avg, variance, avg_sq;
	int i;

again:
	/* Compute the average and variance of past intervals. */
	max = 0;
	min = UINT_MAX;
	avg = 0;
	variance = 0;
	divisor = 0;
	for (i = 0; i < NUM_HIST; i++) {
		value = hist->data[i];
		/*
		 * Discard the samples outside the interval between the min and
		 * max thresholds.
		 */
		if (value <= min_thresh || value >= max_thresh)
			continue;

		divisor++;

		avg += value;
		variance += value * value;

		if (value > max)
			max = value;

		if (value < min)
			min = value;
	}

	if (!max)
		return UINT_MAX;

	do_div(avg, divisor);
	do_div(variance, divisor);

	avg_sq = avg * avg;
	variance -= avg_sq;

	/*
	 * The typical interval is obtained when standard deviation is
	 * small (stddev <= 20 us, variance <= 400 us^2) or standard
	 * deviation is small compared to the average interval (avg >
	 * 6*stddev, avg^2 > 36*variance). The average is smaller than
	 * UINT_MAX aka U32_MAX, so computing its square does not
	 * overflow a u64. We simply reject this candidate average if
	 * the standard deviation is greater than 715 s (which is
	 * rather unlikely).
	 *
	 * Use this result only if there is no timer to wake us up sooner.
	 */
	if (likely(variance <= U64_MAX/36)) {
		if ((avg_sq > variance * 36 && divisor * 4 >= NUM_HIST * 3) ||
		    variance <= 400)
			return avg;
	}

	if (divisor * 4 <= NUM_HIST * 3) {
		if (divisor * 2 > NUM_HIST)
			return max;

		return UINT_MAX;
	}

	/* Update the thresholds for the next round. */
	if (avg - min > max - avg)
		min_thresh = min;
	else
		max_thresh = max;

	goto again;
}

static void update_history(struct history *hist, unsigned int val)
{
	ktime_t now = ktime_get();

	hist->last_event = now;
	hist->data[hist->idx] = val;
	hist->idx++;
	if (hist->idx >= NUM_HIST)
		hist->idx = 0;

	unsigned int avg_itvl = get_typical_interval(hist);

	if (avg_itvl != UINT_MAX)
		hist->next_event = ktime_add(hist->last_event, avg_itvl * NSEC_PER_USEC);
}

void walt_trace_fair_arrival(struct task_struct *p, int wake_flags)
{
	ktime_t this_arrival, interval;
	struct history *hist;
	int idx;

	idx = walt_task_tracked(p);
	if (idx < 0)
		return;

	if (!(wake_flags & (WF_TTWU | WF_FORK)))
		return;

	this_arrival = ktime_get();
	hist = &task_hist[idx];

	interval = ktime_sub(this_arrival, hist->last_event);
	update_history(hist, ktime_to_us(interval));

	trace_task_next_arrival(task_cpu(p), task_pid_nr(p), interval, hist->next_event);
}

void walt_trace_rt_arrival(struct task_struct *p, int wake_flags)
{
	ktime_t this_arrival, interval;
	struct history *hist;
	int idx;

	idx = walt_task_tracked(p);
	if (idx < 0 && !sysctl_rsv_track_rt)
		return;

	if (!(wake_flags & (WF_TTWU | WF_FORK)))
		return;

	this_arrival = ktime_get();

	if (idx > 0) {
		hist = &task_hist[idx];

		interval = ktime_sub(this_arrival, hist->last_event);
		update_history(hist, ktime_to_us(interval));

		trace_task_next_arrival(task_cpu(p), task_pid_nr(p), interval, hist->next_event);
	}

	if (sysctl_rsv_track_rt) {
		int cpu = task_cpu(p);

		hist = &per_cpu(cpu_hist, cpu);

		interval = ktime_sub(this_arrival, hist->last_event);
		update_history(hist, ktime_to_us(interval));

		trace_task_next_arrival(cpu, -1, interval, hist->next_event);
	}
}

ktime_t walt_get_next_arrival_cpu(int cpu, ktime_t now)
{
	ktime_t next_arrival = KTIME_MAX;
	struct history *hist;
	bool has_rt = false;

	for (int idx = 0; idx < MAX_TRACKERS; idx++) {
		unsigned int pid = sysctl_rsv_task[idx];

		if (!pid)
			break;

		rcu_read_lock();

		struct task_struct *p = find_task_by_vpid(pid);

		if (p) {
			hist = &task_hist[idx];
			if (cpu == task_cpu(p)) {
				if (hist->next_event > now && hist->next_event < next_arrival) {
					next_arrival = hist->next_event;

					if (task_has_rt_policy(p))
						has_rt = true;
				}
			}
		}
		rcu_read_unlock();
	}

	if (sysctl_rsv_track_rt) {
		hist = &per_cpu(cpu_hist, cpu);
		if (hist->next_event > now && hist->next_event < next_arrival) {
			next_arrival = hist->next_event;
			has_rt = true;
		}
	}

	if (has_rt)
		cpumask_set_cpu(cpu, &rt_cpu_mask);
	else
		cpumask_clear_cpu(cpu, &rt_cpu_mask);

	trace_task_next_arrival(cpu, -2, now, next_arrival);

	return next_arrival != KTIME_MAX ? next_arrival : now;
}
EXPORT_SYMBOL_GPL(walt_get_next_arrival_cpu);
