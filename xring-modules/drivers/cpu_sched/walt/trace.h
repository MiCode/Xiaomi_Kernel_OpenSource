/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM schedwalt

#if !defined(_TRACE_WALT_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_WALT_H

#include <linux/tracepoint.h>

#include "walt.h"

struct rq;
struct group_cpu_time;
struct walt_task_struct;
struct walt_rq;
struct walt_related_thread_group;

extern const char *task_event_names[];
TRACE_EVENT(sched_get_underly_freq,

	TP_PROTO(int id, unsigned long delta, int cpu,
			uint32_t cpu_max_possible_freq,
			unsigned long new_cap,
			unsigned long arch_scale_cpu_capacity,
			unsigned long vote_cap),

	TP_ARGS(id, delta, cpu,
		cpu_max_possible_freq, new_cap,
		arch_scale_cpu_capacity, vote_cap),

	TP_STRUCT__entry(
		__field(int,	id)
		__field(unsigned long,	delta)
		__field(int,	cpu)
		__field(uint32_t,	cpu_max_possible_freq)
		__field(unsigned long,	new_cap)
		__field(unsigned long,	arch_scale_cpu_capacity)
		__field(unsigned long,	vote_cap)
	),

	TP_fast_assign(
		__entry->id					= id;
		__entry->delta				= delta;
		__entry->cpu				= cpu;
		__entry->cpu_max_possible_freq	= cpu_max_possible_freq;
		__entry->new_cap				= new_cap;
		__entry->arch_scale_cpu_capacity	= arch_scale_cpu_capacity;
		__entry->vote_cap				= vote_cap;

	),

	TP_printk("id=%d delta=%lu cpu=%d max_possible_freq=%u new_cap=%lu arch_scale_cpu_cap=%lu vote_cap=%lu ",
	__entry->id,
	__entry->delta,
	__entry->cpu,
	__entry->cpu_max_possible_freq,
	__entry->new_cap,
	__entry->arch_scale_cpu_capacity,
	__entry->vote_cap)
);

TRACE_EVENT(sched_restore_cpu_cap,

	TP_PROTO(int cpu, unsigned long old_cap, unsigned long arch_scale_cpu_capacity),

	TP_ARGS(cpu, old_cap, arch_scale_cpu_capacity),

	TP_STRUCT__entry(
		__field(int,	cpu)
		__field(unsigned long,	old_cap)
		__field(unsigned long,	arch_scale_cpu_capacity)
	),

	TP_fast_assign(
		__entry->cpu				= cpu;
		__entry->old_cap				= old_cap;
		__entry->arch_scale_cpu_capacity	= arch_scale_cpu_capacity;
	),

	TP_printk("cpu=%d old_cap=%lu arch_scale_cpu_cap=%lu",
	__entry->cpu,
	__entry->old_cap,
	__entry->arch_scale_cpu_capacity)
);

TRACE_EVENT(sched_update_pred_demand,

	TP_PROTO(struct task_struct *p, u32 runtime,
		 unsigned int pred_demand_scaled, int start,
		 int first, int final, struct walt_task_struct *wts),

	TP_ARGS(p, runtime, pred_demand_scaled, start, first, final, wts),

	TP_STRUCT__entry(
		__array(char,		comm, TASK_COMM_LEN)
		__field(pid_t,		pid)
		__field(unsigned int,	runtime)
		__field(unsigned int,	pred_demand_scaled)
		__array(u8,		bucket, NUM_BUSY_BUCKETS)
		__field(int,		cpu)
		__field(int,		start)
		__field(int,		first)
		__field(int,		final)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->runtime	= runtime;
		__entry->pred_demand_scaled	= pred_demand_scaled;
		memcpy(__entry->bucket, wts->busy_buckets,
					NUM_BUSY_BUCKETS * sizeof(u8));
		__entry->cpu		= task_cpu(p);
		__entry->start		= start;
		__entry->first		= first;
		__entry->final		= final;
	),

	TP_printk("%d (%s): runtime %u cpu %d pred_demand_scaled %u start %d first %d final %d (buckets: %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u)",
		__entry->pid, __entry->comm,
		__entry->runtime, __entry->cpu,
		__entry->pred_demand_scaled, __entry->start, __entry->first, __entry->final,
		__entry->bucket[0], __entry->bucket[1],
		__entry->bucket[2], __entry->bucket[3], __entry->bucket[4],
		__entry->bucket[5], __entry->bucket[6], __entry->bucket[7],
		__entry->bucket[8], __entry->bucket[9], __entry->bucket[10],
		__entry->bucket[11], __entry->bucket[12], __entry->bucket[13],
		__entry->bucket[14], __entry->bucket[15])
);

TRACE_EVENT(sched_update_history,

	TP_PROTO(struct rq *rq, struct task_struct *p, u32 runtime, int samples,
			enum task_event evt, struct walt_rq *wrq, struct walt_task_struct *wts),

	TP_ARGS(rq, p, runtime, samples, evt, wrq, wts),

	TP_STRUCT__entry(
		__array(char,			comm, TASK_COMM_LEN)
		__field(pid_t,			pid)
		__field(unsigned int,		runtime)
		__field(int,			samples)
		__field(enum task_event,	evt)
		__field(unsigned int,		demand)
		__field(unsigned int,		coloc_demand)
		__field(unsigned int,		pred_demand_scaled)
		__array(u32,			hist, RAVG_HIST_SIZE)
		__array(u16,			hist_util, RAVG_HIST_SIZE)
		__field(unsigned int,		nr_big_tasks)
		__field(int,			cpu)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->runtime	= runtime;
		__entry->samples	= samples;
		__entry->evt		= evt;
		__entry->demand		= wts->demand;
		__entry->coloc_demand	= wts->coloc_demand;
		__entry->pred_demand_scaled	= wts->pred_demand_scaled;
		memcpy(__entry->hist, wts->sum_history,
					RAVG_HIST_SIZE * sizeof(u32));
		memcpy(__entry->hist_util, wts->sum_history_util,
					RAVG_HIST_SIZE * sizeof(u16));
		__entry->nr_big_tasks	= wrq->walt_stats.nr_big_tasks;
		__entry->cpu		= rq->cpu;
	),

	TP_printk("%d (%s): runtime %u samples %d event %s demand %u (hist: %u %u %u %u %u) (hist_util: %u %u %u %u %u) coloc_demand %u pred_demand_scaled %u cpu %d nr_big %u",
		__entry->pid, __entry->comm,
		__entry->runtime, __entry->samples,
		task_event_names[__entry->evt],
		__entry->demand,
		__entry->hist[0], __entry->hist[1],
		__entry->hist[2], __entry->hist[3],
		__entry->hist[4],
		__entry->hist_util[0], __entry->hist_util[1],
		__entry->hist_util[2], __entry->hist_util[3],
		__entry->hist_util[4],
		__entry->coloc_demand, __entry->pred_demand_scaled,
		__entry->cpu, __entry->nr_big_tasks)
);

TRACE_EVENT(sched_get_task_cpu_cycles,

	TP_PROTO(int cpu, int event, u64 cycles,
			u64 exec_time, struct task_struct *p),

	TP_ARGS(cpu, event, cycles, exec_time, p),

	TP_STRUCT__entry(
		__field(int,	cpu)
		__field(int,	event)
		__field(u64,	cycles)
		__field(u64,	exec_time)
		__field(u32,	freq)
		__field(u32,	legacy_freq)
		__field(u32,	max_freq)
		__field(pid_t,	pid)
		__array(char,	comm, TASK_COMM_LEN)
	),

	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->event		= event;
		__entry->cycles		= cycles;
		__entry->exec_time	= exec_time;
		__entry->freq		= cpu_cycles_to_freq(cycles, exec_time);
		__entry->legacy_freq	= sched_cpu_legacy_freq(cpu);
		__entry->max_freq	= cpu_max_freq(cpu);
		__entry->pid		= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
	),

	TP_printk("cpu=%d event=%d cycles=%llu exec_time=%llu freq=%u legacy_freq=%u max_freq=%u task=%d (%s)",
		  __entry->cpu, __entry->event, __entry->cycles,
		  __entry->exec_time, __entry->freq, __entry->legacy_freq,
		  __entry->max_freq, __entry->pid, __entry->comm)
);

TRACE_EVENT(sched_update_task_ravg,

	TP_PROTO(struct task_struct *p, struct rq *rq, enum task_event evt,
		 u64 wallclock, u64 irqtime,
		 struct group_cpu_time *cpu_time, struct walt_rq *wrq,
		 struct walt_task_struct *wts, u64 walt_irq_work_lastq_ws),

	TP_ARGS(p, rq, evt, wallclock, irqtime, cpu_time, wrq, wts, walt_irq_work_lastq_ws),

	TP_STRUCT__entry(
		__array(char,			comm, TASK_COMM_LEN)
		__field(pid_t,			pid)
		__field(pid_t,			cur_pid)
		__field(unsigned int,		cur_scale)
		__field(u64,			wallclock)
		__field(u64,			mark_start)
		__field(u64,			delta_m)
		__field(u64,			win_start)
		__field(u64,			delta)
		__field(u64,			irqtime)
		__field(enum task_event,	evt)
		__field(unsigned int,		demand)
		__field(unsigned int,		coloc_demand)
		__field(unsigned int,		sum)
		__field(int,			cpu)
		__field(unsigned int,		pred_demand_scaled)
		__field(u64,			rq_cs)
		__field(u64,			rq_ps)
		__field(u64,			grp_cs)
		__field(u64,			grp_ps)
		__field(u64,			grp_nt_cs)
		__field(u64,			grp_nt_ps)
		__field(u32,			curr_window)
		__field(u32,			prev_window)
		__dynamic_array(u32,		curr_sum, nr_cpu_ids)
		__dynamic_array(u32,		prev_sum, nr_cpu_ids)
		__field(u64,			nt_cs)
		__field(u64,			nt_ps)
		__field(u64,			active_time)
		__field(u32,			curr_top)
		__field(u32,			prev_top)
		__field(u64,			walt_irq_work_lastq_ws)
	),

	TP_fast_assign(
		__entry->wallclock	= wallclock;
		__entry->win_start	= wrq->window_start;
		__entry->delta		= (wallclock - wrq->window_start);
		__entry->evt		= evt;
		__entry->cpu		= rq->cpu;
		__entry->cur_pid	= rq->curr->pid;
		__entry->cur_scale	= wrq->task_exec_scale;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->mark_start	= wts->mark_start;
		__entry->delta_m	= (wallclock - wts->mark_start);
		__entry->demand		= wts->demand;
		__entry->coloc_demand	= wts->coloc_demand;
		__entry->sum		= wts->sum;
		__entry->irqtime	= irqtime;
		__entry->pred_demand_scaled	= wts->pred_demand_scaled;
		__entry->rq_cs		= wrq->curr_runnable_sum;
		__entry->rq_ps		= wrq->prev_runnable_sum;
		__entry->grp_cs		= cpu_time ? cpu_time->curr_runnable_sum : 0;
		__entry->grp_ps		= cpu_time ? cpu_time->prev_runnable_sum : 0;
		__entry->grp_nt_cs	= cpu_time ?
					cpu_time->nt_curr_runnable_sum : 0;
		__entry->grp_nt_ps	= cpu_time ?
					cpu_time->nt_prev_runnable_sum : 0;
		__entry->curr_window	= wts->curr_window;
		__entry->prev_window	= wts->prev_window;
		__window_data(__get_dynamic_array(curr_sum),
						wts->curr_window_cpu);
		__window_data(__get_dynamic_array(prev_sum),
						wts->prev_window_cpu);
		__entry->nt_cs		= wrq->nt_curr_runnable_sum;
		__entry->nt_ps		= wrq->nt_prev_runnable_sum;
		__entry->active_time	= wts->active_time;
		__entry->curr_top	= wrq->curr_top;
		__entry->prev_top	= wrq->prev_top;
		__entry->walt_irq_work_lastq_ws	= walt_irq_work_lastq_ws;
	),

	TP_printk("wc %llu ws %llu delta %llu event %s cpu %d cur_scale %u cur_pid %d task %d (%s) ms %llu delta %llu demand %u coloc_demand: %u sum %u irqtime %llu pred_demand_scaled %u rq_cs %llu rq_ps %llu cur_window %u (%s) prev_window %u (%s) nt_cs %llu nt_ps %llu active_time %llu grp_cs %lld grp_ps %lld, grp_nt_cs %llu, grp_nt_ps: %llu curr_top %u prev_top %u global_ws %llu",
		__entry->wallclock, __entry->win_start, __entry->delta,
		task_event_names[__entry->evt], __entry->cpu,
		__entry->cur_scale, __entry->cur_pid,
		__entry->pid, __entry->comm, __entry->mark_start,
		__entry->delta_m, __entry->demand, __entry->coloc_demand,
		__entry->sum, __entry->irqtime, __entry->pred_demand_scaled,
		__entry->rq_cs, __entry->rq_ps, __entry->curr_window,
		__window_print(p, __get_dynamic_array(curr_sum), nr_cpu_ids),
		__entry->prev_window,
		__window_print(p, __get_dynamic_array(prev_sum), nr_cpu_ids),
		__entry->nt_cs, __entry->nt_ps,
		__entry->active_time, __entry->grp_cs,
		__entry->grp_ps, __entry->grp_nt_cs, __entry->grp_nt_ps,
		__entry->curr_top, __entry->prev_top, __entry->walt_irq_work_lastq_ws)
);

TRACE_EVENT(sched_update_task_ravg_mini,

	TP_PROTO(struct task_struct *p, struct rq *rq, enum task_event evt,
		 u64 wallclock, u64 irqtime,
		 struct group_cpu_time *cpu_time, struct walt_rq *wrq,
		 struct walt_task_struct *wts, u64 walt_irq_work_lastq_ws),

	TP_ARGS(p, rq, evt, wallclock, irqtime, cpu_time, wrq, wts, walt_irq_work_lastq_ws),

	TP_STRUCT__entry(
		__array(char,			comm, TASK_COMM_LEN)
		__field(pid_t,			pid)
		__field(u64,			wallclock)
		__field(u64,			mark_start)
		__field(u64,			delta_m)
		__field(u64,			win_start)
		__field(u64,			delta)
		__field(enum task_event,	evt)
		__field(unsigned int,		demand)
		__field(int,			cpu)
		__field(u64,			rq_cs)
		__field(u64,			rq_ps)
		__field(u64,			grp_cs)
		__field(u64,			grp_ps)
		__field(u32,			curr_window)
		__field(u32,			prev_window)
		__field(u64,			walt_irq_work_lastq_ws)
	),

	TP_fast_assign(
		__entry->wallclock	= wallclock;
		__entry->win_start	= wrq->window_start;
		__entry->delta		= (wallclock - wrq->window_start);
		__entry->evt		= evt;
		__entry->cpu		= rq->cpu;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->mark_start	= wts->mark_start;
		__entry->delta_m	= (wallclock - wts->mark_start);
		__entry->demand		= wts->demand;
		__entry->rq_cs		= wrq->curr_runnable_sum;
		__entry->rq_ps		= wrq->prev_runnable_sum;
		__entry->grp_cs		= cpu_time ? cpu_time->curr_runnable_sum : 0;
		__entry->grp_ps		= cpu_time ? cpu_time->prev_runnable_sum : 0;
		__entry->curr_window	= wts->curr_window;
		__entry->prev_window	= wts->prev_window;
		__entry->walt_irq_work_lastq_ws	= walt_irq_work_lastq_ws;
	),

	TP_printk("wc %llu ws %llu delta %llu event %s cpu %d task %d (%s) ms %llu delta %llu demand %u rq_cs %llu rq_ps %llu cur_window %u prev_window %u grp_cs %lld grp_ps %lld global_ws %llu",
		__entry->wallclock, __entry->win_start, __entry->delta,
		task_event_names[__entry->evt], __entry->cpu,
		__entry->pid, __entry->comm, __entry->mark_start,
		__entry->delta_m, __entry->demand,
		__entry->rq_cs, __entry->rq_ps, __entry->curr_window,
		__entry->prev_window, __entry->grp_cs, __entry->grp_ps,
		__entry->walt_irq_work_lastq_ws)
);

struct migration_sum_data;
extern const char *migrate_type_names[];

TRACE_EVENT(sched_set_preferred_cluster,

	TP_PROTO(struct walt_related_thread_group *grp, u64 total_demand,
		bool prev_skip_min, unsigned int sched_group_upmigrate,
		unsigned int sched_group_downmigrate),

	TP_ARGS(grp, total_demand, prev_skip_min, sched_group_upmigrate, sched_group_downmigrate),

	TP_STRUCT__entry(
		__field(int,		id)
		__field(u64,		total_demand)
		__field(bool,		skip_min)
		__field(bool,		prev_skip_min)
		__field(u64,		start_ktime_ts)
		__field(u64,		last_update)
		__field(unsigned int,	sysctl_sched_hyst_min_coloc_ns)
		__field(u64,		downmigrate_ts)
		__field(unsigned int,	sched_group_upmigrate)
		__field(unsigned int,	sched_group_downmigrate)
	),

	TP_fast_assign(
		__entry->id		= grp->id;
		__entry->total_demand	= total_demand;
		__entry->skip_min	= grp->skip_min;
		__entry->prev_skip_min	= prev_skip_min;
		__entry->start_ktime_ts	= grp->start_ktime_ts;
		__entry->last_update	= grp->last_update;
		__entry->sysctl_sched_hyst_min_coloc_ns = sysctl_sched_hyst_min_coloc_ns;
		__entry->downmigrate_ts	= grp->downmigrate_ts;
		__entry->sched_group_upmigrate = sched_group_upmigrate;
		__entry->sched_group_downmigrate = sched_group_downmigrate;
	),

	TP_printk("group_id %d total_demand %llu skip_min %d prev_skip_min %d start_ktime_ts %llu last_update %llu min_coloc_ns %u downmigrate_ts %llu group_upmigrate %u group_downmigrate %u",
			__entry->id, __entry->total_demand,
			__entry->skip_min, __entry->prev_skip_min,
			__entry->start_ktime_ts, __entry->last_update,
			__entry->sysctl_sched_hyst_min_coloc_ns,
			__entry->downmigrate_ts,
			__entry->sched_group_upmigrate, __entry->sched_group_downmigrate)
);

TRACE_EVENT(sched_migration_update_sum,

	TP_PROTO(struct task_struct *p, enum migrate_types migrate_type,
							struct rq *rq),

	TP_ARGS(p, migrate_type, rq),

	TP_STRUCT__entry(
		__field(int,			tcpu)
		__field(int,			pid)
		__field(enum migrate_types,	migrate_type)
		__field(s64,			src_cs)
		__field(s64,			src_ps)
		__field(s64,			dst_cs)
		__field(s64,			dst_ps)
		__field(s64,			src_nt_cs)
		__field(s64,			src_nt_ps)
		__field(s64,			dst_nt_cs)
		__field(s64,			dst_nt_ps)
	),

	TP_fast_assign(
		__entry->tcpu		= task_cpu(p);
		__entry->pid		= p->pid;
		__entry->migrate_type	= migrate_type;
		__entry->src_cs		= __get_update_sum(rq, migrate_type,
							   true, false, true);
		__entry->src_ps		= __get_update_sum(rq, migrate_type,
							   true, false, false);
		__entry->dst_cs		= __get_update_sum(rq, migrate_type,
							   false, false, true);
		__entry->dst_ps		= __get_update_sum(rq, migrate_type,
							   false, false, false);
		__entry->src_nt_cs	= __get_update_sum(rq, migrate_type,
							   true, true, true);
		__entry->src_nt_ps	= __get_update_sum(rq, migrate_type,
							   true, true, false);
		__entry->dst_nt_cs	= __get_update_sum(rq, migrate_type,
							   false, true, true);
		__entry->dst_nt_ps	= __get_update_sum(rq, migrate_type,
							   false, true, false);
	),

	TP_printk("pid %d task_cpu %d migrate_type %s src_cs %llu src_ps %llu dst_cs %lld dst_ps %lld src_nt_cs %llu src_nt_ps %llu dst_nt_cs %lld dst_nt_ps %lld",
		__entry->pid, __entry->tcpu,
		migrate_type_names[__entry->migrate_type],
		__entry->src_cs, __entry->src_ps, __entry->dst_cs,
		__entry->dst_ps, __entry->src_nt_cs, __entry->src_nt_ps,
		__entry->dst_nt_cs, __entry->dst_nt_ps)
);

TRACE_EVENT(sched_set_boost,

	TP_PROTO(int type),

	TP_ARGS(type),

	TP_STRUCT__entry(
		__field(int, type)
	),

	TP_fast_assign(
		__entry->type = type;
	),

	TP_printk("type %d", __entry->type)
);

TRACE_EVENT(sched_load_to_gov,

	TP_PROTO(struct rq *rq, u64 aggr_grp_load, u32 tt_load,
		int freq_aggr, u64 load, int policy,
		int big_task_rotation,
		unsigned int user_hint,
		struct walt_rq *wrq,
		unsigned int reasons),
	TP_ARGS(rq, aggr_grp_load, tt_load, freq_aggr, load, policy,
		big_task_rotation, user_hint, wrq, reasons),

	TP_STRUCT__entry(
		__field(int,	cpu)
		__field(int,	policy)
		__field(int,	ed_task_pid)
		__field(u64,	aggr_grp_load)
		__field(int,	freq_aggr)
		__field(u64,	tt_load)
		__field(u64,	rq_ps)
		__field(u64,	grp_rq_ps)
		__field(u64,	nt_ps)
		__field(u64,	grp_nt_ps)
		__field(u64,	pl)
		__field(u64,	load)
		__field(int,	big_task_rotation)
		__field(unsigned int, user_hint)
		__field(unsigned int, reasons)
	),

	TP_fast_assign(
		__entry->cpu		= cpu_of(rq);
		__entry->policy		= policy;
		__entry->ed_task_pid	=
				wrq->ed_task ? wrq->ed_task->pid : -1;
		__entry->aggr_grp_load	= aggr_grp_load;
		__entry->freq_aggr	= freq_aggr;
		__entry->tt_load	= tt_load;
		__entry->rq_ps		= wrq->prev_runnable_sum;
		__entry->grp_rq_ps	= wrq->grp_time.prev_runnable_sum;
		__entry->nt_ps		= wrq->nt_prev_runnable_sum;
		__entry->grp_nt_ps	= wrq->grp_time.nt_prev_runnable_sum;
		__entry->pl		= wrq->walt_stats.pred_demands_sum_scaled;
		__entry->load		= load;
		__entry->big_task_rotation	= big_task_rotation;
		__entry->user_hint	= user_hint;
		__entry->reasons	= reasons;
	),

	TP_printk("cpu=%d policy=%d ed_task_pid=%d aggr_grp_load=%llu freq_aggr=%d tt_load=%llu rq_ps=%llu grp_rq_ps=%llu nt_ps=%llu grp_nt_ps=%llu pl=%llu load=%llu big_task_rotation=%d user_hint=%u reasons=0x%x",
		__entry->cpu, __entry->policy, __entry->ed_task_pid,
		__entry->aggr_grp_load, __entry->freq_aggr,
		__entry->tt_load, __entry->rq_ps, __entry->grp_rq_ps,
		__entry->nt_ps, __entry->grp_nt_ps, __entry->pl, __entry->load,
		__entry->big_task_rotation, __entry->user_hint, __entry->reasons)
);

TRACE_EVENT(core_ctl_eval_need,

	TP_PROTO(unsigned int cpu, unsigned int last_need,
		unsigned int new_need, unsigned int active_cpus,
		unsigned int adj_now, unsigned int adj_possible,
		unsigned int updated, s64 need_ts, unsigned int boost,
		unsigned int min_cpus, unsigned int max_cpus,
		unsigned int enable),
	TP_ARGS(cpu, last_need, new_need, active_cpus, adj_now, adj_possible, updated, need_ts, boost, min_cpus, max_cpus, enable),
	TP_STRUCT__entry(
		__field(u32, cpu)
		__field(u32, last_need)
		__field(u32, new_need)
		__field(u32, active_cpus)
		__field(u32, adj_now)
		__field(u32, adj_possible)
		__field(u32, updated)
		__field(s64, need_ts)
		__field(u32, boost)
		__field(u32, min_cpus)
		__field(u32, max_cpus)
		__field(u32, enable)
	),
	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->last_need	= last_need;
		__entry->new_need	= new_need;
		__entry->active_cpus	= active_cpus;
		__entry->adj_now	= adj_now;
		__entry->adj_possible	= adj_possible;
		__entry->updated	= updated;
		__entry->need_ts	= need_ts;
		__entry->boost		= boost;
		__entry->min_cpus	= min_cpus;
		__entry->max_cpus	= max_cpus;
		__entry->enable		= enable;
	),
	TP_printk("cpu=%u last_need=%u new_need=%u active_cpus=%u adj_now=%u adj_possible=%u updated=%u need_ts=%llu boost=%u min_cpus=%u max_cpus=%u enable=%u",
		  __entry->cpu,	__entry->last_need, __entry->new_need,
		  __entry->active_cpus, __entry->adj_now, __entry->adj_possible,
		  __entry->updated, __entry->need_ts, __entry->boost,
		  __entry->min_cpus, __entry->max_cpus, __entry->enable)
);

TRACE_EVENT(core_ctl_fast_eval,

	TP_PROTO(unsigned int cpu, unsigned int nr_high,
		unsigned int last_need, unsigned int new_need, s64 need_ts),
	TP_ARGS(cpu, nr_high, last_need, new_need, need_ts),
	TP_STRUCT__entry(
		__field(u32, cpu)
		__field(u32, nr_high)
		__field(u32, last_need)
		__field(u32, new_need)
		__field(s64, need_ts)
	),
	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->nr_high	= nr_high;
		__entry->last_need	= last_need;
		__entry->new_need	= new_need;
		__entry->need_ts	= need_ts;
	),
	TP_printk("cpu=%u nr_high=%u last_need=%u new_need=%u need_ts=%llu",
		  __entry->cpu,	__entry->nr_high,
		  __entry->last_need, __entry->new_need, __entry->need_ts)
);

TRACE_EVENT(core_ctl_apply_limits,

	TP_PROTO(unsigned int cpu, unsigned int reason,
		unsigned int need_cpus, unsigned int result),
	TP_ARGS(cpu, reason, need_cpus, result),
	TP_STRUCT__entry(
		__field(u32, cpu)
		__field(u32, reason)
		__field(u32, need_cpus)
		__field(u32, result)
	),
	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->reason		= reason;
		__entry->need_cpus	= need_cpus;
		__entry->result		= result;
	),
	TP_printk("cpu=%u reason=%u(0:disabled 1:assist_offline 2:group_prefer 3:normal) need_cpus=%u result=%u",
		  __entry->cpu, __entry->reason,
		  __entry->need_cpus, __entry->result)
);

TRACE_EVENT(core_ctl_set_boost,

	TP_PROTO(u32 refcount, s32 ret),
	TP_ARGS(refcount, ret),
	TP_STRUCT__entry(
		__field(u32, refcount)
		__field(s32, ret)
	),
	TP_fast_assign(
		__entry->refcount	= refcount;
		__entry->ret		= ret;
	),
	TP_printk("refcount=%u, ret=%d", __entry->refcount, __entry->ret)
);

TRACE_EVENT(core_ctl_update_nr_need,

	TP_PROTO(int cpu, int nr_need, int nr_misfit_need, int nrrun,
		 int max_nr, int max_nr_hist, int strict_nrrun,
		 int nr_assist_need, int nr_misfit_assist_need, int nr_assist,
		 int nr_busy, int nr_high),

	TP_ARGS(cpu, nr_need, nr_misfit_need, nrrun,
		max_nr, max_nr_hist, strict_nrrun,
		nr_assist_need, nr_misfit_assist_need, nr_assist,
		nr_busy, nr_high),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, nr_need)
		__field(int, nr_misfit_need)
		__field(int, nrrun)
		__field(int, max_nr)
		__field(int, max_nr_hist)
		__field(int, strict_nrrun)
		__field(int, nr_assist_need)
		__field(int, nr_misfit_assist_need)
		__field(int, nr_assist)
		__field(int, nr_busy)
		__field(int, nr_high)
	),

	TP_fast_assign(
		__entry->cpu			= cpu;
		__entry->nr_need		= nr_need;
		__entry->nr_misfit_need		= nr_misfit_need;
		__entry->nrrun			= nrrun;
		__entry->max_nr			= max_nr;
		__entry->max_nr_hist	= max_nr_hist;
		__entry->strict_nrrun		= strict_nrrun;
		__entry->nr_assist_need		= nr_assist_need;
		__entry->nr_misfit_assist_need	= nr_misfit_assist_need;
		__entry->nr_assist		= nr_assist;
		__entry->nr_busy		= nr_busy;
		__entry->nr_high		= nr_high;
	),

	TP_printk("cpu=%d nr_need=%d nr_misfit_need=%d nrrun=%d max_nr=%d max_nr_hist=%d strict_nrrun=%d nr_assist_need=%d nr_misfit_assist_need=%d nr_assist=%d nr_busy=%d nr_high=%d",
		__entry->cpu,
		__entry->nr_need, __entry->nr_misfit_need, __entry->nrrun,
		__entry->max_nr, __entry->max_nr_hist, __entry->strict_nrrun,
		__entry->nr_assist_need, __entry->nr_misfit_assist_need, __entry->nr_assist,
		__entry->nr_busy, __entry->nr_high)
);

TRACE_EVENT(core_ctl_notif_data,

	TP_PROTO(u32 nr_big, u32 ta_load, u32 *ta_util, u32 *cur_cap),

	TP_ARGS(nr_big, ta_load, ta_util, cur_cap),

	TP_STRUCT__entry(
		__field(u32, nr_big)
		__field(u32, ta_load)
		__array(u32, ta_util, MAX_CLUSTERS)
		__array(u32, cur_cap, MAX_CLUSTERS)
	),

	TP_fast_assign(
		__entry->nr_big		= nr_big;
		__entry->ta_load	= ta_load;
		memcpy(__entry->ta_util, ta_util, MAX_CLUSTERS * sizeof(u32));
		memcpy(__entry->cur_cap, cur_cap, MAX_CLUSTERS * sizeof(u32));
	),

	TP_printk("nr_big=%u ta_load=%u ta_util=(%u %u %u) cur_cap=(%u %u %u)",
		  __entry->nr_big, __entry->ta_load,
		  __entry->ta_util[0], __entry->ta_util[1],
		  __entry->ta_util[2], __entry->cur_cap[0],
		  __entry->cur_cap[1], __entry->cur_cap[2])
);

TRACE_EVENT(core_ctl_sbt,

	TP_PROTO(cpumask_t *sbt_cpus, bool prev_is_sbt, bool now_is_sbt,
		 int prev_is_sbt_windows, int prime_big_tasks),

	TP_ARGS(sbt_cpus, prev_is_sbt, now_is_sbt, prev_is_sbt_windows, prime_big_tasks),

	TP_STRUCT__entry(
		__field(unsigned int, sbt_cpus)
		__field(unsigned int, prev_is_sbt)
		__field(unsigned int, now_is_sbt)
		__field(int, prev_is_sbt_windows)
		__field(int, prime_big_tasks)
		),

	TP_fast_assign(
		__entry->sbt_cpus = cpumask_bits(sbt_cpus)[0];
		__entry->prev_is_sbt = prev_is_sbt;
		__entry->now_is_sbt = now_is_sbt;
		__entry->prev_is_sbt_windows = prev_is_sbt_windows;
		__entry->prime_big_tasks = prime_big_tasks;
		),

	TP_printk("sbt_cpus=0x%x prev_is_sbt=%d now_is_sbt=%d prev_is_sbt_windows=%d prime_big_tasks=%d",
		__entry->sbt_cpus, __entry->prev_is_sbt,  __entry->now_is_sbt,
		__entry->prev_is_sbt_windows, __entry->prime_big_tasks)
);

/*
 * Tracepoint for sched_get_nr_running_avg
 */
TRACE_EVENT(sched_get_nr_running_avg,

	TP_PROTO(int cpu, int nr, int nr_misfit, int nr_max, int nr_scaled, int nr_high),

	TP_ARGS(cpu, nr, nr_misfit, nr_max, nr_scaled, nr_high),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, nr)
		__field(int, nr_misfit)
		__field(int, nr_max)
		__field(int, nr_scaled)
		__field(int, nr_high)
	),

	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->nr		= nr;
		__entry->nr_misfit	= nr_misfit;
		__entry->nr_max		= nr_max;
		__entry->nr_scaled	= nr_scaled;
		__entry->nr_high	= nr_high;
	),

	TP_printk("cpu=%d nr=%d nr_misfit=%d nr_max=%d nr_scaled=%d nr_high=%d",
		__entry->cpu, __entry->nr, __entry->nr_misfit, __entry->nr_max,
		__entry->nr_scaled, __entry->nr_high)
);

TRACE_EVENT(sched_ravg_window_change,

	TP_PROTO(unsigned int sched_ravg_window, unsigned int new_sched_ravg_window
		, u64 change_time),

	TP_ARGS(sched_ravg_window, new_sched_ravg_window, change_time),

	TP_STRUCT__entry(
		__field(unsigned int, sched_ravg_window)
		__field(unsigned int, new_sched_ravg_window)
		__field(u64, change_time)
	),

	TP_fast_assign(
		__entry->sched_ravg_window	= sched_ravg_window;
		__entry->new_sched_ravg_window	= new_sched_ravg_window;
		__entry->change_time		= change_time;
	),

	TP_printk("from=%u to=%u at=%llu",
		__entry->sched_ravg_window, __entry->new_sched_ravg_window,
		__entry->change_time)
);

TRACE_EVENT(walt_active_load_balance,

	TP_PROTO(struct task_struct *p, int prev_cpu, int new_cpu, struct walt_task_struct *wts, bool pp_lb),

	TP_ARGS(p, prev_cpu, new_cpu, wts, pp_lb),

	TP_STRUCT__entry(
		__field(pid_t, pid)
		__field(bool, misfit)
		__field(int, prev_cpu)
		__field(int, new_cpu)
		__field(bool, pp_lb)
	),

	TP_fast_assign(
		__entry->pid		= p->pid;
		__entry->misfit		= wts->misfit;
		__entry->prev_cpu	= prev_cpu;
		__entry->new_cpu	= new_cpu;
		__entry->pp_lb		= pp_lb;
	),

	TP_printk("pid=%d misfit=%d prev_cpu=%d new_cpu=%d pp_lb=%d\n",
			__entry->pid, __entry->misfit, __entry->prev_cpu,
			__entry->new_cpu, __entry->pp_lb)
);

TRACE_EVENT(walt_find_busiest_queue,

	TP_PROTO(int dst_cpu, int busiest_cpu, unsigned long src_mask),

	TP_ARGS(dst_cpu, busiest_cpu, src_mask),

	TP_STRUCT__entry(
		__field(int, dst_cpu)
		__field(int, busiest_cpu)
		__field(unsigned long, src_mask)
	),

	TP_fast_assign(
		__entry->dst_cpu	= dst_cpu;
		__entry->busiest_cpu	= busiest_cpu;
		__entry->src_mask	= src_mask;
	),

	TP_printk("dst_cpu=%d busiest_cpu=%d src_mask=%lx\n",
			__entry->dst_cpu, __entry->busiest_cpu,
			__entry->src_mask)
);

TRACE_EVENT(walt_nohz_balance_kick,

	TP_PROTO(struct rq *rq),

	TP_ARGS(rq),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(unsigned int, nr_running)
		__field(unsigned int, nr_cfs_running)
	),

	TP_fast_assign(
		__entry->cpu		= rq->cpu;
		__entry->nr_running	= rq->nr_running;
		__entry->nr_cfs_running	= cfs_rq_nr_runnable(rq);
	),

	TP_printk("cpu=%d nr_running=%u nr_cfs_running=%u",
			__entry->cpu, __entry->nr_running,
			__entry->nr_cfs_running)
);

TRACE_EVENT(can_migrate_task,

	TP_PROTO(struct task_struct *p, bool can_migrate, int reason, int dst_cpu, bool to_lower, bool to_higher, bool force),

	TP_ARGS(p, can_migrate, reason, dst_cpu, to_lower, to_higher, force),

	TP_STRUCT__entry(
		__field(pid_t,	pid)
		__array(char,	comm, TASK_COMM_LEN)
		__field(int,	sched_delayed)
		__field(bool,	can_migrate)
		__field(int,	reason)
		__field(int,	dst_cpu)
		__field(bool,	to_lower)
		__field(bool,	to_higher)
		__field(bool,	force)
	),

	TP_fast_assign(
		__entry->pid			= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->sched_delayed	= p->se.sched_delayed;
		__entry->can_migrate	= can_migrate;
		__entry->reason			= reason;
		__entry->dst_cpu		= dst_cpu;
		__entry->to_lower		= to_lower;
		__entry->to_higher		= to_higher;
		__entry->force			= force;
	),

	TP_printk("pid=%d comm=%s sched_delayed=%d can_migrate=%d reason=%d dst_cpu=%d to_lower=%d to_higher=%d force=%d",
			__entry->pid, __entry->comm, __entry->sched_delayed, __entry->can_migrate, __entry->reason, __entry->dst_cpu,
			__entry->to_lower, __entry->to_higher, __entry->force)
);

TRACE_EVENT(walt_newidle_balance,

	TP_PROTO(int this_cpu, int busy_cpu, int pulled, bool enough_idle,
		struct task_struct *p),

	TP_ARGS(this_cpu, busy_cpu, pulled, enough_idle, p),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, busy_cpu)
		__field(int, pulled)
		__field(unsigned int, nr_running)
		__field(unsigned int, rt_nr_running)
		__field(int, nr_iowait)
		__field(u64, avg_idle)
		__field(bool, enough_idle)
		__field(int, overload)
		__field(int, pid)
	),

	TP_fast_assign(
		__entry->cpu		= this_cpu;
		__entry->busy_cpu	= busy_cpu;
		__entry->pulled		= pulled;
		__entry->nr_running	= cpu_rq(this_cpu)->nr_running;
		__entry->rt_nr_running	= cpu_rq(this_cpu)->rt.rt_nr_running;
		__entry->nr_iowait	= atomic_read(&(cpu_rq(this_cpu)->nr_iowait));
		__entry->avg_idle	= cpu_rq(this_cpu)->avg_idle;
		__entry->enough_idle	= enough_idle;
		__entry->overload	= cpu_rq(this_cpu)->rd->overloaded;
		__entry->pid		= p ? p->pid : -1;
	),

	TP_printk("cpu=%d busy_cpu=%d pulled=%d nr_running=%u rt_nr_running=%u nr_iowait=%d avg_idle=%llu enough_idle=%d overload=%d pid=%d",
			__entry->cpu, __entry->busy_cpu, __entry->pulled,
			__entry->nr_running, __entry->rt_nr_running,
			__entry->nr_iowait, __entry->avg_idle, __entry->enough_idle,
			__entry->overload, __entry->pid)
);

TRACE_EVENT(walt_lb_rotation,

	TP_PROTO(struct task_struct *src_task, int src_cpu,
			 struct task_struct *dst_task, int dst_cpu),

	TP_ARGS(src_task, src_cpu, dst_task, dst_cpu),

	TP_STRUCT__entry(
		__array(char,			src_comm, TASK_COMM_LEN)
		__field(pid_t,			src_pid)
		__field(int,			src_cpu)
		__array(char,			dst_comm, TASK_COMM_LEN)
		__field(pid_t,			dst_pid)
		__field(int,			dst_cpu)
	),

	TP_fast_assign(
		memcpy(__entry->src_comm, src_task->comm, TASK_COMM_LEN);
		__entry->src_pid		= src_task->pid;
		__entry->src_cpu		= src_cpu;
		memcpy(__entry->dst_comm, dst_task->comm, TASK_COMM_LEN);
		__entry->dst_pid		= dst_task->pid;
		__entry->dst_cpu		= dst_cpu;
	),

	TP_printk("src: %d (%s) on cpu %d, dst: %d (%s) on cpu %d",
		__entry->src_pid, __entry->src_comm, __entry->src_cpu,
		__entry->dst_pid, __entry->dst_comm, __entry->dst_cpu)
);

TRACE_EVENT(check_for_rt_migration,

	TP_PROTO(struct task_struct *p, int misfit, int cpu, int new_cpu),

	TP_ARGS(p, misfit, cpu, new_cpu),

	TP_STRUCT__entry(
		__field(pid_t,			pid)
		__array(char,			comm, TASK_COMM_LEN)
		__field(int,			misfit)
		__field(int,			cpu)
		__field(int,			new_cpu)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->misfit		= misfit;
		__entry->cpu		= cpu;
		__entry->new_cpu		= new_cpu;
	),

	TP_printk("pid=%d(%s) misfit=%d cpu=%d new_cpu=%d",
		__entry->pid, __entry->comm, __entry->misfit,
		__entry->cpu, __entry->new_cpu)
);

TRACE_EVENT(balance_rt,

	TP_PROTO(bool pulled, struct task_struct *p, int this_cpu, int src_cpu,
		s64 delta, int nr_rt),

	TP_ARGS(pulled, p, this_cpu, src_cpu, delta, nr_rt),

	TP_STRUCT__entry(
		__field(bool,			pulled)
		__field(pid_t,			pid)
		__array(char,			comm, TASK_COMM_LEN)
		__field(int,			this_cpu)
		__field(int,			src_cpu)
		__field(s64,			delta)
		__field(int,			nr_rt)
	),

	TP_fast_assign(
		__entry->pulled		= pulled;
		memcpy(__entry->comm, pulled ? p->comm : "null", TASK_COMM_LEN);
		__entry->pid		= pulled ? p->pid : -1;
		__entry->this_cpu		= this_cpu;
		__entry->src_cpu		= src_cpu;
		__entry->delta		= delta;
		__entry->nr_rt		= nr_rt;
	),

	TP_printk("pulled=%d pid=%d(%s) this_cpu=%d src_cpu=%d delta=%lld nr_rt=%d",
		__entry->pulled, __entry->pid, __entry->comm, __entry->this_cpu,
		__entry->src_cpu, __entry->delta, __entry->nr_rt)
);

TRACE_EVENT(walt_lb_cpu_util,

	TP_PROTO(int cpu, struct walt_rq *wrq),

	TP_ARGS(cpu, wrq),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(unsigned int, nr_running)
		__field(unsigned int, cfs_nr_running)
		__field(unsigned int, nr_big)
		__field(unsigned int, nr_rtg_high_prio_tasks)
		__field(unsigned int, cpu_util)
		__field(unsigned int, capacity_orig)
	),

	TP_fast_assign(
		__entry->cpu			= cpu;
		__entry->nr_running		= cpu_rq(cpu)->nr_running;
		__entry->cfs_nr_running		= cfs_rq_nr_runnable(cpu_rq(cpu));
		__entry->nr_big			= wrq->walt_stats.nr_big_tasks;
		__entry->nr_rtg_high_prio_tasks	= walt_nr_rtg_high_prio(cpu);
		__entry->cpu_util		= cpu_util(cpu);
		__entry->capacity_orig		= capacity_orig_of(cpu);
	),

	TP_printk("cpu=%d nr_running=%u cfs_nr_running=%u nr_big=%u nr_rtg_hp=%u cpu_util=%u capacity_orig=%u",
		__entry->cpu, __entry->nr_running, __entry->cfs_nr_running,
		__entry->nr_big, __entry->nr_rtg_high_prio_tasks,
		__entry->cpu_util, __entry->capacity_orig)
);

TRACE_EVENT(sched_cpu_util,

	TP_PROTO(int cpu, struct cpumask *lowest_mask),

	TP_ARGS(cpu, lowest_mask),

	TP_STRUCT__entry(
		__field(unsigned int,	cpu)
		__field(unsigned int,	nr_running)
		__field(long,		cpu_util)
		__field(long,		cpu_util_cum)
		__field(unsigned long,	capacity_curr)
		__field(unsigned long,	capacity)
		__field(unsigned long,	capacity_orig)
		__field(unsigned int,	idle_exit_latency)
		__field(u64,		irqload)
		__field(int,		online)
		__field(int,		inactive)
		__field(int,		halted)
		__field(int,		reserved)
		__field(int,		high_irq_load)
		__field(unsigned int,	nr_rtg_high_prio_tasks)
		__field(u64,	prs_gprs)
		__field(unsigned int,	lowest_mask)
		__field(unsigned long,	thermal_pressure)
		__field(s64,		wakeup_time)
		__field(s64,		sleep_time)
		__field(unsigned long,	rt_cpu_mask)
	),

	TP_fast_assign(
		struct walt_rq *wrq = &per_cpu(walt_rq, cpu);

		__entry->cpu		= cpu;
		__entry->nr_running	= cpu_rq(cpu)->nr_running;
		__entry->cpu_util	= cpu_util(cpu);
		__entry->cpu_util_cum	= cpu_util_cum(cpu);
		__entry->capacity_curr	= capacity_curr_of(cpu);
		__entry->capacity	= capacity_of(cpu);
		__entry->capacity_orig	= capacity_orig_of(cpu);
		__entry->idle_exit_latency	= walt_get_idle_exit_latency(cpu_rq(cpu)) * NSEC_PER_USEC;
		__entry->irqload		= sched_irqload(cpu);
		__entry->online			= cpu_online(cpu);
		__entry->inactive		= !cpu_active(cpu);
		__entry->halted			= (cpu_halted(cpu)<<1) + cpu_partial_halted(cpu);
		__entry->reserved		= is_reserved(cpu);
		__entry->high_irq_load		= sched_cpu_high_irqload(cpu);
		__entry->nr_rtg_high_prio_tasks	= walt_nr_rtg_high_prio(cpu);
		__entry->prs_gprs	= wrq->prev_runnable_sum + wrq->grp_time.prev_runnable_sum;
		__entry->lowest_mask	= lowest_mask ? cpumask_bits(lowest_mask)[0] : 0;
		__entry->thermal_pressure	= arch_scale_hw_pressure(cpu);
		__entry->wakeup_time		= walt_get_wakeup_time(cpu);
		__entry->sleep_time		= walt_get_sleep_time(cpu);
		__entry->rt_cpu_mask		= cpumask_bits(&rt_cpu_mask)[0];
	),

	TP_printk("cpu=%d nr_running=%d cpu_util=%ld cpu_util_cum=%ld capacity_curr=%lu capacity=%lu capacity_orig=%lu idle_exit_latency=%u wakeup_time=%lld sleep_time=%lld irqload=%llu online=%u, inactive=%u, halted=%u, reserved=%u, high_irq_load=%u nr_rtg_hp=%u prs_gprs=%llu lowest_mask=0x%x rt_mask=0x%lx thermal_pressure=%lu",
		__entry->cpu, __entry->nr_running, __entry->cpu_util,
		__entry->cpu_util_cum, __entry->capacity_curr,
		__entry->capacity, __entry->capacity_orig,
		__entry->idle_exit_latency, __entry->wakeup_time, __entry->sleep_time,
		__entry->irqload, __entry->online,
		__entry->inactive, __entry->halted, __entry->reserved, __entry->high_irq_load,
		__entry->nr_rtg_high_prio_tasks, __entry->prs_gprs,
		__entry->lowest_mask, __entry->rt_cpu_mask, __entry->thermal_pressure)
);

TRACE_EVENT(sched_compute_energy,

	TP_PROTO(struct task_struct *p, int eval_cpu,
		unsigned long eval_energy,
		unsigned long prev_energy,
		unsigned long best_energy,
		unsigned long best_energy_cpu,
		struct compute_energy_output *o),

	TP_ARGS(p, eval_cpu, eval_energy, prev_energy, best_energy,
		best_energy_cpu, o),

	TP_STRUCT__entry(
		__field(int,		pid)
		__array(char,		comm, TASK_COMM_LEN)
		__field(unsigned long,	util)
		__field(int,		prev_cpu)
		__field(unsigned long,	prev_energy)
		__field(int,		eval_cpu)
		__field(unsigned long,	eval_energy)
		__field(int,		best_energy_cpu)
		__field(unsigned long,	best_energy)
		__field(unsigned int,	cluster_first_cpu0)
		__field(unsigned int,	cluster_first_cpu1)
		__field(unsigned int,	cluster_first_cpu2)
		__field(unsigned long,	s0)
		__field(unsigned long,	s1)
		__field(unsigned long,	s2)
		__field(unsigned long,	m0)
		__field(unsigned long,	m1)
		__field(unsigned long,	m2)
		__field(unsigned long,	c0)
		__field(unsigned long,	c1)
		__field(unsigned long,	c2)
	),

	TP_fast_assign(
		__entry->pid			= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->util			= task_util(p);
		__entry->prev_cpu		= task_cpu(p);
		__entry->prev_energy		= prev_energy;
		__entry->eval_cpu		= eval_cpu;
		__entry->eval_energy		= eval_energy;
		__entry->best_energy_cpu	= best_energy_cpu;
		__entry->best_energy		= best_energy;
		__entry->cluster_first_cpu0	= o->cluster_first_cpu[0];
		__entry->cluster_first_cpu1	= o->cluster_first_cpu[1];
		__entry->cluster_first_cpu2	= o->cluster_first_cpu[2];
		__entry->s0	= o->sum_util[0];
		__entry->s1	= o->sum_util[1];
		__entry->s2	= o->sum_util[2];
		__entry->m0	= o->max_util[0];
		__entry->m1	= o->max_util[1];
		__entry->m2	= o->max_util[2];
		__entry->c0	= o->cost[0];
		__entry->c1	= o->cost[1];
		__entry->c2	= o->cost[2];
	),

	TP_printk("pid=%d comm=%s util=%lu prev_cpu=%d prev_energy=%lu eval_cpu=%d eval_energy=%lu best_energy_cpu=%d best_energy=%lu, fcpu s m c = %u %lu %lu %lu, %u %lu %lu %lu, %u %lu %lu %lu",
		__entry->pid, __entry->comm, __entry->util, __entry->prev_cpu,
		__entry->prev_energy, __entry->eval_cpu, __entry->eval_energy,
		__entry->best_energy_cpu, __entry->best_energy,
		__entry->cluster_first_cpu0, __entry->s0, __entry->m0, __entry->c0,
		__entry->cluster_first_cpu1, __entry->s1, __entry->m1, __entry->c1,
		__entry->cluster_first_cpu2, __entry->s2, __entry->m2, __entry->c2)
)

TRACE_EVENT(sched_select_task_rt,

	TP_PROTO(struct task_struct *p, int wake_flags, int fastpath,
		int new_cpu, struct cpumask *lowest_mask,
		struct cpumask *rtg_mask),

	TP_ARGS(p, wake_flags, fastpath, new_cpu, lowest_mask, rtg_mask),

	TP_STRUCT__entry(
		__field(int,		pid)
		__array(char,		comm, TASK_COMM_LEN)
		__field(bool,		is_rtg)
		__field(unsigned long,		rtg_cpu)
		__field(unsigned long,		rtg_util)
		__field(int,		wake_flags)
		__field(int,		fastpath)
		__field(int,		new_cpu)
		__field(unsigned long,	lowest_mask)
	),

	TP_fast_assign(
		__entry->pid			= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->is_rtg			= task_in_related_thread_group(p);
		__entry->rtg_cpu		= cpumask_bits(rtg_mask)[0];
		__entry->rtg_util		= xr_get_group_prefer_util(p);
		__entry->wake_flags		= wake_flags;
		__entry->fastpath		= fastpath;
		__entry->new_cpu		= new_cpu;
		__entry->lowest_mask	= lowest_mask ? cpumask_bits(lowest_mask)[0] : 0;
	),

	TP_printk("pid=%d comm=%s is_rtg=%d rtg_cpu=%lu rtg_util=%lu wake_flags=%d fastpath=%u best_cpu=%d lowest_mask=0x%lx",
		__entry->pid, __entry->comm, __entry->is_rtg, __entry->rtg_cpu, __entry->rtg_util,
		__entry->wake_flags, __entry->fastpath, __entry->new_cpu, __entry->lowest_mask)
);

TRACE_EVENT(sched_rt_find_lowest_rq,

	TP_PROTO(struct task_struct *p, int fastpath, int best_cpu, struct cpumask *lowest_mask),

	TP_ARGS(p, fastpath, best_cpu, lowest_mask),

	TP_STRUCT__entry(
		__field(int,		pid)
		__array(char,		comm, TASK_COMM_LEN)
		__field(bool,		is_rtg)
		__field(int,		fastpath)
		__field(int,		best_cpu)
		__field(unsigned long,	lowest_mask)
	),

	TP_fast_assign(
		__entry->pid			= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->is_rtg			= task_in_related_thread_group(p);
		__entry->fastpath		= fastpath;
		__entry->best_cpu		= best_cpu;
		__entry->lowest_mask	= lowest_mask ? cpumask_bits(lowest_mask)[0] : 0;
	),

	TP_printk("pid=%d comm=%s is_rtg=%d fastpath=%u best_cpu=%d lowest_mask=0x%lx",
		__entry->pid, __entry->comm, __entry->is_rtg, __entry->fastpath,
		__entry->best_cpu, __entry->lowest_mask)
);

TRACE_EVENT(sched_task_util,

	TP_PROTO(struct task_struct *p, unsigned long candidates,
		int best_energy_cpu, bool sync, int need_idle, int fastpath,
		u64 start_t, bool uclamp_boosted, int start_cpu,
		struct cpumask *rtg_mask),

	TP_ARGS(p, candidates, best_energy_cpu, sync, need_idle, fastpath,
		start_t, uclamp_boosted, start_cpu, rtg_mask),

	TP_STRUCT__entry(
		__field(int,		pid)
		__array(char,		comm, TASK_COMM_LEN)
		__field(unsigned long,	util)
		__field(unsigned long,	candidates)
		__field(int,		prev_cpu)
		__field(int,		best_energy_cpu)
		__field(bool,		sync)
		__field(int,		need_idle)
		__field(int,		fastpath)
		__field(int,		placement_boost)
		__field(u64,		latency)
		__field(bool,		uclamp_boosted)
		__field(bool,		is_rtg)
		__field(bool,		rtg_skip_min)
		__field(unsigned long,	rtg_cpu)
		__field(int,		start_cpu)
		__field(u32,		unfilter)
		__field(unsigned long,	cpus_allowed)
		__field(int,		task_boost)
		__field(bool,		iowaited)
		__field(int,		load_boost)
		__field(bool,		sync_state)
	),

	TP_fast_assign(
		__entry->pid			= p->pid;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->util			= task_util(p);
		__entry->prev_cpu		= task_cpu(p);
		__entry->candidates		= candidates;
		__entry->best_energy_cpu	= best_energy_cpu;
		__entry->sync			= sync;
		__entry->need_idle		= need_idle;
		__entry->fastpath		= fastpath;
		__entry->placement_boost	= task_boost_policy(p);
		__entry->latency		= (sched_clock() - start_t);
		__entry->uclamp_boosted		= uclamp_boosted;
		__entry->is_rtg			= task_in_related_thread_group(p);
		__entry->rtg_skip_min		= walt_get_rtg_status(p);
		__entry->rtg_cpu		= cpumask_bits(rtg_mask)[0];
		__entry->start_cpu		= start_cpu;
		__entry->cpus_allowed		= cpumask_bits(p->cpus_ptr)[0];
		__entry->task_boost		= per_task_boost(p);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		__entry->unfilter		=
			((struct walt_task_struct *) p->android_vendor_data1)->unfilter;
		__entry->iowaited		=
			((struct walt_task_struct *) p->android_vendor_data1)->iowaited;
		__entry->load_boost		=
			((struct walt_task_struct *) p->android_vendor_data1)->load_boost;
#else
		__entry->unfilter		=
			((struct walt_task_struct *)android_task_vendor_data(p))->unfilter;
		__entry->iowaited		=
			((struct walt_task_struct *)android_task_vendor_data(p))->iowaited;
		__entry->load_boost		=
			((struct walt_task_struct *)android_task_vendor_data(p))->load_boost;
#endif
		__entry->sync_state		= !is_state1();
	),

	TP_printk("pid=%d comm=%s util=%lu prev_cpu=%d candidates=%lx best_energy_cpu=%d sync=%d need_idle=%d fastpath=%d placement_boost=%d latency=%llu uclamp_boosted=%d is_rtg=%d rtg_skip_min=%d rtg_cpu=%lx start_cpu=%d unfilter=%u affinity=%lx task_boost=%d iowaited=%d load_boost=%d sync_state=%d",
		__entry->pid, __entry->comm, __entry->util, __entry->prev_cpu,
		__entry->candidates, __entry->best_energy_cpu, __entry->sync,
		__entry->need_idle, __entry->fastpath, __entry->placement_boost,
		__entry->latency, __entry->uclamp_boosted,
		__entry->is_rtg, __entry->rtg_skip_min, __entry->rtg_cpu,
		__entry->start_cpu, __entry->unfilter, __entry->cpus_allowed,
		__entry->task_boost, __entry->iowaited, __entry->load_boost,
		__entry->sync_state)
);

/*
 * Tracepoint for find_best_target
 */
TRACE_EVENT(sched_find_best_target,

	TP_PROTO(struct task_struct *tsk,
		 unsigned long min_util, int start_cpu,
		 unsigned long candidates,
		 int most_spare_cap,
		 int order_index, int end_index, int stop_index,
		 int skip, bool running,
		 int most_spare_rq_cpu, unsigned int cpu_rq_runnable_cnt),

	TP_ARGS(tsk, min_util, start_cpu, candidates,
		most_spare_cap,
		order_index, end_index, stop_index, skip, running,
		most_spare_rq_cpu, cpu_rq_runnable_cnt),

	TP_STRUCT__entry(
		__array(char,		comm, TASK_COMM_LEN)
		__field(pid_t,		pid)
		__field(unsigned long,	min_util)
		__field(int,		start_cpu)
		__field(unsigned long,	candidates)
		__field(int,		most_spare_cap)
		__field(int,		order_index)
		__field(int,		end_index)
		__field(int,		stop_index)
		__field(int,		skip)
		__field(bool,		running)
		__field(int,		most_spare_rq_cpu)
		__field(unsigned int,	cpu_rq_runnable_cnt)
		),

	TP_fast_assign(
		memcpy(__entry->comm, tsk->comm, TASK_COMM_LEN);
		__entry->pid		= tsk->pid;
		__entry->min_util	= min_util;
		__entry->start_cpu	= start_cpu;
		__entry->candidates	= candidates;
		__entry->most_spare_cap = most_spare_cap;
		__entry->order_index	= order_index;
		__entry->end_index	= end_index;
		__entry->stop_index	= stop_index;
		__entry->skip		= skip;
		__entry->running	= running;
		__entry->most_spare_rq_cpu	= most_spare_rq_cpu;
		__entry->cpu_rq_runnable_cnt	= cpu_rq_runnable_cnt;
		),

	TP_printk("pid=%d comm=%s start_cpu=%d candidates=%#lx most_spare_cap=%d order_index=%d end_index=%d stop_index=%d skip=%d running=%d min_util=%lu spare_rq_cpu=%d min_runnable=%u",
		  __entry->pid, __entry->comm,
		  __entry->start_cpu,
		  __entry->candidates,
		  __entry->most_spare_cap,
		  __entry->order_index,
		  __entry->end_index,
		  __entry->stop_index,
		  __entry->skip,
		  __entry->running,
		  __entry->min_util,
		  __entry->most_spare_rq_cpu,
		  __entry->cpu_rq_runnable_cnt)
);

TRACE_EVENT(sched_enq_deq_task,

	TP_PROTO(struct task_struct *p, bool enqueue, unsigned int cpus_allowed),

	TP_ARGS(p, enqueue, cpus_allowed),

	TP_STRUCT__entry(
		__array(char,		comm, TASK_COMM_LEN)
		__field(pid_t,		pid)
		__field(int,		prio)
		__field(int,		cpu)
		__field(bool,		enqueue)
		__field(unsigned int,	nr_running)
		__field(unsigned int,	rt_nr_running)
		__field(unsigned int,	cpus_allowed)
		__field(unsigned int,	demand)
		__field(unsigned int,	pred_demand_scaled)
		__field(bool,		misfit)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->prio		= p->prio;
		__entry->cpu		= task_cpu(p);
		__entry->enqueue	= enqueue;
		__entry->nr_running	= task_rq(p)->nr_running;
		__entry->rt_nr_running	= task_rq(p)->rt.rt_nr_running;
		__entry->cpus_allowed	= cpus_allowed;
		__entry->demand		= task_load(p);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		__entry->pred_demand_scaled	=
			((struct walt_task_struct *) p->android_vendor_data1)->pred_demand_scaled;
		__entry->misfit		=
			((struct walt_task_struct *) p->android_vendor_data1)->misfit;
#else
		__entry->pred_demand_scaled	=
			((struct walt_task_struct *)android_task_vendor_data(p))->pred_demand_scaled;
		__entry->misfit		=
			((struct walt_task_struct *)android_task_vendor_data(p))->misfit;
#endif
	),

	TP_printk("cpu=%d %s comm=%s pid=%d prio=%d nr_running=%u rt_nr_running=%u affine=%x demand=%u pred_demand_scaled=%u misfit=%d",
			__entry->cpu,
			__entry->enqueue ? "enqueue" : "dequeue",
			__entry->comm, __entry->pid,
			__entry->prio, __entry->nr_running,
			__entry->rt_nr_running,
			__entry->cpus_allowed, __entry->demand,
			__entry->pred_demand_scaled, __entry->misfit)
);

TRACE_EVENT(walt_window_rollover,

	TP_PROTO(u64 window_start),

	TP_ARGS(window_start),

	TP_STRUCT__entry(
		__field(u64, window_start)
	),

	TP_fast_assign(
		__entry->window_start = window_start;
	),

	TP_printk("window_start=%llu", __entry->window_start)
);

TRACE_EVENT(rollover_cpu_cap,

	TP_PROTO(int cpu, u64 freq, u64 ratio, u64 cycles, u64 cst),

	TP_ARGS(cpu, freq, ratio, cycles, cst),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(u64, freq)
		__field(u64, ratio)
		__field(u64, cycles)
		__field(u64, cst)
	),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->freq = freq;
		__entry->ratio = ratio;
		__entry->cycles = cycles;
		__entry->cst = cst;
	),

	TP_printk("cpu=%d freq=%llu ratio=%llu cycles=%llu cst=%llu", __entry->cpu,
		__entry->freq, __entry->ratio, __entry->cycles, __entry->cst)
);

#define SPAN_SIZE	(NR_CPUS/4)

TRACE_EVENT(sched_overutilized,

	TP_PROTO(int overutilized, char *span),

	TP_ARGS(overutilized, span),

	TP_STRUCT__entry(
	__field(int,	overutilized)
	__array(char,	span,	SPAN_SIZE)
	),

	TP_fast_assign(
	__entry->overutilized	= overutilized;
	strscpy(__entry->span, span, SPAN_SIZE);
	),

	TP_printk("overutilized=%d span=0x%s",
	 __entry->overutilized, __entry->span)
);

TRACE_EVENT(sched_cgroup_attach,

	TP_PROTO(struct task_struct *p, unsigned int grp_id, int ret),

	TP_ARGS(p, grp_id, ret),

	TP_STRUCT__entry(
		__array(char,		comm, TASK_COMM_LEN)
		__field(pid_t,		pid)
		__field(unsigned int,	grp_id)
		__field(int,		ret)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid	= p->pid;
		__entry->grp_id = grp_id;
		__entry->ret = ret;
	),

	TP_printk("comm=%s pid=%d grp_id=%u ret=%d",
			__entry->comm, __entry->pid,
			__entry->grp_id, __entry->ret)

);

TRACE_EVENT(halt_cpus_start,
	    TP_PROTO(struct cpumask *cpus, unsigned char halt),

	    TP_ARGS(cpus, halt),

	    TP_STRUCT__entry(
		    __field(unsigned int,   cpus)
		    __field(unsigned int,   halted_cpus)
		    __field(unsigned int,   partial_halted_cpus)
		    __field(unsigned char,  halt)
		    ),

	    TP_fast_assign(
		    __entry->cpus        = cpumask_bits(cpus)[0];
		    __entry->halted_cpus = cpumask_bits(cpu_halt_mask)[0];
		    __entry->partial_halted_cpus = cpumask_bits(cpu_partial_halt_mask)[0];
		    __entry->halt        = halt;
		    ),

	    TP_printk("req_cpus=0x%x halt_cpus=0x%x partial_halt_cpus=0x%x halt=%d",
		      __entry->cpus, __entry->halted_cpus,
		      __entry->partial_halted_cpus, __entry->halt)

);

TRACE_EVENT(halt_cpus,
	    TP_PROTO(struct cpumask *cpus, u64 start_time, unsigned char halt, int err),

	    TP_ARGS(cpus, start_time, halt, err),

	    TP_STRUCT__entry(
		    __field(unsigned int,   cpus)
		    __field(unsigned int,   halted_cpus)
		    __field(unsigned int,   partial_halted_cpus)
		    __field(unsigned int,   time)
		    __field(unsigned char,  halt)
		    __field(unsigned char,  success)
		    ),

	    TP_fast_assign(
		    __entry->cpus        = cpumask_bits(cpus)[0];
		    __entry->halted_cpus = cpumask_bits(cpu_halt_mask)[0];
		    __entry->partial_halted_cpus = cpumask_bits(cpu_partial_halt_mask)[0];
		    __entry->time        = div64_u64(sched_clock() - start_time, 1000);
		    __entry->halt        = halt;
		    __entry->success     = ((err >= 0)?1:0);
		    ),

	    TP_printk("req_cpus=0x%x halt_cpus=0x%x partial_halt_cpus=0x%x time=%u us halt=%d success=%d",
		      __entry->cpus, __entry->halted_cpus, __entry->partial_halted_cpus,
		      __entry->time, __entry->halt, __entry->success)
);

TRACE_EVENT(sched_task_handler,
	TP_PROTO(struct task_struct *p, int param, int val, unsigned long c0,
		unsigned long c1, unsigned long c2, unsigned long c3,
		unsigned long c4, unsigned long c5),

	TP_ARGS(p, param, val, c0, c1, c2, c3, c4, c5),

	TP_STRUCT__entry(
		__array(char,		comm,	TASK_COMM_LEN)
		__field(pid_t,		pid)
		__field(int,		param)
		__field(int,		val)
		__field(unsigned long,	c0)
		__field(unsigned long,	c1)
		__field(unsigned long,	c2)
		__field(unsigned long,	c3)
		__field(unsigned long,	c4)
		__field(unsigned long,	c5)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid	= p->pid;
		__entry->param	= param;
		__entry->val	= val;
		__entry->c0	= c0;
		__entry->c1	= c1;
		__entry->c2	= c2;
		__entry->c3	= c3;
		__entry->c4	= c4;
		__entry->c5	= c5;
	),

	TP_printk("comm=%s pid=%d param=%d val=%d callers=%lx <- %lx <- %lx <- %lx <- %lx <- %lx",
		__entry->comm, __entry->pid, __entry->param, __entry->val, __entry->c0,
		__entry->c1, __entry->c2, __entry->c3, __entry->c4, __entry->c5)
);

TRACE_EVENT(update_cpu_capacity,

	TP_PROTO(int cpu, unsigned long fmax_capacity,
		unsigned long rq_cpu_capacity_orig),

	TP_ARGS(cpu, fmax_capacity, rq_cpu_capacity_orig),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(unsigned long, fmax_capacity)
		__field(unsigned long, rq_cpu_capacity_orig)
		__field(unsigned long, arch_capacity)
		__field(unsigned long, thermal_cap)
		__field(unsigned long, max_possible_freq)
		__field(unsigned long, max_freq)
	),

	TP_fast_assign(
		struct walt_sched_cluster *cluster = cpu_cluster(cpu);

		__entry->cpu = cpu;
		__entry->fmax_capacity = fmax_capacity;
		__entry->rq_cpu_capacity_orig = rq_cpu_capacity_orig;
		__entry->arch_capacity = arch_scale_cpu_capacity(cpu);
		__entry->thermal_cap = arch_scale_cpu_capacity(cpu) -
					arch_scale_hw_pressure(cpu);
		__entry->max_freq = cluster->max_freq;
		__entry->max_possible_freq = cluster->max_possible_freq;
	),

	TP_printk("cpu=%d arch_capacity=%lu thermal_cap=%lu fmax_capacity=%lu max_freq=%lu max_possible_freq=%lu rq_cpu_capacity_orig=%lu",
			__entry->cpu, __entry->arch_capacity,
			__entry->thermal_cap, __entry->fmax_capacity,
			__entry->max_freq, __entry->max_possible_freq,
			__entry->rq_cpu_capacity_orig)
);

TRACE_EVENT(sched_qos_freq_request,

	TP_PROTO(int cpu, s32 max_freq, enum qos_clients client, int ret,
		enum qos_request_type type),

	TP_ARGS(cpu, max_freq, client, ret, type),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(s32, max_freq)
		__field(int, client)
		__field(int, ret)
		__field(int, type)
	),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->max_freq = max_freq;
		__entry->client = client;
		__entry->ret = ret;
		__entry->type = type;
	),

	TP_printk("cpu=%d max_freq=%d client=%d ret=%d type=%d",
			__entry->cpu, __entry->max_freq,
			__entry->client, __entry->ret,
			__entry->type)
);

TRACE_EVENT(sched_fmax_uncap,

	TP_PROTO(int nr_big, u64 window_start, u32 wakeup_ctr_sum, bool fmax_uncap_load_detected,
		u64 fmax_uncap_timestamp),

	TP_ARGS(nr_big, window_start, wakeup_ctr_sum, fmax_uncap_load_detected,
		fmax_uncap_timestamp),

	TP_STRUCT__entry(
		__field(int, nr_big)
		__field(u64, ws)
		__field(u32, wakeup_ctr_sum)
		__field(bool, load_detected)
		__field(u64, uncap_ts)
		__field(unsigned int, fmax_cap_0)
		__field(unsigned int, fmax_cap_1)
		__field(unsigned int, fmax_cap_2)
		__field(unsigned int, fmax_cap_3)
	),

	TP_fast_assign(
		__entry->nr_big = nr_big;
		__entry->ws = window_start;
		__entry->wakeup_ctr_sum	= wakeup_ctr_sum;
		__entry->load_detected = fmax_uncap_load_detected;
		__entry->uncap_ts = fmax_uncap_timestamp;
		__entry->fmax_cap_0 = sysctl_fmax_cap[0];
		__entry->fmax_cap_1 = sysctl_fmax_cap[1];
		__entry->fmax_cap_2 = sysctl_fmax_cap[2];
		__entry->fmax_cap_3 = sysctl_fmax_cap[3];
	),

	TP_printk("nr_big=%d ws=%llu wakeup_ctr_sum=%u load_detected=%d uncap_ts=%llu fmax_cap_0=%u fmax_cap_1=%u fmax_cap_2=%u fmax_cap_3=%u",
			__entry->nr_big, __entry->ws,
			__entry->wakeup_ctr_sum, __entry->load_detected,
			__entry->uncap_ts,
			__entry->fmax_cap_0,
			__entry->fmax_cap_1,
			__entry->fmax_cap_2,
			__entry->fmax_cap_3)
);

TRACE_EVENT(sched_update_updown_migrate_values,

	TP_PROTO(bool up, int cluster),

	TP_ARGS(up, cluster),


	TP_STRUCT__entry(
		__field(bool, up)
		__field(int, cluster)
		__field(unsigned int, cluster_up)
		__field(unsigned int, cluster_down)
	),

	TP_fast_assign(
		__entry->up		= up;
		__entry->cluster	= cluster;
		__entry->cluster_up	= sched_capacity_margin_up[cluster_first_cpu(
						sched_cluster[cluster])];
		__entry->cluster_down	= sched_capacity_margin_down[cluster_first_cpu(
						sched_cluster[cluster])];
	),

	TP_printk("up=%d cluster=%d cluster_up=%u cluster_down=%u",
			__entry->up, __entry->cluster,
			__entry->cluster_up, __entry->cluster_down)
);

TRACE_EVENT(sched_update_cpu_migrate_values,

	TP_PROTO(int cluster),

	TP_ARGS(cluster),


	TP_STRUCT__entry(
		__field(int, cluster)
		__field(unsigned int, cluster_val)
	),

	TP_fast_assign(
		__entry->cluster	= cluster;
		__entry->cluster_val	= sched_cpu_capacity_margin[cluster_first_cpu(
						sched_cluster[cluster])];
	),

	TP_printk("cluster=%d cluster_val=%u",
			__entry->cluster,
			__entry->cluster_val)
);

TRACE_EVENT(sched_update_updown_early_migrate_values,

	TP_PROTO(bool up, int cluster),

	TP_ARGS(up, cluster),


	TP_STRUCT__entry(
		__field(bool, up)
		__field(int, cluster)
		__field(unsigned int, cluster_up)
		__field(unsigned int, cluster_down)
	),

	TP_fast_assign(
		__entry->up		= up;
		__entry->cluster	= cluster;
		__entry->cluster_up	= sched_capacity_margin_early_up[cluster_first_cpu(
						sched_cluster[cluster])];
		__entry->cluster_down	= sched_capacity_margin_early_down[cluster_first_cpu(
						sched_cluster[cluster])];
	),

	TP_printk("up=%d cluster=%d cluster_up=%u cluster_down=%u",
			__entry->up, __entry->cluster,
			__entry->cluster_up, __entry->cluster_down)
);

TRACE_EVENT(task_next_arrival,

	TP_PROTO(int cpu, int pid, u64 interval, u64 next_arrival),

	TP_ARGS(cpu, pid, interval, next_arrival),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, pid)
		__field(u64, interval)
		__field(u64, next_arrival)
	),

	TP_fast_assign(
		__entry->cpu	= cpu;
		__entry->pid	= pid;
		__entry->interval	= interval;
		__entry->next_arrival	= next_arrival;
	),

	TP_printk("cpu=%d pid=%d interval=%llu next_arrival=%llu",
		__entry->cpu, __entry->pid,
		__entry->interval, __entry->next_arrival)
);

TRACE_EVENT(xr_get_cpu_cycle,

	TP_PROTO(int cpu, int evt, u64 val_orig, u64 val, u64 prev, u64 saved, u64 ret),

	TP_ARGS(cpu, evt, val_orig, val, prev, saved, ret),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, evt)
		__field(u64, val_orig)
		__field(u64, val)
		__field(u64, prev)
		__field(u64, saved)
		__field(u64, ret)
	),

	TP_fast_assign(
		__entry->cpu		= cpu;
		__entry->evt		= evt;
		__entry->val_orig	= val_orig;
		__entry->val		= val;
		__entry->prev		= prev;
		__entry->saved		= saved;
		__entry->ret		= ret;
	),

	TP_printk("cpu=%d evt=%d val_orig=%llu val=%llu prev=%llu saved=%llu ret=%llu",
		  __entry->cpu, __entry->evt, __entry->val_orig, __entry->val,
		  __entry->prev, __entry->saved, __entry->ret)
);

TRACE_EVENT(xr_top_task,

	TP_PROTO(int cpu, struct task_struct *p, int old_index, int new_index, u32 old_curr, u32 curr, u32 prev, u32 hist),

	TP_ARGS(cpu, p, old_index, new_index, old_curr, curr, prev, hist),

	TP_STRUCT__entry(
		__field(int, cpu)
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(int, old_index)
		__field(int, new_index)
		__field(u32, old_curr)
		__field(u32, curr)
		__field(u32, prev)
		__field(u32, hist)
	),

	TP_fast_assign(
		__entry->cpu		= cpu;
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid		= p->pid;
		__entry->old_index	= old_index;
		__entry->new_index	= new_index;
		__entry->old_curr	= old_curr;
		__entry->curr		= curr;
		__entry->prev		= prev;
		__entry->hist		= hist;
	),

	TP_printk("cpu=%d, pid=%d, comm=%s old_index=%d, index=%d, old_curr=%u, curr=%u, prev=%u, history=%u",
		  __entry->cpu,
		  __entry->pid,
		  __entry->comm,
		  __entry->old_index,
		  __entry->new_index,
		  __entry->old_curr,
		  __entry->curr,
		  __entry->prev,
		  __entry->hist)
);

/*
 * for top/ed task debug
 * will be cover in governor
 */
TRACE_EVENT(xr_ed_top_task_boost,

	TP_PROTO(struct task_struct *p, int cpu, int type),

	TP_ARGS(p, cpu, type),

	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(int, cpu)
		__field(int, type)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
		__entry->cpu = cpu;
		__entry->type = type;
	),

	TP_printk("pid=%d, comm=%s, cpu=%d, type=%d", __entry->pid, __entry->comm, __entry->cpu, __entry->type)
);

TRACE_EVENT(xr_ed_wait_task,

	TP_PROTO(struct task_struct *p, int type, u64 runnable_sum, u64 thres,
		 u64 last_wake_ts, u64 last_enqueued_ts),

	TP_ARGS(p, type, runnable_sum, thres, last_wake_ts, last_enqueued_ts),

	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(int, type)
		__field(u64, runnable_sum)
		__field(u32, thres)
		__field(u64, last_wake_ts)
		__field(u64, last_enqueued_ts)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
		__entry->type = type;
		__entry->runnable_sum = runnable_sum;
		__entry->thres = thres;
		__entry->last_wake_ts = last_wake_ts;
		__entry->last_enqueued_ts = last_enqueued_ts;
	),

	TP_printk("pid=%d, comm=%s, type=%d, runnable_sum=%llu, thres=%u, wakets=%llu, eqts=%llu",
		 __entry->pid,
		 __entry->comm,
		 __entry->type,
		 __entry->runnable_sum,
		 __entry->thres,
		 __entry->last_wake_ts,
		 __entry->last_enqueued_ts)
);

TRACE_EVENT(xr_ed_run_task,

	TP_PROTO(struct task_struct *p, int type, u64 wallclock, u64 delta, u64 thres,
		 u64 last_wake_ts, u64 last_enqueued_ts),

	TP_ARGS(p, type, wallclock, delta, thres, last_wake_ts, last_enqueued_ts),

	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
		__field(int, type)
		__field(u64, wallclock)
		__field(u64, delta)
		__field(u32, thres)
		__field(u64, last_wake_ts)
		__field(u64, last_enqueued_ts)
	),

	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
		__entry->type = type;
		__entry->wallclock = wallclock;
		__entry->delta = delta;
		__entry->thres = thres;
		__entry->last_wake_ts = last_wake_ts;
		__entry->last_enqueued_ts = last_enqueued_ts;
	),

	TP_printk("pid=%d, comm=%s, type=%d, wallclock=%llu, delta= %llu, thres = %u, wakets=%llu, eqts=%llu",
		 __entry->pid,
		 __entry->comm,
		 __entry->type,
		 __entry->wallclock,
		 __entry->delta,
		 __entry->thres,
		 __entry->last_wake_ts,
		 __entry->last_enqueued_ts)
);

TRACE_EVENT(xr_trim_cpuinfo,

	TP_PROTO(unsigned int uid, size_t count, long long index, u64 delta),

	TP_ARGS(uid, count, index, delta),

	TP_STRUCT__entry(
		__field(unsigned int, uid)
		__field(size_t, count)
		__field(long long, index)
		__field(u64, delta)
	),

	TP_fast_assign(
		__entry->uid = uid;
		__entry->count = count;
		__entry->index = index;
		__entry->delta = delta;
	),

	TP_printk("uid=%u count=%zu index=%lld delta=%llu",
		    __entry->uid, __entry->count, __entry->index, __entry->delta)
);

TRACE_EVENT(hrtimer_expire_entry_pf,

	TP_PROTO(u64 hrtimer_ptr, char *fn_str, s64 now),

	TP_ARGS(hrtimer_ptr, fn_str, now),

	TP_STRUCT__entry(
		__field(u64,	hrtimer_ptr)
		__array(char,	fn_str,	BUF_LEN)
		__field(s64,	now)
	),

	TP_fast_assign(
		__entry->hrtimer_ptr	= hrtimer_ptr;
		memcpy(__entry->fn_str, fn_str, BUF_LEN);
		__entry->now		= now;
	),

	TP_printk("hrtimer=%llx function=%s now=%lld",
		  __entry->hrtimer_ptr, __entry->fn_str, __entry->now)
);

TRACE_EVENT(hrtimer_expire_exit_pf,

	TP_PROTO(u64 hrtimer_ptr, char *fn_str),

	TP_ARGS(hrtimer_ptr, fn_str),

	TP_STRUCT__entry(
		__field(u64,	hrtimer_ptr)
		__array(char,	fn_str,	BUF_LEN)
	),

	TP_fast_assign(
		__entry->hrtimer_ptr	= hrtimer_ptr;
		memcpy(__entry->fn_str, fn_str, BUF_LEN);
	),

	TP_printk("hrtimer=%llx function=%s",
		  __entry->hrtimer_ptr, __entry->fn_str)
);

#endif /* _TRACE_WALT_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/cpu_sched/walt
#define TRACE_INCLUDE_FILE trace

#include <trace/define_trace.h>
