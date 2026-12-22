// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/cpufreq.h>

#include "cpufreq_xres.h"
#define CREATE_TRACE_POINTS
#include "xres_trace.h"
#undef CREATE_TRACE_POINTS


#define NL_RATIO    75

static DEFINE_PER_CPU(struct xrgov_cpu, xrgov_cpu);
static DEFINE_PER_CPU(struct xrgov_tunables *, cached_tunables);

/************************ Governor internals ***********************/
static unsigned int default_target_loads[] = {DEFAULT_TARGET_LOAD};
static unsigned int default_above_hispeed_delay[] = {DEFAULT_RATE_LIMIT_US};
static unsigned int default_min_sample_time[] = {DEFAULT_RATE_LIMIT_US};
static struct kthread_worker xres_worker;

static inline unsigned int util_to_freq(struct xrgov_cpu *xg_cpu, unsigned int util)
{
	return mult_frac((unsigned long)xg_cpu->xg_policy->policy->cpuinfo.max_freq, util,
			 arch_scale_cpu_capacity(xg_cpu->cpu));
}

static inline unsigned int freq_to_util(struct xrgov_cpu *xg_cpu, unsigned int freq)
{
	return mult_frac((unsigned long)freq, arch_scale_cpu_capacity(xg_cpu->cpu),
			 xg_cpu->xg_policy->policy->cpuinfo.max_freq);
}

static bool xrgov_should_update_freq(struct xrgov_policy *xg_policy, u64 time)
{
	s64 delta_ns;

	if (unlikely(xg_policy->limits_changed)) {
		xg_policy->limits_changed = false;
		xg_policy->need_freq_update = true;
		return true;
	}

	delta_ns = time - xg_policy->last_freq_update_time;

	return delta_ns >= xg_policy->freq_update_delay_ns;
}

static unsigned int freq_to_targetload(struct xrgov_tunables *tunables,
				       unsigned int freq)
{
	unsigned long flags;
	unsigned int ret;
	int i;

	spin_lock_irqsave(&tunables->target_loads_lock, flags);

	for (i = 0; i < tunables->ntarget_loads - 1 &&
	     freq >= tunables->target_loads[i + 1]; i += 2)
		;

	ret = tunables->target_loads[i];
	spin_unlock_irqrestore(&tunables->target_loads_lock, flags);

	return ret;
}

/*
 * If increasing frequencies never map to a lower target load then
 * choose_freq() will find the minimum frequency that does not exceed its
 * target load given the current load.
 */
static unsigned int choose_freq(struct xrgov_policy *xg_policy,
				unsigned int loadadjfreq)
{
	struct cpufreq_policy *policy = xg_policy->policy;
	struct cpufreq_frequency_table *freq_table = policy->freq_table;
	unsigned int prevfreq;
	unsigned int freqmin = 0;
	unsigned int freqmax = UINT_MAX;
	unsigned int tl;
	unsigned int freq = policy->cur;
	int index;

	do {
		prevfreq = freq;
		tl = freq_to_targetload(xg_policy->tunables, freq);
		if (tl == 0)
			break;
		/*
		 * Find the lowest frequency where the computed load is less
		 * than or equal to the target load.
		 */
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		index = cpufreq_frequency_table_target(policy, loadadjfreq / tl,
				    CPUFREQ_RELATION_L);
#else
		index = cpufreq_frequency_table_target(policy, loadadjfreq / tl,
					 policy->min, policy->max, CPUFREQ_RELATION_L);
#endif
		freq = freq_table[index].frequency;

		if (freq > prevfreq) {
			/* The previous frequency is too low */
			freqmin = prevfreq;

			if (freq < freqmax)
				continue;

			/* Find highest frequency that is less than freqmax */
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
			index = cpufreq_frequency_table_target(policy,
				    freqmax - 1, CPUFREQ_RELATION_H);
#else
			index = cpufreq_frequency_table_target(policy, freqmax - 1,
						 policy->min, policy->max, CPUFREQ_RELATION_H);
#endif

			freq = freq_table[index].frequency;

			if (freq == freqmin) {
				/*
				 * The first frequency below freqmax has already
				 * been found to be too low. freqmax is the
				 * lowest speed we found that is fast enough.
				 */
				freq = freqmax;
				break;
			}
		} else if (freq < prevfreq) {
			/* The previous frequency is high enough. */
			freqmax = prevfreq;

			if (freq > freqmin)
				continue;

			/* Find lowest frequency that is higher than freqmin */
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
			index = cpufreq_frequency_table_target(policy,
				    freqmin + 1, CPUFREQ_RELATION_L);
#else
			index = cpufreq_frequency_table_target(policy, freqmin + 1,
						 policy->min, policy->max, CPUFREQ_RELATION_L);
#endif

			freq = freq_table[index].frequency;

			/*
			 * If freqmax is the first frequency above
			 * freqmin then we have already found that
			 * this speed is fast enough.
			 */
			if (freq == freqmax)
				break;
		}
		/* If same frequency chosen as previous then done. */
	} while (freq != prevfreq);

	return freq;
}

static unsigned int xres_resolve_freq(struct cpufreq_policy *policy,
				      unsigned int raw_freq)
{
	unsigned int index, freq;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	index = cpufreq_frequency_table_target(policy,
		    raw_freq, CPUFREQ_RELATION_L);
#else
	index = cpufreq_frequency_table_target(policy, raw_freq,
				 policy->min, policy->max, CPUFREQ_RELATION_L);
#endif
	freq =  policy->freq_table[index].frequency;

	return freq;
}

static unsigned int xres_adaptive_freq(struct xrgov_policy *xg_policy,
				 unsigned int raw_freq, unsigned int *reason)
{
	struct xrgov_tunables *tunables = xg_policy->tunables;
	unsigned int freq = raw_freq;

	if (freq < tunables->adaptive_low_freq) {
		freq = tunables->adaptive_low_freq;
		*reason |= CPUFREQ_REASON_ADAPTIVE_LOW;
	} else if (freq < tunables->adaptive_high_freq) {
		freq = tunables->adaptive_high_freq;
		*reason |= CPUFREQ_REASON_ADAPTIVE_HIGH;
	}

	return freq;

}

static bool cpu_is_overload(struct xrgov_cpu *xg_cpu)
{
	u64 idle_sum_time, time = 0;
	u64 delta_ns;
	struct xrgov_policy *xg_policy = xg_cpu->xg_policy;

	idle_sum_time = get_cpu_idle_time(xg_cpu->cpu, &time, 0);

	if (time < xg_cpu->last_idle_update_time)
		return false;

	if (idle_sum_time > xg_cpu->last_idle_sum_time)
		xg_cpu->last_idle_update_time = time;

	xg_cpu->last_idle_sum_time = idle_sum_time;
	delta_ns = (time - xg_cpu->last_idle_update_time) * NSEC_PER_USEC;

	return delta_ns > xg_policy->overload_duration_ns;
}

static bool is_rtg_enabled(struct xrgov_policy *xg_policy)
{
	xg_policy->rtg_freq_lock = xr_is_rtg_freq_locked(xg_policy->policy->cpus);

	return (xg_policy->rtg_freq_lock && xg_policy->tunables->rtg_boost_freq);
}

static unsigned int get_boost_freq(struct xrgov_policy *xg_policy, unsigned int boost_flag)
{
	unsigned int target_freq = 0;

	if (boost_flag == 0)
		return target_freq;

	if (xg_policy->rtg_freq_lock &&
		 xg_policy->tunables->rtg_boost_freq)
		return xg_policy->tunables->rtg_boost_freq;

	if (boost_flag & WALT_CPUFREQ_HISPEED)
		target_freq = max(target_freq, xg_policy->tunables->hispeed_freq);

	if (boost_flag & WALT_CPUFREQ_BOOST_UPDATE)
		target_freq = max(target_freq, xg_policy->tunables->hispeed_freq);

	if (boost_flag & WALT_IRQ_BOOST)
		target_freq = max(target_freq, xg_policy->tunables->irq_boost_freq);

	if (boost_flag & WALT_CPUFREQ_EARLY_DET)
		target_freq = max(target_freq, xg_policy->tunables->ed_boost_freq);

	if (boost_flag & WALT_TOP_TASK_BOOST)
		target_freq = max(target_freq, xg_policy->tunables->tt_boost_freq);

	if (boost_flag & OVERLOAD_BOOST)
		target_freq = xg_policy->policy->max;

	return target_freq;
}

static void xrgov_get_util(struct xrgov_cpu *xg_cpu, bool raw)
{
	struct xrgov_policy *xg_policy = xg_cpu->xg_policy;
	unsigned long max = arch_scale_cpu_capacity(xg_cpu->cpu);

	xg_cpu->reason = 0;
	xg_cpu->max = max;
	xg_cpu->util = cpu_util_freq_walt(xg_cpu->cpu, &xg_cpu->walt_load, &xg_cpu->reason);

	trace_xresgov_cpu_util(xg_cpu->cpu, xg_cpu->util, max, xg_cpu->reason);

	if (raw) {
		if (xg_policy->tunables->fl) {
			xg_cpu->util = xg_cpu->walt_load.fl;
			xg_cpu->reason = CPUFREQ_REASON_FL;
		}
		return;
	}

	if (xg_policy->tunables->fl) {
		xg_cpu->util = xg_cpu->walt_load.fu;
		xg_cpu->reason = CPUFREQ_REASON_FL;
		return;
	}

}

static unsigned int adjust_rtg_freq(struct xrgov_policy *xg_policy,
				    unsigned int freq, unsigned int rtg_freq)
{
	if (freq <= rtg_freq)
		return rtg_freq;

	if (xg_policy->rtg_boost_time > xg_policy->update_time)
		return freq;

	/* reactive rtg lock freq and refresh boost start time */
	if (xg_policy->rtg_freq_switch) {
		xg_policy->rtg_freq_switch = false;
		xg_policy->rtg_boost_time = xg_policy->update_time;
	}

	/* during lag time always use rtg freq to avoid previous high util due to higher freq */
	if (xg_policy->update_time - xg_policy->rtg_boost_time < RTG_LOCK_LAG_TIME_NS)
		return rtg_freq;

	/* above rtg lock freq, rtg need to reactive next time */
	xg_policy->rtg_boost_time = xg_policy->update_time + (RTG_LOCK_LAG_TIME_NS >> 1);
	xg_policy->rtg_freq_switch = true;
	return freq;
}

static unsigned int get_next_freq(struct xrgov_policy *xg_policy, unsigned long util)
{
	unsigned int cpu_load = 0;
	struct cpufreq_policy *policy = xg_policy->policy;
	unsigned int freq = policy->cur;
	struct xrgov_tunables *tunables = xg_policy->tunables;
	struct xrgov_cpu *target_xg_cpu = &per_cpu(xrgov_cpu, xg_policy->driving_cpu);
	unsigned int flags = xg_policy->trigger_flags;

	cpu_load = (util * 100) / freq_to_util(target_xg_cpu, policy->cur);
	freq = choose_freq(xg_policy, cpu_load * freq);
	trace_xresgov_cpu_load(cpu_load, util, freq_to_util(target_xg_cpu, policy->cur),
			       policy->cur, freq, xg_policy->driving_cpu);

	/*should hispeed*/
	if (cpu_load > tunables->hispeed_load && (flags & WALT_CPUFREQ_ROLLOVER)) {
		target_xg_cpu->reason |= CPUFREQ_REASON_HISPEED;
		xg_policy->boost_flags |= WALT_CPUFREQ_HISPEED;
		xg_policy->hispeed_endtime_ns = xg_policy->update_time + xg_policy->boost_period;
	}

	return freq;
}

static unsigned int freq_to_above_hispeed_delay(
	struct xrgov_tunables *tunables,
	unsigned int freq)
{
	int i;
	unsigned int ret;
	unsigned long flags;

	spin_lock_irqsave(&tunables->above_hispeed_delay_lock, flags);

	for (i = 0; i < tunables->nabove_hispeed_delay - 1 &&
			freq >= tunables->above_hispeed_delay[i+1]; i += 2)
		;

	ret = tunables->above_hispeed_delay[i];
	spin_unlock_irqrestore(&tunables->above_hispeed_delay_lock, flags);

	return ret;
}

static unsigned int freq_to_min_sample_time(struct xrgov_tunables *tunables,
					    unsigned int freq)
{
	unsigned long flags;
	unsigned int ret;
	int i;

	spin_lock_irqsave(&tunables->min_sample_time_lock, flags);

	for (i = 0; i < tunables->nmin_sample_time - 1 &&
	     freq >= tunables->min_sample_time[i + 1]; i += 2)
		;

	ret = tunables->min_sample_time[i];
	spin_unlock_irqrestore(&tunables->min_sample_time_lock, flags);

	return ret;
}

static bool xrgov_up_down_rate_limit(struct xrgov_policy *xg_policy, u64 time,
				     unsigned int next_freq)
{
	s64 delta_ns;
	struct xrgov_tunables *tunables = xg_policy->tunables;
	u64 min_sample_time;
	u64 above_hispeed_delay;

	if (xg_policy->next_freq < tunables->hispeed_freq)
		return false;

	if (next_freq > xg_policy->next_freq &&
	    xg_policy->next_freq >= tunables->hispeed_freq) {
		delta_ns = time - xg_policy->last_freq_update_time;
		above_hispeed_delay = freq_to_above_hispeed_delay(xg_policy->tunables,
								 xg_policy->next_freq);
		trace_xresgov_cpu_limits_time(xg_policy->policy->cpu, time, above_hispeed_delay,
						xg_policy->last_freq_update_time, delta_ns,
						xg_policy->next_freq, next_freq);

		if (delta_ns < NSEC_PER_USEC * above_hispeed_delay)
			return true;
	}

	if (next_freq < xg_policy->next_freq &&
		xg_policy->next_freq >= tunables->hispeed_freq) {
		min_sample_time = freq_to_min_sample_time(xg_policy->tunables,
							 xg_policy->next_freq);
		delta_ns = time - xg_policy->last_freq_update_time;
		trace_xresgov_cpu_limits_time(xg_policy->policy->cpu, time, min_sample_time,
						xg_policy->last_freq_update_time, delta_ns,
						xg_policy->next_freq, next_freq);

		if (delta_ns < NSEC_PER_USEC * min_sample_time)
			return true;
	}

	return false;
}

static void __xrgov_update_next_freq(struct xrgov_policy *xg_policy, u64 time,
				   unsigned int next_freq, unsigned int cached_raw_freq)
{
	xg_policy->next_freq = next_freq;
	xg_policy->last_freq_update_time = time;
	xg_policy->cached_raw_freq = cached_raw_freq;
}

static bool xrgov_update_next_freq(struct xrgov_policy *xg_policy, u64 time,
				   unsigned int next_freq, unsigned int cached_raw_freq)
{

	if (xg_policy->need_freq_update) {
		xg_policy->need_freq_update = false;
		goto out;
	}

	if (xg_policy->next_freq == next_freq)
		return false;

	if (xg_policy->trigger_flags & WALT_RTG_BOOST)
		goto out;

	if (xrgov_up_down_rate_limit(xg_policy, time, next_freq))
		return false;
out:
	__xrgov_update_next_freq(xg_policy, time, next_freq, cached_raw_freq);

	return true;
}

static void xrgov_deferred_update(struct xrgov_policy *xg_policy)
{
	if (!xg_policy->work_in_progress) {
		xg_policy->work_in_progress = true;
		if (likely(cpu_online(raw_smp_processor_id())))
			irq_work_queue(&xg_policy->irq_work);
		else
			irq_work_queue_on(&xg_policy->irq_work, cpumask_any(cpu_online_mask));
	}
}

static void update_boost_period(struct xrgov_policy *xg_policy)
{
	if (!xg_policy->tunables->boost_period)
		xg_policy->boost_period = get_walt_window_size() - NSEC_PER_MSEC / 2;
	else
		xg_policy->boost_period = xg_policy->tunables->boost_period * NSEC_PER_USEC;
}

static void __xrgov_cpufreq_fastswitch(struct xrgov_policy *xg_policy,
					 unsigned int cpu_freq, u64 time)
{
	if (xg_policy->policy->fast_switch_enabled) {
		__xrgov_update_next_freq(xg_policy, time, cpu_freq, cpu_freq);
		cpufreq_driver_fast_switch(xg_policy->policy, xg_policy->next_freq);
	} else {
		xrgov_deferred_update(xg_policy);
	}

}

static void xrgov_iowait_apply(struct xrgov_cpu *xg_cpu, u64 time);
static void xres_next_freq_share(struct xrgov_policy *xg_policy, unsigned int fast_switch);

static bool xrgov_cpufreq_fastswitch(struct xrgov_cpu *xg_cpu, unsigned int flags, u64 time)
{
	unsigned int target_freq = 0;
	unsigned int raw_freq = 0;
	struct xrgov_policy *xg_policy = xg_cpu->xg_policy;
	struct cpufreq_policy *policy = xg_policy->policy;
	struct xrgov_tunables *tunables = xg_policy->tunables;

	xrgov_iowait_apply(xg_cpu, time);

	if (flags & NEXT_FREQ_FLAGS) {
		xres_next_freq_share(xg_policy, FAST_SWITCH_FLAG);
		return true;
	}

	if (is_rtg_enabled(xg_policy))
		return false;

	if ((flags & WALT_IO_WAIT_BOOST)) {
		if (xg_cpu->iowait_boost_freq > 0)
			raw_freq =  tunables->iowait_boost_step + policy->cur;

		if (raw_freq > tunables->iowait_upper_limit)
			raw_freq = tunables->iowait_upper_limit;

		xg_cpu->reason = CPUFREQ_REASON_IO_WAIT_BOOST;
		goto update_freq;
	}

	if ((flags & WALT_CPUFREQ_PL) && xg_policy->tunables->pl) {
		xg_cpu->util = cpu_util_freq_walt(xg_cpu->cpu, &xg_cpu->walt_load, &xg_cpu->reason);
		raw_freq = util_to_freq(xg_cpu, xg_cpu->walt_load.pl);
		if ((raw_freq - policy->cur) >= tunables->pl_step_limit) {
			raw_freq = min(raw_freq, xg_policy->tunables->pl_max_freq);
			xg_cpu->reason = CPUFREQ_REASON_PL;
			goto update_freq;
		}
	}

	return false;

update_freq:
	raw_freq = xres_adaptive_freq(xg_policy, raw_freq, &xg_cpu->reason);

	target_freq = xres_resolve_freq(policy, raw_freq);
	if (target_freq > policy->cur) {
		__xrgov_cpufreq_fastswitch(xg_cpu->xg_policy, target_freq, time);
		trace_xresgov_next_freq(policy->cpu, xg_cpu->util, xg_cpu->max, raw_freq,
					target_freq, policy, xg_policy->need_freq_update,
					 xg_cpu->cpu, xg_cpu->reason, flags, FAST_SWITCH_FLAG, 0);
	}

	return true;
}

static bool xrgov_cpufreq_boost(struct xrgov_policy *xg_policy, u64 time, struct xrgov_cpu *xg_cpu)
{
	unsigned int target_freq = 0;
	unsigned int cached_raw_freq = 0;
	struct cpufreq_policy *policy = xg_policy->policy;
	unsigned int is_rtg_boost = xg_cpu->flags & WALT_RTG_BOOST;

	if (is_rtg_boost || is_rtg_enabled(xg_policy))
		return false;

	cached_raw_freq = get_boost_freq(xg_policy, xg_policy->boost_flags);
	if (!cached_raw_freq && xg_policy->boost_freq)
		xg_cpu->flags |= WALT_CPUFREQ_UNBOOST;
	xg_policy->boost_freq = cached_raw_freq;

	if (cached_raw_freq == 0)
		return false;

	cached_raw_freq = xres_adaptive_freq(xg_policy, cached_raw_freq, &xg_cpu->reason);
	target_freq = xres_resolve_freq(xg_policy->policy, cached_raw_freq);

	trace_xresgov_next_freq(policy->cpu, xg_cpu->util, xg_cpu->max, cached_raw_freq,
				target_freq, policy, xg_policy->need_freq_update, xg_cpu->cpu,
				 CPUFREQ_REASON_BOOST, xg_policy->boost_flags, 1, 1);

	if (policy->cur < target_freq)
		__xrgov_cpufreq_fastswitch(xg_policy, target_freq, time);

	return true;
}

/**
 * xrgov_iowait_reset() - Reset the IO boost status of a CPU.
 * @xg_cpu: the xrgov data for the CPU to boost
 * @time: the update time from the caller
 * @set_iowait_boost: true if an IO boost has been requested
 *
 * The IO wait boost of a task is disabled after a tick since the last update
 * of a CPU. If a new IO wait boost is requested after more then a tick, then
 * we enable the boost starting from IOWAIT_BOOST_MIN, which improves energy
 * efficiency by ignoring sporadic wakeups from IO.
 */
static bool xrgov_iowait_reset(struct xrgov_cpu *xg_cpu, u64 time,
			       bool set_iowait_boost)
{
	s64 delta_ns = time - xg_cpu->last_iowait;

	/* Reset boost only if a tick has elapsed since last request */
	if (delta_ns <= IOWAIT_BOOST_CLEAR_NS)
		return false;

	xg_cpu->iowait_boost_pending = set_iowait_boost;
	xg_cpu->iowait_boost_freq = set_iowait_boost ?
				    xg_cpu->xg_policy->tunables->iowait_boost_step : 0;

	if (set_iowait_boost)
		xg_cpu->last_iowait = time;

	return true;
}

/**
 * xrgov_iowait_boost() - Updates the IO boost status of a CPU.
 * @xg_cpu: the xrgov data for the CPU to boost
 * @time: the update time from the caller
 * @flags: WALT_IO_WAIT_BOOST if the task is waking up after an IO wait
 */
static void xrgov_iowait_boost(struct xrgov_cpu *xg_cpu, u64 time,
			       unsigned int flags)
{
	bool set_iowait_boost = flags & WALT_IO_WAIT_BOOST;

	/* Boost only tasks waking up after IO */
	if (!set_iowait_boost)
		return;

	/* Reset boost if the CPU appears to have been idle enough */
	if (xg_cpu->iowait_boost_freq &&
	    xrgov_iowait_reset(xg_cpu, time, set_iowait_boost))
		return;

	/* Ensure boost doubles only one time at each request */
	if (xg_cpu->iowait_boost_pending)
		return;

	xg_cpu->iowait_boost_pending = true;
	xg_cpu->last_iowait = time;

	/*
	 * Ignore pending and increase iowait_boost every time
	 * in a smooth way.
	 */
	if (xg_cpu->iowait_boost_freq)
		xg_cpu->iowait_boost_freq += xg_cpu->xg_policy->tunables->iowait_boost_step;
	else
		/* First wakeup after IO: start with minimum boost */
		xg_cpu->iowait_boost_freq = xg_cpu->xg_policy->tunables->iowait_boost_step;

}

/**
 * xrgov_iowait_apply() - Apply the IO boost to a CPU.
 * @xg_cpu: the xrgov data for the cpu to boost
 * @time: the update time from the caller
 */
static void xrgov_iowait_apply(struct xrgov_cpu *xg_cpu, u64 time)
{
	/* No boost currently required */
	if (!xg_cpu->iowait_boost_freq)
		return;

	/* Reset boost if the CPU appears to have been idle enough */
	if (xrgov_iowait_reset(xg_cpu, time, false))
		return;

	if (!xg_cpu->iowait_boost_pending) {
		/*
		 * No boost pending; reduce the boost value.
		 */
		xg_cpu->iowait_boost_freq >>= 1;
		if (xg_cpu->iowait_boost_freq < xg_cpu->xg_policy->tunables->iowait_boost_step) {
			xg_cpu->iowait_boost_freq = 0;
			return;
		}
	}

	xg_cpu->iowait_boost_pending = false;

	trace_xresgov_io_wait_boost(xg_cpu->cpu,
				    xg_cpu->xg_policy->policy->cur, xg_cpu->iowait_boost_freq);
}

static void xrgov_boost_flags(struct xrgov_cpu *xg_cpu, u64 time, unsigned int flags)
{
	struct xrgov_policy *xg_policy = xg_cpu->xg_policy;
	u64 boost_expired = 0;

	update_boost_period(xg_policy);
	boost_expired = time + xg_policy->boost_period;

	if (time > xg_policy->boostpulse_endtime_ns)
		xg_policy->boost_flags &= ~WALT_CPUFREQ_BOOST_UPDATE;

	/*ed boost*/
	if (flags & WALT_CPUFREQ_EARLY_DET)
		xg_policy->edboost_endtime_ns = boost_expired;

	if (time > xg_policy->edboost_endtime_ns)
		xg_policy->boost_flags &= ~WALT_CPUFREQ_EARLY_DET;

	/*top boost*/
	if (flags & WALT_TOP_TASK_BOOST)
		xg_policy->ttboost_endtime_ns = boost_expired;

	if (time > xg_policy->ttboost_endtime_ns)
		xg_policy->boost_flags &= ~WALT_TOP_TASK_BOOST;

	/*overload boost*/
	if (flags & OVERLOAD_BOOST)
		xg_policy->overload_endtime_ns = boost_expired;

	if (time > xg_policy->overload_endtime_ns)
		xg_policy->boost_flags &= ~OVERLOAD_BOOST;

	/*hispeed boost*/
	if (time > xg_policy->hispeed_endtime_ns)
		xg_policy->boost_flags &= ~WALT_CPUFREQ_HISPEED;

	/*irq boost*/
	if (flags & WALT_IRQ_UNBOOST)
		xg_policy->boost_flags &= ~WALT_IRQ_BOOST;

	xg_policy->boost_flags |= flags;
	xg_policy->boost_flags &= XRES_BOOST_FLAGS;
}

static void xrgov_slack_timer_resched(struct xrgov_policy *xg_policy)
{
	u64 expires;
	unsigned long lock_flag = 0;

	raw_spin_lock_irqsave(&xg_policy->timer_lock, lock_flag);

	if (!atomic_read(&xg_policy->governor_enabled))
		goto unlock;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	del_timer(&xg_policy->pol_slack_timer);
#else
	timer_delete(&xg_policy->pol_slack_timer);
#endif

	if (xg_policy->tunables->timer_slack > 0 &&
	    xg_policy->policy->cur > xg_policy->policy->min &&
	    xg_policy->policy->cur > xg_policy->tunables->adaptive_low_freq) {
		expires = jiffies + usecs_to_jiffies(xg_policy->tunables->timer_slack);
		xg_policy->pol_slack_timer.expires = expires;
		add_timer_on(&xg_policy->pol_slack_timer, xg_policy->policy->cpu);
	}

unlock:
	raw_spin_unlock_irqrestore(&xg_policy->timer_lock, lock_flag);
}


static void xrgov_update_freq(struct xresgov_callback *cb, u64 time, unsigned int flags)
{
	struct xrgov_cpu *xg_cpu = container_of(cb, struct xrgov_cpu, cb);
	struct xrgov_policy *xg_policy = xg_cpu->xg_policy;
	struct xrgov_tunables *tunables = xg_policy->tunables;
	unsigned long lock_flag = 0;

	if (!atomic_read(&xg_policy->governor_enabled))
		return;

	xrgov_iowait_boost(xg_cpu, time, flags);

	if (cpu_is_overload(xg_cpu))
		flags |= OVERLOAD_BOOST;

	trace_xresgov_trigger(xg_cpu->cpu, flags);

	if (!tunables->pl && flags == WALT_CPUFREQ_PL)
		return;

	raw_spin_lock_irqsave(&xg_policy->update_lock, lock_flag);

	if (flags == WALT_CPUFREQ_IC_MIGRATION_ADD &&
	    xg_policy->policy->cur >= xg_policy->policy->max)
		goto out;

	if (flags & (WALT_CPUFREQ_IC_MIGRATION_SUB | WALT_CPUFREQ_BOOST_CHECK))
		if (xg_policy->policy->cur <= xg_policy->policy->min ||
		    xg_policy->policy->cur <= tunables->adaptive_low_freq)
			goto out;

	if (flags == 0)
		goto out;

	xg_cpu->flags = flags;
	xg_policy->update_time = time;
	xrgov_boost_flags(xg_cpu, time, flags);
	xrgov_cpufreq_boost(xg_policy, time, xg_cpu);

	flags &= ~WALT_CPUFREQ_BOOST_CHECK;
	if (!(flags & ~XRES_BOOST_FLAGS) && !(xg_cpu->flags & WALT_CPUFREQ_UNBOOST))
		goto out;

	xg_policy->trigger_flags = flags;
	if (xrgov_should_update_freq(xg_policy, time) || (flags & WALT_RTG_BOOST)) {
		if (xg_policy->policy->fast_switch_enabled)
			xrgov_cpufreq_fastswitch(xg_cpu, xg_cpu->flags, time);
		else
			xrgov_deferred_update(xg_policy);
	}

out:
	raw_spin_unlock_irqrestore(&xg_policy->update_lock, lock_flag);
	xrgov_slack_timer_resched(xg_policy);
}


static unsigned int xres_rtg_freq(struct xrgov_policy *xg_policy,
				  unsigned int raw_freq, unsigned int *reason)
{
	unsigned int rtg_freq = 0;
	struct xrgov_tunables *tunables = xg_policy->tunables;

	/* keep save ts to catch the start point of rtg freq lock */
	if (!xg_policy->rtg_freq_lock)
		xg_policy->rtg_boost_time = xg_policy->update_time;

	xg_policy->rtg_freq_lock = xr_is_rtg_freq_locked(xg_policy->policy->cpus);

	if (xg_policy->rtg_freq_lock && tunables->rtg_boost_freq) {
		rtg_freq = tunables->rtg_boost_freq;
		raw_freq = adjust_rtg_freq(xg_policy, raw_freq, rtg_freq);
		if (raw_freq == rtg_freq)
			*reason = CPUFREQ_REASON_RTG_BOOST;
		rtg_freq = raw_freq;
	}

	return rtg_freq;
}

static unsigned int xres_pl_freq(struct xrgov_policy *xg_policy, u64 pl_util,
				unsigned int pl_cpu,  unsigned int raw_freq, unsigned int *reason)
{
	struct xrgov_tunables *tunables = xg_policy->tunables;
	unsigned int freq = 0;

	if (!tunables->pl || !pl_util)
		return raw_freq;

	freq = util_to_freq(&per_cpu(xrgov_cpu, pl_cpu), pl_util);
	if (freq > raw_freq &&
		 (freq - raw_freq) >= tunables->pl_step_limit) {
		freq = raw_freq + tunables->pl_step_limit;

		xg_policy->driving_cpu = pl_cpu;
		*reason |= CPUFREQ_REASON_PL;

		return freq;
	}

	return raw_freq;
}

static unsigned long uclamp_rq_util_with(struct rq *rq, unsigned long util, unsigned int *reason)
{
	unsigned long min_util = 0;

	if (!static_branch_likely(&sched_uclamp_used))
		return util;

	min_util = uclamp_rq_get(rq, UCLAMP_MIN);
	if (min_util <= util)
		return util;

	*reason |= CPUFREQ_REASON_MIN_UTIL;

	return min_util;
}

static void xres_next_freq_share(struct xrgov_policy *xg_policy, unsigned int fast_switch)
{
	struct cpufreq_policy *policy = xg_policy->policy;
	struct xrgov_tunables *tunables = xg_policy->tunables;
	unsigned int freq = 0, raw_freq = 0, tmp_freq = 0, reason = 0;
	unsigned long util = 0, max = 1;
	unsigned long lock_flags;
	unsigned int j = -1, max_boost_freq = 0;
	unsigned int ed_cpu = policy->cpu, pl_cpu = policy->cpu, nl_cpu = policy->cpu;
	u64 pl_util = 0, nl_util = 0;
	struct xrgov_cpu *xg_drive_cpu = NULL;
	bool do_adjust = false, is_ed_task = false;
	void *cpufreq_drvdata = NULL;
	void (*adjust_func)(unsigned int a, unsigned int b);

	if (!fast_switch)
		raw_spin_lock_irqsave(&xg_policy->update_lock, lock_flags);

	for_each_cpu(j, policy->cpus) {
		struct xrgov_cpu *j_xg_cpu = &per_cpu(xrgov_cpu, j);
		u64 j_util, j_max;

		xrgov_get_util(j_xg_cpu, xg_policy->rtg_freq_lock);

		if (j_xg_cpu->walt_load.ed_active) {
			is_ed_task = true;
			ed_cpu = j;
		}

		if (tunables->pl && pl_util < j_xg_cpu->walt_load.pl) {
			pl_util = j_xg_cpu->walt_load.pl;
			pl_cpu = j;
		}

		if (tunables->nl && nl_util < j_xg_cpu->walt_load.nl) {
			nl_util = j_xg_cpu->walt_load.nl;
			nl_cpu = j;
		}

		if (j_xg_cpu->reason == CPUFREQ_REASON_TT_LOAD ||
		    j_xg_cpu->reason == CPUFREQ_REASON_RTG_BOOST ||
		    j_xg_cpu->reason == CPUFREQ_REASON_IO_WAIT_BOOST)
			do_adjust = true;

		j_util = j_xg_cpu->util;
		j_util = uclamp_rq_util_with(cpu_rq(j_xg_cpu->cpu), j_util, &(j_xg_cpu->reason));
		j_max = j_xg_cpu->max;

		if (j_util * max > j_max * util) {
			util = j_util;
			max = j_max;
			xg_policy->driving_cpu =  j;
		}
	}

	if (unlikely(!cpumask_test_cpu(xg_policy->driving_cpu, policy->cpus)))
		xg_policy->driving_cpu = policy->cpu;
	raw_freq = get_next_freq(xg_policy, util);
	xg_drive_cpu = &per_cpu(xrgov_cpu, xg_policy->driving_cpu);

	reason = xg_drive_cpu->reason;

	/*rtg_boost*/
	tmp_freq = xres_rtg_freq(xg_policy, raw_freq, &reason);
	if (tmp_freq) {
		reason &= ~CPUFREQ_REASON_HISPEED;
		raw_freq = tmp_freq;
		goto update;
	}

	/*hispeed freq & new_task_load*/
	if (reason & CPUFREQ_REASON_HISPEED) {
		reason &= ~CPUFREQ_REASON_HISPEED;
		if (tunables->nl &&
			(nl_util > mult_frac(util, NL_RATIO, 100))) {
			raw_freq = xg_policy->policy->max;
			reason |= CPUFREQ_REASON_NWD;
			xg_policy->driving_cpu = nl_cpu;
		} else if (raw_freq < tunables->hispeed_freq) {
			raw_freq = tunables->hispeed_freq;
			reason |= CPUFREQ_REASON_HISPEED;
		}
	}

	/*predict load*/
	raw_freq = xres_pl_freq(xg_policy, pl_util, pl_cpu, raw_freq, &reason);

	/*ed_task*/
	if (is_ed_task && raw_freq < tunables->ed_boost_freq) {
		raw_freq = tunables->ed_boost_freq;
		xg_policy->driving_cpu = ed_cpu;
		reason = CPUFREQ_REASON_EARLY_DET;
	}

	/*adaptive_freq*/
	raw_freq = xres_adaptive_freq(xg_policy, raw_freq, &reason);

	/*boost_freq*/
	max_boost_freq = get_boost_freq(xg_policy, xg_policy->boost_flags);
	if (raw_freq < max_boost_freq) {
		raw_freq = max_boost_freq;
		reason = CPUFREQ_REASON_BOOST;
	}

update:
	freq = xres_resolve_freq(policy, raw_freq);
	trace_xresgov_next_freq(policy->cpu, util, max, raw_freq, freq,
				policy, xg_policy->need_freq_update, xg_policy->driving_cpu,
				reason, xg_policy->trigger_flags, fast_switch, 0);

	if (!xrgov_update_next_freq(xg_policy, xg_policy->update_time, freq, raw_freq))
		goto out;

	if (!fast_switch) {
		xg_policy->work_in_progress = false;
		raw_spin_unlock_irqrestore(&xg_policy->update_lock, lock_flags);
		mutex_lock(&xg_policy->work_lock);
		__cpufreq_driver_target(xg_policy->policy, freq, CPUFREQ_RELATION_L);
		mutex_unlock(&xg_policy->work_lock);
	} else {
		cpufreq_driver_fast_switch(xg_policy->policy, freq);
	}

	cpufreq_drvdata = cpufreq_get_driver_data();
	if (cpufreq_drvdata) {
		adjust_func = (void (*)(unsigned int, unsigned int))cpufreq_drvdata;
		if (do_adjust)
			adjust_func(policy->cpu, freq);
		else
			adjust_func(policy->cpu, 0);
	}

	return;

out:
	if (!fast_switch)
		raw_spin_unlock_irqrestore(&xg_policy->update_lock, lock_flags);

}

static void xrgov_work(struct kthread_work *work)
{
	struct xrgov_policy *xg_policy = container_of(work, struct xrgov_policy, work);

	xres_next_freq_share(xg_policy, !FAST_SWITCH_FLAG);
}

static void xrgov_irq_work(struct irq_work *irq_work)
{
	struct xrgov_policy *xg_policy;

	xg_policy = container_of(irq_work, struct xrgov_policy, irq_work);

	kthread_queue_work(&xres_worker, &xg_policy->work);
}

/************************** sysfs interface ************************/

static inline struct xrgov_tunables *to_xrgov_tunables(struct gov_attr_set *attr_set)
{
	return container_of(attr_set, struct xrgov_tunables, attr_set);
}

#define U32_ATTR_SIMPLE_SHOW(_name)		static ssize_t \
_name##_show(struct gov_attr_set *attr_set, char *buf)	\
{	\
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);	\
	return snprintf(buf, PAGE_SIZE, "%u\n", tunables->_name);	\
}

#define U32_ATTR_SIMPLE_STORE(_name)		static ssize_t \
_name##_store(struct gov_attr_set *attr_set, const char *buf, size_t count) \
{	\
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set); \
	unsigned int val;  \
	if (kstrtouint(buf, 10, &val)) \
		return -EINVAL;\
	tunables->_name = val; \
	return count;\
}


static ssize_t rate_limit_us_show(struct gov_attr_set *attr_set, char *buf)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);

	return sprintf(buf, "%u\n", tunables->rate_limit_us);
}

static ssize_t
rate_limit_us_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	struct xrgov_policy *xg_policy;
	unsigned int rate_limit_us;

	if (kstrtouint(buf, 10, &rate_limit_us))
		return -EINVAL;

	if (rate_limit_us <= 0)
		return -EINVAL;

	if (rate_limit_us >= USEC_PER_SEC)
		rate_limit_us = USEC_PER_SEC - 1;

	tunables->rate_limit_us = rate_limit_us;

	list_for_each_entry(xg_policy, &attr_set->policy_list, tunables_hook) {
		if (xg_policy->tunables == tunables)
			xg_policy->freq_update_delay_ns = rate_limit_us * NSEC_PER_USEC;
	}

	return count;
}

static unsigned int *get_tokenized_data(const char *buf, int *num_tokens)
{
	const char *cp = NULL;
	int i;
	int ntokens = 1;
	unsigned int *tokenized_data = NULL;
	int err = -EINVAL;

	cp = buf;
	while ((cp = strpbrk(cp + 1, " :")))
		ntokens++;

	if (!(ntokens & 0x1) || ntokens <= 0)
		goto err;

	tokenized_data = kmalloc_array(ntokens, sizeof(unsigned int), GFP_KERNEL);
	if (!tokenized_data) {
		err = -ENOMEM;
		goto err;
	}

	cp = buf;
	i = 0;
	while (i < ntokens) {
		if (sscanf(cp, "%u", &tokenized_data[i++]) != 1)
			goto err_kfree;

		cp = strpbrk(cp, " :");
		if (!cp)
			break;
		cp++;
	}

	if (i != ntokens)
		goto err_kfree;

	*num_tokens = ntokens;

	return tokenized_data;

err_kfree:
	kfree(tokenized_data);
err:
	return ERR_PTR(err);
}

static ssize_t above_hispeed_delay_show(struct gov_attr_set *attr_set,
					char *buf)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned long flags;
	ssize_t ret = 0;
	int i;

	spin_lock_irqsave(&tunables->above_hispeed_delay_lock, flags);

	for (i = 0; i < tunables->nabove_hispeed_delay; i++)
		ret += scnprintf(buf + ret, PAGE_SIZE - ret, "%u%s",
				 tunables->above_hispeed_delay[i],
				 i & 0x1 ? ":" : " ");

	scnprintf(buf + ret - 1, PAGE_SIZE - ret + 1, "\n");
	spin_unlock_irqrestore(&tunables->above_hispeed_delay_lock, flags);

	return ret;
}

static ssize_t above_hispeed_delay_store(struct gov_attr_set *attr_set,
				  const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned int *new_above_hispeed_delay;
	unsigned long flags;
	int ntokens;

	new_above_hispeed_delay = get_tokenized_data(buf, &ntokens);
	if (IS_ERR(new_above_hispeed_delay))
		return PTR_ERR(new_above_hispeed_delay);

	spin_lock_irqsave(&tunables->above_hispeed_delay_lock, flags);

	if (tunables->above_hispeed_delay != default_above_hispeed_delay)
		kfree(tunables->above_hispeed_delay);

	tunables->above_hispeed_delay = new_above_hispeed_delay;
	tunables->nabove_hispeed_delay = ntokens;
	spin_unlock_irqrestore(&tunables->above_hispeed_delay_lock, flags);

	return count;
}


static ssize_t min_sample_time_show(struct gov_attr_set *attr_set, char *buf)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned long flags;
	ssize_t ret = 0;
	int i;

	spin_lock_irqsave(&tunables->min_sample_time_lock, flags);

	for (i = 0; i < tunables->nmin_sample_time; i++)
		ret += scnprintf(buf + ret, PAGE_SIZE - ret, "%u%s",
				 tunables->min_sample_time[i],
				 i & 0x1 ? ":" : " ");

	scnprintf(buf + ret - 1, PAGE_SIZE - ret + 1, "\n");
	spin_unlock_irqrestore(&tunables->min_sample_time_lock, flags);

	return ret;
}

static ssize_t min_sample_time_store(struct gov_attr_set *attr_set,
				  const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned int *new_min_sample_time;
	unsigned long flags;
	int ntokens;

	new_min_sample_time = get_tokenized_data(buf, &ntokens);

	if (IS_ERR(new_min_sample_time))
		return PTR_ERR(new_min_sample_time);

	spin_lock_irqsave(&tunables->min_sample_time_lock, flags);

	if (tunables->min_sample_time != default_min_sample_time)
		kfree(tunables->min_sample_time);

	tunables->min_sample_time = new_min_sample_time;
	tunables->nmin_sample_time = ntokens;
	spin_unlock_irqrestore(&tunables->min_sample_time_lock, flags);

	return count;
}

U32_ATTR_SIMPLE_SHOW(pl_max_freq);

U32_ATTR_SIMPLE_STORE(pl_max_freq);

U32_ATTR_SIMPLE_SHOW(pl_step_limit);

U32_ATTR_SIMPLE_STORE(pl_step_limit);

U32_ATTR_SIMPLE_SHOW(hispeed_freq);

U32_ATTR_SIMPLE_STORE(hispeed_freq);

U32_ATTR_SIMPLE_SHOW(hispeed_load);

U32_ATTR_SIMPLE_STORE(hispeed_load);

U32_ATTR_SIMPLE_SHOW(ed_boost_freq);

U32_ATTR_SIMPLE_STORE(ed_boost_freq);

static ssize_t boostpulse_store(struct gov_attr_set *attr_set,
		const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	struct xrgov_policy *xg_policy = NULL;
	unsigned int val;
	u64 now;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	if (val != 1)
		return -EINVAL;

	list_for_each_entry(xg_policy, &attr_set->policy_list, tunables_hook) {
		if (xg_policy->tunables == tunables) {
			struct rq *rq = cpu_rq(xg_policy->policy->cpu);
			unsigned long flags;

			now = walt_sched_clock();
			/* limit the boostpulse_min_interval*/
			if (xg_policy->boostpulse_endtime_ns +
			    tunables->boostpulse_min_interval * NSEC_PER_USEC > now)
				return count;

			xg_policy->boostpulse_endtime_ns = now +
						   tunables->boostpulse_duration * NSEC_PER_USEC;

			raw_spin_lock_irqsave(&rq->__lock, flags);
			xresgov_run_callback(xg_policy->policy->cpu, WALT_CPUFREQ_BOOST_UPDATE);
			raw_spin_unlock_irqrestore(&rq->__lock, flags);
		}
	}

	return count;
}

U32_ATTR_SIMPLE_SHOW(boostpulse_duration);

U32_ATTR_SIMPLE_STORE(boostpulse_duration);

U32_ATTR_SIMPLE_SHOW(overload_duration);

static ssize_t
overload_duration_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	struct xrgov_policy *xg_policy = NULL;
	unsigned int val;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	if (val > MSEC_PER_SEC)
		return -EINVAL;

	tunables->overload_duration = val;

	list_for_each_entry(xg_policy, &attr_set->policy_list, tunables_hook) {
		if (xg_policy->tunables == tunables)
			xg_policy->overload_duration_ns = val * NSEC_PER_MSEC;
	}

	return count;
}

static ssize_t target_loads_show(struct gov_attr_set *attr_set, char *buf)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned long flags;
	ssize_t ret = 0;
	int i;

	spin_lock_irqsave(&tunables->target_loads_lock, flags);

	for (i = 0; i < tunables->ntarget_loads; i++)
		ret += scnprintf(buf + ret, PAGE_SIZE - ret, "%u%s",
				 tunables->target_loads[i],
				 i & 0x1 ? ":" : " ");

	scnprintf(buf + ret - 1, PAGE_SIZE - ret + 1, "\n");
	spin_unlock_irqrestore(&tunables->target_loads_lock, flags);

	return ret;
}

static ssize_t
target_loads_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned int *new_target_loads;
	unsigned long flags;
	int ntokens;
	int i;

	new_target_loads = get_tokenized_data(buf, &ntokens);
	if (IS_ERR(new_target_loads))
		return PTR_ERR(new_target_loads);

	for (i = 0; i < ntokens; i++) {
		if (new_target_loads[i] == 0) {
			kfree(new_target_loads);
			return -EINVAL;
		}
	}

	spin_lock_irqsave(&tunables->target_loads_lock, flags);
	if (tunables->target_loads != default_target_loads)
		kfree(tunables->target_loads);
	tunables->target_loads = new_target_loads;
	tunables->ntarget_loads = ntokens;
	spin_unlock_irqrestore(&tunables->target_loads_lock, flags);

	return count;
}

U32_ATTR_SIMPLE_SHOW(timer_slack);

U32_ATTR_SIMPLE_STORE(timer_slack);

U32_ATTR_SIMPLE_SHOW(adaptive_low_freq);

U32_ATTR_SIMPLE_STORE(adaptive_low_freq);

U32_ATTR_SIMPLE_SHOW(adaptive_high_freq);

U32_ATTR_SIMPLE_STORE(adaptive_high_freq);

U32_ATTR_SIMPLE_SHOW(iowait_boost_step);

static ssize_t
iowait_boost_step_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);

	unsigned int val;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	if (val > IOWAIT_BOOST_STEP_MAX)
		return -EINVAL;

	tunables->iowait_boost_step = val;

	return count;
};

U32_ATTR_SIMPLE_SHOW(iowait_upper_limit);

static ssize_t
iowait_upper_limit_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned int val;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	tunables->iowait_upper_limit = val;

	return count;
};

U32_ATTR_SIMPLE_SHOW(rtg_boost_freq);

static ssize_t rtg_boost_freq_store(struct gov_attr_set *attr_set, const char *buf, size_t count)
{
	struct xrgov_policy *xg_policy = NULL;
	struct cpufreq_policy *policy = NULL;
	struct xrgov_tunables *tunables = to_xrgov_tunables(attr_set);
	unsigned int val;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	list_for_each_entry(xg_policy, &attr_set->policy_list, tunables_hook) {
		if (xg_policy->tunables == tunables) {
			policy = xg_policy->policy;
			if (val != tunables->rtg_boost_freq) {
				struct rq *rq = cpu_rq(policy->cpu);
				unsigned long flags;

				tunables->rtg_boost_freq = val;
				raw_spin_lock_irqsave(&rq->__lock, flags);
				xresgov_run_callback(policy->cpu, WALT_RTG_BOOST);
				raw_spin_unlock_irqrestore(&rq->__lock, flags);
				break;
			}
		}
	}

	return count;
}

U32_ATTR_SIMPLE_SHOW(irq_boost_freq);

U32_ATTR_SIMPLE_STORE(irq_boost_freq);

U32_ATTR_SIMPLE_SHOW(fl);

U32_ATTR_SIMPLE_STORE(fl);

U32_ATTR_SIMPLE_SHOW(pl);

U32_ATTR_SIMPLE_STORE(pl);

U32_ATTR_SIMPLE_SHOW(nl);

U32_ATTR_SIMPLE_STORE(nl);


struct governor_attr rate_limit_us = __ATTR_RW_MODE(rate_limit_us, 0660);
struct governor_attr above_hispeed_delay = __ATTR_RW_MODE(above_hispeed_delay, 0660);
struct governor_attr min_sample_time = __ATTR_RW_MODE(min_sample_time, 0660);
struct governor_attr hispeed_freq = __ATTR_RW_MODE(hispeed_freq, 0660);
struct governor_attr hispeed_load = __ATTR_RW_MODE(hispeed_load, 0660);
struct governor_attr boostpulse = __ATTR_WO(boostpulse);
struct governor_attr boostpulse_duration = __ATTR_RW_MODE(boostpulse_duration, 0660);
struct governor_attr overload_duration = __ATTR_RW_MODE(overload_duration, 0660);
struct governor_attr target_loads = __ATTR_RW_MODE(target_loads, 0660);
struct governor_attr timer_slack = __ATTR_RW_MODE(timer_slack, 0660);
struct governor_attr adaptive_low_freq = __ATTR_RW_MODE(adaptive_low_freq, 0660);
struct governor_attr adaptive_high_freq = __ATTR_RW_MODE(adaptive_high_freq, 0660);
struct governor_attr iowait_boost_step = __ATTR_RW_MODE(iowait_boost_step, 0660);
struct governor_attr iowait_upper_limit = __ATTR_RW_MODE(iowait_upper_limit, 0660);
struct governor_attr rtg_boost_freq = __ATTR_RW_MODE(rtg_boost_freq, 0660);
struct governor_attr irq_boost_freq = __ATTR_RW_MODE(irq_boost_freq, 0660);
struct governor_attr fl = __ATTR_RW_MODE(fl, 0660);
struct governor_attr pl = __ATTR_RW_MODE(pl, 0660);
struct governor_attr nl = __ATTR_RW_MODE(nl, 0660);
struct governor_attr pl_max_freq = __ATTR_RW_MODE(pl_max_freq, 0660);
struct governor_attr pl_step_limit = __ATTR_RW_MODE(pl_step_limit, 0660);
struct governor_attr ed_boost_freq = __ATTR_RW_MODE(ed_boost_freq, 0660);

#if IS_ENABLED(CONFIG_XRING_CPUFREQ_DEBUG)

U32_ATTR_SIMPLE_SHOW(boost_period);

U32_ATTR_SIMPLE_STORE(boost_period);

struct governor_attr boost_period = __ATTR_RW_MODE(boost_period, 0660);

#define FLAG_LIST_SIZE 10
static ssize_t touch_run_callback_store(struct gov_attr_set *attr_set,
		const char *buf, size_t count)
{
	struct xrgov_policy *xg_policy = NULL;
	struct cpufreq_policy *policy = NULL;
	unsigned int val;
	unsigned int flag = 0;
	unsigned int flag_map[FLAG_LIST_SIZE] = {WALT_RTG_BOOST, WALT_IO_WAIT_BOOST,
				 WALT_TOP_TASK_BOOST, WALT_CPUFREQ_EARLY_DET, WALT_IRQ_BOOST,
				 OVERLOAD_BOOST, WALT_IRQ_UNBOOST, 0};
	int j;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	if (val >= FLAG_LIST_SIZE)
		return -EINVAL;

	flag = flag_map[val];

	list_for_each_entry(xg_policy, &attr_set->policy_list, tunables_hook) {
		policy = xg_policy->policy;
		for_each_cpu(j, policy->cpus) {
			struct rq *rq = cpu_rq(xg_policy->policy->cpu);
			unsigned long flags;

			raw_spin_lock_irqsave(&rq->__lock, flags);
			xresgov_run_callback(j, flag);
			raw_spin_unlock_irqrestore(&rq->__lock, flags);
		}
	}

	return count;
}
struct governor_attr touch_run_callback = __ATTR_WO(touch_run_callback);
#endif

static struct attribute *xrgov_attrs[] = {
	&rate_limit_us.attr,
	&above_hispeed_delay.attr,
	&min_sample_time.attr,
	&hispeed_freq.attr,
	&hispeed_load.attr,
	&boostpulse.attr,
	&boostpulse_duration.attr,
	&overload_duration.attr,
	&target_loads.attr,
	&timer_slack.attr,
	&adaptive_low_freq.attr,
	&adaptive_high_freq.attr,
	&iowait_boost_step.attr,
	&iowait_upper_limit.attr,
	&rtg_boost_freq.attr,
	&irq_boost_freq.attr,
	&fl.attr,
	&pl.attr,
	&nl.attr,
#if IS_ENABLED(CONFIG_XRING_CPUFREQ_DEBUG)
	&touch_run_callback.attr,
	&boost_period.attr,
#endif
	&pl_max_freq.attr,
	&pl_step_limit.attr,
	&ed_boost_freq.attr,
	NULL
};
ATTRIBUTE_GROUPS(xrgov);

static void xrgov_tunables_free(struct kobject *kobj)
{
	struct gov_attr_set *attr_set = container_of(kobj, struct gov_attr_set, kobj);

	kfree(to_xrgov_tunables(attr_set));
}

static struct kobj_type xrgov_tunables_ktype = {
	.default_groups = xrgov_groups,
	.sysfs_ops = &governor_sysfs_ops,
	.release = &xrgov_tunables_free,
};

/********************** cpufreq governor interface *********************/

struct cpufreq_governor xres_gov;

static struct xrgov_policy *xrgov_policy_alloc(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy;

	xg_policy = kzalloc(sizeof(*xg_policy), GFP_KERNEL);
	if (!xg_policy)
		return NULL;

	xg_policy->policy = policy;
	raw_spin_lock_init(&xg_policy->update_lock);
	raw_spin_lock_init(&xg_policy->timer_lock);
	return xg_policy;
}

static void xrgov_policy_free(struct xrgov_policy *xg_policy)
{
	kfree(xg_policy);
}

static int xrgov_kthread_create(void)
{
	struct cpumask bind_cpus;
	struct task_struct *thread;
	struct sched_param param = { .sched_priority = MAX_RT_PRIO / 2 };
	int cluster, cpu, ret;

	kthread_init_worker(&xres_worker);
	thread = kthread_create(kthread_worker_fn, &xres_worker,
				"xrgov");

	if (IS_ERR(thread)) {
		pr_err("failed to create sugov thread: %ld\n", PTR_ERR(thread));
		return PTR_ERR(thread);
	}

	ret = sched_setscheduler_nocheck(thread, SCHED_FIFO, &param);
	if (ret) {
		kthread_stop(thread);
		pr_warn("%s: failed to set SCHED_DEADLINE\n", __func__);
		return ret;
	}

	cpumask_clear(&bind_cpus);
	for_each_possible_cpu(cpu) {
		cluster = topology_cluster_id(cpu);
		if (cluster >= 0)
			cpumask_set_cpu(cluster, &bind_cpus);
	}

	if (!cpumask_empty(&bind_cpus))
		kthread_bind_mask(thread, &bind_cpus);

	wake_up_process(thread);

	return 0;
}

static void xrgov_work_stop(struct xrgov_policy *xg_policy)
{
	kthread_flush_work(&xg_policy->work);
	mutex_destroy(&xg_policy->work_lock);
}

static struct xrgov_tunables *xrgov_tunables_alloc(struct xrgov_policy *xg_policy)
{
	struct xrgov_tunables *tunables;

	tunables = kzalloc(sizeof(*tunables), GFP_KERNEL);
	if (tunables)
		gov_attr_set_init(&tunables->attr_set, &xg_policy->tunables_hook);

	return tunables;
}

static void xresgov_tunables_save(struct cpufreq_policy *policy,
		struct xrgov_tunables *tunables)
{
	int cpu;
	struct xrgov_tunables *cached = per_cpu(cached_tunables, policy->cpu);

	if (!cached) {
		cached = kzalloc(sizeof(*tunables), GFP_KERNEL);
		if (!cached)
			return;

		for_each_cpu(cpu, policy->related_cpus)
			per_cpu(cached_tunables, cpu) = cached;
	}

	if (cached) {
		cached->rate_limit_us = tunables->rate_limit_us;
		cached->above_hispeed_delay = tunables->above_hispeed_delay;
		cached->nabove_hispeed_delay = tunables->nabove_hispeed_delay;
		cached->min_sample_time = tunables->min_sample_time;
		cached->nmin_sample_time = tunables->nmin_sample_time;
		cached->hispeed_freq = tunables->hispeed_freq;
		cached->hispeed_load = tunables->hispeed_load;
		cached->boostpulse_duration = tunables->boostpulse_duration;
		cached->boost_period = tunables->boost_period;
		cached->boostpulse_min_interval = tunables->boostpulse_min_interval;
		cached->overload_duration = tunables->overload_duration;
		cached->target_loads = tunables->target_loads;
		cached->ntarget_loads = tunables->ntarget_loads;
		cached->rtg_boost_freq = tunables->rtg_boost_freq;
		cached->irq_boost_freq = tunables->irq_boost_freq;
		cached->tt_boost_freq = tunables->tt_boost_freq;
		cached->ed_boost_freq = tunables->ed_boost_freq;
		cached->timer_slack = tunables->timer_slack;
		cached->iowait_boost_step = tunables->iowait_boost_step;
		cached->iowait_lower_limit = tunables->iowait_lower_limit;
		cached->iowait_upper_limit = tunables->iowait_upper_limit;
		cached->fl = tunables->fl;
		cached->pl = tunables->pl;
		cached->nl = tunables->nl;
		cached->pl_max_freq = tunables->pl_max_freq;
		cached->pl_step_limit = tunables->pl_step_limit;
	}
}

static void xresgov_tunables_restore(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy = policy->governor_data;
	struct xrgov_tunables *tunables = xg_policy->tunables;
	struct xrgov_tunables *cached = per_cpu(cached_tunables, policy->cpu);

	if (!cached)
		return;

	tunables->rate_limit_us = cached->rate_limit_us;
	tunables->above_hispeed_delay = cached->above_hispeed_delay;
	tunables->nabove_hispeed_delay = cached->nabove_hispeed_delay;
	tunables->min_sample_time = cached->min_sample_time;
	tunables->nmin_sample_time = cached->nmin_sample_time;
	tunables->hispeed_freq = cached->hispeed_freq;
	tunables->hispeed_load = cached->hispeed_load;
	tunables->boostpulse_duration = cached->boostpulse_duration;
	tunables->boost_period = cached->boost_period;
	tunables->boostpulse_min_interval = cached->boostpulse_min_interval;
	tunables->overload_duration = cached->overload_duration;
	tunables->target_loads = cached->target_loads;
	tunables->ntarget_loads = cached->ntarget_loads;
	tunables->rtg_boost_freq = cached->rtg_boost_freq;
	tunables->irq_boost_freq = cached->irq_boost_freq;
	tunables->tt_boost_freq = cached->tt_boost_freq;
	tunables->ed_boost_freq = cached->ed_boost_freq;
	tunables->timer_slack = cached->timer_slack;
	tunables->iowait_boost_step = cached->iowait_boost_step;
	tunables->iowait_lower_limit = cached->iowait_lower_limit;
	tunables->iowait_upper_limit = cached->iowait_upper_limit;
	tunables->fl = cached->fl;
	tunables->pl = cached->pl;
	tunables->nl = cached->nl;
	tunables->pl_max_freq = cached->pl_max_freq;
	tunables->pl_step_limit = cached->pl_step_limit;
}

static int xrgov_init(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy;
	struct xrgov_tunables *tunables;
	int ret = 0;

	xr_cpufreq_remove_init_limit();

	/* State should be equivalent to EXIT */
	if (policy->governor_data)
		return 0;

	cpufreq_enable_fast_switch(policy);

	xg_policy = xrgov_policy_alloc(policy);
	if (!xg_policy) {
		ret = -ENOMEM;
		goto disable_fast_switch;
	}

	kthread_init_work(&xg_policy->work, xrgov_work);
	init_irq_work(&xg_policy->irq_work, xrgov_irq_work);
	mutex_init(&xg_policy->work_lock);

	tunables = xrgov_tunables_alloc(xg_policy);
	if (!tunables) {
		ret = -ENOMEM;
		goto stop_work;
	}

	tunables->rate_limit_us = cpufreq_policy_transition_delay_us(policy);
	tunables->above_hispeed_delay = default_above_hispeed_delay;
	tunables->nabove_hispeed_delay = ARRAY_SIZE(default_above_hispeed_delay);
	tunables->min_sample_time = default_min_sample_time;
	tunables->nmin_sample_time = ARRAY_SIZE(default_min_sample_time);
	tunables->hispeed_freq = DEFAULT_HISPEED_FREQ;
	tunables->hispeed_load = DEFAULT_HISPEED_LOAD;
	tunables->boostpulse_duration = DEFAULT_BOOSTPULSE_DURATION;
	tunables->boost_period = DEFAULT_BOOST_PERIOD;
	tunables->boostpulse_min_interval = DEFAULT_MIN_BOOSTPULSE_INTERVAL;
	tunables->overload_duration = DEFAULT_OVERLOAD_DURATION;
	tunables->target_loads = default_target_loads;
	tunables->ntarget_loads = ARRAY_SIZE(default_target_loads);
	tunables->timer_slack = DEFAULT_TIMER_SLACK;
	tunables->iowait_boost_step = IOWAIT_BOOST_INC_STEP;
	tunables->iowait_lower_limit = policy->cpuinfo.min_freq;
	tunables->iowait_upper_limit = policy->cpuinfo.max_freq;
	tunables->rtg_boost_freq = DEFAULT_HISPEED_FREQ;
	tunables->irq_boost_freq = DEFAULT_HISPEED_FREQ;
	tunables->tt_boost_freq = DEFAULT_HISPEED_FREQ;
	tunables->ed_boost_freq = policy->cpuinfo.max_freq;
	tunables->fl = false;
	tunables->pl = false;
	tunables->nl = true;
	tunables->pl_max_freq = policy->cpuinfo.max_freq;
	tunables->pl_step_limit = 0;

	spin_lock_init(&tunables->target_loads_lock);
	spin_lock_init(&tunables->above_hispeed_delay_lock);
	spin_lock_init(&tunables->min_sample_time_lock);

	policy->governor_data = xg_policy;
	xg_policy->tunables = tunables;
	xresgov_tunables_restore(policy);

	ret = kobject_init_and_add(&tunables->attr_set.kobj, &xrgov_tunables_ktype,
				   get_governor_parent_kobj(policy), "%s",
				   xres_gov.name);
	if (ret)
		goto fail;

	return 0;

fail:
	kobject_put(&tunables->attr_set.kobj);
	policy->governor_data = NULL;

stop_work:
	xrgov_work_stop(xg_policy);
	xrgov_policy_free(xg_policy);

disable_fast_switch:
	cpufreq_disable_fast_switch(policy);

	pr_err("initialization failed (error %d)\n", ret);
	return ret;
}

static void xrgov_exit(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy = policy->governor_data;
	struct xrgov_tunables *tunables = xg_policy->tunables;

	if (policy_is_inactive(policy))
		return;

	xresgov_tunables_save(policy, tunables);

	gov_attr_set_put(&tunables->attr_set, &xg_policy->tunables_hook);
	policy->governor_data = NULL;

	xrgov_work_stop(xg_policy);
	xrgov_policy_free(xg_policy);
	cpufreq_disable_fast_switch(policy);
}

static void xrgov_slack_timer_cb(struct timer_list *timer)
{
	int cpu = smp_processor_id();
	struct cpufreq_policy *policy = 0;
	unsigned long flags;

	policy = cpufreq_cpu_get(cpu);
	if (policy == NULL)
		return;

	if (policy->cur > policy->min) {
		raw_spin_lock_irqsave(&cpu_rq(cpu)->__lock, flags);
		xresgov_run_callback(cpu, WALT_CPUFREQ_BOOST_CHECK);
		raw_spin_unlock_irqrestore(&cpu_rq(cpu)->__lock, flags);
	}

	cpufreq_cpu_put(policy);
}

static int xrgov_start(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy = policy->governor_data;
	unsigned int cpu = -1;

	xg_policy->freq_update_delay_ns	=
			xg_policy->tunables->rate_limit_us * NSEC_PER_USEC;
	xg_policy->overload_duration_ns =
			xg_policy->tunables->overload_duration * NSEC_PER_MSEC;
	xg_policy->next_freq = policy->cur;
	xg_policy->cached_raw_freq = policy->cur;
	xg_policy->work_in_progress = false;
	xg_policy->limits_changed = false;
	xg_policy->need_freq_update = false;

	for_each_cpu(cpu, policy->cpus) {
		struct xrgov_cpu *xg_cpu = &per_cpu(xrgov_cpu, cpu);

		memset(xg_cpu, 0, sizeof(*xg_cpu));
		xg_cpu->xg_policy		= xg_policy;
		xg_cpu->cpu			= cpu;
		xg_cpu->iowait_boost_pending	= false;
		xg_cpu->last_idle_sum_time	= get_cpu_idle_time(xg_cpu->cpu,
							 &(xg_cpu->last_idle_update_time), 0);
	}

	timer_setup(&xg_policy->pol_slack_timer, xrgov_slack_timer_cb, 0);

	for_each_cpu(cpu, policy->cpus) {
		struct xrgov_cpu *xg_cpu = &per_cpu(xrgov_cpu, cpu);

		xresgov_add_callback(cpu, &xg_cpu->cb, xrgov_update_freq);
	}

	atomic_set(&xg_policy->governor_enabled, 1);

	return 0;
}

static void xrgov_stop(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy = policy->governor_data;
	unsigned int cpu;

	if (xg_policy == NULL)
		return;

	atomic_set(&xg_policy->governor_enabled, 0);

	for_each_cpu(cpu, policy->cpus)
		xresgov_remove_callback(cpu);
	synchronize_rcu();
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	del_timer_sync(&xg_policy->pol_slack_timer);
#else
	timer_delete_sync(&xg_policy->pol_slack_timer);
#endif
	irq_work_sync(&xg_policy->irq_work);
	kthread_cancel_work_sync(&xg_policy->work);
}

static void xrgov_limits(struct cpufreq_policy *policy)
{
	struct xrgov_policy *xg_policy = policy->governor_data;
	unsigned long lock_flag = 0;

	if (!policy->fast_switch_enabled) {
		mutex_lock(&xg_policy->work_lock);
		cpufreq_policy_apply_limits(policy);
		mutex_unlock(&xg_policy->work_lock);
	} else {
		raw_spin_lock_irqsave(&xg_policy->update_lock, lock_flag);
		cpufreq_driver_fast_switch(policy, policy->cur);
		raw_spin_unlock_irqrestore(&xg_policy->update_lock, lock_flag);
	}

	xg_policy->limits_changed = true;
}

struct cpufreq_governor xres_gov = {
	.name			= "xres",
	.owner			= THIS_MODULE,
	.flags			= CPUFREQ_GOV_DYNAMIC_SWITCHING,
	.init			= xrgov_init,
	.exit			= xrgov_exit,
	.start			= xrgov_start,
	.stop			= xrgov_stop,
	.limits			= xrgov_limits,
};

static int __init xres_init(void)
{
	int ret;

	ret = xrgov_kthread_create();
	if (ret) {
		pr_err("worker thread create failed, %d\n", ret);
		return ret;
	}

	ret = cpufreq_register_governor(&xres_gov);
	if (ret) {
		pr_err("gov register failed, %d\n", ret);
		return ret;
	}

	return 0;
}
module_init(xres_init);

MODULE_AUTHOR("Xring Cpu&Sched");
MODULE_DESCRIPTION("cpufreq XRing Energy Scaling governor");
MODULE_LICENSE("GPL");
MODULE_SOFTDEP("pre: sched-walt");
