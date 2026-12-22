/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef __DT_BINDINGS_CLOCK_XR_CLK_PROVIDER_H__
#define __DT_BINDINGS_CLOCK_XR_CLK_PROVIDER_H__

#define CLK_SCGATE_ALWAYS_ON_MASK    BIT(3)

/* must set dvs bypass after clock close */
#define CLK_DVS_BYPASS_SET      BIT(0)

#define CLK_GATE_DOZE_VOTE      BIT(2)
#define CLK_GATE_SAFE_SET       BIT(3)
#define CLK_DIVIDER_SAFE_SET    BIT(8)
#define CLK_DYNAMIC_POFF_AREA   BIT(9)

#endif /* __DT_BINDINGS_CLOCK_XR_CLK_PROVIDER_H__ */
