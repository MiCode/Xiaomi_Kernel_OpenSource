/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: pKVM console hyp interface
 * Modify time: 2026-02-24
 */
#ifndef __CONSOLE_HYP_H__
#define __CONSOLE_HYP_H__
#include <asm/kvm_pkvm_module.h>

int console_hyp_init(const struct pkvm_module_ops *ops);

#endif
