/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM mpam_map_mgr_events

#if !defined(_MPAM_MPAM_MGR_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _MPAM_MPAM_MGR_TRACE_H
#include <linux/tracepoint.h>
#include <linux/types.h>

TRACE_EVENT(mpam_context_cpu,
	TP_PROTO(int cpu_id, struct task_struct *prev, struct task_struct *next,
		 u16 prev_partid, u16 next_partid, int prev_cgrp_id, int next_cgrp_id,
		 u32 prev_cgrp_part, u32 next_cgrp_part, u16 core_partid, u64 mpam0_reg),

	TP_ARGS(cpu_id, prev, next, prev_partid, next_partid, prev_cgrp_id, next_cgrp_id,
		prev_cgrp_part, next_cgrp_part,	core_partid, mpam0_reg),

	TP_STRUCT__entry(
		__field(int,  cpu_id)
		__field(int,  prev_pid)
		__array(char, prev_comm, TASK_COMM_LEN)
		__field(int,  next_pid)
		__array(char, next_comm, TASK_COMM_LEN)
		__field(u16,  prev_partid)
		__field(u16,  next_partid)
		__field(int,  prev_cgrp_id)
		__field(int,  next_cgrp_id)
		__field(unsigned int, prev_flags)
		__field(unsigned int, next_flags)
		__field(u32,  prev_cgrp_part)
		__field(u32,  next_cgrp_part)
		__field(u16,  core_partid)
		__field(u64,  mpam0_reg)
	),

	TP_fast_assign(
		__entry->cpu_id = cpu_id;
		__entry->prev_pid = prev == NULL ? -1 : prev->pid;
		memcpy_s(__entry->prev_comm, TASK_COMM_LEN, prev == NULL ? "NULL" : prev->comm, TASK_COMM_LEN);
		__entry->next_pid = next->pid;
		memcpy_s(__entry->next_comm, TASK_COMM_LEN, next->comm, TASK_COMM_LEN);
		__entry->prev_partid = prev_partid;
		__entry->next_partid = next_partid;
		__entry->prev_cgrp_id = prev_cgrp_id;
		__entry->next_cgrp_id = next_cgrp_id;
		__entry->prev_flags = prev->flags;
		__entry->next_flags = next->flags;
		__entry->prev_cgrp_part = prev_cgrp_part;
		__entry->next_cgrp_part = next_cgrp_part;
		__entry->core_partid = core_partid;
		__entry->mpam0_reg = mpam0_reg;
	),

	TP_printk("cpu_id=%d pid=%d->%d, comm=%s->%s, partid=%u->%u, cgrp_id=%u->%u, cgrp_part=%u->%u, core_partid=%u, reg=0x%llx, flags=%u->%u",
		__entry->cpu_id, __entry->prev_pid, __entry->next_pid,
		__entry->prev_comm, __entry->next_comm,
		__entry->prev_partid, __entry->next_partid,
		__entry->prev_cgrp_id, __entry->next_cgrp_id,
		__entry->prev_cgrp_part, __entry->next_cgrp_part, __entry->core_partid,
		__entry->mpam0_reg, __entry->prev_flags, __entry->next_flags)
);

TRACE_EVENT(mpam_set_group,
	TP_PROTO(int cgroup_id, u16 old_partid, u16 new_partid),

	TP_ARGS(cgroup_id, old_partid, new_partid),

	TP_STRUCT__entry(
		__field(int, cgroup_id)
		__field(u16, old_partid)
		__field(u16, new_partid)
	),

	TP_fast_assign(
		__entry->cgroup_id = cgroup_id;
		__entry->old_partid = old_partid;
		__entry->new_partid = new_partid;
	),

	TP_printk("cgroup_id=%d, partid=%u->%u", __entry->cgroup_id,
		__entry->old_partid, __entry->new_partid)
);

TRACE_EVENT(mpam_set_task,
	TP_PROTO(struct task_struct *p, int css_id, u16 old_partid, u16 new_partid),

	TP_ARGS(p, css_id, old_partid, new_partid),

	TP_STRUCT__entry(
		__field(int, pid)
		__array(char, comm, TASK_COMM_LEN)
		__field(int, css_id)
		__field(u16, old_partid)
		__field(u16, new_partid)
	),

	TP_fast_assign(
		__entry->pid = p->pid;
		memcpy_s(__entry->comm, TASK_COMM_LEN, p->comm, TASK_COMM_LEN);
		__entry->css_id = css_id;
		__entry->old_partid = old_partid;
		__entry->new_partid = new_partid;
	),

	TP_printk("pid=%d, css_id=%d, partid: %u->%u", __entry->pid, __entry->css_id,
		__entry->old_partid, __entry->new_partid)
);

TRACE_EVENT(mpam_set_cpu,
	TP_PROTO(int core_id, u16 old_partid, u16 new_partid),

	TP_ARGS(core_id, old_partid, new_partid),

	TP_STRUCT__entry(
		__field(int, core_id)
		__field(u16, old_partid)
		__field(u16, new_partid)
	),

	TP_fast_assign(
		__entry->core_id = core_id;
		__entry->old_partid = old_partid;
		__entry->new_partid = new_partid;
	),

	TP_printk("core_id=%d, partid: %u->%u", __entry->core_id,
		__entry->old_partid, __entry->new_partid)
);

TRACE_EVENT(mpam_msc_set_operation,
	TP_PROTO(int msc_id, u16 reg, u32 value),

	TP_ARGS(msc_id, reg, value),

	TP_STRUCT__entry(
		__field(int, msc_id)
		__field(u16, reg)
		__field(u32, value)
	),

	TP_fast_assign(
		__entry->msc_id = msc_id;
		__entry->reg = reg;
		__entry->value = value;
	),

	TP_printk("msc_id=%d, [0x%04X]=0x%08X", __entry->msc_id,
		__entry->reg, __entry->value)
);

TRACE_EVENT(mpam_qos_set,
	TP_PROTO(long inherit_event, struct task_struct *from, struct task_struct *to,
		u32 from_qos, u32 to_qos),
	TP_ARGS(inherit_event, from, to, from_qos, to_qos),
	TP_STRUCT__entry(
		__field(int, inherit_event)
		__array(char, from_comm, TASK_COMM_LEN)
		__field(int, from_pid)
		__field(u32, from_qos)
		__array(char, to_comm, TASK_COMM_LEN)
		__field(int, to_pid)
		__field(u32, to_qos)
	),
	TP_fast_assign(
		__entry->inherit_event = inherit_event;
		memcpy_s(__entry->from_comm, TASK_COMM_LEN, from ? from->comm : "NULL", TASK_COMM_LEN);
		__entry->from_pid = from ? from->pid : 0;
		__entry->from_qos = from_qos;
		memcpy_s(__entry->to_comm, TASK_COMM_LEN, to ? to->comm : "NULL", TASK_COMM_LEN);
		__entry->to_pid = to ? to->pid : 0;
		__entry->to_qos = to_qos;
	),
	TP_printk("inherit_event=%d from=%s(%d) to=%s(%d) qos=%u -> %u",
		__entry->inherit_event, __entry->from_comm, __entry->from_pid,
		__entry->to_comm, __entry->to_pid, __entry->from_qos, __entry->to_qos)
);

TRACE_EVENT(mpam_qos_partid,
	TP_PROTO(u16 qos_lvl, u16 partid),

	TP_ARGS(qos_lvl, partid),

	TP_STRUCT__entry(
		__field(u16, qos_lvl)
		__field(u16, partid)
	),

	TP_fast_assign(
		__entry->qos_lvl = qos_lvl;
		__entry->partid = partid;
	),

	TP_printk("qos_lvl=%u, partid=%u", __entry->qos_lvl,
		__entry->partid)
);

#endif /*_MPAM_MPAM_MGR_TRACE_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE mpam_trace

/* This part must be outside protection */
#include <trace/define_trace.h>
