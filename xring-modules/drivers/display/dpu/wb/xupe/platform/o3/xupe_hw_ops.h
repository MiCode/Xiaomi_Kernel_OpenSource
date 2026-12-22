/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _XUPE_HW_OPS_O3_H_
#define _XUPE_HW_OPS_O3_H_

#include "xupe_wb_core.h"

/* Platform-specific probe/remove functions - empty implementation for O3 */
static inline int xupe_platform_probe(struct xupe_data *xupe_data)
{
	return 0;
}

static inline void xupe_platform_remove(struct xupe_data *xupe_data)
{
}

#endif /* _XUPE_HW_OPS_O3_H_ */
