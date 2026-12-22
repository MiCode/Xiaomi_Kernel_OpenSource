/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM touch_boost

#if !defined(_TOUCH_BOOST_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TOUCH_BOOST_TRACE_H

#include <linux/tracepoint.h>

TRACE_EVENT(idle_boost_start,
	TP_PROTO(u32 hwirq, int irq, u32 lim_ns, int cpu),
	TP_ARGS(hwirq, irq, lim_ns, cpu),
	TP_STRUCT__entry(
		__field(u32, hwirq)
		__field(int, irq)
		__field(u32, lim_ns)
		__field(int, cpu)
	),
	TP_fast_assign(
		__entry->hwirq = hwirq;
		__entry->irq = irq;
		__entry->lim_ns = lim_ns;
		__entry->cpu = cpu;
	),
	TP_printk(
		"hwirq %u, irq %d, lim_ns %u, cpu %d",
		__entry->hwirq, __entry->irq, __entry->lim_ns, __entry->cpu
	)
);

TRACE_EVENT(idle_boost_end,
	TP_PROTO(int cpu),
	TP_ARGS(cpu),
	TP_STRUCT__entry(
		__field(int, cpu)
	),
	TP_fast_assign(
		__entry->cpu = cpu;
	),
	TP_printk("cpu %d", __entry->cpu)
);

TRACE_EVENT(freq_boost_start,
	TP_PROTO(int cluster_id, int cpu, u32 lim_ns),
	TP_ARGS(cluster_id, cpu, lim_ns),
	TP_STRUCT__entry(
		__field(int, cluster_id)
		__field(int, cpu)
		__field(u32, lim_ns)
	),
	TP_fast_assign(
		__entry->cluster_id = cluster_id;
		__entry->cpu = cpu;
		__entry->lim_ns = lim_ns;
	),
	TP_printk(
		"cluster %d, cpu %d, lim_ns %u",
		__entry->cluster_id, __entry->cpu, __entry->lim_ns
	)
);

TRACE_EVENT(freq_boost_end,
	TP_PROTO(int cluster_id),
	TP_ARGS(cluster_id),
	TP_STRUCT__entry(
		__field(int, cluster_id)
	),
	TP_fast_assign(
		__entry->cluster_id = cluster_id;
	),
	TP_printk("cluster %d", __entry->cluster_id)
);

#endif /* _TOUCH_BOOST_TRACE_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .
#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE touch_boost_trace

/* This part must be outside protection */
#include <trace/define_trace.h>
