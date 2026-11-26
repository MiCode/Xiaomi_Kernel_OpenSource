/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _MEM_FAULT_EVENTS_H_
#define _MEM_FAULT_EVENTS_H_

#include <linux/types.h>
#include <linux/printk.h>

#define DEFAULT_TIMEOUT_SECONDS 30

/* Error codes for send_event_cb */
#define EVENT_OK 0
#define ERROR_BUSY -1
#define ERROR_TIMEOUT -2
#define ERROR_DUMP_FAILED -3
#define ERROR_MODULE_UNLOADING -4

/* Event callback function type */
typedef void (*send_event_cb)(void *data, int error_code);

#if IS_ENABLED(CONFIG_MEM_FAULT_EVENTS)

int dump_trace_and_send_event(int event_code, int timeout_second,
			      void *private_data, send_event_cb callback);

#else

static inline int dump_trace_and_send_event(int event_code, int timeout_second,
					    void *private_data, send_event_cb callback)
{
	pr_warn("mem_fault_events is not enabled\n");
	return 0;
}

#endif /* IS_ENABLED(CONFIG_MEM_FAULT_EVENTS) */

#endif /* _MEM_FAULT_EVENTS_H_ */
