// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: EL2 DISPLAY util function
 * Create time: 2025-10-21
 */

#include "display_utils.h"

unsigned int __hyp_readw(void *ioaddr)
{
	unsigned int val;

	asm volatile("ldr %w0, [%1]" : "=r" (val) : "r" (ioaddr));
	return val;
}

void __hyp_writew(unsigned int val, void *ioaddr)
{
	asm volatile("str %w0, [%1]" : : "r" (val), "r" (ioaddr));
}
