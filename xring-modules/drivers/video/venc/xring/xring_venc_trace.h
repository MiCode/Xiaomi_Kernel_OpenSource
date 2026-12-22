/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#undef TRACE_SYSTEM
#define TRACE_SYSTEM venc

#if !defined(_TRACE_VENC_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_VENC_H

#include <linux/tracepoint.h>
#include "xring_vpu_ftrace.h"
#define COMM_LEN (128)

DECLARE_EVENT_CLASS(venc_event_class,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
		__field(u64, cmdbuf_id)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);
		__entry->cmdbuf_id = cmdbuf_id;

	),

	TP_printk("comm=%s  index=%llu",
		__entry->comm,
		__entry->cmdbuf_id
	)
);

DECLARE_EVENT_CLASS(venc_clk_class,
	TP_PROTO(char *comm, u64 frequency),
	TP_ARGS(comm, frequency),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
		__field(u64, frequency)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);
		__entry->frequency = frequency;

	),

	TP_printk("comm=%s  frequency=%llu",
		__entry->comm,
		__entry->frequency
	)
);

DECLARE_EVENT_CLASS(venc_power_class,
	TP_PROTO(char *comm, int level0_power_count, int level1_power_count),
	TP_ARGS(comm, level0_power_count, level1_power_count),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
		__field(int, level0_power_count)
		__field(int, level1_power_count)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);
		__entry->level0_power_count = level0_power_count;
		__entry->level1_power_count = level1_power_count;
	),

	TP_printk("comm=%s level0_power_count=%d level1_power_count=%d",
		__entry->comm,
		__entry->level0_power_count,
		__entry->level1_power_count
	)
);

DEFINE_EVENT(venc_event_class, process_vce_slice_irq,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, proccess_vce_segment_polling_timeout_irq,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, process_abnormal_err_irq,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, process_ufbc_abn_irq,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, xring_wfd_send_slice_msg,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, link_and_run_cmdbuf,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, wait_cmdbuf_ready,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, hantrovcmd_isr_hw_abort,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, hantrovcmd_isr_hw_timeout,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, hantrovcmd_isr_cmd_err,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);

DEFINE_EVENT(venc_event_class, hantrovcmd_isr_finish_success,
	TP_PROTO(char *comm, u64 cmdbuf_id),
	TP_ARGS(comm, cmdbuf_id)
);
DEFINE_EVENT(venc_power_class, venc_power_on,
	TP_PROTO(char *comm, int level0_power_count, int level1_power_count),
	TP_ARGS(comm, level0_power_count, level1_power_count)
);
DEFINE_EVENT(venc_power_class, venc_power_off,
	TP_PROTO(char *comm, int level0_power_count, int level1_power_count),
	TP_ARGS(comm, level0_power_count, level1_power_count)
);
DEFINE_EVENT(venc_clk_class, venc_clk_get_rate,
	TP_PROTO(char *comm, u64 frequency),
	TP_ARGS(comm, frequency)
);
DEFINE_EVENT(venc_clk_class, venc_clk_config_rate,
	TP_PROTO(char *comm, u64 frequency),
	TP_ARGS(comm, frequency)
);
#define TRACE_VENC_EVENT(trace_mask, trace_func, event_desc, cmdbuf_id) \
	do { \
		if ((xring_ftraceMask) & (trace_mask)) { \
			char __trace_comm[COMM_LEN] = {0}; \
			snprintf(__trace_comm, COMM_LEN, "[%s:%d]: %s;", \
				__func__, __LINE__, event_desc); \
			trace_##trace_func(__trace_comm, cmdbuf_id); \
		} \
	} while (0)

#define TRACE_VENC_POWER(trace_mask, trace_func, event_desc, level0_power_count, level1_power_count) \
	do { \
		if ((xring_ftraceMask) & (trace_mask)) { \
			char __trace_comm[COMM_LEN] = {0}; \
			snprintf(__trace_comm, COMM_LEN, "[%s:%d]: %s;", \
				__func__, __LINE__, event_desc); \
			trace_##trace_func(__trace_comm, level0_power_count, level1_power_count); \
		} \
	} while (0)

#define TRACE_VENC_CLK(trace_mask, trace_func, event_desc, frequency) \
	do { \
		if ((xring_ftraceMask) & (trace_mask)) { \
			char __trace_comm[COMM_LEN] = {0}; \
			snprintf(__trace_comm, COMM_LEN, "[%s:%d]: %s;", \
				__func__, __LINE__, event_desc); \
			trace_##trace_func(__trace_comm, frequency); \
		} \
	} while (0)

#endif /* if !defined(_TRACE_VENC_H) || defined(TRACE_HEADER_MULTI_READ) */

/* This part must be outside protection */
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ./xring
#define TRACE_INCLUDE_FILE xring_venc_trace
/* This part must be outside protection */
#include <trace/define_trace.h>
