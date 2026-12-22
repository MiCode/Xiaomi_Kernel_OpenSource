// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: xring flush cache
 */

#include "mdr_print.h"

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/mm.h>
#include <linux/arm-smccc.h>
#include <linux/libnvdimm.h>

/* platform include */
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/common/smc_id/bl31_smc_id.h"

/* public include */
#include "soc/xring/logbuf.h"

/* internel include */
#include "mdr_flush_cache.h"

static mdr_slc_flush_func_t mdr_slc_flush_func;

/*
 * The followning note is from "Arm ®  Architecture Reference Manual"
 * ------------------------------------------------------------------------------------
 * Because the set/way instructions operate only locally, there is no guarantee of the
 * atomicity of cache maintenance between different PEs, even if those different PEs
 * are each executing the same cache maintenance instructions at the same time.
 * Because any cacheable line can be allocated into the cache at any time, it is
 * possible for a cache line to migrate from an entry in the cache of one PE to the
 * cache of a different PE in a way that means the cache line is not affected by
 * set/way based cache maintenance. Therefore, Arm strongly discourages the use of
 * set/way instructions to manage coherency in coherent systems. The expected use of
 * the cache maintenance instructions that operate by set/way is limited to the cache
 * maintenance associated with the powerdown and powerup of caches, if this is required
 * by the implementation.
 * ------------------------------------------------------------------------------------
 *
 * Note: The set/way cache flushing interface can be used only when the system is
 * abnormally reset and restarted. This interface cannot be used in other scenarios.
 *
 */
void flush_cache_all_by_setway(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_CPU_FLUSHCACHE_BY_SETWAY, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("smc return fail.\n");
}
EXPORT_SYMBOL(flush_cache_all_by_setway);

void mdr_register_slc_flush_func(mdr_slc_flush_func_t func)
{
	if (!func) {
		pr_err("register NULL to slc flush func\n");
		return;
	}

	if (mdr_slc_flush_func)
		pr_err("slc flush func can only register once\n");
	else
		mdr_slc_flush_func = func;
}
EXPORT_SYMBOL(mdr_register_slc_flush_func);

static void dfx_dcache_clean_inval_poc(unsigned long start, unsigned long end)
{
	asm volatile(
		"hint    #34\n"
		"mrs     x3, CTR_EL0\n"			// read CTR_EL0
		"nop\n"					// nop
		"ubfx    x3, x3, #16, #4\n"		// read 'DminLine' field (bit[19:16])
		"mov     x2, #4\n"			// ARM: DminLine corresponds to 4 << DminLine bytes.
		"lsl     x2, x2, x3\n"			// cache_line_size = 4 << DminLine
		"sub     x3, x2, #1\n"			// cache line alignment mask = cache_line_size - 1
		"bic     x0, %x[start], x3\n"		// start address alignment: start & ~mask

		/**
		 * Loop through and invalidate cache lines
		 * (process the range [x0, x1) to ensure
		 * all valid cache lines are overwritten).
		 */
		"1:\n"
		"dc      civac, x0\n"			// clean up and invalidate the
							// cache line at address x0 (PoC: Point of Coherency)
		"add     x0, x0, x2\n"			// move to the next cache line
		"cmp     x0, %x[end]\n"			// Compare the current address with end address
		"b.lo    1b\n"				// unsigned lower than
		"dsb     sy\n"				// memory barrier: Ensures that all cache operations are completed
		:					// no output
		: [start] "r" (start), [end] "r" (end)	// input parameters
		: "x0", "x1", "x2", "x3", "memory"	// damaged registers and memory
	);
}

static void flush_logbuf_cache(void)
{
	u64 logbuf_addr = get_logbuf_addr();
	size_t logbuf_size = get_logbuf_size();

	unsigned long _start;
	unsigned long _end;

	if (!logbuf_addr) {
		pr_err("wrong logbuf addr\n");
		return;
	}

	if (!logbuf_size) {
		pr_err("wrong logbuf size\n");
		return;
	}

	_start = PAGE_ALIGN_DOWN(logbuf_addr);
	_end = PAGE_ALIGN(logbuf_addr + logbuf_size);

	pr_info("flush logbuf cache[size:0x%lx] %pK - %pK\n",
				logbuf_size, (void *)_start, (void *)_end);

	dfx_dcache_clean_inval_poc(_start, _end);
}

void flush_dfx_cache(void)
{
	int ret = 0;
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_MNTN_FLUSH_DFX_CACHE, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("flush dfx cache fail\n");

	pr_info("flush dfx cache succ\n");

	flush_logbuf_cache();

	if (mdr_slc_flush_func) {
		pr_info("slc flush cache\n");

		ret = mdr_slc_flush_func();
		if (ret)
			pr_err("slc flush cache fail\n");
	} else
		pr_info("slc_flush_func not register\n");
}
EXPORT_SYMBOL(flush_dfx_cache);
