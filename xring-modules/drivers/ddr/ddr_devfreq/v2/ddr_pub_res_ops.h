/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __DDR_PUB_RES_OPS_H__
#define __DDR_PUB_RES_OPS_H__

#include <linux/device.h>
#include <ddr_spec_define.h>

int ddr_pub_res_remap(struct device *dev);
unsigned long ddr_get_current_freq(void);
enum ddr_mode ddr_get_current_mode(void);
enum ddr_type ddr_get_type(void);
unsigned int ddr_get_lock_mode(void);

#endif
