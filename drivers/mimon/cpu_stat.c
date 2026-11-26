// SPDX-License-Identifier: GPL-2.0
/*
 * cpu_stat.c - CPU statistics with per-CPU load and utilization tracking
 *
 * Each CPU independently manages its own window and history.
 * CPU Load: tick-based (nr_running_sum / tick_count).
 * CPU Util: kcpustat-based (busy_time / total_time).
 * Window start is aligned to whole seconds.
 *
 * NO_HZ handling: when querying, detect CPUs in NO_HZ idle and
 * compute window data on-the-fly without updating per-CPU state.
 * In NO_HZ phase, nr_running = 0 and CPU util ≈ 0.
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#define pr_fmt(fmt) "mimon: cpu_stat: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kernel_stat.h>
#include <linux/tick.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched.h>
#include <linux/math64.h>
#include <linux/jiffies.h>
#include <linux/sched/clock.h>
#include <linux/seqlock.h>
#include <linux/uaccess.h>

#include <kernel/sched/sched.h>

#include "cpu_stat.h"
#include "cpu_netlink.h"
#include "mimon_trace.h"

/* ---- Constants ---- */

#define CPUSTAT_SYSFS_MODE		0600
#define CPUSTAT_SYSFS_BUF_LEN		10
#define CPUSTAT_WINDOW_NS		1000000000ULL  /* 1 second in ns */

/* ---- Data structures ---- */

struct cpu_stat_per_cpu {
	u64 window_start_ns;
	u64 last_busy;
	u64 last_total;
	u64 nr_running_sum;
	unsigned int tick_count;
};

struct cpu_stat_cpu_snapshot {
	u64 busy_time;
	u64 total_time;
	u64 nr_running_sum;
	unsigned int tick_count;
};

struct cpu_stat_cpu_history {
	struct cpu_stat_cpu_snapshot history[CPUSTAT_HISTORY_SIZE];
	unsigned int idx;
	unsigned int count;
};

static struct cpu_stat_per_cpu per_cpu_data[CONFIG_NR_CPUS];
static struct cpu_stat_cpu_history per_cpu_history[CONFIG_NR_CPUS];

/* ---- Enable switch ---- */

static long cpustat_enable;

/* ---- Proc write params ---- */

struct cpu_stat_proc_param {
	unsigned int start_window;
	unsigned int window_count;
};

static struct cpu_stat_proc_param load_param;
static struct cpu_stat_proc_param util_param;
static DEFINE_SEQLOCK(param_seqlock);

/* ---- Helpers ---- */

static u64 align_to_second(u64 ns)
{
	return (ns / CPUSTAT_WINDOW_NS) * CPUSTAT_WINDOW_NS;
}

static u64 get_cpu_busy_time(int cpu)
{
	u64 busy;

	busy  = kcpustat_cpu(cpu).cpustat[CPUTIME_USER];
	busy += kcpustat_cpu(cpu).cpustat[CPUTIME_NICE];
	busy += kcpustat_cpu(cpu).cpustat[CPUTIME_SYSTEM];

	return busy;
}

static u64 get_cpu_total_time(int cpu)
{
	u64 total;

	total  = get_cpu_busy_time(cpu);
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_IDLE];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_IOWAIT];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_IRQ];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_SOFTIRQ];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_STEAL];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_GUEST];
	total += kcpustat_cpu(cpu).cpustat[CPUTIME_GUEST_NICE];

	return total;
}

/*
 * NO_HZ detection and window count.
 *
 * NO_HZ windows are those starting after window_start_ns + CPUSTAT_WINDOW_NS.
 * Only meaningful when CPU is confirmed to be in NO_HZ.
 */
static bool is_cpu_in_nohz(int cpu, u64 now)
{
	struct cpu_stat_per_cpu *pcpu = &per_cpu_data[cpu];
	u64 nohz_start_ns;

	if (pcpu->window_start_ns == 0)
		return false;

	if (now <= pcpu->window_start_ns)
		return false;

	nohz_start_ns = pcpu->window_start_ns + CPUSTAT_WINDOW_NS;
	return now > nohz_start_ns;
}

static unsigned int cpu_nohz_window_count(int cpu, u64 now)
{
	struct cpu_stat_per_cpu *pcpu = &per_cpu_data[cpu];
	u64 nohz_start_ns, elapsed;

	if (!is_cpu_in_nohz(cpu, now))
		return 0;

	nohz_start_ns = pcpu->window_start_ns + CPUSTAT_WINDOW_NS;
	elapsed = now - nohz_start_ns;

	/* ceil division: (elapsed + WINDOW_NS - 1) / WINDOW_NS */
	return (unsigned int)div64_u64(elapsed + CPUSTAT_WINDOW_NS - 1,
				       CPUSTAT_WINDOW_NS);
}

/* ---- Procfs: avg_cpu_load ---- */

static int avg_cpu_load_proc_show(struct seq_file *m, void *v)
{
	unsigned int start_window, window_count;
	unsigned int idx, i, cpu;
	u64 total_sum, avg_x100;
	unsigned int total_ticks;
	unsigned int seq;
	u64 now;

	do {
		seq = read_seqbegin(&param_seqlock);
		start_window = load_param.start_window;
		window_count = load_param.window_count;
	} while (read_seqretry(&param_seqlock, seq));

	if (window_count == 0) {
		seq_printf(m, "error: echo parameters first, e.g. echo \"0 5\" > /proc/mimon/cpu_stat/avg_cpu_load\n");
		return -EINVAL;
	}

	now = sched_clock();

	for_each_online_cpu(cpu) {
		struct cpu_stat_per_cpu *pcpu = &per_cpu_data[cpu];
		struct cpu_stat_cpu_history *hist = &per_cpu_history[cpu];
		unsigned int nohz_count;

		nohz_count = cpu_nohz_window_count(cpu, now);

		total_sum = 0;
		total_ticks = 0;

		for (i = 0; i < window_count; i++) {
			unsigned int win = start_window + i;

			if (nohz_count > 0 && win < nohz_count) {
				/* NO_HZ window: nr_running = 0 */
				continue;
			} else if (win == nohz_count) {
				/* Last active window or current window: pcpu data */
				if (pcpu->tick_count > 0) {
					total_sum += pcpu->nr_running_sum;
					total_ticks += pcpu->tick_count;
				}
			} else {
				/* Historical window: read from history */
				unsigned int hist_offset = win - nohz_count - 1;

				if (hist_offset < hist->count) {
					idx = (hist->idx + CPUSTAT_HISTORY_SIZE
					       - hist_offset) %
					       CPUSTAT_HISTORY_SIZE;
					total_sum += hist->history[idx].nr_running_sum;
					total_ticks += hist->history[idx].tick_count;
				}
			}
		}

		if (total_ticks > 0) {
			avg_x100 = div64_u64(total_sum * 100, total_ticks);
		} else {
			avg_x100 = 0;
		}

		seq_printf(m, "cpu%u:%llu.%02llu\n", cpu,
			   avg_x100 / 100, avg_x100 % 100);
	}

	return 0;
}

static int avg_cpu_load_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, avg_cpu_load_proc_show, NULL);
}

static ssize_t avg_cpu_load_proc_write(struct file *file,
				       const char __user *buf,
				       size_t count, loff_t *ppos)
{
	char kbuf[32];
	unsigned int start_window, window_count;
	int ret;

	if (!is_netlink_caller())
		return -EPERM;

	if (count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	kbuf[count] = '\0';

	ret = sscanf(kbuf, "%u %u", &start_window, &window_count);
	if (ret != 2 || window_count == 0)
		return -EINVAL;

	if (start_window > CPUSTAT_HISTORY_SIZE ||
	    window_count > CPUSTAT_HISTORY_SIZE + 1 - start_window)
		return -EINVAL;

	write_seqlock(&param_seqlock);
	load_param.start_window = start_window;
	load_param.window_count = window_count;
	write_sequnlock(&param_seqlock);

	return count;
}

const struct proc_ops avg_cpu_load_proc_ops = {
	.proc_open = avg_cpu_load_proc_open,
	.proc_read = seq_read,
	.proc_write = avg_cpu_load_proc_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

/* ---- Procfs: avg_cpu_util ---- */

static int avg_cpu_util_proc_show(struct seq_file *m, void *v)
{
	unsigned int start_window, window_count;
	unsigned int idx, i, cpu;
	u64 busy_sum, total_sum, avg_percent;
	unsigned int seq;
	u64 now;

	do {
		seq = read_seqbegin(&param_seqlock);
		start_window = util_param.start_window;
		window_count = util_param.window_count;
	} while (read_seqretry(&param_seqlock, seq));

	if (window_count == 0) {
		seq_printf(m, "error: echo parameters first, e.g. echo \"0 5\" > /proc/mimon/cpu_stat/avg_cpu_util\n");
		return -EINVAL;
	}

	now = sched_clock();

	for_each_online_cpu(cpu) {
		struct cpu_stat_per_cpu *pcpu = &per_cpu_data[cpu];
		struct cpu_stat_cpu_history *hist = &per_cpu_history[cpu];
		unsigned int nohz_count;

		nohz_count = cpu_nohz_window_count(cpu, now);

		busy_sum = 0;
		total_sum = 0;

		for (i = 0; i < window_count; i++) {
			unsigned int win = start_window + i;

			if (nohz_count > 0 && win < nohz_count) {
				/* NO_HZ window: CPU idle, busy ≈ 0 */
				busy_sum += 0;
				total_sum += CPUSTAT_WINDOW_NS;
			} else if (win == nohz_count) {
				/* Last active window or current window: kcpustat delta */
				if (pcpu->tick_count > 0) {
					u64 cur_busy = get_cpu_busy_time(cpu);
					u64 cur_total = get_cpu_total_time(cpu);

					busy_sum += cur_busy - pcpu->last_busy;
					total_sum += cur_total - pcpu->last_total;
				}
			} else {
				/* Historical window: read from history */
				unsigned int hist_offset = win - nohz_count - 1;

				if (hist_offset < hist->count) {
					idx = (hist->idx + CPUSTAT_HISTORY_SIZE
					       - hist_offset) %
					       CPUSTAT_HISTORY_SIZE;
					busy_sum += hist->history[idx].busy_time;
					total_sum += hist->history[idx].total_time;
				}
			}
		}

		if (total_sum > 0) {
			avg_percent = div64_u64(busy_sum * 10000, total_sum);
		} else {
			avg_percent = 0;
		}

		seq_printf(m, "cpu%u:%llu.%02llu\n", cpu,
			   avg_percent / 100, avg_percent % 100);
	}

	return 0;
}

static int avg_cpu_util_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, avg_cpu_util_proc_show, NULL);
}

static ssize_t avg_cpu_util_proc_write(struct file *file,
				       const char __user *buf,
				       size_t count, loff_t *ppos)
{
	char kbuf[32];
	unsigned int start_window, window_count;
	int ret;

	if (!is_netlink_caller())
		return -EPERM;

	if (count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	kbuf[count] = '\0';

	ret = sscanf(kbuf, "%u %u", &start_window, &window_count);
	if (ret != 2 || window_count == 0)
		return -EINVAL;

	if (start_window > CPUSTAT_HISTORY_SIZE ||
	    window_count > CPUSTAT_HISTORY_SIZE + 1 - start_window)
		return -EINVAL;

	write_seqlock(&param_seqlock);
	util_param.start_window = start_window;
	util_param.window_count = window_count;
	write_sequnlock(&param_seqlock);

	return count;
}

const struct proc_ops avg_cpu_util_proc_ops = {
	.proc_open = avg_cpu_util_proc_open,
	.proc_read = seq_read,
	.proc_write = avg_cpu_util_proc_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

/* ---- Sysfs interface: /sys/kernel/mimon/cpustat/ ---- */

static ssize_t cpustat_enable_show(struct kobject *kobj,
				   struct kobj_attribute *attr, char *buf)
{
	if (!buf)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%ld\n", READ_ONCE(cpustat_enable));
}

static ssize_t cpustat_enable_store(struct kobject *kobj,
				    struct kobj_attribute *attr,
				    const char *buf, size_t count)
{
	unsigned long val;
	int ret;
	unsigned int cpu;

	if (!buf)
		return -EINVAL;

	ret = kstrtoul(buf, 0, &val);
	if (ret)
		return -EINVAL;

	if (val) {
		if (!READ_ONCE(cpustat_enable)) {
			memset(per_cpu_data, 0, sizeof(per_cpu_data));
			memset(per_cpu_history, 0, sizeof(per_cpu_history));

			/* Initialize last_busy/last_total for all CPUs */
			for_each_online_cpu(cpu) {
				per_cpu_data[cpu].last_busy = get_cpu_busy_time(cpu);
				per_cpu_data[cpu].last_total = get_cpu_total_time(cpu);
			}
		}
	}

	WRITE_ONCE(cpustat_enable, val);
	return count;
}

struct kobj_attribute cpustat_enable_attr =
	__ATTR(enable, CPUSTAT_SYSFS_MODE,
	       cpustat_enable_show, cpustat_enable_store);

/* ---- Public API ---- */

void cpu_stat_scheduler_tick(void *data, struct rq *rq)
{
	unsigned int cpu = rq->cpu;
	struct cpu_stat_per_cpu *pcpu = &per_cpu_data[cpu];
	struct cpu_stat_cpu_history *hist = &per_cpu_history[cpu];
	u64 now, elapsed;

	if (!READ_ONCE(cpustat_enable))
		return;

	now = sched_clock();

	/* Handle clock rollback */
	if (unlikely(now < pcpu->window_start_ns)) {
		/* Reset window start on large backwards jump */
		if (pcpu->window_start_ns - now > CPUSTAT_WINDOW_NS) {
			pcpu->window_start_ns = align_to_second(now);
			pcpu->last_busy = get_cpu_busy_time(cpu);
			pcpu->last_total = get_cpu_total_time(cpu);
			pcpu->nr_running_sum = 0;
			pcpu->tick_count = 0;
		}
		return;
	}

	/* Record window start time and initial kcpustat values */
	if (pcpu->tick_count == 0 && pcpu->window_start_ns == 0) {
		pcpu->window_start_ns = align_to_second(now);
		pcpu->last_busy = get_cpu_busy_time(cpu);
		pcpu->last_total = get_cpu_total_time(cpu);
	}

	/* Check if window expired */
	elapsed = now - pcpu->window_start_ns;
	if (elapsed >= CPUSTAT_WINDOW_NS) {
		u64 cur_busy = get_cpu_busy_time(cpu);
		u64 cur_total = get_cpu_total_time(cpu);
		u64 busy_time = cur_busy - pcpu->last_busy;
		u64 total_time = cur_total - pcpu->last_total;
		unsigned int next_idx;
		unsigned int windows_elapsed;

		/* Write current window to history */
		next_idx = (hist->idx + 1) % CPUSTAT_HISTORY_SIZE;
		hist->history[next_idx].busy_time = busy_time;
		hist->history[next_idx].total_time = total_time;
		hist->history[next_idx].nr_running_sum = pcpu->nr_running_sum;
		hist->history[next_idx].tick_count = pcpu->tick_count;
		WRITE_ONCE(hist->idx, next_idx);

		if (hist->count < CPUSTAT_HISTORY_SIZE)
			WRITE_ONCE(hist->count, hist->count + 1);

		/* Calculate how many windows elapsed */
		windows_elapsed = div64_u64(elapsed, CPUSTAT_WINDOW_NS);

		/* Fill skipped windows with empty data */
		while (windows_elapsed > 1) {
			next_idx = (hist->idx + 1) % CPUSTAT_HISTORY_SIZE;
			memset(&hist->history[next_idx], 0,
			       sizeof(struct cpu_stat_cpu_snapshot));
			WRITE_ONCE(hist->idx, next_idx);

			if (hist->count < CPUSTAT_HISTORY_SIZE)
				WRITE_ONCE(hist->count, hist->count + 1);

			windows_elapsed--;
		}

		/* Reset per-CPU data for new window */
		pcpu->window_start_ns = align_to_second(now);
		pcpu->last_busy = cur_busy;
		pcpu->last_total = cur_total;
		pcpu->nr_running_sum = 0;
		pcpu->tick_count = 0;
	}

	/* Collect CPU Load data */
	pcpu->nr_running_sum += rq->nr_running;
	pcpu->tick_count++;
}

/* ---- Init / Exit ---- */

int cpu_stat_init(void)
{
	memset(per_cpu_data, 0, sizeof(per_cpu_data));
	memset(per_cpu_history, 0, sizeof(per_cpu_history));
	WRITE_ONCE(cpustat_enable, 0);

	pr_info("initialized\n");
	return 0;
}
