/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM cpuidle

#if !defined(_TRACE_CPUIDLE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_CPUIDLE_H

#include <linux/tracepoint.h>


TRACE_EVENT(xr_menu_update,
	TP_PROTO(unsigned int last_residency, int last_state,
		 s64 hist_etime, int hist_inv_data, int hist_inv_repeat, int hist_inv_predict,
		 unsigned int hrtime_addtime),

	TP_ARGS(last_residency, last_state, hist_etime,
		hist_inv_data, hist_inv_repeat, hist_inv_predict, hrtime_addtime),

	TP_STRUCT__entry(
		__field(unsigned int, last_residency)
		__field(int, last_state)
		__field(s64, hist_etime)
		__field(int, hist_inv_data)
		__field(int, hist_inv_repeat)
		__field(int, hist_inv_predict)
		__field(unsigned int, hrtime_addtime)
		),

	TP_fast_assign(
		__entry->last_residency = last_residency;
		__entry->last_state = last_state;
		__entry->hist_etime = hist_etime;
		__entry->hist_inv_data = hist_inv_data;
		__entry->hist_inv_repeat = hist_inv_repeat;
		__entry->hist_inv_predict = hist_inv_predict;
		__entry->hrtime_addtime = hrtime_addtime;
		),

	TP_printk("last_residency %u, idle_idx %d, hist_etime %lld, hist_inv_data %d, hist_inv_repeat %d, hist_inv_predict %d addtime %u",
		__entry->last_residency,
		__entry->last_state,
		__entry->hist_etime,
		__entry->hist_inv_data,
		__entry->hist_inv_repeat,
		__entry->hist_inv_predict,
		__entry->hrtime_addtime
		)
);

TRACE_EVENT(xr_menu_hist_data,
	TP_PROTO(int idx, int idle_state_idx, int org_state_idx,
		 unsigned int residency_us, s64 exit_time),

	TP_ARGS(idx, idle_state_idx, org_state_idx, residency_us, exit_time),

	TP_STRUCT__entry(
		__field(int, idx)
		__field(int, idle_state_idx)
		__field(int, org_state_idx)
		__field(unsigned int, residency_us)
		__field(s64, exit_time)
		),

	TP_fast_assign(
		__entry->idx = idx;
		__entry->idle_state_idx = idle_state_idx;
		__entry->org_state_idx = org_state_idx;
		__entry->residency_us = residency_us;
		__entry->exit_time = exit_time;
		),

	TP_printk("[%d], idle_state_idx %d, org_idle_idx %d, residency_us %u, exit_time %lld",
		__entry->idx,
		__entry->idle_state_idx,
		__entry->org_state_idx,
		__entry->residency_us,
		__entry->exit_time
		)
);


TRACE_EVENT(xr_menu_hist_info,
	TP_PROTO(unsigned int total_count, u64 total_residency_us,
		 u64 busy_us, unsigned int busy_cnt,
		 u64 total_us, u64 last_run_us,
		 unsigned int min_residency_us, unsigned int max_residency_us,
		 unsigned int failed_count, unsigned int thresh, s64 stime),

	TP_ARGS(total_count, total_residency_us, busy_us, busy_cnt, total_us, last_run_us,
		min_residency_us, max_residency_us, failed_count, thresh, stime),

	TP_STRUCT__entry(
		__field(unsigned int, total_count)
		__field(unsigned int, busy_cnt)
		__field(u64, total_residency_us)
		__field(u64, busy_us)
		__field(u64, total_us)
		__field(u64, last_run_us)
		__field(unsigned int, min_residency_us)
		__field(unsigned int, max_residency_us)
		__field(unsigned int, failed_count)
		__field(unsigned int, thresh)
		__field(s64, stime)
		),

	TP_fast_assign(
		__entry->total_count = total_count;
		__entry->total_residency_us = total_residency_us;
		__entry->busy_us = busy_us;
		__entry->busy_cnt = busy_cnt;
		__entry->total_us = total_us;
		__entry->last_run_us = last_run_us;
		__entry->min_residency_us = min_residency_us;
		__entry->max_residency_us = max_residency_us;
		__entry->failed_count = failed_count;
		__entry->thresh = thresh;
		__entry->stime = stime;
		),

	TP_printk("total_count %u, total_idle %llu, busy_count %u, busy idle %llu, total_time %llu, last_run_us %llu, residency_us min %u max %u, failed_count %u, thresh %u, curr_time %lld",
		__entry->total_count,
		__entry->total_residency_us,
		__entry->busy_cnt,
		__entry->busy_us,
		__entry->total_us,
		__entry->last_run_us,
		__entry->min_residency_us,
		__entry->max_residency_us,
		__entry->failed_count,
		__entry->thresh,
		__entry->stime
		)
);


TRACE_EVENT(xr_menu_hrtimerout,
	TP_PROTO(unsigned int cpu, int wakeup_status, unsigned int hrtime_us),

	TP_ARGS(cpu, wakeup_status, hrtime_us),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(int, wakeup_status)
		__field(unsigned int, hrtime_us)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->wakeup_status = wakeup_status;
		__entry->hrtime_us = hrtime_us;
		),

	TP_printk(" cpu=%u, wakeup_status = %d hrtime_us %d",
		__entry->cpu,
		__entry->wakeup_status,
		__entry->hrtime_us
		)
);


TRACE_EVENT(xr_menu_select,
	TP_PROTO(unsigned int cpu, int last_state_idx,
		 unsigned int predicted_us, int latency_req, int early_wakeup_status,
		 int org_state_idx, unsigned int next_wakeup_us, unsigned int hrtime_us,
		 s64 delta_next_us, unsigned int expected_interval, unsigned int typical_interval),

	TP_ARGS(cpu, last_state_idx, predicted_us, latency_req, early_wakeup_status,
		org_state_idx, next_wakeup_us, hrtime_us, delta_next_us,
		expected_interval, typical_interval),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(int, predicted_state)
		__field(unsigned int, predicted_us)
		__field(int, latency_req)
		__field(int, early_wakeup_status)
		__field(int, org_state_idx)
		__field(unsigned int, next_wakeup_us)
		__field(unsigned int, hrtime_us)
		__field(s64, delta_next_us)
		__field(unsigned int, expected_interval)
		__field(unsigned int, typical_interval)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->predicted_state = last_state_idx;
		__entry->predicted_us = predicted_us;
		__entry->latency_req = latency_req;
		__entry->early_wakeup_status = early_wakeup_status;
		__entry->org_state_idx = org_state_idx;
		__entry->next_wakeup_us = next_wakeup_us;
		__entry->hrtime_us = hrtime_us;
		__entry->delta_next_us = delta_next_us;
		__entry->expected_interval = expected_interval;
		__entry->typical_interval = typical_interval;
		),

	TP_printk("cpu %u, selected %d, origin %d, predicted %u, expected %u, typical %u, next_timer %u, next_tick %lld, latency_req %d, wakeup_status %d, hrtime_us %u",
		  __entry->cpu,
		  __entry->predicted_state,
		  __entry->org_state_idx,
		  __entry->predicted_us,
		  __entry->expected_interval,
		  __entry->typical_interval,
		  __entry->next_wakeup_us,
		  __entry->delta_next_us,
		  __entry->latency_req,
		  __entry->early_wakeup_status,
		  __entry->hrtime_us
		)
);


TRACE_EVENT(idle_stat,
	TP_PROTO(unsigned int cpu, int sel, int entr, int reason),

	TP_ARGS(cpu, sel, entr, reason),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(int, sel)
		__field(int, entr)
		__field(int, reason)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->sel = sel;
		__entry->entr = entr;
		__entry->reason = reason;
		),

	TP_printk("cpu%u selected %u entered %u reason %u",
			__entry->cpu, __entry->sel, __entry->entr, __entry->reason)
);

TRACE_EVENT(mape_idle_history,
	TP_PROTO(int cpu, int exec, unsigned int data0, unsigned int data1, unsigned int data2,
		unsigned int data3, unsigned int data4, unsigned int data5, unsigned int data6,
		unsigned int data7, unsigned int flag),

	TP_ARGS(cpu, exec, data0, data1, data2, data3, data4, data5, data6, data7, flag),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, exec)
		__field(unsigned int, data0)
		__field(unsigned int, data1)
		__field(unsigned int, data2)
		__field(unsigned int, data3)
		__field(unsigned int, data4)
		__field(unsigned int, data5)
		__field(unsigned int, data6)
		__field(unsigned int, data7)
		__field(unsigned int, flag)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->exec = exec;
		__entry->data0 = data0;
		__entry->data1 = data1;
		__entry->data2 = data2;
		__entry->data3 = data3;
		__entry->data4 = data4;
		__entry->data5 = data5;
		__entry->data6 = data6;
		__entry->data7 = data7;
		__entry->flag = flag;
		),

	TP_printk("cpu%u, exec %d, history [%u %u %u %u %u %u %u %u], flag %u",
		__entry->cpu, __entry->exec, __entry->data0, __entry->data1, __entry->data2, __entry->data3,
		__entry->data4, __entry->data5, __entry->data6, __entry->data7, __entry->flag)
);

TRACE_EVENT(mape_elapsed,
	TP_PROTO(int cpu, unsigned int exec, unsigned int elapsed, unsigned int cnt),

	TP_ARGS(cpu, exec, elapsed, cnt),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(unsigned int, exec)
		__field(unsigned int, elapsed)
		__field(unsigned int, cnt)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->exec = exec;
		__entry->elapsed = elapsed;
		__entry->cnt = cnt;
		),

	TP_printk("cpu%u, exec %u, elapsed %u, cnt %u",
		__entry->cpu, __entry->exec, __entry->elapsed, __entry->cnt)
);

TRACE_EVENT(mape_get_interval,
	TP_PROTO(int cpu, int state, int avg0, int avg1, int avg2, int hit0, int hit1, int hit2),

	TP_ARGS(cpu, state, avg0, avg1, avg2, hit0, hit1, hit2),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, state)
		__field(int, avg0)
		__field(int, avg1)
		__field(int, avg2)
		__field(int, hit0)
		__field(int, hit1)
		__field(int, hit2)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->state = state;
		__entry->avg0 = avg0;
		__entry->avg1 = avg1;
		__entry->avg2 = avg2;
		__entry->hit0 = hit0;
		__entry->hit1 = hit1;
		__entry->hit2 = hit2;
		),

	TP_printk("cpu%u, state %d, avg [%d %d %d], hit [%d %d %d]",
		__entry->cpu, __entry->state, __entry->avg0, __entry->avg1, __entry->avg2,
		__entry->hit0, __entry->hit1, __entry->hit2)
);


TRACE_EVENT(mape_estimate,
	TP_PROTO(int cpu, int agent, unsigned int idx,
		unsigned int interval, unsigned int score),

	TP_ARGS(cpu, agent, idx, interval, score),

	TP_STRUCT__entry(
		__field(unsigned int, agent)
		__field(unsigned int, cpu)
		__field(unsigned int, idx)
		__field(unsigned int, interval)
		__field(unsigned int, score)
		),

	TP_fast_assign(
		__entry->agent = agent;
		__entry->cpu = cpu;
		__entry->idx = idx;
		__entry->interval = interval;
		__entry->score = score;
		),

	TP_printk("cpu%u, agent %u, idx %u, interval %u, score %u",
			__entry->cpu, __entry->agent, __entry->idx,
			__entry->interval, __entry->score)
);

TRACE_EVENT(mape_select,
	TP_PROTO(unsigned int cpu, int sel, int timeout_state,
		unsigned int delta, unsigned int latency,
		unsigned int ori_len, unsigned int pred_len),

	TP_ARGS(cpu, sel, timeout_state, delta, latency, ori_len, pred_len),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(unsigned int, sel)
		__field(unsigned int, timeout_state)
		__field(unsigned int, delta)
		__field(unsigned int, latency)
		__field(unsigned int, ori_len)
		__field(unsigned int, pred_len)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->sel = sel;
		__entry->timeout_state = timeout_state;
		__entry->delta = delta;
		__entry->latency = latency;
		__entry->ori_len = ori_len;
		__entry->pred_len = pred_len;
		),

	TP_printk("cpu%u selected %u, timeout %u, delta_tick %u, latency %u, duration %u -> %u",
			__entry->cpu, __entry->sel, __entry->timeout_state,
			__entry->delta, __entry->latency,
			__entry->ori_len, __entry->pred_len)
);

/*
 * mape_timer — timer arm / handler event.
 *
 * Path is inferred from field values:
 *   predicted == -1              hrtimer handler fired; raw_timeout = prep window set (0 if none)
 *   net_timeout == 0, raw == 0   shallow monitor not armed (predicted >= origin or >= thres)
 *   net_timeout == 0, raw >  0   prep attempted but net <= 0, or prep_wait_time bypass
 *   raw == net                   shallow sleep monitor armed
 *   raw >  net > 0               prep timer armed; exec_busy/freq_found/task_us show why
 */
TRACE_EVENT(mape_timer,
	TP_PROTO(unsigned int cpu, int predicted, int origin,
		 unsigned int raw_timeout, unsigned int net_timeout,
		 int exec_busy, int freq_found, unsigned int task_us),

	TP_ARGS(cpu, predicted, origin, raw_timeout, net_timeout,
		exec_busy, freq_found, task_us),

	TP_STRUCT__entry(
		__field(unsigned int, cpu)
		__field(int, predicted)
		__field(int, origin)
		__field(unsigned int, raw_timeout)
		__field(unsigned int, net_timeout)
		__field(int, exec_busy)
		__field(int, freq_found)
		__field(unsigned int, task_us)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->predicted = predicted;
		__entry->origin = origin;
		__entry->raw_timeout = raw_timeout;
		__entry->net_timeout = net_timeout;
		__entry->exec_busy = exec_busy;
		__entry->freq_found = freq_found;
		__entry->task_us = task_us;
		),

	TP_printk("cpu%u predicted %d origin %d raw %u net %u exec_busy %d freq %d task_us %u",
		__entry->cpu, __entry->predicted, __entry->origin,
		__entry->raw_timeout, __entry->net_timeout,
		__entry->exec_busy, __entry->freq_found, __entry->task_us)
);

TRACE_EVENT(mape_shallow_miss,
	TP_PROTO(int cpu, int agent, int streak, int total),

	TP_ARGS(cpu, agent, streak, total),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, agent)
		__field(int, streak)
		__field(int, total)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->agent = agent;
		__entry->streak = streak;
		__entry->total = total;
		),

	TP_printk("cpu%u agent %d predicted too shallow, streak %d, credits total %d",
		__entry->cpu, __entry->agent, __entry->streak, __entry->total)
);

TRACE_EVENT(mape_floor,
	TP_PROTO(int cpu, int winner, int winner_pred, int floor_pred, int streak),

	TP_ARGS(cpu, winner, winner_pred, floor_pred, streak),

	TP_STRUCT__entry(
		__field(int, cpu)
		__field(int, winner)
		__field(int, winner_pred)
		__field(int, floor_pred)
		__field(int, streak)
		),

	TP_fast_assign(
		__entry->cpu = cpu;
		__entry->winner = winner;
		__entry->winner_pred = winner_pred;
		__entry->floor_pred = floor_pred;
		__entry->streak = streak;
		),

	TP_printk("cpu%u idle floor: agent %d predicted %d, overridden to %d, streak %d",
		__entry->cpu, __entry->winner, __entry->winner_pred,
		__entry->floor_pred, __entry->streak)
);

#endif


#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/cpuidle
#define TRACE_INCLUDE_FILE trace

#include <trace/define_trace.h>
