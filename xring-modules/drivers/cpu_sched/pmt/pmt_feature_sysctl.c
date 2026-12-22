// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#include <linux/sched.h>
#include <linux/sysctl.h>
#include <linux/capability.h>
#include <linux/cpumask.h>
#include <linux/topology.h>
#include <linux/sched/task.h>
#include <linux/sched/cputime.h>
#include <kernel/sched/sched.h>
#include <soc/xring/securelib/securec.h>
#include "pmt_feature.h"

#ifdef CONFIG_PROC_SYSCTL
DEFINE_STATIC_KEY_FALSE(sched_pmt);

unsigned int sysctl_pmt_invalid_interval_ns;
unsigned int sysctl_pmt_counter_window_policy = WINDOW_POLICY_RECENT;
unsigned int sysctl_pmt_counter_window_size[NR_SMT_MODE] = {PMT_WINDOW_SIZE, PMT_WINDOW_SIZE};
unsigned int sysctl_pmt_reverse_enabled;
unsigned int sysctl_pmt_reverse_default_val = 1;
unsigned int sysctl_pmt_forward_enabled;
unsigned int sysctl_pmt_forward_default_val = 1;
unsigned int sysctl_pmt_check_interval_ns = 3500000;
unsigned int sysctl_pmt_exclude_hv = 1;
unsigned int sysctl_pmt_exclude_idle;
unsigned int sysctl_pmt_exclude_kernel = 1;
unsigned int sysctl_pmt_nr_core_find = 10;
unsigned int sysctl_pmt_calc_feature_mode = 1;
#ifdef CONFIG_PMT_TASK_PERF
unsigned int sysctl_pmt_task_event_delta = 2000000;
unsigned int sysctl_pmt_task_event = INST_RETIRED;
pid_t        sysctl_pmt_task_event_pid;
#endif
static unsigned long *pmt_cpumask_bits = cpumask_bits(&sysctl_pmt_cpumask);

static void pmt_invalid_all_task(void)
{
	struct task_struct *g = NULL;
	struct task_struct *task = NULL;
	enum smt_mode smt;

	read_lock(&tasklist_lock);
	for_each_process_thread(g, task) {
		for (smt = 0; smt < NR_SMT_MODE; smt++) {
			if (TASK_PMT_INFO(task) == NULL)
				break;
#ifdef CONFIG_PMT_COUNTER_WINDOW
			struct pmt_counter_queue *queue = &TASK_PMT_INFO(task)->window.queue[smt];
			(void)memset_s(queue, sizeof(*queue), 0, sizeof(*queue));
			queue->size = 1;
#endif
			TASK_PMT_INFO(task)->valid[smt] = false;
		}
	}
	read_unlock(&tasklist_lock);
}

static DEFINE_MUTEX(state_lock);
static int set_pmt_state(bool enabled, const struct cpumask *new_mask)
{
	int ret = 0;
	int state;

	if (enabled && !new_mask)
		return -EINVAL;

	cpus_read_lock();
	mutex_lock(&state_lock);
	state = static_branch_likely(&sched_pmt);
	if (enabled == state) {
		pr_warn("pmt has already been %s\n", state ? "enabled" : "disabled");
		goto out;
	}

	if (enabled) {
		cpumask_copy(&sysctl_pmt_cpumask, new_mask);
		ret = pmt_tk_create();
		if (ret) {
			pr_err("pmt enable failed\n");
			cpumask_clear(&sysctl_pmt_cpumask);
			goto out;
		}
		static_branch_enable(&sched_pmt);
		pr_info("pmt enabled\n");
	} else {
		static_branch_disable(&sched_pmt);
		pmt_tk_release();
		pmt_invalid_all_task();
		cpumask_clear(&sysctl_pmt_cpumask);
		pr_info("pmt disabled\n");
	}
out:
	mutex_unlock(&state_lock);
	cpus_read_unlock();
	return ret;
}

/*
 * the other procfs files of pmt cannot be modified if sched_pmt is already enabled
 */
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int pmt_proc_state(struct ctl_table *table, int write,
			    void __user *buffer, size_t *lenp, loff_t *ppos)
#else
static int pmt_proc_state(const struct ctl_table *table, int write,
			    void  *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	struct ctl_table t;
	int err;
	int state = static_branch_likely(&sched_pmt);

	if (write && !capable(CAP_SYS_ADMIN))
		return -EPERM;

	t = *table;
	t.data = &state;
	err = proc_dointvec_minmax(&t, write, buffer, lenp, ppos);
	if (err < 0)
		return err;
	if (write)
		err = set_pmt_state(state, &sysctl_pmt_cpumask);

	return err;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int pmt_proc_cpumask(struct ctl_table *table, int write,
			      void __user *buffer, size_t *lenp, loff_t *ppos)
#else
static int pmt_proc_cpumask(const struct ctl_table *table, int write,
			      void  *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	int err;

	cpus_read_lock();
	if (write && static_branch_likely(&sched_pmt)) {
		err = -EPERM;
		pr_info("[%s] unmodifiable when pmt enabled\n", table->procname);
		goto out;
	}

	err = proc_do_large_bitmap(table, write, buffer, lenp, ppos);
	if (err < 0 || !write)
		goto out;

	cpumask_and(&sysctl_pmt_cpumask, &sysctl_pmt_cpumask, cpu_possible_mask);
out:
	cpus_read_unlock();
	return err;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int pmt_proc_dointvec(struct ctl_table *table, int write,
			       void __user *buffer, size_t *lenp, loff_t *ppos)
#else
static int pmt_proc_dointvec(const struct ctl_table *table, int write,
			       void  *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	if (write && static_branch_likely(&sched_pmt)) {
		pr_info("[%s] unmodifiable when pmt enabled\n", table->procname);
		return -EPERM;
	}
	return proc_dointvec(table, write, buffer, lenp, ppos);
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int pmt_proc_dointvec_minmax(struct ctl_table *table, int write,
				      void __user *buffer, size_t *lenp, loff_t *ppos)
#else
static int pmt_proc_dointvec_minmax(const struct ctl_table *table, int write,
				      void  *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	if (write && static_branch_likely(&sched_pmt)) {
		pr_info("[%s] unmodifiable when pmt enabled\n", table->procname);
		return -EPERM;
	}
	return proc_dointvec_minmax(table, write, buffer, lenp, ppos);
}

#ifdef CONFIG_PMT_TASK_PERF
static struct task_struct *pmt_get_task_by_vpid(pid_t nr)
{
	struct task_struct *task;

	rcu_read_lock();
	task = find_task_by_vpid(nr);
	if (task)
		get_task_struct(task);
	rcu_read_unlock();

	return task;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int pmt_proc_task_track(struct ctl_table *table, int write,
			    void __user *buffer, size_t *lenp, loff_t *ppos)
#else
static int pmt_proc_task_track(const struct ctl_table *table, int write,
			    void  *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	struct task_struct *p = NULL;
	struct ctl_table t;
	int state;
	int err;

	if (write && !capable(CAP_SYS_ADMIN))
		return -EPERM;

	p = pmt_get_task_by_vpid(sysctl_pmt_task_event_pid);
	if (p == NULL)
		return -EINVAL;

	if (TASK_PMT_INFO(p) == NULL) {
		err = -EINVAL;
		goto out;
	}

	t = *table;
	state = TASK_PMT_INFO(p)->tracked;
	t.data = &state;
	err = proc_dointvec_minmax(&t, write, buffer, lenp, ppos);
	if (err < 0)
		goto out;
	if (write)
		err = pmt_set_task_track(p, (unsigned int)state);
	trace_printk("comm %s track %d\n", p->comm, state);
out:
	put_task_struct(p);
	return err;
}

struct ctl_table pmt_task_track_table[] = {
	{
		.procname       = "task_event",
		.data           = &sysctl_pmt_task_event,
		.maxlen         = sizeof(unsigned int),
		.mode           = 0640,
		.proc_handler   = pmt_proc_dointvec_minmax,
	},
	{
		.procname       = "task_event_delta",
		.data           = &sysctl_pmt_task_event_delta,
		.maxlen         = sizeof(unsigned int),
		.mode           = 0640,
		.proc_handler   = pmt_proc_dointvec_minmax,
	},
	{
		.procname	= "pid",
		.data		= &sysctl_pmt_task_event_pid,
		.maxlen		= sizeof(pid_t),
		.mode		= 0640,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname	= "track",
		.data		= NULL,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_task_track,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	{ }
#endif
};
#endif

struct ctl_table pmt_table[] = {
	{
		.procname	= "enabled",
		.data		= NULL,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_state,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "cpumask",
		.data		= &pmt_cpumask_bits,
		.maxlen		= NR_CPUS,
		.mode		= 0640,
		.proc_handler	= pmt_proc_cpumask,
	},
	{
		.procname	= "invalid_interval_ns",
		.data		= &sysctl_pmt_invalid_interval_ns,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "check_interval_ns",
		.data		= &sysctl_pmt_check_interval_ns,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "reverse_enabled",
		.data		= &sysctl_pmt_reverse_enabled,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
#ifdef CONFIG_PMT_COUNTER_WINDOW
	{
		.procname	= "window_policy",
		.data		= &sysctl_pmt_counter_window_policy,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "window_size_stmode",
		.data		= &sysctl_pmt_counter_window_size[ST_MODE],
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "window_size_mtmode",
		.data		= &sysctl_pmt_counter_window_size[SMT_MODE],
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
#endif
	{
		.procname	= "flexible_events",
		.data		= sysctl_pmt_nop_fevents,
		.maxlen		= sizeof(sysctl_pmt_nop_fevents),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "pinned_events",
		.data		= sysctl_pmt_nop_pevents,
		.maxlen		= sizeof(sysctl_pmt_nop_pevents),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
#if IS_ENABLED(CONFIG_PMT_EVENT_PREEMPTIVE)
	{
		.procname	= "preempt_event",
		.data		= &sysctl_pmt_preempt_event,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "preempt_interval",
		.data		= &sysctl_pmt_preempt_interval,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
#endif
	{
		.procname	= "exclude_hv",
		.data		= &sysctl_pmt_exclude_hv,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "exclude_idle",
		.data		= &sysctl_pmt_exclude_idle,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "exclude_kernel",
		.data		= &sysctl_pmt_exclude_kernel,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec_minmax,
		.extra1		= SYSCTL_ZERO,
		.extra2		= SYSCTL_ONE,
	},
	{
		.procname	= "reverse_default_val",
		.data		= &sysctl_pmt_reverse_default_val,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "forward_enabled",
		.data		= &sysctl_pmt_forward_enabled,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "forward_default_val",
		.data		= &sysctl_pmt_forward_default_val,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "nr_core_find",
		.data		= &sysctl_pmt_nr_core_find,
		.maxlen		= sizeof(unsigned int),
		.mode		= 0640,
		.proc_handler	= pmt_proc_dointvec,
	},
	{
		.procname	= "think_class",
		.data		= pmt_tk_name,
		.maxlen		= PMT_TK_NAME_SIZE,
		.mode		= 0640,
		.proc_handler	= pmt_proc_update_thinking,
	},
	{
		.procname       = "calc_feature_mode",
		.data           = &sysctl_pmt_calc_feature_mode,
		.maxlen         = sizeof(unsigned int),
		.mode           = 0640,
		.proc_handler   = pmt_proc_dointvec,
	},
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	{ }
#endif
};
#endif /* CONFIG_PROC_SYSCTL */

static int __ref pmt_online(unsigned int cpu)
{
	int ret = 0;

	if (!static_branch_likely(&sched_pmt))
		return 0;

	if (cpumask_test_cpu(cpu, &sysctl_pmt_cpumask))
		ret = pmt_tk_create_one_cpu(cpu);
	if (ret)
		pr_err("create cpu %d pmt fail\n", cpu);

	return 0;
}

static int __ref pmt_offline(unsigned int cpu)
{
	if (!static_branch_likely(&sched_pmt))
		return 0;

	if (cpumask_test_cpu(cpu, &sysctl_pmt_cpumask))
		pmt_tk_release_one_cpu(cpu);

	return 0;
}

int pmt_sysctl_init(void)
{
	int cpu, ret;

	for_each_possible_cpu(cpu)
		cpumask_set_cpu(cpu, &sysctl_pmt_cpumask);

	ret = cpuhp_setup_state_nocalls(CPUHP_AP_ONLINE_DYN, "pmt:online",
					pmt_online, pmt_offline);
	if (ret < 0) {
		pr_err("pmt set hotplug state failed\n");
		return ret;
	}

#ifdef CONFIG_PROC_SYSCTL
	if (!register_sysctl("pmt", pmt_table)) {
		pr_err("Fail to register sysctl table\n");
		return -EPERM;
	}
#ifdef CONFIG_PMT_TASK_PERF
	register_sysctl("pmt/track", pmt_task_track_table);
#endif
#endif

	return 0;
}

