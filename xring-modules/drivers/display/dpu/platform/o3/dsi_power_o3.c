// SPDX-License-Identifier: GPL-2.0-only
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

#include "dsi_power.h"
#include "dpu_cont_display.h"
#include "dsi_deeplp11.h"

#define XRING_O3_CLK_DPU_PLL_NUM 2
#define XRING_O3_CLK_DSI_SYS_209_M  (209000000UL)

#define DPU_PLL_MIN   (24000000UL)  /*  24M */
#define DPU_PLL_MAX  (192000000UL)  /* 192M */

static unsigned long dsi_power_get_dsi_sys_clk_rate_o3(void)
{
	return XRING_O3_CLK_DSI_SYS_209_M;
}

static int dsi_backup_ipi_clk_set_rate(struct clk *clk_dpu_pll,
		unsigned long rate,
		enum dsi_ipi_clk_mode mode)
{
	u64 base_rate, rate_tmp;
	u32 div = 0;
	unsigned long clk_rate = 0;
	int ret;

	base_rate = rate;
	rate_tmp = base_rate;
	while (rate_tmp < DPU_PLL_MIN) {
		div += 1;
		rate_tmp = rate_tmp + base_rate;
	}

	DSI_DEBUG("dest rate %llu, div %d, base rate %lu\n",
		rate_tmp, div, rate);

	if (rate_tmp > DPU_PLL_MAX) {
		DSI_ERROR("unsupported pixel clk rate(%llu)", rate_tmp);
		return -ENOTSUPP;
	}

	ret = clk_set_rate(clk_dpu_pll, rate_tmp);
	if (ret < 0) {
		DSI_ERROR("failed to set clk_dpu_pll to %lu, err:%d\n",
			rate, ret);
		return ret;
	}

	clk_rate = clk_get_rate(clk_dpu_pll);
	DSI_DEBUG("get clk_dpu_pll rate: %lu, div: %d\n", clk_rate, div);

	ret = clk_prepare_enable(clk_dpu_pll);
	if (ret < 0) {
		DSI_ERROR("failed to enable clk_dpu_pll clk\n");
		return ret;
	}

	dsi_hw_set_backup_ipi_gt_div(div, mode);

	return 0;
}

static void dsi_power_ipi_clk_enable_o3(struct dsi_power_mgr *dsi_power_mgr,
		struct dsi_display_info *dsi_info)
{
	enum dsi_ipi_clk_mode mode;

	mode = dsi_ipi_clk_mode_get(dsi_info->dsi_id, dsi_info->ipi_pll_sel, dsi_info->is_dual_port);

	if (dsi_info->is_dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_off(DSI0);
		dsi_clk_dpu_dsi_ipi_gt_off(DSI1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_off(dsi_info->dsi_id);
	}

	dpu_hw_sel_clk_dpu_dsc0(dsi_info->spr_en);

	if (dsi_info->ipi_pll_sel == DSI_PIXEL_CLOCK_PHY_PLL)
		dsi_hw_set_main_ipi_mux(mode);
	else /* DSI_PIXEL_CLOCK_DPU_PLL */
		dsi_set_ipi_mux_backup(mode);

	if (dsi_info->is_dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_on(DSI0);
		dsi_clk_dpu_dsi_ipi_gt_on(DSI1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_on(dsi_info->dsi_id);
	}

	if (dsi_info->ipi_pll_sel == DSI_PIXEL_CLOCK_DPU_PLL)
		dsi_backup_ipi_clk_set_rate(dsi_power_mgr->clk_dpu_pll[dsi_info->dsi_id],
				dsi_info->pixel_clk_rate, mode);
}

static void dsi_power_ipi_clk_disable_o3(struct dsi_power_mgr *dsi_power_mgr,
		struct dsi_display_info *dsi_info)
{
	if (dsi_info->ipi_pll_sel == DSI_PIXEL_CLOCK_DPU_PLL) {
		DSI_DEBUG("ipi clk use dpu pll\n");
		clk_disable_unprepare(dsi_power_mgr->clk_dpu_pll[dsi_info->dsi_id]);
	}

	if (dsi_info->is_dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_off(DSI0);
		dsi_clk_dpu_dsi_ipi_gt_off(DSI1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_off(dsi_info->dsi_id);
	}
}

static int dsi_power_init_o3(struct dsi_display *display,
		struct dsi_power_mgr *mgr)
{
	int i;
	int ret = 0;
	char *clk_dsi_pll_name;

	mgr->clk_dpu_pll =
			kzalloc(sizeof(struct clk *) * XRING_O3_CLK_DPU_PLL_NUM, GFP_KERNEL);
	if (!mgr->clk_dpu_pll)
		return -ENOMEM;

	for (i = 0; i < XRING_O3_CLK_DPU_PLL_NUM; i++) {
		clk_dsi_pll_name = kasprintf(GFP_KERNEL, "clk_dsi_pll%d", i);
		if (!clk_dsi_pll_name) {
			ret = -ENOMEM;
			goto error;
		}

		mgr->clk_dpu_pll[i] =
				devm_clk_get(&display->pdev->dev, clk_dsi_pll_name);
		if (IS_ERR((struct clk *)mgr->clk_dpu_pll[i])) {
			DSI_ERROR("failed to get %s clk\n", clk_dsi_pll_name);
			ret = -EINVAL;
			kfree(clk_dsi_pll_name);
			goto error;
		}
		kfree(clk_dsi_pll_name);
	}

	if ((display->display_info.ipi_pll_sel == DSI_PIXEL_CLOCK_DPU_PLL) &&
			is_cont_display_enabled()) {
		DSI_DEBUG("clk_prepare_enable clk_dpu_pll");
		for (i = 0; i < XRING_O3_CLK_DPU_PLL_NUM; i++) {
			ret = clk_prepare_enable(mgr->clk_dpu_pll[i]);
			if (ret < 0) {
				DSI_ERROR("failed to enable clk_dpu_pll[%d] clk\n", i);
				goto error_release_clk_dpu_pll;
			}
		}
	}

	return 0;

error_release_clk_dpu_pll:
	for (i = 0; i < XRING_O3_CLK_DPU_PLL_NUM; i++)
		clk_disable_unprepare(mgr->clk_dpu_pll[i]);
error:
	kfree(mgr->clk_dpu_pll);
	return ret;
}

static void dsi_power_deinit_o3(struct dsi_power_mgr *mgr)
{
	kfree(mgr->clk_dpu_pll);
	mgr->clk_dpu_pll = NULL;
}

static struct dsi_power_platform_ops dsi_power_o3_ops = {
	.init = dsi_power_init_o3,
	.deinit = dsi_power_deinit_o3,
	.get_dsi_sys_clk_rate = dsi_power_get_dsi_sys_clk_rate_o3,
	.ipi_clk_enable = dsi_power_ipi_clk_enable_o3,
	.ipi_clk_disable = dsi_power_ipi_clk_disable_o3,
};

void dsi_display_cmd_power_prepare(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;

	if (unlikely(!connector)) {
		DSI_ERROR("invalid connector %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	if (!dsi_connector || !dsi_connector->encoder) {
		DSI_ERROR("invalid connector %pK\n", connector);
		return;
	}

	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);

	dpu_power_get_helper(BIT(DPU_PARTITION_0));
	dsi_power_get(connector);
	dsi_deeplp11_disable(dsi_encoder, DEEPLP11_TRIGGER_CMD);
}

void dsi_display_cmd_power_unprepare(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;

	if (unlikely(!connector)) {
		DSI_ERROR("invalid connector %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	if (!dsi_connector || !dsi_connector->encoder) {
		DSI_ERROR("invalid connector %pK\n", connector);
		return;
	}

	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);

	dsi_deeplp11_enable(dsi_encoder, DEEPLP11_TRIGGER_CMD);
	dsi_power_put(connector);
	dpu_power_put_helper(BIT(DPU_PARTITION_0));
}

int dsi_power_platform_ops_init(struct dsi_power_mgr *mgr)
{
	if (!mgr) {
		POWER_ERROR("invalid parameters: %pK\n", mgr);
		return -EINVAL;
	}

	mgr->platform_ops = &dsi_power_o3_ops;

	return 0;
}

void dsi_power_platform_ops_deinit(struct dsi_power_mgr *mgr)
{
	if (!mgr) {
		POWER_ERROR("invalid parameters: %pK\n", mgr);
		return;
	}

	mgr->platform_ops = NULL;
}
