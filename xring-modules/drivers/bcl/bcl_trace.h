/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#undef TRACE_SYSTEM
#define TRACE_SYSTEM bcl

#if !defined(_TRACE_BCL_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_BCL_H

#include <linux/tracepoint.h>

TRACE_EVENT(bcl_power_calc,
	TP_PROTO(int soc, int temp, int cycle, unsigned int base_cap, unsigned int aging_ratio),

	TP_ARGS(soc, temp, cycle, base_cap, aging_ratio),

	TP_STRUCT__entry(
		__field(int, soc)
		__field(int, temp)
		__field(int, cycle)
		__field(unsigned int, base_cap)
		__field(unsigned int, aging_ratio)
	),

	TP_fast_assign(
		__entry->soc = soc;
		__entry->temp = temp;
		__entry->cycle = cycle;
		__entry->base_cap = base_cap;
		__entry->aging_ratio = aging_ratio;
	),

	TP_printk("soc=%d temp=%d cycle=%d base_cap=%umW ratio=%u",
		  __entry->soc, __entry->temp, __entry->cycle, __entry->base_cap, __entry->aging_ratio)
);

TRACE_EVENT(bcl_power_state,
	TP_PROTO(unsigned int power_now, unsigned int power_limit),

	TP_ARGS(power_now, power_limit),

	TP_STRUCT__entry(
		__field(unsigned int, power_now)
		__field(unsigned int, power_limit)
	),

	TP_fast_assign(
		__entry->power_now = power_now;
		__entry->power_limit = power_limit;
	),

	TP_printk("power_now=%umW power_limit=%umW",
		  __entry->power_now, __entry->power_limit)
);

TRACE_EVENT(bcl_policy_applied,
	TP_PROTO(unsigned int power_limit),

	TP_ARGS(power_limit),

	TP_STRUCT__entry(
		__field(unsigned int, power_limit)
	),

	TP_fast_assign(
		__entry->power_limit = power_limit;
	),

	TP_printk("applied policy with power_limit=%umW", __entry->power_limit)
);

#endif /* _TRACE_BCL_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/bcl
#define TRACE_INCLUDE_FILE bcl_trace

#include <trace/define_trace.h>
