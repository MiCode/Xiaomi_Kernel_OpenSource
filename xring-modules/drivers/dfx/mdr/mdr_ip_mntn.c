// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: xring flush cache
 */

#include "mdr_print.h"
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/io.h>

/* platform include */
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"

/* public include */

/* internel include */
#include "mdr_common.h"

#if IS_ENABLED(CONFIG_XRING_MDR_IP_MNTN_SLC)
void mdr_ip_mntn_slc_save_reg(u32 offset, u32 value)
{
	u64 mdrmem_addr = get_dfx_reservedmem_addr();
	u32 base_offset = SLC_EXCEPTION_STATUS_ADDR - DFX_RESERVED_MEM_ADDR;

	if (offset >= SLC_EXCEPTION_STATUS_SIZE) {
		pr_err("slc reg info max mem size 0x%x\n", SLC_EXCEPTION_STATUS_SIZE);
		return;
	}

	if (offset % 4 != 0) {
		pr_err("offset not aligned\n");
		return;
	}

	writel(value, (void *)(mdrmem_addr + base_offset + offset));
}
EXPORT_SYMBOL(mdr_ip_mntn_slc_save_reg);
#endif
