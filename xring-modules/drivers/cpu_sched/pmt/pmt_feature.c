// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#include <linux/sched.h>
#include <soc/xring/securelib/securec.h>
#include "pmt_perf.h"
#include "pmt_feature.h"
#include "pmt.h"

struct cpumask sysctl_pmt_cpumask;

/* Helpers for PMT NOP Algorithm interface */
int sysctl_pmt_nop_pevents[PMT_PEVENT_NUM] = {
	CYCLES,
	INST_RETIRED,
	PMT_EVENT_FINAL_TERMINATOR,
};

int sysctl_pmt_nop_fevents[PMT_FEVENT_NUM] = {
	PMT_EVENT_FINAL_TERMINATOR,
};

#if IS_ENABLED(CONFIG_PMT_EVENT_PREEMPTIVE)
int sysctl_pmt_preempt_method = EVENT_PREEMPT;
#else
int sysctl_pmt_preempt_method = TICK_PREEMPT;
#endif
int sysctl_pmt_preempt_event = CYCLES;
int sysctl_pmt_preempt_interval = 100000;

struct pmt_think_class pmt_tk_nop = {
	.id = PMT_TK_ID_NOP,
	.name = "nop",
	.pevents = sysctl_pmt_nop_pevents,
	.fevents = sysctl_pmt_nop_fevents,
	.create = NULL,
	.release = NULL,
	.sched_core_find = NULL,
#ifdef CONFIG_PMT_FORWARD
	.next = &pmt_tk_decision_tree,
#else
	.next = NULL,
#endif
};

#define pmt_tk_class_head	(&pmt_tk_nop)
#define default_pmt_tk_class	(&pmt_tk_nop)
#define for_each_pmt_tk_class(tk)		\
	for ((tk) = pmt_tk_class_head; (tk); (tk) = (tk)->next)

char pmt_tk_name[PMT_TK_NAME_SIZE] = "nop";
struct pmt_think_class *pmt_tk = default_pmt_tk_class;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
int pmt_proc_update_thinking(struct ctl_table *table, int write,
			       void __user *buffer, size_t *lenp, loff_t *ppos)
#else
int pmt_proc_update_thinking(const struct ctl_table *table, int write,
			       void *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	struct pmt_think_class *tk = NULL;
	int ret;

	if (write && static_branch_likely(&sched_pmt)) {
		pr_info("cannot modify when pmt enabled\n");
		return -EPERM;
	}

	ret = proc_dostring(table, write, buffer, lenp, ppos);
	if (ret || !write)
		return ret;

	if (strcmp(pmt_tk_name, pmt_tk->name) == 0) {
		pr_info("already used think class [%s]\n", pmt_tk_name);
		return 0;
	}

	for_each_pmt_tk_class(tk) {
		if (strcmp(pmt_tk_name, tk->name) == 0)
			break;
	}

	if (tk == NULL) {
		pr_err("unknown think class name [%s]\n", pmt_tk_name);
		strcpy_s(pmt_tk_name, sizeof(pmt_tk_name), pmt_tk->name);
		return -EINVAL;
	}

	/* switch to new pmt tk class */
	pr_info("change think class from [%s] to [%s]\n", pmt_tk->name, tk->name);
	pmt_tk = tk;

	return 0;
}

#ifdef CONFIG_PMT_REVERSE
static bool pmt_task_need_check_reverse(struct task_struct *p)
{
	if (is_idle_task(p))
		return false;

	if (p->flags & (PF_EXITING | PF_KTHREAD))
		return false;

	if (test_tsk_need_resched(p))
		return false;

	return true;
}

static void pmt_reverse_tick(struct rq *rq, struct task_struct *curr, int cpu)
{
	int i;
	u64 now;
	u64 task_start_time;
	struct task_struct *slibing_task = NULL;
	struct rq *max_rq = rq->core->core_max_rq;

	if (!curr->core_cookie)
		return;

	if (max_rq == NULL || max_rq != rq)
		return;

	if (!pmt_task_need_check_reverse(curr))
		return;

	if (rq->core->core_flags & SCF_HANDLING_REVERSE)
		return;

	/* time interval */
	now = rq_clock_task(rq);
	task_start_time = rq->core->core_start_time;

	if (task_start_time == 0 ||
	    (now - task_start_time < sysctl_pmt_check_interval_ns))
		return;

	for_each_cpu(i, cpu_smt_mask(cpu)) {
		if (i == cpu)
			continue;

		slibing_task = cpu_rq(i)->curr;
		if (pmt_task_need_check_reverse(slibing_task) &&
		    cookie_match(curr, slibing_task)) {
			cpu_rq(i)->core_flags |= SCF_CHECK_REVERSE;
			rq->core->core_flags |= SCF_HANDLING_REVERSE;
			resched_curr(cpu_rq(i));
		}
	}
}

void pmt_feature_reverse_tick(struct rq *rq, struct task_struct *curr, int cpu)
{
	if (!static_branch_likely(&sched_pmt))
		return;

	if (!sched_core_enabled(rq))
		return;

	WARN_ON(curr != current);
	pmt_reverse_tick(rq, curr, cpu);
}
#endif
