// SPDX-License-Identifier: GPL-2.0

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/timer.h>
#include <linux/workqueue.h>
#include <linux/kobject.h>
#include <linux/version.h>
#include <linux/jiffies.h>
#include <linux/sched/cputime.h>
#include <linux/sched/clock.h>
#include <linux/sched/rt.h>

#include <trace/hooks/mm.h>
#include <trace/hooks/vmscan.h>
#include <trace/hooks/dmabuf.h>

#include "soc/xring/xring_mem_adapter.h"

#include "miev/mievent.h"
#include "mm_event.h"
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
#if IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP)
#include "../cpu_sched/xiaomi_sched/common/vip_sched/vip_sched.h"
#elif IS_ENABLED(CONFIG_XRING_SCHED_VIP)
#include "../cpu_sched/walt/vip_sched.h"
#endif
#endif

static struct work_struct report_work;
static struct timer_list report_timer;

#define ONETRACK_UNIFY_EVENT_ID 1000
#define MEM_BIG_DATA_APP_ID "31000402203"

#define REPORT_PER_MIN  (HZ * 60)
#define REPORT_PER_HOUR (HZ * 60 * 60)
#define REPORT_PER_DAY  (HZ * 60 * 60 * 24)

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
enum mem_type {
	DIRECT_RECLAIM = 0,
	SLOWPATH_ALLOC,
	DMA_HEAP_ALLOC,
	VMALLOC,
	MEM_TYPE_MAX
};

struct mem_config {
	char name[16];
	u32 min;    /*<1ms*/
	u32 low;    /* ms */
	u32 normal; /* ms */
	u32 high;   /* ms */
};

/* Stats counts for low,middle,high,fatal */
struct mem_entry {
	atomic_long_t min_counts;
	atomic_long_t l_counts;
	atomic_long_t m_counts;
	atomic_long_t h_counts;
	atomic_long_t f_counts;
	atomic_long_t all_costs_us;
	atomic_long_t all_costs_ms;
	atomic_long_t max_latency_ms;
};

struct mem_config mem_config[MEM_TYPE_MAX] = {
	{.name = "direct_reclaim",	.min = 1,	.low = 8,	.normal = 15,	.high = 30},
	{.name = "slowpath_alloc",	.min = 1,	.low = 8,	.normal = 15,	.high = 30},
	{.name = "dmaheap_alloc",	.min = 1,	.low = 8,	.normal = 15,	.high = 30},
	{.name = "vmalloc",		.min = 1,	.low = 8,	.normal = 15,	.high = 30},
};

static struct mem_entry mem_entry[MEM_TYPE_MAX];
#endif

static LIST_HEAD(stats_callbacks);
static DEFINE_MUTEX(stats_callbacks_lock);

static bool config_enabled;
static int config_level;

static ssize_t enabled_show(struct kobject *kobj,
			       struct kobj_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", config_enabled);
}

static ssize_t enabled_store(struct kobject *kobj,
				struct kobj_attribute *attr,
				const char *buf, size_t count)
{
	int val, ret;

	ret = kstrtoint(buf, 10, &val);
	if (ret)
		return ret;

	if (config_enabled != (!!val)) {
		config_enabled = !!val;

		if (config_enabled)
			mod_timer(&report_timer, jiffies);
		else
#if KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE
			del_timer_sync(&report_timer);
#else
			timer_delete_sync(&report_timer);
#endif
	}

	return count;
}

static ssize_t level_show(struct kobject *kobj,
			       struct kobj_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", config_level);
}

static ssize_t level_store(struct kobject *kobj,
				struct kobj_attribute *attr,
				const char *buf, size_t count)
{
	int val, ret;

	ret = kstrtoint(buf, 10, &val);
	if (ret)
		return ret;

	if (config_level != val) {
		config_level = val;

		if (config_enabled) {
#if KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE
			del_timer_sync(&report_timer);
#else
			timer_delete_sync(&report_timer);
#endif
			mod_timer(&report_timer, jiffies);
		}
	}

	return count;
}

static struct kobj_attribute enabled_attr =
	__ATTR(enabled, 0644, enabled_show,  enabled_store);

static struct kobj_attribute level_attr =
	__ATTR(level, 0644, level_show,  level_store);

static struct attribute *mm_event_attr[] = {
	&enabled_attr.attr,
	&level_attr.attr,
	NULL,
};

static const struct attribute_group mm_event_attr_group = {
	.attrs = mm_event_attr,
};

static unsigned long record_kswapd_cnt;
static unsigned long record_direct_reclaim_cnt;
static unsigned long record_slowpath_cost_jiffies;
static unsigned long mm_event_arr[NR_MM_EVENT] = {0};

void xring_memory_event_report(unsigned int code)
{
	mm_event_arr[code]++;
}
EXPORT_SYMBOL_GPL(xring_memory_event_report);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
static inline bool is_rt_or_vip_task(struct task_struct *task)
{
	bool is = false;

#if IS_ENABLED(CONFIG_XRING_SCHED_VIP) || IS_ENABLED(CONFIG_OS_CPU_SCHED_VIP)
	is = is_vip_task(task);
#endif
	is |= rt_task(task);

	return is;
}

static void clear_stats(void)
{
	int i;

	for (i = 0; i < MEM_TYPE_MAX; i++) {
		atomic_long_set(&mem_entry[i].min_counts, 0);
		atomic_long_set(&mem_entry[i].l_counts, 0);
		atomic_long_set(&mem_entry[i].m_counts, 0);
		atomic_long_set(&mem_entry[i].h_counts, 0);
		atomic_long_set(&mem_entry[i].f_counts, 0);
		atomic_long_set(&mem_entry[i].all_costs_us, 0);
		atomic_long_set(&mem_entry[i].all_costs_ms, 0);
		atomic_long_set(&mem_entry[i].max_latency_ms, 0);
	}
}

static void update_mem_entry(enum mem_type mem_type, u64 delay)
{
	/* u64 update_delay = (delay >> 20);  ns -> ms */
	u64 update_delay_us = (delay / 1000); /* ns -> us */
	u64 update_delay_ms = (delay / 1000000); /* ns -> ms */

	if (update_delay_ms >= mem_config[mem_type].high)
		atomic_long_inc(&mem_entry[mem_type].f_counts);
	else if (update_delay_ms >= mem_config[mem_type].normal && update_delay_ms < mem_config[mem_type].high)
		atomic_long_inc(&mem_entry[mem_type].h_counts);
	else if (update_delay_ms >= mem_config[mem_type].low && update_delay_ms < mem_config[mem_type].normal)
		atomic_long_inc(&mem_entry[mem_type].m_counts);
	else if (update_delay_ms >= mem_config[mem_type].min && update_delay_ms < mem_config[mem_type].low)
		atomic_long_inc(&mem_entry[mem_type].l_counts);
	else
		atomic_long_inc(&mem_entry[mem_type].min_counts);

	/* mem_config[mem_type].low */
	if (update_delay_ms >= 1) {
		atomic_long_add(update_delay_ms, &mem_entry[mem_type].all_costs_ms);
		if (update_delay_ms > atomic_long_read(&mem_entry[mem_type].max_latency_ms))
			atomic_long_set(&mem_entry[mem_type].max_latency_ms, update_delay_ms);
	} else {
		atomic_long_add(update_delay_us, &mem_entry[mem_type].all_costs_us);
	}
}

static void calc_and_update_mem_data(enum mem_type type)
{
	u64 delta = 0;

	if (!is_rt_or_vip_task(current)) {
		TASK_MEM_ALLOC_COST(current) = 0;
		return;
	}

	if (TASK_MEM_ALLOC_COST(current) != 0) {
		delta = local_clock() - TASK_MEM_ALLOC_COST(current);
		update_mem_entry(type, delta);
		TASK_MEM_ALLOC_COST(current) = 0;
	}
}

static void record_slowpath_enter_handler(void *data, u64 *stime)
{
	TASK_MEM_ALLOC_COST(current) = local_clock();
}

static void dma_heap_buffer_alloc_start_handler(void *data, const char *name, size_t len,
			u32 fd_flags, u64 heap_flags)
{
	TASK_MEM_ALLOC_COST(current) = local_clock();
}

static void dma_heap_buffer_alloc_end_handler(void *data, const char *name, size_t len)
{
	calc_and_update_mem_data(DMA_HEAP_ALLOC);
}

static void vmalloc_node_range_start_handler(void *data, unsigned long size)
{
	TASK_MEM_ALLOC_COST(current) = local_clock();
}

static void vmalloc_node_range_end_handler(void *data, unsigned long size, const void *addr)
{
	calc_and_update_mem_data(VMALLOC);
}

static void direct_reclaim_exit_handler(void *data, unsigned long did_some_progress, int retry_times)
{
	calc_and_update_mem_data(DIRECT_RECLAIM);
}
#endif

int mm_event_register_stats_callback(struct mm_event_stats_callback *callback)
{
	if (!callback) {
		pr_err("mm_event: callback is NULL\n");
		return -EINVAL;
	}

	mutex_lock(&stats_callbacks_lock);
	list_add_tail(&callback->list, &stats_callbacks);
	mutex_unlock(&stats_callbacks_lock);

	pr_info("mm_event: register stats callback for module %s\n", callback->module_name);
	return 0;
}
EXPORT_SYMBOL_GPL(mm_event_register_stats_callback);

void mm_event_unregister_stats_callback(const char *module_name)
{
	struct mm_event_stats_callback *callback, *tmp;

	mutex_lock(&stats_callbacks_lock);
	list_for_each_entry_safe(callback, tmp, &stats_callbacks, list) {
		if (strcmp(callback->module_name, module_name) == 0) {
			list_del(&callback->list);
			pr_info("mm_event: unregistered stats callback for module %s\n", module_name);
			break;
		}
	}
	mutex_unlock(&stats_callbacks_lock);
}
EXPORT_SYMBOL_GPL(mm_event_unregister_stats_callback);

static void record_kswapd_done(void *data, int node_id,
	unsigned int highest_zone_idx, unsigned int alloc_order,
	unsigned int reclaim_order)
{
	record_kswapd_cnt++;
}

static void direct_reclaim_enter_handler(void *data, unsigned int order)
{
	record_direct_reclaim_cnt++;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	TASK_MEM_ALLOC_COST(current) = local_clock();
#endif
}

static void record_slowpath_end_handler(void *data, gfp_t *gfp_mask,
		unsigned int order, unsigned long alloc_start, u64 stime,
		unsigned long did_some_progress, unsigned long pages_reclaimed,
		int retry_loop_count)
{
	record_slowpath_cost_jiffies += (jiffies - alloc_start);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	calc_and_update_mem_data(SLOWPATH_ALLOC);
#endif
}

static void mm_unregister_hooks(void)
{
	unregister_trace_android_vh_vmscan_kswapd_done(
		record_kswapd_done, NULL);
	unregister_trace_android_vh_alloc_pages_slowpath_end(
		record_slowpath_end_handler, NULL);
	unregister_trace_android_vh_mm_direct_reclaim_enter(
		direct_reclaim_enter_handler, NULL);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	unregister_trace_android_vh_alloc_pages_slowpath_start(
		record_slowpath_enter_handler, NULL);
	unregister_trace_android_vh_mm_direct_reclaim_exit(
		direct_reclaim_exit_handler, NULL);
	unregister_trace_android_vh_dma_heap_buffer_alloc_start(
		dma_heap_buffer_alloc_start_handler, NULL);
	unregister_trace_android_vh_dma_heap_buffer_alloc_end(
		dma_heap_buffer_alloc_end_handler, NULL);
	unregister_trace_android_vh_vmalloc_node_range_start(
			vmalloc_node_range_start_handler, NULL);
	unregister_trace_android_vh_vmalloc_node_range_end(
			vmalloc_node_range_end_handler, NULL);
#endif
}

static int mm_register_hooks(void)
{
	int ret;

	ret = register_trace_android_vh_vmscan_kswapd_done(
		record_kswapd_done, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_alloc_pages_slowpath_end(
			record_slowpath_end_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_mm_direct_reclaim_enter(
			direct_reclaim_enter_handler, NULL);
	if (ret)
		goto err;

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	ret = register_trace_android_vh_alloc_pages_slowpath_start(
			record_slowpath_enter_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_mm_direct_reclaim_exit(
			direct_reclaim_exit_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_dma_heap_buffer_alloc_start(
			dma_heap_buffer_alloc_start_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_dma_heap_buffer_alloc_end(
			dma_heap_buffer_alloc_end_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_vmalloc_node_range_start(
			vmalloc_node_range_start_handler, NULL);
	if (ret)
		goto err;

	ret = register_trace_android_vh_vmalloc_node_range_end(
			vmalloc_node_range_end_handler, NULL);
	if (ret)
		goto err;
#endif

	return 0;

err:
	pr_err("register hook failed!");
	mm_unregister_hooks();
	return -1;
}

static void do_report(struct work_struct *work)
{
	struct misight_mievent *event;
	char databuf[1024] = {0};
	struct mm_event_stats_callback *callback;

	event = cdev_tevent_alloc(ONETRACK_UNIFY_EVENT_ID);
	if (!event) {
		pr_err("misight event is error\n");
		return;
	}
	cdev_tevent_add_str(event, "appId", MEM_BIG_DATA_APP_ID);
	cdev_tevent_add_str(event, "eventName", "memory_event");

	cdev_tevent_add_int(event, "free_page", xr_get_free_page());
	cdev_tevent_add_int(event, "file_page", xr_get_file_page());
	cdev_tevent_add_int(event, "anon_page", xr_get_anon_page());
	cdev_tevent_add_int(event, "zram_page", xr_get_zram_page());
	cdev_tevent_add_int(event, "kswapd_cnt", record_kswapd_cnt);
	cdev_tevent_add_int(event, "direct_reclaim_cnt", record_direct_reclaim_cnt);
	cdev_tevent_add_int(event, "slowpath_cost_jiffies", record_slowpath_cost_jiffies);

	for (int i = 0; i < NR_MM_EVENT; ++i) {
		cdev_tevent_add_int(event, "record_event", mm_event_arr[i]);
		mm_event_arr[i] = 0;
	}

	/* add mem alloc cost info */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	for (int i = 0; i < MEM_TYPE_MAX; ++i) {
		memset(databuf, 0, sizeof(databuf));
		snprintf(databuf, sizeof(databuf), "%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld",
			atomic_long_read(&mem_entry[i].min_counts),
			atomic_long_read(&mem_entry[i].l_counts),
			atomic_long_read(&mem_entry[i].m_counts),
			atomic_long_read(&mem_entry[i].h_counts),
			atomic_long_read(&mem_entry[i].f_counts),
			atomic_long_read(&mem_entry[i].all_costs_us),
			atomic_long_read(&mem_entry[i].all_costs_ms),
			atomic_long_read(&mem_entry[i].max_latency_ms));
		cdev_tevent_add_str(event, mem_config[i].name, databuf);
	}
#endif

	/* Add stats from other modules: task context */
	mutex_lock(&stats_callbacks_lock);
	list_for_each_entry(callback, &stats_callbacks, list) {
		memset(databuf, 0, sizeof(databuf));
		if (callback->get_format_stats)
			callback->get_format_stats(databuf, sizeof(databuf));
		cdev_tevent_add_str(event, callback->module_name, databuf);
	}
	mutex_unlock(&stats_callbacks_lock);

	cdev_tevent_write(event);
	cdev_tevent_destroy(event);

	record_kswapd_cnt = 0;
	record_direct_reclaim_cnt = 0;
	record_slowpath_cost_jiffies = 0;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	clear_stats();
#endif
}

static void timer_callback(struct timer_list *t)
{
	if (config_level == 2)
		mod_timer(&report_timer, jiffies + REPORT_PER_MIN);
	else if (config_level == 1)
		mod_timer(&report_timer, jiffies + REPORT_PER_HOUR);
	else
		mod_timer(&report_timer, jiffies + REPORT_PER_DAY);

	schedule_work(&report_work);
}

int __init mm_event_init(void)
{
	struct kobject *mm_event_kobj;
	int err;

	mm_event_kobj = kobject_create_and_add("mm_event", kernel_kobj);
	if (unlikely(!mm_event_kobj)) {
		pr_err("failed to create mm_event kobject\n");
		return -ENOMEM;
	}

	err = sysfs_create_group(mm_event_kobj, &mm_event_attr_group);
	if (err) {
		pr_err("failed to register mm_event group\n");
		kobject_put(mm_event_kobj);
		return -ENOMEM;
	}

	mm_register_hooks();
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	clear_stats();
#endif

	INIT_WORK(&report_work, do_report);
	timer_setup(&report_timer, timer_callback, 0);

	return 0;
}

void __exit mm_event_exit(void)
{
	mm_unregister_hooks();

#if KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE
	del_timer_sync(&report_timer);
#else
	timer_delete_sync(&report_timer);
#endif
	cancel_work_sync(&report_work);
}
