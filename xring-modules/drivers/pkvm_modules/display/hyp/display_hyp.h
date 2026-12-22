/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: pKVM display hyp interface
 * Modify time: 2026-03-16
 */
#ifndef __DISPLAY_HYP_H__
#define __DISPLAY_HYP_H__

#include <asm/kvm_pkvm_module.h>

void display_driver_hyp_hvc(struct user_pt_regs *regs);
int display_hyp_init(const struct pkvm_module_ops *ops);

extern const struct pkvm_module_ops *g_display_pkvm_ops;

#endif
