// SPDX-License-Identifier: GPL-2.0
#include <linux/mm.h>
#include <linux/cma.h>
#include <linux/stackdepot.h>
#include <linux/stacktrace.h>
#include <linux/list_sort.h>
#include <linux/debugfs.h>
#include <linux/delay.h>
#include <linux/version.h>
#include <trace/events/cma.h>

#include "../mm/cma.h"
#include "../mm/internal.h"
#include "../mem_adapter/xring_mem_adapter.h"
#include "memory_track.h"

#define CMA_IGNORED_ENTRY_NUM			5
#define CMA_STACK_ENTRY_NUMS			8
#define SHOW_CMA_ALLOC_STACK_NUM		5
#define CMA_SUMMARY_HASH_BITS			6
#define CMA_SUMMARY_HASH_SIZE			(1 << CMA_SUMMARY_HASH_BITS)

struct cma_stackinfo {
	char name[CMA_MAX_NAME];
	unsigned long start; // pfn start
	unsigned long end; // pfn end
	depot_stack_handle_t handle;
	struct list_head list;
};

struct cma_stackinfo_snapshot {
	unsigned long start;
	unsigned long end;
	depot_stack_handle_t handle;
	struct list_head list;
};
struct cma_stack_summary {
	depot_stack_handle_t handle;
	unsigned long size;
	unsigned long times;
	struct list_head list;
	struct hlist_node hnode;
};

static int cma_show_backtrace;
static int cma_region_count;
static unsigned long cma_warn_limit_permillage = 850;
static struct cma *cma_regions[MAX_CMA_AREAS];
static struct dentry *cma_debugfs_root;
static LIST_HEAD(cmainfolist);
static spinlock_t cma_lock;

static int get_cma_regions(struct cma *cma, void *data)
{
	cma_regions[cma_region_count++] = cma;
	return 0;
}

static int get_target_index(char *name)
{
	int i;

	for (i = 0; i < cma_region_count; i++)
		if (!strcmp(cma_regions[i]->name, name))
			return i;
	return i;
}

static depot_stack_handle_t get_track_stack_handle(void)
{
	depot_stack_handle_t handle;
	unsigned long entries[CMA_STACK_ENTRY_NUMS];
	unsigned int nr_entries;
	int i;

	nr_entries = stack_trace_save(entries, ARRAY_SIZE(entries), CMA_IGNORED_ENTRY_NUM);
	if (unlikely(cma_show_backtrace)) {
		for (i = 0; i < nr_entries; i++)
			xrmem_info("        %pS\n", (void *)entries[i]);
	}
	handle = stack_depot_save(entries, nr_entries, GFP_NOWAIT);

	return handle;
}

static int cmalist_compare(
	void *priv,
	const struct list_head *a,
	const struct list_head *b)
{
	struct cma_stack_summary *ra;
	struct cma_stack_summary *rb;

	ra = container_of(a, struct cma_stack_summary, list);
	rb = container_of(b, struct cma_stack_summary, list);

	if (ra->size > rb->size)
		return -1;
	else if (ra->size < rb->size)
		return 1;
	else
		return 0;
}

#if KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE
static bool show_brief(char *name, unsigned long pfn, unsigned long count)
{
	int cma_index;
	unsigned long used, bitmap_maxno;

	cma_index = get_target_index(name);
	if (cma_index == cma_region_count)
		return false;

	bitmap_maxno = cma_bitmap_maxno(cma_regions[cma_index]);
	used = bitmap_weight(cma_regions[cma_index]->bitmap, (int)bitmap_maxno);

	xrmem_info("%s valid_pfn=[%lu-%lu] count:%lu used:%lu req:%lu lasttry-pfn:0x%lx\n",
		name, cma_regions[cma_index]->base_pfn,
		cma_regions[cma_index]->base_pfn + cma_regions[cma_index]->count - 1,
		cma_regions[cma_index]->count, used, count, pfn);

	if (used > cma_warn_limit_permillage * (cma_regions[cma_index]->count >> 10))
		return true;

	return false;
}
#else
static bool show_brief(char *name, unsigned long pfn, unsigned long count)
{
	int cma_index, r;
	unsigned long used;
	unsigned long flags;

	cma_index = get_target_index(name);
	if (cma_index == cma_region_count)
		return false;

	spin_lock_irqsave(&cma_regions[cma_index]->lock, flags);
	used = cma_regions[cma_index]->count - cma_regions[cma_index]->available_count;
	spin_unlock_irqrestore(&cma_regions[cma_index]->lock, flags);

	for (r = 0; r < cma_regions[cma_index]->nranges; r++)
		xrmem_info("%s cma mem ranges[%d] valid_pfn=[%lu-%lu].\n",
			name, r, cma_regions[cma_index]->ranges[r].base_pfn,
			cma_regions[cma_index]->ranges[r].base_pfn + cma_regions[cma_index]->ranges[r].count - 1);

	xrmem_info("%s count:%lu used:%lu req:%lu lasttry-pfn:0x%lx\n",
			name, cma_regions[cma_index]->count, used, count, pfn);

	if (used > cma_warn_limit_permillage * (cma_regions[cma_index]->count >> 10))
		return true;

	return false;
}
#endif

static void show_cma_pages(const char *name, unsigned long pfn, unsigned long count)
{
}

static void record_info(depot_stack_handle_t handle, unsigned long start,
			unsigned long end, struct list_head *summary_list,
			struct hlist_head *hash_table)
{
	u32 hash_val = hash_32((u32)handle, CMA_SUMMARY_HASH_BITS);
	struct cma_stack_summary *pos;

	hlist_for_each_entry(pos, &hash_table[hash_val], hnode) {
		if (pos->handle == handle) {
			pos->size += end - start + 1;
			pos->times++;
			return;
		}
	}

	pos = kmalloc(sizeof(*pos), GFP_ATOMIC);
	if (!pos)
		return;
	pos->handle = handle;
	pos->size = end - start + 1;
	pos->times = 1;
	INIT_LIST_HEAD(&pos->list);
	list_add_tail(&pos->list, summary_list);
	hlist_add_head(&pos->hnode, &hash_table[hash_val]);
}

static void show_info(struct cma_stack_summary *pos)
{
	xrmem_info("handle:0x%lx total size:%lu times:%lu\n",
		(long)pos->handle, pos->size, pos->times);
	if (pos->handle) {
		unsigned long *entries;
		unsigned int nr_entries, i;

		nr_entries = stack_depot_fetch(pos->handle, &entries);
		for (i = 0; i < nr_entries; i++)
			xrmem_info("        %pS\n", (void *)entries[i]);
	}
}

/**
 * show_stackinfos - Display CMA allocation statistics for a specific region
 * @name: CMA region name
 * @pfn: Page frame number (for debugging)
 * @count: Allocation count (for debugging)
 *
 * This function uses a "snapshot" pattern to safely display CMA allocation
 * statistics without holding the global lock for extended periods:
 * 1. Hold cma_lock briefly to create snapshots of matching allocations
 * 2. Process snapshots on private lists without locks
 * 3. Display aggregated statistics and clean up
 */

static void show_stackinfos(char *name, unsigned long pfn, unsigned long count)
{
	struct cma_stackinfo *c = NULL;
	struct cma_stackinfo_snapshot *snap = NULL, *snap_n = NULL;
	struct cma_stack_summary *pos = NULL, *next = NULL;
	unsigned long flags;
	LIST_HEAD(snap_list);
	LIST_HEAD(record_list);
	struct hlist_head hash_table[CMA_SUMMARY_HASH_SIZE];
	int bucket, i = 0;
	ktime_t start, end;

	if (!name)
		return;

	// copy cmainfolist to snap_list
	start = ktime_get();
	spin_lock_irqsave(&cma_lock, flags);
	list_for_each_entry(c, &cmainfolist, list) {
		if (!strcmp(name, c->name)) {
			snap = kmalloc(sizeof(struct cma_stackinfo_snapshot), GFP_ATOMIC);
			if (!snap)
				continue;
			snap->start = c->start;
			snap->end = c->end;
			snap->handle = c->handle;
			INIT_LIST_HEAD(&snap->list);
			list_add_tail(&snap->list, &snap_list);
		}
	}
	spin_unlock_irqrestore(&cma_lock, flags);
	end = ktime_get();
	xrmem_debug("copy cmainfolist to snap_list time:%lld ns\n", ktime_us_delta(end, start));

	// summarize snap_list to record_list
	for (bucket = 0; bucket < CMA_SUMMARY_HASH_SIZE; bucket++)
		INIT_HLIST_HEAD(&hash_table[bucket]);

	list_for_each_entry_safe(snap, snap_n, &snap_list, list) {
		record_info(snap->handle, snap->start, snap->end, &record_list, hash_table);
		list_del(&snap->list);
		kfree(snap);
	}

	// show record_list
	list_sort(NULL, &record_list, cmalist_compare);
	list_for_each_entry_safe(pos, next, &record_list, list) {
		// show top or show all when manual trigger
		if (i < SHOW_CMA_ALLOC_STACK_NUM || (pfn == 0 && count == 0))
			show_info(pos);
		list_del(&pos->list);
		kfree(pos);
		i++;
	}
}

static void show_stackinfos_ratelimit(char *name, unsigned long pfn, unsigned long count, int errorno)
{
	bool show_stackinfo = false;
	static DEFINE_RATELIMIT_STATE(ratelimit, 30 * HZ, 1);

	show_stackinfo = show_brief(name, pfn, count);
	if (!__ratelimit(&ratelimit))
		return;

	if (errorno == -ENOMEM || show_stackinfo)
		show_stackinfos(name, pfn, count);
	if (errorno == -EBUSY)
		show_cma_pages(name, pfn, count);
}

static void add_cma_stackinfo(const char *name, unsigned long pfn, unsigned long count)
{
	struct cma_stackinfo *cma_info = NULL;
	unsigned long flags;

	cma_info = kzalloc(sizeof(*cma_info), GFP_ATOMIC);
	if (!cma_info)
		return;
	strscpy(cma_info->name, name, CMA_MAX_NAME);
	cma_info->start = pfn;
	cma_info->end = pfn + count - 1;
	cma_info->handle = get_track_stack_handle();
	INIT_LIST_HEAD(&cma_info->list);
	spin_lock_irqsave(&cma_lock, flags);
	list_add(&cma_info->list, &cmainfolist);
	spin_unlock_irqrestore(&cma_lock, flags);
	if (unlikely(cma_show_backtrace))
		xrmem_info("%s [%lu-%lu] add\n", name, cma_info->start, cma_info->end);
}

static void __check_and_del(const char *name, unsigned long start, unsigned long end)
{
	struct cma_stackinfo *c, *next;

	if (unlikely(cma_show_backtrace)) {
		get_track_stack_handle();
		xrmem_info("%s [%lu-%lu] del\n", name, start, end);
	}
	list_for_each_entry_safe(c, next, &cmainfolist, list) {
		if (strcmp(name, c->name))
			continue;
		if (start == c->start && end == c->end) {
			list_del(&c->list);
			kfree(c);
			return;
		}
		if (c->start <= end && c->end >= start) {
			if (unlikely(cma_show_backtrace))
				xrmem_info("[%lu-%lu] overlaps existed [%lu, %lu]\n", start, end, c->start, c->end);
			list_del(&c->list);
			kfree(c);
			return;
		}
	}
}

static void check_and_del(const char *name, unsigned long start, unsigned long end)
{
	unsigned long flags;

	spin_lock_irqsave(&cma_lock, flags);
	__check_and_del(name, start, end);
	spin_unlock_irqrestore(&cma_lock, flags);
}

static void vh_cma_alloc(void *data, const char *name, unsigned long pfn, const struct page *page,
		unsigned long count, unsigned int align, int errorno)
{
	if (likely(!errorno))
		add_cma_stackinfo(name, pfn, count);
	else {
		xrmem_info("detect cma_alloc fail, ret=%d\n", errorno);
		if (fatal_signal_pending(current))
			return;

		show_stackinfos_ratelimit((char *)name, pfn, count, errorno);
	}
}

static void vh_cma_release(void *data, const char *name, unsigned long pfn, const struct page *page,
		unsigned long count)
{
	check_and_del(name, pfn, pfn + count - 1);
}

static int cma_show_get(void *data, u64 *val)
{
	char *name = data;

	show_brief(name, 0, 0);
	show_stackinfos(name, 0, 0);
	*val = 0;

	return 0;
}
DEFINE_DEBUGFS_ATTRIBUTE(cma_show_fops, cma_show_get, NULL, "%llu\n");

static void xring_cma_debugfs_add_one(void *name, struct dentry *root_dentry)
{
	struct dentry *tmp;

	tmp = debugfs_create_dir(name, root_dentry);
	debugfs_create_file("show", 0444, tmp, name, &cma_show_fops);
}

static void cma_debugfs_init(void)
{
	int i;

	cma_debugfs_root = debugfs_create_dir("xring_cma", NULL);

	for (i = 0; i < cma_region_count; i++)
		xring_cma_debugfs_add_one(&cma_regions[i]->name, cma_debugfs_root);
}

static void cma_debugfs_exit(void)
{
	debugfs_remove_recursive(cma_debugfs_root);
}

int cma_track_init(void)
{
	int ret = 0;

	spin_lock_init(&cma_lock);
	cma_for_each_area(get_cma_regions, NULL);
	ret |= register_trace_cma_alloc_finish(vh_cma_alloc, NULL);
	ret |= register_trace_cma_release(vh_cma_release, NULL);
	cma_debugfs_init();
	return ret;
}

void cma_track_exit(void)
{
	struct cma_stackinfo *c, *next;
	unsigned long flags;

	cma_debugfs_exit();
	unregister_trace_cma_release(vh_cma_release, NULL);
	unregister_trace_cma_alloc_finish(vh_cma_alloc, NULL);
	tracepoint_synchronize_unregister();

	spin_lock_irqsave(&cma_lock, flags);
	list_for_each_entry_safe(c, next, &cmainfolist, list) {
		list_del(&c->list);
		kfree(c);
	}
	spin_unlock_irqrestore(&cma_lock, flags);
}

module_param(cma_show_backtrace, int, 0644);
module_param(cma_warn_limit_permillage, ulong, 0644);
