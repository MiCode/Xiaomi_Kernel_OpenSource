/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM lbmnt_events

#if !defined(_LBMNT_H) || defined(TRACE_HEADER_MULTI_READ)
#define _LBMNT_H

#include <linux/sched.h>
#include <linux/types.h>
#include <linux/tracepoint.h>

TRACE_EVENT(lbmnt_lat_stats,
	TP_PROTO(u32 core_bits, u32 lat_sum, u32 tx_sum, u32 lat_avg,
		 u32 hist_grpA_num, u32 hist_grpB_num,
		 u32 hist_grpC_num, u32 hist_grpD_num),
	TP_ARGS(core_bits, lat_sum, tx_sum, lat_avg,
		hist_grpA_num, hist_grpB_num,
		hist_grpC_num, hist_grpD_num),

	TP_STRUCT__entry(
		__field(u32, core_bits)
		__field(u32, lat_sum)
		__field(u32, tx_sum)
		__field(u32, lat_avg)
		__field(u32, hist_grpA_num)
		__field(u32, hist_grpB_num)
		__field(u32, hist_grpC_num)
		__field(u32, hist_grpD_num)
	),
	TP_fast_assign(
		__entry->core_bits = core_bits;
		__entry->lat_sum = lat_sum;
		__entry->tx_sum = tx_sum;
		__entry->lat_avg = lat_avg;
		__entry->hist_grpA_num = hist_grpA_num;
		__entry->hist_grpB_num = hist_grpB_num;
		__entry->hist_grpC_num = hist_grpC_num;
		__entry->hist_grpD_num = hist_grpD_num;
	),
	TP_printk("lbmnt latency stats: cores=0x%x lat_sum=%u lat_cnt=%u lat_avg=%u hist_grp=[%u %u %u %u]",
		__entry->core_bits, __entry->lat_sum, __entry->tx_sum, __entry->lat_avg,
		__entry->hist_grpA_num, __entry->hist_grpB_num, __entry->hist_grpC_num, __entry->hist_grpD_num)
);

TRACE_EVENT(lbmnt_bw_stats,
	TP_PROTO(u32 node_id, u32 sum_bw_bytes, u32 hist_grpA_num, u32 hist_grpB_num,
		 u32 hist_grpC_num, u32 hist_grpD_num),
	TP_ARGS(node_id, sum_bw_bytes, hist_grpA_num, hist_grpB_num,
		hist_grpC_num, hist_grpD_num),

	TP_STRUCT__entry(
		__field(u32, node_id)
		__field(u32, sum_bw_bytes)
		__field(u32, hist_grpA_num)
		__field(u32, hist_grpB_num)
		__field(u32, hist_grpC_num)
		__field(u32, hist_grpD_num)
	),
	TP_fast_assign(
		__entry->node_id = node_id;
		__entry->sum_bw_bytes = sum_bw_bytes;
		__entry->hist_grpA_num = hist_grpA_num;
		__entry->hist_grpB_num = hist_grpB_num;
		__entry->hist_grpC_num = hist_grpC_num;
		__entry->hist_grpD_num = hist_grpD_num;
	),
	TP_printk("lbmnt bw stats: node_id=%u sum_bw=%uBytes hist_grp=[%u %u %u %u]",
		__entry->node_id, __entry->sum_bw_bytes, __entry->hist_grpA_num,
		__entry->hist_grpB_num, __entry->hist_grpC_num, __entry->hist_grpD_num)
);

TRACE_EVENT(lbmnt_mbw_stats,
	TP_PROTO(u32 partid, u32 wait_cycle_sum_cnt, u32 req_gnt_sum_cnt),
	TP_ARGS(partid, wait_cycle_sum_cnt, req_gnt_sum_cnt),

	TP_STRUCT__entry(
		__field(u32, partid)
		__field(u32, wait_cycle_sum_cnt)
		__field(u32, req_gnt_sum_cnt)
	),
	TP_fast_assign(
		__entry->partid = partid;
		__entry->wait_cycle_sum_cnt = wait_cycle_sum_cnt;
		__entry->req_gnt_sum_cnt = req_gnt_sum_cnt;
	),
	TP_printk("lbmnt mbw stats: partid=%u wait_cycle_sum_cnt=%u req_gnt_sum_cnt=%u",
		__entry->partid, __entry->wait_cycle_sum_cnt, __entry->req_gnt_sum_cnt)
);

#endif

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE trace_lbmnt

/* This part must be outside protection */
#include <trace/define_trace.h>
