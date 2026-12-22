/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#ifndef __XR_IOCM_OPS_H__
#define __XR_IOCM_OPS_H__

#include "pinctrl-xr.h"

int xr_readl_cfg(struct xr_pinctrl *pctrl,
			const struct xr_pingroup *g, unsigned int group, u32 *val);
int xr_readl_mux(struct xr_pinctrl *pctrl,
			const struct xr_pingroup *g, unsigned int group, u32 *val);
void xr_writel_cfg(u32 val, struct xr_pinctrl *pctrl,
				const struct xr_pingroup *g, unsigned int group);
void xr_writel_mux(u32 val, struct xr_pinctrl *pctrl,
				const struct xr_pingroup *g, unsigned int group);
int xr_iocm_get_cfg_val(struct xr_pinctrl *pctrl, const struct xr_pingroup *g, unsigned int group,
				u32 mask, u32 bit, u32 cfg, u32 *val);
int xr_iocm_get_mux_val(struct xr_pinctrl *pctrl, const struct xr_pingroup *g, unsigned int group,
				u32 mask, u32 bit, u32 mux, u32 *val);

#endif
