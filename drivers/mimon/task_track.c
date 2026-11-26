// SPDX-License-Identifier: GPL-2.0
/*
 * task_track_v2.c - Per-process running time tracking with dual-rbtree detection
 *
 * Hooks android_vh_scheduler_tick to track each process's running time.
 * Two independent windows (short and long) are monitored simultaneously.
 * When a process's running time exceeds the configured threshold percentage
 * within either window, it is inserted into the corresponding rbtree and a
 * TASK_CPU_OVERUSE notification is sent to userspace.
 *
 * Copyright (c) 2026 Xiaomi, Inc. All rights reserved.
 */

#include <linux/kconfig.h>

#if IS_ENABLED(CONFIG_MIMON_TASK_TRACK)

#define pr_fmt(fmt) "mimon: task_track: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/sched/clock.h>
#include <linux/slab.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/math64.h>
#include <linux/rcupdate.h>
#include <linux/workqueue.h>
#include <linux/spinlock.h>
#include <linux/hash.h>
#include <linux/hashtable.h>
#include <trace/hooks/sched.h>
#include <kernel/sched/sched.h>

#include "cpu_netlink.h"
#include "task_track.h"
#include "mimon_trace.h"

/* ---- Configurable parameters ---- */

static long task_track_enable;

/* Process-level parameters */
static long proc_short_window_ms;
static long proc_short_thresh_pct;
static long proc_long_window_multiplier = 3;
static long proc_long_thresh_pct;

#define TASK_TRACK_MAX_WINDOW_MS	(10 * 60 * 1000L)
#define TASK_TRACK_LONG_MULT_MIN	2L
#define TASK_TRACK_LONG_MULT_MAX	100L
#define TASK_TRACK_MAX_THRESH_PCT	(num_possible_cpus() * 100L)
#define TASK_TRACK_SYSFS_MODE		0600

/* Pre-computed threshold parameters, swapped via RCU */
struct task_track_params {
	u64 proc_short_ws_ns;
	u64 proc_short_thresh_ns;
	u64 proc_long_thresh_ns;
};

static struct task_track_params params_slots[2];
static struct task_track_params __rcu *active_params;
static DEFINE_MUTEX(params_lock);

static inline struct task_track_params *get_params(void)
{
	return rcu_dereference_sched(active_params);
}

/*
 * Recompute threshold values from user-facing parameters.
 * Must be called with params_lock held.
 */
static void recalculate_thresholds(void)
{
	struct task_track_params *old, *new_p;

	lockdep_assert_held(&params_lock);

	old = rcu_dereference_protected(active_params,
					lockdep_is_held(&params_lock));
	new_p = (old == &params_slots[0]) ? &params_slots[1] : &params_slots[0];

	/* Process-level thresholds */
	if (proc_short_window_ms > 0) {
		new_p->proc_short_ws_ns = (u64)proc_short_window_ms *
					   NSEC_PER_MSEC;
		new_p->proc_short_thresh_ns = (proc_short_thresh_pct > 0) ?
			div_u64(new_p->proc_short_ws_ns *
				proc_short_thresh_pct, 100) : 0;

		if (proc_long_window_multiplier >= TASK_TRACK_LONG_MULT_MIN) {
			new_p->proc_long_thresh_ns = (proc_long_thresh_pct > 0) ?
				div_u64(new_p->proc_short_ws_ns *
					proc_long_window_multiplier, 100) *
				proc_long_thresh_pct : 0;
		} else {
			new_p->proc_long_thresh_ns = 0;
		}
	} else {
		memset(new_p, 0, sizeof(*new_p));
	}

	rcu_assign_pointer(active_params, new_p);
}

/* ================================================================
 * Per-process tracking: hash table only (no rbtree)
 * ================================================================ */

#define SHORT_HISTORY_MAX  8  /* max long_window_multiplier value */
#define TT_GC_BATCH       128  /* max entries per GC scan */

/* Per-process window statistics (hash table entry) */
struct task_track_proc_stats {
	pid_t pid;
	uid_t uid;
	u8    last_cpu;		/* CPU where last tick was accounted */
	u8    hit;		/* GC counter: set to 2 on tick, -1 per short window, remove at 0 */
	u64   short_notified_at;   /* short notification timestamp (ns), 0 = not notified */
	u64   long_notified_at;    /* long notification timestamp (ns), 0 = not notified */
	atomic64_t short_running;
	u64 short_history[SHORT_HISTORY_MAX]; /* last N completed short windows */
	u64 short_last_idx;	/* Value of short_idx at last snapshot.
				 * When short_idx - short_last_idx > 0, process
				 * has missed windows and needs fill-zero + snapshot.
				 * 0 = never snapshotted (new entry).
				 */
	struct hlist_node node;
	struct rcu_head rcu;
};

/* Global manager */
static struct {
	DECLARE_HASHTABLE(ht, 8);	/* 256 buckets */
	spinlock_t lock;

	/* Global window start timestamps (ns), shared by all tasks/CPUs */
	u64 short_window_start;

	/* Window start offsets (ns), preserved across window advances */
	u64 short_offset;

	/* Global window cycle counter. Incremented on each window expiry.
	 * Used as ring buffer index for per-process short_history[].
	 * Compared with per-process short_last_idx to detect missed windows
	 * and trigger per-task fill-zero + snapshot.
	 */
	u64 short_idx;

	/* GC resume bucket: next bucket to scan on deferrable GC */
	u64 gc_next_bkt;

	/* Current number of tracked tasks */
	atomic64_t task_count;
} tt_mgr;

/* ---- Hash table operations ---- */

static struct task_track_proc_stats *tt_stats_lookup(pid_t pid)
{
	struct task_track_proc_stats *stats;

	hash_for_each_possible_rcu(tt_mgr.ht, stats, node,
				   hash_long(pid, 8)) {
		if (stats->pid == pid)
			return stats;
	}
	return NULL;
}

static struct task_track_proc_stats *tt_stats_insert(pid_t pid, uid_t uid,
						     u8 cpu)
{
	struct task_track_proc_stats *stats;

	stats = kmalloc(sizeof(*stats), GFP_ATOMIC);
	if (unlikely(!stats))
		return NULL;

	stats->pid = pid;
	stats->uid = uid;
	stats->last_cpu = cpu;
	stats->hit = 2;
	stats->short_notified_at = 0;
	stats->long_notified_at = 0;
	atomic64_set(&stats->short_running, 0);
	memset(stats->short_history, 0, sizeof(stats->short_history));
	stats->short_last_idx = 0;

	hash_add_rcu(tt_mgr.ht, &stats->node, hash_long(pid, 8));
	atomic64_inc(&tt_mgr.task_count);
	return stats;
}

/* ---- Init / free ---- */

static void tt_mgr_init(void)
{
	memset(&tt_mgr, 0, sizeof(tt_mgr));
}

/* ================================================================
 * Notification
 * ================================================================ */

struct notify_work_data {
	struct work_struct work;
	pid_t pid;
	uid_t uid;
	int cpu;
	long window_ms;
	long thresh_pct;
	int duration_type;
};

static struct workqueue_struct *notify_wq;
static struct delayed_work tt_gc_work;

static void notify_work_fn(struct work_struct *work)
{
	struct notify_work_data *nwd = container_of(work,
						    struct notify_work_data,
						    work);
	int data[6];

	data[0] = nwd->pid;
	data[1] = (int)nwd->uid;
	data[2] = clamp_t(int, nwd->window_ms, 0, INT_MAX);
	data[3] = clamp_t(int, nwd->thresh_pct, 0, INT_MAX);
	data[4] = nwd->cpu;
	data[5] = nwd->duration_type;

	send_to_user(TASK_CPU_OVERUSE, ARRAY_SIZE(data), data);

	mimon_trace_format("task_track: notify pid=%d uid=%d cpu=%d window=%ldms thresh=%ld%% type=%s",
			   nwd->pid, nwd->uid, nwd->cpu,
			   nwd->window_ms, nwd->thresh_pct,
			   nwd->duration_type == TASK_CPU_OVERUSE_SHORT_PROCESS ?
				"SHORT_PROC" : "LONG_PROC");
	kfree(nwd);
}

static void notify_overuse(pid_t pid, uid_t uid, int cpu, int duration_type)
{
	struct notify_work_data *nwd;

	nwd = kmalloc(sizeof(*nwd), GFP_ATOMIC);
	if (unlikely(!nwd)) {
		pr_warn_ratelimited("failed to alloc notify_work_data\n");
		return;
	}

	nwd->pid = pid;
	nwd->uid = uid;
	nwd->cpu = cpu;
	nwd->duration_type = duration_type;

	if (duration_type == TASK_CPU_OVERUSE_SHORT_PROCESS) {
		nwd->window_ms = proc_short_window_ms;
		nwd->thresh_pct = proc_short_thresh_pct;
	} else {
		nwd->window_ms = proc_short_window_ms *
				 proc_long_window_multiplier;
		nwd->thresh_pct = proc_long_thresh_pct;
	}

	INIT_WORK(&nwd->work, notify_work_fn);
	if (!queue_work(notify_wq, &nwd->work)) {
		pr_warn_ratelimited("failed to queue notify_work\n");
		kfree(nwd);
	} else {
		pr_info_ratelimited("task_track: notify pid=%d uid=%d cpu=%d type=%s\n",
				    pid, uid, cpu,
				    duration_type == TASK_CPU_OVERUSE_SHORT_PROCESS ?
				    "SHORT" : "LONG");
	}
}

/* ================================================================
 * Deferrable GC: remove inactive entries via trylock
 * ================================================================ */

static void tt_gc_fn(struct work_struct *work)
{
	struct task_track_proc_stats *s;
	struct hlist_node *tmp;
	unsigned long flags;
	int bkt;
	int scanned = 0;
	u64 start_bkt = tt_mgr.gc_next_bkt;

	if (!spin_trylock_irqsave(&tt_mgr.lock, flags))
		return;

	for (bkt = start_bkt; bkt < HASH_SIZE(tt_mgr.ht); bkt++) {
		hlist_for_each_entry_safe(s, tmp, &tt_mgr.ht[bkt], node) {
			s->hit--;
			if (s->hit == 0) {
				hash_del_rcu(&s->node);
				kfree_rcu(s, rcu);
				atomic64_dec(&tt_mgr.task_count);
			}
			if (++scanned >= TT_GC_BATCH) {
				tt_mgr.gc_next_bkt = bkt + 1;
				goto out;
			}
		}
	}

	/* Scanned all buckets, reset cursor */
	tt_mgr.gc_next_bkt = 0;

out:
	mimon_trace_format("task_track: gc scanned=%d task_count=%lld",
			   scanned, atomic64_read(&tt_mgr.task_count));
	spin_unlock_irqrestore(&tt_mgr.lock, flags);
}

/* ================================================================
 * Scheduler tick hook
 * ================================================================ */

void task_track_scheduler_tick(void *data, struct rq *rq)
{
	struct task_track_params *params;
	struct task_struct *p;
	struct task_struct *group_leader = NULL;
	struct task_track_proc_stats *ps;
	const struct cred *cred;
	u32 uid_val;
	u64 now;
	pid_t gpid;

	if (!READ_ONCE(task_track_enable))
		return;

	rcu_read_lock_sched();

	params = get_params();
	if (unlikely(!params) || likely(!params->proc_short_ws_ns))
		goto unlock;

	p = READ_ONCE(rq->curr);
	if (unlikely(!p) || p->pid == 0)
		goto unlock;

	/* Safely get group_leader reference to prevent use-after-free */
	rcu_read_lock();
	group_leader = rcu_dereference(p->group_leader);
	if (group_leader && !get_task_struct(group_leader)) {
		group_leader = NULL;
	}
	rcu_read_unlock();

	if (unlikely(!group_leader))
		goto unlock;

	/* Skip system processes (uid < 1000), cache uid for later use */
	cred = __task_cred(group_leader);
	if (unlikely(!cred))
		goto unlock_put;
	uid_val = cred->uid.val;
	if (unlikely(uid_val < 1000))
		goto unlock_put;

	gpid = group_leader->pid;

	/* ---- Hot path: lockless lookup + atomic accumulate ---- */
	ps = tt_stats_lookup(gpid);
	if (likely(ps)) {
		atomic64_add(TICK_NSEC, &ps->short_running);
		ps->last_cpu = raw_smp_processor_id();
		WRITE_ONCE(ps->hit, 2);
	}

	/* Read time early for window expiry pre-check on trylock failure */
	now = sched_clock();

	/* ---- Cold path: trylock with force-acquire on window expiry ---- */
	if (!spin_trylock(&tt_mgr.lock)) {
		u64 short_start = READ_ONCE(tt_mgr.short_window_start);

		if (!ps || (params->proc_short_ws_ns && short_start &&
				now - short_start >= params->proc_short_ws_ns)) {
			mimon_trace_format("task_track: trylock_force gpid=%d", gpid);
			spin_lock(&tt_mgr.lock);
		} else {
			goto unlock_put;
		}
	}

	/* Re-validate ps: it may have been deleted by GC between lockless
	 * lookup and spinlock acquisition.  Discard stale pointer.
	 */
	if (ps)
		ps = tt_stats_lookup(gpid);

	/* Insert new process if needed (rare, only first tick) */
	if (unlikely(!ps)) {
		ps = tt_stats_insert(gpid,
				     uid_val,
				     raw_smp_processor_id());
		if (ps) {
			mimon_trace_format("task_track: insert gpid=%d", gpid);
			atomic64_add(TICK_NSEC, &ps->short_running);
			ps->last_cpu = raw_smp_processor_id();
			WRITE_ONCE(ps->hit, 2);
		}
	}

	/* ---- Short window expiry: global notify scan + snapshot + GC ---- */
	if (tt_mgr.short_window_start && params->proc_short_ws_ns &&
		   now - tt_mgr.short_window_start >= params->proc_short_ws_ns) {
		u64 aligned;
		u64 elapsed = now - tt_mgr.short_window_start;
		u64 num_windows = elapsed / params->proc_short_ws_ns;

		/* Update short_idx by number of windows elapsed */
		tt_mgr.short_idx += num_windows;

		/* Update window start time using offset formula */
		aligned = (now / params->proc_short_ws_ns) *
			  params->proc_short_ws_ns + tt_mgr.short_offset;
		if (aligned > now)
			aligned -= params->proc_short_ws_ns;
		tt_mgr.short_window_start = aligned;

		mimon_trace_format("task_track: short_window_expired idx=%llu num_windows=%llu",
				   tt_mgr.short_idx, num_windows);
		pr_info("task_track: short_window_expired idx=%llu num_windows=%llu\n",
			tt_mgr.short_idx, num_windows);

		/* Schedule deferrable GC */
		queue_delayed_work(system_wq, &tt_gc_work, 0);
	}

	/* ---- Per-task: fill missed windows + snapshot ---- */
	if (ps && ps->short_last_idx < tt_mgr.short_idx) {
		u64 gap = tt_mgr.short_idx - ps->short_last_idx;

		/* Fill 0 for missed intermediate windows */
		if (gap > SHORT_HISTORY_MAX)
			memset(ps->short_history, 0, sizeof(ps->short_history));
		else if (gap > 1) {
			for (u64 w = 0; w < gap - 1; w++) {
				int ei = (ps->short_last_idx + w) & (SHORT_HISTORY_MAX - 1);
				ps->short_history[ei] = 0;
			}
		}

		/* Snapshot previous window's accumulated running time */
		int idx = (tt_mgr.short_idx - 1) & (SHORT_HISTORY_MAX - 1);
		u64 running = atomic64_xchg(&ps->short_running, 0);
		if (running > 0 && ps->short_history[idx] == 0)
			ps->short_history[idx] = running;

		ps->short_last_idx = tt_mgr.short_idx;
	}

	/* ---- Per-process: threshold check (only when window NOT expired) ---- */
	if (ps && tt_mgr.short_window_start
			&& now - tt_mgr.short_window_start < params->proc_short_ws_ns) {
		/* Short window threshold check */
		if (params->proc_short_thresh_ns) {
			u64 running = atomic64_read(&ps->short_running);

			if (ps->short_notified_at < tt_mgr.short_window_start &&
			    running >= params->proc_short_thresh_ns) {
				ps->short_notified_at = now;
				notify_overuse(ps->pid, ps->uid, ps->last_cpu,
					       TASK_CPU_OVERUSE_SHORT_PROCESS);
			}
		}

		/* Long window threshold check */
		if (params->proc_long_thresh_ns &&
		    ps->long_notified_at < tt_mgr.short_window_start) {
			int N = READ_ONCE(proc_long_window_multiplier);
			u64 total = atomic64_read(&ps->short_running);
			int i;

			if (N > SHORT_HISTORY_MAX)
				N = SHORT_HISTORY_MAX;
			for (i = 0; i < N; i++) {
				int idx = (tt_mgr.short_idx - 1 - i) & (SHORT_HISTORY_MAX - 1);
				total += ps->short_history[idx];
			}

			if (total >= params->proc_long_thresh_ns) {
				ps->long_notified_at = now;
				notify_overuse(ps->pid, ps->uid, ps->last_cpu,
					       TASK_CPU_OVERUSE_LONG_PROCESS);
			}
		}
	}

	spin_unlock(&tt_mgr.lock);

unlock_put:
	put_task_struct(group_leader);
unlock:
	rcu_read_unlock_sched();
}

/* ================================================================
 * Sysfs interface (process-level only)
 * ================================================================ */

static ssize_t task_track_enable_show(struct kobject *kobj,
				      struct kobj_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%ld\n", task_track_enable);
}

static ssize_t task_track_enable_store(struct kobject *kobj,
				       struct kobj_attribute *attr,
				       const char *buf, size_t count)
{
	long val;
	struct task_track_proc_stats *ps;
	struct hlist_node *tmp;
	unsigned long flags;
	int bkt;

	if (kstrtol(buf, 10, &val))
		return -EINVAL;
	if (val != 0 && val != 1)
		return -EINVAL;

	/* Reset window start times and calculate offsets when enabling.
	 * Do this BEFORE setting enable=1 so the tick hook never sees
	 * an enabled state with stale tt_mgr fields.
	 */
	if (val == 1) {
		u64 now = sched_clock();
		u64 short_ws_ns = (u64)READ_ONCE(proc_short_window_ms) *
				   NSEC_PER_MSEC;

		spin_lock_irqsave(&tt_mgr.lock, flags);
		tt_mgr.short_window_start = now;
		tt_mgr.short_idx = 0;
		tt_mgr.gc_next_bkt = 0;

		/* Calculate offsets: offset = now % ws_ns */
		tt_mgr.short_offset = short_ws_ns ? (now % short_ws_ns) : 0;
		spin_unlock_irqrestore(&tt_mgr.lock, flags);
	} else {
		spin_lock_irqsave(&tt_mgr.lock, flags);
		tt_mgr.short_window_start = 0;
		tt_mgr.short_idx = 0;
		tt_mgr.gc_next_bkt = 0;

		hash_for_each_safe(tt_mgr.ht, bkt, tmp, ps, node) {
			hash_del_rcu(&ps->node);
			kfree_rcu(ps, rcu);
			atomic64_dec(&tt_mgr.task_count);
		}
		spin_unlock_irqrestore(&tt_mgr.lock, flags);
	}

	WRITE_ONCE(task_track_enable, val);

	mimon_trace_format("task_track: enable=%ld", val);
	pr_info("task_track: enable=%ld\n", val);
	return count;
}

static ssize_t proc_short_window_ms_show(struct kobject *kobj,
					 struct kobj_attribute *attr,
					 char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%ld\n", proc_short_window_ms);
}

static ssize_t proc_short_window_ms_store(struct kobject *kobj,
					  struct kobj_attribute *attr,
					  const char *buf, size_t count)
{
	long val;

	if (kstrtol(buf, 10, &val))
		return -EINVAL;
	if (val <= 0 || val > TASK_TRACK_MAX_WINDOW_MS)
		return -EINVAL;

	mutex_lock(&params_lock);
	proc_short_window_ms = val;
	recalculate_thresholds();
	mutex_unlock(&params_lock);

	mimon_trace_format("task_track: proc_short_window_ms=%ld", val);
	pr_info("task_track: proc_short_window_ms=%ld\n", val);
	return count;
}

static ssize_t proc_short_thresh_pct_show(struct kobject *kobj,
					  struct kobj_attribute *attr,
					  char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%ld\n", proc_short_thresh_pct);
}

static ssize_t proc_short_thresh_pct_store(struct kobject *kobj,
					   struct kobj_attribute *attr,
					   const char *buf, size_t count)
{
	long val;

	if (kstrtol(buf, 10, &val))
		return -EINVAL;
	if (val < 0 || val > TASK_TRACK_MAX_THRESH_PCT)
		return -EINVAL;

	mutex_lock(&params_lock);
	proc_short_thresh_pct = val;
	recalculate_thresholds();
	mutex_unlock(&params_lock);

	mimon_trace_format("task_track: proc_short_thresh_pct=%ld", val);
	pr_info("task_track: proc_short_thresh_pct=%ld\n", val);
	return count;
}

static ssize_t proc_long_window_multiplier_show(struct kobject *kobj,
						struct kobj_attribute *attr,
						char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%ld\n",
			 proc_long_window_multiplier);
}

static ssize_t proc_long_window_multiplier_store(struct kobject *kobj,
						 struct kobj_attribute *attr,
						 const char *buf,
						 size_t count)
{
	long val;

	if (kstrtol(buf, 10, &val))
		return -EINVAL;
	if (val < TASK_TRACK_LONG_MULT_MIN || val > TASK_TRACK_LONG_MULT_MAX)
		return -EINVAL;

	mutex_lock(&params_lock);
	proc_long_window_multiplier = val;
	recalculate_thresholds();
	mutex_unlock(&params_lock);

	mimon_trace_format("task_track: proc_long_window_multiplier=%ld",
			   val);
	pr_info("task_track: proc_long_window_multiplier=%ld\n", val);
	return count;
}

static ssize_t proc_long_thresh_pct_show(struct kobject *kobj,
					 struct kobj_attribute *attr,
					 char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%ld\n", proc_long_thresh_pct);
}

static ssize_t proc_long_thresh_pct_store(struct kobject *kobj,
					  struct kobj_attribute *attr,
					  const char *buf, size_t count)
{
	long val;

	if (kstrtol(buf, 10, &val))
		return -EINVAL;
	if (val < 0 || val > TASK_TRACK_MAX_THRESH_PCT)
		return -EINVAL;

	mutex_lock(&params_lock);
	proc_long_thresh_pct = val;
	recalculate_thresholds();
	mutex_unlock(&params_lock);

	mimon_trace_format("task_track: proc_long_thresh_pct=%ld", val);
	pr_info("task_track: proc_long_thresh_pct=%ld\n", val);
	return count;
}

struct kobj_attribute task_track_enable_attr =
	__ATTR(enable, TASK_TRACK_SYSFS_MODE,
	       task_track_enable_show, task_track_enable_store);

struct kobj_attribute proc_short_window_ms_attr =
	__ATTR(proc_short_window_ms, TASK_TRACK_SYSFS_MODE,
	       proc_short_window_ms_show, proc_short_window_ms_store);

struct kobj_attribute proc_short_thresh_pct_attr =
	__ATTR(proc_short_thresh_pct, TASK_TRACK_SYSFS_MODE,
	       proc_short_thresh_pct_show, proc_short_thresh_pct_store);

struct kobj_attribute proc_long_window_multiplier_attr =
	__ATTR(proc_long_window_multiplier, TASK_TRACK_SYSFS_MODE,
	       proc_long_window_multiplier_show,
	       proc_long_window_multiplier_store);

struct kobj_attribute proc_long_thresh_pct_attr =
	__ATTR(proc_long_thresh_pct, TASK_TRACK_SYSFS_MODE,
	       proc_long_thresh_pct_show, proc_long_thresh_pct_store);

/* ================================================================
 * Module init / exit
 * ================================================================ */

int task_track_init(void)
{
	memset(params_slots, 0, sizeof(params_slots));
	rcu_assign_pointer(active_params, &params_slots[0]);

	notify_wq = alloc_workqueue("task_track_notify",
				    WQ_UNBOUND | WQ_HIGHPRI, 0);
	if (!notify_wq)
		return -ENOMEM;

	tt_mgr_init();
	spin_lock_init(&tt_mgr.lock);
	hash_init(tt_mgr.ht);

	INIT_DEFERRABLE_WORK(&tt_gc_work, tt_gc_fn);

	mutex_lock(&params_lock);
	recalculate_thresholds();
	mutex_unlock(&params_lock);

	pr_info("initialized: short_window=%ldms short_thresh=%ld%% long_mult=%ld long_thresh=%ld%%\n",
		proc_short_window_ms, proc_short_thresh_pct,
		proc_long_window_multiplier, proc_long_thresh_pct);
	return 0;
}

void task_track_free_task(void *unused, struct task_struct *tsk)
{
	struct task_track_proc_stats *s;
	unsigned long flags;

	/* Only care about process group leader exit */
	if (tsk->pid != tsk->tgid)
		return;

	spin_lock_irqsave(&tt_mgr.lock, flags);
	hash_for_each_possible(tt_mgr.ht, s, node,
			       hash_long(tsk->tgid, 8)) {
		if (s->pid == tsk->tgid) {
			hash_del_rcu(&s->node);
			kfree_rcu(s, rcu);
			atomic64_dec(&tt_mgr.task_count);
			break;
		}
	}
	spin_unlock_irqrestore(&tt_mgr.lock, flags);
}

void task_track_exit(void)
{
	struct task_track_proc_stats *s;
	struct hlist_node *tmp;
	unsigned long flags;
	int bkt;

	cancel_delayed_work_sync(&tt_gc_work);

	if (notify_wq) {
		flush_workqueue(notify_wq);
		destroy_workqueue(notify_wq);
		notify_wq = NULL;
	}

	/* Free all hash table entries.  At this point hooks have already been
	 * unregistered (unregister_hooks() runs before task_track_exit()), so
	 * no new entries can be inserted concurrently.  Use hash_del_rcu +
	 * kfree_rcu for safety even though tracepoint_synchronize has completed.
	 */
	spin_lock_irqsave(&tt_mgr.lock, flags);
	hash_for_each_safe(tt_mgr.ht, bkt, tmp, s, node) {
		hash_del_rcu(&s->node);
		kfree_rcu(s, rcu);
		atomic64_dec(&tt_mgr.task_count);
	}
	spin_unlock_irqrestore(&tt_mgr.lock, flags);

	pr_info("exited\n");
}

#endif /* IS_ENABLED(CONFIG_MIMON_TASK_TRACK) */