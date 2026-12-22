/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __NOC_TRACE_H__
#define __NOC_TRACE_H__

enum noc_trace_id {
	MAIN_NUM = 0,
	LPIS_NUM = 1
};

struct noc_tracer {
	u32 noc_trace_id;
	u32 noc_bus_id;
	u8 noc_bus_ports;
	u32 routeidmask;

	u32 phys;
	u32 phys_size;
	u32 atb_phys_offset;
	u32 ports_phys_offset;
	u32 ports_phys_size;
	void __iomem *regs;
};

struct trace_filter_s {
	enum noc_trace_id trace_id;
	u32 port_id;
	u32 payload_flags;
	u32 routeid_base;
	u64 start_addr;
	u64 end_addr;
};

int noc_trace(enum noc_trace_id trace_id, u32 port_id, bool payload_flags, bool traceen);
int noc_atb(enum noc_trace_id trace_id, bool en);

#endif
