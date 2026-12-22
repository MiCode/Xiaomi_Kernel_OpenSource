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

#include "../pinctrl-xr.h"
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "../xr_iocm_ops.h"
#include "xsp_ffa.h"

int xr_readl_cfg(struct xr_pinctrl *pctrl,
			const struct xr_pingroup *g, unsigned int group, u32 *val)
{
	struct xsp_ffa_msg msg;
	int ret;

	if (pctrl->fpga_debug == XR_DEBUG_FPGA_VERSION)
		return 0;

	if (g->cfg_reg >= pctrl->ioctl_non_secure_size) {
		memset(&msg, 0, sizeof(msg));
		msg.fid = FID_IOC_CONFIG_GET;
		msg.data0 = group;

		ret = xrsp_ffa_direct_message(&msg);
		if (ret != 0) {
			dev_err(pctrl->dev, "ffa message not arrive in respondent, ret = %d\n", ret);
			return ret;
		}
		if (msg.ret != 0) {
			dev_err(pctrl->dev, "pinctrl read sec_gpio cfg_smc fail!\n");
			return msg.ret;
		}
		*val = msg.data1;
	} else {
		*val = readl(pctrl->regs[g->cfg_tile] + g->cfg_reg);
	}

	return 0;
}

void xr_writel_cfg(u32 val, struct xr_pinctrl *pctrl,
				const struct xr_pingroup *g, unsigned int group)
{
	struct xsp_ffa_msg msg;
	int ret;

	if (pctrl->fpga_debug == XR_DEBUG_FPGA_VERSION)
		return;

	if (g->cfg_reg >= pctrl->ioctl_non_secure_size) {
		memset(&msg, 0, sizeof(msg));
		msg.fid = FID_IOC_CONFIG_SET;
		msg.data0 = group;
		msg.data1 = val;

		ret = xrsp_ffa_direct_message(&msg);
		if (ret != 0)
			dev_err(pctrl->dev, "ffa message not arrive in respondent, ret = %d\n", ret);
		if (msg.ret != 0)
			dev_err(pctrl->dev, "pinctrl write sec_gpio cfg_smc fail!\n");
	} else {
		writel(val, pctrl->regs[g->cfg_tile] + g->cfg_reg);
	}
}

int xr_readl_mux(struct xr_pinctrl *pctrl,
			const struct xr_pingroup *g, unsigned int group, u32 *val)
{
	struct xsp_ffa_msg msg;
	int ret;

	if (pctrl->fpga_debug == XR_DEBUG_FPGA_VERSION)
		return 0;

	if (g->mux_reg >= pctrl->ioctl_non_secure_size) {
		memset(&msg, 0, sizeof(msg));
		msg.fid = FID_IOC_FUNC_GET;
		msg.data0 = group;

		ret = xrsp_ffa_direct_message(&msg);
		if (ret != 0) {
			dev_err(pctrl->dev, "ffa message not arrive in respondent, ret = %d\n", ret);
			return ret;
		}
		if (msg.ret != 0) {
			dev_err(pctrl->dev, "pinctrl read sec_gpio mux_smc fail!\n");
			return msg.ret;
		}
		*val = msg.data1;
	} else {
		*val = readl(pctrl->regs[g->mux_tile] + g->mux_reg);
	}

	return 0;
}

void xr_writel_mux(u32 val, struct xr_pinctrl *pctrl,
				const struct xr_pingroup *g, unsigned int group)
{
	struct xsp_ffa_msg msg;
	int ret;

	if (pctrl->fpga_debug == XR_DEBUG_FPGA_VERSION)
		return;

	if (g->mux_reg >= pctrl->ioctl_non_secure_size) {
		memset(&msg, 0, sizeof(msg));
		msg.fid = FID_IOC_FUNC_SET;
		msg.data0 = group;
		msg.data1 = val;

		ret = xrsp_ffa_direct_message(&msg);
		if (ret != 0)
			dev_err(pctrl->dev, "ffa message not arrive in respondent, ret = %d\n", ret);
		if (msg.ret != 0)
			dev_err(pctrl->dev, "pinctrl write sec_gpio mux_smc fail!\n");
	} else {
		writel(val, pctrl->regs[g->mux_tile] + g->mux_reg);
	}
}


int xr_iocm_get_cfg_val(struct xr_pinctrl *pctrl, const struct xr_pingroup *g, unsigned int group,
				u32 mask, u32 bit, u32 cfg, u32 *val)
{
	int ret;

	ret = xr_readl_cfg(pctrl, g, group, val);
	if (ret != 0) {
		dev_err(pctrl->dev, "ioc read cfg failed!\n");
		return -EIO;
	}

	*val &= ~(mask << bit);
	*val |= cfg << bit;

	return ret;
}

int xr_iocm_get_mux_val(struct xr_pinctrl *pctrl, const struct xr_pingroup *g, unsigned int group,
				u32 mask, u32 bit, u32 mux, u32 *val)
{
	int ret;

	ret = xr_readl_mux(pctrl, g, group, val);
	if (ret != 0) {
		dev_err(pctrl->dev, "ioc read mux failed!\n");
		return -EIO;
	}

	*val &= ~(mask << bit);
	*val |= mux << bit;

	return ret;
}
