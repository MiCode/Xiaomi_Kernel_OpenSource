// SPDX-License-Identifier: GPL-2.0
/*
 * Camera Reserve Pool Manager
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * Manages camera PID registration and reserve page pool capacity.
 * Uses reserved_pages mechanism on existing system heap pools[]
 * to protect camera memory from being reclaimed by shrinker.
 */

#include <linux/module.h>
#include <linux/sched.h>
#include <linux/kthread.h>
#include <linux/version.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <uapi/linux/sched/types.h>
#include <trace/hooks/sched.h>

#include "xr_camera_reserve_pool.h"
#include "page_pool.h"
#include "xring_heaps.h"
#include "system_heap.h"

#define CAM_RSV_POOL_ORDER		(0)
#define DYNAMIC_POOL_KTHREAD_NICE_VAL	(10)
#define CAM_RSV_PAGES_MAX		(76800)
#define CAM_RSV_PAGES_DEFAULT		(64000)
#define CAM_RSV_FILL_MARK_DEFAULT	(64000)
#define POOL_LOW_MARK_PERCENT		(40UL)
#define POOL_CONFIG_PARA_NUMS		(5)

/* Reserve capacity default reserve 250M */
static int cam_rsv_pool_enabled;
static atomic_t cam_rsv_pool_pages = ATOMIC_INIT(CAM_RSV_PAGES_DEFAULT);
static atomic_t cam_rsv_pool_refill_mark = ATOMIC_INIT(CAM_RSV_FILL_MARK_DEFAULT);
static atomic_t cam_rsv_pool_low_mark = ATOMIC_INIT(CAM_RSV_FILL_MARK_DEFAULT * POOL_LOW_MARK_PERCENT / 100);

/*
 * pid management
 *
 * The order-0 reserve pool is only used by the camera provider and
 * graphic allocator processes, so pid pool management is no longer needed.
 *   - camera provider: vendor.xring.camera.provider-service
 *   - graphic allocator: android.hardware.graphics.allocator-V2-service
 */
static atomic_t cam_rsv_pool_provider_pid = ATOMIC_INIT(-1);
static atomic_t cam_rsv_pool_allocator_pid = ATOMIC_INIT(-1);

/*
 * scene config
 *
 * FG and BG share the same fill_mark for now. Adjust BG fill_mark to a
 * lower value if background memory pressure becomes a concern.
 */
static atomic_t cam_rsv_pool_scene = ATOMIC_INIT(0);
static const struct camera_scene_config cam_rsv_pool_scene_configs[CAMERA_SCENE_NR] = {
	[CAMERA_FG] = {
		.scene = CAMERA_FG,
		.fill_mark = CAM_RSV_PAGES_MAX,
	},
	[CAMERA_BG] = {
		.scene = CAMERA_BG,
		.fill_mark = CAM_RSV_PAGES_DEFAULT,
	},
};

/* refill thread */
static struct task_struct *cam_rsv_pool_refill_thread;
static atomic_t cam_rsv_pool_refill_pending = ATOMIC_INIT(0);
static DECLARE_WAIT_QUEUE_HEAD(cam_rsv_pool_refill_waitq);

/* statistics */
static atomic_t cam_rsv_pool_alloc_from_pool_count;
static atomic_t cam_rsv_pool_refill_total;
static atomic_t cam_rsv_pool_refill_times;
static atomic_t cam_rsv_pool_refill_last;

enum cam_rsv_pool_debug {
	CAM_RSV_DBG_OFF = 0,	/* disable debug log */
	CAM_RSV_DBG_INFO,	/* normal print */
	CAM_RSV_DBG_REFILL,	/* dump pool on refill */
	CAM_RSV_DBG_PROC,	/* print process alloc info */
	CAM_RSV_DBG_ALLOC,	/* print pool vs buddy alloc */
};
static int cam_rsv_pool_debug_level = CAM_RSV_DBG_INFO;

#define cam_heap_prt(dbg_level, fmt, ...) do { \
	if (cam_rsv_pool_debug_level >= (dbg_level)) \
		xrheap_info(fmt, ##__VA_ARGS__); \
} while (0)

/* sysfs */
static struct kobject *cam_rsv_pool_kobj;

static void cam_rsv_pool_update_marks(int refill_mark)
{
	/*
	 * Write low_mark first, then refill_mark. This ensures that at any
	 * visible intermediate state low_mark <= refill_mark holds, preventing
	 * refill from being incorrectly skipped.
	 */
	atomic_set(&cam_rsv_pool_low_mark, refill_mark * POOL_LOW_MARK_PERCENT / 100);
	atomic_set(&cam_rsv_pool_refill_mark, refill_mark);
	cam_heap_prt(CAM_RSV_DBG_INFO, "current refill mark = %d, low_mark = %d\n",
		atomic_read(&cam_rsv_pool_refill_mark), atomic_read(&cam_rsv_pool_low_mark));
}

/* Refill helpers - operate on pools[] via accessor */
static inline int cam_rsv_pool_get_fill_mark(struct dmabuf_page_pool *pool)
{
	return atomic_read(&cam_rsv_pool_refill_mark) >> pool->order;
}

static inline bool cam_rsv_pool_fill_reached(struct dmabuf_page_pool *pool)
{
	return pool->count[POOL_LOWPAGE] >= cam_rsv_pool_get_fill_mark(pool);
}

static inline int cam_rsv_pool_get_low_mark(struct dmabuf_page_pool *pool)
{
	return atomic_read(&cam_rsv_pool_low_mark) >> pool->order;
}

static inline bool cam_rsv_pool_need_refill(struct dmabuf_page_pool *pool)
{
	return pool->count[POOL_LOWPAGE] < cam_rsv_pool_get_low_mark(pool);
}

static void cam_rsv_pool_do_refill(struct dmabuf_page_pool *pool)
{
	struct page *page;
	gfp_t gfp_refill = (pool->gfp_mask | __GFP_RECLAIM) & ~__GFP_NORETRY;
	int refill_count = 0;

	while (!cam_rsv_pool_fill_reached(pool) &&
	       xring_dmabuf_pool_fill_ok(pool)) {
		if (kthread_should_stop())
			break;
		page = alloc_pages(gfp_refill, pool->order);
		if (!page)
			break;

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
		set_bit(PG_oem_reserved_1, &page->flags.f);
#else
		set_bit(PG_oem_reserved_1, &page->flags);
#endif
		xr_dmabuf_page_pool_free(pool, page);
		refill_count++;
	}
	atomic_inc(&cam_rsv_pool_refill_times);
	atomic_add(refill_count, &cam_rsv_pool_refill_total);
	atomic_set(&cam_rsv_pool_refill_last, refill_count);
}

static void cam_rsv_pool_dump(const char *prefix)
{
	if (cam_rsv_pool_debug_level >= CAM_RSV_DBG_REFILL) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "%s refilling page pools\n", prefix);
		dmabuf_page_pool_dump();
	}
}

static bool cam_rsv_pool_allow_alloc(struct dmabuf_page_pool *pool)
{
	int reserve_pages = atomic_read(&cam_rsv_pool_pages);
	unsigned long base_size = (unsigned long)reserve_pages << PAGE_SHIFT;
	int provider_pid = atomic_read(&cam_rsv_pool_provider_pid);
	int alloc_pid = atomic_read(&cam_rsv_pool_allocator_pid);
	int scene = atomic_read(&cam_rsv_pool_scene);
	unsigned long pool_size = xr_dmabuf_page_pool_get_size(pool);

	if (pool_size > base_size)
		return true;

	if (provider_pid > 0 && current->group_leader->pid == provider_pid)
		return true;

	if (alloc_pid > 0 && current->group_leader->pid == alloc_pid && scene == CAMERA_FG)
		return true;

	cam_heap_prt(CAM_RSV_DBG_PROC, "pid %d(%s) deny, provider %d, alloc %d, scene %d\n",
		current->group_leader->pid, current->group_leader->comm,
		provider_pid, alloc_pid, scene);

	return false;
}

bool cam_rsv_pool_is_valid(struct dmabuf_page_pool *pool)
{
	return pool->order == CAM_RSV_POOL_ORDER && READ_ONCE(cam_rsv_pool_enabled);
}

struct page *cam_rsv_pool_alloc(struct dmabuf_page_pool *pool)
{
	struct page *page = NULL;

	if (WARN_ON(!pool))
		return NULL;

	if (cam_rsv_pool_allow_alloc(pool))
		page = xr_dmabuf_page_pool_alloc_from_pool(pool);

	if (!page) {
		page = xr_dmabuf_page_pool_alloc_from_buddy(pool);
		cam_heap_prt(CAM_RSV_DBG_ALLOC, "pid %d(%s) alloc from buddy, order %u\n",
			current->group_leader->pid, current->group_leader->comm,
			pool->order);
	} else {
		atomic_inc(&cam_rsv_pool_alloc_from_pool_count);
	}

	return page;
}

static struct dmabuf_page_pool *cam_rsv_pool_get_pool(void)
{
	int i, num_orders;

	num_orders = xr_system_pool_get_count();
	for (i = num_orders - 1; i >= 0; i--) {
		struct dmabuf_page_pool *pool = xr_system_pool_get(i);

		if (pool && pool->order == CAM_RSV_POOL_ORDER)
			return pool;
	}
	return NULL;
}

static void cam_rsv_pool_free_pages(void)
{
	struct dmabuf_page_pool *pool = cam_rsv_pool_get_pool();
	struct page *page;
	unsigned long size;
	int freed = 0;

	if (!pool)
		return;

	/* snapshot current pool size, bounded drain against concurrent refill */
	size = xr_dmabuf_page_pool_get_size(pool);
	if (!size)
		return;

	while (freed < (int)(size >> PAGE_SHIFT)) {
		page = xr_dmabuf_page_pool_alloc_from_pool(pool);
		if (!page)
			break;
		xr_dmabuf_page_pool_free_to_buddy(pool, page);
		freed++;
	}

	cam_heap_prt(CAM_RSV_DBG_INFO,
		"camera reserve pool freed %d pages (%luMB) to buddy\n",
		freed, (unsigned long)freed * (1 << pool->order) * PAGE_SIZE / SZ_1M);
}

static int cam_rsv_pool_refill_thread_fn(void *data)
{
	while (!kthread_should_stop()) {
		wait_event_interruptible(cam_rsv_pool_refill_waitq,
			atomic_read(&cam_rsv_pool_refill_pending) || kthread_should_stop());

		if (kthread_should_stop())
			break;

		atomic_set(&cam_rsv_pool_refill_pending, 0);

		if (READ_ONCE(cam_rsv_pool_enabled)) {
			struct dmabuf_page_pool *pool = cam_rsv_pool_get_pool();

			if (pool && cam_rsv_pool_need_refill(pool)) {
				cam_rsv_pool_dump("before");
				cam_rsv_pool_do_refill(pool);
				cam_rsv_pool_dump("after");
				cam_heap_prt(CAM_RSV_DBG_REFILL, "refill page pool order %u\n", pool->order);
			}
		}
	}

	return 0;
}

void cam_rsv_pool_wakeup_refill(void)
{
	struct dmabuf_page_pool *pool;

	if (!READ_ONCE(cam_rsv_pool_enabled))
		return;

	if (IS_ERR_OR_NULL(cam_rsv_pool_refill_thread))
		return;

	pool = cam_rsv_pool_get_pool();
	if (pool && cam_rsv_pool_need_refill(pool)) {
		atomic_set(&cam_rsv_pool_refill_pending, 1);
		wake_up_interruptible(&cam_rsv_pool_refill_waitq);
	}
}

static void cam_rsv_pool_update_size(int pages)
{
	atomic_set(&cam_rsv_pool_pages, pages);
	xr_system_pool_set_reserved_pages(pages, CAM_RSV_POOL_ORDER);

	cam_heap_prt(CAM_RSV_DBG_INFO, "camera reserve: set reserved_pages = %d\n", pages);
}

static int cam_rsv_pool_set_scene(unsigned int scene)
{
	atomic_set(&cam_rsv_pool_scene, scene);
	cam_rsv_pool_update_marks(cam_rsv_pool_scene_configs[scene].fill_mark);
	cam_heap_prt(CAM_RSV_DBG_INFO, "current scene = %d\n", scene);
	return 0;
}

static void cam_rsv_pool_clear_pid_cb(void *unused, struct task_struct *task)
{
	if (WARN_ON(!task))
		return;

	if (!READ_ONCE(cam_rsv_pool_enabled) || !(task->flags & PF_EXITING) ||
	    task->pid != task->tgid)
		return;

	/* clear provider/allocator pid on exit atomically */
	if (atomic_cmpxchg(&cam_rsv_pool_provider_pid, task->pid, -1) == task->pid)
		cam_heap_prt(CAM_RSV_DBG_INFO, "provider pid %d exited, cleared\n", task->pid);

	if (atomic_cmpxchg(&cam_rsv_pool_allocator_pid, task->pid, -1) == task->pid)
		cam_heap_prt(CAM_RSV_DBG_INFO, "allocator pid %d exited, cleared\n", task->pid);
}

static void cam_rsv_pool_set_enabled(int enable)
{
	if (enable == cam_rsv_pool_enabled) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "current enable = new enable = %d, don't update\n", enable);
		return;
	}

	if (enable) {
		/* Configure parameters before making enabled visible */
		cam_rsv_pool_update_size(CAM_RSV_PAGES_DEFAULT);
		cam_rsv_pool_update_marks(CAM_RSV_FILL_MARK_DEFAULT);
		cam_rsv_pool_enabled = 1;
		cam_rsv_pool_wakeup_refill();
		cam_heap_prt(CAM_RSV_DBG_INFO, "camera reserve pool enabled\n");
	} else {
		cam_rsv_pool_enabled = 0;
		cam_rsv_pool_update_size(0);
		cam_rsv_pool_free_pages();
		cam_heap_prt(CAM_RSV_DBG_INFO, "camera reserve pool disabled\n");
	}
}

static ssize_t cam_rsv_pool_pages_show(struct kobject *kobj,
					struct kobj_attribute *attr,
					char *buf)
{
	return sysfs_emit(buf, "%d\n", atomic_read(&cam_rsv_pool_pages));
}

static ssize_t cam_rsv_pool_pages_store(struct kobject *kobj,
					struct kobj_attribute *attr,
					const char *buf, size_t count)
{
	int ret, pages;

	ret = kstrtoint(buf, 10, &pages);
	if (ret < 0)
		return ret;

	if (pages < 0 || pages > CAM_RSV_PAGES_MAX) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "input value is out of range [0, %d]\n",
			CAM_RSV_PAGES_MAX);
		return -EINVAL;
	}

	if (pages > atomic_read(&cam_rsv_pool_refill_mark)) {
		cam_heap_prt(CAM_RSV_DBG_INFO,
			"reserved_pages(%d) must be <= refill_mark(%d)\n",
			pages, atomic_read(&cam_rsv_pool_refill_mark));
		return -EINVAL;
	}

	cam_rsv_pool_update_size(pages);

	return count;
}

static struct kobj_attribute cam_rsv_pool_pages_attr =
	__ATTR(cam_reserved_pages, 0644, cam_rsv_pool_pages_show, cam_rsv_pool_pages_store);

static ssize_t cam_rsv_pool_enable_show(struct kobject *kobj,
			   struct kobj_attribute *attr,
			   char *buf)
{
	return sysfs_emit(buf, "%d\n", cam_rsv_pool_enabled);
}

static ssize_t cam_rsv_pool_enable_store(struct kobject *kobj,
			    struct kobj_attribute *attr,
			    const char *buf, size_t count)
{
	int ret, val;

	ret = kstrtoint(buf, 10, &val);
	if (ret < 0)
		return ret;

	/* enable camera reserve pool & enable page pool reserve */
	page_pool_set_resv_enabled(!!val);
	cam_rsv_pool_set_enabled(!!val);

	return count;
}

static struct kobj_attribute cam_rsv_pool_enable_attr =
	__ATTR(enable, 0644, cam_rsv_pool_enable_show, cam_rsv_pool_enable_store);

static ssize_t cam_rsv_pool_debug_show(struct kobject *kobj,
			  struct kobj_attribute *attr,
			  char *buf)
{
	return sysfs_emit(buf, "%d\n", cam_rsv_pool_debug_level);
}

static ssize_t cam_rsv_pool_debug_store(struct kobject *kobj,
			   struct kobj_attribute *attr,
			   const char *buf, size_t count)
{
	int ret, level;

	ret = kstrtoint(buf, 10, &level);
	if (ret < 0)
		return ret;

	if (level < CAM_RSV_DBG_OFF || level > CAM_RSV_DBG_ALLOC)
		return -EINVAL;

	cam_rsv_pool_debug_level = level;

	return count;
}

static struct kobj_attribute cam_rsv_pool_debug_attr =
	__ATTR(debug, 0644, cam_rsv_pool_debug_show, cam_rsv_pool_debug_store);

/*
 * Stub sysfs node for cross-platform compatibility.
 * Kept to align with other platforms, but not actually implemented.
 */
static ssize_t cam_rsv_pool_pid_show(struct kobject *kobj,
			struct kobj_attribute *attr,
			char *buf)
{
	return sysfs_emit(buf, "\n");
}

/*
 * Stub for cross-platform compatibility, no-op on write.
 * Could be changed to 0444 (read-only) in the future.
 */
static ssize_t cam_rsv_pool_pid_store(struct kobject *kobj,
			 struct kobj_attribute *attr,
			 const char *buf, size_t count)
{
	return count;
}

static struct kobj_attribute cam_rsv_pool_pid_attr =
	__ATTR(pid, 0644, cam_rsv_pool_pid_show, cam_rsv_pool_pid_store);

static ssize_t cam_provider_pid_show(struct kobject *kobj,
				     struct kobj_attribute *attr,
				     char *buf)
{
	return sysfs_emit(buf, "%d\n", atomic_read(&cam_rsv_pool_provider_pid));
}

static ssize_t cam_provider_pid_store(struct kobject *kobj,
				      struct kobj_attribute *attr,
				      const char *buf, size_t count)
{
	struct task_struct *task;
	int ret, pid;

	ret = kstrtoint(buf, 10, &pid);
	if (ret < 0)
		return ret;

	if (pid <= 0) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "invalid cam_provider_pid %d\n", pid);
		return -EINVAL;
	}

	rcu_read_lock();
	task = find_task_by_vpid(pid);
	if (!task) {
		rcu_read_unlock();
		cam_heap_prt(CAM_RSV_DBG_INFO, "cam_provider_pid %d: process not found\n", pid);
		return -ESRCH;
	}
	get_task_struct(task);
	rcu_read_unlock();

	atomic_set(&cam_rsv_pool_provider_pid, pid);
	cam_heap_prt(CAM_RSV_DBG_INFO, "set cam_provider_pid -> %d (%s)\n", pid, task->comm);
	put_task_struct(task);

	return count;
}

static struct kobj_attribute cam_provider_pid_attr =
	__ATTR(cam_provider_pid, 0644, cam_provider_pid_show, cam_provider_pid_store);

static ssize_t allocator_pid_show(struct kobject *kobj,
				  struct kobj_attribute *attr,
				  char *buf)
{
	return sysfs_emit(buf, "%d\n", atomic_read(&cam_rsv_pool_allocator_pid));
}

static ssize_t allocator_pid_store(struct kobject *kobj,
				   struct kobj_attribute *attr,
				   const char *buf, size_t count)
{
	struct task_struct *task;
	int ret, pid;

	ret = kstrtoint(buf, 10, &pid);
	if (ret < 0)
		return ret;

	if (pid <= 0) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "invalid allocator_pid %d\n", pid);
		return -EINVAL;
	}

	rcu_read_lock();
	task = find_task_by_vpid(pid);
	if (!task) {
		rcu_read_unlock();
		cam_heap_prt(CAM_RSV_DBG_INFO, "allocator_pid %d: process not found\n", pid);
		return -ESRCH;
	}
	get_task_struct(task);
	rcu_read_unlock();

	atomic_set(&cam_rsv_pool_allocator_pid, pid);
	cam_heap_prt(CAM_RSV_DBG_INFO, "set allocator_pid -> %d (%s)\n", pid, task->comm);
	put_task_struct(task);

	return count;
}

static struct kobj_attribute allocator_pid_attr =
	__ATTR(allocator_pid, 0644, allocator_pid_show, allocator_pid_store);

static ssize_t cam_rsv_pool_scene_show(struct kobject *kobj,
			  struct kobj_attribute *attr,
			  char *buf)
{
	return sysfs_emit(buf, "%d\n", atomic_read(&cam_rsv_pool_scene));
}

static ssize_t cam_rsv_pool_scene_store(struct kobject *kobj,
			   struct kobj_attribute *attr,
			   const char *buf, size_t count)
{
	int ret;
	unsigned int scene_val;

	ret = kstrtouint(buf, 10, &scene_val);
	if (ret < 0)
		return ret;

	if (scene_val < CAMERA_FG || scene_val >= CAMERA_SCENE_NR) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "input invalid val\n");
		return -EINVAL;
	}

	cam_rsv_pool_set_scene(scene_val);

	return count;
}

static struct kobj_attribute cam_rsv_pool_scene_attr =
	__ATTR(scene, 0644, cam_rsv_pool_scene_show, cam_rsv_pool_scene_store);

static ssize_t cam_rsv_pool_config_show(struct kobject *kobj,
				 struct kobj_attribute *attr,
				 char *buf)
{
	struct dmabuf_page_pool *pool = cam_rsv_pool_get_pool();
	int pool_count = pool ? (pool->count[POOL_LOWPAGE] << pool->order) : 0;

	return sysfs_emit(buf,
		"source_pool_free_order[0 0 0]\n"
		"reserve_pool_used_order[0 0 %d]\n"
		"reserve_pool_free_order[0 0 %d]\n"
		"reserve_pool_reserve_order[0 0 %d]\n"
		"reserve_pool_refill_count[0 0 %d]\n"
		"reserve_pool_refill_account[0 0 %d]\n"
		"reserve_pool_refill_last_amount[0 0 %d]\n"
		"reserve_slowpath[%d]\n"
		"reserve_long_slowpath[%d]\n"
		"slowpath[%d]\n"
		"pool_service_time[%d]\n"
		"pool_start_service_alloc_time[%d]\n"
		"used_reserve_pool[%d]\n",
		atomic_read(&cam_rsv_pool_alloc_from_pool_count),
		pool_count,
		atomic_read(&cam_rsv_pool_refill_mark),
		atomic_read(&cam_rsv_pool_refill_times),
		atomic_read(&cam_rsv_pool_refill_total),
		atomic_read(&cam_rsv_pool_refill_last),
		0,
		0,
		0,
		0,
		0,
		cam_rsv_pool_enabled);
}

static ssize_t cam_rsv_pool_config_store(struct kobject *kobj,
				  struct kobj_attribute *attr,
				  const char *buf, size_t count)
{
	int param1, param2, refill_mark, param4, param5;
	int ret;

	ret = sscanf(buf, "%d %d %d %d %d", &param1, &param2, &refill_mark, &param4, &param5);
	if (ret != POOL_CONFIG_PARA_NUMS) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "cam_rsv_pool: Invalid config format, expected 5 integers\n");
		return -EINVAL;
	}

	if (refill_mark <= 0 || refill_mark >= CAM_RSV_PAGES_MAX) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "cam_rsv_pool: refill_mark must be > 0 and < %d, got %d\n",
			CAM_RSV_PAGES_MAX, refill_mark);
		return -EINVAL;
	}

	cam_rsv_pool_update_marks(refill_mark);

	return count;
}

static struct kobj_attribute cam_rsv_pool_config_attr =
	__ATTR(config, 0644, cam_rsv_pool_config_show, cam_rsv_pool_config_store);

static struct attribute *cam_rsv_pool_attrs[] = {
	&cam_rsv_pool_pages_attr.attr,
	&cam_rsv_pool_enable_attr.attr,
	&cam_rsv_pool_debug_attr.attr,
	&cam_rsv_pool_pid_attr.attr,
	&cam_provider_pid_attr.attr,
	&allocator_pid_attr.attr,
	&cam_rsv_pool_scene_attr.attr,
	&cam_rsv_pool_config_attr.attr,
	NULL,
};

static const struct attribute_group cam_rsv_pool_attr_group = {
	.attrs = cam_rsv_pool_attrs,
};

static int cam_rsv_pool_sysfs_init(void)
{
	int ret;

	cam_rsv_pool_kobj = kobject_create_and_add("reserve_pool", kernel_kobj);
	if (!cam_rsv_pool_kobj) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to create reserve_pool kobject\n");
		return -ENOMEM;
	}

	ret = sysfs_create_group(cam_rsv_pool_kobj, &cam_rsv_pool_attr_group);
	if (ret) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to create reserve_pool sysfs attrs: %d\n", ret);
		kobject_put(cam_rsv_pool_kobj);
		return ret;
	}

	cam_heap_prt(CAM_RSV_DBG_INFO, "reserve_pool sysfs initialized at /sys/kernel/reserve_pool\n");
	return 0;
}

static void cam_rsv_pool_sysfs_exit(void)
{
	if (cam_rsv_pool_kobj) {
		sysfs_remove_group(cam_rsv_pool_kobj, &cam_rsv_pool_attr_group);
		kobject_put(cam_rsv_pool_kobj);
		cam_rsv_pool_kobj = NULL;
	}
}

/**
 * cam_rsv_pool_init() - Initialize camera reserve page pool
 *
 * Creates refill kthread, sysfs interface, and registers trace hook.
 *
 * Return: 0 on success, negative errno on failure.
 */
int cam_rsv_pool_init(void)
{
	struct sched_attr attr = { .sched_nice = DYNAMIC_POOL_KTHREAD_NICE_VAL };
	int ret;

	cam_rsv_pool_refill_thread = kthread_run(cam_rsv_pool_refill_thread_fn,
			NULL, "cam-res-pool-refill-thread");
	if (IS_ERR(cam_rsv_pool_refill_thread)) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to create cam-res-pool-refill-thread: %ld\n",
			PTR_ERR(cam_rsv_pool_refill_thread));
		return PTR_ERR(cam_rsv_pool_refill_thread);
	}

	ret = sched_setattr(cam_rsv_pool_refill_thread, &attr);
	if (ret) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to setattr for cam-res-pool-refill-thread: %d\n", ret);
		goto stop_thread;
	}

	/* Initialize sysfs interface */
	ret = cam_rsv_pool_sysfs_init();
	if (ret) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to initialize sysfs interface: %d\n", ret);
		goto stop_thread;
	}

	ret = register_trace_android_vh_free_task(cam_rsv_pool_clear_pid_cb, NULL);
	if (ret) {
		cam_heap_prt(CAM_RSV_DBG_INFO, "failed to register trace_android_vh_free_task\n");
		goto sysfs_exit;
	}

	cam_heap_prt(CAM_RSV_DBG_INFO, "camera reserve pool initialized, base_size=%ldMB\n",
			(long)atomic_read(&cam_rsv_pool_pages) * PAGE_SIZE / SZ_1M);
	return 0;

sysfs_exit:
	cam_rsv_pool_sysfs_exit();
stop_thread:
	kthread_stop(cam_rsv_pool_refill_thread);
	return ret;
}
EXPORT_SYMBOL_GPL(cam_rsv_pool_init);

/**
 * cam_rsv_pool_exit() - Teardown camera reserve page pool
 *
 * Stops refill kthread, cleans up sysfs and trace hook.
 */
void cam_rsv_pool_exit(void)
{
	cam_rsv_pool_set_enabled(0);
	if (cam_rsv_pool_refill_thread) {
		kthread_stop(cam_rsv_pool_refill_thread);
		cam_rsv_pool_refill_thread = NULL;
	}
	page_pool_set_resv_enabled(0);

	/* Cleanup sysfs interface */
	cam_rsv_pool_sysfs_exit();
	unregister_trace_android_vh_free_task(cam_rsv_pool_clear_pid_cb, NULL);

	cam_heap_prt(CAM_RSV_DBG_INFO, "camera reserve pool exited\n");
}
EXPORT_SYMBOL_GPL(cam_rsv_pool_exit);

MODULE_LICENSE("GPL v2");
