// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/mm.h>
#include <trace/hooks/mm.h>
#include <linux/version.h>
#include "soc/xring/xring_mem_adapter.h"

#include "xring_mem_adapter.h"

#ifdef CONFIG_CMA
/*
 * Prevent specific user-space processes (e.g. fio) from allocating
 * anonymous pages from CMA regions.  Pages that end up in CMA and are
 * then GUP-pinned become un-migratable and block CMA allocations for
 * devices such as the camera ISP.
 *
 * This hook fires in gfp_to_alloc_flags_cma() before ALLOC_CMA is set.
 */
static void vh_calc_alloc_flags(void *data, gfp_t gfp_mask,
				unsigned int *alloc_flags, bool *bypass)
{
	if (!(gfp_mask & __GFP_CMA))
		return;

	if (strncmp(current->comm, "fio", sizeof("fio")) != 0)
		return;

	*bypass = true;
}
#endif

#ifdef CONFIG_CMA
static void vh_customize_swapin_gfp_mask(void *data, struct vm_fault *vmf,
					   gfp_t *gfp_mask)
{
	*gfp_mask &= ~__GFP_CMA;
}
#endif

static void vh_customize_alloc_gfp(void *data, gfp_t *alloc_gfp, unsigned int order)
{
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0)
	if ((*alloc_gfp & __GFP_MOVABLE) &&
		order <= PAGE_ALLOC_COSTLY_ORDER)
		*alloc_gfp |= __GFP_CMA;
#endif
}

int __init xr_mem_adapter_init(void)
{
	int ret;

	ret = mm_syms_init();
	if (ret < 0) {
		xrmem_err("mm_syms_init failed, ret %d.\n", ret);
		return ret;
	}

	ret = register_trace_android_vh_customize_alloc_gfp(vh_customize_alloc_gfp, NULL);
	if (ret < 0) {
		xrmem_err("vh_customize_alloc_gfp register fail, ret %d.\n", ret);
		return ret;
	}

#ifdef CONFIG_CMA
	ret = register_trace_android_vh_calc_alloc_flags(vh_calc_alloc_flags, NULL);
	if (ret < 0) {
		xrmem_err("vh_calc_alloc_flags register fail, ret %d.\n", ret);
		unregister_trace_android_vh_customize_alloc_gfp(vh_customize_alloc_gfp, NULL);
		return ret;
	}

	ret = register_trace_android_vh_customize_swapin_gfp_mask(vh_customize_swapin_gfp_mask, NULL);
	if (ret < 0) {
		xrmem_err("vh_customize_swapin_gfp_mask register fail, ret %d.\n", ret);
		unregister_trace_android_vh_calc_alloc_flags(vh_calc_alloc_flags, NULL);
		unregister_trace_android_vh_customize_alloc_gfp(vh_customize_alloc_gfp, NULL);
		return ret;
	}
#endif

	return ret;
}

void __exit xr_mem_adapter_exit(void)
{
#ifdef CONFIG_CMA
	unregister_trace_android_vh_customize_swapin_gfp_mask(vh_customize_swapin_gfp_mask, NULL);
	unregister_trace_android_vh_calc_alloc_flags(vh_calc_alloc_flags, NULL);
#endif
	unregister_trace_android_vh_customize_alloc_gfp(vh_customize_alloc_gfp, NULL);
	mm_symbs_exit();
}
