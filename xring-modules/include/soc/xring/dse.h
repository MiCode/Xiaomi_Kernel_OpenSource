/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef __XR_DSE_H__
#define __XR_DSE_H__

#include <dt-bindings/xring/common/cpu/reg.h>

u64 read_dse_sysreg(int cpu_id, enum sysreg_id id);
void write_dse_sysreg(int cpu_id, enum sysreg_id id, u64 val);

#endif
