/* SPDX-License-Identifier: GPL-2.0 */
#undef TRACE_SYSTEM
#define TRACE_SYSTEM xring_smmu
#if !defined(_XRING_SMMU_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _XRING_SMMU_TRACE_H

#include <linux/tracepoint.h>

TRACE_EVENT(smmu_link_ctrl_delay,
	TP_PROTO(const char *dev_name,
		const char *link_ctrl,
		u64 delay),

	TP_ARGS(dev_name, link_ctrl, delay),

	TP_STRUCT__entry(
		__string(dev_name, dev_name)
		__string(link_ctrl, link_ctrl)
		__field(u64, delay)
	),

	TP_fast_assign(
		__assign_str(dev_name);
		__assign_str(link_ctrl);
		__entry->delay = delay;
	),

	TP_printk("%s %s delay=%llu us",
		__get_str(dev_name),
		__get_str(link_ctrl),
		__entry->delay)
);

TRACE_EVENT(smmu_mapunmap,

	TP_PROTO(const char *label,
		const char *devname,
		u64 iova,
		u64 size,
		int prot),

	TP_ARGS(label, devname, iova, size, prot),

	TP_STRUCT__entry(
		__string(label, label)
		__string(devname, devname)
		__field(u64, iova)
		__field(u64, size)
		__field(int, prot)
	),

	TP_fast_assign(
		__assign_str(label);
		__assign_str(devname);
		__entry->iova = iova;
		__entry->size = size;
		__entry->prot = prot;
	),

	TP_printk("%s %s iova:0x%llx 0x%llx p:0x%x",
		__get_str(label),
		__get_str(devname),
		__entry->iova,
		__entry->size,
		__entry->prot)
);

#endif /* _XRING_SMMU_TRACE_H */
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .
#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE xring_smmu_trace
/* This part must be outside protection */
#include <trace/define_trace.h>
