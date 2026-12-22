/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include <linux/types.h>
#include <dt-bindings/xring/common/cpu/reg.h>

u64 read_sysreg64(enum sysreg_id id);
void write_sysreg64(enum sysreg_id id, u64 val);
u64 read_extreg64(u32 offset);
int write_extreg64(u32 offset, u64 val);
