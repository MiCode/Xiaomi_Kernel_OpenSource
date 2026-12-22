/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __XR_IOC_USER_DEF_H__
#define __XR_IOC_USER_DEF_H__

#include <ioc_reg.h>

#define SINGLE_FUNC_IOC_SL_EN			(1)
#define SINGLE_FUNC_IOC_SL_DIS			(0)
#define SINGLE_FUNC_IOC_ST_EN			(1)
#define SINGLE_FUNC_IOC_ST_DIS			(0)
#define SINGLE_FUNC_IOC_NO_PULL			(0)
#define SINGLE_FUNC_IOC_PULL_DOWN		(1)
#define SINGLE_FUNC_IOC_PULL_UP			(2)
#define SINGLE_FUNC_IOC_PULL_UP_DOWN		(3)
#define SINGLE_FUNC_IOC_DRIVE(drive)		(drive)

#define IOC_SL_EN			(1 << CFG_PAD_SL_SHIFT)
#define IOC_SL_DIS			(0 << CFG_PAD_SL_SHIFT)
#define IOC_ST_EN			(1 << CFG_PAD_ST_SHIFT)
#define IOC_ST_DIS			(0 << CFG_PAD_ST_SHIFT)
#define IOC_NO_PULL			(0 << CFG_PAD_PULL_SHIFT)
#define IOC_PULL_DOWN			(1 << CFG_PAD_PULL_SHIFT)
#define IOC_PULL_UP			(2 << CFG_PAD_PULL_SHIFT)
#define IOC_PULL_UP_DOWN		(3 << CFG_PAD_PULL_SHIFT)
#define IOC_DRIVE(drive)		(drive << CFG_PAD_DS_SHIFT)

#endif
