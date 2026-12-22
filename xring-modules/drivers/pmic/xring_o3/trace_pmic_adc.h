/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM pmic_adc

#if !defined(_TRACE_PMIC_ADC_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_PMIC_ADC_H

#include <linux/tracepoint.h>

TRACE_EVENT(xr_pmic_adc_do_conversion_start,
	TP_PROTO(int channel, int ctrl_mode),

	TP_ARGS(channel, ctrl_mode),

	TP_STRUCT__entry(
		__field(int, channel)
		__field(int, ctrl_mode)
	),

	TP_fast_assign(
		__entry->channel = channel;
		__entry->ctrl_mode = ctrl_mode;
	),

	TP_printk("channel=%d ctrl_mode=%d",
		  __entry->channel, __entry->ctrl_mode)
);

TRACE_EVENT(xr_pmic_adc_do_conversion_end,
	TP_PROTO(int channel, int ret, u16 data_code),

	TP_ARGS(channel, ret, data_code),

	TP_STRUCT__entry(
		__field(int, channel)
		__field(int, ret)
		__field(u16, data_code)
	),

	TP_fast_assign(
		__entry->channel = channel;
		__entry->ret = ret;
		__entry->data_code = data_code;
	),

	TP_printk("channel=%d ret=%d data_code=%u",
		  __entry->channel, __entry->ret, __entry->data_code)
);

#endif

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH ../../../xring-modules/drivers/pmic/xring_o3
#define TRACE_INCLUDE_FILE trace_pmic_adc

#include <trace/define_trace.h>
