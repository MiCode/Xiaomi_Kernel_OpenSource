/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM cme

#if !defined(_TRACE_CME_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_CME_H

#include <linux/tracepoint.h>


TRACE_EVENT(sme_context_switch,
	TP_PROTO(int cpu, int prev_pid, int next_pid, int prev_pri, int next_pri),

	TP_ARGS(cpu, prev_pid, next_pid, prev_pri, next_pri),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, prev_pid)
		__field(int, next_pid)
		__field(int, prev_pri)
		__field(int, next_pri)
	),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->prev_pid = prev_pid;
		__entry->next_pid = next_pid;
		__entry->prev_pri = prev_pri;
		__entry->next_pri = next_pri;
	),

	TP_printk("cpu%u: pid %d smpri %d -> pid %d smpri %d",
		  __entry->cpu, __entry->prev_pid, __entry->prev_pri,
		  __entry->next_pid, __entry->next_pri)
);

#endif


#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/cme
#define TRACE_INCLUDE_FILE trace

#include <trace/define_trace.h>
