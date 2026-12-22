/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: EL2 DISPLAY util function
 * Create time: 2025-10-21
 */

#ifndef __DISPLAY_UTILS_H
#define __DISPLAY_UTILS_H

#include <asm/kvm_pkvm_module.h>

unsigned int __hyp_readw(void *ioaddr);

void __hyp_writew(unsigned int val, void *ioaddr);

#endif
