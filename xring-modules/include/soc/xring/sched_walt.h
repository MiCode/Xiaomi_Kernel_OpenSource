/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef _LINUX_SCHED_WALT_H
#define _LINUX_SCHED_WALT_H

#include <linux/version.h>
#include <linux/types.h>
#include <linux/spinlock_types.h>
#include <linux/cpumask.h>
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
#include <linux/sched/task.h>
#endif

enum pause_client {
	PAUSE_CORE_CTL	= 0x01,
	PAUSE_THERMAL	= 0x02,
	PAUSE_HYP		= 0x04,
	PAUSE_SBT		= 0x08,
	PAUSE_TEST		= 0x10,
};

#define NO_BOOST						0
#define FULL_THROTTLE_BOOST				1
#define CONSERVATIVE_BOOST				2
#define RESTRAINED_BOOST				3
#define STORAGE_BOOST					4
#define FULL_THROTTLE_BOOST_DISABLE		(-1)
#define CONSERVATIVE_BOOST_DISABLE		(-2)
#define RESTRAINED_BOOST_DISABLE		(-3)
#define STORAGE_BOOST_DISABLE			(-4)
#define MAX_NUM_BOOST_TYPE				(STORAGE_BOOST + 1)

#define MAX_CPUS_PER_CLUSTER			6
#define MAX_CLUSTERS					4
#define MAX_TRACKERS					10

#define WALT_NR_CPUS					10
#define RAVG_HIST_SIZE					5
/* wts->bucket_bitmask needs to be updated if NUM_BUSY_BUCKETS > 16 */
#define NUM_BUSY_BUCKETS				16
#define NUM_BUSY_BUCKETS_SHIFT			4

struct core_ctl_notif_data {
	unsigned int nr_big;
	unsigned int coloc_load_pct;
	unsigned int ta_util_pct[MAX_CLUSTERS];
	unsigned int cur_cap_pct[MAX_CLUSTERS];
};

struct walt_related_thread_group {
	int			id;
	raw_spinlock_t		lock;
	struct list_head	tasks;
	struct list_head	list;
	bool			skip_min;
	bool			xr_lock_freq;
	struct rcu_head		rcu;
	u64			last_update;
	u64			downmigrate_ts;
	u64			start_ktime_ts;
	cpumask_t		xr_prefer_cpus;
	u32			xr_ed_run_thres;
	u32			xr_ed_wait_thres;
	u32			xr_ed_first_run_thres;
	u64			xr_window_start;
	u64			xr_prev_window_time;
	u64			xr_util;
	u64			xr_prev_running_load;
	u64			xr_prev_running_exec;
	u64			xr_curr_running_load;
	u64			xr_curr_running_exec;
	u64			xr_curr_window_cpu[WALT_NR_CPUS];
	u64			xr_prev_window_cpu[WALT_NR_CPUS];
};

struct walt_task_struct {
	/*
	 * 'mark_start' marks the beginning of an event (task waking up, task
	 * starting to execute, task being preempted) within a window
	 *
	 * 'sum' represents how runnable a task has been within current
	 * window. It incorporates both running time and wait time and is
	 * frequency scaled.
	 *
	 * 'sum_history' keeps track of history of 'sum' seen over previous
	 * RAVG_HIST_SIZE windows. Windows where task was entirely sleeping are
	 * ignored.
	 *
	 * 'demand' represents maximum sum seen over previous
	 * sysctl_sched_ravg_hist_size windows. 'demand' could drive frequency
	 * demand for tasks.
	 *
	 * 'curr_window_cpu' represents task's contribution to cpu busy time on
	 * various CPUs in the current window
	 *
	 * 'prev_window_cpu' represents task's contribution to cpu busy time on
	 * various CPUs in the previous window
	 *
	 * 'curr_window' represents the sum of all entries in curr_window_cpu
	 *
	 * 'prev_window' represents the sum of all entries in prev_window_cpu
	 *
	 * 'pred_demand_scaled' represents task's current predicted cpu busy time
	 * in terms of 1024 units
	 *
	 * 'busy_buckets' groups historical busy time into different buckets
	 * used for prediction
	 *
	 * 'demand_scaled' represents task's demand scaled to 1024
	 *
	 * 'prev_on_rq' tracks enqueue/dequeue of a task for error conditions
	 * 0 = nothing, 1 = enqueued, 2 = dequeued
	 */
	u32				flags;
	u64				mark_start;
	u64				window_start;
	u64				xr_yield_time_sum;
	u64				xr_last_yield_ts;
	u64				xr_running_load_sum;
	u64				xr_running_exec_sum;
	u64				xr_last_exec_sum;
	u64				xr_last_load_sum;
	u64				xr_last_window_exec;
	u64				xr_last_window_load;
	u32				sum, demand;
	u32				coloc_demand;
	u32				sum_history[RAVG_HIST_SIZE];
	u16				sum_history_util[RAVG_HIST_SIZE];
	u32				curr_window_cpu[WALT_NR_CPUS];
	u32				prev_window_cpu[WALT_NR_CPUS];
	u32				curr_window, prev_window, history_window;
	u8				busy_buckets[NUM_BUSY_BUCKETS];
	u16				bucket_bitmask;
	u16				demand_scaled;
	u16				pred_demand_scaled;
	u64				active_time;
	int				boost;
	bool				wake_up_idle;
	bool				misfit;
	bool				rtg_high_prio;
	u64				boost_period;
	u64				boost_expires;
	u32				init_load_pct;
	u32				unfilter;
	u64				last_wake_ts;
	u64				last_enqueued_ts;
	u64				last_preempt_ts;
	struct walt_related_thread_group __rcu	*grp;
	struct list_head		grp_list;
	u64				cpu_cycles;
	bool				iowaited;
	int				prev_on_rq;
	int				prev_on_rq_cpu;
	int				cidx;
	int				load_boost;
	int64_t				boosted_task_load;
	int				prev_cpu;
	int				new_cpu;
	u8				enqueue_after_migration;
	cpumask_t			prior_mask;
	bool				preempt;
	u64				preempt_ts;
	u64				xr_runnable_sum;
	// MIUI ADD: Performance_BoostFramework
	int8_t				prefer_cluster_index;
	// END Performance_BoostFramework
};

#define VIP_PRIO_RESERVED	(5)
#if IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP)
extern void inherit_vip_prio(struct task_struct *src_p, struct task_struct *dst_p);
extern void restore_vip_prio(struct task_struct *p);
extern int set_vip_prio(struct task_struct *p, int prio, bool set_orig);
extern int get_vip_prio(struct task_struct *p);
#else /* CONFIG_XRING_SCHED_VIP || CONFIG_OS_CPU_SCHED_VIP */
static inline void inherit_vip_prio(struct task_struct *src_p, struct task_struct *dst_p)
{

}

static inline void restore_vip_prio(struct task_struct *p) { }
static inline int set_vip_prio(struct task_struct *p, int prio, bool set_orig) { return 0; }
static inline int get_vip_prio(struct task_struct *p) { return 0; }
#endif

#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)

enum task_boost_type {
	TASK_BOOST_NONE = 0,
	TASK_BOOST_ON_MID,
	TASK_BOOST_ON_MAX,
	TASK_BOOST_STRICT_MAX,
	TASK_BOOST_END,
};

/*
 * enumeration to set the flags variable
 * each index below represents an offset into
 * wts->flags
 */
enum walt_flags {
	WALT_INIT,
	WALT_TASK_DEAD,
	WALT_IDLE_TASK,
	MAX_WALT_FLAGS
};

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#define wts_to_ts(wts) ({ \
		void *__mptr = (void *)(wts); \
		((struct task_struct *)(__mptr - \
			offsetof(struct task_struct, android_vendor_data1))); })
#else
#define wts_to_ts(wts) ({ \
	void *__mptr = (void *)(wts); \
	(u64 *)wts == &vendor_data_pad[0] ? &init_task :\
	((struct task_struct *)(__mptr - \
		sizeof(struct task_struct))); })
#endif

static inline bool sched_get_wake_up_idle(struct task_struct *p)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *) p->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
#endif

	return wts->wake_up_idle;
}

static inline int sched_set_wake_up_idle(struct task_struct *p, bool wake_up_idle)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *) p->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
#endif

	wts->wake_up_idle = wake_up_idle;
	return 0;
}

static inline void set_wake_up_idle(bool wake_up_idle)
{
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct walt_task_struct *wts = (struct walt_task_struct *) current->android_vendor_data1;
#else
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(current);
#endif

	wts->wake_up_idle = wake_up_idle;
}

extern void walt_cpu_waking_up(unsigned int cpu_id, unsigned int interval);

extern int sched_lpm_disallowed_time(int cpu, u64 *timeout);
extern int set_task_boost(int boost, u64 period);

struct notifier_block;
extern void core_ctl_notifier_register(struct notifier_block *n);
extern void core_ctl_notifier_unregister(struct notifier_block *n);
extern int core_ctl_set_boost(bool boost);
#if IS_ENABLED(CONFIG_XRING_CORECTL)
extern int core_ctl_fast_eval(int cpu);
extern int core_ctl_request_resume(int idx, int number);
#endif
extern void walt_set_cpus_taken(struct cpumask *set);
extern void walt_unset_cpus_taken(struct cpumask *unset);
extern cpumask_t walt_get_cpus_taken(void);
extern void walt_get_cpus_in_state1(struct cpumask *cpus);

extern int walt_pause_cpus(struct cpumask *cpus, enum pause_client client);
extern int walt_resume_cpus(struct cpumask *cpus, enum pause_client client);
extern int walt_partial_pause_cpus(struct cpumask *cpus, enum pause_client client);
extern int walt_partial_resume_cpus(struct cpumask *cpus, enum pause_client client);
extern int sched_set_boost(int type);
extern u64 walt_sched_clock(void);
extern void walt_update_all_cpu(u64 timestamp);
extern void xr_get_task_running_sum(struct task_struct *p, u64 *load_sum, u64 *exec_sum);
extern int sched_set_group_id(struct task_struct *p, unsigned int group_id);
extern unsigned int sched_get_group_id(struct task_struct *p);
extern bool xr_is_rtg_freq_locked(const struct cpumask *query_cpus);

static inline void xr_update_em_table(int cpu, int em) { }

#else /* CONFIG_XRING_SCHED_WALT */

static inline int sched_lpm_disallowed_time(int cpu, u64 *timeout)
{
	return INT_MAX;
}
static inline int set_task_boost(int boost, u64 period)
{
	return 0;
}

static inline bool sched_get_wake_up_idle(struct task_struct *p)
{
	return false;
}

static inline int sched_set_wake_up_idle(struct task_struct *p, bool wake_up_idle)
{
	return 0;
}

static inline void set_wake_up_idle(bool wake_up_idle)
{
}

static inline int core_ctl_set_boost(bool boost)
{
	return 0;
}

static inline void core_ctl_notifier_register(struct notifier_block *n)
{
}

static inline void core_ctl_notifier_unregister(struct notifier_block *n)
{
}

static inline int walt_pause_cpus(struct cpumask *cpus, enum pause_client client)
{
	return 0;
}
static inline int walt_resume_cpus(struct cpumask *cpus, enum pause_client client)
{
	return 0;
}

static inline int walt_partial_pause_cpus(struct cpumask *cpus, enum pause_client client)
{
	return 0;
}
static inline int walt_partial_resume_cpus(struct cpumask *cpus, enum pause_client client)
{
	return 0;
}

static inline void walt_set_cpus_taken(struct cpumask *set)
{
}

static inline void walt_unset_cpus_taken(struct cpumask *unset)
{
}

static inline cpumask_t walt_get_cpus_taken(void)
{
	cpumask_t t = { CPU_BITS_NONE };
	return t;
}

static inline int sched_set_boost(int type)
{
	return -EINVAL;
}

static inline u64 walt_sched_clock(void)
{
	return 0;
}

static inline void walt_update_all_cpu(u64 timestamp)
{
}

static inline void xr_get_task_running_sum(struct task_struct *p, u64 *load_sum, u64 *exec_sum)
{
	if (load_sum != NULL)
		*load_sum = 0;
	if (exec_sum != NULL)
		*exec_sum = 0;
}

static inline int sched_set_group_id(struct task_struct *p, unsigned int group_id)
{
	return 0;
}

static inline unsigned int sched_get_group_id(struct task_struct *p)
{
	return 0;
}

static inline bool xr_is_rtg_freq_locked(const struct cpumask *query_cpus)
{
	return false;
}
#endif

#endif /* _LINUX_SCHED_WALT_H */
