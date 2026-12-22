/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __LINUX_XRING_MM_EVENT_H
#define __LINUX_XRING_MM_EVENT_H

#include <linux/types.h>
#include <linux/mutex_types.h>
#include <soc/xring/sched.h>

struct mm_event_stats_callback {
	struct list_head list;
	char module_name[32];
	void (*get_format_stats)(char *dst_buf, size_t buf_size);
};

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
#define TASK_MEM_ALLOC_COST(p)	\
	(((struct xr_task_struct *)android_task_vendor_data(p))->mem_alloc_cost)
#endif

#ifdef CONFIG_XRING_MM_EVENT
int __init mm_event_init(void);
void __exit mm_event_exit(void);
int mm_event_register_stats_callback(struct mm_event_stats_callback *callback);
void mm_event_unregister_stats_callback(const char *module_name);
#else
static inline int __init mm_event_init(void) { return 0; }
static inline void __exit mm_event_exit(void) {}
static inline int mm_event_register_stats_callback(struct mm_event_stats_callback *callback) { return 0; }
static inline void mm_event_unregister_stats_callback(const char *module_name) {}
#endif

#endif /* __LINUX_XRING_MM_EVENT_H */
