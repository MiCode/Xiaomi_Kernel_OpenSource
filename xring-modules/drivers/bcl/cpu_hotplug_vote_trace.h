/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM cpu_hotplug_vote

#if !defined(_TRACE_CPU_HOTPLUG_VOTE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_CPU_HOTPLUG_VOTE_H

#include "cpu_hotplug_vote.h"
#include <linux/tracepoint.h>
#include <linux/ktime.h>

TRACE_EVENT(cpu_hotplug_vote,
	TP_PROTO(int voter_id, unsigned int cpu, int action, pid_t pid, const char *comm),

	TP_ARGS(voter_id, cpu, action, pid, comm),

	TP_STRUCT__entry(
		__field(int, voter_id)
		__field(unsigned int, cpu)
		__field(int, action)
		__field(pid_t, pid)
		__string(comm, comm)
		__field(unsigned long long, timestamp_ns)
	),

	TP_fast_assign(
		__entry->voter_id = voter_id;
		__entry->cpu = cpu;
		__entry->action = action;
		__entry->pid = pid;
		__assign_str(comm);
		__entry->timestamp_ns = ktime_get_real_ns();
	),

	TP_printk("voter=%d cpu=%u action=%s pid=%d comm=%s time=%llu",
		__entry->voter_id, __entry->cpu,
		__entry->action == VOTE_ONLINE ? "ONLINE" : "OFFLINE",
		__entry->pid, __get_str(comm),
		__entry->timestamp_ns)
);

TRACE_EVENT(cpu_hotplug_execute,
	TP_PROTO(
		unsigned int cpu,
		unsigned int bitmap,
		int target_state,
		int current_state,
		int attempt_result,
		unsigned long attempt_time
	),

	TP_ARGS(cpu, bitmap, target_state, current_state, attempt_result, attempt_time),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(unsigned int, bitmap)
		__field(int, target_state)
		__field(int, current_state)
		__field(int, attempt_result)
		__field(unsigned long, attempt_time)
		__field(unsigned long long, timestamp_ns)
		__array(char, result_str, 32)
	),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->bitmap = bitmap;
		__entry->target_state = target_state;
		__entry->current_state = current_state;
		__entry->attempt_result = attempt_result;
		__entry->attempt_time = attempt_time;
		__entry->timestamp_ns = ktime_get_real_ns();

		(target_state == current_state) ?
			snprintf(__entry->result_str, 32, "ALREADY_IN_STATE") :
		(attempt_result == 0) ?
			snprintf(__entry->result_str, 32, "%s_SUCCESS",
				target_state ? "ONLINE" : "OFFLINE") :
			snprintf(__entry->result_str, 32, "%s_FAILED(%d)",
				target_state ? "ONLINE" : "OFFLINE",
				attempt_result);
	),

	TP_printk("cpu=%u bitmap=0x%x target=%d current=%d result=%s attempt_time=%lu timestamp=%llu",
		__entry->cpu, __entry->bitmap,
		__entry->target_state, __entry->current_state,
		__entry->result_str, __entry->attempt_time,
		__entry->timestamp_ns)
);

TRACE_EVENT(idle_wa_update,

	TP_PROTO(unsigned int progress, unsigned int state, bool stop,
		int cnt, unsigned int reg),

	TP_ARGS(progress, state, stop, cnt, reg),

	TP_STRUCT__entry(
		__field(unsigned int,	progress)
		__field(unsigned int,	state)
		__field(bool,	stop)
		__field(int,	cnt)
		__field(unsigned int,	reg)
	),

	TP_fast_assign(
		__entry->progress	= progress;
		__entry->state	= state;
		__entry->stop	= stop;
		__entry->cnt	= cnt;
		__entry->reg	= reg;
	),

	TP_printk("progress=%u state=%u stop=%d cnt=%d reg=%u",
		  __entry->progress, __entry->state, __entry->stop,
		  __entry->cnt, __entry->reg)
);

#endif /* _TRACE_CPU_HOTPLUG_VOTE_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/bcl
#define TRACE_INCLUDE_FILE cpu_hotplug_vote_trace

#include <trace/define_trace.h>
