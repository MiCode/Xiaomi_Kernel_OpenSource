// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/cpumask.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <linux/panic_notifier.h>
#include <linux/nmi.h>
#include <soc/xring/sched_walt.h>
#include "walt.h"

static struct dentry *xr_debugfs_sched;
static u32 xr_debug_group_id;

/***********************************************
 * VIP Sched debugfs
 */

#if IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP)
#define WR_BUF_LEN		64
static ssize_t vip_task_write(struct file *filp, const char __user *buf,
		size_t count, loff_t *ppos)
{
	char tmp[WR_BUF_LEN];
	size_t len;
	pid_t pid;
	int prio, ret;
	struct task_struct *p;

	len = min((int)count, WR_BUF_LEN - 1);
	if (copy_from_user(tmp, buf, len))
		return -EINVAL;

	tmp[len] = '\0';

	if (sscanf(tmp, "%d %d", &pid, &prio) != 2)
		return -EINVAL;

	pr_info("pid=%d, prio=%d\n", (int)pid, prio);

	rcu_read_lock();
	p = find_process_by_pid(pid);
	if (!p) {
		rcu_read_unlock();
		return -ESRCH;
	}

	get_task_struct(p);
	rcu_read_unlock();

	ret = set_vip_prio(p, prio, true);
	if (ret)
		pr_err("set vip prio failed\n");

	put_task_struct(p);

	return count;
}

static int vip_task_show(struct seq_file *filp, void *data)
{
	struct vip_task *vip;
	struct task_struct *q, *p;

	read_lock(&tasklist_lock);

	for_each_process_thread(q, p) {
		vip = task_to_vip(p);
		if (vip && vip->prio)
			seq_printf(filp, "task %d: prio=%d, cpumask=0x%lx\n",
					p->pid, vip->prio, cpumask_bits(p->cpus_ptr)[0]);
	}

	read_unlock(&tasklist_lock);

	return 0;
}

static int vip_task_open(struct inode *inode, struct file *filp)
{
	return single_open(filp, vip_task_show, inode->i_private);
}

static const struct file_operations vip_task_fops = {
	.open	= vip_task_open,
	.read	= seq_read,
	.write	= vip_task_write,
};

static void vip_build_debugfs(void)
{
	debugfs_create_file("vip_task", 0660, xr_debugfs_sched,
			NULL, &vip_task_fops);
}
#endif /* CONFIG_XRING_SCHED_VIP || CONFIG_OS_CPU_SCHED_VIP */

static int xr_related_group_show(struct seq_file *s, void *data)
{
	struct walt_related_thread_group *grp = NULL;
	struct walt_task_struct *wts = NULL;
	struct task_struct *p = NULL;
	u64 prev_util = 0;
	u64 prev_usage = 0;
	unsigned long flag;
	unsigned int i;
	u32 group_id = xr_debug_group_id;

	grp = get_related_thread_group(group_id);
	if (grp == NULL)
		return 0;

	seq_printf(s, "RTG %d tasks:\n", group_id);

	raw_spin_lock_irqsave(&grp->lock, flag);

	list_for_each_entry(wts, &grp->tasks, grp_list) {
		p = wts_to_ts(wts);
		seq_printf(s, "\t%d\n", p->pid);
	}
	seq_printf(s, "lock freq:\t%s\n", grp->xr_lock_freq ? "on" : "off");
	seq_printf(s, "prefer util:\t%llu\n", grp->xr_util);
	seq_printf(s, "prefer cpus:\t%*pb\n", cpumask_pr_args(&grp->xr_prefer_cpus));
	/* window time is a shifted value */
	seq_printf(s, "prev window:\t%llu ns\n",
			grp->xr_prev_window_time << SCHED_CAPACITY_SHIFT);
	if (grp->xr_prev_window_time) {
		prev_util = grp->xr_prev_running_load / grp->xr_prev_window_time;
		prev_usage = grp->xr_prev_running_exec / grp->xr_prev_window_time;
	}
	seq_printf(s, "prev util:\t%llu\n", prev_util);
	seq_printf(s, "prev usage:\t%llu%%\n",
			(prev_usage * 100) >> SCHED_CAPACITY_SHIFT);
	seq_printf(s, "prev load:\t%llu\n", grp->xr_prev_running_load);
	seq_printf(s, "prev exec:\t%llu ns\n", grp->xr_prev_running_exec);
	seq_printf(s, "curr load:\t%llu\n", grp->xr_curr_running_load);
	seq_printf(s, "curr exec:\t%llu ns\n", grp->xr_curr_running_exec);
	for (i = 0; i < WALT_NR_CPUS; i++) {
		seq_printf(s, "CPU%u:\n", i);
		seq_printf(s, "\tprev load:\t%llu\n", grp->xr_prev_window_cpu[i]);
		seq_printf(s, "\tcurr load:\t%llu\n", grp->xr_curr_window_cpu[i]);
	}
	seq_printf(s, "ed running threshold:\t%u\n", grp->xr_ed_run_thres);
	seq_printf(s, "ed first running threshold:\t%u\n", grp->xr_ed_first_run_thres);
	seq_printf(s, "ed runnable threshold:\t%u\n", grp->xr_ed_wait_thres);

	raw_spin_unlock_irqrestore(&grp->lock, flag);

	return 0;
}

DEFINE_SHOW_ATTRIBUTE(xr_related_group);

/*
 * Ease the printing of nsec fields:
 */
static long long nsec_high(unsigned long long nsec)
{
	if ((long long)nsec < 0) {
		nsec = -nsec;
		do_div(nsec, 1000000);
		return -nsec;
	}
	do_div(nsec, 1000000);

	return nsec;
}

static unsigned long nsec_low(unsigned long long nsec)
{
	if ((long long)nsec < 0)
		nsec = -nsec;

	return do_div(nsec, 1000000);
}

#define SPLIT_NS(x) nsec_high(x), nsec_low(x)

static void sched_print_rt_rq(int cpu, struct rt_rq *rt_rq)
{
	pr_cont("\n");
	pr_cont("rt_rq[%d]:\n", cpu);

#define P(x) \
	pr_cont("  .%-30s: %lld\n", #x, (long long)(rt_rq->x))
#define PU(x) \
	pr_cont("  .%-30s: %lu\n", #x, (unsigned long)(rt_rq->x))
#define PN(x) \
	pr_cont("  .%-30s: %lld.%06ld\n", #x, SPLIT_NS(rt_rq->x))

	PU(rt_nr_running);

#ifdef CONFIG_RT_GROUP_SCHED
	P(rt_throttled);
	PN(rt_time);
	PN(rt_runtime);
#endif

#undef PN
#undef PU
#undef P
}

#define for_each_rt_rq(rt_rq, iter, rq) \
	for ((void) iter, rt_rq = &rq->rt; rt_rq; rt_rq = NULL)

static void sched_print_rt_stats(int cpu)
{
	struct rt_rq *iter;
	struct rt_rq *rt_rq;

	rcu_read_lock();
	for_each_rt_rq(rt_rq, iter, cpu_rq(cpu))
		sched_print_rt_rq(cpu, rt_rq);
	rcu_read_unlock();
}

static void
print_task(struct rq *rq, struct task_struct *p)
{
	if (task_current(rq, p))
		pr_cont(">R");
	else
		pr_cont(" %c", task_state_to_char(p));

	pr_cont("%15s %5d %9lld.%06ld %9lld.%06ld %9lld %5d ",
			p->comm, task_pid_nr(p),
			SPLIT_NS(p->se.vruntime),
			SPLIT_NS(p->se.sum_exec_runtime),
			(long long)(p->nvcsw + p->nivcsw),
			p->prio);

	pr_cont("    %*pb %5d", cpumask_pr_args(p->cpus_ptr), p->policy);
	pr_cont("\n");
}

static void print_rq(struct rq *rq, int rq_cpu)
{
	struct task_struct *g, *p;

	pr_cont("\n");
	pr_cont("runnable tasks:\n");
	pr_cont("-------------------------------------------------------"
			"------------------------------------------------------\n");

	rcu_read_lock();
	for_each_process_thread(g, p) {
		if (task_cpu(p) != rq_cpu ||
				READ_ONCE(p->__state) != TASK_RUNNING ||
				!walt_rt_task(p))
			continue;

		print_task(rq, p);
	}
	rcu_read_unlock();
}

static void print_cpu(int cpu)
{
	struct rq *rq = cpu_rq(cpu);

	pr_cont("cpu#%d\n", cpu);

#define P(x)                                \
	do {                                    \
		if (sizeof(rq->x) == 4)                     \
			pr_cont("  .%-30s: %d\n", #x, (int)(rq->x));  \
		else                                \
			pr_cont("  .%-30s: %lld\n", #x, (long long)(rq->x));\
	} while (0)

#define PN(x) \
	pr_cont("  .%-30s: %lld.%06ld\n", #x, SPLIT_NS(rq->x))

	P(nr_running);
	P(nr_switches);
	P(nr_uninterruptible);
	pr_cont("  .%-30s: %ld\n", "curr->pid", (long)(task_pid_nr(rq->curr)));
	PN(clock);
	PN(clock_task);
#undef P
#undef PN

	sched_print_rt_stats(cpu);
	print_rq(rq, cpu);
	pr_cont("\n");
}

static void sched_panic_dump(void)
{
	int cpu;

	for_each_possible_cpu(cpu) {
		touch_softlockup_watchdog();
		print_cpu(cpu);
	}
}

static bool should_dump(void)
{
	return true;
}

static int sched_panic_handler(struct notifier_block *this,
		unsigned long event, void *ptr)
{
	if (should_dump())
		sched_panic_dump();

	return NOTIFY_DONE;
}

static struct notifier_block sched_panic_block = {
	.notifier_call = sched_panic_handler,
	.priority = INT_MAX - 1,
};

void xr_sched_init_debug(void)
{
	int ret;

	xr_debugfs_sched = debugfs_create_dir("xr_sched", NULL);

	debugfs_create_file("group_info", 0440, xr_debugfs_sched,
			NULL, &xr_related_group_fops);
	debugfs_create_u32("group_id", 0640, xr_debugfs_sched,
			&xr_debug_group_id);

#if IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP)
	vip_build_debugfs();
#endif

	ret = atomic_notifier_chain_register(&panic_notifier_list, &sched_panic_block);
	if (ret)
		pr_err("xr_sched register panic notifier failed\n");
}
