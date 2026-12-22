// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/arm-smccc.h>
#include <linux/version.h>
#include <linux/perf_event.h>
#include <trace/hooks/perf.h>
#include <trace/hooks/sched.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "pmt_feature.h"
#include "pmt.h"
#include "pmu/trace.h"

static void trace_preempt_event_overflow(void *unused, struct perf_event *event)
{
#if IS_ENABLED(CONFIG_PMT_EVENT_PREEMPTIVE)
	if (event->attr.config == sysctl_pmt_preempt_event) {
		int cpu = smp_processor_id();
		struct task_struct *task = cpu_rq(cpu)->curr;

		pmt_account_task(task, task, cpu, PMT_ARM_IRQ);
	}
#endif

#if IS_ENABLED(CONFIG_PMT_TASK_PERF)
	if (event->hw.target && event->attr.config == sysctl_pmt_task_event)
		pmt_task_event(event->hw.target, PMT_ARM_IRQ);
#endif

}

static void __trace_android_rvh_perf_rotate_context(void *unused, struct perf_cpu_pmu_context *cpc)
{
	int cpu = smp_processor_id();
	struct task_struct *task = cpu_rq(cpu)->curr;

	/* update pmt before group switched out */
	pmt_account_task(task, task, cpu, PMT_CONTEXT_ROTATE);
}

static void __trace_android_vh_free_task(void *unused, struct task_struct *tsk)
{
	pmt_free(tsk);
}

static void __trace_android_vh_dup_task_struct(void *unused,
	struct task_struct *tsk, struct task_struct *orig)
{
	pmt_fork(tsk);
}

static void __trace_android_rvh_tick_entry(void *unused, struct rq *rq)
{
	struct task_struct *curr = rq->curr;

	pmt_account_task(curr, curr, smp_processor_id(), PMT_TASK_TICK);
}

static void __trace_android_sched_switch(void *data, bool preempt, struct task_struct *p,
	struct task_struct *n, unsigned int prev_state)
{
	pmt_account_task(p, n, smp_processor_id(), PMT_TASK_SWITCH);
}

int set_pmt_preempt_method(int method)
{
	if (method == TICK_PREEMPT)
		return register_trace_android_rvh_tick_entry(&__trace_android_rvh_tick_entry, NULL);

	return 0;
}

static int __init pmt_driver_init(void)
{
	int ret = 0;

#if IS_ENABLED(CONFIG_XRING_ARM_PMU)
	ret |= register_trace_xring_pmu_counter_overflowed(
		trace_preempt_event_overflow, NULL);
#else
	ret |= register_trace_android_rvh_armv8pmu_counter_overflowed(
		&trace_preempt_event_overflow, NULL);
#endif

	ret |= register_trace_android_rvh_perf_rotate_context(
		&__trace_android_rvh_perf_rotate_context, NULL);
	ret |= register_trace_android_vh_free_task(&__trace_android_vh_free_task, NULL);
	ret |= register_trace_android_vh_dup_task_struct(&__trace_android_vh_dup_task_struct, NULL);
	ret |= register_trace_sched_switch(__trace_android_sched_switch, NULL);
	if (ret) {
		pr_err("register_trace_android failed (ret=%d)\n", ret);
		goto out;
	}

	ret |= set_pmt_preempt_method(sysctl_pmt_preempt_method);
	ret |= pmt_perf_init();
	ret |= pmt_sysctl_init();
	if (ret) {
		pr_err("pmt module init failed (ret=%d)\n", ret);
		goto out;
	}

	pr_info("pmt module init success\n");
out:
	return ret;
}

static void __exit pmt_driver_exit(void)
{
	pr_info("pmt module exit\n");
}

MODULE_DESCRIPTION("XRing pmt driver");
MODULE_LICENSE("GPL v2");
module_init(pmt_driver_init);
module_exit(pmt_driver_exit);
#if IS_ENABLED(CONFIG_XRING_ARM_PMU)
MODULE_SOFTDEP("pre: xring_arm_pmu");
#endif
