/* SPDX-License-Identifier: GPL-2.0 */
#undef TRACE_SYSTEM
#define TRACE_SYSTEM dpu

#if !defined(_TRACE_DPU_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_DPU_H

#include <linux/tracepoint.h>
#include <linux/version.h>
#include <linux/sched.h>

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_FILE dpu_trace

#define COMM_LEN (50)

DECLARE_EVENT_CLASS(dpu_comm_class,
	TP_PROTO(char *comm),
	TP_ARGS(comm),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);

	),

	TP_printk("comm=%s",
		  __entry->comm
	)
)

DECLARE_EVENT_CLASS(dpu_comm_class_v2,
	TP_PROTO(char *comm, u64 frame_no),
	TP_ARGS(comm, frame_no),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
		__field(u64, frame_no)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);
		__entry->frame_no = frame_no;

	),

	TP_printk("comm=%s, frame_no=%llu",
		  __entry->comm,
		  __entry->frame_no
	)
)

DECLARE_EVENT_CLASS(dpu_irq_class,
	TP_PROTO(char *irq_name, u64 intr_type),
	TP_ARGS(irq_name, intr_type),

	TP_STRUCT__entry(
		__array(char, irq_name, COMM_LEN)
		__field(u64, intr_type)
	),

	TP_fast_assign(
		strncpy(__entry->irq_name, irq_name, COMM_LEN);
		__entry->intr_type = intr_type;

	),

	TP_printk("comm=%s, intr_type=%llu",
		  __entry->irq_name,
		  __entry->intr_type
	)
)

DECLARE_EVENT_CLASS(dpu_perf_class,
	TP_PROTO(char *comm, u64 aclk_rate, u64 mclk_rate),
	TP_ARGS(comm, aclk_rate, mclk_rate),

	TP_STRUCT__entry(
		__array(char, comm, COMM_LEN)
		__field(u64, aclk_rate)
		__field(u64, mclk_rate)
	),

	TP_fast_assign(
		strncpy(__entry->comm, comm, COMM_LEN);
		__entry->aclk_rate = aclk_rate;
		__entry->mclk_rate = mclk_rate;

	),

	TP_printk("perf_update=%s, aclk_rate=%llu, mclk_rate=%llu",
		  __entry->comm,
		  __entry->aclk_rate,
		  __entry->mclk_rate
	)
)

DECLARE_EVENT_CLASS(dpu_feature_class,
	TP_PROTO(char *feature_name, u64 info),
	TP_ARGS(feature_name, info),

	TP_STRUCT__entry(
		__array(char, feature_name, COMM_LEN)
		__field(u64, info)
	),

	TP_fast_assign(
		strncpy(__entry->feature_name, feature_name, COMM_LEN);
		__entry->info = info;

	),

	TP_printk("comm=%s, info=%llu",
		  __entry->feature_name,
		  __entry->info
	)
)

DECLARE_EVENT_CLASS(dpu_expected_present_class,
	TP_PROTO(u64 expected_present_time, u64 cur_time, u64 sleep_time),
	TP_ARGS(expected_present_time, cur_time, sleep_time),

	TP_STRUCT__entry(
		__field(u64, expected_present_time)
		__field(u64, cur_time)
		__field(u64, sleep_time)
	),

	TP_fast_assign(
		__entry->expected_present_time = expected_present_time;
		__entry->cur_time = cur_time;
		__entry->sleep_time = sleep_time;
	),

	TP_printk("expected_present_time %llu, cur_time %llu, sleep_time %llu",
		  __entry->expected_present_time,
		  __entry->cur_time,
		  __entry->sleep_time
	)
)

DEFINE_EVENT(dpu_comm_class, dpu_kms_fence_force_signal,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_comm_class_v2, dpu_kms_commit_work,
	TP_PROTO(char *comm, u64 frame_no),
	TP_ARGS(comm, frame_no)
);

DEFINE_EVENT(dpu_comm_class, dpu_kms_wait_for_fences,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_comm_class, dpu_drm_atomic_commit_tail,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_comm_class, dpu_hw_dvfs_enable,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_comm_class, dpu_exception_dma_dbg_irq_dump,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_comm_class, dpu_hw_dvfs_disable,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_irq_class, dsi_irq_handler,
	TP_PROTO(char *irq_name, u64 intr_type),
	TP_ARGS(irq_name, intr_type)
);

DEFINE_EVENT(dpu_irq_class, dpu_wb_irq_handler,
	TP_PROTO(char *irq_name, u64 intr_type),
	TP_ARGS(irq_name, intr_type)
);

DEFINE_EVENT(dpu_irq_class, dpu_cmd_idle_enter,
	TP_PROTO(char *irq_name, u64 intr_type),
	TP_ARGS(irq_name, intr_type)
);

DEFINE_EVENT(dpu_irq_class, dpu_cmd_idle_exit,
	TP_PROTO(char *irq_name, u64 intr_type),
	TP_ARGS(irq_name, intr_type)
);

DEFINE_EVENT(dpu_perf_class, _do_dpu_core_perf_update,
	TP_PROTO(char *clk, u64 aclk_rate, u64 mclk_rate),
	TP_ARGS(clk, aclk_rate, mclk_rate)
);

DEFINE_EVENT(dpu_irq_class, dp_irq_handler,
	TP_PROTO(char *irq_name, u64 id),
	TP_ARGS(irq_name, id)
);

DEFINE_EVENT(dpu_comm_class, dsi_panel_esd_irq_ctrl,
	TP_PROTO(char *comm),
	TP_ARGS(comm)
);

DEFINE_EVENT(dpu_irq_class, dsi_display_esd_irq_handle,
	TP_PROTO(char *irq_name, u64 id),
	TP_ARGS(irq_name, id)
);

DEFINE_EVENT(dpu_feature_class, dpu_crtc_dsc_update,
	TP_PROTO(char *comm, u64 damage_height),
	TP_ARGS(comm, damage_height)
);

DEFINE_EVENT(dpu_expected_present_class, dpu_handle_expect_present_time,
	TP_PROTO(u64 expected_present_time, u64 cur_time, u64 sleep_time),
	TP_ARGS(expected_present_time, cur_time, sleep_time)
);

TRACE_EVENT(tracing_mark_write,
	TP_PROTO(char trace_type, const struct task_struct *task,
		const char *name, int value),
	TP_ARGS(trace_type, task, name, value),
	TP_STRUCT__entry(
			__field(char, type)
			__field(int, pid)
			__string(name, name)
			__field(int, value)
	),
	TP_fast_assign(
			__entry->type = trace_type;
			__entry->pid = task ? task->tgid : 0;
			__assign_str(name);
			__entry->value = value;
	),
	TP_printk("%c|%d|%s|%d", __entry->type,
			__entry->pid, __get_str(name), __entry->value)
);

#define dpu_atrace trace_tracing_mark_write

#define DPU_ATRACE_BEGIN(name) dpu_atrace('B', current, name, 0)
#define DPU_ATRACE_END(name) dpu_atrace('E', current, name, 0)
#define DPU_ATRACE_INST(name) dpu_atrace('I', current, name, 0)
#define DPU_ATRACE_INST_VAL(name, value) dpu_atrace('I', current, name, value)

#ifndef _DPU_ATRACE_FUNC_HELP_H
#define _DPU_ATRACE_FUNC_HELP_H

static inline void __dpu_atrace_end(const char **name_ptr)
{
	if (name_ptr && *name_ptr)
		dpu_atrace('E', current, *name_ptr, 0);
}

#define _JOIN(x, y) x##y
#define _UNIQUE(x) _JOIN(x, __LINE__)

#define DPU_ATRACE_NAME_IMPL(unique_name, name) \
	const char *unique_name __attribute__((cleanup(__dpu_atrace_end))) = (name); \
	dpu_atrace('B', current, unique_name, 0)

/* Must ensure that char* of name are not destroyed when the scope exits, do not use malloc char* .
 * scope is from this macro to end of the function or {}.
 */
#define DPU_ATRACE_NAME(name) DPU_ATRACE_NAME_IMPL(_UNIQUE(__dpu_trace_name_), name)

#define DPU_ATRACE_FUNC() DPU_ATRACE_NAME(__func__)

#endif /* _DPU_ATRACE_FUNC_HELP_H */

#endif /* if !defined(_TRACE_DPU_H) || defined(TRACE_HEADER_MULTI_READ) */

/* This part must be outside protection */
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .
/* This part must be outside protection */
#include <trace/define_trace.h>
