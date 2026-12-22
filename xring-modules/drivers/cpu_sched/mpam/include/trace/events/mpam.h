/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM mpam

#if !defined(_TRACE_MPAM_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_MPAM_TRACE_H

#include <linux/tracepoint.h>

TRACE_EVENT(mpam_arbiter_update,

	TP_PROTO(int arb_type, u32 partid, int source, u32 value),

	TP_ARGS(arb_type, partid, source, value),

	TP_STRUCT__entry(
		__field(int, arb_type)
		__field(u32, partid)
		__field(int, source)
		__field(u32, value)
	),

	TP_fast_assign(
		__entry->arb_type = arb_type;
		__entry->partid = partid;
		__entry->source = source;
		__entry->value = value;
	),

	TP_printk("type=%d partid=%u source=%d value=0x%x",
		  __entry->arb_type, __entry->partid,
		  __entry->source, __entry->value)
);

TRACE_EVENT(mpam_tuner_param_change,

	TP_PROTO(const char *mon_name, u32 partid,
		 const char *param, u32 old_val, u32 new_val),

	TP_ARGS(mon_name, partid, param, old_val, new_val),

	TP_STRUCT__entry(
		__string(mon_name, mon_name)
		__field(u32, partid)
		__string(param, param)
		__field(u32, old_val)
		__field(u32, new_val)
	),

	TP_fast_assign(
		__assign_str(mon_name);
		__entry->partid = partid;
		__assign_str(param);
		__entry->old_val = old_val;
		__entry->new_val = new_val;
	),

	TP_printk("mon=%s partid=%u param=%s %u->%u",
		  __get_str(mon_name), __entry->partid,
		  __get_str(param), __entry->old_val, __entry->new_val)
);

#endif /* _TRACE_MPAM_TRACE_H */

/* This must be outside ifdef guard */
#include <trace/define_trace.h>
