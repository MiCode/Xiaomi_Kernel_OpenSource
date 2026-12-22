// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pinctrl/pinctrl.h>

#include "pinctrl-xr.h"
#include "../../../platform/xring_o1/ioc_reg.h"

#define FUNCTION(fname)						\
	[XR_MUX_##fname] = {					\
		.name = #fname,					\
		.groups = fname##_GROUPS,			\
		.ngroups = ARRAY_SIZE(fname##_GROUPS),		\
	}

#define DECLARE_XR_GPIO_PINS(pin) \
	static const unsigned int GPIO##pin##_PINS[] = { pin }

#define GPIO_PINGROUP(id, p_t, t_c, t_m, a_c, a_m,		\
				f1, f2, f3, f4, f5, f6, f7)	\
	{							\
		.name = "PAD_GPIO_"#id,				\
		.pad_type = p_t,				\
		.pins = GPIO##id##_PINS,			\
		.npins = (unsigned int)ARRAY_SIZE(GPIO##id##_PINS),\
		.funcs = (int[]) {				\
			XR_MUX_GPIO,	/* GPIO MODE */		\
			XR_MUX_##f1,				\
			XR_MUX_##f2,				\
			XR_MUX_##f3,				\
			XR_MUX_##f4,				\
			XR_MUX_##f5,				\
			XR_MUX_##f6,				\
			XR_MUX_##f7,				\
		},						\
		.nfuncs = 8,					\
		.cfg_tile = t_c,				\
		.mux_tile = t_m,				\
		.cfg_reg = a_c,				\
		.mux_reg = a_m,				\
		.drv_bit = CFG_PAD_DS_SHIFT,		\
		.pull_bit = CFG_PAD_PULL_SHIFT,		\
		.st_bit = CFG_PAD_ST_SHIFT,		\
		.sl_bit = CFG_PAD_SL_SHIFT,		\
		.mux_bit = MUX_PAD_SEL_SHIFT,		\
	}

#define UART5_PINGROUP(pgroup, p_t, t_c, t_m, a_c, a_m,		\
				f0, f1, f2, f3, f4, f5, f6, f7)	\
	{							\
		.name = #pgroup,				\
		.pad_type = p_t,				\
		.pins = pgroup##_PINS,			\
		.npins = (unsigned int)ARRAY_SIZE(pgroup##_PINS),\
		.funcs = (int[]) {				\
			XR_MUX_##f0,	/* GPIO MODE */		\
			XR_MUX_##f1,				\
			XR_MUX_##f2,				\
			XR_MUX_##f3,				\
			XR_MUX_##f4,				\
			XR_MUX_##f5,				\
			XR_MUX_##f6,				\
			XR_MUX_##f7,				\
		},						\
		.nfuncs = 8,					\
		.cfg_tile = t_c,				\
		.mux_tile = t_m,				\
		.cfg_reg = a_c,				\
		.mux_reg = a_m,				\
		.drv_bit = CFG_PAD_DS_SHIFT,		\
		.pull_bit = CFG_PAD_PULL_SHIFT,		\
		.st_bit = CFG_PAD_ST_SHIFT,		\
		.sl_bit = CFG_PAD_SL_SHIFT,		\
		.mux_bit = MUX_PAD_SEL_SHIFT,		\
	}

#define DEDICATED_PINGROUP(pgroup, p_t, t_c, t_m, a_c, a_m)	\
	{							\
		.name = #pgroup,				\
		.pad_type = p_t,				\
		.pins = pgroup##_PINS,				\
		.npins = (unsigned int)ARRAY_SIZE(pgroup##_PINS),\
		.cfg_tile = t_c,				\
		.mux_tile = t_m,				\
		.cfg_reg = a_c,				\
		.mux_reg = a_m,				\
		.drv_bit = CFG_PAD_DS_SHIFT,		\
		.pull_bit = CFG_PAD_PULL_SHIFT,		\
		.st_bit = CFG_PAD_ST_SHIFT,		\
		.sl_bit = CFG_PAD_SL_SHIFT,		\
		.mux_bit = MUX_PAD_SEL_SHIFT,		\
	}

