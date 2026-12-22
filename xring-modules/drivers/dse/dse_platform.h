/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef __INCLUDE_DES_PLATFORM_H__
#define __INCLUDE_DES_PLATFORM_H__

#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/cpu/reg.h>

#define MODE_RO 0440
#define MODE_RW 0640

int cpu_add_group(struct device *dev, u32 id, u32 type);
int cluster_add_group(struct device *dev, u32 id, u32 base);
int cme_add_group(struct device *dev, u32 id, u32 base);

u64 read_dse_sysreg(int cpu_id, enum sysreg_id id);
void write_dse_sysreg(int cpu_id, enum sysreg_id id, u64 val);
#endif  // __INCLUDE_DES_PLATFORM_H__
