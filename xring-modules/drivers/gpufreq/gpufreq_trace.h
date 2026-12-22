/* SPDX-License-Identifier: GPL-2.0 */
/* Copyright (C) 2023 XiaoMi, Inc. */

#include <linux/tracepoint.h>
#undef TRACE_SYSTEM

#define TRACE_SYSTEM power
#if !defined(_TRACE_GPUFREQ_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)

#define _TRACE_GPUFREQ_TRACE_H

DECLARE_EVENT_CLASS(gpu,

		TP_PROTO(unsigned int state, unsigned int gpu_id),

		TP_ARGS(state, gpu_id),

		TP_STRUCT__entry(__field(u32, state) __field(u32, gpu_id)),

		TP_fast_assign(__entry->state = state; __entry->gpu_id = gpu_id;),

		TP_printk("state=%lu gpu_id=%lu", (unsigned long)__entry->state,
			(unsigned long)__entry->gpu_id)
);

DEFINE_EVENT(gpu, gpu_frequency,

		TP_PROTO(unsigned int frequency, unsigned int gpu_id),

		TP_ARGS(frequency, gpu_id)
);

#endif
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/gpufreq
#define TRACE_INCLUDE_FILE gpufreq_trace

#include <trace/define_trace.h>
