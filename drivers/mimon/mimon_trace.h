// SPDX-License-Identifier: GPL-2.0
/*
 * mimon_trace.h - mimon ftrace event definition
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#if !defined(TRACE_MIMON_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define TRACE_MIMON_TRACE_H

#include <linux/version.h>
#include <linux/tracepoint.h>

#undef TRACE_SYSTEM
#define TRACE_SYSTEM mimon

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE mimon_trace

#define MAX_TRACE_STR_LEN 128

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 10, 0)
TRACE_EVENT(mimon_trace,
	TP_PROTO(const char *info),
	TP_ARGS(info),
	TP_STRUCT__entry(
		__string(info, info)
	),
	TP_fast_assign(
		__assign_str(info, info);
	),
	TP_printk("%s", __get_str(info))
);
#else
TRACE_EVENT(mimon_trace,
	TP_PROTO(const char *info),
	TP_ARGS(info),
	TP_STRUCT__entry(
		__string(info, info)
	),
	TP_fast_assign(
		__assign_str(info);
	),
	TP_printk("%s", __get_str(info))
);
#endif

void __mimon_trace_format(const char *fmt, ...);

/*
 * mimon_trace_format - trace with printf-style format
 *
 * Wraps the enabled check in a macro so that when tracing is disabled,
 * the format arguments are never evaluated and no stack frame is set up
 * for the varargs function.
 */
#define mimon_trace_format(fmt, ...)					\
do {									\
	if (trace_mimon_trace_enabled())				\
		__mimon_trace_format(fmt, ##__VA_ARGS__);		\
} while (0)

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#include <trace/define_trace.h>
#endif
