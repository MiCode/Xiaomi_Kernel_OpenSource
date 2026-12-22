/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * xr coul driver for Xring coulomb meter
 *
 * Copyright (C) 2026-2027 XiaoMi, Inc.
 */

#ifndef _XR_COUL_SP_V500_H_
#define _XR_COUL_SP_V500_H_

#include <linux/regmap.h>
#include <linux/spinlock.h>

#define coul_ic_info(fmt, args...) \
	pr_info("[coul_ic] [%s:%d]" fmt, __func__, __LINE__, ## args)
#define coul_ic_warn(fmt, args...) \
	pr_warn("[coul_ic] [%s:%d]" fmt, __func__, __LINE__, ## args)
#define coul_ic_err(fmt, args...) \
	pr_err("[coul_ic] [%s:%d]" fmt, __func__, __LINE__, ## args)

// #define DEBGU_COUL_SP_V500
#ifdef DEBGU_COUL_SP_V500
#define coul_ic_debug(fmt, args...) \
	pr_err("[coul_ic] [%s:%d]" fmt, __func__, __LINE__, ## args)
#else
#define coul_ic_debug(fmt, args...) do {} while (0)
#endif

#define COUL_C_R_MOHM 1 /* resisitance mohm */

#define COUL_SING_BIT_MASK      0x800000
#define COUL_ADC_REG_MASK       0xFF000000
#define REG_TO_UV_MULTI         759375
#define REG_TO_UV_DIV           524288
#define REG_TO_UA_DIV           131072
#define REG_TO_UA_MULTI         3796875


struct coul_ic_device {
	struct device *dev;
	struct regmap *regmap;
	struct mutex bus_lock;
	spinlock_t cali_status_lock;
};

#endif
