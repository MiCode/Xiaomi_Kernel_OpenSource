// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#include <linux/kernel.h>
#include <linux/perf_event.h>
#include <linux/percpu-defs.h>
#include <linux/slab.h>
#include <linux/stop_machine.h>
#include <linux/completion.h>
#include <uapi/linux/sched/types.h>
#include "pmt_feature.h"
#include "pmt_perf.h"
#include "pmt.h"

#define EVENT_TYPE_FLEXIBLE		0
#define EVENT_TYPE_PINNED		1

int *pmt_perf_pevents;
int *pmt_perf_fevents;

struct pmt_cpu {
	struct task_struct *create_thread;
	struct task_struct *release_thread;
	struct kthread_worker create_worker;
	struct kthread_worker release_worker;
	struct kthread_work create_work;
	struct kthread_work release_work;
};

struct pmt_cpu_done {
	atomic_t nr_todo; /* nr left to execute */
	int ret; /* collected return value */
	struct completion completion; /* fired if nr_todo reaches 0 */
};

struct pmt_cpu_done g_create_done;
struct pmt_cpu_done g_release_done;

static DEFINE_PER_CPU(struct pmt_cpu, pmt_cpu);
static DEFINE_PER_CPU(__typeof__(struct perf_event *)[PMT_PEVENT_NUM], cpu_pmt_perf_events_pinned);
static DEFINE_PER_CPU(__typeof__(struct perf_event *)[PMT_FEVENT_NUM], cpu_pmt_perf_events_flexible);

struct perf_event *
perf_event_create_group_counter(struct perf_event_attr *attr, int cpu,
				       struct task_struct *task,
				       struct perf_event *group_leader,
				       perf_overflow_handler_t overflow_handler,
				       void *context)
{
	//return __perf_event_create_kernel_counter(attr, cpu, task, group_leader, overflow_handler, context);
	return NULL;
}

static inline u64 perf_event_local_pmu_read(struct perf_event *event)
{
	if (event->state == PERF_EVENT_STATE_ACTIVE)
		event->pmu->read(event);
	return local64_read(&event->count);
}

/* Helpers for pmt perf event */
static inline struct perf_event *perf_event_of_cpu(int cpu, int index, int pinned)
{
	if (pinned)
		return per_cpu(cpu_pmt_perf_events_pinned, cpu)[index];
	else
		return per_cpu(cpu_pmt_perf_events_flexible, cpu)[index];
}

static inline struct perf_event **perf_events_of_cpu(int cpu, int pinned)
{
	if (pinned)
		return per_cpu(cpu_pmt_perf_events_pinned, cpu);
	else
		return per_cpu(cpu_pmt_perf_events_flexible, cpu);
}

/* Helpers for cpu counters */
static inline u64 read_cpu_counter(int cpu, int index, int pinned)
{
	struct perf_event *event = perf_event_of_cpu(cpu, index, pinned);

	if (event == NULL || !event->pmu)
		return 0;

	return perf_event_local_pmu_read(event);
}

static void attr_init(struct perf_event_attr *attr, int event_id, int pinned)
{
	attr->type = PERF_TYPE_RAW;
	attr->config = (u64)event_id;
	attr->size = sizeof(struct perf_event_attr);
	attr->pinned = (u64)pinned;
	attr->disabled = 1;
	attr->exclude_hv = sysctl_pmt_exclude_hv;
	attr->exclude_idle = sysctl_pmt_exclude_idle;
	attr->exclude_kernel = sysctl_pmt_exclude_kernel;

	if (sysctl_pmt_preempt_method == EVENT_PREEMPT &&
	    event_id == sysctl_pmt_preempt_event)
		attr->sample_period = sysctl_pmt_preempt_interval;
}

static int create_cpu_counter(int cpu, int event_id, int index, int pinned)
{
	struct perf_event_attr attr = {0};
	struct perf_event **events = perf_events_of_cpu(cpu, pinned);
	struct perf_event *event = NULL;

	attr_init(&attr, event_id, pinned);

	event = perf_event_create_kernel_counter(&attr, cpu, NULL, NULL, NULL);
	if (IS_ERR(event)) {
		pr_err("unable to create perf event (cpu:%i-type:%d-pinned:%d-config:0x%llx):0x%lx",
		       cpu, attr.type, attr.pinned, attr.config, PTR_ERR(event));
		return PTR_ERR(event);
	}

	events[index] = event;
	perf_event_enable(events[index]);
	if (pinned && event->hw.idx == -1) {
		pr_err("pinned event unable to get onto hardware, perf event (cpu:%i-type:%d-config:0x%llx)",
		       cpu, attr.type, attr.config);
		return -EINVAL;
	}
	pr_debug("create perf_event (cpu:%i-idx:%d-type:%d-pinned:%d-exclude_hv:%d-exclude_idle:%d-exclude_kernel:%d-config:0x%llx-addr:0x%llx)",
		 event->cpu, event->hw.idx,
		 event->attr.type, event->attr.pinned, event->attr.exclude_hv,
		 event->attr.exclude_idle, event->attr.exclude_kernel,
		 event->attr.config, (u64)event);

	return 0;
}

static int create_cpu_group_counters(int cpu, int *event_ids, int num, int *index, int pinned)
{
	int err;
	int idx = *index;
	int event_id;
	struct perf_event *event = NULL;
	struct perf_event **events = perf_events_of_cpu(cpu, pinned);
	struct perf_event_attr attr = {0};

	/* Create group leader first */
	err = create_cpu_counter(cpu, event_ids[idx], idx, pinned);
	if (err) {
		pr_err("create pmt perf group leader failed\n");
		return err;
	}

	/* Then the group members */
	for (idx = idx + 1; idx < num; idx++) {
		event_id = event_ids[idx];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			break;

		attr_init(&attr, event_id, pinned);

		event = perf_event_create_group_counter(&attr, cpu, NULL, events[*index], NULL, NULL);
		if (IS_ERR_OR_NULL(event)) {
			pr_err("unable to create perf event (cpu:%i-type:%d-pinned:%d-config:0x%llx) : %ld\n",
			       cpu, attr.type, attr.pinned, attr.config, PTR_ERR(event));
			return PTR_ERR(event);
		}

		events[idx] = event;
		perf_event_enable(event);
		pr_debug("create perf_event (cpu:%i-idx:%d-type:%d-pinned:%d-exclude_hv:%d-exclude_idle:%d-exclude_kernel:%d-config:0x%llx-leader:0x%llx)",
			 event->cpu, event->hw.idx,
			 event->attr.type, event->attr.pinned, event->attr.exclude_hv,
			 event->attr.exclude_idle, event->attr.exclude_kernel,
			 event->attr.config, (u64)(event->group_leader));
	}

	*index = idx;
	return 0;
}

static int release_cpu_counter(int cpu, int event_id, int index, int pinned)
{
	struct perf_event **events = perf_events_of_cpu(cpu, pinned);
	struct perf_event *event = NULL;

	event = events[index];
	if (event == NULL)
		return 0;

	pr_debug("release perf_event (cpu:%i-idx:%d-type:%d-pinned:%d-exclude_hv:%d-exclude_idle:%d-exclude_kernel:%d-config:0x%llx)\n",
		 event->cpu, event->hw.idx,
		 event->attr.type, event->attr.pinned, event->attr.exclude_hv,
		 event->attr.exclude_idle, event->attr.exclude_kernel,
		 event->attr.config);

	perf_event_release_kernel(event);
	events[index] = NULL;

	return 0;
}

static int release_cpu_group_counters(int cpu, int *event_ids, int num, int *index, int pinned)
{
	int idx = *index;
	int event_id;

	/* release group member events */
	for (idx = idx + 1; idx < num; idx++) {
		event_id = event_ids[idx];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			break;
		release_cpu_counter(cpu, event_id, idx, pinned);
	}
	/* release group leader event */
	release_cpu_counter(cpu, event_id, *index, pinned);

	*index = idx;
	return 0;
}

/* Helpers for pmt perf */
static int do_pevents(int (*fn)(int, int, int, int), int cpu)
{
	int index;
	int err;

	for_each_pmt_pevents(index, pmt_perf_pevents) {
		err = fn(cpu, pmt_perf_pevents[index], index, EVENT_TYPE_PINNED);
		if (err)
			return err;
	}

	return 0;
}

static int do_fevents(int (*fn)(int, int*, int, int*, int), int cpu)
{
	int index;
	int err;

	for_each_pmt_fevents(index, pmt_perf_fevents) {
		err = fn(cpu, pmt_perf_fevents, PMT_FEVENT_NUM, &index, EVENT_TYPE_FLEXIBLE);
		if (err)
			return err;
	}

	return 0;
}

static void pmt_init_done(struct pmt_cpu_done *done, unsigned int nr_todo)
{
	(void)memset_s(done, sizeof(*done), 0, sizeof(*done));
	atomic_set(&done->nr_todo, nr_todo);
	init_completion(&done->completion);
}

static void __pmt_perf_create(struct kthread_work *work)
{
	int err;
	int cpu = raw_smp_processor_id();

	/* create pinned events */
	err = do_pevents(create_cpu_counter, cpu);
	if (err) {
		pr_err("create pinned events failed\n");
		do_pevents(release_cpu_counter, cpu);
		goto out;
	}

	/* create flexible event groups */
	err = do_fevents(create_cpu_group_counters, cpu);
	if (err) {
		pr_err("create flexible events failed\n");
		do_fevents(release_cpu_group_counters, cpu);
		goto out;
	}

	pr_info("CPU%d pmt class event create success\n", cpu);

out:
	g_create_done.ret += err;
	if (atomic_dec_and_test(&g_create_done.nr_todo))
		complete(&g_create_done.completion);
}

int pmt_perf_create(int *pevents, int *fevents, const struct cpumask *cpus)
{
	int cpu;
	int ret;

	if (cpus == NULL || cpumask_empty(cpus))
		return 0;

	pmt_perf_pevents = pevents;
	pmt_perf_fevents = fevents;

	pmt_init_done(&g_create_done, cpumask_weight(cpus));
	for_each_cpu(cpu, cpus) {
		struct pmt_cpu *pa_cpu = &per_cpu(pmt_cpu, cpu);

		ret = kthread_queue_work(&pa_cpu->create_worker, &pa_cpu->create_work);
		if (!ret) {
			pr_err("pmt create kthread err %d\n", ret);
			return ret;
		}
	}
	wait_for_completion(&g_create_done.completion);

	return g_create_done.ret;
}

static void __pmt_perf_release(struct kthread_work *work)
{
	int cpu = raw_smp_processor_id();

	/* release pinned events */
	clear_cpu_pmt_count(cpu);
	do_pevents(release_cpu_counter, cpu);

	/* release flexible event groups */
	do_fevents(release_cpu_group_counters, cpu);
	if (atomic_dec_and_test(&g_release_done.nr_todo))
		complete(&g_release_done.completion);
	pr_info("CPU%d pmt class event release success\n", cpu);
}

void pmt_perf_release(const struct cpumask *cpus)
{
	int cpu;

	if (cpus  == NULL || cpumask_empty(cpus))
		return;

	pmt_init_done(&g_release_done, cpumask_weight(cpus));
	for_each_cpu(cpu, cpus) {
		struct pmt_cpu *pa_cpu = &per_cpu(pmt_cpu, cpu);

		kthread_queue_work(&pa_cpu->release_worker, &pa_cpu->release_work);
	}
	wait_for_completion(&g_release_done.completion);
}

int *pmt_perf_pinned_events(void)
{
	return pmt_perf_pevents;
}

int *pmt_perf_flexible_events(void)
{
	return pmt_perf_fevents;
}

void pmt_perf_read_events(int cpu, u64 *pdata, u64 *fdata)
{
	int event_id;
	int index;

	for_each_pmt_pevents(index, pmt_perf_pevents)
		pdata[index] = read_cpu_counter(cpu, index, EVENT_TYPE_PINNED);

	for_each_pmt_fevents(index, pmt_perf_fevents) {
		event_id = pmt_perf_fevents[index];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			continue;
		fdata[index] = read_cpu_counter(cpu, index, EVENT_TYPE_FLEXIBLE);
	}
}

#ifdef CONFIG_PMT_TASK_PERF
static inline u64 read_task_counter(struct task_struct *p, int index, int pinned)
{
	struct perf_event *event = pinned ? TASK_PMT_INFO(p)->pevents[index] :
					TASK_PMT_INFO(p)->fevents[index];

	if (event == NULL || !event->pmu)
		return 0;

	return perf_event_local_pmu_read(event);
}

static int create_task_counter(struct task_struct *p, int event_id, int index, int pinned)
{
	struct perf_event_attr attr = {0};
	struct perf_event **events = pinned ? TASK_PMT_INFO(p)->pevents :
					TASK_PMT_INFO(p)->fevents;
	struct perf_event *event = NULL;

	attr_init(&attr, event_id, pinned);

	if (event_id == sysctl_pmt_task_event)
		attr.sample_period = sysctl_pmt_task_event_delta;

	event = perf_event_create_kernel_counter(&attr, -1, p, NULL, NULL);
	if (IS_ERR(event)) {
		pr_err("pmt unable to create perf event (task:%s-pid%d-type:%d-pinned:%d-config:0x%llx) : %ld",
		       p->comm, p->pid, attr.type, attr.pinned, attr.config, PTR_ERR(event));
		return PTR_ERR(event);
	}

	events[index] = event;
	perf_event_enable(events[index]);
	return 0;
}

static int release_task_event(struct task_struct *p)
{
	struct perf_event **events = NULL;
	struct perf_event *event = NULL;
	int index;

	events = TASK_PMT_INFO(p)->pevents;
	for_each_pmt_pevents(index, pmt_perf_pevents) {
		event = events[index];

		if (event == NULL)
			return 0;

		perf_event_release_kernel(event);
		events[index] = NULL;
	}

	events = TASK_PMT_INFO(p)->fevents;
	for_each_pmt_fevents(index, pmt_perf_fevents) {
		event = events[index];

		if (event == NULL)
			return 0;

		perf_event_release_kernel(event);
		events[index] = NULL;
	}

	return 0;
}

static int disable_task_event(struct task_struct *p)
{
	struct perf_event **events = NULL;
	struct perf_event *event = NULL;
	int index;

	events = TASK_PMT_INFO(p)->pevents;
	for_each_pmt_pevents(index, pmt_perf_pevents) {
		event = events[index];

		if (event == NULL)
			return 0;

		perf_event_disable(event);
	}

	events = TASK_PMT_INFO(p)->fevents;
	for_each_pmt_fevents(index, pmt_perf_fevents) {
		event = events[index];

		if (event == NULL)
			return 0;

		perf_event_disable(event);
	}

	return 0;
}

static int create_task_event(struct task_struct *p)
{
	int index;
	int err = 0;

	for_each_pmt_pevents(index, pmt_perf_pevents) {
		err = create_task_counter(p, pmt_perf_pevents[index], index, EVENT_TYPE_PINNED);
		if (err)
			return err;
	}

	for_each_pmt_fevents(index, pmt_perf_fevents) {
		err = create_task_counter(p, pmt_perf_fevents[index], index, EVENT_TYPE_FLEXIBLE);
		if (err)
			return err;
	}

	TASK_PMT_INFO(p)->last_update_time = ktime_get_ns();

	return 0;
}

void pmt_perf_task_read_events(struct task_struct *p, u64 *pdata, u64 *fdata,
	u64 pdata_size, u64 fdata_size)
{
	int event_id;
	int index;

	for_each_pmt_pevents(index, pmt_perf_pevents)
		if (index < pdata_size)
			pdata[index] = read_task_counter(p, index, EVENT_TYPE_PINNED);

	for_each_pmt_fevents(index, pmt_perf_fevents) {
		event_id = pmt_perf_fevents[index];
		if (event_id == PMT_EVENT_GROUP_TERMINATOR)
			continue;
		if (index < fdata_size)
			fdata[index] = read_task_counter(p, index, EVENT_TYPE_FLEXIBLE);
	}
}

int pmt_set_task_track(struct task_struct *p, unsigned int track)
{
	if (p == NULL || !TASK_PMT_INFO(p))
		return -EINVAL;

	if ((track && TASK_PMT_INFO(p)->tracked) ||
	    (!track && !TASK_PMT_INFO(p)->tracked))
		return -EINVAL;

	if (track) {
		create_task_event(p);
		TASK_PMT_INFO(p)->tracked = true;
	} else {
		TASK_PMT_INFO(p)->tracked = false;
		disable_task_event(p);
		pmt_task_event(p, PMT_TASK_EVENT);
		clear_task_pmt_count(p);
		release_task_event(p);
	}

	return 0;
}

#endif
int pmt_perf_init(void)
{
	int cpu;
	struct task_struct *create_thread = NULL;
	struct task_struct *release_thread = NULL;
	struct sched_param param = { .sched_priority = MAX_RT_PRIO / 2 };

	for_each_cpu(cpu, cpu_online_mask) {
		struct pmt_cpu *pa_cpu = &per_cpu(pmt_cpu, cpu);

		kthread_init_worker(&pa_cpu->release_worker);
		kthread_init_work(&pa_cpu->release_work, __pmt_perf_release);
		release_thread = kthread_create_on_cpu(kthread_worker_fn, &pa_cpu->release_worker,
						       cpu, "pmt_release");
		sched_setscheduler_nocheck(release_thread, SCHED_FIFO, &param);
		pa_cpu->release_thread = release_thread;
		wake_up_process(release_thread);

		kthread_init_worker(&pa_cpu->create_worker);
		kthread_init_work(&pa_cpu->create_work, __pmt_perf_create);
		create_thread = kthread_create_on_cpu(kthread_worker_fn, &pa_cpu->create_worker,
						      cpu, "pmt_create");
		sched_setscheduler_nocheck(create_thread, SCHED_FIFO, &param);
		pa_cpu->create_thread = create_thread;
		wake_up_process(create_thread);
	}
	return 0;
}

