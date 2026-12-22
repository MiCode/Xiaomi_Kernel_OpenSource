/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 * Description: EL2 pKVM print interface definition
 * Create time: 2026-2-5
 */
#ifndef __HYP_PRINT_H
#define __HYP_PRINT_H
#include <asm/kvm_pkvm_module.h>

void hyp_prints(const char *s);
void hyp_prints_no_hwlock(const char *s);

#endif
