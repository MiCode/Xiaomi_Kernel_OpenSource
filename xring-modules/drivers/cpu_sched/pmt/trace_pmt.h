/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM pmt

#if !defined(_TRACE_PMT_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_PMT_H

#include <linux/perf_event.h>
#include <linux/tracepoint.h>
#include "pmt.h"

TRACE_EVENT(pmt_calc_task_pmu_delta,

	TP_PROTO(struct task_struct *p, int event_id,
		 u64 prev, u64 curr, u64 delta),

	TP_ARGS(p, event_id, prev, curr, delta),

	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(int, event_id)
		__field(u64, prev)
		__field(u64, curr)
		__field(u64, delta)
	),

	TP_fast_assign(
		memcpy_s(__entry->comm, TASK_COMM_LEN, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->event_id	= event_id;
		__entry->prev		= prev;
		__entry->curr		= curr;
		__entry->delta		= delta;
	),

	TP_printk("comm=%s pid=%d pmu_event_id=%#x prev=%llu curr=%llu delta=%llu",
		   __entry->comm, __entry->pid, __entry->event_id,
		   __entry->prev, __entry->curr, __entry->delta)
);

TRACE_EVENT(pmt_sched_time,

	TP_PROTO(struct task_struct *p, enum smt_mode mode, u64 sched_exec,
		 u64 sched_latency, u64 delta_exec),

	TP_ARGS(p, mode, sched_exec, sched_latency, delta_exec),

	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(enum smt_mode, mode)
		__field(u64, sched_exec)
		__field(u64, sched_latency)
		__field(u64, delta_exec)
		__field(u64, load_avg)
	),

	TP_fast_assign(
		memcpy_s(__entry->comm, TASK_COMM_LEN, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->mode		= mode;
		__entry->sched_exec	= sched_exec;
		__entry->sched_latency	= sched_latency;
		__entry->delta_exec	= delta_exec;
		__entry->load_avg	= p->se.avg.load_avg;
	),

	TP_printk("comm=%s pid=%d mode=%d sched_exec=%llu sched_latency=%llu delta_exec=%llu load=%llu",
		   __entry->comm, __entry->pid, __entry->mode, __entry->sched_exec,
		   __entry->sched_latency, __entry->delta_exec, __entry->load_avg)
);
#endif /* _TRACE_PMT_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE trace_pmt

/* This part must be outside protection */
#include <trace/define_trace.h>
