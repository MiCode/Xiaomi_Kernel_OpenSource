/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_PM_HW_H
#define XRISP_PM_HW_H

#include <linux/compiler.h>
#include <linux/types.h>
#include <linux/bits.h>
#include <asm/io.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/mutex.h>
#include "xrisp_pm_hw_api.h"
#include "xrisp_log.h"

#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif

#define RGLTR_NAME_LEN (30)

struct xrisp_pm_mgnt {
	struct device *pm_dev;
	struct regulator *isp_rgltrs[ISP_REGULATOR_END];
	atomic_t rgltr_open_cnt[ISP_REGULATOR_END];
	struct mutex rgltr_lock;
	u8 pipe_rgltr_on_set[ISP_REGULATOR_END];
};

#endif /* XRISP_PM_HW_H */
