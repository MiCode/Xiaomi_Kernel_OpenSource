// SPDX-License-Identifier: GPL-2.0
/*
 * cpu_load_monitor.c - CPU load monitor
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#define pr_fmt(fmt) "mimon: cpuload: " fmt

#include <linux/cpufreq.h>
#include <linux/cpumask.h>
#include <linux/kernel.h>
#include <linux/kernel_stat.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/tick.h>
#include <linux/mutex.h>

#include <kernel/sched/sched.h>
#include "cpu_netlink.h"
#include "cpu_time_stats.h"
#include "mimon_trace.h"

#ifndef PROC_CPUMASK_BIG
#define PROC_CPUMASK_BIG	6
#endif

/*
 * Thresholds and timing constants
 */
#define HIGHLOAD_VALUE			98
#define HIGHLOAD_PERCENT		100
#define HIGHLOAD_TIMER_RATE		5
#define HIGHLOAD_HIGH_THRESHOLD		4
#define HIGHLOAD_LOW_THRESHOLD		0

#define HIGHLOAD_DETECT_PERIOD		1000000		/* us */
#define HIGHLOAD_PROC_DURING		4000000		/* us */
#define HIGHLOAD_PROC_PERIOD		400000		/* us */

#define HIGHLOAD_BIG_HIGHCYCLE		6
#define HIGHLOAD_BIG_LOWCYCLE		3

#define HIGHLOAD_CPUSET_ROOT_UP		95
#define HIGHLOAD_CPUSET_ROOT_DOWN	60
#define HIGHLOAD_CPUSET_BG_UP		95
#define HIGHLOAD_CPUSET_BG_DOWN		60

#define HIGHLOAD_MAX_PIDS		16

#define HIGHLOAD_PROC_THRESHOLD_MAX	1024
#define HIGHLOAD_PROC_THRESHOLD_ROOT	4
#define HIGHLOAD_PROC_THRESHOLD_BG	5
#define HIGHLOAD_PROC_THRESHOLD_BIG	5

#define HIGHLOAD_FREQS_THRESHOLD_DEF	40
#define HIGHLOAD_FREQS_THRESHOLD_MAX	100

#define HIGHLOAD_SYSFS_MODE		0600
#define HIGHLOAD_SYSFS_BUF_LEN		10

/*
 * Types
 */
enum highload_level {
	LOAD_LOW	= 1,
	LOAD_HIGH	= 2,
};

enum highload_type {
	LOAD_ALL	= 0,
	LOAD_CPUSET_ROOT,
	LOAD_CPUSET_BG,
	LOAD_CLUSTER_BIG,
	NR_LOAD_TYPES
};

enum highload_switch_bit {
	LOAD_SWITCH_DEFAULT	= 0,
	LOAD_SWITCH_ROOT,
	LOAD_SWITCH_BG,
	LOAD_SWITCH_BIGCORE,
};

struct highload_data {
	int	cmd;
	int	pid[HIGHLOAD_MAX_PIDS];
};

struct highload_action {
	u64	bits_high;
	u64	bits_type;
};

struct highload_pid_node {
	struct rb_node	node;
	pid_t		pid;
	int		count;
};

struct highload_pid_mgr {
	int			idx;
	int			nr_max;
	struct highload_pid_node *pool;
	struct rb_root		root;
	struct highload_data	data;
};

/*
 * Static data
 */
static int highload_nr_intervals;
static int highload_proc_elapsed;
static int highload_cnt[NR_LOAD_TYPES];
static int highload_last_status[NR_LOAD_TYPES];
static int highload_cycle_high_cnt[NR_LOAD_TYPES];
static int highload_cycle_normal_cnt[NR_LOAD_TYPES];
static int highload_cycle_count[NR_LOAD_TYPES];

static unsigned long highload_switch;
static struct delayed_work highload_detect_work;
static struct delayed_work highload_proc_work;
static unsigned long highload_cpumask_bg = 0x0000000cUL;
static unsigned long highload_cpumask_root = 0x000000ffUL;
static unsigned long highload_cpumask_big;

static unsigned int bigcore_cpu;
static unsigned int *bigcore_freqs_weight;
static u64 *bigcore_freqs_time;
static u64 *bigcore_freqs_time_last;
static int bigcore_freqs_len;
static unsigned int bigcore_freqs_threshold = HIGHLOAD_FREQS_THRESHOLD_DEF;
static bool bigcore_initialized;

static struct highload_action highload_action_bits;
static struct highload_pid_mgr highload_pid_mgr[NR_LOAD_TYPES];

static pid_t highload_top_pids[NR_LOAD_TYPES][HIGHLOAD_MAX_PIDS];
static int highload_top_pid_cnt[NR_LOAD_TYPES];

static u64 per_cpu_total[CONFIG_NR_CPUS];
static u64 per_cpu_busy[CONFIG_NR_CPUS];
static int per_cpu_online[CONFIG_NR_CPUS];

static DEFINE_MUTEX(enable_lock);

/* ---- Netlink notification helpers ---- */

static inline void highload_action_set(u32 type, bool is_high)
{
	highload_action_bits.bits_type |= BIT(type);

	if (is_high)
		highload_action_bits.bits_high |= BIT(type);
}

static void highload_notify_high(u32 type, int nr, const int *pids)
{
	struct highload_data msg;
	int i;

	memset(&msg, 0, sizeof(msg));
	msg.cmd = (type << 1) - 1;

	if (nr > HIGHLOAD_MAX_PIDS)
		nr = HIGHLOAD_MAX_PIDS;

	for (i = 0; i < nr; i++)
		msg.pid[i] = pids[i];

	send_to_user(PROC_LOAD, sizeof(msg) / sizeof(int), (int *)&msg);
}

static void highload_notify_low(u32 type)
{
	struct highload_data msg;

	memset(&msg, 0, sizeof(msg));
	msg.cmd = (type << 1);
	send_to_user(PROC_LOAD, sizeof(msg) / sizeof(int), (int *)&msg);
}

static int highload_notify_netlink(int data)
{
	int dt[] = { data };

	return send_to_user(CPU_HIGH_LOAD, 1, dt);
}

static void highload_notify_cpumask_big(unsigned long mask)
{
	int dt[] = { (int)mask };

	send_to_user(PROC_CPUMASK_BIG, 1, dt);
	pr_info("cpumask_big=0x%lx\n", mask);
}

/*
 * detect_bigcore_cpumask - auto-detect big-core CPUs based on capacity
 *
 * Iterates all online CPUs and identifies those with the highest
 * arch_scale_cpu_capacity (typically 1024 for big cores). Works
 * correctly for all topologies (4+4, 6+2, 1+3+4, etc.).
 */
static unsigned long detect_bigcore_cpumask(void)
{
	unsigned int cpu;
	unsigned long max_cap = 0;
	unsigned long mask = 0;

	/* First pass: find the maximum capacity */
	for_each_possible_cpu(cpu) {
		unsigned long cap = arch_scale_cpu_capacity(cpu);

		if (cap > max_cap)
			max_cap = cap;
	}

	if (!max_cap)
		return 0;

	/* Second pass: collect all CPUs with max capacity */
	for_each_possible_cpu(cpu) {
		if (arch_scale_cpu_capacity(cpu) == max_cap)
			mask |= BIT(cpu);
	}

	return mask;
}

static int highload_init_bigcore_freqs(void)
{
	struct cpufreq_policy *pol;
	struct cpufreq_frequency_table *pos;
	unsigned int len = 0;
	unsigned int last_freq;
	int i, mem_size;

	/* Use user-configured mask if available, otherwise auto-detect */
	if (!READ_ONCE(highload_cpumask_big)) {
		WRITE_ONCE(highload_cpumask_big, detect_bigcore_cpumask());
		if (!READ_ONCE(highload_cpumask_big)) {
			pr_err("failed to detect big-core cpumask\n");
			return -ENODEV;
		}
	}

	/* Pick the highest-numbered big-core CPU for freq table query */
	bigcore_cpu = fls(READ_ONCE(highload_cpumask_big)) - 1;

	pol = cpufreq_cpu_get(bigcore_cpu);
	if (!pol) {
		pr_err("cpufreq not ready for cpu%u\n", bigcore_cpu);
		return -ENODEV;
	}

	cpufreq_for_each_valid_entry(pos, pol->freq_table)
		len++;

	if (!len) {
		cpufreq_cpu_put(pol);
		return -ENODEV;
	}

	bigcore_freqs_len = len;

	last_freq = pol->freq_table[len - 1].frequency / 100;
	if (!last_freq) {
		cpufreq_cpu_put(pol);
		return -EINVAL;
	}

	mem_size = len * (sizeof(unsigned int) + sizeof(u64) + sizeof(u64));
	bigcore_freqs_weight = kzalloc(mem_size, GFP_KERNEL);
	if (!bigcore_freqs_weight) {
		cpufreq_cpu_put(pol);
		return -ENOMEM;
	}

	bigcore_freqs_time = (u64 *)(bigcore_freqs_weight + len);
	bigcore_freqs_time_last = bigcore_freqs_time + len;

	i = 0;
	cpufreq_for_each_valid_entry(pos, pol->freq_table)
		bigcore_freqs_weight[i++] = (pos->frequency / last_freq) + 1;

	bigcore_freqs_weight[len - 1] = 100;

	highload_notify_cpumask_big(READ_ONCE(highload_cpumask_big));

	cpufreq_cpu_put(pol);
	mimon_trace_format("bigcore_freqs init cpu=%u len=%u mask=0x%lx",
			   bigcore_cpu, len, READ_ONCE(highload_cpumask_big));
	pr_info("bigcore init: cpu=%u len=%u mask=0x%lx\n",
		bigcore_cpu, len, READ_ONCE(highload_cpumask_big));
	return 0;
}

/* ---- PID statistics rb-tree management ---- */

static struct highload_pid_node *highload_pid_alloc(u32 type)
{
	struct highload_pid_mgr *mgr = &highload_pid_mgr[type];

	if (mgr->idx >= mgr->nr_max - 1)
		return NULL;

	return &mgr->pool[mgr->idx++];
}

static void highload_pid_reset(u32 type)
{
	struct highload_pid_mgr *mgr;

	if (type >= NR_LOAD_TYPES)
		return;

	mgr = &highload_pid_mgr[type];
	memset(mgr->pool, 0, mgr->idx * sizeof(*mgr->pool));
	memset(&mgr->data, 0, sizeof(mgr->data));
	mgr->idx = 0;
	mgr->root = RB_ROOT;
}

static void highload_pid_insert(pid_t key, u32 type)
{
	struct highload_pid_mgr *mgr = &highload_pid_mgr[type];
	struct rb_node **link = &mgr->root.rb_node;
	struct rb_node *parent = NULL;
	struct highload_pid_node *entry;
	struct highload_pid_node *new;

	while (*link) {
		entry = container_of(*link, struct highload_pid_node, node);
		parent = *link;

		if (key < entry->pid) {
			link = &(*link)->rb_left;
		} else if (key > entry->pid) {
			link = &(*link)->rb_right;
		} else {
			entry->count++;
			return;
		}
	}

	new = highload_pid_alloc(type);
	if (!new)
		return;

	new->pid = key;
	new->count = 1;
	rb_link_node(&new->node, parent, link);
	rb_insert_color(&new->node, &mgr->root);
}

static int highload_pid_mgr_init(void)
{
	int i;

	for (i = 0; i < NR_LOAD_TYPES; i++) {
		struct highload_pid_mgr *mgr = &highload_pid_mgr[i];

		mgr->idx = 0;
		mgr->nr_max = (HIGHLOAD_PROC_DURING / HIGHLOAD_PROC_PERIOD)
				* CONFIG_NR_CPUS;
		mgr->pool = kmalloc_array(mgr->nr_max, sizeof(*mgr->pool),
					  GFP_KERNEL);
		if (!mgr->pool) {
			while (--i >= 0)
				kfree(highload_pid_mgr[i].pool);
			return -ENOMEM;
		}

		mgr->root = RB_ROOT;
		memset(mgr->pool, 0, mgr->nr_max * sizeof(*mgr->pool));
		memset(&mgr->data, 0, sizeof(mgr->data));
	}

	pr_info("pid manager init ok\n");
	return 0;
}

static void highload_pid_mgr_free(void)
{
	int i;

	for (i = 0; i < NR_LOAD_TYPES; i++) {
		kfree(highload_pid_mgr[i].pool);
		memset(&highload_pid_mgr[i], 0, sizeof(highload_pid_mgr[i]));
	}
}

/* ---- CPU time accounting ---- */

static u64 highload_get_idle_time(int cpu)
{
	u64 idle_time = -1ULL;

	if (cpu_online(cpu))
		idle_time = get_cpu_idle_time_us(cpu, NULL);

	if (idle_time == -1ULL)
		return kcpustat_cpu(cpu).cpustat[CPUTIME_IDLE];

	return idle_time * NSEC_PER_USEC;
}

static u64 highload_get_iowait_time(int cpu)
{
	u64 iowait_time = -1ULL;

	if (cpu_online(cpu))
		iowait_time = get_cpu_iowait_time_us(cpu, NULL);

	if (iowait_time == -1ULL)
		return kcpustat_cpu(cpu).cpustat[CPUTIME_IOWAIT];

	return iowait_time * NSEC_PER_USEC;
}

static void highload_snapshot_cpu_time(void)
{
	int i = 0;
	u64 total, busy;

	memset(per_cpu_online, 0, sizeof(per_cpu_online));

	for_each_online_cpu(i) {
		if (i >= CONFIG_NR_CPUS || i < 0)
			break;

		busy  = kcpustat_cpu(i).cpustat[CPUTIME_USER];
		busy += kcpustat_cpu(i).cpustat[CPUTIME_NICE];
		busy += kcpustat_cpu(i).cpustat[CPUTIME_SYSTEM];

		total  = busy;
		total += highload_get_idle_time(i);
		total += highload_get_iowait_time(i);
		total += kcpustat_cpu(i).cpustat[CPUTIME_IRQ];
		total += kcpustat_cpu(i).cpustat[CPUTIME_SOFTIRQ];
		total += kcpustat_cpu(i).cpustat[CPUTIME_STEAL];
		total += kcpustat_cpu(i).cpustat[CPUTIME_GUEST];
		total += kcpustat_cpu(i).cpustat[CPUTIME_GUEST_NICE];

		per_cpu_total[i] = total;
		per_cpu_busy[i] = busy;
		per_cpu_online[i] = 1;
	}
}

static void highload_calc_load(u64 *total, u64 *busy, unsigned long mask)
{
	u32 i;

	for (i = 0; i < CONFIG_NR_CPUS; i++) {
		if (!per_cpu_online[i])
			continue;
		if (!(BIT(i) & mask))
			continue;

		*total += per_cpu_total[i];
		*busy += per_cpu_busy[i];
	}
}

/* ---- Type-to-config mapping helpers ---- */

static unsigned long highload_type_to_mask(u32 type)
{
	switch (type) {
	case LOAD_CPUSET_ROOT:
		return READ_ONCE(highload_cpumask_root);
	case LOAD_CPUSET_BG:
		return READ_ONCE(highload_cpumask_bg);
	case LOAD_CLUSTER_BIG:
		return READ_ONCE(highload_cpumask_big);
	default:
		return 0;
	}
}

static int highload_type_to_threshold(u32 type)
{
	switch (type) {
	case LOAD_CPUSET_ROOT:
		return HIGHLOAD_PROC_THRESHOLD_ROOT;
	case LOAD_CPUSET_BG:
		return HIGHLOAD_PROC_THRESHOLD_BG;
	case LOAD_CLUSTER_BIG:
		return HIGHLOAD_PROC_THRESHOLD_BIG;
	default:
		return HIGHLOAD_PROC_THRESHOLD_MAX;
	}
}

/* ---- Load detection logic ---- */

static void highload_count_reset(void)
{
	highload_nr_intervals = 0;
	highload_cnt[LOAD_ALL] = 0;
	highload_cnt[LOAD_CPUSET_ROOT] = 0;
	highload_cnt[LOAD_CPUSET_BG] = 0;
	highload_cnt[LOAD_CLUSTER_BIG] = 0;
}

static void highload_cycle_reset(u32 type)
{
	highload_cycle_high_cnt[type] = 0;
	highload_cycle_normal_cnt[type] = 0;
	highload_cycle_count[type] = 0;
}

static bool highload_cycle_check_high(u32 type)
{
	bool ret = false;

	if (highload_last_status[type] == LOAD_HIGH &&
	    highload_cycle_high_cnt[type] >
	    HIGHLOAD_BIG_HIGHCYCLE * HIGHLOAD_HIGH_THRESHOLD) {
		mimon_trace_format("cycle HIGH type=%u high_cnt=%d",
				   type, highload_cycle_high_cnt[type]);
		pr_info("cycle sustained HIGH type=%u\n", type);
		highload_action_set(type, true);
		ret = true;
	}

	highload_cycle_reset(type);
	return ret;
}

static bool highload_cycle_check_low(u32 type)
{
	if (highload_last_status[type] != LOAD_HIGH)
		return false;

	if (highload_cycle_normal_cnt[type] >
	    HIGHLOAD_BIG_LOWCYCLE * HIGHLOAD_HIGH_THRESHOLD) {
		mimon_trace_format("cycle LOW type=%u normal_cnt=%d",
				   type, highload_cycle_normal_cnt[type]);
		pr_info("cycle sustained LOW type=%u\n", type);
		highload_last_status[type] = LOAD_LOW;
		highload_action_set(type, false);
		highload_cycle_reset(type);
		return true;
	}

	return false;
}

static bool highload_check_all(void)
{
	static int last_report = LOAD_LOW;
	static u64 last_total;
	static u64 last_busy;
	u64 total = 0, busy = 0, delta;
	bool reported = false;

	highload_calc_load(&total, &busy, 0xffffffffUL);
	delta = total - last_total;

	if (delta) {
		if ((busy - last_busy) * HIGHLOAD_PERCENT >=
		    HIGHLOAD_VALUE * delta)
			highload_cnt[LOAD_ALL]++;
	}

	if (highload_nr_intervals >= HIGHLOAD_TIMER_RATE) {
		if (highload_cnt[LOAD_ALL] >= HIGHLOAD_HIGH_THRESHOLD &&
		    last_report != LOAD_HIGH) {
			highload_notify_netlink(LOAD_HIGH);
			last_report = LOAD_HIGH;
			reported = true;
			mimon_trace_format("all-cpu HIGH cnt=%d busy=%llu total=%llu",
					   highload_cnt[LOAD_ALL], busy, total);
			pr_info("all-cpu HIGH cnt=%d\n", highload_cnt[LOAD_ALL]);
		} else if (highload_cnt[LOAD_ALL] == HIGHLOAD_LOW_THRESHOLD &&
			   last_report != LOAD_LOW) {
			highload_notify_netlink(LOAD_LOW);
			last_report = LOAD_LOW;
			reported = true;
			mimon_trace_format("all-cpu LOW cnt=%d busy=%llu total=%llu",
					   highload_cnt[LOAD_ALL], busy, total);
			pr_info("all-cpu LOW cnt=%d\n", highload_cnt[LOAD_ALL]);
		}
	}

	last_total = total;
	last_busy = busy;
	return reported;
}

static bool highload_check_masked(unsigned long mask, u32 type,
				  int thresh_up, int thresh_down)
{
	static u64 last_total[NR_LOAD_TYPES];
	static u64 last_busy[NR_LOAD_TYPES];
	u64 total = 0, busy = 0, delta, busy_pct;

	if (type >= NR_LOAD_TYPES)
		return false;

	highload_calc_load(&total, &busy, mask);

	delta = total - last_total[type];
	if (delta) {
		busy_pct = (busy - last_busy[type]) * HIGHLOAD_PERCENT;

		if (busy_pct >= (u64)thresh_up * delta) {
			highload_cnt[type]++;
			highload_cycle_high_cnt[type]++;
		}
		if (busy_pct < (u64)thresh_down * delta)
			highload_cycle_normal_cnt[type]++;
	}

	last_total[type] = total;
	last_busy[type] = busy;

	if (highload_nr_intervals < HIGHLOAD_TIMER_RATE)
		return false;

	highload_cycle_count[type]++;

	if (highload_cnt[type] >= HIGHLOAD_HIGH_THRESHOLD &&
	    highload_last_status[type] != LOAD_HIGH) {
		mimon_trace_format("masked HIGH type=%u mask=0x%lx cnt=%d busy=%llu total=%llu",
				   type, mask, highload_cnt[type], busy, total);
		pr_info("masked HIGH type=%u mask=0x%lx cnt=%d\n",
			type, mask, highload_cnt[type]);
		highload_last_status[type] = LOAD_HIGH;
		highload_action_set(type, true);
		highload_cycle_reset(type);
		return true;
	}

	if (!(highload_cycle_count[type] % HIGHLOAD_BIG_LOWCYCLE) &&
	    highload_cycle_check_low(type))
		return true;

	if (highload_cycle_count[type] >= HIGHLOAD_BIG_HIGHCYCLE &&
	    highload_cycle_check_high(type))
		return true;

	return false;
}

/* ---- Big-core frequency-weighted load detection ---- */

static void highload_check_bigcore_freqs(void)
{
	u64 delta_time, delta_freqs_time;
	ktime_t now;
	static ktime_t last;
	unsigned int threshold;
	int i, ret = 1;

	if (!bigcore_initialized)
		return;

	threshold = READ_ONCE(bigcore_freqs_threshold);

	now = ktime_get();
	delta_time = ktime_us_delta(now, last);
	last = now;

	ret = time_in_freq_get(bigcore_cpu, bigcore_freqs_time,
			       bigcore_freqs_len);
	if (ret)
		return;

	delta_freqs_time = 0;
	for (i = 0; i < bigcore_freqs_len; i++) {
		u64 freq_delta;

		if (bigcore_freqs_weight[i] < threshold)
			continue;

		freq_delta = bigcore_freqs_time[i] - bigcore_freqs_time_last[i];
		delta_freqs_time += freq_delta * bigcore_freqs_weight[i];
		bigcore_freqs_time_last[i] = bigcore_freqs_time[i];
	}

	if (delta_freqs_time > delta_time * threshold) {
		mimon_trace_format("bigcore HIGH freq_load=%llu dt=%llu thresh=%u",
				   delta_freqs_time, delta_time, threshold);
		pr_info("bigcore HIGH freq_load=%llu dt=%llu\n",
			delta_freqs_time, delta_time);
		highload_action_set(LOAD_CLUSTER_BIG, true);
		highload_last_status[LOAD_CLUSTER_BIG] = LOAD_HIGH;
	} else if (highload_last_status[LOAD_CLUSTER_BIG] != LOAD_LOW) {
		mimon_trace_format("bigcore LOW freq_load=%llu dt=%llu thresh=%u",
				   delta_freqs_time, delta_time, threshold);
		highload_action_set(LOAD_CLUSTER_BIG, false);
		highload_last_status[LOAD_CLUSTER_BIG] = LOAD_LOW;
	}
}

/* ---- Process statistics collection ---- */

/*
 * highload_sample_threads - sample per-thread (tid) on big-core CPUs
 *
 * Unlike highload_sample_tasks which samples by tgid (process level),
 * big-core monitoring tracks individual threads for finer granularity.
 */
static void highload_sample_threads(u32 type)
{
	unsigned long mask = highload_type_to_mask(type);
	pid_t local_pid = current->pid;
	u32 cpu;

	for (cpu = 0; cpu < CONFIG_NR_CPUS; cpu++) {
		struct task_struct *p;
		struct rq *rq;
		pid_t tid;

		if (!cpu_online(cpu))
			continue;
		if (!(BIT(cpu) & mask))
			continue;

		rq = cpu_rq(cpu);
		if (!rq)
			continue;

		rcu_read_lock();
		p = rcu_dereference(rq->curr);
		if (p)
			get_task_struct(p);
		rcu_read_unlock();

		if (!p)
			continue;

		tid = p->pid;
		put_task_struct(p);

		if (!tid || tid == local_pid)
			continue;

		highload_pid_insert(tid, type);
	}
}

static void highload_sample_tasks(u32 type)
{
	unsigned long mask = highload_type_to_mask(type);
	pid_t local_pid = current->pid;
	u32 cpu;

	for (cpu = 0; cpu < CONFIG_NR_CPUS; cpu++) {
		struct task_struct *p;
		struct rq *rq;
		pid_t tgid;

		if (!cpu_online(cpu))
			continue;
		if (!(BIT(cpu) & mask))
			continue;

		rq = cpu_rq(cpu);
		if (!rq)
			continue;

		rcu_read_lock();
		p = rcu_dereference(rq->curr);
		if (p)
			get_task_struct(p);
		rcu_read_unlock();

		if (!p)
			continue;

		tgid = p->tgid;
		put_task_struct(p);

		if (!tgid || tgid == local_pid)
			continue;

		highload_pid_insert(tgid, type);
	}
}

static void highload_proc_report_low(void)
{
	u32 type;

	for (type = 1; type < NR_LOAD_TYPES; type++) {
		if (!(highload_action_bits.bits_type & BIT(type)))
			continue;
		if (highload_action_bits.bits_high & BIT(type))
			continue;

		pr_info("clear pids nr=%d type=%u\n",
			highload_top_pid_cnt[type], type);
		highload_notify_low(type);

		memset(highload_top_pids[type], 0,
		       sizeof(highload_top_pids[type]));
		highload_pid_reset(type);
		highload_top_pid_cnt[type] = 0;
	}
}

static void highload_proc_report_high(u32 type)
{
	struct highload_pid_mgr *mgr;
	struct highload_pid_node *entry;
	int threshold, i, idx;

	if (type >= NR_LOAD_TYPES)
		return;

	mgr = &highload_pid_mgr[type];
	threshold = highload_type_to_threshold(type);

	for (i = 0, entry = mgr->pool; i < mgr->idx; i++, entry++) {
		if (entry->count <= threshold)
			continue;

		pr_info("pid=%d count=%d type=%u\n",
			entry->pid, entry->count, type);

		if (highload_top_pid_cnt[type] < HIGHLOAD_MAX_PIDS) {
			idx = highload_top_pid_cnt[type]++;
			highload_top_pids[type][idx] = entry->pid;
		}
	}

	pr_info("report type=%u nr_pids=%d\n",
		type, highload_top_pid_cnt[type]);

	if (highload_top_pid_cnt[type]) {
		mimon_trace_format("report_high type=%u nr_pids=%d top_pid=%d",
				   type, highload_top_pid_cnt[type],
				   highload_top_pids[type][0]);
		highload_notify_high(type, highload_top_pid_cnt[type],
				     highload_top_pids[type]);
	}

	highload_pid_reset(type);
	memset(highload_top_pids[type], 0, sizeof(highload_top_pids[type]));
	highload_top_pid_cnt[type] = 0;
}

/* ---- Periodic work functions ---- */

static void highload_proc_work_fn(struct work_struct *work)
{
	u32 type;

	mimon_trace_format("enter highload_proc_work_fn\n");

	if (!highload_proc_elapsed)
		highload_proc_report_low();

	highload_proc_elapsed += HIGHLOAD_PROC_PERIOD;

	for (type = 1; type < NR_LOAD_TYPES; type++) {
		if (!(highload_action_bits.bits_type & BIT(type)))
			continue;
		if (!(highload_action_bits.bits_high & BIT(type)))
			continue;

		/* Big-core uses thread-level sampling; others use task-level */
		if (type == LOAD_CLUSTER_BIG)
			highload_sample_threads(type);
		else
			highload_sample_tasks(type);

		if (highload_proc_elapsed >= HIGHLOAD_PROC_DURING)
			highload_proc_report_high(type);
	}

	if (highload_proc_elapsed >= HIGHLOAD_PROC_DURING) {
		highload_proc_elapsed = 0;
	} else {
		schedule_delayed_work_on(0, &highload_proc_work,
					usecs_to_jiffies(HIGHLOAD_PROC_PERIOD));
	}

	mimon_trace_format("exit highload_proc_work_fn\n");
}

static void highload_detect_work_fn(struct work_struct *work)
{
	mimon_trace_format("enter highload_detect_work_fn\n");

	++highload_nr_intervals;

	if (highload_nr_intervals >= HIGHLOAD_TIMER_RATE) {
		highload_action_bits.bits_type = 0;
		highload_action_bits.bits_high = 0;
	}

	highload_snapshot_cpu_time();

	if (highload_switch & BIT(LOAD_SWITCH_DEFAULT)) {
		if (highload_check_all())
			goto out;
	}

	if (highload_switch & BIT(LOAD_SWITCH_ROOT))
		highload_check_masked(highload_type_to_mask(LOAD_CPUSET_ROOT),
				      LOAD_CPUSET_ROOT,
				      HIGHLOAD_CPUSET_ROOT_UP,
				      HIGHLOAD_CPUSET_ROOT_DOWN);

	if (highload_switch & BIT(LOAD_SWITCH_BG))
		highload_check_masked(highload_type_to_mask(LOAD_CPUSET_BG),
				      LOAD_CPUSET_BG,
				      HIGHLOAD_CPUSET_BG_UP,
				      HIGHLOAD_CPUSET_BG_DOWN);

	if (highload_nr_intervals >= HIGHLOAD_TIMER_RATE) {
		if (highload_switch & BIT(LOAD_SWITCH_BIGCORE))
			highload_check_bigcore_freqs();

		if (highload_action_bits.bits_type)
			schedule_delayed_work_on(0, &highload_proc_work,
				usecs_to_jiffies(HIGHLOAD_PROC_PERIOD));
	}

out:
	if (highload_nr_intervals >= HIGHLOAD_TIMER_RATE)
		highload_count_reset();

	schedule_delayed_work(&highload_detect_work,
			      usecs_to_jiffies(HIGHLOAD_DETECT_PERIOD));

	mimon_trace_format("exit highload_detect_work_fn\n");
}

/* ---- Sysfs interface: /sys/kernel/highload/ ---- */

static ssize_t enable_show(struct kobject *kobj,
			    struct kobj_attribute *attr, char *buf)
{
	if (!buf)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%ld\n", highload_switch);
}

static ssize_t enable_store(struct kobject *kobj,
			     struct kobj_attribute *attr,
			     const char *buf, size_t count)
{
	unsigned long val;
	int ret;

	if (!buf)
		return -EINVAL;

	ret = kstrtoul(buf, 0, &val);
	if (ret)
		return -EINVAL;

	mutex_lock(&enable_lock);
	/* On-demand bigcore initialization when LOAD_SWITCH_BIGCORE is first enabled */
	if ((val & BIT(LOAD_SWITCH_BIGCORE)) && !bigcore_initialized) {
		ret = highload_init_bigcore_freqs();
		if (ret == 0) {
			ret = cpu_time_stats_init_bigcore(highload_cpumask_big);
			if (ret) {
				pr_warn("cpu_time_stats bigcore init failed: %d\n", ret);
				kfree(bigcore_freqs_weight);
				bigcore_freqs_weight = NULL;
				bigcore_freqs_time = NULL;
				bigcore_freqs_time_last = NULL;
				bigcore_freqs_len = 0;
				bigcore_initialized = false;
			} else {
				bigcore_initialized = true;
			}
		} else {
			pr_warn("bigcore freqs init failed: %d\n", ret);
		}
	}

	if (val) {
		if (!highload_switch)
			schedule_delayed_work(&highload_detect_work,
				usecs_to_jiffies(HIGHLOAD_DETECT_PERIOD));
	} else {
		if (highload_switch) {
			highload_count_reset();
			cancel_delayed_work_sync(&highload_detect_work);
		}
	}

	mimon_trace_format("enable switch=%lu->%lu", highload_switch, val);
	highload_switch = val;
	mutex_unlock(&enable_lock);
	return count;
}

struct kobj_attribute highload_enable_attr =
	__ATTR(enable, HIGHLOAD_SYSFS_MODE, enable_show, enable_store);

static ssize_t cpumask_root_show(struct kobject *kobj,
				 struct kobj_attribute *attr, char *buf)
{
	return sysfs_emit(buf, "%lx\n", READ_ONCE(highload_cpumask_root));
}

static ssize_t cpumask_root_store(struct kobject *kobj,
				  struct kobj_attribute *attr,
				  const char *buf, size_t count)
{
	unsigned long val;

	if (kstrtoul(buf, 16, &val))
		return -EINVAL;

	WRITE_ONCE(highload_cpumask_root, val);
	return count;
}

struct kobj_attribute highload_cpumask_root_attr =
	__ATTR(cpumask_root, HIGHLOAD_SYSFS_MODE,
	       cpumask_root_show, cpumask_root_store);

static ssize_t cpumask_bg_show(struct kobject *kobj,
			       struct kobj_attribute *attr, char *buf)
{
	return sysfs_emit(buf, "%lx\n", READ_ONCE(highload_cpumask_bg));
}

static ssize_t cpumask_bg_store(struct kobject *kobj,
				struct kobj_attribute *attr,
				const char *buf, size_t count)
{
	unsigned long val;

	if (kstrtoul(buf, 16, &val))
		return -EINVAL;

	WRITE_ONCE(highload_cpumask_bg, val);
	return count;
}

struct kobj_attribute highload_cpumask_bg_attr =
	__ATTR(cpumask_bg, HIGHLOAD_SYSFS_MODE,
	       cpumask_bg_show, cpumask_bg_store);

static ssize_t cpumask_big_show(struct kobject *kobj,
				struct kobj_attribute *attr, char *buf)
{
	return sysfs_emit(buf, "%lx\n", READ_ONCE(highload_cpumask_big));
}

static ssize_t cpumask_big_store(struct kobject *kobj,
				 struct kobj_attribute *attr,
				 const char *buf, size_t count)
{
	unsigned long val;

	if (kstrtoul(buf, 16, &val))
		return -EINVAL;

	WRITE_ONCE(highload_cpumask_big, val);
	mimon_trace_format("cpumask_big updated to 0x%lx", val);
	return count;
}

struct kobj_attribute highload_cpumask_big_attr =
	__ATTR(cpumask_big, HIGHLOAD_SYSFS_MODE,
	       cpumask_big_show, cpumask_big_store);

static ssize_t threshold_show(struct kobject *kobj,
			      struct kobj_attribute *attr, char *buf)
{
	if (!buf)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%u\n", READ_ONCE(bigcore_freqs_threshold));
}

static ssize_t threshold_store(struct kobject *kobj,
			       struct kobj_attribute *attr,
			       const char *buf, size_t count)
{
	long val;
	int ret;

	if (!buf)
		return -EINVAL;

	ret = kstrtol(buf, 0, &val);
	if (ret || val < 0 || val > HIGHLOAD_FREQS_THRESHOLD_MAX)
		return -EINVAL;

	WRITE_ONCE(bigcore_freqs_threshold, val);
	return count;
}

struct kobj_attribute highload_threshold_attr =
	__ATTR(threshold, HIGHLOAD_SYSFS_MODE, threshold_show, threshold_store);

/* ---- Init / Exit ---- */

int cpu_load_monitor_init(void)
{
	int ret, i;

	highload_nr_intervals = 0;
	highload_proc_elapsed = 0;

	ret = highload_pid_mgr_init();
	if (ret)
		goto err_pid;

	/* bigcore initialization is deferred to enable_store when
	 * LOAD_SWITCH_BIGCORE is first enabled via sysfs.
	 */

	INIT_DEFERRABLE_WORK(&highload_detect_work, highload_detect_work_fn);
	INIT_DEFERRABLE_WORK(&highload_proc_work, highload_proc_work_fn);

	for (i = 0; i < NR_LOAD_TYPES; i++)
		highload_last_status[i] = LOAD_LOW;

	pr_info("initialized\n");
	return 0;

err_pid:
	return ret;
}

void cpu_load_monitor_exit(void)
{
	cancel_delayed_work_sync(&highload_detect_work);
	cancel_delayed_work_sync(&highload_proc_work);

	kfree(bigcore_freqs_weight);
	bigcore_freqs_weight = NULL;
	bigcore_freqs_time = NULL;
	bigcore_freqs_time_last = NULL;
	bigcore_freqs_len = 0;

	highload_pid_mgr_free();
	pr_info("exited\n");
}