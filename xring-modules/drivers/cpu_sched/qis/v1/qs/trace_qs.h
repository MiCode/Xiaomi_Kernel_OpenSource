/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM qos_sched_events

#if !defined(_QOS_SCHED_H) || defined(TRACE_HEADER_MULTI_READ)
#define _QOS_SCHED_H

#include <linux/sched.h>
#include <linux/types.h>
#include <linux/tracepoint.h>

TRACE_EVENT(qs_set_rtg_grp,
	TP_PROTO(struct task_struct *from, struct task_struct *to,
		 u32 orig_grp, u32 new_grp, int ret),
	TP_ARGS(from, to, orig_grp, new_grp, ret),

	TP_STRUCT__entry(
		__field(pid_t, from)
		__field(pid_t, to)
		__field(u32, orig_grp)
		__field(u32, new_grp)
		__field(int, ret)
	),
	TP_fast_assign(
		__entry->from = from->pid;
		__entry->to = to->pid;
		__entry->orig_grp = orig_grp;
		__entry->new_grp = new_grp;
		__entry->ret = ret;
	),
	TP_printk("qos sched set rtg grp: from=%d to=%d grp[%d]->grp[%d] ret=%d",
		__entry->from,
		__entry->to,
		__entry->orig_grp,
		__entry->new_grp,
		__entry->ret)
);

TRACE_EVENT(qs_restore_rtg_grp,
	TP_PROTO(struct task_struct *tsk),
	TP_ARGS(tsk),

	TP_STRUCT__entry(
		__field(pid_t, pid)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
	),
	TP_printk("qos restore rtg grp: pid=%d",
		__entry->pid)
);

TRACE_EVENT(qs_set_rt_sched,
	TP_PROTO(struct task_struct *tsk, int prio, int ret),
	TP_ARGS(tsk, prio, ret),

	TP_STRUCT__entry(
		__field(pid_t, pid)
		__field(int, prio)
		__field(int, ret)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
		__entry->prio = prio;
		__entry->ret = ret;
	),
	TP_printk("qos set rt sched: pid=%d prio=%d ret=%d",
		__entry->pid,
		__entry->prio,
		__entry->ret)
);

TRACE_EVENT(qs_restore_rt_sched,
	TP_PROTO(struct task_struct *tsk),
	TP_ARGS(tsk),

	TP_STRUCT__entry(
		__field(pid_t, pid)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
	),
	TP_printk("qos restore rt sched: pid=%d",
		__entry->pid)
);

TRACE_EVENT(qs_set_vip_sched,
	TP_PROTO(struct task_struct *from, struct task_struct *to, int ret),
	TP_ARGS(from, to, ret),

	TP_STRUCT__entry(
		__field(pid_t, from)
		__field(pid_t, to)
		__field(int, ret)
	),
	TP_fast_assign(
		__entry->from = (from == NULL) ? -1 : from->pid;
		__entry->to = to->pid;
		__entry->ret = ret;
	),
	TP_printk("qos set vip sched: from=%d to=%d ret=%d",
		__entry->from,
		__entry->to,
		__entry->ret)
);

TRACE_EVENT(qs_reset_vip_sched,
	TP_PROTO(struct task_struct *tsk),
	TP_ARGS(tsk),

	TP_STRUCT__entry(
		__field(pid_t, pid)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
	),
	TP_printk("qos reset vip sched: pid=%d",
		__entry->pid)
);

TRACE_EVENT(qs_correct_rt_sched,
	TP_PROTO(struct task_struct *tsk, int prio, int ret),
	TP_ARGS(tsk, prio, ret),

	TP_STRUCT__entry(
		__field(pid_t, pid)
		__field(int, prio)
		__field(int, ret)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
		__entry->prio = prio;
		__entry->ret = ret;
	),
	TP_printk("qos correct rt sched: pid=%d prio=%d ret=%d",
		__entry->pid,
		__entry->prio,
		__entry->ret)
);

TRACE_EVENT(qs_binder_preset,
	TP_PROTO(struct task_struct *tsk),
	TP_ARGS(tsk),

	TP_STRUCT__entry(
		__field(pid_t, pid)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
	),
	TP_printk("qos sched binder preset: pid=%d",
		__entry->pid)
);

TRACE_EVENT(sl_set,
	TP_PROTO(struct task_struct *task, int prio, unsigned long sem),
	TP_ARGS(task, prio, sem),

	TP_STRUCT__entry(
		__field(pid_t, pid)
		__field(int, prio)
		__field(unsigned long, sem)
	),
	TP_fast_assign(
		__entry->pid = task->pid;
		__entry->prio = prio;
		__entry->sem = sem;
	),
	TP_printk("speedlock set: pid=%d, vip_prio=%d, sem=%lu",
		  __entry->pid, __entry->prio, __entry->sem)
);

TRACE_EVENT(sl_reset,
	TP_PROTO(struct task_struct *task, unsigned long sem),
	TP_ARGS(task, sem),

	TP_STRUCT__entry(
		__field(pid_t, pid)
		__field(unsigned long, sem)
	),
	TP_fast_assign(
		__entry->pid = task->pid;
		__entry->sem = sem;
	),
	TP_printk("speedlock reset: pid=%d, sem=%lu",
		  __entry->pid, __entry->sem)
);

TRACE_EVENT(sl_timeout,
	TP_PROTO(struct task_struct *tsk),
	TP_ARGS(tsk),

	TP_STRUCT__entry(
		__field(pid_t, pid)
	),
	TP_fast_assign(
		__entry->pid = tsk->pid;
	),
	TP_printk("speedlock timeout: pid=%d", __entry->pid)
);

#endif

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/cpu_sched/qis/v1/qs

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE trace_qs

/* This part must be outside protection */
#include <trace/define_trace.h>
