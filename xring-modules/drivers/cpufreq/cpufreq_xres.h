/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef _CPUFREQ_XRES_H
#define _CPUFREQ_XRES_H
#include "../cpu_sched/walt/walt.h"
#include <linux/sched/cpufreq.h>
#include <uapi/linux/sched/types.h>
#include <linux/sched/clock.h>
#include <linux/kernel.h>
#include <linux/cpumask.h>
#include <linux/sched.h>
#include <linux/pm_qos.h>
#include "xr_cpufreq.h"

struct xrgov_tunables {
	struct gov_attr_set	attr_set;
	unsigned int		rate_limit_us;

	spinlock_t	above_hispeed_delay_lock;
	unsigned int	*above_hispeed_delay;
	int		nabove_hispeed_delay;

	spinlock_t	min_sample_time_lock;
	unsigned int	*min_sample_time;
	int		nmin_sample_time;

	unsigned int	hispeed_freq;
	unsigned int	hispeed_load;

	/* Duration of a boot pulse in usecs */
	unsigned int	boostpulse_duration;
	unsigned int	boostpulse_min_interval;

	unsigned int	overload_duration;

	/*Duration of a boost_period in usecs*/
	unsigned int	boost_period;

	spinlock_t	target_loads_lock;
	unsigned int	*target_loads;
	int		ntarget_loads;

	unsigned int	timer_slack;

	unsigned int	adaptive_low_freq;
	unsigned int	adaptive_high_freq;

	bool		io_is_busy;

	unsigned int	pl_max_freq;
	unsigned int	pl_step_limit;

	unsigned int	iowait_boost_step;
	unsigned int	iowait_upper_limit;
	unsigned int	iowait_lower_limit;

	unsigned int	rtg_boost_freq;
	unsigned int	irq_boost_freq;
	unsigned int	ed_boost_freq;
	unsigned int	tt_boost_freq;

	bool	fl;
	bool	pl;
	bool	nl;

};

struct xrgov_policy {
	struct cpufreq_policy	*policy;
	struct xrgov_tunables	*tunables;
	struct list_head	tunables_hook;


	raw_spinlock_t		update_lock;
	atomic_t		governor_enabled;

	/* timestamp */
	u64	update_time;
	u64	freq_update_delay_ns;
	u64	last_freq_update_time;
	u64	overload_duration_ns;

	u64	hispeed_validate_time_ns;
	u64	floor_validate_time_ns;

	u64	boostpulse_endtime_ns;
	u64	edboost_endtime_ns;
	u64	ttboost_endtime_ns;
	u64	overload_endtime_ns;
	u64	hispeed_endtime_ns;

	u64	rtg_boost_time;

	/* protect slack timer */
	raw_spinlock_t timer_lock;
	/* policy slack timer */
	struct timer_list pol_slack_timer;

	unsigned int	next_freq;
	unsigned int	cached_raw_freq;
	unsigned int	driving_cpu;

	/* The next fields are only needed if fast switch cannot be used: */
	struct		irq_work irq_work;
	struct		kthread_work work;
	struct		mutex work_lock;

	bool		work_in_progress;
	bool		limits_changed;
	bool		need_freq_update;
	bool		rtg_freq_lock;
	bool		rtg_freq_switch;

	unsigned int	trigger_flags;
	/* exclude rtg boost */
	unsigned int	boost_flags;
	u64		boost_period;
	unsigned int	boost_freq;

};

struct xrgov_cpu {
	struct xrgov_policy	*xg_policy;
	struct xresgov_callback	cb;
	struct walt_cpu_load	walt_load;
	unsigned int		cpu;
	bool			iowait_boost_pending;
	unsigned int		iowait_boost_freq;
	u64			last_iowait;

	unsigned int		flags;
	u64			last_idle_sum_time;
	u64			last_idle_update_time;
	unsigned long		util;
	unsigned long		cache_raw_util;
	unsigned long		max;
	unsigned int		reason;
};

/* defaut value for xrgov_tunables */
#define DEFAULT_OVERLOAD_DURATION	(250)

/* Target load.  Lower values result in higher CPU speeds. */
#define DEFAULT_TARGET_LOAD	90
#define DEFAULT_RATE_LIMIT_US	(8 * USEC_PER_MSEC)

#define DEFAULT_HISPEED_LOAD	80
#define DEFAULT_HISPEED_FREQ	1800000 /* 1800MHz */

#define DEFAULT_BOOSTPULSE_DURATION	(120 * USEC_PER_MSEC)
#define DEFAULT_BOOST_PERIOD	(0 * USEC_PER_MSEC)
#define DEFAULT_MIN_BOOSTPULSE_INTERVAL	(500 * USEC_PER_MSEC)
#define DEFAULT_TIMER_SLACK		(4 * USEC_PER_MSEC)

#define IOWAIT_BOOST_INC_STEP	200000 /* 200MHz */
#define IOWAIT_BOOST_STEP_MAX	500000 /* 500MHz*/
#define IOWAIT_BOOST_CLEAR_NS	8000000 /* 8ms */

#define RTG_LOCK_LAG_TIME_NS	16000000 /* 16ms */

#define WORK_SPAN_LIMIT_NS	1000000 /* 1ms */

#define RESERVED_FLAGS		WALT_IRQ_BOOST
#define XRES_BOOST_FLAGS	(RESERVED_FLAGS | WALT_CPUFREQ_BOOST_UPDATE | \
				WALT_CPUFREQ_EARLY_DET | WALT_TOP_TASK_BOOST | \
				OVERLOAD_BOOST | WALT_CPUFREQ_HISPEED)

#define NEXT_FREQ_FLAGS		(WALT_CPUFREQ_UNBOOST | WALT_CPUFREQ_IC_MIGRATION_ADD | \
				 WALT_CPUFREQ_IC_MIGRATION_SUB | WALT_CPUFREQ_ROLLOVER | \
				 WALT_IRQ_UNBOOST | WALT_RTG_BOOST)

#define FAST_SWITCH_FLAG	1

#endif
