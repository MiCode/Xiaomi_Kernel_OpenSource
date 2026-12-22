// SPDX-License-Identifier: GPL-2.0

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/mman.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/ratelimit.h>
#include <trace/hooks/mm.h>

#include "../meminfo/meminfo.h"
#include "mmap_track.h"

#define MAX_MAP_COUNT (DEFAULT_MAX_MAP_COUNT / 4)
#define MIN_MAP_COUNT (0)

static int max_map_count_get(char *buffer, const struct kernel_param *kp)
{
	return param_get_uint(buffer, kp);
}

static int max_map_count_set(const char *val, const struct kernel_param *kp)
{
	return param_set_uint_minmax(val, kp, MIN_MAP_COUNT, MAX_MAP_COUNT);
}

struct kernel_param_ops max_map_count_param_ops = {
	.set = max_map_count_set,
	.get = max_map_count_get,
};

static unsigned int max_map_count_limit = (DEFAULT_MAX_MAP_COUNT / 4);
module_param_cb(max_map_count_limit, &max_map_count_param_ops, &max_map_count_limit, 0644);

/* Concurrency is guaranteed by do_mmap as long as its caller holds the mmap_lock */
static void vh_do_mmap_map_count(void *data, struct file *file, unsigned long addr,
				unsigned long len, unsigned long prot,
				unsigned long flags)
{
	struct task_struct *task = current;
	struct mm_struct *mm = task->mm;
	char comm[TASK_COMM_LEN] = {0};
	static DEFINE_RATELIMIT_STATE(map_count_limit, 60 * HZ, 1);

	if (!mm || mm->map_count < max_map_count_limit)
		return;

	if (!__ratelimit(&map_count_limit))
		return;

	get_task_comm(comm, task);

	xrmeminfo_warn("[VH_MMAP_HOOK] Process Info:\n");
	xrmeminfo_warn("  PID: %d, TGID: %d, Name: %s, Map Count: %d\n",
			task->pid, task->tgid, comm, mm->map_count);
}

int mmap_track_init(void)
{
	int ret = 0;

	ret = register_trace_android_vh_do_mmap_map_count(vh_do_mmap_map_count, NULL);
	if (ret)
		xrmeminfo_info("mmap_hook: Module loaded error.\n");
	else
		xrmeminfo_info("mmap_hook: Module loaded, registering handler.\n");

	return 0;
}

void mmap_track_exit(void)
{
	unregister_trace_android_vh_do_mmap_map_count(vh_do_mmap_map_count, NULL);
}
