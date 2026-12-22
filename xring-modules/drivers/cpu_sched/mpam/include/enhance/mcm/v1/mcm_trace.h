/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM mcm_trace_events

#if !defined(_MCM_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _MCM_TRACE_H
#include <linux/tracepoint.h>
#include <linux/types.h>
#include "enhance/enhance.h"

TRACE_EVENT(mcm_counter,
	TP_PROTO(u64 timestamp,
		 u16 partid,
		 u32 counter_id,
		 u8 counter_type,
		 u32 counter_value,
		 u64 overflow,
		 u64 miss),

	TP_ARGS(timestamp, partid, counter_id, counter_type, counter_value, overflow, miss),

	TP_STRUCT__entry(
		__field(u64, timestamp)
		__field(u16, partid)
		__field(u32, counter_id)
		__field(u8, counter_type)
		__field(u32, counter_value)
		__field(u64, overflow)
		__field(u64, miss)
	),

	TP_fast_assign(
		__entry->timestamp = timestamp;
		__entry->partid = partid;
		__entry->counter_id = counter_id;
		__entry->counter_type = counter_type;
		__entry->counter_value = counter_value;
		__entry->overflow = overflow;
		__entry->overflow = miss;
	),

	TP_printk("[%llu]counter[%u][p:%u][e:%s],v:%u,of:%llu,miss:%llu",
		__entry->timestamp,
		__entry->counter_id,
		__entry->partid,
		mcm_counter_type[__entry->counter_type],
		__entry->counter_value,
		__entry->overflow,
		__entry->miss)
);

#endif /* _MCM_TRACE_H */

/* This part must be outside protection */
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ./enhance/mcm/v1
#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE mcm_trace

#include <trace/define_trace.h>
