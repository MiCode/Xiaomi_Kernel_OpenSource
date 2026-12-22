// SPDX-License-Identifier: GPL-2.0
/*
 * X-Ring Fault-Ahead Feature.
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/gfp.h>
#include <linux/minmax.h>
#include <linux/mm_types.h>
#include <asm-generic/pgalloc.h>
#include <trace/hooks/mm.h>

#include "fault_ahead.h"

int fa_log_level = 1;
module_param_named(fa_debug_level, fa_log_level, int, 0644);
unsigned int fault_ahead_pages = 128; // default number of fault ahead pages
module_param_named(fa_nr_pages, fault_ahead_pages, uint, 0644);
unsigned int target_pid;
module_param_named(fa_target_pid, target_pid, uint, 0644);
bool fa_enable;
module_param_named(fa_enable, fa_enable, bool, 0644);

struct fault_range_t {
	pgoff_t start_pgoff;
	pgoff_t end_pgoff;
};

#define FAULT_RANGES_MAX_LEN 32
static struct fault_range_t g_fault_ranges[FAULT_RANGES_MAX_LEN];

static bool should_fault_ahead(void)
{
	if (!fa_enable)
		return false;

	return (target_pid != 0 && current->pid == target_pid);
}

// TODO: This interface implementation is provided by xiaomi-module.
static int fault_ahead_update_fault_ranges(struct vm_fault *vmf,
					pgoff_t from_pgoff,
					pgoff_t to_pgoff,
					struct fault_range_t *fault_ranges)
{
	// DEMO: Return the range of input params.
	fault_ranges[0].start_pgoff = from_pgoff;
	fault_ranges[0].end_pgoff = to_pgoff;

	return 1;
}

static void do_fault_ahead(void *data, struct vm_fault *vmf, bool *should_around)
{
	pgoff_t nr_pages = READ_ONCE(fault_ahead_pages);
	pgoff_t pte_off = pte_index(vmf->address);
	/* The page offset of vmf->address within the VMA. */
	pgoff_t vma_off = vmf->pgoff - vmf->vma->vm_pgoff;
	pgoff_t from_pte, to_pte;
	pgoff_t from_pgoff, to_pgoff;
	vm_fault_t ret;
	int range_count, i;

	if (!should_fault_ahead())
		return;
	*should_around = false;

	if (pmd_none(*vmf->pmd)) {
		fa_print(FA_LOG_DEBUG, "pmd_none return!\n");
		return;
	}

	/* The PTE offset of the start address, clamped to the VMA. */
	from_pte = max(ALIGN_DOWN(pte_off, nr_pages),
		       pte_off - min(pte_off, vma_off));

	/* The PTE offset of the end address, clamped to the VMA and PTE. */
	to_pte = min3(from_pte + nr_pages, (pgoff_t)PTRS_PER_PTE,
		      pte_off + vma_pages(vmf->vma) - vma_off) - 1;

	from_pgoff = vmf->pgoff + from_pte - pte_off;
	to_pgoff = vmf->pgoff + to_pte - pte_off;
	fa_print(FA_LOG_DEBUG, "target pgoff range:[%lu:%lu]\n", from_pgoff, to_pgoff);

	range_count = fault_ahead_update_fault_ranges(
		vmf, from_pgoff, to_pgoff, g_fault_ranges);
	if (!range_count)
		return;

	rcu_read_lock();
	for (i = 0; i < range_count; i++) {
		ret = vmf->vma->vm_ops->map_pages(vmf,
				g_fault_ranges[i].start_pgoff,
				g_fault_ranges[i].end_pgoff);

		if (ret) {
			fa_print(FA_LOG_DEBUG, "map_pages failed, ret:%d\n", ret);
			continue;
		}
	}
	rcu_read_unlock();
}

static void fa_unregister_hooks(void)
{
	unregister_trace_android_vh_should_fault_around(do_fault_ahead, NULL);
}

static int fa_register_hooks(void)
{
	int ret;

	ret = register_trace_android_vh_should_fault_around(do_fault_ahead, NULL);
	if (ret) {
		fa_print(FA_LOG_ERR,
			"register hook vh_should_fault_around failed!\n");
		goto err;
	}
	fa_print(FA_LOG_INFO,
			"register hook vh_should_fault_around success!\n");

	return 0;
err:
	fa_unregister_hooks();
	return ret;
}

int __init fault_ahead_init(void)
{
	int ret;

	ret  = fa_register_hooks();
	if (ret)
		return ret;

	return 0;
}

void __exit fault_ahead_exit(void)
{
	fa_unregister_hooks();
}
