/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Trace events for the cpuidle_domain PM domain governor driver.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM cpuidle_domain

#if !defined(_CPUIDLE_DOMAIN_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _CPUIDLE_DOMAIN_TRACE_H

#include <linux/tracepoint.h>

/**
 * domain_select - fired each time domain_cluster_power_down_ok() makes a decision
 * @cpu:                    the CPU calling into power_down_ok()
 * @state_idx:              the domain idle state index evaluated
 * @domain_duration_us:     effective domain sleep duration after min(timer, prediction)
 * @domain_predicted_us:    prediction-adjusted sleep budget (before min with timer)
 */
TRACE_EVENT(domain_select,
	TP_PROTO(int cpu, int state_idx, s64 domain_duration_us,
		 unsigned int domain_predicted_us),
	TP_ARGS(cpu, state_idx, domain_duration_us, domain_predicted_us),
	TP_STRUCT__entry(
		__field(int,          cpu)
		__field(int,          state_idx)
		__field(s64,          domain_duration_us)
		__field(unsigned int, domain_predicted_us)
	),
	TP_fast_assign(
		__entry->cpu                  = cpu;
		__entry->state_idx            = state_idx;
		__entry->domain_duration_us   = domain_duration_us;
		__entry->domain_predicted_us  = domain_predicted_us;
	),
	TP_printk("cpu=%d state_idx=%d domain_duration_us=%lld domain_predicted_us=%u",
		  __entry->cpu, __entry->state_idx,
		  __entry->domain_duration_us, __entry->domain_predicted_us)
);

TRACE_EVENT(domain_pd_ok,
	TP_PROTO(cpumask_t *cpus),
	TP_ARGS(cpus),
	TP_STRUCT__entry(
		__field(unsigned int,          cpus)
	),
	TP_fast_assign(
		__entry->cpus                 = cpumask_bits(cpus)[0];
	),
	TP_printk("cpus=0x%x",
		  __entry->cpus)
);

/**
 * domain_history - fired inside domain_predict() to expose the ring-buffer state
 * @domain_id:  cluster / power domain identifier
 * @duration:   current predicted wakeup duration in µs
 * @h0..h7:     the eight history slots (ring buffer contents)
 */
TRACE_EVENT(domain_history,
	TP_PROTO(int domain_id, s64 duration,
		 unsigned int h0, unsigned int h1, unsigned int h2, unsigned int h3,
		 unsigned int h4, unsigned int h5, unsigned int h6, unsigned int h7),
	TP_ARGS(domain_id, duration, h0, h1, h2, h3, h4, h5, h6, h7),
	TP_STRUCT__entry(
		__field(int,          domain_id)
		__field(s64,          duration)
		__field(unsigned int, h0)
		__field(unsigned int, h1)
		__field(unsigned int, h2)
		__field(unsigned int, h3)
		__field(unsigned int, h4)
		__field(unsigned int, h5)
		__field(unsigned int, h6)
		__field(unsigned int, h7)
	),
	TP_fast_assign(
		__entry->domain_id = domain_id;
		__entry->duration  = duration;
		__entry->h0 = h0; __entry->h1 = h1;
		__entry->h2 = h2; __entry->h3 = h3;
		__entry->h4 = h4; __entry->h5 = h5;
		__entry->h6 = h6; __entry->h7 = h7;
	),
	TP_printk("domain=%d duration=%lld hist=[%u %u %u %u %u %u %u %u]",
		  __entry->domain_id, __entry->duration,
		  __entry->h0, __entry->h1, __entry->h2, __entry->h3,
		  __entry->h4, __entry->h5, __entry->h6, __entry->h7)
);

#endif /* _CPUIDLE_DOMAIN_TRACE_H */


#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/cpuidle
#define TRACE_INCLUDE_FILE domain_trace

#include <trace/define_trace.h>
