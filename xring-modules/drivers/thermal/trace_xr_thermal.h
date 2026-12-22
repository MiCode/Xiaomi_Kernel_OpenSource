/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM xr_thermal

#if !defined(_TRACE_XR_THERMAL_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_XR_THERMAL_H

#include <linux/tracepoint.h>

TRACE_EVENT(xr_tz_record,

	TP_PROTO(int tz_id, signed long ktime),

	TP_ARGS(tz_id, ktime),

	TP_STRUCT__entry(
		__field(int,		tz_id)
		__field(signed long,	ktime)
	),

	TP_fast_assign(
		__entry->tz_id	= tz_id;
		__entry->ktime	= ktime;
	),

	TP_printk("tz_id=%d timestamp=%ld",
		__entry->tz_id, __entry->ktime)
);


#endif /* _TRACE_XR_THERMAL_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/thermal

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE trace_xr_thermal

#include <trace/define_trace.h>
